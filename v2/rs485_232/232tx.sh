#!/bin/bash
chmod +x uart_rw
./uart_rw -d /dev/ttyS0 -w -s 8
