#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <string.h>
#include "int.h"
#include "uart.h"
#include "um982_driver.h"
#include "um982.h"
#include "imu614e.h"
#include "position_algorithms.h"
#include "RS422.h"
#include "imc.h"
/************************** Variable Definitions *****************************/
//////////////////////////全局变量申明///////////////////////////////////
extern struct trans_info reg_info_wd;
extern struct trans_info reg_info_422;
extern struct trans_info reg_info_imu;
extern volatile int Interrupt_422_flag;
extern volatile int intr_422_count;
extern volatile int Interrupt_imu_flag;
extern volatile int intr_imu_count;
////////////////////////////////////////////////////////////////////////
//////////////////////////全局变量定义///////////////////////////////////
int fd = 0,fd_WD = 0,fd_422,fd_IMU;
volatile int g_quit_flag = 0;
volatile int Interrupt_wd_flag = 0;
volatile int intr_wd_count = 0;
GnssDriver driver = {.uart_id = -1};
GnssRecvData nmea_data;

const char* fifo_path = "/tmp/rtcm_fifo";
const char* nmea_out_fifo_path = "/tmp/um982_nmea_fifo";
int fd_rtcm = -1; // 读取RTCM的管道
int fd_nmea_pipe = -1;  // 输出NMEA的管道
////////////////////////////////////////////////////////////////////////
// 自定义SIGINT处理函数：设置退出标志
void g_quit_handler(int sig) {
    printf("ready to exit...%d\n",sig);
    g_quit_flag = 1; // 设置退出标志，让主循环正常退出
}


int main()
{
	int Status;
	fd = open("/dev/pcie_bar_test", O_RDWR);
	fd_422 = open(DEV_PATH_422, O_RDWR);
	if (fd_422 < 0) {
		perror("opne device failed\n");
		exit(EXIT_FAILURE);
    }
	fd_WD = open(DEV_PATH_WD, O_RDWR);
    if (fd_WD < 0) {
        perror("opne device failed\n");
        exit(EXIT_FAILURE);
    }
	fd_IMU = open(DEV_PATH_IMU, O_RDWR);
	if (fd_IMU < 0) {
		perror("opne device failed\n");
		exit(EXIT_FAILURE);
    }
	//////////////um982_5G////////////////////////////////
    ssize_t bytes_read;
    unsigned char buffer[4096]; // 缓冲区
    int retry_delay_us = 100 * 1000; // 无数据时休眠100ms
    int reconnect_delay_s = 3; // 连接断开后重试等待3秒

    // 1. 设置信号处理
    printf("RTCM数据抓取（非阻塞模式）...\n");
	///////////////////////////////////////////////////////
	imu614e_init(fd);
	printf("imu init end.\n");
	signal(SIGINT, g_quit_handler);
	signal(SIGPIPE,SIG_IGN);
	InterruptInit(fd_422,fd_WD,fd_IMU);
    um982_gnss_init(UM982_UART_INST_NUM);
	// uart_init(fd,RS422_UART_INST_NUM,115200,1,0);
	// uart_set_trigdepth(fd,RS422_UART_INST_NUM,1);
	// uart_send_str(fd,RS422_UART_INST_NUM,"Hellow World\r");
	//////////////////////////////////////
	fd_nmea_pipe = open(nmea_out_fifo_path, O_WRONLY | O_NONBLOCK);
	if (fd_nmea_pipe < 0) 
	{
		perror("无法打开NMEA输出管道");
	// 可以选择继续运行，只是不转发NMEA数据
	} 
	else 
	{
		// printf("成功打开NMEA输出管道：%s\n", nmea_out_fifo_path);
	}
	/////////////////////////////////////
	while (!g_quit_flag)
	{
		if(-1==um982_gnss_process(UM982_UART_INST_NUM))
		{
			printf("准备退出\n");
			break;
		}
		RS422_rx_process(fd);
		if (Interrupt_imu_flag==1) 
		{
			Interrupt_imu_flag = 0;
			// printf("RX Get Data\n");
			imu614e_rx_process(fd);
		}	
		imu614e_process();

		/////////////////////////////////////////////////
		if (fd_rtcm < 0) 
		{
            fd_rtcm = open(fifo_path, O_RDONLY | O_NONBLOCK);
            if (fd_rtcm < 0)
			{
                perror("打开管道失败");
                // fprintf(stderr, "将在 %d 秒后重试...\n", reconnect_delay_s);
                sleep(reconnect_delay_s);
                continue; // 返回循环开始，尝试重新打开
            } else 
			{
                // printf("成功打开管道：%s\n", fifo_path);
            }
        }
		// 2.2 尝试读取数据
        bytes_read = read(fd_rtcm, buffer, sizeof(buffer));
        
        if (bytes_read < 0) 
		{
            // 读取发生错误
            if (errno == EAGAIN || errno == EWOULDBLOCK) 
			{
                // 这是非阻塞模式下的预期情况：当前没有数据可读
                // 可以进行其他后台任务，这里简单休眠以降低CPU占用
                usleep(retry_delay_us);
                continue;
            } 
			else if (errno == EBADF || errno == EIO) 
			{
                // 文件描述符或I/O发生严重错误，需要关闭并重试
                perror("读取发生严重错误，将关闭管道重试");
                close(fd_rtcm);
                fd_rtcm = -1;
                continue;
            } 
			else 
			{
                // 其他未预期的错误
                perror("读取管道时发生未知错误");
                break; // 或根据策略决定是退出还是重试
            }
        } 
		else if (bytes_read == 0) 
		{
            // EOF: 写入端已关闭连接
            // printf("数据流结束（写端关闭）。\n");
            close(fd_rtcm);
            fd_rtcm= -1;
            // printf("等待 %d 秒后尝试重新连接...\n", reconnect_delay_s);
            // sleep(reconnect_delay_s);
            continue;
        } 
		else 
		{
            // 2.3 成功读取到数据
            printf("收到 %ld 字节RTCM数据。\n", bytes_read);
            
            // 调用您的驱动写入函数
            // 注意：请确保您的 write_to_um982_driver 函数能正确处理二进制数据
            int ret = uart_send_datas(fd,UM982_UART_INST_NUM,buffer,bytes_read);
            if (ret < 0) 
			{
                fprintf(stderr, "警告：写入UM982驱动失败！错误码：%d\n", ret);
                // 此处可根据策略决定是否继续，例如重试、丢弃或退出
            }
        }
    }
	printf("intr_422_count = %d\n",intr_422_count);
	printf("intr_wd_count = %d\n",intr_wd_count);
	printf("intr_imu_count = %d\n",intr_imu_count);
	// 3. 清理资源
    if (fd_rtcm >= 0) 
	{
		printf("正在关闭管道并退出...\n");
        close(fd_rtcm);
    }
	 if (fd_nmea_pipe >= 0) 
	{
		printf("正在关闭NMEA输出管道并退出...\n");
        close(fd_nmea_pipe);
    }
	close(fd);
	ioctl(fd_WD, IOCTL_GPIO_IRQ_UNREG, &reg_info_wd.gpio_num);
	close(fd_WD);
	ioctl(fd_422, IOCTL_GPIO_IRQ_UNREG, &reg_info_422.gpio_num);
	close(fd_422);
	ioctl(fd_IMU, IOCTL_GPIO_IRQ_UNREG, &reg_info_imu.gpio_num);
	close(fd_IMU);
    return 0;
}

