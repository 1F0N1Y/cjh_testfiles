
#include "Fr_UNIFIED.h"

/******************************************************************************
 * Global variables
 ******************************************************************************/





// Hardware configuration structure
// Number of MB in Segment 1:   11
// Number of MB in Segment 2:   8
// FIFO Depth:                  10
const Fr_HW_config_type Fr_HW_cfg_00_10M =
{
 0x00080000,     // FlexRay module base address TMS28335 ZONE7
 0x00081000,     // FlexRay memory base address (MB headers start at this address)
 FR_MFR4310,     // Type of Freescale FlexRay module
 FALSE,          // Synchronization filtering
 //FR_INTERNAL_SYSTEM_BUS_CLOCK,
 FR_EXTERNAL_OSCILLATOR,
 0,              // Value of the PRESCALE or BITRATE bit field in the MCR register
 16,             // Data size - segment 1
 50,              // Data size - segment 2
 10,             // Last MB in segment 1 (Number of MB in Segment1 - 1)
 18,             // Last individual MB (except FIFO); (Number of MB in Segment1 + Number of MB in Segment2 - 1)
 29,             // Total number of used MB (Last_individual_MB + 1 + FIFO)
 TRUE,           // Allow coldstart
 0,              // The value of the TIMEOUT bit field in the SYMATOR register - not implemented for all FlexRay modules
 0               // Offset of the Sync Frame Table in the FlexRay memory
};

const Fr_HW_config_type Fr_HW_cfg_00_8M =
{
 0x00080000,     // FlexRay module base address TMS28335 ZONE7
 0x00081000,     // FlexRay memory base address (MB headers start at this address)
 FR_MFR4310,     // Type of Freescale FlexRay module
 FALSE,          // Synchronization filtering
 //FR_INTERNAL_SYSTEM_BUS_CLOCK,
 FR_EXTERNAL_OSCILLATOR,
 3,              // Value of the PRESCALE or BITRATE bit field in the MCR register
 16,             // Data size - segment 1
 50,              // Data size - segment 2
 10,             // Last MB in segment 1 (Number of MB in Segment1 - 1)
 18,             // Last individual MB (except FIFO); (Number of MB in Segment1 + Number of MB in Segment2 - 1)
 29,             // Total number of used MB (Last_individual_MB + 1 + FIFO)
 TRUE,           // Allow coldstart
 0,              // The value of the TIMEOUT bit field in the SYMATOR register - not implemented for all FlexRay modules
 0               // Offset of the Sync Frame Table in the FlexRay memory
};

const Fr_HW_config_type Fr_HW_cfg_00_5M =
{
 0x00080000,     // FlexRay module base address TMS28335 ZONE7
 0x00081000,     // FlexRay memory base address (MB headers start at this address)
 FR_MFR4310,     // Type of Freescale FlexRay module
 FALSE,          // Synchronization filtering
 //FR_INTERNAL_SYSTEM_BUS_CLOCK,
 FR_EXTERNAL_OSCILLATOR,
 1,              // Value of the PRESCALE or BITRATE bit field in the MCR register
 16,             // Data size - segment 1
 50,              // Data size - segment 2
 10,             // Last MB in segment 1 (Number of MB in Segment1 - 1)
 18,             // Last individual MB (except FIFO); (Number of MB in Segment1 + Number of MB in Segment2 - 1)
 29,             // Total number of used MB (Last_individual_MB + 1 + FIFO)
 TRUE,           // Allow coldstart
 0,              // The value of the TIMEOUT bit field in the SYMATOR register - not implemented for all FlexRay modules
 0               // Offset of the Sync Frame Table in the FlexRay memory
};

const Fr_HW_config_type Fr_HW_cfg_00_2_5M =
{
 0x00080000,     // FlexRay module base address TMS28335 ZONE7
 0x00081000,     // FlexRay memory base address (MB headers start at this address)
 FR_MFR4310,     // Type of Freescale FlexRay module
 FALSE,          // Synchronization filtering
 //FR_INTERNAL_SYSTEM_BUS_CLOCK,
 FR_EXTERNAL_OSCILLATOR,
 2,              // Value of the PRESCALE or BITRATE bit field in the MCR register
 16,             // Data size - segment 1
 50,              // Data size - segment 2
 10,             // Last MB in segment 1 (Number of MB in Segment1 - 1)
 18,             // Last individual MB (except FIFO); (Number of MB in Segment1 + Number of MB in Segment2 - 1)
 29,             // Total number of used MB (Last_individual_MB + 1 + FIFO)
 TRUE,           // Allow coldstart
 0,              // The value of the TIMEOUT bit field in the SYMATOR register - not implemented for all FlexRay modules
 0               // Offset of the Sync Frame Table in the FlexRay memory
};

