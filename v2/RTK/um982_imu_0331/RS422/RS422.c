#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include "imu614e.h"
#include "position_algorithms.h"
#include "int.h"
void RS422_rx_process(int fd);

//////////////////////////全局变量定义///////////////////////////////////
volatile int Interrupt_422_flag = 0;
volatile int intr_422_count = 0;
////////////////////////////////////////////////////////////////////////
void RS422_rx_process(int fd)
{
	unsigned int ByteCnt = 0;
	if (Interrupt_422_flag==1) {
		Interrupt_422_flag = 0;
		while (1==uart_is_rx_fifo_noempty(fd,RS422_UART_INST_NUM)) {
		unsigned char byte = uart_read(fd,RS422_UART_INST_NUM);
		intr_422_count++;
		printf("byte = 0x%x\n",byte);
		ByteCnt++;
		}
	}	
}
void interrupt_422(int signum)
{
	Interrupt_422_flag=1;
}

