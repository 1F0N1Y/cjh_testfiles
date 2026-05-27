#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include "1553.h"
#include "pcie_wr.h"

#define DSP1553_MEMORY_ADDRESS 0x000A0000
#define DSP1553_REG_ADDRESS    0x000A4000


struct DSP_1553_BC_Memory *bc_memory = (struct DSP_1553_BC_Memory *)DSP1553_MEMORY_ADDRESS;
struct DSP_1553_RT_Memory *rt_memory = (struct DSP_1553_RT_Memory *)DSP1553_MEMORY_ADDRESS;
struct DSP_1553_Regs *dsp_1553_reg = (struct DSP_1553_Regs *)DSP1553_REG_ADDRESS;

#define REG_OFFSET(member) ((uint32_t)offsetof(struct DSP_1553_Regs, member))
#define MEM_OFFSET(member) ((uint32_t)offsetof(struct DSP_1553_RT_Memory, member))
/* BC memory offsets */
#define BC_MEM_OFFSET(member) ((uint32_t)offsetof(struct DSP_1553_BC_Memory, member))
#define BC_STACK_OFFSET(index) (BC_MEM_OFFSET(BC_Stack) + ((index) * sizeof(struct DSP_1553_BC_Stack)))
#define BC_MSGBLOCK_OFFSET(index) (BC_MEM_OFFSET(BC_Message_Block) + ((index) * sizeof(struct DSP_1553_BC_Message_Block)))
/* RT lookup nested offsets */
#define RT_LOOKUP_OFFSET(array, index) (MEM_OFFSET(RT_Lookup_Table) + (uint32_t)offsetof(struct DSP_1553_RT_Lookup_Table, array) + ((index) * sizeof(unsigned int)))
#define RT_STACK_OFFSET(index) (MEM_OFFSET(RT_Stack) + ((index) * sizeof(struct DSP_1553_RT_Stack)))
static B1553_INFO b1553_info[32]; 	// Array to hold 1553B information for each RT

#define B1553ADDR_TO_DSPADDR(addr) ((addr) * 4 + DSP1553_MEMORY_ADDRESS) // Convert 1553b address to DSP address

static int pcie_fd = -1;

int axi_1553b_init_pcie_fd(int fd)
{
    if (fd < 0) {
        printf("error fd. %d.\n", fd);
        return -1;
    }
    else {
        pcie_fd = fd;
    }

    return 0;
}

/**
 * @brief 寄存器读操作
 */
int axi_1553b_reg_read(uint32_t base_addr, uint32_t reg_offset, uint32_t *value)
{
    if (value == NULL) {
        return -1;
    }
    
    // 从指定地址读取32位数据
    // *value = *(volatile uint32_t *)(base_addr + reg_offset);
    PCIERead(pcie_fd, value, base_addr + reg_offset);
    return 0;
}

/**
 * @brief 寄存器写操作
 */
int axi_1553b_reg_write(uint32_t base_addr, uint32_t reg_offset, uint32_t value)
{
    // 向指定地址写入32位数据
    // *(volatile uint32_t *)(base_addr + reg_offset) = value;
    PCIEWrite(pcie_fd, base_addr + reg_offset, value);
    return 0;
}

/**
 * @brief pointer point to next to read stack.
 *  use for message count and message read.
 */
static unsigned int next_read_stack_addr;

void b1553_rt_init(unsigned int rt_addr, unsigned short irqen)
{
	unsigned char rt_addr_parity, i;
    uint32_t tmp;

	b1553_info[rt_addr].Type_BC_RT = TYPE_BC; // Set as BC type

    // reset the 1553 registers (read-modify-write where needed)
    axi_1553b_reg_read(DSP1553_REG_ADDRESS, REG_OFFSET(SRR_STACK_ADDR_Reg), &tmp);
    tmp |= (1U << 0) | (1U << 2) | (1U << 3);
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(SRR_STACK_ADDR_Reg), tmp);
    // Set the interrupt mask register
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(IMR_Reg), (uint32_t)irqen);
    // RT模式，关闭动态总线控制接收，关闭服务请求，子系统标志关闭，RT标志关闭
    tmp = ((0x2 & 0x3)<<14) | ((0x1 & 0x1)<<11) | ((0x1 & 0x1)<<9) | ((0x1 & 0x1)<<8) | ((0x1 & 0x1)<<7);
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG1_Reg), tmp);
    // 中断状态自动清除，时间标签最小精度为2us
    tmp = ((0x1 & 0x1)<<4) | ((0x7 & 0x7)<<7);
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG2_Reg), tmp);
    // 关闭一些附加功能
    tmp = 0;
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG3_Reg), tmp);
    // RT 地址配置使能
    tmp = (0x1 & 0x1) << 3;
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG4_Reg), tmp);
    // RT地址配置，超时响应时间设置
    rt_addr_parity = ((rt_addr & 0x1) ^ ((rt_addr >> 1) & 0x1) ^ ((rt_addr >> 2) & 0x1) 
        ^ ((rt_addr >> 3) & 0x1) ^ ((rt_addr >> 4) & 0x1)) ? 0 : 1;
    tmp = rt_addr_parity | (rt_addr << 1) | ((DSP_1553_TIMEOUT_130US & 0x3) << 9);
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG5_Reg), tmp);
    // 堆栈指针配置为0 (use AXI memory write)
    axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, MEM_OFFSET(STACK_POINTER), 0);
    next_read_stack_addr = 0;	
	
	// init lookup table, 0x400~0x7FF for RX, 0x800~0xBFF for Tx, 0xC00~0xFFF for Bcst
	// single buffer for RX, Tx, Bcst
    for (i = 0; i < 32; i++) {
        uint32_t val_rx = 0x400 + i * 0x20;
        uint32_t val_tx = 0x800 + i * 0x20;
        uint32_t val_bc = 0xC00 + i * 0x20;
        uint32_t val_sacw = (1 << 14) | (1 << 9);
        axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, RT_LOOKUP_OFFSET(Rx_SA, i), val_rx);
        axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, RT_LOOKUP_OFFSET(Tx_SA, i), val_tx);
        axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, RT_LOOKUP_OFFSET(Bcst_SA, i), val_bc);
        axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, RT_LOOKUP_OFFSET(SACW_SA, i), val_sacw);
    }

	b1553_rt_start(1);
}