// Receive MB configuration structure
// Slot 11, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_04_cfg =
{
 4,                           // Receive frame ID
 FR_CHANNEL_AB,                // Receive channel enable
 FALSE,                       // Receive cycle counter filter enable
 0,                           // Receive cycle counter filter value
 0,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};

// Receive MB configuration structure
// Slot 7, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_06_cfg =
{
 6,                           // Receive frame ID
 FR_CHANNEL_AB,                // Receive channel enable
 FALSE,                       // Receive cycle counter filter enable
 0,                           // Receive cycle counter filter value
 0,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};

// Receive MB configuration structure
// Slot 9, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_08_cfg =
{
 8,                           // Receive frame ID
 FR_CHANNEL_AB,                // Receive channel enable
 FALSE,                       // Receive cycle counter filter enable
 0,                           // Receive cycle counter filter value
 0,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};

// Receive MB configuration structure
// Slot 11, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_10_cfg =
{
 10,                          // Receive frame ID
 FR_CHANNEL_AB,                // Receive channel enable
 FALSE,                       // Receive cycle counter filter enable
 0,                           // Receive cycle counter filter value
 0,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};

// Receive MB configuration structure
// Slot 11, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_31_cfg =
{
 31,                          // Receive frame ID
 FR_CHANNEL_B,                // Receive channel enable
 TRUE,                       // Receive cycle counter filter enable
 5,                           // Receive cycle counter filter value
 7,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};

// Receive MB configuration structure
// Slot 11, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_33_cfg =
{
 33,                          // Receive frame ID
 FR_CHANNEL_B,                // Receive channel enable
 TRUE,                       // Receive cycle counter filter enable
 5,                           // Receive cycle counter filter value
 7,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};

// Receive MB configuration structure
// Slot 11, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_46_cfg =
{
 46,                          // Receive frame ID
 FR_CHANNEL_B,                // Receive channel enable
 TRUE,                       // Receive cycle counter filter enable
 5,                           // Receive cycle counter filter value
 7,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};

// Receive MB configuration structure
// Slot 11, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_48_cfg =
{
 48,                          // Receive frame ID
 FR_CHANNEL_B,                // Receive channel enable
 TRUE,                       // Receive cycle counter filter enable
 5,                           // Receive cycle counter filter value
 7,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};

// Receive MB configuration structure
// Slot 11, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_61_cfg =
{
 61,                          // Receive frame ID
 FR_CHANNEL_B,                // Receive channel enable
 TRUE,                       // Receive cycle counter filter enable
 5,                           // Receive cycle counter filter value
 7,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};

