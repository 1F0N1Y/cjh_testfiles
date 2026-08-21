#include "charge.h"
#include "gasgauge.h"
#include "mq_msg.h"
#include <mqueue.h>
#include <errno.h>

int main(void)
{
    float percent = 0;
    uint32_t pack_voltage = 0;

    setbuf(stdout, NULL);  /* 禁用缓冲，确保 systemd journal 能实时看到输出 */

    int fd = open("/dev/i2c-2", O_RDWR);
    if (fd < 0) {
        perror("i2c open failed.");
        return -1;
    }

    struct mq_attr attr = {
        .mq_flags   = 0,
        .mq_maxmsg  = 10,
        .mq_msgsize = sizeof(Message),
    };
    mqd_t mq = mq_open("/charge_mq", O_CREAT | O_RDWR | O_NONBLOCK, 0644, &attr);
    if (mq < 0)
        printf("警告: mq_open 失败 (%s)，将每秒重试\n", strerror(errno));

    ChargeInit(fd);
    GaugeInit(fd);
    usleep(500000);  /* 等待 CW2017 POR 后首次 ADC 转换完成 */

    ChargerState state = STATE_NO_CHARGER;
    ChargerState last_state = STATE_NO_CHARGER;
    ChargeCurrent current = CURRENT_1000MA;
    ChargeVoltage voltage = VOLTAGE_16V8;

    uint8_t first_loop = 1;
    uint8_t just_connected = 0;

    while (1) {
        uint8_t charger_exist = IsChargerExist(fd);

        pack_voltage = GetPackVoltage(fd);//获取电池电压
        percent = GetPercentFromTable(pack_voltage);//根据电池电压查表得到电量
        if (!charger_exist) {
            state = STATE_NO_CHARGER;
        } else {

            if (state == STATE_CHARGING) {
                if (percent >= 95.0f)
                    state = STATE_FULL;
            } else if (state == STATE_FULL) {
                if (percent < 75.0f)
                    state = STATE_CHARGING;
            } else {
                if (percent >= 95.0f)
                    state = STATE_FULL;
                else
                    state = STATE_CHARGING;
            }
        }

        if (state != last_state) {
            switch (state) {
                case STATE_NO_CHARGER:
                    printf("电源断开，停止充电\n");
                    StartCharge(fd, OFF);
                    break;

                case STATE_CHARGING:
                    printf("电源接入，开始充电\n");
                    SetVoltage(fd, voltage);
                    SetCurrent(fd, current);
                    StartCharge(fd, ON);
                    if (last_state == STATE_NO_CHARGER)
                        just_connected = 1;
                    break;

                case STATE_FULL:
                    printf("电量已达到阈值，停止充电\n");
                    StartCharge(fd, OFF);
                    break;
            }
            last_state = state;
        }
        // sleep(0.2);
        if (!first_loop && !just_connected) {
            if (state == STATE_CHARGING) {
                printf("充电中...电压: %dmV  查表: %.1f%%\n",pack_voltage, percent);
            }
            else
                printf("电压: %dmV  查表: %.1f%%\n",pack_voltage, percent);
        }
        /* 把电量推送给 thread_led（队列满时丢弃，不阻塞充电主循环） */
        if (mq < 0)
            mq = mq_open("/charge_mq", O_CREAT | O_RDWR | O_NONBLOCK, 0644, &attr);
        if (mq >= 0) {
            Message msg = { .type = MSG_BATTERY, .value = percent };
            if (mq_send(mq, (char*)&msg, sizeof(msg), 0) < 0 && errno != EAGAIN)
                printf("警告: mq_send 失败 (%s)\n", strerror(errno));
        }
        first_loop = 0;
        just_connected = 0;
        GaugeInit(fd);//adc采样值没有更新，手动复位强制更新
        sleep(1);
    }

    close(fd);
    return 0;
}
