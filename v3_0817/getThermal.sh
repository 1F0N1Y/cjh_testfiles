#!/bin/bash

I2C_CMD="i2ctransfer -f -y 0 w2@0x44 0x2C 0x06 r6"

# 捕获 Ctrl+C 优雅退出
trap 'echo -e "\n已停止"; exit 0' INT

echo "开始连续读取温湿度（每秒一次），按 Ctrl+C 停止..."

while true; do
    # 执行命令并捕获输出,过滤纯十六进制数据
    I2C_DATA=$($I2C_CMD 2>/dev/null | grep -oE '0x[0-9a-fA-F]{2}' | tr '\n' ' ')
    I2C_DATA=$(echo $I2C_DATA | sed 's/ *$//g')

    # 异常判断:检查是否读取到6个数据
    DATA_CNT=$(echo $I2C_DATA | wc -w)
    if [ $DATA_CNT -ne 6 ]; then
        echo "[$(date '+%Y-%m-%d %H:%M:%S')] 读取失败(数据量:$DATA_CNT)"
        sleep 1
        continue
    fi

    # 转为Shell数组
    IFS=' ' read -r -a DATA_ARR <<< "$I2C_DATA"
    TEMP_H=${DATA_ARR[0]}
    TEMP_L=${DATA_ARR[1]}
    HUMI_H=${DATA_ARR[3]}
    HUMI_L=${DATA_ARR[4]}

    # 十六进制转十进制
    temp_h_dec=$((16#${TEMP_H//0x/}))
    temp_l_dec=$((16#${TEMP_L//0x/}))
    humi_h_dec=$((16#${HUMI_H//0x/}))
    humi_l_dec=$((16#${HUMI_L//0x/}))

    # 拼接16位原始值
    temp_raw=$(((temp_h_dec << 8) | temp_l_dec))
    humi_raw=$(((humi_h_dec << 8) | humi_l_dec))

    # 按SHT4x公式计算物理值
    temp_c=$(echo "scale=2; -45 + 175 * $temp_raw / 65535" | bc)
    humi_rh=$(echo "scale=2; 100 * $humi_raw / 65535" | bc)

    echo "[$(date '+%Y-%m-%d %H:%M:%S')] 温度:$temp_c ℃  湿度:$humi_rh %RH"

    sleep 1
done

