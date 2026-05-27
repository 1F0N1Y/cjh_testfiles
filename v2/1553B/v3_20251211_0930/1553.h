#ifndef _1553_REGS_
#define _1553_REGS_

 #define DSP1553_MEMORY_SIZE     0x4000

/**
 * @brief Timeout values for 1553B communication
 * 
 * These definitions specify different timeout durations for 1553B bus operations
 */
#define DSP_1553_TIMEOUT_19US	0
#define DSP_1553_TIMEOUT_23US	1
#define DSP_1553_TIMEOUT_51US	2
#define DSP_1553_TIMEOUT_130US	3

/**
 * @brief 1553B Bus Interface Interrupt Bit Definitions
 */
#define B1553_INT_RAM_PARITY_ERROR	    (1 << 14)
#define B1553_INT_TRANSFER_TIMEOUT		(1 << 13)
#define B1553_INT_CMD_STACK_OVERFLOW	(1 << 12)
#define B1553_INT_BM_DATA_STACK_OVERFLOW	(1 << 10)
#define B1553_INT_BM_RETRASFER_DATA_STACK_HALF_OVERFLOW	(1 << 8)
#define B1553_INT_RT_ADDR_PARITY_ERROR	(1 << 7)
#define B1553_INT_TIMER_TAG_ROLLOVER	(1 << 6)
#define B1553_INT_RT_CIRCULAR_BUF_ROLLOVER	(1 << 5)
#define B1553_INT_BC_MSG_RT_SUBADDR_CONTROL_WORD_EOM	(1 << 4)
#define B1553_INT_BC_END_OF_FRAME	    (1 << 3)
#define B1553_INT_FORMAT_ERROR	        (1 << 2)
#define B1553_INT_BC_STATUS_SET_RT_MODE_CODE	(1 << 1)
#define B1553_INT_END_OF_MESSAGE	    (1 << 0)

/**
 * @brief 1553B Mode Command Codes
 * 
 * These defines represent standard Mode Command Codes for 1553B protocol:
 * - Dynamic Bus Control: Controls bus authority transfer
 * - Synchronize: Provides timing synchronization
 * - Transmit Last Status: Requests RT to send its last status word
 * - Initiate Self Test: Commands RT to perform built-in test
 * - Inhibit Terminal Flag: Turns off RT's transfer
 * - Transmit Vector Word: Requests RT to transmit its vector word
 * 
 * Values are in hexadecimal format and conform to 1553B standard.
 */
#define B1553_MODECODE_DYN_BUS_CONTROL  0x00
#define B1553_MODECODE_SYNC             0x01
#define B1553_MODECODE_SEND_LAST_STATUS 0x02
#define B1553_MODECODE_SELFTEST         0x03
#define B1553_MODECODE_TURNOFF_TRANSFER 0x04
#define B1553_MODECODE_SEND_VECTOR_WORD 0x10

/**
 * @brief Control format definitions for 1553B Bus Controller (BC)
 * 
 * These macros define the control bits for different message formats in BC operation:
 * - BC2RT: Bus Controller to Remote Terminal transfer (default)
 * - RT2RT: Remote Terminal to Remote Terminal transfer 
 * - BROADCAST_FORMAT: Broadcast message format
 * - MODE_CODE_FORMAT: Mode code message format
 *
 * The values are positioned at specific bit locations in the control register:
 * Bit 0: BC2RT/RT2RT selection
 * Bit 1: Broadcast format enable
 * Bit 2: Mode code format enable
 */
#define B1553_BC_CTRL_BC2RT             (0 << 0)
#define B1553_BC_CTRL_RT2RT             (1 << 0)
#define B1553_BC_CTRL_BROADCAST_FORMAT  (1 << 1)
#define B1553_BC_CTRL_MODE_CODE_FORMAT  (1 << 2)

// 一次最多读取的消息个数和消息长度

/**
 * @brief Maximum message count and length for 1553B bus operations
 * 
 * These defines specify the maximum number of messages that can be read at once
 * and the maximum length of each message in words for 1553B bus:
 * - MAX_READ_MSG_NUM: Maximum number of messages to read in one operation
 * - MAX_MSG_LEN: Maximum length of a single message in 16-bit words
 */
#define B1553_MAX_READ_MSG_NUM			10
#define B1553_MAX_MSG_LEN				31

