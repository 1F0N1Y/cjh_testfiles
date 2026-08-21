v4l2-ctl -d /dev/video0 --set-fmt-video=width=1920,height=1536,\
pixelformat=UYVY --stream-mmap=3 --stream-skip=3 \
--stream-to=./cif0.out --stream-count=1 --stream-poll
sleep 1
v4l2-ctl -d /dev/video1 --set-fmt-video=width=1920,height=1536,\
pixelformat=UYVY --stream-mmap=3 --stream-skip=3 \
--stream-to=./cif1.out --stream-count=1 --stream-poll
sleep 1
v4l2-ctl -d /dev/video2 --set-fmt-video=width=1920,height=1536,\
pixelformat=UYVY --stream-mmap=3 --stream-skip=3 \
--stream-to=./cif2.out --stream-count=1 --stream-poll
sleep 1
v4l2-ctl -d /dev/video3 --set-fmt-video=width=1920,height=1536,\
pixelformat=UYVY --stream-mmap=3 --stream-skip=3 \
--stream-to=./cif3.out --stream-count=1 --stream-poll
sleep 1
v4l2-ctl -d /dev/video11 --set-fmt-video=width=1920,height=1536,\
pixelformat=UYVY --stream-mmap=3 --stream-skip=3 \
--stream-to=./cif11.out --stream-count=1 --stream-poll
sleep 1
v4l2-ctl -d /dev/video12 --set-fmt-video=width=1920,height=1536,\
pixelformat=UYVY --stream-mmap=3 --stream-skip=3 \
--stream-to=./cif12.out --stream-count=1 --stream-poll
sleep 1
v4l2-ctl -d /dev/video13 --set-fmt-video=width=1920,height=1536,\
pixelformat=UYVY --stream-mmap=3 --stream-skip=3 \
--stream-to=./cif13.out --stream-count=1 --stream-poll
sleep 1
v4l2-ctl -d /dev/video14 --set-fmt-video=width=1920,height=1536,\
pixelformat=UYVY --stream-mmap=3 --stream-skip=3 \
--stream-to=./cif14.out --stream-count=1 --stream-poll

#图片转换
ffmpeg -f rawvideo -pix_fmt uyvy422 -s 1920x1536 -i cif0.out -f image2 cif0.png
ffmpeg -f rawvideo -pix_fmt uyvy422 -s 1920x1536 -i cif1.out -f image2 cif1.png
ffmpeg -f rawvideo -pix_fmt uyvy422 -s 1920x1536 -i cif2.out -f image2 cif2.png
ffmpeg -f rawvideo -pix_fmt uyvy422 -s 1920x1536 -i cif3.out -f image2 cif3.png

ffmpeg -f rawvideo -pix_fmt uyvy422 -s 1920x1536 -i cif11.out -f image2 cif11.png
ffmpeg -f rawvideo -pix_fmt uyvy422 -s 1920x1536 -i cif12.out -f image2 cif12.png
ffmpeg -f rawvideo -pix_fmt uyvy422 -s 1920x1536 -i cif13.out -f image2 cif13.png
ffmpeg -f rawvideo -pix_fmt uyvy422 -s 1920x1536 -i cif14.out -f image2 cif14.png


# v4l2-ctl -d /dev/video22 --set-fmt-video=width=3840,height=2160,\
# pixelformat=NV12 --stream-mmap=3 --stream-skip=3 \
# --stream-to=./cif4.out --stream-count=1 --stream-poll

# ffmpeg -f rawvideo -pix_fmt nv12 -s 3840x2160 -i cif4.out -f image2 cif4.png