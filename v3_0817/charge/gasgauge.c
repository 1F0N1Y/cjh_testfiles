#include "gasgauge.h"

/*
 * 初始化电量计（唤醒 CW2017）
 * 先写 0x30 清除睡眠，再写 0x00 清除复位
*/
void GaugeInit(int fd)
{
    cwWriteRegister(fd, CONFIG, 0x30);
    usleep(5000);
    cwWriteRegister(fd, CONFIG, 0x00);
    usleep(10000);
}

/*
 * 写 CW2017 单个寄存器
*/
void cwWriteRegister(int fd, uint8_t addr, uint8_t value)
{
    flock(fd, LOCK_EX);
    ioctl(fd, I2C_SLAVE, CW2017_DEVICE_ADDR);
    char register_addr[2];
    register_addr[0] = addr;
    register_addr[1] = value;
    write(fd, register_addr, 2);
    flock(fd, LOCK_UN);
}

/*
 * 读 CW2017 单个寄存器
*/
uint8_t cwReadRegister(int fd, char addr)
{
    flock(fd, LOCK_EX);
    ioctl(fd, I2C_SLAVE, CW2017_DEVICE_ADDR);
    char register_addr[1];
    char readbuf[1];
    register_addr[0] = addr;
    write(fd, register_addr, 1);
    read(fd, readbuf, 1);
#ifdef PRINTF
    printf("register addr = 0x%02x, Read data: 0x%02x\n", register_addr[0], readbuf[0]);
#endif
    flock(fd, LOCK_UN);
    return readbuf[0];
}

/*
 * 读电量计自带 SOC 估算值（0.0~100.0%）
*/
float GetPercentage(int fd)
{
    int temp = cwReadRegister(fd, SOC_H);
    float result = temp + (float)cwReadRegister(fd, SOC_L) / 256.0f;
#ifdef PRINTF
    printf("gas gauge: %.2f%%\r\n", result);
#endif
    return result;
}

/*
 * 读单芯电压（返回值单位 µV，14 位 ADC，312.5µV/LSB）
*/
float GetCellVoltage(int fd)
{
    float voltage;
    voltage = ((cwReadRegister(fd, VCELL_H) & 0x3f) << 8 | cwReadRegister(fd, VCELL_L)) * 312.5;
#ifdef PRINTF
    printf("the voltage is %.2f uV\r\n", voltage);
#endif
    return voltage;
}

/*
 * 读 4S 电池组总电压（返回值单位 mV），用于 SOC 查表
*/
uint32_t GetPackVoltage(int fd)
{
    float cell_uv = GetCellVoltage(fd);
    float cell_mv = cell_uv / 1000.0f;
    return (uint32_t)(cell_mv * 4.0f);
}

/*
 * 读 ID 引脚电压（µV），可用于电池包识别
*/
float GetIdVoltage(int fd)
{
    float voltage;
    voltage = ((cwReadRegister(fd, VOLT_ID_H) & 0x3f) << 8 | cwReadRegister(fd, VOLT_ID_L)) * 312.5;
#ifdef PRINTF
    printf("the voltage is %.2f uV\r\n", voltage);
#endif
    return voltage;
}

/*
 * 读芯片温度（℃），需要外接热敏电阻
*/
float GetTemper(int fd)
{
    float temp = (cwReadRegister(fd, TEMP) / 2) - 40;
#ifdef PRINTF
    printf("the temperature is %.2f Celsius\r\n", temp);
#endif
    return temp;
}
