#!/bin/bash

candump can0&
# echo "can0 test"
# ip link set can0 down
# ip link set can0 type can bitrate 500000
# ip link set can0 up
# # cansend can0 123#1122334455667788
# candump can0&

echo "can1 test"
ip link set can1 down
ip link set can1 type can bitrate 500000
ip link set can1 up
cansend can1 123#1122334455667788

# echo "can0 FD test"
# ip link set can0 down
# ip link set can0 type can bitrate 500000 sample-point 0.8 dbitrate 500000 dsample-point 0.8 fd on
# ip link set can0 up
# cansend can0 123##300112233445566778899aabbccddeeff

echo "can1 FD test"
ip link set can1 down
ip link set can1 type can bitrate 500000 sample-point 0.8 dbitrate 500000 dsample-point 0.8 fd on
ip link set can1 up
cansend can1 123##300112233445566778899aabbccddeeff

