#include "uart_429.h"
#include <string.h>
#include <stdio.h>
#include <unistd.h>

/**
 * @brief ARINC429驱动使用示例
 * 展示了如何初始化设备、发送数据和接收数据
 */
int main(void)
{
    uart429_device_t arinc_device;  /* 设备控制结构体 */
    arinc429_frame_t rx_frame, tx_frame;
    uint8_t raw_buffer[20];
    
    printf("uart 429 driver example started.\n");
    /* 初始化设备结构体 */
    arinc_device.fd = -1;
    strcpy(arinc_device.device_path, "/dev/ttyS3");  /* 设置串口设备路径 */
    
    /* 初始化设备，使用100kbps波特率 */
    int ret = uart429_init(&arinc_device, 0, 1);

    usleep(50000);

    while (uart429_is_data_ready(&arinc_device)) {

        int raw_bytes = uart429_read_raw_data(&arinc_device, raw_buffer, 1);
        if (raw_bytes > 0) {
            for (int i = 0; i < raw_bytes; i++) {
                printf("%c", raw_buffer[i]);
                if ((i + 1) % 80 == 0) {
                    printf("\n");
                }
            }
        } else if (raw_bytes == 0) {
            // printf("No raw data received (timeout)\n");
        } else {
            fprintf(stderr, "uart429_read_raw_data failed: %d\n", raw_bytes);
        }
    }
    printf("\n");

    unsigned int send_check_sum = 0;
    for (unsigned int i = 0; i < 300; i++) {
        printf("[%u] Sending ARINC429 data...\n", i);
        /* 发送ARINC429数据：标签0x10，数据0x123456，SDI=1，SSM=3 */
        tx_frame.label = 0x39;
        tx_frame.data = 0x11111 + i;
        tx_frame.sdi = 3;
        tx_frame.ssm = 1;
        ret = uart429_send_data(&arinc_device, tx_frame.label, tx_frame.data, tx_frame.sdi, tx_frame.ssm);
        if (ret != 0) {
            fprintf(stderr, "uart429_send_data failed: %d (0=success, -1=invalid param)\n", ret);
        }
        send_check_sum += tx_frame.data;
        usleep(20000);
    }

    unsigned int receive_count = 0, receive_check_sum = 0;
    while (1) {
        int ready = uart429_is_data_ready(&arinc_device);
                if (ready > 0) {
                    ret = uart429_receive_data(&arinc_device, &rx_frame, 1000);
                    if (ret == 0) {
                        /* 处理接收到的数据 */
                        /* 示例：可以访问rx_frame.label、rx_frame.data等字段 */
                        printf("Successfully received ARINC429 data\n");
                        printf("[%u] Label: 0x%02x, Data: 0x%06x, SDI: %d, SSM: %d\n",
                            receive_count, rx_frame.label, rx_frame.data, rx_frame.sdi, rx_frame.ssm);
                        receive_check_sum += rx_frame.data;
                    } else {
                        switch (ret) {
                            case -1:
                                fprintf(stderr, "uart429_receive_data failed: invalid parameter (-1)\n");
                                break;
                            case -2:
                                fprintf(stderr, "uart429_receive_data failed: timeout (-2)\n");
                                break;
                            case -3:
                                fprintf(stderr, "uart429_receive_data failed: command header error (-3)\n");
                                break;
                            case -4:
                                fprintf(stderr, "uart429_receive_data failed: parity/checksum error (-4)\n");
                                break;
                            default:
                                fprintf(stderr, "uart429_receive_data failed: unknown error (%d)\n", ret);
                                break;
                        }
                    }
                } else if (ready == 0) {
                    // printf("No ARINC429 data received\n");
                } else {
                    fprintf(stderr, "uart429_is_data_ready returned error: %d\n", ready);
                }
            usleep(100000);

            if (receive_count++ >= 300) {
                break;
            }
        }
    
        printf("Send check sum: 0x%08x\n", send_check_sum);
        printf("Receive check sum: 0x%08x\n", receive_check_sum);
        printf("\n");
    return 0;
}