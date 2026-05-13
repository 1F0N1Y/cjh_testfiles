#!/bin/bash
nmcli r wifi on
nmcli dev wifi connect "xixi" password "ccccccca"

ntpdate -u pool.ntp.org
sleep 10

hwclock -w