#!/bin/bash
insmod -f driver/pcie_driver.ko 
chmod +x 1553B/app_1553b
./1553B/app_1553b
