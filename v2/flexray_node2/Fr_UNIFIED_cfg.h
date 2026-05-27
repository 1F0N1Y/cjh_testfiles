/******************************************************************************
771 IC 1.4.0
******************************************************************************/

#ifndef _FR_UNIFIED_CFG_H
#define _FR_UNIFIED_CFG_H

/******************************************************************************
* Constants
******************************************************************************/

// The host can optimize the driver memory consumption by passing the number of the highest 
// used transmit or receive message buffer index (not shadow and FIFO) - configured 
// in the instance of the Fr_buffer_info_type structure
// Note - it is not necessary to define the FR_NUMBER_TXRX_MB parameter for correct driver operation
#define FR_NUMBER_TXRX_MB 128    // The driver will allocate only limited number of elements in an internal array

/******************************************************************************
* Global variables
******************************************************************************/

extern const Fr_low_level_config_type Fr_low_level_cfg_set_00_10M;
extern const Fr_low_level_config_type Fr_low_level_cfg_set_00_8M;
extern const Fr_low_level_config_type Fr_low_level_cfg_set_00_5M;
extern const Fr_low_level_config_type Fr_low_level_cfg_set_00_2_5M;

extern const Fr_HW_config_type Fr_HW_cfg_00_10M;
extern const Fr_HW_config_type Fr_HW_cfg_00_8M;
extern const Fr_HW_config_type Fr_HW_cfg_00_5M;
extern const Fr_HW_config_type Fr_HW_cfg_00_2_5M;

extern const Fr_buffer_info_type Fr_buffer_cfg_00_10M[];
extern const Fr_buffer_info_type Fr_buffer_cfg_00_8M[];
extern const Fr_buffer_info_type Fr_buffer_cfg_00_5M[];
extern const Fr_buffer_info_type Fr_buffer_cfg_00_2_5M[];

extern const Fr_index_selector_type Fr_buffer_cfg_set_00_10M[];
extern const Fr_index_selector_type Fr_buffer_cfg_set_00_8M[];
extern const Fr_index_selector_type Fr_buffer_cfg_set_00_5M[];
extern const Fr_index_selector_type Fr_buffer_cfg_set_00_2_5M[];

extern uint8 Fr_buffer_cfg_recv_length[];
extern const  Fr_MTS_config_type Fr_MTS_B_cfg;
extern const Fr_timer_config_type * Fr_timers_cfg_00_ptr[];
#endif /* _FR_UNIFIED_CFG_H */

