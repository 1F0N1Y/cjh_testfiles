/*
 * imu614e.h
 *
 *  Created on: Jun 5, 2025
 *      Author: lishilin
 */

#ifndef SRC_IMU614E_H_
#define SRC_IMU614E_H_

#include <stdlib.h>

#include "uart.h"

#define INTC_IMU_INT_ID	XPS_FPGA1_INT_ID

#define RS422_UART_INST_NUM        (0)
#define IMU614E_UART_INST_NUM      (2)
#define IMU614E_PACKET_HEAD_IMU	    0x55AA 	// swap bytes for short type store.
#define IMU614E_PACKET_HEAD_USER	0xAA55	// swap bytes for short type store.

#define IMU614E_AHRS_DATA_SIZE		0x2C  	// Size of AHR data in bytes
#define IMU614E_PACKER_CRC_SIZE	4

#define IMU614E_READ_PARAM_PAYLOAD_SIZE	0x18
#define IMU614E_GET_DATA_PAYLOAD_SIZE	0x2C

#define IMU614E_PARAM_PARAM_BAUD_RATE		3
#define IMU614E_PARAM_PARAM_COORDINATE_SYSTEM		4
#define IMU614E_PARAM_PARAM_GYRO_X_OFF		8
#define IMU614E_PARAM_PARAM_GYRO_Y_OFF		9
#define IMU614E_PARAM_PARAM_GYRO_Z_OFF		10
#define IMU614E_PARAM_PARAM_AHRS_FREQ		21
#define IMU614E_PARAM_PARAM_FILTER		    31

#define IMU614E_PAYLOAD_MAX_LENGTH		0xFF // Maximum payload length

typedef enum {
    IMU614E_WAIT_AA = 0x00, // Waiting for 0xAA
    IMU614E_WAIT_55 = 0x01, // Waiting for 0x55
    IMU614E_WAIT_ID0 = 0x02, // Waiting for ID low byte
    IMU614E_WAIT_ID1 = 0x03, // Waiting for ID high byte
    IMU614E_WAIT_LENGTH0 = 0x04, // Waiting for length low byte
    IMU614E_WAIT_LENGTH1 = 0x05, // Waiting for length high byte
    IMU614E_WAIT_PAYLOAD = 0x06, // Waiting for payload data
    IMU614E_WAIT_CRC0 = 0x07, // Waiting for CRC low byte
    IMU614E_WAIT_CRC1 = 0x08, // Waiting for CRC seond byte
    IMU614E_WAIT_CRC2 = 0x09, // Waiting for CRC third byte
    IMU614E_WAIT_CRC3 = 0x0A, // Waiting for CRC high byte
} imu614e_recv_state_t;

typedef struct {
    unsigned short head;    // 0xAA55 for IMU output, 0x55AA for user input
    unsigned short id;
    unsigned short length;  // Length of the data field
    unsigned char payload[IMU614E_PAYLOAD_MAX_LENGTH];    // data field
} *imu614e_packet_ptr_t, imu614e_packet_t;

typedef struct {
    unsigned int index;
    imu614e_recv_state_t state; // Current state of the receiver
    imu614e_packet_t packet; // Received packet structure
    unsigned int crc;       // CRC value
} imu614e_recv_data_t;

typedef struct {
	unsigned int head;
	unsigned int id;
	unsigned int length;
	unsigned char payload[IMU614E_PAYLOAD_MAX_LENGTH];
}  imu614e_packet_align_data_t;

typedef struct {
	imu614e_packet_align_data_t packet;    // Pointer to the received packet structure
    unsigned char is_valid;     // Flag to indicate if the packet is updated
} imu614e_recv_packet_t;

typedef enum {
    IMU614E_CMD_GET_STATUS = 0x01,
    IMU614E_CMD_DATA = 0x02,
    IMU614E_CMD_SET_OUT_MODE = 0x03,
    IMU614E_CMD_DATA2FLASH = 0x05,
    IMU614E_CMD_READ_PARAM = 0x06,
    IMU614E_CMD_SRESET = 0x09,
    IMU614E_CMD_OUTPUT_CFG = 0x0E,
    
    IMU614E_ID_DATA = 0x02,
    IMU614E_ID_STATUS = 0x00FF,
    IMU614E_ID_PARAM = 0x7530,
	IMU614E_ID_ACK = 0x753D
} imu614e_id_t;

typedef struct {
    unsigned int timer;          // Timer value
    float pitch;         // Pitch angle in degrees
    float roll;          // Roll angle in degrees
    float yaw;           // Yaw angle in degrees
    float acc_x;        // Acceleration in X direction in m/s^2
    float acc_y;        // Acceleration in Y direction in m/s^2
    float acc_z;        // Acceleration in Z direction in m/s^2
    float gyro_x;       // Gyroscope X axis in degrees/s
    float gyro_y;       // Gyroscope Y axis in degrees/s
    float gyro_z;       // Gyroscope Z axis in degrees/s
    float temperature;  // IMU temperature in degrees Celsius
} imu614e_ahrs_data_t;

typedef struct {
    unsigned int software_version;  // Software version
    unsigned int hardware_version;  // Hardware version
    unsigned short rev;
    unsigned int sn0;          // Serial number part 0
    unsigned int sn1;          // Serial number part 1
    unsigned int sn2;          // Serial number part 2
    unsigned int board_version;      // Board version
    unsigned char rev1[16];      // Reserved for future use
} imu614e_status_data_t;

typedef struct {
    float param1;  // Parameter 1
    float param2;  // Parameter 2
    unsigned int param3; // Parameter 3
    unsigned int param4; // Parameter 4
    int param5;   // Parameter 5
    int param6;   // Parameter 6 
} imu614e_cmd_data_t;

typedef struct {
    unsigned short head;    // 0xAA55 for IMU output
    unsigned short id;      // Command ID
    unsigned short length;  // Length of the data field
    unsigned short ack;      // Acknowledgment field
    unsigned short result;    // Result field
    unsigned int crc;      // CRC field
} imu614e_ack_packet_t;

typedef enum {
    IMU614E_OUT_MODE_CMD = 0x00, // commad output mode
    IMU614E_OUT_MODE_AHRS = 0x01, // AHRS data output mode
} imu614e_out_mode_t;

int imu614e_send_cmd_raw(int fd, char *cmd, unsigned int length);
unsigned int imu614e_calculate_crc32(const unsigned char *data, unsigned int length);
int imu614e_send_cmd(int fd, imu614e_id_t cmd, unsigned char *payload, unsigned int payload_length);
// int imu614e_config_baud_rate(unsigned int baud_rate);
int imu614e_set_ahrs_output_freq(int fd, unsigned int freq);
int imu614e_set_coordinate_system(int fd, unsigned int coordinate_system);
int imu614e_set_output_mode(int fd, imu614e_out_mode_t mode);
int imu614e_save_data2flash(int fd);
int imu614e_reset(int fd );
int imu614e_init(int fd );

#endif /* SRC_IMU614E_H_ */
