#!/bin/bash

I2C_CMD="i2ctransfer -f -y 0 w2@0x44 0x2C 0x06 r6"

# 2. 执行命令并捕获输出,过滤纯十六进制数据（排除可能的无关字符）
# 用grep -oE提取0x开头的十六进制,确保只保留数据
I2C_DATA=$($I2C_CMD | grep -oE '0x[0-9a-fA-F]{2}' | tr '\n' ' ')
# 去除末尾空格,规范格式
I2C_DATA=$(echo $I2C_DATA | sed 's/ *$//g')

# 3. 异常判断:检查是否读取到6个数据
DATA_CNT=$(echo $I2C_DATA | wc -w)
if [ $DATA_CNT -ne 6 ]; then
    echo "【错误】读取I2C数据失败,实际读取到$DATA_CNT个数据,期望6个！"
    echo "原始输出:$I2C_DATA"
    exit 1
fi
# echo "【成功】读取到6个I2C数据:$I2C_DATA"

# 4. 转为Shell数组,拆分单个数据（arr[0]~arr[5]对应6个字节）
# 数组是Shell处理多个数据的核心方式,按需取对应下标即可
IFS=' ' read -r -a DATA_ARR <<< "$I2C_DATA"
# 给每个字节定义语义化变量（贴合SHT4x:温高/温低/温CRC/湿高/湿低/湿CRC）
TEMP_H=${DATA_ARR[0]}  # 温度高字节
TEMP_L=${DATA_ARR[1]}  # 温度低字节
# TEMP_CRC=${DATA_ARR[2]}# 温度CRC校验位
HUMI_H=${DATA_ARR[3]}  # 湿度高字节
HUMI_L=${DATA_ARR[4]}  # 湿度低字节
# HUMI_CRC=${DATA_ARR[5]}# 湿度CRC校验位
# echo "【拆分后】温度高字节:$TEMP_H,温度低字节:$TEMP_L,温度CRC:$TEMP_CRC"
# echo "【拆分后】湿度高字节:$HUMI_H,湿度低字节:$HUMI_L,湿度CRC:$HUMI_CRC"

# 5. 十六进制转十进制（Shell内置方法,无需额外工具,通用）
# 格式:$((16#${十六进制变量//0x/}))  //0x/是去除0x前缀,16#表示按十六进制解析
temp_h_dec=$((16#${TEMP_H//0x/}))
temp_l_dec=$((16#${TEMP_L//0x/}))
humi_h_dec=$((16#${HUMI_H//0x/}))
humi_l_dec=$((16#${HUMI_L//0x/}))
# echo "【十六进制转十进制】温度高:$temp_h_dec,温度低:$temp_l_dec"
# echo "【十六进制转十进制】湿度高:$humi_h_dec,湿度低:$humi_l_dec"

# 6. 拼接为16位原始值（SHT4x:温度/湿度均为16位无符号数,高字节<<8 + 低字节）
temp_raw=$(((temp_h_dec << 8 ) | temp_l_dec))  # 温度原始16位值

humi_raw=$(( (humi_h_dec << 8) | humi_l_dec ))  # 湿度原始16位值

# echo "【16位原始值】温度:$temp_raw,湿度:$humi_raw"

# 7. 按SHT4x手册公式计算实际物理值（温湿度）,适配其他设备只需修改此公式
# 温度公式:T(℃) = -45 + 175 * temp_raw / 65535
# 湿度公式:RH(%) = 100 * humi_raw / 65535
temp_c=$(echo "scale=2; -45 + 175 * $temp_raw / 65535" | bc)  # scale=2保留2位小数
# humi_rh=$(echo "scale=2; -6 + 125 * $humi_raw / 65535" | bc)
humi_rh=$(echo "scale=2; 100 * $humi_raw / 65535" | bc)

echo -e "\n【最终物理值】温度:$temp_c ℃,湿度:$humi_rh %RH"