// Receive MB configuration structure
// Slot 11, channel B, filtering disabled, interrupt enabled
const Fr_receive_buffer_config_type  Fr_rx_buffer_slot_63_cfg =
{
 63,                          // Receive frame ID
 FR_CHANNEL_B,                // Receive channel enable
 TRUE,                       // Receive cycle counter filter enable
 5,                           // Receive cycle counter filter value
 7,                           // Receive cycle counter filter mask
 FALSE                         // Receive MB interrupt enable
};
// Transmit MB configuration structure
// Slot 4, payload length 16 Words, Single buffered MB, State transmission mode,
// interrupt enabled, channel AB, filtering disabled
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_05_cfg =
{
 5,                           // Transmit frame ID
 5,                         // Header CRC
 16,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_AB,               // Transmit channels
 FALSE,                       // Payload preamble
 FALSE,                       // Transmit cycle counter filter enable
 0,                           // Transmit cycle counter filter value
 0,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Transmit MB configuration structure
// Slot 6, payload length 16 Words, Single buffered MB, State transmission mode,
// interrupt enabled, channel AB, filtering disabled
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_07_cfg =
{
 7,                           // Transmit frame ID
 1007,                         // Header CRC
 16,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_AB,               // Transmit channels
 FALSE,                       // Payload preamble
 FALSE,                       // Transmit cycle counter filter enable
 0,                           // Transmit cycle counter filter value
 0,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Transmit MB configuration structure
// Slot 8, payload length 16 Words, Single buffered MB, State transmission mode,
// interrupt enabled, channel AB, filtering disabled
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_09_cfg =
{
 9,                           // Transmit frame ID
 1020,                       // Header CRC
 16,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_AB,               // Transmit channels
 FALSE,                       // Payload preamble
 FALSE,                       // Transmit cycle counter filter enable
 0,                           // Transmit cycle counter filter value
 0,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Transmit MB configuration structure
// This MB is not configured in application
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_11_cfg =
{
 11,                          // Transmit frame ID
 22,                      // Header CRC
 16,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_AB,               // Transmit channels
 FALSE,                       // Payload preamble
 FALSE,                       // Transmit cycle counter filter enable
 0,                           // Transmit cycle counter filter value
 0,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Transmit MB configuration structure
// This MB is not configured in application
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_32_cfg =
{
 32,                          // Transmit frame ID
 751,                      // Header CRC
 40,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_B,               // Transmit channels
 FALSE,                       // Payload preamble
 TRUE,                       // Transmit cycle counter filter enable
 3,                           // Transmit cycle counter filter value
 7,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Transmit MB configuration structure
// This MB is not configured in application
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_34_cfg =
{
 34,                          // Transmit frame ID
 2022,                      // Header CRC
 50,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_B,               // Transmit channels
 FALSE,                       // Payload preamble
 TRUE,                       // Transmit cycle counter filter enable
 3,                           // Transmit cycle counter filter value
 7,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Transmit MB configuration structure
// This MB is not configured in application
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_47_cfg =
{
 47,                          // Transmit frame ID
 777,                      // Header CRC
 40,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_B,               // Transmit channels
 FALSE,                       // Payload preamble
 TRUE,                       // Transmit cycle counter filter enable
 3,                           // Transmit cycle counter filter value
 7,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Transmit MB configuration structure
// This MB is not configured in application
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_49_cfg =
{
 49,                          // Transmit frame ID
 1574,                      // Header CRC
 50,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_B,               // Transmit channels
 FALSE,                       // Payload preamble
 TRUE,                       // Transmit cycle counter filter enable
 3,                           // Transmit cycle counter filter value
 7,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Transmit MB configuration structure
// This MB is not configured in application
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_62_cfg =
{
 62,                          // Transmit frame ID
 291,                      // Header CRC
 40,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_B,               // Transmit channels
 FALSE,                       // Payload preamble
 TRUE,                       // Transmit cycle counter filter enable
 3,                           // Transmit cycle counter filter value
 7,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Transmit MB configuration structure
// This MB is not configured in application
const Fr_transmit_buffer_config_type Fr_tx_buffer_slot_64_cfg =
{
 64,                          // Transmit frame ID
 1867,                      // Header CRC
 50,                          // Payload length
 FR_SINGLE_TRANSMIT_BUFFER,   // Transmit MB buffering
 FR_STATE_TRANSMISSION_MODE,  // Transmission mode
 FR_IMMEDIATE_COMMIT_MODE,    // Transmission commit mode
 FR_CHANNEL_B,               // Transmit channels
 FALSE,                       // Payload preamble
 TRUE,                       // Transmit cycle counter filter enable
 3,                           // Transmit cycle counter filter value
 7,                           // Transmit cycle counter filter mask
 FALSE,                        // Transmit MB interrupt enable
 FALSE                        // FALSE - interrupt is enabled at commit side, TRUE - interrupt is enabled at transmit side
};

// Configuration data for Shadow Message Buffers
// All shadow MB are configured
const Fr_receive_shadow_buffers_config_type Fr_rx_shadow_cfg =
{
 TRUE,       // Rx shadow buffer for channel A, seg 1 - enabled?
 TRUE,       // Rx shadow buffer for channel A, seg 2 - enabled?
 TRUE,       // Rx shadow buffer for channel B, seg 1 - enabled?
 TRUE,       // Rx shadow buffer for channel B, seg 2 - enabled?
 8,          // Ch A, seg 1 - the current index of the MB header field
 17,         // Ch A, seg 2 - the current index of the MB header field
 10,          // Ch B, seg 1 - the current index of the MB header field
 18          // Ch B, seg 2 - the current index of the MB header field
};


// Following array is used to determine which message buffers defined in Fr_buffer_cfg_xx structure
// will be used for the FlexRay CC configuration
const Fr_index_selector_type Fr_buffer_cfg_set_00_10M[] =
{
 0,1,2,3,4,5,6,7,8,9,10,11,12,FR_LAST_MB
};

const Fr_index_selector_type Fr_buffer_cfg_set_00_8M[] =
{
 0,1,2,3,4,5,6,7,8,9,10,11,12,FR_LAST_MB
};

const Fr_index_selector_type Fr_buffer_cfg_set_00_5M[] =
{
 0,1,2,3,4,5,6,7,8,9,10,11,12,FR_LAST_MB
};

const Fr_index_selector_type Fr_buffer_cfg_set_00_2_5M[] =
{
 0,1,2,3,4,5,6,7,8,9,10,11,12,FR_LAST_MB
//   0,1,2,3,4,5,6,7,FR_LAST_MB
};

const uint8 Fr_buffer_cfg_recv_length[] =
{
 0,0,0,0,16,16,16,16,0,0,0,0,0,40,50,
};

// Array of structures with message buffer configuration information
// The MBs 2, 4, 5, 6 and 7 will not be configured
const Fr_buffer_info_type Fr_buffer_cfg_00_10M[] =
{ /* Buffer type         Configuration structure ptr    MB index       xx = configuration index used by Fr_buffer_cfg_set_xx */
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_05_cfg,     0},         // 00
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_07_cfg,     1},         // 01
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_09_cfg,     2},         // 02
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_11_cfg,     3},         // 03
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_04_cfg,     4},         // 04
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_06_cfg,     5},         // 05
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_08_cfg,     6},         // 06
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_10_cfg,     7},         // 07
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_62_cfg,     11},         // 08
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_64_cfg,     12},         // 09
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_61_cfg,     13},         // 10
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_63_cfg,     14},         // 11
  {FR_RECEIVE_SHADOW,  &Fr_rx_shadow_cfg,             8},         // 12
};

