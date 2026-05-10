#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <termios.h>
#include <time.h>
#include <sys/select.h>

//#define DEBUG_PRINTF	
#ifdef	DEBUG_PRINTF
	#define DEBUGFMT "%s(%d)-%s: "
	#define DEBUGARGS	__FILE__,__LINE__,__FUNCTION__

#define SERIALDBG(format, ...) \
	printf(DEBUGFMT "debug: " format, DEBUGARGS, ## __VA_ARGS__)


#else /* DEBUG_PRINTF */
#define SERIALDBG(format, ...)
#endif


static struct termios uartsave;
static struct termios uartset;
static struct termios uartnew;


static int open_serial(char *dev) {
	int fd;
	fd = open(dev, O_RDWR|O_NOCTTY|O_NDELAY, 0);
	if ( fd < 1 ) {
		fprintf(stderr, "open <%s> error %s\n", dev, strerror(errno));
		return -1;
	}

	return fd;
}

static void close_serial(int pf) {
	/* restore original terminal settings on exit */
	tcsetattr(pf, TCSANOW, &uartset);
	close(pf);
}

static void termios_setup(int pf,speed_t speed_param) {
    tcgetattr(pf, &uartsave);
    uartset = uartsave;
    cfsetospeed(&uartset, speed_param);
    cfsetispeed(&uartset, speed_param);

	// Space calibration
	uartset.c_cflag &= ~ CSIZE;  	// Countless according to a bit mask
	uartset.c_cflag |= CS8;		    // 8 bits of data
	uartset.c_cflag &= ~ CSTOPB; 	// If set CSTOPB, 2 stop bits (do not set is a stop bits)
	uartset.c_cflag &= ~ PARODD;    // even parity is used
	uartset.c_cflag |= PARENB;	    // enable calibration
	//uartset.c_cflag &= ~ PARENB;	// no calibration
	uartset.c_cflag &= ~ CRTSCTS;   // No flow control
	//uartset.c_cflag |= CRTSCTS;
	
    // if not development, just like serial port terminal, 
    // without the need for data transmission serial port to handle, 
    // then use the original Mode (Raw Mode) way to communication, 
    // setting as follows:

	// will CR mapped to litton precision; 
	// Start exports hardware flow control; 
	// Start entrance software flow control;
	// Allow characters restart flow control
	uartset.c_iflag &= ~ ( ICRNL | IXON | IXOFF | IXANY );	
	uartset.c_lflag &= ~ ( ICANON | ECHO | ECHOE | ISIG );
	uartset.c_cc[VMIN] = 0;
	uartset.c_cc[VQUIT] = 0;
	uartset.c_cflag |= CREAD; // enable receiving

    tcsetattr(pf, TCSANOW, &uartset);
    tcgetattr(pf, &uartnew);
}

/* send len bytes data in buffer */
static int serial_write(int fd, const void *buf, int len, struct timeval *write_tv) {
	int 	count;
	int 	ret;
	fd_set	output;
	struct timeval timeout;

	ret = 0;
	count = 0;

	timeout.tv_sec = write_tv->tv_sec;
	timeout.tv_usec = write_tv->tv_usec;

	FD_ZERO(&output);
	FD_SET(fd, &output);
	
	do{	/* listen */	
		ret = select(fd + 1, NULL, &output, NULL, &timeout);
		if (ret == -1) { /* error */
			perror("select()");
			return -1;
		} else if (ret) { /* write buffer */
			ret = write(fd, (char *) buf + count, len);
			if (ret < 1) {	
				fprintf(stderr, "write error %s\n", strerror(errno));
                return -1;
			}
			count += ret;
			len -= ret;
		}	
		else { /* timeout */
			SERIALDBG("time out.\n");
			return -EAGAIN;
		}
	} while (len > 0);

	SERIALDBG("write count=%d\n",count);

	return count;
}

/* read information from serial */
int uart_recv(int fd, char *data, int datalen, struct timeval *write_tv) {
    int len = 0;
    int ret;
    fd_set fs_read;
    struct timeval tv_timeout;

    tv_timeout.tv_sec = write_tv->tv_sec;
    tv_timeout.tv_usec = write_tv->tv_usec;

    FD_ZERO(&fs_read);
    FD_SET(fd, &fs_read);

    ret = select(fd + 1, &fs_read, NULL, NULL, &tv_timeout);
    if (ret < 0) {
        perror("select");
        return -1;
    } else if (ret == 0) {
        printf("timeout occurred\n");
        return -1;
    }

    if (FD_ISSET(fd, &fs_read)) {
        len = read(fd, data, datalen);
        if (len < 0) {
            perror("read");
            return -1;
        }
        data[len] = '\0';  // null-terminate the string
        printf("received %d bytes\n", len);
	//if (strstr(data, "OK") != NULL) {
            return len;
        //} 
        //else {
        //   return -1;
        //}
    }

    return 0;
}

int main(int argc, char **argv) {
	int fd;
    char sms[128]; 
	char data[128];
	struct timeval tv;

    char buf1[1024];
    int len = 0;
    int bytes_sent = 0 ;

    memset(buf1, 0, sizeof(buf1));  // initialize buffer

    /* command line */
    if (argc != 4) {
        printf("usage: %s <<device>> <<phonenumber>> <<text>> \n"
               "eg: %s /dev/ttyUSB1 13723634521 message \n", argv[0], argv[0]);
        return -1;
    }
	
    /* open serial */
	fd = open_serial(argv[1]);
	if(fd < 1)
		return -1;
	
	termios_setup(fd, B115200);
    	tcflush(fd, TCIOFLUSH);

	tv.tv_sec = 5;
	tv.tv_usec = 0;

    // set as text mode
    const char *text_mode = "AT+CMGF=1\r";
    bytes_sent = serial_write(fd, text_mode, strlen(text_mode), &tv);
    if (bytes_sent < 0) {
        printf("failed to send data\n");
        goto err;
    } else {
        printf("succeed sent %d bytes: %s\n", bytes_sent, text_mode);
    }

    len = uart_recv(fd, buf1, sizeof(buf1) - 1, &tv);
    if (len < 0) {
        printf("serial receive fail\n");
        goto err;
    }
    sleep(1);

    // set character format
    memset(buf1, 0, sizeof(buf1));  // initialize buffer
    const char *char_format = "AT+CSCS=\"GSM\"\r";
    bytes_sent = serial_write(fd, char_format, strlen(char_format), &tv);
    if (bytes_sent < 0) {
        printf("failed to send data\n");
        goto err;
    } else {
        printf("succeed sent %d bytes: %s\n", bytes_sent, char_format);
    }

    len = uart_recv(fd, buf1, sizeof(buf1) - 1, &tv);
    if (len < 0) {
        printf("serial receive fail\n");
        goto err;
    }
    sleep(1);

    /* send sms */
	snprintf(sms, sizeof(sms), "AT+CMGS=\"%s\"\r", argv[2]);
    serial_write(fd, sms, strlen(sms), &tv);
	sleep(2);
    
	snprintf(data, sizeof(data), "%s\x1A", argv[3]);
	serial_write(fd, data, strlen(data), &tv);
	
	sleep(2);

    /* release */
    close_serial(fd);
    return 0;

err: 
    close_serial(fd);
	return -1;
}