#define RT_SEND_DATA    1
#define RT_RECV_DATA    0

#define BUS_A          1
#define BUS_B          0

union DSP_1553_IMR
{
    volatile unsigned int all;

    struct
    {
        volatile unsigned int  end_of_message                      :1;   //0
        volatile unsigned int  bc_status_set_rt_mode_code          :1;   //1
        volatile unsigned int  format_error                        :1;   //2
        volatile unsigned int  bc_end_of_frame                     :1;   //3
        volatile unsigned int  bc_msg_rt_subaddr_control_word_eom  :1;   //4
        volatile unsigned int  rt_circular_buf_rollover            :1;   //5
        volatile unsigned int  timer_tag_rollover                  :1;   //6
        volatile unsigned int  rt_addr_parity_error                :1;   //7
        volatile unsigned int  bc_retry_bm_data_half_full          :1;   //8
        volatile unsigned int                                      :1;   //9
        volatile unsigned int  bm_data_stack_rollover              :1;   //10
        volatile unsigned int  bm_command_stack_rollover           :1;   //11
        volatile unsigned int  bc_rt_command_stack_overflow        :1;   //12
        volatile unsigned int  bc_rt_transmitter_timerout          :1;   //13
        volatile unsigned int  ram_parity_error                    :1;   //14
        volatile unsigned int                                      :1;   //15
        volatile unsigned int                                      :16;   //16-31
    }bit;
};

union DSP_1553_CFG1
{
	volatile unsigned int all;
    struct
    {
        volatile unsigned int  bc_message_in_progress              :1;   //0
        volatile unsigned int                                      :6;   //1-6
        volatile unsigned int  rt_flag                             :1;   //7
        volatile unsigned int  subsystem_flag                      :1;   //8
        volatile unsigned int  service_request                     :1;   //9
        volatile unsigned int  busy                                :1;   //10
        volatile unsigned int  dynamic_bus_control_acceptance      :1;   //11
        volatile unsigned int                                      :2;   //12-13
        volatile unsigned int  bc_rt_bm_mode_set                   :2;   //14-15
        volatile unsigned int                                      :16;   //16-31
    } rt;
    struct
    {
        volatile unsigned int  bc_message_in_progress              :1;   //0
        volatile unsigned int  bc_frame_in_progress                :1;   //1
        volatile unsigned int  bc_enabled                          :1;   //2
        volatile unsigned int  double_single_retry                 :1;   //3
        volatile unsigned int  retry_enabled                       :1;   //4
        volatile unsigned int  message_gap_timer_enabled           :1;   //5
        volatile unsigned int                                      :2;   //6-7
        volatile unsigned int  frame_auto_repeat                   :1;   //8
        volatile unsigned int                                      :4;   //9-12
        volatile unsigned int  current_area_a_b                    :1;   //13
        volatile unsigned int  bc_rt_bm_mode_set                   :2;   //14-15
        volatile unsigned int                                      :16;   //16-31
    } bc;
};


union DSP_1553_CFG2
{
   volatile unsigned int all;
    struct
    {
        volatile unsigned int                                      :2;   //0-1
        volatile unsigned int  clear_service_request               :1;   //2
        volatile unsigned int  level_interrupt_request             :1;   //3
        volatile unsigned int  interrupt_status_auto_clear         :1;   //4
        volatile unsigned int  load_time_tag_on_sync               :1;   //5
        volatile unsigned int  clear_time_tag_on_sync              :1;   //6
        volatile unsigned int  time_tag_resolution                 :3;   //7-9
        volatile unsigned int                                      :3;   //10-12
        volatile unsigned int  busy_look_up_table_enable           :1;   //13
        volatile unsigned int                                      :2;   //14-15
        volatile unsigned int                                      :16;  //16-31
    }bit;

};

union DSP_1553_SRR
{
   volatile unsigned int all;
    struct
    {
        volatile unsigned int  reset                               :1;   //0
        volatile unsigned int  bc_bm_start                         :1;   //1
        volatile unsigned int  interrupt_reset                     :1;   //2
        volatile unsigned int  time_tag_reset                      :1;   //3
        volatile unsigned int                                      :1;   //4
        volatile unsigned int  bc_stop_on_frame                    :1;   //5
        volatile unsigned int  bc_stop_on_message                  :1;   //6
        volatile unsigned int                                      :9;   //7-15
        volatile unsigned int                                      :16;  //16-31
    }bit;

};

