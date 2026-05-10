#!/bin/bash
echo 39 > /sys/class/gpio/export
echo 138 > /sys/class/gpio/export
echo out > /sys/class/gpio/gpio39/direction
echo out > /sys/class/gpio/gpio138/direction
echo 0   > /sys/class/gpio/gpio39/value #D1	
echo 0   > /sys/class/gpio/gpio138/value #R0 send
chmod +x uart_rw

./uart_rw -d /dev/ttyS8 -r -s 8
