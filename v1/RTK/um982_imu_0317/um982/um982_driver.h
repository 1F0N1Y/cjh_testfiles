/*
 * um982_driver.h
 *
 *  Created on: May 27, 2025
 *      Author: lishilin
 */

#ifndef SRC_UM982_DRIVER_H_
#define SRC_UM982_DRIVER_H_

#include "uart.h"

#define UM982_UART_INST_NUM                 1
#define UM982_SEND_CMD(cmd)                 uart_send_str(fd,UM982_UART_INST_NUM, cmd)
#define UM982_READ(recv_buff, length)       uart_read_datas(UM982_UART_INST_NUM, recv_buff, length)

// GNSS system definitions
typedef enum {
    GNSS_GPS = 0,
    GNSS_BDS,
    GNSS_GLO,
    GNSS_GAL,
    GNSS_QZSS,
    GNSS_IRNSS,
    GNSS_SYSTEM_COUNT
} GnssSystem;

// Receiver modes
typedef enum {
    MODE_ROVER = 0,
    MODE_BASE,
    MODE_HEADING2
} ReceiverMode;

// Position data structure
typedef struct {
    double latitude;    // in degrees
    double longitude;   // in degrees
    double altitude;     // in meters
    unsigned int utc_time;      // UTC time in seconds since epoch
    float hdop;          // horizontal dilution of precision
    unsigned char num_sats;    // number of satellites used
    unsigned char fix_type;    // 0=no fix, 1=SPP, 2=DGPS, 3=RTK Float, 4=RTK Fixed
} PositionData;

// Satellite information
typedef struct {
    unsigned char prn;         // satellite PRN number
    unsigned char elevation;   // in degrees
    unsigned short azimuth;    // in degrees
    unsigned char snr;        // signal-to-noise ratio (0-99 dB-Hz)
    unsigned char used;          // whether satellite is used in solution
} SatelliteInfo;

// Heading information
typedef struct 
{
    double Heading;          //in degrees
    unsigned char Mode;     //A:自主定位 E:惯导 M:手动输入 S:模拟器 V:数据不可用

}HeadingInfo;

//Course infomation
typedef struct 
{
    double CourseTrue;          //in degrees，地面航向，相对于真北
    unsigned char CourseInd;    //航行标志，固定为T
    double CourseMag;          //in degrees，地面航向，相对于磁北
    unsigned char CourseFlag;    //航行标志，固定为M
    double SpeedKn;             //地面速率，单位为节
    unsigned char N;            //速率单位，固定为N
    double SpeedKm;            //地面速率，单位为Km/h
    unsigned char K;            //速率单位，固定为K
    unsigned char Mode;         //A:自主 D:差分 E:惯导 M:手动输入 N:数据不可用 P:高精度 S:模拟器
}CourseInfo;

// GNSS driver context
typedef struct {
    int uart_id;             // file descriptor for serial port
    unsigned char checksum_enabled; // whether to use checksum in commands
    PositionData last_position;
    SatelliteInfo sats[32]; // array of satellite info
    unsigned char num_visible_sats;
    HeadingInfo HeadingPacket;
    CourseInfo CoursePacket;
} GnssDriver;

typedef struct {
    char nmea[256]; // NMEA sentence buffer
    unsigned char is_valid;  // whether the NMEA sentence is valid
} GnssRecvData;

typedef struct {
    char buffer[256]; // Buffer to hold received NMEA data
    unsigned int length; // Length of the receive buffer
} GnssReceiveBuffer;

// Function prototypes

// Initialize the GNSS driver
unsigned char gnss_init(GnssDriver* driver, const char port);

// Close the GNSS driver
void gnss_close(GnssDriver* driver);

// Send a raw command to the receiver
unsigned char gnss_send_command(int fd,GnssDriver* driver, const char* command);

// Set receiver mode
unsigned char gnss_set_mode(int fd,GnssDriver* driver, ReceiverMode mode);

// Configure GNSS systems to use
unsigned char gnss_set_systems(int fd,GnssDriver* driver, unsigned char systems[GNSS_SYSTEM_COUNT]);

// Request position data
unsigned char gnss_request_position(int fd,GnssDriver* driver);

// Request heading data
unsigned char gnss_request_heading(int fd,GnssDriver* driver);

// Request Course data
unsigned char gnss_request_course(int fd,GnssDriver* driver);
// Request Satrllite data
unsigned char gnss_request_satrllite(int fd,GnssDriver* driver);
// Parse NMEA data
unsigned char gnss_parse_nmea(GnssDriver* driver, const char* nmea);

// Read data from receiver
int gnss_read_data(int fd,GnssDriver* driver, GnssRecvData* buffer, int max_len);

// Helper functions
void gnss_calculate_checksum(const char* data, char* checksum);
unsigned char gnss_verify_checksum(const char* nmea);

#endif /* SRC_UM982_DRIVER_H_ */