union DSP_1553_SRR_STACK_ADDR
{
	union DSP_1553_SRR SRR;
	volatile unsigned int STACK_ADDR;
};


union DSP_1553_INT_STA
{
   volatile unsigned int all;
    struct
    {
        volatile unsigned int  end_of_message                       :1;   //0
        volatile unsigned int  bc_status_set_rt_mode_code           :1;   //1
        volatile unsigned int  format_error                         :1;   //2
        volatile unsigned int  bc_end_of_frame                      :1;   //3
        volatile unsigned int  bc_msg_rt_subaddr_control_word_end   :1;   //4
        volatile unsigned int  rt_circular_buffer_rollover          :1;   //5
        volatile unsigned int  time_tag_rollover                    :1;   //6
        volatile unsigned int  rt_addr_parity_error                 :1;   //7
        volatile unsigned int  bc_retry                             :1;   //8
        volatile unsigned int                                       :1;   //9
        volatile unsigned int  bm_data_stack_rollover               :1;   //10
        volatile unsigned int  bm_command_stack_rollover            :1;   //11
        volatile unsigned int  bc_rt_command_stack_overflow         :1;   //12
        volatile unsigned int  bc_rt_transmitter_timeout            :1;   //13
        volatile unsigned int                                       :1;   //14
        volatile unsigned int  master_interrupt                     :1;   //15
        volatile unsigned int                                       :16;  //16-31
    }bit;

};


union DSP_1553_CFG3
{
   volatile unsigned int all;
    struct
    {
        volatile unsigned int  enhanced_mode_code_handle            :1;   //0
        volatile unsigned int                                       :2;   //1-2
        volatile unsigned int  busy_rx_transfre_enable              :1;   //3 
        volatile unsigned int                                       :3;   //4-6 
        volatile unsigned int  illegal_command_table_enable         :1;   //7
        volatile unsigned int                                       :8;   //8-15
        volatile unsigned int                                       :16;  //16-31
    }bit;

};

union DSP_1553_CFG4
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int                                      :3;   //0-2
        volatile unsigned int  rt_addr_config_enable               :1;   //3
        volatile unsigned int                                      :3;   //4-6
        volatile unsigned int  second_retry_chanal_select          :1;   //7
        volatile unsigned int  first_retry_chanal_select           :1;   //8
        volatile unsigned int                                      :7;   //9-15
        volatile unsigned int                                      :16;  //16-31
    }bit;

};


union DSP_1553_CFG5
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  rt_address_parity                  :1;   //0
        volatile unsigned int  rt_address4_0                      :5;   //1-5
        volatile unsigned int                                     :3;   //6-8
        volatile unsigned int  response_timeout_select            :2;   //9-10
        volatile unsigned int                                     :5;   //11-15
        volatile unsigned int                                     :16;  //16-31
    }bit;

};



union DSP_1553_1M_10M
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  speed_1M_10M                       :1;   //0
        volatile unsigned int                                     :15;   //1-15
        volatile unsigned int                                     :16;  //16-31
    }bit;

};


union DSP_1553_RT_STA
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  terminal_flag                       :1;   //0
        volatile unsigned int  dynamic_bus_control_accept          :1;   //1
        volatile unsigned int  sysbsystem_flag                     :1;   //2
        volatile unsigned int  busy                                :1;   //3
        volatile unsigned int  broadcast_command_received          :1;   //4
        volatile unsigned int                                      :3;   //5-7
        volatile unsigned int  service_request                     :1;   //8
        volatile unsigned int  instrumentation                     :1;   //9
        volatile unsigned int  message_error                       :1;   //10
        volatile unsigned int  read_only_0                         :5;   //11-15
        volatile unsigned int                                      :16;  //16-31
    }bit;

};


