/**
 * ZY-UART429-S ARINC429 Transceiver Driver
 * 适用于裸机系统的驱动程序
 * 基于ZY-UART-S-en.pdf和ARINC429总线规范.pdf
 */

#include <stdint.h>
#include <stdbool.h>

/* 硬件相关定义 */
#define UART_BAUDRATE_115200  115200

/* ARINC429命令定义（5字节命令） */
#define ARINC_CMD_HEADER       0xCD    /* 命令头 */
#define ARINC_DATA_HEADER      0xC0    /* 数据头 */

/* 波特率设置命令 */
static const uint8_t ARINC_100KBPS_CMD[] = {0xCD, 0x00, 0x00, 0x55, 0x55};  /* 100kbps */
static const uint8_t ARINC_12_5KBPS_CMD[] = {0xCD, 0x07, 0x00, 0x55, 0x55};  /* 12.5kbps */

/* UART寄存器偏移量定义 */
#define UART_REG_TX           0x00    /* 发送寄存器 */
#define UART_REG_RX           0x04    /* 接收寄存器 */
#define UART_REG_STATUS       0x08    /* 状态寄存器 */
#define UART_REG_CTRL         0x0C    /* 控制寄存器 */

/* UART状态寄存器位定义 */
#define UART_STATUS_RX_READY  0x01    /* 接收数据就绪 */
#define UART_STATUS_TX_EMPTY  0x20    /* 发送缓冲区空 */

/* UART控制寄存器位定义 */
#define UART_CTRL_ENABLE      0x80    /* 使能UART */

/* ARINC429数据帧格式 */
typedef struct {
    uint32_t label    : 8;   /* 位1-8: 标签号(八进制) */
    uint32_t sdi     : 2;   /* 位9-10: 源/目标标识 */
    uint32_t data    : 19;  /* 位11-29: 数据字段 */
    uint32_t ssm     : 2;   /* 位30-31: 符号状态矩阵 */
    uint32_t parity  : 1;   /* 位32: 奇偶校验位 */
} arinc429_frame_t;

/* 设备控制结构体 */
typedef struct {
    int fd;                            /* 串口文件描述符 */
    char device_path[256];             /* 串口设备路径 */
    uint32_t baud_rate;                /* ARINC429波特率设置 */
} uart429_device_t;

/**
 * @brief 初始化ZY-UART429-S设备
 * @param dev 设备控制结构体指针（需要先设置device_path）
 * @param uart_base 保留参数（与uart_rw.c接口兼容，此处不使用）
 * @param arinc_rate ARINC429波特率(0=12.5kbps, 1=100kbps)
 * @return 初始化结果(0=成功, -1=无效参数, -2=配置失败)
 */
int uart429_init(uart429_device_t *dev, uint32_t uart_base, uint8_t arinc_rate);

/**
 * @brief 发送ARINC429数据
 * @param dev 设备控制结构体指针
 * @param label ARINC429标签(八进制)
 * @param data 数据内容
 * @param sdi 源/目标标识
 * @param ssm 符号状态矩阵
 * @return 发送结果(0=成功, -1=无效参数)
 */
int uart429_send_data(uart429_device_t *dev, uint8_t label, uint32_t data, 
                     uint8_t sdi, uint8_t ssm);

/**
 * @brief 接收ARINC429数据
 * @param dev 设备控制结构体指针
 * @param frame 接收到的数据帧指针
 * @param timeout 超时时间(毫秒)
 * @return 接收结果(0=成功, -1=无效参数, -2=超时, -3=命令头错误, -4=校验错误)
 */
int uart429_receive_data(uart429_device_t *dev, arinc429_frame_t *frame, uint32_t timeout);

/**
 * @brief 检查是否有ARINC429数据接收
 * @param dev 设备控制结构体指针
 * @return 1=有数据可接收，0=无数据，-1=无效参数或错误
 */
int uart429_is_data_ready(uart429_device_t *dev);

/**
 * @brief 关闭ARINC429设备
 * @param dev 设备控制结构体指针
 * @return 0=成功，-1=错误
 */
int uart429_close(uart429_device_t *dev);

/**
 * @brief 直接读取串口原始数据
 * @param dev 设备控制结构体指针
 * @param buffer 接收缓冲区
 * @param size 要读取的字节数
 * @param timeout 超时时间(毫秒)
 * @return 实际读取的字节数，-1=无效参数，-2=读取错误
 */
int uart429_read_raw_data(uart429_device_t *dev, uint8_t *buffer, uint32_t size);

/**
 * @brief 获取系统滴答计数(需要用户实现)
 * @return 系统滴答值，单位：毫秒
 */
uint32_t get_system_tick(void);

int uart429_write_raw_data(uart429_device_t *dev, uint8_t *buffer, uint32_t size);