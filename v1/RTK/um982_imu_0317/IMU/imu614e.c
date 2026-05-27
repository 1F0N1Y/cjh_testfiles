/*
 * imu614e.c
 *
 *  Created on: Jun 5, 2025
 *      Author: lishilin
 */

#include <string.h>
#include <stdio.h>
#include <unistd.h>

#include "uart.h"
#include "imu614e.h"

// extern XScuGic InterruptController; 	     /* Instance of the Interrupt Controller */

// void IMU614DriverHandler(void *CallbackRef);

/**
 * @brief Sends a raw command to the IMU614E sensor through UART
 *
 * This function sends raw command data to the IMU614E sensor using the configured UART interface.
 *
 * @param cmd Pointer to the command buffer to be sent
 * @param length Number of bytes to send from the command buffer
 * @return 0 if successful transmission (all bytes sent), -1 if transmission failed
 */
int imu614e_send_cmd_raw(int fd, char *cmd, unsigned int length)
{
	if (uart_send_datas(fd,IMU614E_UART_INST_NUM, cmd, length) == length) {
		return 0;
	}
	else {
		return -1;
	}
}

/**
 * @brief Sends a command to the IMU614E device with payload data
 *
 * This function constructs and sends a command packet to the IMU614E device.
 * The packet includes a header, command ID, payload length, payload data,
 * and a 32-bit CRC checksum.
 *
 * @param cmd The command ID to send to the device
 * @param payload Pointer to the payload data buffer
 * @param payload_length Length of the payload data in bytes
 *
 * @return Returns the result from imu614e_send_cmd_raw():
 *         - 0 on success
 *         - negative value on error
 *
 * @note Maximum payload length is defined by IMU614E_PAYLOAD_MAX_LENGTH
 * @note CRC-32 is calculated on all packet bytes except the CRC field itself
 */
int imu614e_send_cmd(int fd, imu614e_id_t cmd, unsigned char *payload, unsigned int payload_length)
{
	imu614e_packet_t packet;
	unsigned int total_length = sizeof(packet.head) + sizeof(packet.id) + sizeof(packet.length) + payload_length + IMU614E_PACKER_CRC_SIZE;
	unsigned int crc;

	// Fill the packet structure
	packet.head = IMU614E_PACKET_HEAD_USER; // user input header
	packet.id = cmd;
	packet.length = payload_length;
	if (payload_length > 0 && payload_length < IMU614E_PAYLOAD_MAX_LENGTH && payload != NULL) {
		memcpy(packet.payload, payload, payload_length);
	}

	// Calculate checksum (simple sum of all bytes)
	crc = imu614e_calculate_crc32((unsigned char *)&packet, total_length - IMU614E_PACKER_CRC_SIZE);
	packet.payload[payload_length] = crc & 0xFF; 				// CRC low byte
	packet.payload[payload_length + 1] = (crc >> 8) & 0xFF; 	// CRC third byte
	packet.payload[payload_length + 2] = (crc >> 16) & 0xFF; 	// CRC second byte
	packet.payload[payload_length + 3] = (crc >> 24) & 0xFF; 	// CRC high byte

	// Send the command
	return imu614e_send_cmd_raw(fd,(char *)&packet, total_length);
}

