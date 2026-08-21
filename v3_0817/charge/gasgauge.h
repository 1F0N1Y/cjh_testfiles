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

#define CW2017_DEVICE_ADDR  0x63

/* CW2017 register addresses */
#define VERSION   0x00
#define VCELL_H   0x02
#define VCELL_L   0x03
#define SOC_H     0x04
#define SOC_L     0x05
#define TEMP      0x06
#define CONFIG    0x08
#define INT_CONF  0x0A
#define SOC_ALERT 0x0B
#define TEMP_MAX  0x0C
#define TEMP_MIN  0x0D
#define VOLT_ID_H 0x0E
#define VOLT_ID_L 0x0F

#define MAX_BAT 16800
#define MIN_BAT 14000

void GaugeInit(int fd);
void cwWriteRegister(int fd, uint8_t addr, uint8_t value);
uint8_t cwReadRegister(int fd, char addr);
float GetPercentage(int fd);
float GetCellVoltage(int fd);
float GetIdVoltage(int fd);
float GetTemper(int fd);
uint32_t GetPackVoltage(int fd);
