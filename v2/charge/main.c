#include "charge.h"
#include "gasgauge.h"

int main(void)
{
    int fd = open("/dev/i2c-2", O_RDWR);
    if (fd < 0) {
        perror("i2c open failed.");
        return -1;
    }

    ChargeInit(fd);
    GaugeInit(fd);
    usleep(500000);  /* 等待 CW2017 POR 后首次 ADC 转换完成 */

    ChargerState state = STATE_NO_CHARGER;
    ChargerState last_state = STATE_NO_CHARGER;
    ChargeCurrent current = CURRENT_2000MA;
    ChargeVoltage voltage = VOLTAGE_16V8;

    while (1) {
        uint8_t charger_exist = IsChargerExist(fd);
        float percent = 0;
        uint32_t pack_voltage = 0;

        if (!charger_exist) {
            state = STATE_NO_CHARGER;
        } else {
            pack_voltage = GetPackVoltage(fd);//获取电池电压
            percent = GetPercentFromTable(pack_voltage);//根据电池电压查表得到电量
            float linear_percent = ((int32_t)pack_voltage - MIN_BAT) * 100.0f / (MAX_BAT - MIN_BAT);
            printf("[电量计] 电压: %dmV  线性: %.1f%%  查表: %.1f%%\n",
                   pack_voltage, linear_percent, percent);
            if (state == STATE_CHARGING) {
                if (percent >= 90.0f)
                    state = STATE_FULL;
            } else if (state == STATE_FULL) {
                if (percent < 80.0f)
                    state = STATE_CHARGING;
            } else {
                if (percent >= 90.0f)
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
                    break;

                case STATE_FULL:
                    printf("电池已充满，停止充电\n");
                    StartCharge(fd, OFF);
                    break;
            }
            last_state = state;
        }

        if (state == STATE_CHARGING) {
            printf("充电中... %.1f%%\n", percent);
        }
        GaugeInit(fd);//adc采样值没有更新，手动复位强制更新
        sleep(1);
    }

    close(fd);
    return 0;
}
