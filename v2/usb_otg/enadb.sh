#!/bin/bash
echo usb_adb_en > /etc/init.d/.usb_config
/usr/bin/usbdevice restart