static const unsigned int crc32_tab[256] = {
    0x00000000, 0x77073096, 0xEE0E612C, 0x990951BA, 0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3,
    0x0EDB8832, 0x79DCB8A4, 0xE0D5E91E, 0x97D2D988, 0x09B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91,
    0x1DB71064, 0x6AB020F2, 0xF3B97148, 0x84BE41DE, 0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7,
    0x136C9856, 0x646BA8C0, 0xFD62F97A, 0x8A65C9EC, 0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5,
    0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172, 0x3C03E4D1, 0x4B04D447, 0xD20D85FD, 0xA50AB56B,
    0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940, 0x32D86CE3, 0x45DF5C75, 0xDCD60DCF, 0xABD13D59,
    0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423, 0xCFBA9599, 0xB8BDA50F,
    0x2802B89E, 0x5F058808, 0xC60CD9B2, 0xB10BE924, 0x2F6F7C87, 0x58684C11, 0xC1611DAB, 0xB6662D3D,
    0x76DC4190, 0x01DB7106, 0x98D220BC, 0xEFD5102A, 0x71B18589, 0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433,
    0x7807C9A2, 0x0F00F934, 0x9609A88E, 0xE10E9818, 0x7F6A0DBB, 0x086D3D2D, 0x91646C97, 0xE6635C01,
    0x6B6B51F4, 0x1C6C6162, 0x856530D8, 0xF262004E, 0x6C0695ED, 0x1B01A57B, 0x8208F4C1, 0xF50FC457,
    0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA, 0xFCB9887C, 0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65,
    0x4DB26158, 0x3AB551CE, 0xA3BC0074, 0xD4BB30E2, 0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB,
    0x4369E96A, 0x346ED9FC, 0xAD678846, 0xDA60B8D0, 0x44042D73, 0x33031DE5, 0xAA0A4C5F, 0xDD0D7CC9,
    0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086, 0x5768B525, 0x206F85B3, 0xB966D409, 0xCE61E49F,
    0x5EDEF90E, 0x29D9C998, 0xB0D09822, 0xC7D7A8B4, 0x59B33D17, 0x2EB40D81, 0xB7BD5C3B, 0xC0BA6CAD,
    0xEDB88320, 0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A, 0xEAD54739, 0x9DD277AF, 0x04DB2615, 0x73DC1683,
    0xE3630B12, 0x94643B84, 0x0D6D6A3E, 0x7A6A5AA8, 0xE40ECF0B, 0x9309FF9D, 0x0A00AE27, 0x7D079EB1,
    0xF00F9344, 0x8708A3D2, 0x1E01F268, 0x6906C2FE, 0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7,
    0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC, 0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43, 0x60B08ED5,
    0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4, 0x4FDFF252, 0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B,
    0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6, 0x41047A60, 0xDF60EFC3, 0xA867DF55, 0x316E8EEF, 0x4669BE79,
    0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236, 0xCC0C7795, 0xBB0B4703, 0x220216B9, 0x5505262F,
    0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92, 0x5CB36A04, 0xC2D7FFA7, 0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D,
    0x9B64C2B0, 0xEC63F226, 0x756AA39C, 0x026D930A, 0x9C0906A9, 0xEB0E363F, 0x72076785, 0x05005713,
    0x95BF4A82, 0xE2B87A14, 0x7BB12BAE, 0x0CB61B38, 0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7, 0x0BDBDF21,
    0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E, 0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777,
    0x88085AE6, 0xFF0F6A70, 0x66063BCA, 0x11010B5C, 0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45,
    0xA00AE278, 0xD70DD2EE, 0x4E048354, 0x3903B3C2, 0xA7672661, 0xD06016F7, 0x4969474D, 0x3E6E77DB,
    0xAED16A4A, 0xD9D65ADC, 0x40DF0B66, 0x37D83BF0, 0xA9BCAE53, 0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9,
    0xBDBDF21C, 0xCABAC28A, 0x53B39330, 0x24B4A3A6, 0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF,
    0xB3667A2E, 0xC4614AB8, 0x5D681B02, 0x2A6F2B94, 0xB40BBE37, 0xC30C8EA1, 0x5A05DF1B, 0x2D02EF8D
};

/**
 * @brief Calculates CRC32 checksum for given data
 *
 * This function implements CRC32 calculation by using a lookup table (crc32_tab)
 * and processing each byte of input data through the standard CRC32 algorithm.
 *
 * @param data Pointer to the input data buffer
 * @param length Number of bytes in the input data buffer
 * @return Calculated CRC32 checksum
 *
 * @note The function assumes the existence of crc32_tab lookup table
 * @note Initial CRC value is set to 1
 */
