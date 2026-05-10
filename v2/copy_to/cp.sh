#!/bin/bash
chmod +x charge 
chmod +x thread_led

cp charge /usr/local/bin/
cp thread_led /usr/local/bin/
cp charge.service  /etc/systemd/system/
cp thread_led.service  /etc/systemd/system/
sleep 1
systemctl enable thread_led.service
systemctl enable charge.service