union DSP_1553_RT_BIT_REG
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  command_word_contents_error          :1;   //0
        volatile unsigned int  command_word_error                   :1;   //1
        volatile unsigned int  no_response_error                    :1;   //2
        volatile unsigned int  sync_address_error                   :1;   //3
        volatile unsigned int  parity_bit_count_error               :1;   //4
        volatile unsigned int  incorrect_sync_received              :1;   //5
        volatile unsigned int  word_count_error                     :1;   //6
        volatile unsigned int                                       :1;   //7
        volatile unsigned int  channel_a_b                          :1;   //8
        volatile unsigned int  terminal_flag_inhibited              :1;   //9
        volatile unsigned int  transmitter_shutdown_a               :1;   //10
        volatile unsigned int  transmitter_shutdown_b               :1;   //11
        volatile unsigned int                                       :3;   //12-14
        volatile unsigned int  transmitter_timeout                  :1;   //15
        volatile unsigned int                                       :16;  //16-31      
        
    }bit;
};


union DSP_1553_IDLE_REG
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  empty_message_count                  :1;   //0-5
        volatile unsigned int                                       :1;   //6-7
        volatile unsigned int  empty_start_location                 :1;   //8-13
        volatile unsigned int                                       :1;   //14-15
        volatile unsigned int                                       :16;  //16-31   
                
    }bit;
};

union DSP_1553_BC_CTRL
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  rt2rt                                :1;  //0
        volatile unsigned int  boardcast_format                     :1;  //1
        volatile unsigned int  mode_code_format                     :1;  //2
        volatile unsigned int                                       :1;  //3
        volatile unsigned int  eom_interrupt_enable                 :1;  //4 
        volatile unsigned int                                       :1;  //5  
        volatile unsigned int                                       :1;  //6   
        volatile unsigned int  a_b_bus_channel                      :1;  //7  
        volatile unsigned int  retry_enabled                        :1;  //8   
        volatile unsigned int                                       :1;  //9  
        volatile unsigned int  terminal_flag_bit_mask               :1;  //10    
        volatile unsigned int  subsys_flag_bit_mask                 :1;  //11  
        volatile unsigned int  subsys_busy_bit_mask                 :1;  //12
        volatile unsigned int  service_request_bit_mask             :1;  //13 
        volatile unsigned int  m_e_mask                             :1;  //14 
        volatile unsigned int                                       :1;  //15  
        volatile unsigned int                                       :16;  //16-31  
                
    }bit;
};

union DSP_1553_BC_CMD
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  data_word_count_mode_code            :5;  //0-4
        volatile unsigned int  subaddress_mode                      :5;  //5-9
        volatile unsigned int  t_r                                  :1;  //10
        volatile unsigned int  remote_terminal_address              :5;  //11-15
        volatile unsigned int                                       :16;  //16-31        
    }bit;
};

union DSP_1553_BC_MSG_STATUS
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  invalid_word                         :1;  //0
        volatile unsigned int  incorrect_sync_type                  :1;  //1
        volatile unsigned int  word_count_error                     :1;  //2
        volatile unsigned int  wrong_status_address                 :1;  //3
        volatile unsigned int  good_data_block_transfre             :1;  //4
        volatile unsigned int  retry_count                          :2;  //5-6
        volatile unsigned int  masked_status_set                    :1;  //7
        volatile unsigned int                                       :1;  //8
        volatile unsigned int  no_response_timeout                  :1;  //9
        volatile unsigned int  format_error                         :1;  //10
        volatile unsigned int  status_set                           :1;  //11
        volatile unsigned int  error_flag                           :1;  //12
        volatile unsigned int  channel_a_b                          :1;  //13
        volatile unsigned int                                       :1;  //14
        volatile unsigned int  eom                                  :1;  //15
        volatile unsigned int                                       :16;  //16-31        
    }bit;
};

union DSP_1553_SUB_CTRL
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  bcst_memory_management               :3;  //0-2
        volatile unsigned int  bcst_circ_buf_int                    :1;  //3
        volatile unsigned int  bcst_emo_int                         :1;  //4
        volatile unsigned int  rx_memory_management2                :3;  //5-7
        volatile unsigned int  rx_circ_buf_int                      :1;  //8
        volatile unsigned int  rx_emo_int                           :1;  //9
        volatile unsigned int  tx_memory_management                 :3;  //10-12
        volatile unsigned int  tx_circ_buf_int                      :1;  //13
        volatile unsigned int  tx_emo_int                           :1;  //14
        volatile unsigned int  double_buffer_enable                 :1;  //15
        volatile unsigned int                                       :16;  //16-31        
    }bit;
};

