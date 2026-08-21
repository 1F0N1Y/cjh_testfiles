#include <pthread.h>
#include <mqueue.h>
#include <time.h>
#include <errno.h>
#include "mq_msg.h"
#include "thermal.h"

// 消息队列句柄
mqd_t mq;

typedef enum {
    GPIO_OFF,           // 常灭
    GPIO_ON,            // 常亮
    GPIO_FAST_BLINK,    // 快闪 (200ms)
    GPIO_SLOW_BLINK,    // 慢闪 (1000ms)
    GPIO_HEARTBEAT,     // 心跳 (双闪后停顿)
} GpioMode;

// 当前模式，volatile保证线程间可见性
volatile GpioMode g_gpio_mode = GPIO_OFF;


// ---- 温度采集线程 ----
void* temperature_thread(void* arg)
{
    int fd = *(int*)arg;

    Message msg;
    msg.type = MSG_TEMPERATURE;

    /* 3. 发送测量命令（write 2 bytes） */
    uint8_t cmd[2] = { CMD_HIGH_PREC, CMD_MODE };

    while (1) {

        if (write(fd, cmd, sizeof(cmd)) != sizeof(cmd)) {
            fprintf(stderr, "【错误】发送测量命令失败: %s\n", strerror(errno));
            sleep(1);
            continue;  // 发送失败则不读、不发温度消息（保持上一次温度）
        }

        /* 4. 等待传感器完成测量 */
        usleep(MEASURE_DELAY_MS * 1000);

        /* 5. 读取 6 字节数据 */
        uint8_t buf[READ_BYTES];
        if (read(fd, buf, READ_BYTES) != READ_BYTES) {
            fprintf(stderr, "【错误】读取 I2C 数据失败: %s\n", strerror(errno));
            sleep(1);
            continue;  // 读取失败不发垃圾温度，下轮重试
        }

        /* 打印原始字节（调试用） */
        // printf("【原始数据】");
        // for (int i = 0; i < READ_BYTES; i++)
        //     printf("0x%02X ", buf[i]);
        // printf("\n");

        /* 7. 合并 16 位原始值 */
        uint16_t temp_raw = ((uint16_t)buf[0] << 8) | buf[1];
        uint16_t humi_raw = ((uint16_t)buf[3] << 8) | buf[4];

        /* 8. 按手册公式换算物理量 */
        double temp_c  = -45.0 + 175.0 * temp_raw / 65535.0;
        double humi_rh =  100.0 * humi_raw / 65535.0;

        /* 湿度限幅（防止超量程） */
        if (humi_rh < 0.0)   humi_rh = 0.0;
        if (humi_rh > 100.0) humi_rh = 100.0;

        printf("\n【最终物理值】温度: %.2f ℃，湿度: %.2f %%RH\n", temp_c, humi_rh);

        msg.value = (float)temp_c;  // 你的温度读取函数
        mq_send(mq, (char*)&msg, sizeof(msg), 0);
        sleep(1);  // 每10秒采集一次
    }
    return NULL;
}

// ---- GPIO控制函数 ----
void SetGPIO(int value)
{
    int fd = open("/sys/class/gpio/gpio27/value", O_WRONLY);
    write(fd, value ? "1" : "0", 1);
    close(fd);
}

int GpioInit(int gpio_num)
{
    char path[64];
    char buf[8];
    int fd;

    // 1. 导出 GPIO
    fd = open("/sys/class/gpio/export", O_WRONLY);
    if (fd < 0) {
        perror("gpio export open failed");
        return -1;
    }
    snprintf(buf, sizeof(buf), "%d", gpio_num);
    write(fd, buf, strlen(buf));
    close(fd);

    // 2. 设置方向为输出
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d/direction", gpio_num);
    fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("gpio direction open failed");
        return -1;
    }
    write(fd, "out", 3);
    close(fd);

    return 0;
}

