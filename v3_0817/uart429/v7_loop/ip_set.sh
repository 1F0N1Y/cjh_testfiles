#!/bin/bash
# network_monitor.sh

# 设置变量
TARGET_IP="169.254.181.58"
ETH0_IP="169.254.181.30"
INTERFACE="eth0"

echo "开始网络监控脚本"
echo "目标IP: $TARGET_IP"
echo "网卡接口: $INTERFACE"
echo "设置的IP地址: $ETH0_IP"
echo "按 Ctrl+C 停止脚本"

#insmod ./pcie/pcie_driver.ko

# 无限循环
while true; do
    # 尝试ping目标IP
    if ping -c 3 -W 2 $TARGET_IP &> /dev/null; then
        echo "$(date): 可以ping通 $TARGET_IP"
    else
        echo "$(date): 无法ping通 $TARGET_IP，正在设置 $INTERFACE 的IP地址..."
        ifconfig eth0 169.254.181.30
        
        echo "$(date): $INTERFACE IP地址已设置为 $ETH0_IP"
    fi
done