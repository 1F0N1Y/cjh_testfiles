#!/bin/bash

v4l2-ctl -d /dev/video22 \
  --set-fmt-video=width=3840,height=2160,pixelformat=NV12 \
  --stream-mmap=3 \
  --stream-skip=10 \
  --stream-to=./cif22.out \
  --stream-count=1 \
  --stream-poll

ffmpeg -f rawvideo -pix_fmt nv12 -s 3840x2160 -i cif22.out -frames:v 1 cif22.png