const Fr_buffer_info_type Fr_buffer_cfg_00_8M[] =
{ /* Buffer type         Configuration structure ptr    MB index       xx = configuration index used by Fr_buffer_cfg_set_xx */
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_05_cfg,     0},         // 00
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_07_cfg,     1},         // 01
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_09_cfg,     2},         // 02
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_11_cfg,     3},         // 03
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_04_cfg,     4},         // 04
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_06_cfg,     5},         // 05
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_08_cfg,     6},         // 06
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_10_cfg,     7},         // 07
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_47_cfg,     11},         // 08
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_49_cfg,     12},         // 09
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_46_cfg,     13},         // 10
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_48_cfg,     14},         // 11
  {FR_RECEIVE_SHADOW,  &Fr_rx_shadow_cfg,             8},         // 12
};

const Fr_buffer_info_type Fr_buffer_cfg_00_5M[] =
{ /* Buffer type         Configuration structure ptr    MB index       xx = configuration index used by Fr_buffer_cfg_set_xx */
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_05_cfg,     0},         // 00
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_07_cfg,     1},         // 01
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_09_cfg,     2},         // 02
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_11_cfg,     3},         // 03
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_04_cfg,     4},         // 04
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_06_cfg,     5},         // 05
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_08_cfg,     6},         // 06
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_10_cfg,     7},         // 07
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_32_cfg,     11},         // 08
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_34_cfg,     12},         // 09
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_31_cfg,     13},         // 10
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_33_cfg,     14},         // 11
  {FR_RECEIVE_SHADOW,  &Fr_rx_shadow_cfg,             8},         // 12
};