union DSP_1553_RT_BM_MSG_STATUS
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  rt_rt_2nd_command_error             :1;  //0
        volatile unsigned int  rt_rt_synch_address_error           :1;  //1
        volatile unsigned int  invalid_word                        :1;  //2
        volatile unsigned int  incorrect_data_sync                 :1;  //3
        volatile unsigned int  word_count_error                    :1;  //4
        volatile unsigned int  illegal_command_word                :2;  //5-6
        volatile unsigned int  data_stack_rollover                 :1;  //7
        volatile unsigned int                                      :1;  //8
        volatile unsigned int  no_response_timeout                 :1;  //9
        volatile unsigned int  format_error                        :1;  //10
        volatile unsigned int  rt_rt_format                        :1;  //11
        volatile unsigned int  error_flag                          :1;  //12
        volatile unsigned int  channel_a_b                         :1;  //13
        volatile unsigned int  som                                 :1;  //14
        volatile unsigned int  eom                                 :1;  //15
        volatile unsigned int                                      :16;  //16-31        
    }bit;
};


union DSP_1553_SEU_ADDR
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  error_addr                          :12;  //0-11
        volatile unsigned int  fixed_value                         :4;  //12-15
        volatile unsigned int                                      :16;  //16-31        
    }bit;
};


union DSP_1553_DEU_ADDR
{
    volatile unsigned int all;
    struct
    {
        volatile unsigned int  error_addr                          :12;  //0-11
        volatile unsigned int  fixed_value                         :4;  //12-15
        volatile unsigned int                                      :16;  //16-31        
    }bit;
};

/**
 * @brief Structure representing DSP 1553 Registers
 * 
 * This structure contains the register definitions for DSP 1553 communication interface.
 * Each member represents a specific control/status register or configuration register.
 *
 * @struct DSP_1553_Regs
 */
struct  DSP_1553_Regs
{
    union DSP_1553_IMR            IMR_Reg;
    union DSP_1553_CFG1    	  	  CFG1_Reg;
    union DSP_1553_CFG2       	  CFG2_Reg;
    union DSP_1553_SRR_STACK_ADDR SRR_STACK_ADDR_Reg;
    volatile unsigned int         INIT_STACK_ADDR_Reg;
    volatile unsigned int         TTR0_Reg;
    union DSP_1553_INT_STA        INT_STA_Reg;
    union DSP_1553_CFG3           CFG3_Reg;
    union DSP_1553_CFG4           CFG4_Reg;
    union DSP_1553_CFG5           CFG5_Reg;
    volatile unsigned int         BM_STACK_ADDR_Reg;
    union DSP_1553_1M_10M         Speed_1M_10M_Reg;
    volatile unsigned int         Reserved1;
    volatile unsigned int  		  LAST_CMD_Reg;
    union DSP_1553_RT_STA         RT_STA_Reg;
    union DSP_1553_RT_BIT_REG     RT_BIT_Reg_Reg;
    union DSP_1553_SEU_ADDR       SEU_ADDR_Reg;
    union DSP_1553_DEU_ADDR       DEU_ADDR_Reg;
};

/**
 * @brief Structure representing a 1553B Bus Controller (BC) message stack.
 * 
 * This structure contains the elements necessary for managing BC message transmission
 * and status monitoring in 1553B protocol communication.
 * 
 * @struct DSP_1553_BC_Stack
 * @field BC_MSG_STATUS Union containing message status information for the Bus Controller
 * @field TTR Time Tag Register - Contains timing information for the message
 * @field message_interval_word Word defining the interval between messages
 * @field message_addr Memory address of the message data
 */
struct  DSP_1553_BC_Stack
{
	union DSP_1553_BC_MSG_STATUS BC_MSG_STATUS;
	volatile unsigned int TTR;
	volatile unsigned int message_interval_word;
	volatile unsigned int message_addr;
};

/**
 * @brief Structure representing a 1553B Bus Controller Message Block
 * 
 * This structure defines the format of a message block used by the Bus Controller (BC)
 * in 1553B communications. It contains control information, command word,
 * and data buffer for message transmission/reception.
 * 
 * @struct DSP_1553_BC_Message_Block
 * @field BC_CTRL Control word union containing BC control bits
 * @field BC_CMD Command word union containing BC command information
 * @field DATA Array of 36 words for message data storage (maximum 32 data words + status words)
 */
