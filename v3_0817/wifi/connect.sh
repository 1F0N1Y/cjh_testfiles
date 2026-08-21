#!/bin/bash
nmcli r wifi on
nmcli dev wifi connect "wifi名字" password "密码"

ntpdate -u pool.ntp.org
sleep 10

hwclock -w
