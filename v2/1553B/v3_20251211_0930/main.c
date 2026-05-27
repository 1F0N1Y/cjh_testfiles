#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include "pcie_wr.h"
#include "1553.h"

#define RT_MODE     1
#define BC_MODE     0

unsigned short b1553_send_data[32];

int main()
{
    int fd;
    
    fd = open("/dev/pcie_bar_test", O_RDWR);
    if (fd < 0) 
    {
        perror("Failed to open device");
        return -1;
    }
    
    axi_1553b_init_pcie_fd(fd);

#if RT_MODE
{
    unsigned int rt_addr;
    rt_addr = 5;
	b1553_rt_init(rt_addr, B1553_INT_END_OF_MESSAGE | B1553_INT_BC_END_OF_FRAME);	// 初始化1553B为RT

    for (unsigned int i = 0; i < sizeof(b1553_send_data) / sizeof(b1553_send_data[0]); i++) {
		b1553_send_data[i] = 0x1234 + i;
	}

	b1553_rt_write(1, b1553_send_data, sizeof(b1553_send_data) / sizeof(b1553_send_data[0]));

    while (1) {
        if (b1553_get_msg_num() > 0) {
            B1553_RT_MSG msg;
            if (b1553_rt_read_next_msg(&msg) == 0) {
                unsigned int data_len;

                data_len = msg.order_word.bit.data_word_count_mode_code;
                if (data_len == 0) {
                    data_len = 32;
                }

                // 处理接收到的消息
                printf("Received message with status word: 0x%08X\n", msg.status_word.all);
                printf("Timer label word: 0x%04X\n", msg.timer_lable_word);
                printf("Data point word: 0x%04X\n", msg.data_point_word);
                printf("Order word: 0x%08X\n", msg.order_word.all);
                printf("Data: ");
                for (unsigned int i = 0; i < data_len; i++) { 
                    printf("0x%04X\t", msg.data[i]);
                }
                printf("\n");
            }
        }
    }
}
#endif

#if BC_MODE
{
    uint32_t msg_index = 0;
    uint16_t b1553_send_data[32], b1553_recv_data[32];

    for (unsigned int i = 0; i < sizeof(b1553_send_data) / sizeof(b1553_send_data[0]); i++) {
        b1553_send_data[i] = 0x6666 + i;
        b1553_recv_data[i] = 0;
    }

    b1553_bc_init();

    b1553_bc_tra_write(msg_index++, 0, BUS_A, B1553_BC_CTRL_BC2RT, 5, 1, 16, RT_RECV_DATA, b1553_send_data);
    b1553_bc_send(msg_index);
    usleep(100000);

    msg_index = 0;
    b1553_bc_tra_write(msg_index++, 0, BUS_A, B1553_BC_CTRL_RT2RT, 5, 1, 16, RT_SEND_DATA, b1553_send_data);
    b1553_bc_send(msg_index);
    usleep(100000);

    b1553_bc_tra_read(0, 16 + 3, b1553_recv_data);

    printf("Received data:\n");
    for (unsigned int i = 0; i < 16 + 3; i++) {
        printf("0x%04X\t", b1553_recv_data[i]);
    }
    printf("\n");

    printf("BC operations completed.\n");
}

#endif


}