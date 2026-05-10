#!/bin/bash
insmod -f driver/pcie_driver.ko -f
chmod +x flexray_note2/app_flexray
./flexray_note2/app_flexray
