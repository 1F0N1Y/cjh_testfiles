#include <stdio.h>
#include <stdbool.h>
#include <getopt.h>
#include <string.h>
#include <libgen.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <time.h>
#include <sys/file.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>

/* IIC addr */
#define BQ25703_DEVICE_ADDR  0x6b       
/* Register addr */
#define CHARGE_OPTION0_LSB   0x00
#define CHARGE_OPTION0_MSB   0x01


#define CHARGE_CURRENT_LSB  0x02
#define CHARGE_CURRENT_MSB  0x03

#define CHARGE_VOLTAGE_LSB  0x04
#define CHARGE_VOLTAGE_MSB  0x05

#define CHARGE_STATUS_LSB   0x20
#define CHARGE_STATUS_MSB   0x21


#define ADCOPTION_LSB   0x3A
#define ADCOPTION_MSB   0x3B

//adc
#define ADCVBAT_LSB         0x2C//电池电压 系统电压
#define ADCVBAT_MSB         0x2D

#define IIN_DPM_LSB         0x24
#define IIN_DPM_MSB         0x25

#define ADCVBUS_LSB         0x26//输入电压
#define ADCVBUS_MSB         0x27

#define ADCIBAT_MSB         0x29//电池充电时输出电流
#define ADCIBAT_LSB         0x28//电池未充电时输出电流

#define ADCIIN_LSB          0x2A//输入电流
#define ADCIIN_MSB          0x2B

#define CHARGE_OPTION1_LSB  0x30
#define CHARGE_OPTION1_MSB  0x31

#define CHARGE_OPTION2_LSB  0x32
#define CHARGE_OPTION2_MSB  0x33

#define CHARGE_OPTION3_LSB  0x34
#define CHARGE_OPTION3_MSB  0x35//复位

#define CHARGE_OPTION4_LSB  0x3C
#define CHARGE_OPTION4_MSB  0x3D

/* MODE */
#define     CHARGE
// #define     DEBUG_STATUS    
// #define     PRINTF
#define ON      0x00
#define OFF     0x01

/* VOLTAGE */
#define _12_6V      0x3140
#define _16_8V      0x41a0
/* CURRENT */
#define _1A     0x0200
#define _1_5A   0x0300
#define _2A     0x0400
#define _2_5A   0x0500
#define _3A     0x0600

#define OFFSET  2880
#define MAX_BAT 16800
#define MIN_BAT 14000

typedef enum {
    STATE_NO_CHARGER,    // 未接入电源
    STATE_CHARGING,      // 充电中
    STATE_FULL,          // 充满
} ChargerState;

typedef enum{
    CURRENT_1000MA = 0x0200,
    CURRENT_1500MA = 0x0300,
    CURRENT_2000MA = 0x0400,
    CURRENT_2500MA = 0x0500,
    CURRENT_3000MA = 0x0600,

}ChargeCurrent;

typedef enum {
    VOLTAGE_12V6 = 0x3140,
    VOLTAGE_16V8 = 0x41a0,
} ChargeVoltage;


void ChargeInit(int fd);
int  OpenFile(char* path);
void SetVoltage(int fd, int voltage);
void SetCurrent(int fd, int current);
void DebugStatus(int fd);
void bqWriteRegister(int fd,uint8_t addr, uint8_t value);
char bqReadRegister(int fd,uint8_t addr);
void ResetAll(int fd);
void WriteTwoRegister(int fd, uint8_t MSB, uint8_t LSB, uint16_t value);
float GetPercent(int fd);
int StartCharge(int fd, int status);
uint32_t GetVoltage(int fd);
uint8_t IsChargerExist(int fd);
uint8_t IsFastCharger(int fd);
float GetPercentFromTable(uint32_t voltage_mv);