void* gpio_thread(void* arg)
{
    int step = 0;  // 用于心跳节拍计数
    int gpiofd = open("/sys/class/gpio/export",O_WRONLY);
    write(gpiofd, "27", 1);
    GpioInit(27);
    while (1) {
        switch (g_gpio_mode) {
            case GPIO_OFF:
                SetGPIO(0);
                usleep(100000);
                break;

            case GPIO_ON:
                SetGPIO(1);
                usleep(100000);
                break;

            case GPIO_FAST_BLINK:
                SetGPIO(1); usleep(200000);
                SetGPIO(0); usleep(200000);
                break;

            case GPIO_SLOW_BLINK:
                SetGPIO(1); usleep(1000000);
                SetGPIO(0); usleep(1000000);
                break;

            case GPIO_HEARTBEAT:
                // 双闪后停顿，模拟心跳：闪-闪-停
                SetGPIO(1); usleep(100000);
                SetGPIO(0); usleep(100000);
                SetGPIO(1); usleep(100000);
                SetGPIO(0); usleep(700000);  // 停顿
                break;
        }
    }
    return NULL;
}


// ---- 控制线程（决策核心）----
void* control_thread(void* arg)
{
    Message msg;
    float battery  = 100.0f;
    float temperature = 25.0f;

    while (1) {
        // 等待消息，2 秒超时（charge 每秒发一条；超时保持最后电量值）
        struct timespec timeout;
        clock_gettime(CLOCK_REALTIME, &timeout);
        timeout.tv_sec += 2;

        ssize_t ret = mq_timedreceive(mq, (char*)&msg, sizeof(msg), NULL, &timeout);
        if (ret >= 0) {
            // 更新状态
            switch (msg.type) {
                case MSG_BATTERY:
                    battery = msg.value;
                    printf("电量: %.1f%%\n", battery);
                    break;
                case MSG_TEMPERATURE:
                    temperature = msg.value;
                    printf("温度: %.1f℃\n", temperature);
                    break;
            }
        } else if (errno == ETIMEDOUT) {
            // 超时: 不更新电量/温度，直接进入决策
        } else {
            perror("mq_timedreceive 失败");
            sleep(1);
            continue;
        }

        // 决策逻辑只修改模式变量
        if (temperature > 85.0f) {
            g_gpio_mode = GPIO_FAST_BLINK;  // 温度过高：快闪报警
        } else if (battery < 10.0f) {
            g_gpio_mode = GPIO_HEARTBEAT;  // 电量不足：慢闪提示
        } else if (battery < 20.0f) {
            g_gpio_mode = GPIO_SLOW_BLINK;   // 电量偏低：心跳提示GPIO_SLOW_BLINK
        } else {
            g_gpio_mode = GPIO_ON;          // 正常：
        }

        static GpioMode last_mode = GPIO_OFF;
        if (g_gpio_mode != last_mode) {
            const char *names[] = {"常灭", "常亮", "快闪", "慢闪", "心跳"};
            printf("模式切换: %s\n", names[g_gpio_mode]);
            last_mode = g_gpio_mode;
        }
    }
    return NULL;
}

int main(void)
{
    setbuf(stdout, NULL);  /* 禁用缓冲，确保 systemd journal 能实时看到输出 */

    // 打开消息队列（与 charge 谁先启动谁创建；退出时不 unlink）
    struct mq_attr attr = {
        .mq_flags   = 0,
        .mq_maxmsg  = 10,
        .mq_msgsize = sizeof(Message),
    };
    mq = mq_open("/charge_mq", O_CREAT | O_RDWR, 0644, &attr);
    if (mq < 0) {
        perror("mq_open 失败");
        return EXIT_FAILURE;
    }

    int thermal_fd = open(I2C_BUS, O_RDWR);
    int thermal_ok = 0;
    if (thermal_fd < 0) {
        fprintf(stderr, "【警告】无法打开 %s: %s，温度监测停用\n", I2C_BUS, strerror(errno));
    } else if (ioctl(thermal_fd, I2C_SLAVE_FORCE, SHT4X_ADDR) < 0) {
        fprintf(stderr, "【错误】设置 I2C 地址 0x%02X 失败: %s\n",
                SHT4X_ADDR, strerror(errno));
        close(thermal_fd);
        thermal_fd = -1;
    } else {
        thermal_ok = 1;
    }

    // 启动各线程
    pthread_t temp_tid, ctrl_tid, gpio_tid;

    pthread_create(&gpio_tid, NULL, gpio_thread, NULL);
    if (thermal_ok)
        pthread_create(&temp_tid, NULL, temperature_thread, &thermal_fd);
    pthread_create(&ctrl_tid, NULL, control_thread,     NULL);

    // 等待线程（实际上不会退出）
    pthread_join(ctrl_tid, NULL);

    mq_close(mq);
    if (thermal_fd >= 0)
        close(thermal_fd);

    return 0;
}