const Fr_buffer_info_type Fr_buffer_cfg_00_2_5M[] =
{ /* Buffer type         Configuration structure ptr    MB index       xx = configuration index used by Fr_buffer_cfg_set_xx */
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_05_cfg,     0},         // 00
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_07_cfg,     1},         // 01
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_09_cfg,     2},         // 02
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_11_cfg,     3},         // 03
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_04_cfg,     4},         // 04
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_06_cfg,     5},         // 05
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_08_cfg,     6},         // 06
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_10_cfg,     7},         // 07
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_32_cfg,     11},         // 08
  {FR_TRANSMIT_BUFFER, &Fr_tx_buffer_slot_34_cfg,     12},         // 09
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_31_cfg,     13},         // 10
  {FR_RECEIVE_BUFFER,  &Fr_rx_buffer_slot_33_cfg,     14},         // 11
  {FR_RECEIVE_SHADOW,  &Fr_rx_shadow_cfg,             8},         // 12
};


// Configuration data for absolute timer T1
const Fr_timer_config_type Fr_timer_1_cfg = 
{
 FR_TIMER_T1, 						// Timer number (T1 or T2)
 FR_ABSOLUTE, 						// Timer timebase
 FR_REPETITIVE, 						// Timer repetition mode
 2000, 								// Timer macrotick offset
 0, 									// Timer cycle filter mask, only for absolute timer
 0									// Timer cycle filter value, only for absolute timer
};

// Configuration data for relative timer T2
const Fr_timer_config_type Fr_timer_2_cfg = 
{
 FR_TIMER_T2, 						// Timer number (T1 or T2)
 FR_ABSOLUTE, 						// Timer timebase
 FR_REPETITIVE, 						// Timer repetition mode
 3000, 							// Timer macrotick offset
 0, 									// Timer cycle filter mask, only for absolute timer
 0									// Timer cycle filter value, only for absolute timer
};

// Array with timers configuration information
// Following array is used to determine which timers will be used for the FlexRay CC configuration
const Fr_timer_config_type * Fr_timers_cfg_00_ptr[] =
{   
 &Fr_timer_1_cfg,                    // Pointer to configuration structure for timer T1
 &Fr_timer_2_cfg,                    // Pointer to configuration structure for timer T2
 NULL
};

/* Structure of this type contains configuration
   information of the one low level parameters set */
const Fr_low_level_config_type Fr_low_level_cfg_set_00_10M =
{
 10,         /* G_COLD_START_ATTEMPTS */
 3,          /* GD_ACTION_POINT_OFFSET */
 83,         /* GD_CAS_RX_LOW_MAX */
 0,          /* GD_DYNAMIC_SLOT_IDLE_PHASE */
 40,         /* GD_MINISLOT */
 3,          /* GD_MINI_SLOT_ACTION_POINT_OFFSET */
 50,         /* GD_STATIC_SLOT */
 13,         /* GD_SYMBOL_WINDOW */
 11,         /* GD_TSS_TRANSMITTER */
 59,         /* GD_WAKEUP_SYMBOL_RX_IDLE */
 50,         /* GD_WAKEUP_SYMBOL_RX_LOW */
 301,        /* GD_WAKEUP_SYMBOL_RX_WINDOW */
 180,        /* GD_WAKEUP_SYMBOL_TX_IDLE */
 60,         /* GD_WAKEUP_SYMBOL_TX_LOW */
 2,          /* G_LISTEN_NOISE */
 5000,       /* G_MACRO_PER_CYCLE */
 10,         /* G_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE */
 14,         /* G_MAX_WITHOUT_CLOCK_CORRECTION_FATAL */
 22,         /* G_NUMBER_OF_MINISLOTS */
 60,         /* G_NUMBER_OF_STATIC_SLOTS */
 4920,       /* G_OFFSET_CORRECTION_START */
 16,         /* G_PAYLOAD_LENGTH_STATIC */
 5,          /* G_SYNC_NODE_MAX */
 2,          /* G_NETWORK_MANAGEMENT_VECTOR_LENGTH */
 FALSE,      /* G_ALLOW_HALT_DUE_TO_CLOCK */
 20,         /* G_ALLOW_PASSIVE_TO_ACTIVE */
 FR_CHANNEL_AB,  /* P_CHANNELS */
 300,        /* PD_ACCEPTED_STARTUP_RANGE */
 1,          /* P_CLUSTER_DRIFT_DAMPING */
 56,         /* P_DECODING_CORRECTION */
 1,          /* P_DELAY_COMPENSATION_A */
 1,          /* P_DELAY_COMPENSATION_B */
 401202,     /* PD_LISTEN_TIMEOUT */
 601,        /* PD_MAX_DRIFT */
 0,          /* P_EXTERN_OFFSET_CORRECTION */
 0,          /* P_EXTERN_RATE_CORRECTION */
 1,          /* P_KEY_SLOT_ID */
 TRUE,       /* P_KEY_SLOT_USED_FOR_STARTUP */
 TRUE,       /* P_KEY_SLOT_USED_FOR_SYNC */
 242,        /* P_KEY_SLOT_HEADER_CRC */
 21,         /* P_LATEST_TX */
 5,          /* P_MACRO_INITIAL_OFFSET_A */
 5,          /* P_MACRO_INITIAL_OFFSET_B */
 23,         /* P_MICRO_INITIAL_OFFSET_A */
 23,         /* P_MICRO_INITIAL_OFFSET_B */
 200000,     /* P_MICRO_PER_CYCLE */
 1201,       /* P_OFFSET_CORRECTION_OUT */
 600,        /* P_RATE_CORRECTION_OUT */
 FALSE,      /* P_SINGLE_SLOT_ENABLED */
 FR_CHANNEL_B,   /* P_WAKEUP_CHANNEL */
 16,         /* P_WAKEUP_PATTERN */
 40,         /* P_MICRO_PER_MACRO_NOM */
 60          /* P_PAYLOAD_LENGTH_DYN_MAX */
};

