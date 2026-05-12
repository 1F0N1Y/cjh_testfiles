import cv2
import datetime
path = "/data/"

device0 = "video0"
device1 = "video1"
device2 = "video2"
device3 = "video3"
device4 = "video11"
device5 = "video12"
device6 = "video13"
device7 = "video14"

gst_str0 = (
    f"v4l2src device=/dev/{device0} ! "
    f"video/x-raw,format=NV12,width=1920,height=1536,framerate=30/1 ! "
    f"clockoverlay text='{device0} | ' time-format='%Y-%m-%d %H:%M:%S' "
    f"halignment=left valignment=top font-desc='Sans, 20' ! "
    f"tee name=t "
    f"t. ! queue ! videoconvert ! mpph264enc bps=4000000 rc-mode=cbr ! " 
    f"h264parse ! matroskamux ! filesink location={path}/{device0}.mkv "
    f"t. ! videoscale ! video/x-raw,width=480,height=384 ! videoconvert ! appsink"
)
gst_str1 = (
    f"v4l2src device=/dev/{device1} ! "
    f"video/x-raw,format=NV12,width=1920,height=1536,framerate=30/1 ! "
    f"clockoverlay text='{device1} | ' time-format='%Y-%m-%d %H:%M:%S' "
    f"halignment=left valignment=top font-desc='Sans, 20' ! "
    f"tee name=t "
    f"t. ! queue ! videoconvert ! mpph264enc bps=4000000 rc-mode=cbr ! " 
    f"h264parse ! matroskamux ! filesink location={path}/{device1}.mkv "
    f"t. ! videoscale ! video/x-raw,width=480,height=384 ! videoconvert ! appsink"
)
gst_str2 = (
    f"v4l2src device=/dev/{device2} ! "
    f"video/x-raw,format=NV12,width=1920,height=1536,framerate=30/1 ! "
    f"clockoverlay text='{device2} | ' time-format='%Y-%m-%d %H:%M:%S' "
    f"halignment=left valignment=top font-desc='Sans, 20' ! "
    f"tee name=t "
    f"t. ! queue ! videoconvert ! mpph264enc bps=4000000 rc-mode=cbr ! " 
    f"h264parse ! matroskamux ! filesink location={path}/{device2}.mkv "
    f"t. ! videoscale ! video/x-raw,width=480,height=384 ! videoconvert ! appsink"
)
gst_str3 = (
    f"v4l2src device=/dev/{device3} ! "
    f"video/x-raw,format=NV12,width=1920,height=1536,framerate=30/1 ! "
    f"clockoverlay text='{device3} | ' time-format='%Y-%m-%d %H:%M:%S' "
    f"halignment=left valignment=top font-desc='Sans, 20' ! "
    f"tee name=t "
    f"t. ! queue ! videoconvert ! mpph264enc bps=4000000 rc-mode=cbr ! " 
    f"h264parse ! matroskamux ! filesink location={path}/{device3}.mkv "
    f"t. ! videoscale ! video/x-raw,width=480,height=384 ! videoconvert ! appsink"
)

gst_str4 = (
    f"v4l2src device=/dev/{device4} ! "
    f"video/x-raw,format=NV12,width=1920,height=1536,framerate=30/1 ! "
    f"clockoverlay text='{device4} | ' time-format='%Y-%m-%d %H:%M:%S' "
    f"halignment=left valignment=top font-desc='Sans, 20' ! "
    f"tee name=t "
    f"t. ! queue ! videoconvert ! mpph264enc bps=4000000 rc-mode=cbr ! " 
    f"h264parse ! matroskamux ! filesink location={path}/{device4}.mkv "
    f"t. ! videoscale ! video/x-raw,width=480,height=384 ! videoconvert ! appsink"
)
gst_str5 = (
    f"v4l2src device=/dev/{device5} ! "
    f"video/x-raw,format=NV12,width=1920,height=1536,framerate=30/1 ! "
    f"clockoverlay text='{device5} | ' time-format='%Y-%m-%d %H:%M:%S' "
    f"halignment=left valignment=top font-desc='Sans, 20' ! "
    f"tee name=t "
    f"t. ! queue ! videoconvert ! mpph264enc bps=4000000 rc-mode=cbr ! " 
    f"h264parse ! matroskamux ! filesink location={path}/{device5}.mkv "
    f"t. ! videoscale ! video/x-raw,width=480,height=384 ! videoconvert ! appsink"
)
gst_str6 = (
    f"v4l2src device=/dev/{device6} ! "
    f"video/x-raw,format=NV12,width=1920,height=1536,framerate=30/1 ! "
    f"clockoverlay text='{device6} | ' time-format='%Y-%m-%d %H:%M:%S' "
    f"halignment=left valignment=top font-desc='Sans, 20' ! "
    f"tee name=t "
    f"t. ! queue ! videoconvert ! mpph264enc bps=4000000 rc-mode=cbr ! " 
    f"h264parse ! matroskamux ! filesink location={path}/{device6}.mkv "
    f"t. ! videoscale ! video/x-raw,width=480,height=384 ! videoconvert ! appsink"
)
gst_str7 = (
    f"v4l2src device=/dev/{device7} ! "
    f"video/x-raw,format=NV12,width=1920,height=1536,framerate=30/1 ! "
    f"clockoverlay text='{device7} | ' time-format='%Y-%m-%d %H:%M:%S' "
    f"halignment=left valignment=top font-desc='Sans, 20' ! "
    f"tee name=t "
    f"t. ! queue ! videoconvert ! mpph264enc bps=4000000 rc-mode=cbr ! " 
    f"h264parse ! matroskamux ! filesink location={path}/{device7}.mkv "
    f"t. ! videoscale ! video/x-raw,width=480,height=384 ! videoconvert ! appsink"
)

