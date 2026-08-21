/* Copyright 2018 Tronlong Elec. Tech. Co. Ltd. All Rights Reserved. */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <sys/time.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <errno.h>
#include <stdbool.h>
#include <libgen.h>
#include <signal.h>
#include <getopt.h>

/* UART配置宏定义 */
#define UART_BAUDRATE           B115200      /* 波特率 */
#define UART_READ_TIMEOUT_SEC   5            /* 读取超时时间（秒） */
#define UART_READ_TIMEOUT_USEC  0            /* 读取超时时间（微秒） */

#define NOPASS_CONDITIONS 3
#define INADEQUATE_CONDITIONS 10

enum Mode { READ, WRITE, LOOPBACK };

int init_serial(int *fd, const char *dev) {
    struct termios opt;

    if (fd == NULL || dev == NULL) {
        fprintf(stderr, "Error: Invalid parameters\n");
        return -1;
    }

    /* open serial device */
    if ((*fd = open(dev, O_RDWR | O_NOCTTY)) < 0) {
        perror("open()");
        return -1;
    }

    /* Get current serial port settings */
    if (tcgetattr(*fd, &opt) < 0) {
        perror("tcgetattr()");
        close(*fd);
        *fd = -1;
        return -1;
    }

    /* 8N1, enable receiver, ignore modem control lines. */
    opt.c_cflag &= ~(CSIZE | PARENB | PARODD | CSTOPB | CRTSCTS);
    opt.c_cflag |= (CS8 | CREAD | CLOCAL);

    /* Raw input: no CR/LF conversion, no parity checks, no software flow control. */
    opt.c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP |
                     INLCR | IGNCR | ICRNL | IXON | IXOFF | IXANY | INPCK);
    opt.c_iflag |= IGNPAR;

    /* Raw output and local mode. */
    opt.c_oflag &= ~OPOST;
    opt.c_lflag &= ~(ICANON | ECHO | ECHOE | ECHONL | ISIG | IEXTEN);

    /*
     * serial_read() uses select() for timeout handling, so keep read()
     * packet-friendly: return immediately with currently available bytes.
     */
    opt.c_cc[VMIN] = 0;
    opt.c_cc[VTIME] = 0;

    /* Set input and output baud rate */
    if (cfsetispeed(&opt, UART_BAUDRATE) < 0 || 
        cfsetospeed(&opt, UART_BAUDRATE) < 0) {
        perror("cfsetspeed()");
        close(*fd);
        *fd = -1;
        return -1;
    }

    /* Flush stale input/output data before applying settings. */
    if (tcflush(*fd, TCIOFLUSH) < 0) {
        perror("tcflush()");
        close(*fd);
        *fd = -1;
        return -1;
    }

    /* Apply settings */
    if (tcsetattr(*fd, TCSANOW, &opt) < 0) {
        perror("tcsetattr()");
        close(*fd);
        *fd = -1;
        return -1;
    }

    return 0;
}

/**
 * @brief 关闭串口设备
 * @param fd 串口文件描述符指针
 * @return 0=成功，-1=错误
 */
int close_serial(int *fd) {
    if (fd == NULL || *fd < 0) {
        return -1;
    }

    if (close(*fd) < 0) {
        perror("close()");
        return -1;
    }

    *fd = -1;
    return 0;
}

/**
 * @brief 发送数据到串口
 * @param fd 串口文件描述符指针
 * @param data 数据缓冲区
 * @param size 数据大小
 * @return 实际发送的字节数，-1=错误
 */
int serial_write(int *fd, const char *data, size_t size) {
    if (fd == NULL || *fd < 0 || data == NULL || size == 0) {
        return -1;
    }

    int ret = write(*fd, data, size);
    if (ret < 0) {
        perror("write()");
        tcflush(*fd, TCOFLUSH);
    }

    return ret;
}

/**
 * @brief 检查串口是否有接收数据
 * @param fd 串口文件描述符指针
 * @return 1=有数据可读，0=无数据，-1=错误
 */
int uart_is_rx_ready(int *fd) {
    fd_set rfds;
    struct timeval timeout = {0, 0};  /* Non-blocking check */
    
    if (fd == NULL || *fd < 0) {
        return -1;
    }
    
    FD_ZERO(&rfds);
    FD_SET(*fd, &rfds);
    
    int ret = select(*fd + 1, &rfds, NULL, NULL, &timeout);
    if (ret < 0) {
        perror("select()");
        return -1;
    }
    
    return (FD_ISSET(*fd, &rfds)) ? 1 : 0;
}

/**
 * @brief 从串口读取数据
 * @param fd 串口文件描述符指针
 * @param data 接收缓冲区
 * @param size 要读取的字节数
 * @return 实际读取的字节数，0=超时或无数据，-1=错误
 */
int serial_read(int *fd, char *data, size_t size) {
    if (fd == NULL || *fd < 0 || data == NULL || size == 0) {
        return -1;
    }

    size_t read_left = size;
    ssize_t read_size = 0;
    char *read_ptr = data;
    struct timeval timeout;
    fd_set rfds;

    memset(data, 0, size);

    while (read_left > 0) {
        FD_ZERO(&rfds);
        FD_SET(*fd, &rfds);
        
        timeout.tv_sec = UART_READ_TIMEOUT_SEC;
        timeout.tv_usec = UART_READ_TIMEOUT_USEC;

        int ret = select(*fd + 1, &rfds, NULL, NULL, &timeout);
        if (ret < 0) {
            perror("select()");
            return -1;
        } else if (ret == 0) {
            /* Timeout */
            break;
        }

        if (FD_ISSET(*fd, &rfds)) {
            read_size = read(*fd, read_ptr, read_left);
            if (read_size < 0) {
                perror("read()");
                return -1;
            } else if (read_size == 0) {
                /* EOF */
                break;
            }

            read_ptr += read_size;
            read_left -= read_size;
        }
    }

    return (size - read_left);
}