/* Structure of this type contains configuration
   information of the one low level parameters set */
const Fr_low_level_config_type Fr_low_level_cfg_set_00_8M =
{
 10,         /* G_COLD_START_ATTEMPTS */
 3,          /* GD_ACTION_POINT_OFFSET */
 83,         /* GD_CAS_RX_LOW_MAX */
 0,          /* GD_DYNAMIC_SLOT_IDLE_PHASE */
 40,         /* GD_MINISLOT */
 3,          /* GD_MINI_SLOT_ACTION_POINT_OFFSET */
 65,         /* GD_STATIC_SLOT */
 13,         /* GD_SYMBOL_WINDOW */
 11,         /* GD_TSS_TRANSMITTER */
 48,         /* GD_WAKEUP_SYMBOL_RX_IDLE */
 40,         /* GD_WAKEUP_SYMBOL_RX_LOW */
 241,        /* GD_WAKEUP_SYMBOL_RX_WINDOW */
 144,        /* GD_WAKEUP_SYMBOL_TX_IDLE */
 48,         /* GD_WAKEUP_SYMBOL_TX_LOW */
 2,          /* G_LISTEN_NOISE */
 5000,       /* G_MACRO_PER_CYCLE */
 10,         /* G_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE */
 14,         /* G_MAX_WITHOUT_CLOCK_CORRECTION_FATAL */
 17,         /* G_NUMBER_OF_MINISLOTS */
 45,         /* G_NUMBER_OF_STATIC_SLOTS */
 4920,       /* G_OFFSET_CORRECTION_START */
 16,         /* G_PAYLOAD_LENGTH_STATIC */
 5,          /* G_SYNC_NODE_MAX */
 2,          /* G_NETWORK_MANAGEMENT_VECTOR_LENGTH */
 FALSE,      /* G_ALLOW_HALT_DUE_TO_CLOCK */
 20,         /* G_ALLOW_PASSIVE_TO_ACTIVE */
 FR_CHANNEL_AB,  /* P_CHANNELS */
 300,        /* PD_ACCEPTED_STARTUP_RANGE */
 1,          /* P_CLUSTER_DRIFT_DAMPING */
 56,         /* P_DECODING_CORRECTION */
 1,          /* P_DELAY_COMPENSATION_A */
 1,          /* P_DELAY_COMPENSATION_B */
 401202,     /* PD_LISTEN_TIMEOUT */
 601,        /* PD_MAX_DRIFT */
 0,          /* P_EXTERN_OFFSET_CORRECTION */
 0,          /* P_EXTERN_RATE_CORRECTION */
 1,          /* P_KEY_SLOT_ID */
 TRUE,       /* P_KEY_SLOT_USED_FOR_STARTUP */
 TRUE,       /* P_KEY_SLOT_USED_FOR_SYNC */
 242,        /* P_KEY_SLOT_HEADER_CRC */
 16,         /* P_LATEST_TX */
 5,          /* P_MACRO_INITIAL_OFFSET_A */
 5,          /* P_MACRO_INITIAL_OFFSET_B */
 23,         /* P_MICRO_INITIAL_OFFSET_A */
 23,         /* P_MICRO_INITIAL_OFFSET_B */
 200000,     /* P_MICRO_PER_CYCLE */
 1201,       /* P_OFFSET_CORRECTION_OUT */
 600,        /* P_RATE_CORRECTION_OUT */
 FALSE,      /* P_SINGLE_SLOT_ENABLED */
 FR_CHANNEL_B,   /* P_WAKEUP_CHANNEL */
 16,         /* P_WAKEUP_PATTERN */
 40,         /* P_MICRO_PER_MACRO_NOM */
 60          /* P_PAYLOAD_LENGTH_DYN_MAX */
};