cap0 = cv2.VideoCapture(gst_str0, cv2.CAP_GSTREAMER)
if not cap0.isOpened():
    print("无法打开 GStreamer0 管道，请检查环境")
cv2.namedWindow("GstVideo0")

cap1 = cv2.VideoCapture(gst_str1, cv2.CAP_GSTREAMER)
if not cap1.isOpened():
    print("无法打开 GStreamer1 管道，请检查环境")
cv2.namedWindow("GstVideo1")

cap2 = cv2.VideoCapture(gst_str2, cv2.CAP_GSTREAMER)
if not cap2.isOpened():
    print("无法打开 GStreamer2 管道，请检查环境")
cv2.namedWindow("GstVideo1")

cap3 = cv2.VideoCapture(gst_str3, cv2.CAP_GSTREAMER)
if not cap3.isOpened():
    print("无法打开 GStreamer3 管道，请检查环境")
cv2.namedWindow("GstVideo3")

cap4 = cv2.VideoCapture(gst_str4, cv2.CAP_GSTREAMER)
if not cap4.isOpened():
    print("无法打开 GStreamer4 管道，请检查环境")
cv2.namedWindow("GstVideo4")

cap5 = cv2.VideoCapture(gst_str5, cv2.CAP_GSTREAMER)
if not cap5.isOpened():
    print("无法打开 GStreamer5 管道，请检查环境")
cv2.namedWindow("GstVideo5")

cap6 = cv2.VideoCapture(gst_str6, cv2.CAP_GSTREAMER)
if not cap6.isOpened():
    print("无法打开 GStreamer6 管道，请检查环境")
cv2.namedWindow("GstVideo6")

cap7 = cv2.VideoCapture(gst_str7, cv2.CAP_GSTREAMER)
if not cap7.isOpened():
    print("无法打开 GStreamer7 管道，请检查环境")
    cv2.namedWindow("GstVideo7")

while True:
    ret0, frame0 = cap0.read()
    if not ret0:
        break
    cv2.imshow("GstVideo0", frame0)
    cv2.moveWindow("GstVideo0", 0, 0)

    ret1, frame1 = cap1.read()
    if not ret1:
        break
    cv2.imshow("GstVideo1", frame1)
    cv2.resizeWindow("GstVideo1", 480,384)
    cv2.moveWindow("GstVideo1", 480, 0)

    ret2, frame2 = cap2.read()
    if not ret2:
        break
    cv2.imshow("GstVideo2", frame2)
    cv2.moveWindow("GstVideo2", 960, 0)

    ret3, frame3 = cap3.read()
    if not ret3:
        break
    cv2.imshow("GstVideo3", frame3)
    cv2.moveWindow("GstVideo3", 1440, 0)

    ret4, frame4 = cap4.read()
    if not ret4:
        break
    cv2.imshow("GstVideo4", frame4)
    cv2.moveWindow("GstVideo4", 0, 500)

    ret5, frame5 = cap5.read()
    if not ret5:
        break
    cv2.imshow("GstVideo5", frame5)
    cv2.moveWindow("GstVideo5", 480, 500)

    ret6, frame6 = cap6.read()
    if not ret6:
        break
    cv2.imshow("GstVideo6", frame6)
    cv2.moveWindow("GstVideo6", 960, 500)

    ret7, frame7 = cap7.read()
    if not ret7:
        break
    cv2.imshow("GstVideo7", frame7)
    cv2.moveWindow("GstVideo7", 1440, 500)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap0.release()
cap1.release()
cap2.release()
cap3.release()
cap4.release()
cap5.release()
cap6.release()
cap7.release()




cv2.destroyAllWindows()