unsigned int imu614e_calculate_crc32(const unsigned char *data, unsigned int length)
{
	unsigned int crc = 1; 	// Initial value
	for (unsigned int i = 0; i < length; i++) {
		crc = crc32_tab[(crc ^ data[i]) & 0xFF] ^ (crc >> 8);
	}
	return crc;
}

/**
 * @brief Saves IMU614E configuration data to flash memory
 *
 * This function initiates saving of the current IMU614E configuration parameters
 * to the device's non-volatile flash memory. The configuration will persist
 * after power cycles.
 *
 * @return 0 if successful, -1 if failed to save configuration
 */
int imu614e_save_data2flash(int fd)
{
	imu614e_cmd_data_t cmd_data={0};
	//memset(&cmd_data, 0, )
	cmd_data.param1 = 0;
	cmd_data.param3 = 0;
	if (imu614e_send_cmd(fd,IMU614E_CMD_DATA2FLASH, (unsigned char *)&cmd_data, sizeof(imu614e_cmd_data_t))) {
		printf("Failed to save configuration.\n");
		return -1;
	}

	return 0;
}

/**
 * @brief Performs a soft reset of the IMU614E device
 *
 * Sends a soft reset command to the IMU614E device using the IMU614E_CMD_SRESET command.
 * 
 * @return 0 on success, -1 if the soft reset command fails
 */
int imu614e_reset(int fd)
{
	imu614e_cmd_data_t cmd_data={0};
	
	if (imu614e_send_cmd(fd,IMU614E_CMD_SRESET, (unsigned char *)&cmd_data, sizeof(imu614e_cmd_data_t))) {
		printf("Failed to softreset.\n");
		return -1;
	}

	return 0;
}

/**
 * @brief Configures the baud rate for the IMU614E device
 *
 * This function performs the following operations:
 * 1. Sets up the baud rate configuration command
 * 2. Sends the configuration to the device
 * 3. Saves the configuration to flash memory
 * 4. Performs a soft reset of the device
 *
 * @param baud_rate The desired baud rate to be configured
 *
 * @return 0 on success, -1 on failure
 *         Failures can occur during:
 *         - Output configuration setting
 *         - Saving to flash
 *         - Device reset
 */
int imu614e_config_baud_rate(int fd, unsigned int baud_rate)
{
	imu614e_cmd_data_t cmd_data;

	// Initialize the IMU614E device
	memset(&cmd_data, 0, sizeof(imu614e_cmd_data_t));
	cmd_data.param1 = baud_rate;
	cmd_data.param3 = IMU614E_PARAM_PARAM_BAUD_RATE;
	if (imu614e_send_cmd(fd,IMU614E_CMD_OUTPUT_CFG, (unsigned char *)&cmd_data, sizeof(imu614e_cmd_data_t))) {
		printf("Failed to set output configuration.\n");
		return -1;
	}

	if (imu614e_save_data2flash(fd)) {
		printf("Failed to save configuration.\n");
		return -1;
	}

	if (imu614e_reset(fd)) {
		printf("Failed to softreset.\n");
		return -1;
	}

	return 0;
}
/**
 * @brief Sets the output mode for the IMU614E device
 * 
 * @param mode The desired output mode to set (imu614e_out_mode_t type)
 * 
 * @return int Returns 0 on success, -1 on failure
 * 
 * This function configures the output mode of the IMU614E device by sending
 * the appropriate command with the specified mode parameter. It uses the 
 * IMU614E_CMD_SET_OUT_MODE command to change the device's output settings.
 */
int imu614e_set_output_mode(int fd, imu614e_out_mode_t mode)
{
	imu614e_cmd_data_t cmd_data;

	// Set the output mode
	memset(&cmd_data, 0, sizeof(imu614e_cmd_data_t));
	cmd_data.param1 = mode;
	cmd_data.param3 = 0;
	if (imu614e_send_cmd(fd,IMU614E_CMD_SET_OUT_MODE, (unsigned char *)&cmd_data, sizeof(imu614e_cmd_data_t))) {
		printf("Failed to set output mode.\n");
		return -1;
	}

	return 0;
}

