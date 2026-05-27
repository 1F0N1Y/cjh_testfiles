/**
 * ZY-UART429-S ARINC429 Transceiver Driver
 * 适用于裸机系统的驱动程序
 * 基于ZY-UART-S-en.pdf和ARINC429总线规范.pdf
 */

#include "uart_429.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

/* UART驱动接口声明（由uart_rw.c提供） */
extern int init_serial(int *fd, const char *dev);
extern int close_serial(int *fd);
extern int serial_write(int *fd, const char *data, size_t size);
extern int serial_read(int *fd, char *data, size_t size);
extern int uart_is_rx_ready(int *fd);

/* 静态函数前向声明 */
static void uart429_send_command(uart429_device_t *dev, const uint8_t *command);
static uint8_t calculate_parity(uint32_t *data);
static bool verify_parity(uint32_t data);

/**
 * @brief 初始化ZY-UART429-S设备
 * @param dev 设备控制结构体指针
 * @param uart_base UART基地址（此参数在该驱动中不使用）
 * @param arinc_rate ARINC429波特率(0=12.5kbps, 1=100kbps)
 * @return 初始化结果(0=成功, -1=无效参数, -2=配置失败)
 */
int uart429_init(uart429_device_t *dev, uint32_t uart_base, uint8_t arinc_rate)
{
    (void)uart_base;  /* 此参数不使用 */
    
    /* 检查输入参数 */
    if (dev == NULL) {
        return -1;
    }
    
    /* 初始化串口设备（需要先设置device_path） */
    if (init_serial(&dev->fd, dev->device_path) != 0) {
        return -2;
    }
    
    /* 设置ARINC429波特率 */
    if (arinc_rate == 1) {
        /* 设置为100kbps，上位LED亮 */
        uart429_send_command(dev, ARINC_100KBPS_CMD);
        dev->baud_rate = 100000;
    } else {
        /* 设置为12.5kbps，下位LED亮 */
        uart429_send_command(dev, ARINC_12_5KBPS_CMD);
        dev->baud_rate = 12500;
    }
    
    return 0;
}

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
                     uint8_t sdi, uint8_t ssm)
{
    arinc429_frame_t frame;
    uint8_t uart_data[5];
    
    /* 检查输入参数 */
    if (dev == NULL) {
        return -1;
    }
    
    /* 构建ARINC429帧 */
    frame.label = label;
    frame.sdi = sdi;
    frame.data = data;
    frame.ssm = ssm;
    
    /* 计算奇偶校验前，确保校验位为0 */
    uint32_t arinc_word = 0;
    memcpy(&arinc_word, &frame, sizeof(arinc429_frame_t));
    arinc_word &= 0x7FFFFFFF;  /* 清除校验位 */
    
    /* 计算并设置奇偶校验位 */
    uint8_t parity = calculate_parity(&arinc_word);
    frame.parity = parity;
    
    /* 重新构建完整的ARINC429字 */
    memcpy(&arinc_word, &frame, sizeof(arinc429_frame_t));
    
    /* 按照文档格式构建5字节UART数据：头字节 + 小端序ARINC429字 */
    /* 文档示例：发送0x12345678时，UART发送：C0 78 56 34 12 */
    uart_data[0] = ARINC_DATA_HEADER;  /* 命令头 */
    uart_data[1] = (arinc_word >> 0) & 0xFF;   /* 最低字节 */
    uart_data[2] = (arinc_word >> 8) & 0xFF;   /* 次低字节 */
    uart_data[3] = (arinc_word >> 16) & 0xFF;  /* 次高字节 */
    uart_data[4] = (arinc_word >> 24) & 0xFF;  /* 最高字节 */
    
    printf("send: 0x%08x.\n", arinc_word);

    /* 通过UART驱动发送数据 */
    if (serial_write(&dev->fd, (const char *)uart_data, 5) < 0) {
        return -1;
    }
    
    return 0;
}

/**
 * @brief 接收ARINC429数据
 * @param dev 设备控制结构体指针
 * @param frame 接收到的数据帧指针
 * @param timeout 超时时间(毫秒)
 * @return 接收结果(0=成功, -1=无效参数, -2=超时, -3=命令头错误, -4=校验错误)
 */
