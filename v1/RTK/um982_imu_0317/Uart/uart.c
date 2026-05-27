/*
 * uart.c
 *
 *  Created on: 2024-7-3
 *      Author: Administrator
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <string.h>
#include "uart.h"
struct pcie_rw_request {
        unsigned int offset;
        unsigned int value;
        int is_write;   // 0:read 1:write
};
void UartWrite(int fd, unsigned char inst_num,unsigned int Offset_Addr,unsigned int Data)//向地址为Address的存储单元存写入数据Data
{
	struct pcie_rw_request req;
	int ret;
	unsigned int BaseAddr = 0x00020000 + inst_num * 0x4000;
	memset(&req, 0, sizeof(req));
	req.offset = BaseAddr+Offset_Addr;
	req.value = Data;
	ret = write(fd, &req, sizeof(req));
	if (ret == sizeof(req)) {
			//  printf("Write to offset 0x%08x: 0x%08x\n", req.offset, req.value);
	} else {
			perror("Write failed\n");
	}
}
void UartRead(int fd, unsigned char inst_num,unsigned int *Store,unsigned int Offset_Addr)//把地址为Address的数据存贮在指针Store指向的地址
{
	struct pcie_rw_request req;
	int ret;
	unsigned int BaseAddr = 0x00020000 + inst_num * 0x4000;
	req.offset = BaseAddr+Offset_Addr;
	ret = read(fd, &req, sizeof(req));
	if (ret == sizeof(req)) {
		// / if(req.offset == 0x00024000)
		// {
		// 	printf("Read from offset 0x%08x: 0x%08x\n", req.offset, req.value);
		// }
			// printf("Read from offset 0x%08x: 0x%08x\n", req.offset, req.value);
	} else {
			perror("Read failed\n");
	}
	*Store = req.value;
}

int uart_read_datas(int fd, unsigned char inst_num, char *recv_data, unsigned int length)
{
	unsigned int i = 0;

	while (uart_is_rx_fifo_noempty(fd,inst_num) && i < length) {
		recv_data[i++] = uart_read(fd,inst_num);
	}

	return i;
}


struct uart_regs	uart_reg[3] = {};

void uart_init(int fd, unsigned char inst_num, unsigned int baudrate,
		unsigned char stop_bits, unsigned char parity)
{
	printf("ready to init\n");
	uart_reg[inst_num].uart_cfg.databit = 8;
	uart_reg[inst_num].uart_cfg.parity = parity;
	uart_reg[inst_num].uart_cfg.stop_bit = stop_bits - 1;
	uart_reg[inst_num].uart_brate = (125000000 / baudrate) & 0xFFFF;
	uart_reg[inst_num].uart_cfg.enable = 1;
	UartWrite(fd,inst_num,Address_CTRL_REG,uart_reg[inst_num].uart_cfg.all);
	UartWrite(fd,inst_num,Address_Brate_REG,uart_reg[inst_num].uart_brate);
}

void uart_set_trigdepth(int fd, unsigned char inst_num, unsigned int depth)
{
	uart_reg[inst_num].uart_rx_flag_cnt = depth;
	uart_reg[inst_num].uart_cfg.ir_rxfifo_altull = 1;
	UartWrite(fd,inst_num,Address_CTRL_REG,uart_reg[inst_num].uart_cfg.all);
	UartWrite(fd,inst_num,Address_RX_FLAG_CNT,uart_reg[inst_num].uart_rx_flag_cnt);
}

char uart_is_rx_fifo_noempty(int fd, unsigned char inst_num)
{
    UartRead(fd,inst_num,&(uart_reg[inst_num].uart_sta.all),Address_STAT_REG);
	//  printf("uart_reg[inst_num].uart_sta.rxfifo_altull = %x\n",uart_reg[inst_num].uart_sta.rxfifo_altull);
	return uart_reg[inst_num].uart_sta.rxfifo_altull;
}

char uart_is_tx_fifo_empty(int fd, unsigned char inst_num)
{
	UartRead(fd,inst_num,&(uart_reg[inst_num].uart_sta.all),Address_STAT_REG);
	return uart_reg[inst_num].uart_sta.txfifo_empty;
}

char uart_read(int fd, unsigned char inst_num)
{

	UartRead(fd,inst_num,&(uart_reg[inst_num].uart_rx_data),Address_RXFIFO);
	return (char)uart_reg[inst_num].uart_rx_data;
}

void uart_send(int fd, unsigned char inst_num, char send_data)
{
	uart_reg[inst_num].uart_tx_data = send_data;
	UartWrite(fd,inst_num,Address_TXFIFO,uart_reg[inst_num].uart_tx_data);
}

int uart_send_datas(int fd, unsigned char inst_num, char *send_data, unsigned int length)
{
	unsigned int time_cnt, i = 0;
	int ret = -1;

	while (i < length) {
		time_cnt = 0;
		while (!uart_is_tx_fifo_empty(fd,inst_num) && time_cnt++ < 100000000);
		if (time_cnt >= 100000000) {
			ret = -1;
			break;
		}
		uart_reg[inst_num].uart_tx_data = send_data[i++];
		UartWrite(fd,inst_num,Address_TXFIFO,uart_reg[inst_num].uart_tx_data);
		ret = i;
	}

	return ret;
}

int uart_send_str(int fd, unsigned char inst_num, char *send_data)
{
	unsigned int time_cnt, i = 0;
	int ret = -1;

	while (send_data[i] != '\0') {
		time_cnt = 0;
		while (!uart_is_tx_fifo_empty(fd,inst_num) && time_cnt++ < 100000000);
		if (time_cnt >= 100000000) {
			ret = -1;
			break;
		}
		uart_reg[inst_num].uart_tx_data = send_data[i++];
		UartWrite(fd,inst_num,Address_TXFIFO,uart_reg[inst_num].uart_tx_data);
		ret = i;
	}

	return ret;
}