/**
 * @brief Sets the AHRS (Attitude and Heading Reference System) output frequency
 *
 * This function configures the output frequency for AHRS data on the IMU614E sensor.
 * It sends a command to the device using IMU614E_CMD_OUTPUT_CFG with the specified
 * frequency parameter.
 *
 * @param freq Desired output frequency value
 *
 * @return 0 on success, -1 on failure
 */
int imu614e_set_ahrs_output_freq(int fd, unsigned int freq)
{
	imu614e_cmd_data_t cmd_data;

	// Set the AHRS output frequency
	memset(&cmd_data, 0, sizeof(imu614e_cmd_data_t));
	cmd_data.param1 = freq;
	cmd_data.param3 = IMU614E_PARAM_PARAM_AHRS_FREQ;
	if (imu614e_send_cmd(fd,IMU614E_CMD_OUTPUT_CFG, (unsigned char *)&cmd_data, sizeof(imu614e_cmd_data_t))) {
		printf("Failed to set AHRS output frequency.\n");
		return -1;
	}

	return 0;
}

/**
 * @brief Set the coordinate system for the IMU614E device
 *
 * This function configures the coordinate system of the IMU614E sensor by sending
 * the appropriate command with the specified coordinate system parameter.
 *
 * @param coordinate_system The coordinate system configuration value to be set
 *
 * @return 0 on success, -1 on failure
 */
int imu614e_set_coordinate_system(int fd, unsigned int coordinate_system)
{
	imu614e_cmd_data_t cmd_data;

	// Set the coordinate system
	memset(&cmd_data, 0, sizeof(imu614e_cmd_data_t));
	cmd_data.param1 = coordinate_system;
	cmd_data.param3 = IMU614E_PARAM_PARAM_COORDINATE_SYSTEM;
	if (imu614e_send_cmd(fd,IMU614E_CMD_OUTPUT_CFG, (unsigned char *)&cmd_data, sizeof(imu614e_cmd_data_t))) {
		printf("Failed to set coordinate system.\n");
		return -1;
	}
	return 0;
}


/**
 * @brief Initializes the IMU614E device with specific configurations
 *
 * This function performs the following initialization steps:
 * 1. Initializes UART communication with initial baud rate of 115200
 * 2. Changes baud rate to 921600
 * 3. Sets coordinate system to NED (North-East-Down)
 * 4. Configures output mode to AHRS
 * 5. Sets AHRS output frequency to 100Hz
 * 6. Saves configurations to flash memory
 * 7. Performs soft reset
 * 8. Initializes GIC (Generic Interrupt Controller)
 *
 * @return 0 on successful initialization
 */
int imu614e_init(int fd)
{
	uart_init(fd,IMU614E_UART_INST_NUM,115200,1,0);//921600
	uart_set_trigdepth(fd,IMU614E_UART_INST_NUM,1);
	// Initialize the IMU614E device
	imu614e_config_baud_rate(fd,115200);
	sleep(1);
	uart_init(fd,IMU614E_UART_INST_NUM,115200,1,0);
	uart_set_trigdepth(fd,IMU614E_UART_INST_NUM,1);
	// Set the IMU614E coordinate system to NED
	imu614e_set_coordinate_system(fd,101);
	sleep(1);
	// Set the output mode to IMU data
	imu614e_set_output_mode(fd,IMU614E_OUT_MODE_AHRS);
	sleep(1);
	// Set the AHRS output frequency to 1Hz
	imu614e_set_ahrs_output_freq(fd,1);
	sleep(1);
	// save data to flash
	imu614e_save_data2flash(fd);
	sleep(1);
	// soft reset chip
	imu614e_reset(fd);
	while (uart_is_rx_fifo_noempty(fd,IMU614E_UART_INST_NUM)) 
	{
		uart_read(fd,IMU614E_UART_INST_NUM);
	}
	if(!uart_is_rx_fifo_noempty(fd,IMU614E_UART_INST_NUM))
	{
		printf("RX FIFO CLEAR\n");
	}
	return 0;
}