unsigned int b1553_rt_start(unsigned int enable)
{
    uint32_t tmp;
    axi_1553b_reg_read(DSP1553_REG_ADDRESS, REG_OFFSET(CFG1_Reg), &tmp);
    tmp |= ((enable & 0x1) << 10);
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG1_Reg), tmp);
	return 0;
}

int b1553_rt_write(unsigned short sub_addr, unsigned short *msg, unsigned short msg_len)
{
	unsigned int i;
    unsigned int addr_1553;
    uint32_t tmp;

	if (sub_addr >= 32 || msg_len > 32) {
		printf("b1553_rt_write: Invalid sub address or message length.\n");
		return -1;
	}

    /* read TX subaddress pointer (stored as 1553 address units) from RT lookup table */
    axi_1553b_reg_read(DSP1553_MEMORY_ADDRESS, RT_LOOKUP_OFFSET(Tx_SA, sub_addr), &tmp);
    addr_1553 = tmp;
    for (i = 0; i < msg_len; i++) {
        /* write each data word to DSP memory: offset = addr_1553*4 + i*4 */
        axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, addr_1553 * 4 + i * 4, (uint32_t)msg[i]);
    }

	return 0;
}

int b1553_rt_read_next_msg(B1553_RT_MSG *msg)
{
    unsigned int i, j;
    unsigned int recive_count;
    unsigned int send_flag;
    unsigned int subaddress_mode;
    unsigned int ret = 0xffffffff;
    uint32_t tmp;
    uint32_t data_point_addr_1553;
    uint32_t sub_addr_recv_1553;
    uint32_t read_offset_bytes;

    if (b1553_get_msg_num() > 0) {
        /* read RT_Stack entry words via AXI memory reads */
        axi_1553b_reg_read(DSP1553_MEMORY_ADDRESS, RT_STACK_OFFSET(next_read_stack_addr) + 0 * 4, &tmp);
        msg->status_word.all = tmp;
        axi_1553b_reg_read(DSP1553_MEMORY_ADDRESS, RT_STACK_OFFSET(next_read_stack_addr) + 1 * 4, &tmp);
        msg->timer_lable_word = (unsigned short)tmp;
        axi_1553b_reg_read(DSP1553_MEMORY_ADDRESS, RT_STACK_OFFSET(next_read_stack_addr) + 2 * 4, &tmp);
        data_point_addr_1553 = tmp;
        msg->data_point_word = (unsigned short)tmp;
        axi_1553b_reg_read(DSP1553_MEMORY_ADDRESS, RT_STACK_OFFSET(next_read_stack_addr) + 3 * 4, &tmp);
        msg->order_word.all = tmp;

        // 获取数据长度
        if (msg->order_word.bit.data_word_count_mode_code == 0) {
        	// 字数值为0表示32个字
        	recive_count = 32;
        }
        else {
			recive_count = msg->order_word.bit.data_word_count_mode_code;
        }

        // 获取传输方向，1为发送，0为接收
        send_flag = msg->order_word.bit.t_r;
        // 获取命令码或子系统地址
        subaddress_mode = msg->order_word.bit.subaddress_mode;
        // 如果不是方式命令，接收数据存入数组
        if ((subaddress_mode != 0x0) && (subaddress_mode != 0x1f)) {
            // 如果不是发送数据，则读取数据
            if (!send_flag) {
                /* compute base offsets (1553 addresses stored in lookup table) */
                /* data_point_addr_1553 is the 1553 address pointing to data */
                axi_1553b_reg_read(DSP1553_MEMORY_ADDRESS, RT_LOOKUP_OFFSET(Rx_SA, subaddress_mode), &sub_addr_recv_1553);
                j = 0;
                read_offset_bytes = data_point_addr_1553 * 4;
                for (i = 0; i < recive_count; i++) {
                    if (b1553_info[subaddress_mode].RTMode == RT_MODE_LOOP) {
                        /* if read exceeds circular buffer length, wrap to start */
                        if (read_offset_bytes + (j * 4) >= sub_addr_recv_1553 * 4 + ((uint32_t)b1553_info[subaddress_mode].Rx_Len) * 4) {
                            read_offset_bytes = sub_addr_recv_1553 * 4;
                            j = 0;
                        }
                    }
                    axi_1553b_reg_read(DSP1553_MEMORY_ADDRESS, read_offset_bytes + (j * 4), &tmp);
                    msg->data[i] = (unsigned short)tmp;
                    j++;
                }

                ret = 0;
            }
        }

        next_read_stack_addr++;
        next_read_stack_addr = next_read_stack_addr % 64;
    }

    return ret;
}