/* Structure of this type contains configuration
   information of the one low level parameters set */
const Fr_low_level_config_type Fr_low_level_cfg_set_00_5M =
{

 10,         /* G_COLD_START_ATTEMPTS */
 3,          /* GD_ACTION_POINT_OFFSET */
 75,         /* GD_CAS_RX_LOW_MAX */
 0,          /* GD_DYNAMIC_SLOT_IDLE_PHASE */
 40,         /* GD_MINISLOT */
 3,          /* GD_MINI_SLOT_ACTION_POINT_OFFSET */
 100,         /* GD_STATIC_SLOT */
 13,         /* GD_SYMBOL_WINDOW */
 6,         /* GD_TSS_TRANSMITTER */
 29,         /* GD_WAKEUP_SYMBOL_RX_IDLE */
 25,         /* GD_WAKEUP_SYMBOL_RX_LOW */
 151,        /* GD_WAKEUP_SYMBOL_RX_WINDOW */
 90,        /* GD_WAKEUP_SYMBOL_TX_IDLE */
 30,         /* GD_WAKEUP_SYMBOL_TX_LOW */
 2,          /* G_LISTEN_NOISE */
 5000,       /* G_MACRO_PER_CYCLE */
 10,         /* G_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE */
 14,         /* G_MAX_WITHOUT_CLOCK_CORRECTION_FATAL */
 22,         /* G_NUMBER_OF_MINISLOTS */
 30,         /* G_NUMBER_OF_STATIC_SLOTS */
 4920,       /* G_OFFSET_CORRECTION_START */
 16,         /* G_PAYLOAD_LENGTH_STATIC */
 5,          /* G_SYNC_NODE_MAX */
 2,          /* G_NETWORK_MANAGEMENT_VECTOR_LENGTH */
 FALSE,      /* G_ALLOW_HALT_DUE_TO_CLOCK */
 20,         /* G_ALLOW_PASSIVE_TO_ACTIVE */
 FR_CHANNEL_AB,  /* P_CHANNELS */
 300,        /* PD_ACCEPTED_STARTUP_RANGE */
 1,          /* P_CLUSTER_DRIFT_DAMPING */
 56,         /* P_DECODING_CORRECTION */
 1,          /* P_DELAY_COMPENSATION_A */
 1,          /* P_DELAY_COMPENSATION_B */
 401202,     /* PD_LISTEN_TIMEOUT */
 601,        /* PD_MAX_DRIFT */
 0,          /* P_EXTERN_OFFSET_CORRECTION */
 0,          /* P_EXTERN_RATE_CORRECTION */
 1,          /* P_KEY_SLOT_ID */
 TRUE,       /* P_KEY_SLOT_USED_FOR_STARTUP */
 TRUE,       /* P_KEY_SLOT_USED_FOR_SYNC */
 242,        /* P_KEY_SLOT_HEADER_CRC */
 21,         /* P_LATEST_TX */
 5,          /* P_MACRO_INITIAL_OFFSET_A */
 5,          /* P_MACRO_INITIAL_OFFSET_B */
 23,         /* P_MICRO_INITIAL_OFFSET_A */
 23,         /* P_MICRO_INITIAL_OFFSET_B */
 200000,     /* P_MICRO_PER_CYCLE */
 1201,       /* P_OFFSET_CORRECTION_OUT */
 600,        /* P_RATE_CORRECTION_OUT */
 FALSE,      /* P_SINGLE_SLOT_ENABLED */
 FR_CHANNEL_B,   /* P_WAKEUP_CHANNEL */
 16,         /* P_WAKEUP_PATTERN */
 40,         /* P_MICRO_PER_MACRO_NOM */
 60          /* P_PAYLOAD_LENGTH_DYN_MAX */

};

