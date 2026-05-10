#include "thermal.h"


/* ───── CRC-8 校验（SHT4x 标准：poly=0x31, init=0xFF） ───── */
uint8_t crc8(const uint8_t *data, size_t len)
{
    uint8_t crc = 0xFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; bit++)
            crc = (crc & 0x80) ? (crc << 1) ^ 0x31 : (crc << 1);
    }
    return crc;
}

// int main(void)
// {
//     /* 1. 打开 I2C 设备 */
//     int fd = open(I2C_BUS, O_RDWR);
//     if (fd < 0) {
//         fprintf(stderr, "【错误】无法打开 %s: %s\n", I2C_BUS, strerror(errno));
//         return EXIT_FAILURE;
//     }

//     /* 2. 绑定从机地址 */
//     if (ioctl(fd, I2C_SLAVE_FORCE, SHT4X_ADDR) < 0) {
//         fprintf(stderr, "【错误】设置 I2C 地址 0x%02X 失败: %s\n",
//                 SHT4X_ADDR, strerror(errno));
//         close(fd);
//         return EXIT_FAILURE;
//     }

//     /* 3. 发送测量命令（write 2 bytes） */
//     uint8_t cmd[2] = { CMD_HIGH_PREC, CMD_MODE };


//     while(1)
//     {
//         if (write(fd, cmd, sizeof(cmd)) != sizeof(cmd)) {
//             fprintf(stderr, "【错误】发送测量命令失败: %s\n", strerror(errno));
//             close(fd);
//             return EXIT_FAILURE;
//         }

//         /* 4. 等待传感器完成测量 */
//         usleep(MEASURE_DELAY_MS * 1000);

//         /* 5. 读取 6 字节数据 */
//         uint8_t buf[READ_BYTES];
//         if (read(fd, buf, READ_BYTES) != READ_BYTES) {
//             fprintf(stderr, "【错误】读取 I2C 数据失败: %s\n", strerror(errno));
//             close(fd);
//             return EXIT_FAILURE;
//         }
//         close(fd);

//         /* 打印原始字节（调试用） */
//         printf("【原始数据】");
//         for (int i = 0; i < READ_BYTES; i++)
//             printf("0x%02X ", buf[i]);
//         printf("\n");

//         /*
//         * 字节布局（SHT4x 手册）：
//         *   buf[0] = 温度高字节   buf[1] = 温度低字节   buf[2] = 温度 CRC
//         *   buf[3] = 湿度高字节   buf[4] = 湿度低字节   buf[5] = 湿度 CRC
//         */

//         /* 6. CRC 校验 */
//         // if (crc8(buf + 0, 2) != buf[2]) {
//         //     fprintf(stderr, "【错误】温度 CRC 校验失败！(calc=0x%02X, recv=0x%02X)\n",
//         //             crc8(buf + 0, 2), buf[2]);
//         //     return EXIT_FAILURE;
//         // }
//         // if (crc8(buf + 3, 2) != buf[5]) {
//         //     fprintf(stderr, "【错误】湿度 CRC 校验失败！(calc=0x%02X, recv=0x%02X)\n",
//         //             crc8(buf + 3, 2), buf[5]);
//         //     return EXIT_FAILURE;
//         // }

//         /* 7. 合并 16 位原始值 */
//         uint16_t temp_raw = ((uint16_t)buf[0] << 8) | buf[1];
//         uint16_t humi_raw = ((uint16_t)buf[3] << 8) | buf[4];

//         /* 8. 按 SHT4x 手册公式换算物理量 */
//         double temp_c  = -45.0 + 175.0 * temp_raw / 65535.0;
//         double humi_rh =  100.0 * humi_raw / 65535.0;

//         /* 湿度限幅（防止超量程） */
//         if (humi_rh < 0.0)   humi_rh = 0.0;
//         if (humi_rh > 100.0) humi_rh = 100.0;

//         printf("\n【最终物理值】温度: %.2f ℃，湿度: %.2f %%RH\n", temp_c, humi_rh);

//         // return EXIT_SUCCESS;
//     }
//     close(fd);
// }   