int b1553_get_msg_num(void)
{
    int msg_num;
    unsigned int cur_stack_pointer;
    uint32_t tmp;

    //获取当前堆栈指针指向的地址，这是下一次消息堆栈存储地址
    axi_1553b_reg_read(DSP1553_REG_ADDRESS, REG_OFFSET(SRR_STACK_ADDR_Reg), &tmp);
    cur_stack_pointer = tmp;
    // 当前堆栈指针范围为0x00~0x100, 如果堆栈指针到达0x100, 等同0x00处理，每个消息有4个字的堆栈占用，除以4得到消息数
    cur_stack_pointer = (cur_stack_pointer & 0xff) / 4;

    // 如果当前堆栈指针小于读取指针，则当前堆栈指针已经超过0x100,需要补偿64
    if (cur_stack_pointer < next_read_stack_addr) {
    	msg_num = cur_stack_pointer + 64 - next_read_stack_addr;
    }
    else {
		msg_num = cur_stack_pointer - next_read_stack_addr;
    }

    return msg_num;
}

void b1553_bc_init()
{
	unsigned char i;
    uint32_t tmp;

    // reset the 1553 registers (read-modify-write where needed)
    axi_1553b_reg_read(DSP1553_REG_ADDRESS, REG_OFFSET(SRR_STACK_ADDR_Reg), &tmp);
    tmp |= (1U << 0) | (1U << 2) | (1U << 3);
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(SRR_STACK_ADDR_Reg), tmp);

    // 配置中断使能
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(IMR_Reg), (1 << 0) | (1 << 3) | (1 << 4));
    // 选择通道，使能消息时间间隔
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG1_Reg), (0 << 13) | (1 << 5));
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG2_Reg), (0x1 << 4) | (0x7 << 7));
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG3_Reg), 0);
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG4_Reg), 0);
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(CFG5_Reg), (3 << 9));

    axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, BC_MEM_OFFSET(STACK_POINTER), 0);
    next_read_stack_addr = 0;

    for (i = 0; i < 64; i++) {
        axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, BC_STACK_OFFSET(i) + offsetof(struct DSP_1553_BC_Stack, message_addr), 0x108 + 0x26 * i);
        axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, BC_STACK_OFFSET(i) + offsetof(struct DSP_1553_BC_Stack, message_interval_word), 0x20);
    }
}

void b1553_bc_tra_write(unsigned int msg_index, unsigned int retry_enable,unsigned int ab, unsigned int mode_format, unsigned int rt_addr, unsigned int sub_addr,
    unsigned int data_cnt,unsigned int tr, unsigned short *data)
{
    unsigned int i=0;
    axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, BC_MSGBLOCK_OFFSET(msg_index) + offsetof(struct DSP_1553_BC_Message_Block, BC_CTRL), ((retry_enable & 0x1) << 8) | ((ab & 0x1)<<7) | ((mode_format & 0x7) << 0));
    axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, BC_MSGBLOCK_OFFSET(msg_index) + offsetof(struct DSP_1553_BC_Message_Block, BC_CMD), ((rt_addr & 0x1f)<<11) | ((tr & 0x1)<<10) | ((sub_addr & 0x1f)<<5) | ((data_cnt & 0x1f)<<0));
    // 发送数据，将数据写入数据区域
    if (tr == 0) {
        for(i = 0; i < data_cnt; i++)
        {
            axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, BC_MSGBLOCK_OFFSET(msg_index) + offsetof(struct DSP_1553_BC_Message_Block, DATA) + i * 4, (uint32_t)data[i]);
        }
    }
}

void b1553_bc_tra_read(unsigned int msg_index, unsigned int data_cnt, unsigned short *data)
{
    unsigned int i=0;
    for(i = 0; i < data_cnt; i++)
    {
        axi_1553b_reg_read(DSP1553_MEMORY_ADDRESS, BC_MSGBLOCK_OFFSET(msg_index) + offsetof(struct DSP_1553_BC_Message_Block, DATA) + i * 4, (uint32_t *)&data[i]);
    }
}

// 1553B BC发送数据
void b1553_bc_send(unsigned int msg_cnt)
{
    axi_1553b_reg_write(DSP1553_MEMORY_ADDRESS, BC_MEM_OFFSET(MESSAGE_COUNT), 0xffff - msg_cnt);
    axi_1553b_reg_write(DSP1553_REG_ADDRESS, REG_OFFSET(SRR_STACK_ADDR_Reg), (0x1 << 1));
}