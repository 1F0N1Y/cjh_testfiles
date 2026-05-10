#!/bin/bash

roscore &

python listener.py &

python talker.py

sleep 5

kill %1
