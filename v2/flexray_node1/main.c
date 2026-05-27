#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include "pcie_wr.h"
#include "int.h"

#include <time.h>

#include "Fr_UNIFIED.h"
#include "Fr_UNIFIED_cfg.h"
#include "Fr_UNIFIED_types.h"

void CC_interrupt_timer_1();
void CC_interrupt_cycle_start();

extern struct trans_info reg_info;

extern int t_GIFER[16];
extern int t_PIFR0[16];
extern int t_PIFR1[16];

uint16 rx_data_1[60] = {0x0};
uint16 rx_data_2[60] = {0x0};
uint16 rx_data_3[60] = {0x0};
uint16 rx_data_4[60] = {0x0};
uint16 rx_data_5[60] = {0x0};
uint16 rx_data_6[60] = {0x0};
uint16 rx_data_length = 0;
uint16 rx_status_slot = 0;
uint16 tx_data_1[60] = {0};
int cnt_rx[20]={0};
int cnt_tx[20]={0};


uint16 tx1=0,tx2=0;

Fr_tx_MB_status_type tx_return_value;
Fr_tx_status_type tx_status;

unsigned int addr[0x200]={0};

volatile int g_quit_flag = 0;

int tx_cnt = 0;
int intc_cnt = 0;
void interrupt_flexray()
{
    Fr_interrupt_handler();
    intc_cnt++;
}

// 自定义SIGINT处理函数：设置退出标志
void g_quit_handler(int sig) {
    int i;
    printf("ready to exit...%d\n",sig);
    g_quit_flag = 1; // 设置退出标志，让主循环正常退出

    /**********DEGUG****************/
    // printf("t_GIFER[14] = %d\n", t_GIFER[14]);
    // printf("t_GIFER[15] = %d\n", t_GIFER[15]);

    for(i=0; i<16; i++)
    {
        printf("t_GIFER[%d] = %d\n", i, t_GIFER[i]);
    }
    printf("\n");

    for(i=0; i<16; i++)
    {
        printf("t_PIFR0[%d] = %d\n", i, t_PIFR0[i]);
    }
    // printf("\n");
    // for(i=0; i<16; i++)
    // {
    //     printf("t_PIFR1[%d] = %d\n", i, t_PIFR1[i]);
    // }
    // printf("**************\n");
    // for(i=0; i<interrupt_handler_cnt+1; i++)
    // {
    //     printf("GIFER_val[%03d] = 0x%08x,PIFR0_val[%03d] = 0x%08x\n", i, GIFER_val[i], i, PIFR0_val[i]);
    // }

    printf("\n接收数据计数\n");
    for(i=0; i<16; i++)
    {
        printf("cnt_rx[%d] = %d\n", i, cnt_rx[i]);
    }

    printf("\n发送数据计数\n");
    for(i=0; i<16; i++)
    {
        printf("cnt_tx[%d] = %d\n", i, cnt_tx[i]);
    }
    printf("\n");
    printf("intc_cnt = %d\n", intc_cnt);
    // printf("tx_cnt = %d\n", tx_cnt);
}

void read_allReg()
{
	int i;
	for(i=0; i<0x100; i++)
	{
		addr[i] = FLEXRAY_READ_MEM_UINT32(0x00080000+i*4);
        printf("addr 0x%08x, value 0x%08x.\n", 0x00080000+i*4, addr[i]);
	}
}

#define  INTC_FLEXRAY    0

