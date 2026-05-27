
import socket
import base64
import time
import fcntl
import struct
import os

NTRIP_SERVER = "103.143.19.54"
NTRIP_PORT = 8002  
MOUNTPOINT = "RTCM32_GGB"
USERNAME = "45psr010"
PASSWORD = "64523"
RTCM_FIFO_NAME = "/tmp/rtcm_fifo"
GGA_FIFO_NAME = "/tmp/um982_nmea_fifo"

# NETWORK_INTERFACE = "pcie0"    #5g
NETWORK_INTERFACE = "wlp1s0"    #wifi

GGA_STRING = "$GNGGA,063152.00,2813.89523221,N,11252.46295247,E,1,16,1.1,68.5834,M,-16.6174,M,,*68\r\n"

def bind_to_device(s, device):
    sockaddr = struct.pack('16s', device.encode('utf-8'))
    s.setsockopt(socket.SOL_SOCKET, socket.SO_BINDTODEVICE, sockaddr)

def get_rtcm():
    user_pass = f"{USERNAME}:{PASSWORD}"
    auth_str = base64.b64encode(user_pass.encode('utf-8')).decode('utf-8')

    request = (
        f"GET /{MOUNTPOINT} HTTP/1.0\r\n"
        f"User-Agent: NTRIP PythonClient/1.0\r\n"
        f"Authorization: Basic {auth_str}\r\n"
        f"\r\n"
    )
    if not os.path.exists(GGA_FIFO_NAME):
        os.mkfifo(GGA_FIFO_NAME, 0o666)
        print(f"管道 {GGA_FIFO_NAME} 已创建")
    print(f"正在打开管道 {GGA_FIFO_NAME}...")

    if not os.path.exists(RTCM_FIFO_NAME):
        os.mkfifo(RTCM_FIFO_NAME, 0o666)
        print(f"管道 {RTCM_FIFO_NAME} 已创建")
    print(f"正在打开管道 {RTCM_FIFO_NAME}...")  

    try:
        cnt = 0
        print(f"正在打开管道 {GGA_FIFO_NAME}...")
        gga_fd = os.open(GGA_FIFO_NAME, os.O_RDONLY | os.O_NONBLOCK)
        gga_fifo = os.fdopen(gga_fd, "r")
        gga = gga_fifo.readline()
        print(f"GGA Received {len(gga)} bytes")
        print(f"收到的GGA字符串: {gga}")
        print(f"Connecting to {NTRIP_SERVER}:{NTRIP_PORT}...")
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        bind_to_device(s, NETWORK_INTERFACE)
        s.settimeout(10)
        s.connect((NTRIP_SERVER, NTRIP_PORT))
        
        s.sendall(request.encode('utf-8'))
        
        response = s.recv(1024).decode('utf-8')
        print(f"Server response: {response.strip()}")
        
        if "200 OK" not in response:
            print("Authentication failed or wrong mountpoint.")
            return

        print(f"Sending GGA: {gga.strip()}")
        s.sendall(gga.encode('utf-8'))
        time.sleep(1)
        # rtcm_fd = os.open(RTCM_FIFO_NAME, os.O_WRONLY | os.O_NONBLOCK)
        rtcm_fifo = open(RTCM_FIFO_NAME, "wb")
        
        # rtcm_fifo = open("test_rtcm.log", "wb")

        sendGGAstring = GGA_STRING.encode('utf-8')#赋初值
        print(f"Receiving RTCM data, saving to {RTCM_FIFO_NAME}...")
        # with open(RTCM_FIFO_NAME, "wb") as f:


        while True:
            cnt += 1
            print(f"cnt = {cnt}")
            gga = gga_fifo.readline()
            print(f"cnt = {cnt}")

            if len(gga)> 1:
                sendGGAstring = gga.encode('utf-8')
                print(f"GGA Received {len(sendGGAstring)} bytes")
                print(f"收到的GGA字符串: {gga}")
                
            else:
                print(f"GGA Received {len(gga)} bytes")
                print(f"收到的GGA字符串: {gga}")

            s.sendall(sendGGAstring)
            print("get rtcm data")
            data = s.recv(4096)
            if not data:
                print("Connection closed by server.")
                break
            rtcm_fifo.write(data)
            print(f"Received {len(data)} bytes") 
    except Exception as e:
        print(f"Error: {e}")
    finally:
        s.close()
        rtcm_fifo.close()
        gga_fifo.close()

if __name__ == "__main__":
    get_rtcm()
