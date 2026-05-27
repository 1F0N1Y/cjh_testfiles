/*
 * um982_driver.c
 *
 *  Created on: May 27, 2025
 *      Author: lishilin
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "um982_driver.h"

static unsigned char parse_gga(GnssDriver* driver, const char* nmea);
static unsigned char parse_gsv(GnssDriver* driver, const char* nmea);
static unsigned char parse_ths(GnssDriver* driver, const char* nmea);
static unsigned char parse_vtg(GnssDriver* driver, const char* nmea);
GnssReceiveBuffer recv_buffer;
extern volatile int intr_wd_count;
int um982_send_cmd_raw(int fd,const char *cmd)
{
    return uart_send_str(fd,UM982_UART_INST_NUM, cmd);
}

int um982_read_data(int fd,char *recv_buff, unsigned int length)
{
    return uart_read_datas(fd,UM982_UART_INST_NUM, recv_buff, length);
}

// Initialize the GNSS driver
unsigned char gnss_init(GnssDriver* driver, const char uart_inst_num)
{
    // Initialize other driver fields
    driver->checksum_enabled = 0;
    driver->uart_id = uart_inst_num;
    memset(&driver->last_position, 0, sizeof(PositionData));
    memset(driver->sats, 0, sizeof(driver->sats));
    driver->num_visible_sats = 0;
    memset(&recv_buffer, 0, sizeof(GnssReceiveBuffer));

    return 1;
}

// Send a raw command to the receiver
unsigned char gnss_send_command(int fd,GnssDriver* driver, const char* command)
{
    if (driver->uart_id < 0) {
        printf("GNSS driver not initialized\n");
        return 0;
    }

    char full_command[256];
    if (driver->checksum_enabled) {
        char checksum[3];
        gnss_calculate_checksum(command, checksum);
        snprintf(full_command, sizeof(full_command), "$%s*%s\r\n", command, checksum);
    } else {
        snprintf(full_command, sizeof(full_command), "%s\r\n", command);
    }
    
    ssize_t bytes_written = uart_send_str(fd,driver->uart_id, full_command);
    return (bytes_written == (ssize_t)strlen(full_command));
}

// Set receiver mode
unsigned char gnss_set_mode(int fd,GnssDriver* driver, ReceiverMode mode)
{
    const char* mode_commands[] = {
        "MODE ROVER",    // MODE_ROVER
        "MODE BASE",     // MODE_BASE
        "MODE HEADING2"  // MODE_HEADING2
    };
    
    if (mode >= MODE_ROVER && mode <= MODE_HEADING2) {
        return gnss_send_command(fd,driver, mode_commands[mode]);
    }
    return 0;
}

// Configure GNSS systems to use
unsigned char gnss_set_systems(int fd,GnssDriver* driver, unsigned char systems[GNSS_SYSTEM_COUNT])
{
    // First unmask all systems
    if (!gnss_send_command(fd,driver, "UNMASK GPS") ||
        !gnss_send_command(fd,driver, "UNMASK BDS") ||
        !gnss_send_command(fd,driver, "UNMASK GLO") ||
        !gnss_send_command(fd,driver, "UNMASK GAL") ||
        !gnss_send_command(fd,driver, "UNMASK QZSS") ||
        !gnss_send_command(fd,driver, "UNMASK IRNSS")) {
        return 0;
    }
    
    // Then mask the ones we don't want
    const char* system_commands[] = {
        "MASK GPS",    // GNSS_GPS
        "MASK BDS",    // GNSS_BDS
        "MASK GLO",   // GNSS_GLO
        "MASK GAL",   // GNSS_GAL
        "MASK QZSS",  // GNSS_QZSS
        "MASK IRNSS"  // GNSS_IRNSS
    };
    
    for (int i = 0; i < GNSS_SYSTEM_COUNT; i++) {
        if (!systems[i]) {
            if (!gnss_send_command(fd,driver, system_commands[i])) {
                return 0;
            }
        }
    }
    
    return 1;
}

// Request position data
unsigned char gnss_request_position(int fd,GnssDriver* driver)
{
    // Request GGA message at 10Hz
    return gnss_send_command(fd,driver, "GPGGA 0.1");
}

// Request heading data
unsigned char gnss_request_heading(int fd,GnssDriver* driver)
{
    // Request GGA message at 1Hz
    return gnss_send_command(fd,driver, "GPTHS 1");
}

// Request Course data
unsigned char gnss_request_course(int fd,GnssDriver* driver)
{
    // Request GGA message at 1Hz
    return gnss_send_command(fd,driver, "GPVTG 1");
}
// Request satellite data
unsigned char gnss_request_satrllite(int fd,GnssDriver* driver)
{
    // Request GGA message at 1Hz
    return gnss_send_command(fd,driver, "GPGSV 1");
}

// Parse NMEA data
unsigned char gnss_parse_nmea(GnssDriver* driver, const char* nmea)
{
    // Verify checksum if enabled
    if (driver->checksum_enabled && !gnss_verify_checksum(nmea)) {
        return 0;
    }
    
    // Check if this is a GGA message
    if (strstr(nmea, "$GNGGA") == nmea || strstr(nmea, "$GPGGA") == nmea) {
        return parse_gga(driver, nmea);
    }
    // Check if this is a GSV message
    else if (strstr(nmea, "$GPGSV") == nmea || strstr(nmea, "$GLGSV") == nmea || 
             strstr(nmea, "$GBGSV") == nmea || strstr(nmea, "$GAGSV") == nmea) {
        return parse_gsv(driver, nmea);
    }
    else if(strstr(nmea, "$GPTHS") == nmea  || strstr(nmea, "$GLTHS") == nmea || 
             strstr(nmea, "$GBTHS") == nmea || strstr(nmea, "$GATHS") == nmea)
    {
        return parse_ths(driver, nmea);
    }
    else if(strstr(nmea, "$GPVTG") == nmea || strstr(nmea, "$GLVTG") == nmea || 
             strstr(nmea, "$GBVTG") == nmea || strstr(nmea, "$GAVTG") == nmea)
    {
        return parse_vtg(driver, nmea);
    }
    
    return 0;
}

// Read data from receiver
int gnss_read_data(int fd, GnssDriver* driver, GnssRecvData* nmea_data, int max_len) 
{
    int ret = 0;
    if (driver->uart_id < 0) {
        printf("GNSS driver not initialized\n");
        return -1;
    }

    nmea_data->is_valid = 0;
    // UartLiite_Init(fd,driver->uart_id);
    while (uart_is_rx_fifo_noempty(fd,driver->uart_id)) {
        // printf("RX FIFO GET DATA\n");
        unsigned char read_char = uart_read(fd,driver->uart_id);
        // printf("%c",read_char);
        // Read data into the receive buffer
        intr_wd_count++;
        if (recv_buffer.length == 0) {
            if (read_char != '$') {
                // Not a valid NMEA start, skip this character
                continue;
            }
        }
        recv_buffer.buffer[recv_buffer.length++] = read_char;
        if (read_char == '\n') {
            // End of NMEA sentence or buffer full
            if (max_len < recv_buffer.length) {
                // Not enough space in nmea_data
                printf(" Not enough space in nmea_data\n");
                recv_buffer.length = 0;
                ret = -1;
            }
            else {
                memcpy(nmea_data->nmea, recv_buffer.buffer, recv_buffer.length);
                nmea_data->nmea[recv_buffer.length] = '\0'; // Null-terminate
                recv_buffer.length = 0;
                nmea_data->is_valid = 1;
                printf("%.255s\n",nmea_data->nmea);
                if(nmea_data->nmea[0]!='$')
                {
                    printf("First Char not $\n");
                }
            }
            break;
        }
        
        if (recv_buffer.length >= sizeof(recv_buffer.buffer) - 1) {
            // Buffer is full, reset it
            recv_buffer.length = 0;
        }
    }

    return ret;
}

// Helper function to calculate NMEA checksum
void gnss_calculate_checksum(const char* data, char* checksum) 
{
    unsigned char sum = 0;
    // Skip the $ if present
    if (*data == '$') {
        data++;
    }
    
    // XOR all characters until * or end of string
    while (*data && *data != '*') {
        sum ^= *data++;
    }
    
    // Format as two-digit hex
    snprintf(checksum, 3, "%02X", sum);
}

// Helper function to verify NMEA checksum
unsigned char gnss_verify_checksum(const char* nmea)
{
    char calculated[3];
    const char* asterisk = strchr(nmea, '*');
    
    if (!asterisk || asterisk - nmea > 100) {
        return 0; // No checksum or message too long
    }
    
    // Calculate checksum of the message
    gnss_calculate_checksum(nmea, calculated);
    
    // Compare with the checksum in the message
    return (strncmp(calculated, asterisk + 1, 2) == 0);
}

// Parse GGA message
static unsigned char parse_gga(GnssDriver* driver, const char* nmea)
{
    char nmea_copy[256];
    strncpy(nmea_copy, nmea, sizeof(nmea_copy));
    nmea_copy[sizeof(nmea_copy)-1] = '\0';
    
    char* tokens[20];
    char* token = strtok(nmea_copy, ",");
    int token_count = 0;
    
    while (token && token_count < 20) {
        tokens[token_count++] = token;
        token = strtok(NULL, ",");
    }
    
    // We need at least 14 tokens for a complete GGA message
    if (token_count < 14) return 0;
    
    // Parse time (hhmmss.ss)
    if (strlen(tokens[1]) >= 6) {
        driver->last_position.utc_time = atoi(tokens[1]) % 1000000; // Store as seconds since epoch
    }
    
    // Parse latitude (ddmm.mmmmmm)
    if (tokens[2][0] && tokens[3][0]) {
        double degrees = atof(tokens[2]);
        double minutes = fmod(degrees, 100.0);
        driver->last_position.latitude = floor(degrees / 100.0) + minutes / 60.0;
        if (tokens[3][0] == 'S') {
            driver->last_position.latitude = -driver->last_position.latitude;
        }
    }
    
    // Parse longitude (dddmm.mmmmmm)
    if (tokens[4][0] && tokens[5][0]) {
        double degrees = atof(tokens[4]);
        double minutes = fmod(degrees, 100.0);
        driver->last_position.longitude = floor(degrees / 100.0) + minutes / 60.0;
        if (tokens[5][0] == 'W') {
            driver->last_position.longitude = -driver->last_position.longitude;
        }
    }
    
    // Parse fix quality
    if (tokens[6][0]) {
        driver->last_position.fix_type = atoi(tokens[6]);
    }
    
    // Parse number of satellites
    if (tokens[7][0]) {
        driver->last_position.num_sats = atoi(tokens[7]);
    }
    
    // Parse HDOP
    if (tokens[8][0]) {
        driver->last_position.hdop = atof(tokens[8]);
    }
    
    // Parse altitude
    if (tokens[9][0]) {
        driver->last_position.altitude = atof(tokens[9]);
    }
    
    return 1;
}

// Parse GSV message (satellite information)
static unsigned char parse_gsv(GnssDriver* driver, const char* nmea)
{
    char nmea_copy[256];
    strncpy(nmea_copy, nmea, sizeof(nmea_copy));
    nmea_copy[sizeof(nmea_copy)-1] = '\0';
    
    char* tokens[32];
    char* token = strtok(nmea_copy, ",");
    int token_count = 0;
    
    while (token && token_count < 32) {
        tokens[token_count++] = token;
        token = strtok(NULL, ",");
    }
    
    // We need at least 4 tokens for a basic GSV message
    if (token_count < 4) return 0;
    
    // Determine GNSS system
    GnssSystem system;
    if (strstr(tokens[0], "GPGSV")) system = GNSS_GPS;
    else if (strstr(tokens[0], "GLGSV")) system = GNSS_GLO;
    else if (strstr(tokens[0], "GBGSV")) system = GNSS_BDS;
    else if (strstr(tokens[0], "GAGSV")) system = GNSS_GAL;
    else if (strstr(tokens[0], "GQGSV")) system = GNSS_QZSS;
    else return 0;
    
    // Get message number and total messages
//    int msg_num = atoi(tokens[2]);
//    int total_msgs = atoi(tokens[1]);
    
    // Only process the first message for simplicity
//    if (msg_num != 1) return 1;
    
    // Get number of satellites in view
    driver->num_visible_sats = atoi(tokens[3]);
    
    // Parse satellite data (4 satellites per message)
    int sat_index = 0;
    for (int i = 4; i + 3 < token_count && sat_index < 32; i += 4) {
        if (tokens[i][0] && tokens[i+1][0] && tokens[i+2][0] && tokens[i+3][0]) {
            driver->sats[sat_index].prn = atoi(tokens[i]);
            driver->sats[sat_index].elevation = atoi(tokens[i+1]);
            driver->sats[sat_index].azimuth = atoi(tokens[i+2]);
            driver->sats[sat_index].snr = atoi(tokens[i+3]);
            sat_index++;
        }
    }
    
    return 1;
}

// Parse THS message
static unsigned char parse_ths(GnssDriver* driver, const char* nmea)
{
    char nmea_copy[256];
    strncpy(nmea_copy, nmea, sizeof(nmea_copy));
    nmea_copy[sizeof(nmea_copy)-1] = '\0';
    
    char* tokens[22];
    char* token = strtok(nmea_copy, ",");
    int token_count = 0;
    
    while (token && token_count < 22) {
        tokens[token_count++] = token;
        token = strtok(NULL, ",");
    }
    
    // We need at least 4 tokens for a basic GSV message
    if (token_count < 4) return 0;
    
    // Determine GNSS system
    GnssSystem system;
    if (strstr(tokens[0], "GPTHS")) system = GNSS_GPS;
    else if (strstr(tokens[0], "GLTHS")) system = GNSS_GLO;
    else if (strstr(tokens[0], "GBTHS")) system = GNSS_BDS;
    else if (strstr(tokens[0], "GATHS")) system = GNSS_GAL;
    else if (strstr(tokens[0], "GQTHS")) system = GNSS_QZSS;
    else return 0;
    
    if (tokens[1][0] && tokens[2][0])
    {
        driver->HeadingPacket.Heading = atof(tokens[1]);
        driver->HeadingPacket.Mode = tokens[2][0];
    }
    
    return 1;
}
// Parse VTG message
static unsigned char parse_vtg(GnssDriver* driver, const char* nmea)
{
    char nmea_copy[256];
    strncpy(nmea_copy, nmea, sizeof(nmea_copy));
    nmea_copy[sizeof(nmea_copy)-1] = '\0';
    
    char* tokens[22];
    char* token = strtok(nmea_copy, ",");
    int token_count = 0;
    
    while (token && token_count < 22) {
        tokens[token_count++] = token;
        token = strtok(NULL, ",");
    }
    
    // We need at least 11 tokens for a basic GSV message
    if (token_count < 10) return 0;
    
    // Determine GNSS system
    GnssSystem system;
    if (strstr(tokens[0], "GPVTG")) system = GNSS_GPS;
    else if (strstr(tokens[0], "GLVTG")) system = GNSS_GLO;
    else if (strstr(tokens[0], "GBVTG")) system = GNSS_BDS;
    else if (strstr(tokens[0], "GAVTG")) system = GNSS_GAL;
    else if (strstr(tokens[0], "GQVTG")) system = GNSS_QZSS;
    else return 0;
    if (tokens[1][0])
    {
        driver->CoursePacket.CourseTrue = atof(tokens[1]);
    }
    if(tokens[2][0])
    {
        driver->CoursePacket.CourseInd = tokens[2][0]; 
    }
    if(tokens[3][0])
    {
        driver->CoursePacket.CourseMag = atof(tokens[3]);
    }
    if(tokens[4][0])
    {
        driver->CoursePacket.CourseFlag = tokens[4][0];
    }
    if(tokens[5][0])
    {
        driver->CoursePacket.SpeedKn = atof(tokens[5]);
    }
    if(tokens[6][0])
    {
        driver->CoursePacket.N = tokens[6][0];
    }
    if(tokens[7][0])
    {
        driver->CoursePacket.SpeedKm = atof(tokens[7]);
    }
    if(tokens[8][0])
    {
        driver->CoursePacket.K = tokens[8][0];
    }
    if(tokens[9][0])
    {
        driver->CoursePacket.Mode = tokens[9][0];
    }
    return 1;
}
