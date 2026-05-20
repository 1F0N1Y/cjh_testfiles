#!/bin/bash

nmcli dev set eth0 managed no
ifconfig eth0 192.168.137.10