struct 	DSP_1553_BC_Message_Block
{
	union DSP_1553_BC_CTRL   BC_CTRL;
	union DSP_1553_BC_CMD    BC_CMD;
	volatile unsigned int    DATA[36];
};

/**
 * @brief Memory structure for the 1553B Bus Controller
 * 
 * This structure represents the memory layout for the 1553B Bus Controller (BC).
 * It contains message stacks, control information, and message blocks used in 1553B communication.
 * 
 * @struct DSP_1553_BC_Memory
 * 
 * @field BC_Stack Array of 64 BC stack entries for command scheduling
 * @field STACK_POINTER Current position in the BC stack
 * @field MESSAGE_COUNT Counter for processed messages
 * @field reserve1 Reserved space (6 words)
 * @field BC_Message_Block Array of 94 message block definitions
 * @field reserve2 Reserved space (260 words)
 * 
 * @note Total size of structure is designed to fit specific memory mapping requirements
 */
struct  DSP_1553_BC_Memory
{
	struct  DSP_1553_BC_Stack BC_Stack[64];
	volatile unsigned int STACK_POINTER;
	volatile unsigned int MESSAGE_COUNT;
	volatile unsigned int reserve1[6];
	struct 	DSP_1553_BC_Message_Block  BC_Message_Block[94];
	volatile unsigned int reserve2[260];
};

/**
 * @brief Structure representing a 1553B Remote Terminal (RT) message stack
 * 
 * This structure contains the necessary elements for managing RT message communication
 * in 1553B protocol. It includes status information, timing, data pointer and command
 * information.
 * 
 * @struct DSP_1553_RT_Stack
 * @field status_word Union containing RT message status information
 * @field timer_lable_word Time Tag Register value for message timing
 * @field data_point_word Pointer to message data location
 * @field order_word Command/control word for the RT message
 */
struct  DSP_1553_RT_Stack
{
    union DSP_1553_RT_BM_MSG_STATUS   status_word;
    volatile unsigned int timer_lable_word;
    volatile unsigned int data_point_word;
    volatile unsigned int order_word;
};

/**
 * @brief Structure for 1553B Remote Terminal (RT) Lookup Table
 * 
 * This structure defines the memory layout for a 1553B Remote Terminal lookup table.
 * It contains arrays of memory addresses (Sub-Addresses) for different message types:
 * receive, transmit, broadcast, and Status/Address Control Word.
 * 
 * @details Each array has 32 entries corresponding to the possible sub-addresses (0-31)
 * in 1553B protocol. The volatile qualifier ensures direct hardware access.
 * 
 * @field Rx_SA     Array of receive sub-address memory locations
 * @field Tx_SA     Array of transmit sub-address memory locations
 * @field Bcst_SA   Array of broadcast sub-address memory locations
 * @field SACW_SA   Array of Status/Address Control Word memory locations
 */
struct DSP_1553_RT_Lookup_Table
{
    volatile unsigned int Rx_SA[32];
    volatile unsigned int Tx_SA[32];
    volatile unsigned int Bcst_SA[32];
    volatile unsigned int SACW_SA[32];
};

/**
 * @brief Structure representing a 1553B Remote Terminal (RT) data block
 * 
 * This structure defines a data block used in 1553B communication protocol
 * for Remote Terminal operations. It contains a single array of 32 volatile 
 * unsigned integers that can be used for data transfer.
 * 
 * @note The DATA array is declared as volatile since it may be modified by hardware
 * or other processes outside the normal flow of program execution
 * 
 * @field DATA Array of 32 words for storing 1553B RT data (16-bit words)
 */
struct DSP_1553_RT_DATA_BLOCK
{
	volatile unsigned int DATA[32];
};

/**
 * @brief Structure representing memory layout for DSP 1553 Remote Terminal
 *
 * This structure defines the memory organization for a 1553B Remote Terminal (RT)
 * implementation on a DSP platform. It contains various components needed for RT operation.
 *
 * @details The structure includes:
 * - RT Stack array for message handling (64 entries)
 * - Stack pointer for managing RT stack
 * - Mode Code interrupt and data tables
 * - RT Lookup Table for command processing
 * - Busy Bit lookup table for managing busy status
 * - Data blocks for message storage (5 initial blocks and 96 additional blocks)
 * - Command illegalization table (256 entries)
 *
 * @note The structure includes several reserved areas for alignment and future expansion
 */