int main(void)
{  
    uint32 i = 0x0;
    int fd, fd_IMU;

    for(i=0; i<T_CNT; i++)
    {
        GIFER_val[i] = 0xffffffff;
    }

    printf("flexray!!!!!!!!!!\n");
    printf("intc_cnt = %d\n", intc_cnt);
    // exit(0);
    
    fd = open("/dev/pcie_bar_test", O_RDWR);
    if (fd < 0) 
    {
      perror("Failed to open device");
      return -1;
    }
#if INTC_FLEXRAY
 	// 打开设备1
    fd_IMU = open(DEV_PATH, O_RDWR);
    if (fd_IMU < 0) {
        perror("opne device failed\n");
        exit(EXIT_FAILURE);
    }
	signal(SIGINT, g_quit_handler);

	InterruptInit(fd_IMU);
#endif

    flexary_init_pcie_fd(fd);
    unsigned int addr = 0, value;
    addr = 0x00080000;
    value = FLEXRAY_READ_MEM_UINT32(addr+FrMVR);
    printf("addr 0x%08x, value 0x%08x.\n", addr+FrMVR, value);
    value = FLEXRAY_READ_MEM_UINT32(addr+FrPIDR);
    printf("addr 0x%08x, value 0x%08x.\n\n", addr+FrPIDR, value);

    soft_reset();
    // Fr_reset_protocol_engine();
    printf("**************************\n\n");
#if 0//INTC_FLEXRAY
    while (!g_quit_flag)
    {
    }
    printf("ioctl()\n");
    ioctl(fd_IMU, IOCTL_GPIO_IRQ_UNREG, &reg_info.gpio_num);
#endif  
#if 0  //DEBUG
    addr = 0x00081000;
    for(i=0; i<5; i++)
    {
        value = FLEXRAY_READ_MEM_UINT32(addr+i*4);
        printf("addr 0x%08x, value 0x%08x.\n", addr+i*4, value);
    }

    for(i=0; i<5; i++)
    {
    	FLEXRAY_WRITE_MEM_UINT32(addr+i*4, 0x1111*(i+1));
    }
    printf("\n");

    for(i=0; i<5; i++)
    {
        value = FLEXRAY_READ_MEM_UINT32(addr+i*4);
        printf("addr 0x%08x, value 0x%08x.\n", addr+i*4, value);
    }


#endif

    for(i=0; i<60; i++)
    {
    	tx_data_1[i] = i+1;
    }

    Fr_wakeup_state_type wakeup_status = FR_WAKEUPSTATE_UNDEFINED;     // Current wakeup status

    flexray_init(FR_Bit_Rate_10M);
    #if 0   //DEBUG
        // read_allReg();
        addr = 0x0008018; //Message Buffer Data Size Register (MBDSR)
        value = FLEXRAY_READ_MEM_UINT32(addr);
        printf("addr 0x%08x, value 0x%08x.\n", addr, value);

        FLEXRAY_WRITE_MEM_UINT32(addr, 0x1111);
        value = FLEXRAY_READ_MEM_UINT32(addr);
        printf("addr 0x%08x, value 0x%08x.\n", addr, value);

                

        addr = 0x000801C; //Message Buffer Segment Size and Utilization Register (MBSSUTR)
        value = FLEXRAY_READ_MEM_UINT32(addr);
        printf("addr 0x%08x, value 0x%08x.\n", addr, value);

        FLEXRAY_WRITE_MEM_UINT32(addr, 0x2222);
        value = FLEXRAY_READ_MEM_UINT32(addr);
        printf("addr 0x%08x, value 0x%08x.\n", addr, value);
        while(1);
    #endif
    Fr_timers_init(&Fr_timers_cfg_00_ptr[0]);
    Fr_set_protocol_0_IRQ_callback(&CC_interrupt_timer_1, FR_TIMER_1_EXPIRED_IRQ);
    Fr_set_protocol_0_IRQ_callback(&CC_interrupt_cycle_start, FR_CYCLE_START_IRQ);
    Fr_enable_interrupts((FR_MODULE_IRQ | FR_PROTOCOL_IRQ), (FR_CYCLE_START_IRQ | FR_TIMER_1_EXPIRED_IRQ), 0);

    // Leave FR_POCSTATE_CONFIG state
    Fr_leave_configuration_mode();
    // Retrieve the wakeup state
    wakeup_status = Fr_get_wakeup_state();
    printf("Fr_get_wakeup_state\n");
    // Check whether a wakeup pattern has been received
    if(wakeup_status == FR_WAKEUPSTATE_UNDEFINED)
    {
        Fr_send_wakeup();
    }
    while(Fr_get_POC_state() != FR_POCSTATE_READY);  // Wait till the FR CC is not in the FR_POCSTATE_READY
    // Initialize startup
    Fr_start_communication();
    printf("Fr_start_communication\n");
    // while(1);
    while(Fr_get_POC_state() != FR_POCSTATE_NORMAL_ACTIVE);  // Wait till the FR CC is not in the FR_POCSTATE_NORMAL_ACTIVE
    printf("POC:normal active\n");

    Fr_start_timer(FR_TIMER_T1);                    // Start Timer T1
    Fr_transmit_data(0, &tx_data_1[0], 16);
    Fr_transmit_data(1, &tx_data_1[0], 16);
    Fr_transmit_data(2, &tx_data_1[0], 16);
    Fr_transmit_data(3, &tx_data_1[0], 16);
    Fr_transmit_data(11, &tx_data_1[0], 40);
    Fr_transmit_data(12, &tx_data_1[0], 50);
    while (!g_quit_flag)
    {

        //发送
        // CC_interrupt_cycle_start();

        //接收
        // CC_interrupt_timer_1();

        // Fr_interrupt_handler1(intc_cnt);
    }

    ioctl(fd_IMU, IOCTL_GPIO_IRQ_UNREG, &reg_info.gpio_num);
    printf("ioctl!!!!!!!!!!!!!!!!!!!!!!!!!11\n");

    return 0;
}

