#!/bin/bash
set -e

CAN0=can0
CAN1=can1
BITRATE=500000

cleanup() {
    echo "=== 清理 ==="
    kill $DUMP_PID 2>/dev/null || true
    ip link set $CAN0 down 2>/dev/null || true
    ip link set $CAN1 down 2>/dev/null || true
    echo "can0/can1 已关闭"
}
trap cleanup EXIT

echo "=== Step 1: 初始化 can0/can1 (标准CAN, ${BITRATE}bps) ==="
for iface in $CAN0 $CAN1; do
    ip link set $iface down 2>/dev/null || true
    ip link set $iface type can bitrate $BITRATE
    ip link set $iface up
    echo "$iface: $(ip -details link show $iface | grep -oP 'state \K\S+' | xargs)"
done

echo ""
echo "=== Step 2: can0 发送 → can1 接收 (标准帧) ==="
candump $CAN1 &
DUMP_PID=$!
sleep 0.3
cansend $CAN0 123#1122334455667788
cansend $CAN0 456#AABBCCDD
sleep 0.5
kill $DUMP_PID 2>/dev/null || true
wait $DUMP_PID 2>/dev/null || true

echo ""
echo "=== Step 3: can1 发送 → can0 接收 (标准帧) ==="
candump $CAN0 &
DUMP_PID=$!
sleep 0.3
cansend $CAN1 789#DEADBEEF12345678
cansend $CAN1 ABC#FEEDFACEC0FFEE11
sleep 0.5
kill $DUMP_PID 2>/dev/null || true
wait $DUMP_PID 2>/dev/null || true

echo ""
echo "=== Step 4: 切换到 CAN FD 模式 ==="
for iface in $CAN0 $CAN1; do
    ip link set $iface down
    ip link set $iface type can bitrate $BITRATE sample-point 0.8 \
        dbitrate $BITRATE dsample-point 0.8 fd on
    ip link set $iface up
    echo "$iface FD: $(ip -details link show $iface | grep -qi 'fd' && echo on || echo off)"
done

echo ""
echo "=== Step 5: can0 发送 → can1 接收 (CAN FD 帧) ==="
candump $CAN1 &
DUMP_PID=$!
sleep 0.3
cansend $CAN0 123##300112233445566778899aabbccddeeff
cansend $CAN0 456##210AABBCCDDEEFF11223344
sleep 0.5
kill $DUMP_PID 2>/dev/null || true
wait $DUMP_PID 2>/dev/null || true

echo ""
echo "=== Step 6: can1 发送 → can0 接收 (CAN FD 帧) ==="
candump $CAN0 &
DUMP_PID=$!
sleep 0.3
cansend $CAN1 789##300DEADBEEF12345678AABBCCDD
cansend $CAN1 ABC##21011223344FEEDFACEC0FFEE
sleep 0.5
kill $DUMP_PID 2>/dev/null || true
wait $DUMP_PID 2>/dev/null || true

echo ""
echo "=== 回环测试完成 ==="
