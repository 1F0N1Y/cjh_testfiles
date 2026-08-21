#include "charge.h"
#include "soc_table.h"

/*
 * 初始化设备
*/
void ChargeInit(int fd)
{
    // ResetAll(fd);
    //bqWriteRegister(fd, CHARGE_OPTION0_LSB, 0x0E);//bit 0 充电使能
    bqWriteRegister(fd, CHARGE_OPTION0_MSB, 0x07);//关闭低功耗/看门狗
    // bqReadRegister(fd,CHARGE_OPTION0_LSB);
    // bqReadRegister(fd,CHARGE_OPTION0_MSB);
    bqWriteRegister(fd, CHARGE_OPTION1_LSB, 0x00);
    bqWriteRegister(fd, CHARGE_OPTION1_MSB, 0xB3);//IBAT 输出缓冲使能
    // bqReadRegister(fd,CHARGE_OPTION1_LSB);
    // bqReadRegister(fd,CHARGE_OPTION1_MSB);
    bqWriteRegister(fd, ADCOPTION_LSB, 0xFF);//开启adc 
    bqWriteRegister(fd, ADCOPTION_MSB, 0xE0);
}
/*
 * 打开IIC设备文件
*/
int OpenFile(char* path)
{
    int fd = open(path, O_RDWR);
    if (fd < 0) {
        perror("i2c open failed.");
        return -1;  
    }
    if (ioctl(fd, I2C_SLAVE, BQ25703_DEVICE_ADDR) < 0) {
        perror("Set I2C address failed");
        close(fd);
        return -1;
    }
    return fd;
}
/*
 * 写一个寄存器
*/
void bqWriteRegister(int fd,uint8_t addr, uint8_t value)
{
    // printf("write register  0x%02x,     value =0x%02x \n",addr, value);
    flock(fd, LOCK_EX);       // 加互斥锁（其他进程会阻塞等待）

    ioctl(fd, I2C_SLAVE, BQ25703_DEVICE_ADDR);
    char register_addr[2];  
    register_addr[0] = addr;
    register_addr[1] = value;
    write(fd, register_addr, 2);
    flock(fd, LOCK_UN);       // 加互斥锁（其他进程会阻塞等待）

    
}
/*
 * 写两个寄存器
*/
void WriteTwoRegister(int fd, uint8_t MSB, uint8_t LSB, uint16_t value)
{
    // printf("write register  0x%02x%02x,     value =0x%04x \n", MSB, LSB, value);
    flock(fd, LOCK_EX);       // 加互斥锁（其他进程会阻塞等待）

    ioctl(fd, I2C_SLAVE, BQ25703_DEVICE_ADDR);
    char register_addr[3];  
    register_addr[0] = LSB;
    register_addr[1] = (value&0xff);
    register_addr[2] = (value>>8)&0xff;
    write(fd, register_addr, 3);
    flock(fd, LOCK_UN);       // 加互斥锁（其他进程会阻塞等待）

}
/*
 * 读一个寄存器
*/
char bqReadRegister(int fd,uint8_t addr)
{
    flock(fd, LOCK_EX);       // 加互斥锁（其他进程会阻塞等待）

    ioctl(fd, I2C_SLAVE, BQ25703_DEVICE_ADDR);
    char register_addr[1]; 
    char readbuf[1]; 
    register_addr[0] = addr;
    write(fd, register_addr,1);
    read(fd, readbuf, 1); // 读取结果存入buf[0]
    // printf("register addr = 0x%02x, Read data: 0x%02x\n",register_addr[0],
    //                     readbuf[0]);
    flock(fd, LOCK_UN);       // 加互斥锁（其他进程会阻塞等待）

    return readbuf[0];
}

