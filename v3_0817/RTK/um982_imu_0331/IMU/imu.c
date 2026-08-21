#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <string.h>
#include "imu614e.h"
#include "position_algorithms.h"
#include "int.h"
imu614e_recv_packet_t imu614e_last_recv_packet = {
	.packet = {
		.head = 0, // Default head for IMU output
		.id = 0, // Initialize ID to 0
		.length = 0, // Initialize length to 0
		.payload = {0} // Initialize payload to zero
	}, 		// Initialize the packet structure
	.is_valid = 0 // Initially, the packet is not valid
}; // IMU614E packet structure

imu614e_recv_data_t imu614e_recv_data = {
	.index = 0,
	.state = IMU614E_WAIT_AA,
	.packet = {
		.head = 0, // Default head for IMU output
		.id = 0,
		.length = 0,
		.payload = {0} // Initialize payload to zero
	},
	.crc = 0
};

imu614e_packet_align_data_t last_imu_data;
imu_position last_imu_position_data = {
		.accx = 0,
		.accy = 0,
		.accz = 0,
		.x_offset = 0,
		.y_offset = 0,
		.z_offset = 0,
};

imu_position position = {
		.accx = 0,
		.accy = 0,
		.accz = 0,
		.vel_x = 0,
		.vel_y = 0,
		.vel_z = 0,
		.x_offset = 0,
		.y_offset = 0,
		.z_offset = 0,
		.time = 0,
};
//////////////////////////全局变量定义///////////////////////////////////
volatile int Interrupt_imu_flag = 0;
volatile int intr_imu_count = 0;
////////////////////////////////////////////////////////////////////////
void imu614e_rx_process(int fd)
{
	unsigned int ByteCnt = 0;
	while (1==uart_is_rx_fifo_noempty(fd,IMU614E_UART_INST_NUM)) {
		unsigned char byte = uart_read(fd,IMU614E_UART_INST_NUM);
		// printf("0x%x\n",byte);
		intr_imu_count++;
		imu614e_recv_data_t *recv_data = &imu614e_recv_data;
		ByteCnt++;
		// sleep(1);
		switch (recv_data->state) {
			case IMU614E_WAIT_AA:
				if (byte == 0xAA) {
					recv_data->state = IMU614E_WAIT_55;
				}
				break;
			case IMU614E_WAIT_55:
				if (byte == 0x55) {
					recv_data->state = IMU614E_WAIT_ID0;
					recv_data->packet.head = IMU614E_PACKET_HEAD_IMU;
				} else {
					recv_data->state = IMU614E_WAIT_AA;
				}
				break;
			case IMU614E_WAIT_ID0:
				recv_data->packet.id = byte;
				recv_data->state = IMU614E_WAIT_ID1;
				break;
			case IMU614E_WAIT_ID1:
				recv_data->packet.id |= byte << 8; 		// Combine low and high byte
				if (recv_data->packet.id != IMU614E_ID_DATA &&
				    recv_data->packet.id != IMU614E_ID_STATUS &&
				    recv_data->packet.id != IMU614E_ID_PARAM &&
					recv_data->packet.id != IMU614E_ID_ACK) {
					printf("Received unknown ID: %02X\n", recv_data->packet.id);
					recv_data->state = IMU614E_WAIT_AA; // Reset state
					break;
				}

				recv_data->state = IMU614E_WAIT_LENGTH0;
				break;
			case IMU614E_WAIT_LENGTH0:
				recv_data->packet.length = byte;
				recv_data->state = IMU614E_WAIT_LENGTH1;
				break;
			case IMU614E_WAIT_LENGTH1:
				recv_data->packet.length |= byte << 8; 		// Combine low and high byte
				if (recv_data->packet.length > 0 && recv_data->packet.length <= IMU614E_PAYLOAD_MAX_LENGTH) {
					recv_data->index = 0;
					recv_data->state = IMU614E_WAIT_PAYLOAD;
				} else {
					// No payload, go to CRC state
					recv_data->state = IMU614E_WAIT_CRC0;
				}
				break;
			case IMU614E_WAIT_PAYLOAD:
				if (recv_data->index < recv_data->packet.length) {
					recv_data->packet.payload[recv_data->index++] = byte;
				}
				if (recv_data->index == recv_data->packet.length) {
					recv_data->state = IMU614E_WAIT_CRC0;
				}
				break;
			case IMU614E_WAIT_CRC0:
				recv_data->crc = byte;
				recv_data->state = IMU614E_WAIT_CRC1;
				break;
			case IMU614E_WAIT_CRC1:
				recv_data->crc |= byte << 8; 		// Combine low and second byte
				recv_data->state = IMU614E_WAIT_CRC2;
				break;
			case IMU614E_WAIT_CRC2:
				recv_data->crc |= byte << 16; 		// Combine low, second and third byte
				recv_data->state = IMU614E_WAIT_CRC3;
				break;
			case IMU614E_WAIT_CRC3:
			{
				unsigned int calc_crc;
				recv_data->crc |= byte << 24; 		// Combine all four bytes
				calc_crc = imu614e_calculate_crc32((unsigned char *)&recv_data->packet, recv_data->packet.length +
						sizeof(recv_data->packet.head) + sizeof(recv_data->packet.id) + sizeof(recv_data->packet.length));
				if (recv_data->crc == calc_crc) {
//					printf("Received packet: ID=%02X, Length=%d\n", recv_data->packet.id, recv_data->packet.length);
					// Copy the received packet to the last received packet structure
					imu614e_last_recv_packet.packet.head = recv_data->packet.head;
					imu614e_last_recv_packet.packet.id = recv_data->packet.id;
					imu614e_last_recv_packet.packet.length = recv_data->packet.length;
					memcpy(&imu614e_last_recv_packet.packet.payload, &recv_data->packet.payload, recv_data->packet.length + IMU614E_PACKER_CRC_SIZE);
					imu614e_last_recv_packet.is_valid = 1; // Mark the packet as valid
				}
				else {
					printf("imu data crc error, recv crc 0x%x, calc crc 0x%x.\n", recv_data->crc, calc_crc);
				}
				recv_data->state = IMU614E_WAIT_AA; // Reset state for next packet
			}
		}
	}
	
}
void imu614e_process()
{
	if (imu614e_last_recv_packet.is_valid) {
	// Process the last received packet
	imu614e_last_recv_packet.is_valid = 0; // Reset the valid flag after processing
//			imu614e_packet_align_data_t *packet = &imu614e_last_recv_packet.packet;
	last_imu_data.head = imu614e_last_recv_packet.packet.head;
	last_imu_data.id = imu614e_last_recv_packet.packet.id;
	last_imu_data.length = imu614e_last_recv_packet.packet.length;
	memcpy(last_imu_data.payload, imu614e_last_recv_packet.packet.payload, imu614e_last_recv_packet.packet.length);
	switch (last_imu_data.id) {
		case IMU614E_ID_DATA:
		{
			// Process IMU data packet
			imu614e_ahrs_data_t *ahrs_data = (imu614e_ahrs_data_t *)last_imu_data.payload;
			vect_3 acc;
			double dt;

			dt = 0.01;
			if (position.time == 0) {
				position.time = ahrs_data->timer;
			}
			dt = ahrs_data->timer - position.time;
			remove_gravity(&acc, ahrs_data->acc_x, ahrs_data->acc_y,
					ahrs_data->acc_z, ahrs_data->roll, ahrs_data->pitch, ahrs_data->yaw);

			position_integrate(&position, &acc, dt);
			position.time = ahrs_data->timer;

//					printf("current position:time=%f, x=%f, y= %f, z=%f.\n", position.time, position.x_offset, position.y_offset, position.z_offset);

			// Print the IMU data
			printf("IMU Data Packet: timer=%u, pitch=%f, roll=%f, yaw=%f, "
				"acc_x=%f, acc_y=%f, acc_z=%f, "
				"gyro_x=%f, gyro_y=%f, gyro_z=%f, temperature=%f\n",
				ahrs_data->timer, ahrs_data->pitch, ahrs_data->roll,
				ahrs_data->yaw, ahrs_data->acc_x, ahrs_data->acc_y,
				ahrs_data->acc_z, ahrs_data->gyro_x, ahrs_data->gyro_y,
				ahrs_data->gyro_z, ahrs_data->temperature);

			break;
		}
		case IMU614E_ID_STATUS:
		{
			// Process status packet
			imu614e_status_data_t *status_data = (imu614e_status_data_t *)last_imu_data.payload;
			// Print the status data
			printf("Status Packet: software_version=%u, hardware_version=%u, "
				"rev=%u, sn0=%u, sn1=%u, sn2=%u, board_version=%u\n",
				status_data->software_version, status_data->hardware_version,
				status_data->rev, status_data->sn0, status_data->sn1,
				status_data->sn2, status_data->board_version);
			break;
		}
		case IMU614E_ID_PARAM:
		{
			// Process parameter packet
			imu614e_cmd_data_t *param_data = (imu614e_cmd_data_t *)last_imu_data.payload;
			// Print the parameter data
			if (param_data->param3 == IMU614E_PARAM_PARAM_AHRS_FREQ) {
				printf("Parameter Packet: AHRS Frequency=%f Hz\n", param_data->param1);
			} else if (param_data->param3 == IMU614E_PARAM_PARAM_BAUD_RATE) {
				printf("Parameter Packet: Baud Rate=%f\n", param_data->param1);
			} else if (param_data->param3 == IMU614E_PARAM_PARAM_COORDINATE_SYSTEM) {
				printf("Parameter Packet: Coordinate System=%f\n", param_data->param1);
			} else if (param_data->param3 == IMU614E_PARAM_PARAM_GYRO_X_OFF) {
				printf("Parameter Packet: X off=%f\n", param_data->param1);
			} else if (param_data->param3 == IMU614E_PARAM_PARAM_GYRO_Y_OFF) {
				printf("Parameter Packet: Y off=%f\n", param_data->param1);
			} else if (param_data->param3 == IMU614E_PARAM_PARAM_GYRO_Z_OFF) {
				printf("Parameter Packet: Z off=%f\n", param_data->param1);
			} else if (param_data->param3 == IMU614E_PARAM_PARAM_FILTER) {
				printf("Parameter Packet: Filter=%f\n", param_data->param1);
			} else {
				printf("Unknown Parameter Packet: param3=%u, param1=%f, param2=%f, param4=%u, param5=%d, param6=%d\n",
					param_data->param3, param_data->param1, param_data->param2,
					param_data->param4, param_data->param5, param_data->param6);
			}
			break;
		}
		case IMU614E_ID_ACK:
		{
			unsigned short cmd, result;

			cmd = *(unsigned short *)(last_imu_data.payload);
			result = *(unsigned short *)(&last_imu_data.payload[2]);
			printf("imu ack: cmd %x, result %x.\n", cmd, result);
			break;
		}
		default:
			printf("Unknown Packet ID: 0x%04X\n", last_imu_data.id);
	}
	}
}
void interrupt_imu(int signum)
{
	{
		Interrupt_imu_flag=1;
	}
}