/* Structure of this type contains configuration
   information of the one low level parameters set */
const Fr_low_level_config_type Fr_low_level_cfg_set_00_2_5M =
{
 10,         /* G_COLD_START_ATTEMPTS */
 3,          /* GD_ACTION_POINT_OFFSET */
 71,         /* GD_CAS_RX_LOW_MAX */
 0,          /* GD_DYNAMIC_SLOT_IDLE_PHASE */
 40,         /* GD_MINISLOT */
 3,          /* GD_MINI_SLOT_ACTION_POINT_OFFSET */
 100,         /* GD_STATIC_SLOT */
 13,         /* GD_SYMBOL_WINDOW */
 4,         /* GD_TSS_TRANSMITTER */
 14,         /* GD_WAKEUP_SYMBOL_RX_IDLE */
 12,         /* GD_WAKEUP_SYMBOL_RX_LOW */
 76,        /* GD_WAKEUP_SYMBOL_RX_WINDOW */
 45,        /* GD_WAKEUP_SYMBOL_TX_IDLE */
 15,         /* GD_WAKEUP_SYMBOL_TX_LOW */
 2,          /* G_LISTEN_NOISE */
 5000,       /* G_MACRO_PER_CYCLE */
 10,         /* G_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE */
 14,         /* G_MAX_WITHOUT_CLOCK_CORRECTION_FATAL */
 22,         /* G_NUMBER_OF_MINISLOTS */
 30,         /* G_NUMBER_OF_STATIC_SLOTS */
 4920,       /* G_OFFSET_CORRECTION_START */
 16,         /* G_PAYLOAD_LENGTH_STATIC */
 5,          /* G_SYNC_NODE_MAX */
 2,          /* G_NETWORK_MANAGEMENT_VECTOR_LENGTH */
 FALSE,      /* G_ALLOW_HALT_DUE_TO_CLOCK */
 20,         /* G_ALLOW_PASSIVE_TO_ACTIVE */
 FR_CHANNEL_AB,  /* P_CHANNELS */
 300,        /* PD_ACCEPTED_STARTUP_RANGE */
 1,          /* P_CLUSTER_DRIFT_DAMPING */
 56,         /* P_DECODING_CORRECTION */
 1,          /* P_DELAY_COMPENSATION_A */
 1,          /* P_DELAY_COMPENSATION_B */
 401202,     /* PD_LISTEN_TIMEOUT */
 601,        /* PD_MAX_DRIFT */
 0,          /* P_EXTERN_OFFSET_CORRECTION */
 0,          /* P_EXTERN_RATE_CORRECTION */
 1,          /* P_KEY_SLOT_ID */
 TRUE,       /* P_KEY_SLOT_USED_FOR_STARTUP */
 TRUE,       /* P_KEY_SLOT_USED_FOR_SYNC */
 242,        /* P_KEY_SLOT_HEADER_CRC */
 21,         /* P_LATEST_TX */
 5,          /* P_MACRO_INITIAL_OFFSET_A */
 5,          /* P_MACRO_INITIAL_OFFSET_B */
 23,         /* P_MICRO_INITIAL_OFFSET_A */
 23,         /* P_MICRO_INITIAL_OFFSET_B */
 200000,     /* P_MICRO_PER_CYCLE */
 1201,       /* P_OFFSET_CORRECTION_OUT */
 600,        /* P_RATE_CORRECTION_OUT */
 FALSE,      /* P_SINGLE_SLOT_ENABLED */
 FR_CHANNEL_B,   /* P_WAKEUP_CHANNEL */
 16,         /* P_WAKEUP_PATTERN */
 40,         /* P_MICRO_PER_MACRO_NOM */
 60          /* P_PAYLOAD_LENGTH_DYN_MAX */

};