/************************************************************************************
 * Function name:    CC_interrupt_cycle_start
 * Description:      Interrupt routine, called when cycle start generates interrupt
 *
 * Function arguments:
 *                   None
 *
 * Return value:
 *                   None
 *************************************************************************************/
void CC_interrupt_cycle_start()
{
//    uint16 tx_data_1[60] = {0x0};
    Fr_tx_status_type tx_status;
    Fr_tx_MB_status_type tx_return_value;
    uint8 current_cycle = 0;
    uint16 current_macrotick = 0;
    Fr_get_global_time(&current_cycle,&current_macrotick);
    tx_data_1[0] = current_cycle;
    tx_data_1[1] = current_macrotick;
    // tx_data_1[0] = tx1++;
    // tx_data_1[1] = tx1++;
    tx_status = Fr_check_tx_status(0);
    if(tx_status == FR_TRANSMITTED)
    {
        tx_return_value =  Fr_transmit_data(0, &tx_data_1[0], 16);
        cnt_tx[0]++;
    }
    tx_status = Fr_check_tx_status(1);
    if(tx_status == FR_TRANSMITTED)
    {
        tx_return_value =  Fr_transmit_data(1, &tx_data_1[0], 16);
        cnt_tx[1]++;
    }
    tx_status = Fr_check_tx_status(2);
    if(tx_status == FR_TRANSMITTED)
    {
        tx_return_value =  Fr_transmit_data(2, &tx_data_1[0], 16);
        cnt_tx[2]++;
    }
    tx_status = Fr_check_tx_status(3);
    if(tx_status == FR_TRANSMITTED)
    {
        tx_return_value =  Fr_transmit_data(3, &tx_data_1[0], 16);
        cnt_tx[3]++;
    }
    tx_status = Fr_check_tx_status(11);
    if(tx_status == FR_TRANSMITTED)
    {
        tx_return_value =  Fr_transmit_data(11, &tx_data_1[0], 40);
        cnt_tx[11]++;
    }
    tx_status = Fr_check_tx_status(12);
    if(tx_status == FR_TRANSMITTED)
    {
        tx_return_value =  Fr_transmit_data(12, &tx_data_1[0], 50);
        cnt_tx[12]++;
    }
}

/************************************************************************************
 * Function name:    CC_interrupt_timer_1
 * Description:      Interrupt routine, called when absolute timer 1 generates interrupt
 *
 * Function arguments:
 *                   None
 *
 * Return value:
 *                   None
 *************************************************************************************/
void CC_interrupt_timer_1()
{
//    uint16 rx_data_1[60] = {0x0};
//    uint16 rx_data_2[60] = {0x0};
//    uint16 rx_data_3[60] = {0x0};
//    uint16 rx_data_4[60] = {0x0};
//    uint16 rx_data_5[60] = {0x0};
//    uint16 rx_data_6[60] = {0x0};
//    uint16 rx_data_length = 0;
//    uint16 rx_status_slot = 0;
    Fr_rx_status_type rx_status;            // Variable to determine if a frame has been received
    Fr_rx_MB_status_type rx_return_value;            // Variable used for storing of the return values
    rx_status = Fr_check_rx_status(4);
    if(rx_status == FR_RECEIVED)
    {
        rx_return_value = Fr_receive_data(4, &rx_data_1[0], &rx_data_length, &rx_status_slot);
        cnt_rx[4]++;
    }
    rx_status = Fr_check_rx_status(5);
    if(rx_status == FR_RECEIVED)
    {
        rx_return_value = Fr_receive_data(5, &rx_data_2[0], &rx_data_length, &rx_status_slot);
        // printf("rx_data_2[0]=%d\n", rx_data_2[0]);
        cnt_rx[5]++;
    }
    rx_status = Fr_check_rx_status(6);
    if(rx_status == FR_RECEIVED)
    {
        rx_return_value = Fr_receive_data(6, &rx_data_3[0], &rx_data_length, &rx_status_slot);
        cnt_rx[6]++;
    }
    rx_status = Fr_check_rx_status(7);
    if(rx_status == FR_RECEIVED)
    {
        rx_return_value = Fr_receive_data(7, &rx_data_4[0], &rx_data_length, &rx_status_slot);
        cnt_rx[7]++;
    }
    rx_status = Fr_check_rx_status(13);
    if(rx_status == FR_RECEIVED)
    {
        rx_return_value = Fr_receive_data(13, &rx_data_5[0], &rx_data_length, &rx_status_slot);
        cnt_rx[13]++;
    }
    rx_status = Fr_check_rx_status(14);
    if(rx_status == FR_RECEIVED)
    {
        rx_return_value = Fr_receive_data(14, &rx_data_6[0], &rx_data_length, &rx_status_slot);
        cnt_rx[14]++;
    }
}
