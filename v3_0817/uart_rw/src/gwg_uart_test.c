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

#define RS232
// #define RS485
#define RS422

#define NOPASS_CONDITIONS 3
#define INADEQUATE_CONDITIONS 10

/* Exit flag */
volatile bool g_quit = false;

void sig_handle(int arg) {
    g_quit = true;
}


int init_serial(int *fd, const char *dev) {
    struct termios opt;

    /* open serial device */
    if ((*fd = open(dev, O_RDWR)) < 0) {
        perror("open()");
        return -1;
    }

    /* define termois */
    if (tcgetattr(*fd, &opt) < 0) {
        perror("tcgetattr()");
        return -1;
    }

    opt.c_lflag  &= ~(ICANON | ECHO | ECHOE | ISIG);
    opt.c_oflag  &= ~OPOST;

    /* Character length, make sure to screen out this bit before setting the data bit */
    opt.c_cflag &= ~CSIZE;

    /* No hardware flow control */
    opt.c_cflag &= ~CRTSCTS;

    /* 8-bit data length */
    opt.c_cflag |= CS8;

    /* 1-bit stop bit */
    opt.c_cflag &= ~CSTOPB;

    /* No parity bit */
    opt.c_iflag |= IGNPAR;

    /* Output mode */
    opt.c_oflag = 0;
    
    /* No active terminal mode */
    opt.c_lflag = 0;

    /* Input baud rate */
    if (cfsetispeed(&opt, B115200) < 0)
        return -1;

    /* Output baud rate */
    if (cfsetospeed(&opt, B115200) < 0)
        return -1;

    /* Overflow data can be received, but not read */
    if (tcflush(*fd, TCIFLUSH) < 0)
        return -1;

    if (tcsetattr(*fd, TCSANOW, &opt) < 0)
        return -1;

    return 0;
}

int serial_write(int *fd, const char *data, size_t size) {
    int ret = write(*fd, data, size);
    if ( ret < 0 ) {
        perror("write");
        tcflush(*fd, TCOFLUSH);
    }

    return ret;
}


int run_write_mode(char *dev, size_t size) {
    int fd = -1;
    int ret = -1;

    ret = init_serial(&fd, dev);
    if (ret < 0) {
        close(fd);
        return -1;
    }

    printf("Mode : write\n");
    if (size <= 0) {
        printf("Error : Incorrect size settings\n");
        exit(INADEQUATE_CONDITIONS);
    }

    int i = 0;
    char context;
    size_t write_size = 0;
    while (!g_quit) {
        if (i > 7)
            i = 0;
        context = (char)('0' + i);
            
        write_size += serial_write(&fd, &context, sizeof(context));
        i ++;

        if (size == write_size)
            break;
    }

    printf("send size: %zd\n", write_size);
    return 0;
}



int main(int argc, char *argv[]) {
    int c = 0;
    int flag = 0;
    int mode = -1;
    size_t size = 0;
    char *dev = NULL;
    int ret = -1;

    /* Ctrl+c handler */
    signal(SIGINT, sig_handle);

#ifdef RS232
    /* RS232 test, Uart0 */
    dev = "/dev/ttyS0";
    run_write_mode(dev, size);
#endif/* RS232 */

#ifdef RS422
    /* RS422 test, Uart3 */
    dev = "/dev/ttyS3";
    run_write_mode(dev, size);
    /* RS422 test, Uart5 */
    dev = "/dev/ttyS5";
    run_write_mode(dev, size);
#endif/* RS422 */

#ifdef RS485
    /* RS485 test, Uart8 */
    /*
        TODO TODO TODO TODO TODO
        添加GPIO方向设置，控制RE/DE电平
    echo 39 > /sys/class/gpio/export
    echo out > /sys/class/gpio/gpio39/direction
    echo 138 > /sys/class/gpio/export
    echo out > /sys/class/gpio/gpio138/direction
    stty -F /dev/ttyS8 ispeed 115200 ospeed 115200 cs8

    echo 1 > /sys/class/gpio/gpio15/value
    echo 1 > /sys/class/gpio/gpio138/value//3588发送

    echo 0 > /sys/class/gpio/gpio15/value
    echo 0 > /sys/class/gpio/gpio138/value//3588接收

    ./uart_rw -d /dev/ttyS8 -w -s 8

    */   
   
    


    dev = "/dev/ttyS8";
    run_write_mode(dev, size);
    /* RS485 test, Uart9 */
    /*
        TODO TODO TODO TODO TODO
        添加GPIO方向设置，控制RE/DE电平
    echo 119 > /sys/class/gpio/export
    echo out > /sys/class/gpio/gpio119/direction
    echo 120 > /sys/class/gpio/export
    echo out > /sys/class/gpio/gpio120/direction
    stty -F /dev/ttyS9 ispeed 115200 ospeed 115200 cs8

    echo 1 > /sys/class/gpio/gpio119/value
    echo 1 > /sys/class/gpio/gpio120/value#3588发送

    echo 0 > /sys/class/gpio/gpio119/value
    echo 0 > /sys/class/gpio/gpio120/value#3588接收

    ./uart_rw -d /dev/ttyS9 -w -s 8
    */    
    dev = "/dev/ttyS9";
    run_write_mode(dev, size);
#endif/* RS485 */
    return 0;
}
