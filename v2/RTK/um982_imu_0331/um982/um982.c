#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <string.h>
#include "um982_driver.h"
#include "uart.h"
///////////////////////////全局变量申明/////////////////////////////
extern GnssDriver driver;
extern fd;
extern volatile int Interrupt_wd_flag;
extern GnssRecvData nmea_data;;
extern int fd_rtcm; // 读取RTCM的管道
extern int fd_nmea_pipe;  // 输出NMEA的管道
unsigned int GGA_CNT = 0;
int write_cnt = 0;
//////////////////////////////////////////////////////////////////
void um982_gnss_init(unsigned char uart_inst_num)
{
	// Initialize the driver
	printf("GNSS initialing...\n");
	if (!gnss_init(&driver, uart_inst_num)) {
		fprintf(stderr, "Failed to initialize GNSS driver\n");
		return;
	}
	printf("GNSS initial Succeed\n");
	uart_init(fd,(unsigned char)(driver.uart_id),115200,1,0);
	uart_set_trigdepth(fd,driver.uart_id,1);
	/////////////////reconfigure baudrate to 230400/////////////////////////////
	// gnss_send_command(fd,&driver, "CONFIG");
	usleep(200000);
	gnss_send_command(fd,&driver, "CONFIG COM1 230400");
	usleep(200000);
// 	gnss_send_command(fd,&driver, "CONFIG COM1 115200");
	//wait TX FIFO clear
	uart_init(fd,(unsigned char)(driver.uart_id),230400,1,0);
	uart_set_trigdepth(fd,driver.uart_id,1);
	usleep(200000);
	// gnss_send_command(fd,&driver, "CONFIG");
	////////////////////////////////////////////////////////////////////////////
	// Configure the receiver
	printf("GNSS mode seting...\n");
	if(!gnss_set_mode(fd,&driver, MODE_ROVER))
	{
		printf("GNSS mode set Failed\n");
	}
	printf("GNSS mode set Succeed\n");
	
	unsigned char systems[GNSS_SYSTEM_COUNT] = {
		1,  // GPS
		1,  // BDS
		1, // GLO
		1, // GAL
		1, // QZSS
		1  // IRNSS
	};
	gnss_set_systems(fd,&driver, systems);

	// Request position updates
	gnss_request_position(fd,&driver);
	gnss_request_heading(fd,&driver);
	gnss_request_course(fd,&driver);
	gnss_request_satrllite(fd,&driver);
	printf("Ready to get data\n");
}
int um982_gnss_process(unsigned char uart_inst_num)
{

	// Main loop to read data
	int ret = -1;
	if (Interrupt_wd_flag==1) {
		Interrupt_wd_flag = 0;
		ret = gnss_read_data(fd,&driver, &nmea_data, sizeof(nmea_data.nmea) - 1);
	}
	if (ret >= 0 && nmea_data.is_valid) {
		printf("Received: %.255s",nmea_data.nmea);
		// Parse the NMEA message
		gnss_parse_nmea(&driver, nmea_data.nmea);

		// Print position if we have a valid fix
		if (driver.last_position.fix_type > 0) {
			printf("Position: Lat %.6f, Lon %.6f, Alt %.1f, %d satellites\n",
					driver.last_position.latitude,
					driver.last_position.longitude,
					driver.last_position.altitude,
					driver.last_position.num_sats);
			////////////////////////////////////////////////////////////////////
			if (strstr(nmea_data.nmea, "$GNGGA") == nmea_data.nmea )
			{
				if(GGA_CNT%100==0)
				{
					char formatted_output[256];
					// 使用 snprintf 进行格式化，类似于 printf
					int len = snprintf(formatted_output, sizeof(formatted_output),"%s\n",nmea_data.nmea);
					if (len > 0 && fd_nmea_pipe >= 0) 
					{
						// 将格式化后的字符串写入管道
						ssize_t written = write(fd_nmea_pipe, formatted_output, len);
						if (written < 0 && errno != EAGAIN) 
						{
							perror("写入格式化NMEA管道失败");
							return -1;
						}
						else
						{
							write_cnt++;
							printf("写入GGA数据到NMEA管道:%d次\n",write_cnt);
						}
					}
				}
				GGA_CNT++;
			}
			////////////////////////////////////////////////////////////////////
		}
		printf("航向:%f度,模式:%c\n",driver.HeadingPacket.Heading,driver.HeadingPacket.Mode);
		if( (driver.CoursePacket.Mode!='N')&&(driver.CoursePacket.Mode>0) )
		{
			printf("地面真北航向:%f度,地面磁北航向:%f度,地面速率:%fKm/h,地面速率:%f节,模式:%c",
			driver.CoursePacket.CourseTrue,
			driver.CoursePacket.CourseMag,
			driver.CoursePacket.SpeedKm,
			driver.CoursePacket.SpeedKn,
			driver.CoursePacket.Mode
			);
		}
		ret = -1;
	}
	return 0;
}

void interrupt_wd(int signum)
{
	{
		Interrupt_wd_flag=1;
	}
}