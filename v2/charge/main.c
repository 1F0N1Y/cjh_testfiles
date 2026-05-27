#include "charge.h"


int main(void)
{
    int fd = OpenFile("/dev/i2c-2");
    if (fd < 0) return -1;

    ChargeInit(fd);

    ChargerState state = STATE_NO_CHARGER;
    ChargerState last_state = STATE_NO_CHARGER;  // 用于检测状态切换
    ChargeCurrent current = CURRENT_1000MA;
    ChargeVoltage voltage = VOLTAGE_16V8;
    while (1) {
        uint8_t charger_exist = IsChargerExist(fd);
        float percent = 0;

        // 状态判断
    if (!charger_exist) {
        state = STATE_NO_CHARGER;
    } else {
        percent = GetPercent(fd);

        // 用滞回代替单一阈值，避免在边界反复跳变
        if (state == STATE_CHARGING) {
            // 充电中：要到90%才停
            if (percent >= 90.0f)
                state = STATE_FULL;
        } else if (state == STATE_FULL) {
            // 充满后：要降到80%才重新充
            if (percent < 80.0f)
                state = STATE_CHARGING;
        } else {
            // 初始接入电源，NO_CHARGE
            if (percent >= 90.0f)
                state = STATE_FULL;
            else
                state = STATE_CHARGING;
        }
    }

        // 只在状态切换时执行动作，避免重复操作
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
                    break;

                case STATE_FULL:
                    printf("电池已充满，停止充电\n");
                    StartCharge(fd, OFF);
                    break;
            }
            last_state = state;
        }

        //打印状态（
        if (state == STATE_CHARGING) {
            printf("充电中... %.1f%%\n", percent);
        }

        sleep(1);
    }

    close(fd);
    return 0;
}