struct  DSP_1553_RT_Memory
{
	struct  DSP_1553_RT_Stack  RT_Stack[64];
	volatile unsigned int STACK_POINTER;
	volatile unsigned int reserve1[7];
	volatile unsigned int Mode_Code_Selective_INT_Table[8];
	volatile unsigned int Mode_Code_Data[48];
	struct DSP_1553_RT_Lookup_Table RT_Lookup_Table;
	volatile unsigned int reserve2[128];
	volatile unsigned int Busy_Bit_Lookup_Table[8];
	volatile unsigned int reserve3[24];
	struct DSP_1553_RT_DATA_BLOCK DATA_BLOCK0_4[5];
	volatile unsigned int Cinnabd_Ukkegakuzubg_Tabke[256];
	struct DSP_1553_RT_DATA_BLOCK DATA_BLOCK5_100[96];
};

/**
 * @brief Union type for 1553B bus stack representation
 * 
 * This union allows sharing memory between Remote Terminal (RT) and Bus Controller (BC) 
 * stack structures, as only one mode can be active at a time.
 * 
 * @union DSP_1553_Stack
 * @struct rt_stack Remote Terminal stack configuration
 * @struct bc_stack Bus Controller stack configuration
 */
typedef union
{
    struct  DSP_1553_RT_Stack rt_stack;
    struct  DSP_1553_BC_Stack bc_stack;
} DSP_1553_Stack;

typedef enum
{
    B15530 = 0,
    B15531 = 1
}BUSNUM;

/**
 * @brief Enumeration for 1553B device type
 * 
 * Defines the possible types of 1553B devices:
 * - BC (Bus Controller)
 * - RT (Remote Terminal)
 */
enum TYPE_BC_RT
{
    TYPE_BC = 0,
    TYPE_RT = 1
};

/**
 * @brief Structure representing a 1553B Remote Terminal (RT) message
 * 
 * This structure holds message data and control information for 1553B RT communication
 * 
 * @struct B1553_RT_MSG
 * @field status_word The RT status word containing status and response information
 * @field timer_lable_word Timestamp or label associated with the message
 * @field data_point_word Data pointer or index information
 * @field order_word Command word received from Bus Controller (BC)
 * @field data Array containing up to 32 words of message payload data
 */
typedef struct
{
    union DSP_1553_RT_BM_MSG_STATUS status_word;
    unsigned short timer_lable_word;
    unsigned short data_point_word;
    union DSP_1553_BC_CMD order_word;
    unsigned short data[32];
} B1553_RT_MSG;

/**
 * @brief Structure containing information about the 1553B sub-address configuration
 * 
 * This structure holds the length information for receive and transmit operations
 * on a 1553B sub-address.
 * 
 * @struct B1553_SUB_ADDR_INFO
 * @field Rx_Len Length of data to be received (in bytes)
 * @field Tx_Len Length of data to be transmitted (in bytes)
 */
typedef struct 
{
    unsigned char Rx_Len;
    unsigned char Tx_Len;
} B1553_SUB_ADDR_INFO;

/**
 * @brief Enumerates the working modes of the 1553B device
 * 
 * This enumeration defines various operational modes for the 1553B communication device:
 * - Bus Controller (BC) modes: Normal and Enhanced
 * - Monitor modes: Word and Message monitoring
 * - Remote Terminal (RT) modes: Normal, Enhanced, and RT/MMT combination
 * - Idle state
 */
typedef enum
{
    NO_ENHANCE_BC = 0,
    ENHANCE_BC = 1,
    WORD_MONITOR = 2,
    MES_MONITOR = 3,
    NO_ENHANCE_RT = 4,
    ENHANCE_RT = 5,
    RT_MMT = 6,
    IDEL = 7
} WORK_MODE;

/**
 * @brief Enumerates the active areas for 1553B data transfer
 *
 * This enumeration defines the two possible active areas (A and B) that can be
 * used for data transfer operations in the 1553B communication protocol.
 *
 * @enum ActiveArea
 * @var ActiveArea::Area_A
 *     First active area (value = 0)
 * @var ActiveArea::Area_B 
 *     Second active area (value = 1)
 */
