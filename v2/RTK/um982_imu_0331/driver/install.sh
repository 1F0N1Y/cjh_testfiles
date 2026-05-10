#!/bin/bash
insmod	422_irq_drv.ko
insmod imu_irq_drv.ko
insmod wd_irq_drv.ko
insmod pcie_driver.ko -f
