#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <sys/ioctl.h>


/* ───── 配置区（按实际硬件修改） ───── */
#define I2C_BUS       "/dev/i2c-0"   /* I2C 总线节点              */
#define SHT4X_ADDR    0x44           /* SHT4x 从机地址            */
#define CMD_HIGH_PREC 0x2C           /* 测量命令高字节            */
#define CMD_MODE      0x06           /* 测量命令低字节            */
#define READ_BYTES    6              /* 期望读取字节数            */
#define MEASURE_DELAY_MS 10          /* 测量等待时间（毫秒）      */

uint8_t crc8(const uint8_t *data, size_t len);
