#!/bin/bash

MODULE="unknown"

function reset_module
{
	echo 10 > /sys/class/gpio/export               #reset
	echo out > /sys/class/gpio/gpio10/direction

	echo 1 > /sys/class/gpio/gpio10/value          #reset assert
	sleep 1
	echo 0 > /sys/class/gpio/gpio10/value          #reset de-assert
	sleep 0.05
}

#Only support Quetel
function check_module
{
	#Make sure 5G module USB is attached to avoid some problems.
	#For example, after installing PCIe driver for RM500U-CNV, "ifconfig pcie0 up" will fail.
	echo "Checking Quetel 5G module..."
	try_times=20
	for ((i=0;i<$try_times;i++))
	do
		MODULE=`cat /sys/kernel/debug/usb/devices | grep -A 1 "Quectel" | grep Product | awk -F "=" '{print $2}'`
	        if [ "x$MODULE" == "x" ];then
	                if [ $i -eq $try_times ];then
				echo "5G Module is not attached! Try times: $try_times."
				echo "Done!"
	                        exit 1
			else
				echo "5G Module is not attached. Try again 3 seconds later!"
	                fi
	        else
			USB_ID=`cat /sys/kernel/debug/usb/devices | grep -B 1 "Quectel" | grep "Vendor" | awk -F "P: " '{print $2}'`
			sleep 0.5
			echo "5G module is attached."
			echo "Module is: $MODULE $USB_ID"
			echo
	                break
	        fi
	        sleep 3
	done
}	

function rm500u_prepare_pcie
{
	#1.PCIe rescan: Avoid RM500U PCIe mode changed from EP to RC after boot.
	echo "PCIe rescan..."
	echo 1 > /sys/bus/pci/devices/0000\:00\:00.0/rescan
	sleep 0.5
	echo
	
	#2.Check PCIe device
	echo "Checking PCIe device..."
	pci_device=`lspci | grep "Wireless controller: Synopsys, Inc."`
	if [ "x$pci_device" == "x" ];then
		echo "Can not find PCIe device. Abort."
		echo "Make sure 5G module is set to PCIe EP mode."
		echo "send following command by /dev/ttyUSB2 to set RM500U to PCIe EP mode."
		echo "    AT+QCFG=\"pcie/mode\",0"
		echo "    AT+CFUN=1,1"
		echo "Try again after RM500U reset."
		echo
		exit 1
	fi
	echo "PCIe device found."
	echo

	#4.PCIe rescan
	echo "PCIe rescan..."
	echo 1 > /sys/bus/pci/devices/0003\:31\:00.0/remove
	echo 1 > /sys/bus/pci/devices/0003\:30\:00.0/rescan
	sleep 0.5
	echo
}

function rm500u_install_drv
{
	#Install RM500U PCIe driver
	echo "Installing PCIe driver..."
	insmod -f sprd_pcie.ko
	if [ $? -eq 0 ];then
		sleep 2
		echo "Install sprd_pcie.ko success!"
		echo
	else
		echo "Install sprd_pcie.ko failed!"
		echo
		exit 1
	fi
}

function enable_network_interfaces
{
	echo "Open network interface..."
	for i in {0..3}
	do
		ifconfig pcie$i up
		if [ $? -eq 0 ];then
			sleep 1
			echo "pcie$i is up!"
		else
			echo "Can not open pcie$i!"
			echo
			exit 1
		fi
	done
	ifconfig sipa_dummy0 up
	if [ $? -eq 0 ];then
		sleep 1
		echo "sipa_dummy0 is up!"
	else
		echo "Can not open sipa_dummy0!"
	fi
	echo
}

echo

#We need to install driver while USB is attached.
#After reset, usb will reattach which guarantees USB holding the longest time before disattach.
echo "Step 1: Reset 5G module."
reset_module

echo
echo "Step 2: Wait USB attached and check 5G module."
check_module

MODULE_SUPPORT_LIST="RM500U-CNV "
if [ "$MODULE" = "RM500U-CNV" ];then
	echo "Start installing PCIe driver for $MODULE."
	echo
	if [ "x`lsmod | grep sprd_pcie`" != "x" ];then
		echo "Driver is already installed."
		echo "Fix PCIe for $MODULE. PCIe driver will reset net interfaces."
		echo
		rm500u_prepare_pcie
		sleep 0.5
		echo
		exit 0
	fi
	
	echo "Step 3: Prepare PCIe for $MODULE."
	rm500u_prepare_pcie
	
	echo "Step 4: Install PCIe Driver for $MODULE."
	rm500u_install_drv
	
	echo "Step 5: Enable network interfaces."
	sleep 0.5
	enable_network_interfaces
else
	echo "Do not support module: $MODULE."
	echo "Support module(s): $MODULE_SUPPORT_LIST."
fi

echo "Done."
echo
