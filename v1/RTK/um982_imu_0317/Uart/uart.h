/*
 * uart.h
 *
 *  Created on: 2024-7-3
 *      Author: Administrator
 */

#ifndef UART_H_
#define UART_H_

union uart_cfg_reg {
	volatile unsigned int all;
	struct {
		volatile unsigned int ir_exnoexpty         :1;       // 0
		volatile unsigned int ir_txempty           :1;       // 1
		volatile unsigned int ir_rxfifo_altull     :1;       // 2
		volatile unsigned int ir_txfifo_altull     :1;       // 3
		volatile unsigned int databit              :4;       // 4-7
		volatile unsigned int parity               :2;       // 8-9
		volatile unsigned int 	                   :1;       // 10
		volatile unsigned int stop_bit             :1;       // 11
		volatile unsigned int 		               :1;       // 12
		volatile unsigned int 					   :1;       // 13   超时中断使能位
		volatile unsigned int 		               :1;       // 14
		volatile unsigned int enable               :1;       // 15
		volatile unsigned int                      :16;      // 16-31
	};
};

union uart_sta_reg {
	volatile unsigned int all;
	struct {
		volatile unsigned int rxfifo_noempty		:1;
		volatile unsigned int txfifo_empty			:1;
		volatile unsigned int rxfifo_altull			:1;
		volatile unsigned int txfifo_altull			:1;
		volatile unsigned int 						:4;
		volatile unsigned int 						:8;
		volatile unsigned int 						:8;
		volatile unsigned int 						:8;
	};
};

struct uart_regs {
	union uart_cfg_reg	uart_cfg;
	volatile unsigned int uart_brate;
	volatile unsigned int uart_tx_data;
	volatile unsigned int uart_rx_data;
	volatile unsigned int uart_rx_flag_cnt;
	union uart_sta_reg	uart_sta;
};


// void uart_init(unsigned char inst_num, unsigned int baudrate,
// 		unsigned char stop_bits, unsigned char parity);
// char uart_read(int fd, unsigned char inst_num);
// void uart_send(int fd, unsigned char inst_num, char send_data);
// int uart_send_datas(int fd, unsigned char inst_num, char *send_data, unsigned int length);
// int uart_send_str(int fd, unsigned char inst_num, const char *send_data);
// int uart_read_datas(int fd, unsigned char inst_num, char *recv_data, unsigned int length);
// char uart_is_rx_fifo_noempty(int fd, unsigned char inst_num);
// char uart_is_tx_fifo_empty(int fd, unsigned char inst_num);
// void uart_set_trigdepth(unsigned char inst_num, unsigned int depth);

// void UartDriverHandler(void *CallbackRef);
// #define BaseAddr	(0x00020000)
#define Address_CTRL_REG		(0x0)
#define Address_Brate_REG		(0x4)
#define Address_TXFIFO			(0x8)
#define Address_RXFIFO			(0xc)
#define Address_RX_FLAG_CNT		(0x10)
#define Address_STAT_REG		(0x14)

#define Intr_Enable                (1)
#define Intr_Disable               (0)
extern void UartWrite(int fd, unsigned char inst_num,unsigned int Offset_Addr,unsigned int Data);
extern void UartRead(int fd, unsigned char inst_num,unsigned int *Store,unsigned int Offset_Addr);
// extern void UartLiite_SendByte(int fd, unsigned char inst_num,unsigned char u8Data);
// extern unsigned char UartLiite_ReadByte(int fd, unsigned char inst_num);
// extern void UartLiite_Init(int fd, unsigned char inst_num);
// extern int UartLite_Intr_Set(int fd, unsigned char inst_num, unsigned char Intr_Val);
extern void uart_init(int fd, unsigned char inst_num, unsigned int baudrate,
		unsigned char stop_bits, unsigned char parity);
extern void uart_set_trigdepth(int fd, unsigned char inst_num, unsigned int depth);
extern char uart_is_rx_fifo_noempty(int fd, unsigned char inst_num);
extern char uart_is_tx_fifo_empty(int fd, unsigned char inst_num);
extern char uart_read(int fd, unsigned char inst_num);
extern void uart_send(int fd, unsigned char inst_num, char send_data);
extern int uart_send_datas(int fd, unsigned char inst_num, char *send_data, unsigned int length);
extern int uart_send_str(int fd, unsigned char inst_num, char *send_data);
extern int uart_read_datas(int fd, unsigned char inst_num, char *recv_data, unsigned int length);
#endif /* UART_H_ */