typedef enum
{
    Area_A = 0,
    Area_B = 1
}ActiveArea;

/**
 * @brief RT operation modes for message buffering
 * 
 * Defines different modes for handling RT (Remote Terminal) message buffering:
 * - Single mode: Processes one message at a time
 * - Double buffer mode: Alternates between two message buffers
 * - Loop buffer mode: Continuously cycles through a circular buffer
 */
#define RT_MODE_SINGLE  0
#define RT_MODE_DOUBLE  1
#define RT_MODE_LOOP    2

/**
 * @brief Buffer size enumeration for 1553B communication
 *
 * This enumeration defines various buffer sizes used in 1553B communication protocol.
 * The values represent the number of words in the buffer.
 *
 * @enum BUFFERSIZE
 * @value SINGLEMESS   32 words buffer size for single message
 * @value DOUBLEBUF    64 words double buffer size
 * @value WORD_128     128 words buffer size
 * @value WORD_256     256 words buffer size
 * @value WORD_512     512 words buffer size
 * @value WORD_1024    1024 words buffer size
 * @value WORD_2048    2048 words buffer size
 * @value WORD_4096    4096 words buffer size
 * @value WORD_8192    8192 words buffer size
 * @value NOCONFIG     No configuration required (0)
 */
typedef enum
{
    SINGLEMESS = 32,
    DOUBLEBUF = 64,
    WORD_128 = 128,
    WORD_256 = 256,
    WORD_512 = 512,
    WORD_1024 = 1024,
    WORD_2048 = 2048,
    WORD_4096 = 4096,
    WORD_8192 = 8192,
    NOCONFIG = 0
} BUFFERSIZE;

/**
 * @brief Structure representing RT (Remote Terminal) data for 1553B communication
 *
 * This structure holds data received through 1553B bus for a Remote Terminal,
 * including subaddress, message counts, and the actual data buffer.
 *
 * @struct B1553_RT_DATA
 * @field sub_addr The subaddress of the Remote Terminal
 * @field data_cnt Count of messages received
 * @field data_len Length of each message in words
 * @field data 2D array storing the received data messages
 *             First dimension: number of messages (B1553_MAX_READ_MSG_NUM)
 *             Second dimension: length of each message (B1553_MAX_MSG_LEN)
 */
typedef struct
{
    unsigned char sub_addr;
    unsigned char data_cnt;
    unsigned char data_len;
    unsigned short data[B1553_MAX_READ_MSG_NUM][B1553_MAX_MSG_LEN];
} B1553_RT_DATA;

/**
 * @brief Structure representing 1553B bus configuration information
 * 
 * This structure holds configuration and status information for a 1553B bus interface,
 * including Remote Terminal (RT) settings and subaddress configurations.
 * 
 * @struct B1553_INFO
 * @field Type_BC_RT Operation mode (Bus Controller or Remote Terminal)
 * @field RTMode RT operation mode (Single Message, Double Buffer, or Circular Buffer) 
 * @field Rx_Len Memory length of received data
 * @field Tx_Len Memory length of data to transmit
 */
typedef struct 
{
    unsigned char Type_BC_RT;       //模式（BC 端、RT 端）
    unsigned char RTMode;           //RT 模式（单消息模式、循环缓冲模式）
    unsigned short Rx_Len;           //接收数据缓存区长度
    unsigned short Tx_Len;           //发送数据缓存区长度
} B1553_INFO;


void b1553_rt_init(unsigned int rt_addr, unsigned short irqen);
unsigned int b1553_rt_start(unsigned int enable);
int b1553_rt_write(unsigned short sub_addr, unsigned short *msg, unsigned short msg_len);
int b1553_rt_read_next_msg(B1553_RT_MSG *msg);
int b1553_get_msg_num(void);
void b1553_bc_init();
void b1553_bc_tra_write(unsigned int msg_index, unsigned int retry_enable,unsigned int ab, unsigned int mode_format, unsigned int rt_addr, unsigned int sub_addr,
    unsigned int data_cnt,unsigned int tr, unsigned short *data);
void b1553_bc_send(unsigned int msg_cnt);
void b1553_bc_tra_read(unsigned int msg_index, unsigned int data_cnt, unsigned short *data);
int axi_1553b_init_pcie_fd(int fd);

#endif
