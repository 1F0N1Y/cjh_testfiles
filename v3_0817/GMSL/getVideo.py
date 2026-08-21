# -*- coding: gbk -*-

import cv2
import sys

# 配置参数
DATA_PATH = "/data/"
DEVICES = ["video0", "video1", "video2", "video3",
           "video11", "video12", "video13", "video14"]
#DEVICES = ["video1", "video2",
#            "video12", "video13"]
WINDOW_TITLE_PREFIX = "GstVideo"
DISPLAY_COLS = 4
#DISPLAY_COLS = 2
DISPLAY_ROWS = 2
PREVIEW_WIDTH = 480
PREVIEW_HEIGHT = 384

def build_gst_pipeline(device, save_path):
    """构建 GStreamer 管道字符串，包含保存文件和预览输出"""
    return (
        f"v4l2src device=/dev/{device} ! "
        f"video/x-raw,format=NV12,width=1920,height=1536,framerate=30/1 ! "
        f"clockoverlay text='{device} | ' time-format='%Y-%m-%d %H:%M:%S' "
        f"halignment=left valignment=top font-desc='Sans, 20' ! "
        f"tee name=t "
        f"t. ! queue ! videoconvert ! mpph264enc bps=4000000 rc-mode=cbr ! "
        f"h264parse ! matroskamux ! filesink location={save_path}/{device}.mkv "
        f"t. ! videoscale ! video/x-raw,width={PREVIEW_WIDTH},height={PREVIEW_HEIGHT} ! "
        f"videoconvert ! appsink"
    )

def main():
    caps = []
    windows = []

    # 打开所有摄像头
    for idx, dev in enumerate(DEVICES):
        pipeline = build_gst_pipeline(dev, DATA_PATH)
        cap = cv2.VideoCapture(pipeline, cv2.CAP_GSTREAMER)
        if not cap.isOpened():
            print(f"错误：无法打开设备 {dev}，请检查 GStreamer 管道或设备权限")
            # 清理已打开的资源
            for c in caps:
                c.release()
            cv2.destroyAllWindows()
            sys.exit(1)
        caps.append(cap)

        win_name = f"{WINDOW_TITLE_PREFIX}{idx}"
        cv2.namedWindow(win_name, cv2.WINDOW_NORMAL)
        cv2.resizeWindow(win_name, PREVIEW_WIDTH, PREVIEW_HEIGHT)
        windows.append(win_name)

    # 计算窗口布局位置
    positions = []
    for row in range(DISPLAY_ROWS):
        for col in range(DISPLAY_COLS):
            x = col * PREVIEW_WIDTH
            y = row * PREVIEW_HEIGHT
            positions.append((x, y))

    print("按 'q' 键退出...")
    while True:
        # 读取所有帧并显示
        for idx, cap in enumerate(caps):
            ret, frame = cap.read()
            if not ret:
                print(f"警告：设备 {DEVICES[idx]} 读取失败，可能已断开")
                # 这里可以尝试重连，但简单起见直接退出
                break
            win_name = windows[idx]
            cv2.imshow(win_name, frame)
            cv2.moveWindow(win_name, *positions[idx])

        # 如果读取失败则退出
        if not ret:
            print("因读取失败，退出程序")
            break

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    # 释放资源
    for cap in caps:
        cap.release()
    cv2.destroyAllWindows()

if __name__ == "__main__":
    main()