/*
 * 设备复位
*/
void ResetAll(int fd)
{
    bqWriteRegister(fd, CHARGE_OPTION3_MSB, 0x44);
}
/*
 * 设置充电电压
 * voltage：_12_6V 或_16_8V
*/
void SetVoltage(int fd, int voltage)
{
    WriteTwoRegister(fd, CHARGE_VOLTAGE_MSB, CHARGE_VOLTAGE_LSB, voltage); //12.6v 0x3140 16.8v 0x41a0
    bqReadRegister(fd,CHARGE_VOLTAGE_LSB);
    bqReadRegister(fd,CHARGE_VOLTAGE_MSB);
} 
/*
 * 设置充电电流
 * current: _2A
*/
void SetCurrent(int fd, int current)
{
    WriteTwoRegister(fd, CHARGE_CURRENT_MSB, CHARGE_CURRENT_LSB, current);//
    bqReadRegister(fd,CHARGE_CURRENT_LSB);
    bqReadRegister(fd,CHARGE_CURRENT_MSB);
} 
/*
 * 读取充电电流
*/
int ReadChargeCurrent(int fd)
{
    int current = 0;
    current = bqReadRegister(fd, ADCIBAT_MSB)*256;
    // printf("Charge current is  %d mA\r\n", current);
    return current;
}
/*
 * 读取充电电压
*/
int ReadChargeVoltage(int fd)
{
    int voltage = 0;
    voltage = bqReadRegister(fd, ADCVBUS_LSB)*96;
    // printf("Charge voltage is  %d mV\r\n", voltage);
    return voltage;
}
/*
 * 使能/禁止充电, 初始化时设备默认使能充电
 * status: ON/OFF
*/
int StartCharge(int fd, int status)
{
    uint8_t temp, mask;
    mask = 0x01;
    temp = bqReadRegister(fd, CHARGE_OPTION0_LSB);
    temp &=~mask;
    temp = temp | (status & mask);
    bqWriteRegister(fd, CHARGE_OPTION0_LSB, temp);
    return 0;
}
uint32_t GetVoltage(int fd)
{
    uint32_t voltage = 0;
    voltage = OFFSET + bqReadRegister(fd, ADCVBAT_LSB)*64;
    return voltage;
}
float GetPercentFromTable(uint32_t voltage_mv)
{
    int lo = 0, hi = SOC_TABLE_SIZE - 1;

    if (voltage_mv <= soc_table[lo].voltage_mv)
        return soc_table[lo].soc_x10 / 10.0f;
    if (voltage_mv >= soc_table[hi].voltage_mv)
        return soc_table[hi].soc_x10 / 10.0f;

    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (soc_table[mid].voltage_mv < voltage_mv)
            lo = mid + 1;
        else if (soc_table[mid].voltage_mv > voltage_mv)
            hi = mid - 1;
        else
            return soc_table[mid].soc_x10 / 10.0f;
    }

    uint16_t x0 = soc_table[hi].voltage_mv;
    int16_t  y0 = soc_table[hi].soc_x10;
    uint16_t x1 = soc_table[lo].voltage_mv;
    int16_t  y1 = soc_table[lo].soc_x10;
    int16_t  y  = y0 + (int)(y1 - y0) * (int)(voltage_mv - x0) / (int)(x1 - x0);

    return y / 10.0f;
}

float GetPercent(int fd)
{
    uint32_t voltage = GetVoltage(fd);
    return GetPercentFromTable(voltage);
}
/*
 * 是否接入充电器
 * 
*/
uint8_t IsChargerExist(int fd)
{
    uint8_t ret = -1;
    ret = (bqReadRegister(fd, 0x21)>>7)&0x01;
    return ret;
}
/*
 * 是否处于快速充电模式
 * 
*/
uint8_t IsFastCharger(int fd)
{
    uint8_t ret = -1;
    ret = (bqReadRegister(fd, 0x21)>>2)&0x01;
    return ret;
}
/*
 * 打印一些寄存器的值
*/
void DebugStatus(int fd)
{
    char ret = 0;
        printf("************************Getting Charge status*******************\r\n");
        printf("        charge status : \r\n");
        
        ret = bqReadRegister(fd,CHARGE_STATUS_LSB);
        if(ret){
            printf("Status Error! ret = %d\r\n", ret);
        }
        
        ret = bqReadRegister(fd,CHARGE_STATUS_MSB);
        if(ret &0x80){
            printf("Input is present\r\n");
        }else{
            printf("Input is disconnect!\r\n");
        }
        if(ret &0x20){
            printf("Charger is operated in VAP mode\r\n");
        }else{
            printf("Charger is not operated in VAP mode\r\n");
        }

        if(ret &0x04){
            printf("Charger is in fast charger \r\n");
            
        }else{
            printf("Charger is not in fast charger \r\n");
        }

        if(ret &0x02){
            printf("Charger is in pre-charge \r\n");
        }else{
            printf("Charger is not in pre-charge \r\n");
        }
        if(ret &0x01){
            printf("Charger is in otg \r\n");
        }else{
            printf("Charger is not in otg \r\n");
        }
        printf("Read actual input current.\r\n");
        bqReadRegister(fd,IIN_DPM_LSB);
        bqReadRegister(fd,IIN_DPM_MSB);
        printf("        adc vbus : \r\n");
        bqReadRegister(fd,ADCVBUS_LSB);//系统电源
        bqReadRegister(fd,ADCVBUS_MSB);//输入电压

        printf("        adc ibat : \r\n");
        bqReadRegister(fd,ADCIBAT_LSB);//放电电流
        bqReadRegister(fd,ADCIBAT_MSB);//充电电流

        printf("        adc i in : \r\n");
        bqReadRegister(fd,ADCIIN_LSB);//输入电流
        bqReadRegister(fd,ADCIIN_MSB);//CMPIN电压
        
        printf("        adc vbat : \r\n");
        bqReadRegister(fd,ADCVBAT_LSB);//系统电压
        bqReadRegister(fd,ADCVBAT_MSB);//电池电压

        printf("************************Getting Charge status*******************\r\n");

}