int uart429_receive_data(uart429_device_t *dev, arinc429_frame_t *frame, uint32_t timeout)
{
    (void)timeout;  /* serial_read 已有内置超时 */
    
    uint8_t rx_buffer[5];
    
    /* 检查输入参数 */
    if (dev == NULL || frame == NULL) {
        return -1;
    }
    
    /* 持续读取，直到找到 ARINC_DATA_HEADER */
    while (1) {
        /* 读取一个字节 */
        if (serial_read(&dev->fd, (char *)&rx_buffer[0], 1) <= 0) {
            return -2;  /* 超时或接收错误 */
        }
        
        /* 检查是否为命令头 */
        if (rx_buffer[0] == ARINC_DATA_HEADER) {
            break;  /* 找到命令头，跳出循环 */
        }
        
        printf("receive: 0x%x.\n", rx_buffer[0]);
    }
    
    /* 读取接下来的4个字节 */
    if (serial_read(&dev->fd, (char *)&rx_buffer[1], 4) != 4) {
        return -2;  /* 超时或接收错误 */
    }
    
    /* 重组ARINC429数据（文档格式：C0 78 56 34 12 对应 0x12345678） */
    uint32_t arinc_word = (rx_buffer[4] << 24) | (rx_buffer[3] << 16) | 
                         (rx_buffer[2] << 8) | rx_buffer[1];
    
    /* 使用memcpy进行类型安全的转换 */
    memcpy(frame, &arinc_word, sizeof(arinc429_frame_t));
    
    printf("receive: 0x%08x.\n", arinc_word);

    /* 验证奇偶校验 */
    if (!verify_parity(arinc_word)) {
        return -4;
    }
    
    return 0;
}

/**
 * @brief 发送5字节控制命令
 * @param dev 设备控制结构体指针
 * @param command 5字节命令数组
 */
static void uart429_send_command(uart429_device_t *dev, const uint8_t *command)
{
    /* 通过UART驱动发送5字节命令 */
    serial_write(&dev->fd, (const char *)command, 5);
}

/**
 * @brief 计算奇偶校验位(优化算法)
 * @param data 32位数据
 * @return 奇偶校验位
 */
static uint8_t calculate_parity(uint32_t *data)
{
    uint32_t temp = *data & 0x7FFFFFFF;  /* 屏蔽校验位 */
    
    /* 使用高效的位运算算法计算奇偶校验 */
    temp ^= temp >> 1;
    temp ^= temp >> 2;
    temp ^= temp >> 4;
    temp ^= temp >> 8;
    temp ^= temp >> 16;
    
    return ~(temp & 1);
}

/**
 * @brief 验证奇偶校验(优化算法)
 * @param data 32位数据
 * @return 校验结果(true=正确, false=错误)
 */
static bool verify_parity(uint32_t data)
{
    uint32_t temp = data;
    
    /* 使用高效的位运算算法计算奇偶校验 */
    temp ^= temp >> 1;
    temp ^= temp >> 2;
    temp ^= temp >> 4;
    temp ^= temp >> 8;
    temp ^= temp >> 16;
    
    return (temp & 1) == 1;  /* 应为奇数个1 */
}

/**
 * @brief 检查是否有ARINC429数据接收
 * @param dev 设备控制结构体指针
 * @return 1=有数据可接收，0=无数据，-1=无效参数或错误
 */
int uart429_is_data_ready(uart429_device_t *dev)
{
    /* 检查输入参数 */
    if (dev == NULL || dev->fd < 0) {
        return -1;
    }
    
    /* 调用底层串口驱动的接收检查函数 */
    return uart_is_rx_ready(&dev->fd);
}

/**
 * @brief 关闭ARINC429设备
 * @param dev 设备控制结构体指针
 * @return 0=成功，-1=错误
 */
int uart429_close(uart429_device_t *dev)
{
    if (dev == NULL) {
        return -1;
    }
    
    return close_serial(&dev->fd);
}

/**
 * @brief 直接读取串口原始数据
 * @param dev 设备控制结构体指针
 * @param buffer 接收缓冲区
 * @param size 要读取的字节数
 * @param timeout 超时时间(毫秒)
 * @return 实际读取的字节数，-1=无效参数，-2=读取错误
 */
int uart429_read_raw_data(uart429_device_t *dev, uint8_t *buffer, uint32_t size)
{
    int ret = 0;

    /* 检查输入参数 */
    if (dev == NULL || buffer == NULL || size == 0) {
        return -1;
    }
    
    /* 调用底层串口读取函数 */
    ret = serial_read(&dev->fd, (char *)buffer, size);
    if (ret < 0) {
        return -2;
    }
    
    return ret;
}

int uart429_write_raw_data(uart429_device_t *dev, uint8_t *buffer, uint32_t size)
{
    int ret = 0;

    /* 检查输入参数 */
    if (dev == NULL || buffer == NULL || size == 0) {
        return -1;
    }
    
    /* 调用底层串口读取函数 */
    ret = serial_write(&dev->fd, (char *)buffer, size);
    if (ret < 0) {
        return -2;
    }
    
    return ret;
}

/**
 * @brief 获取系统滴答计数(需要用户实现)
 * @return 系统滴答值，单位：毫秒
 * 
 * 注意：此函数在使用uart_rw.c驱动时不再使用，因为serial_read已包含内置超时处理
 */
uint32_t get_system_tick(void)
{
    /* 示例实现：返回0 */
    return 0;
}
