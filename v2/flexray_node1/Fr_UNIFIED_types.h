

#ifndef FR_UNIFIED_TYPES
#define FR_UNIFIED_TYPES

/******************************************************************************
* Includes
******************************************************************************/


/******************************************************************************
* Types
******************************************************************************/

/* FlexRay module specific pointer class, this forces to compiler to use G-instructions
for accessing the global addresses on the MC9S12 microcontrollers */
/* Used only for MC9S12 microcontrollers */
//#define FR_REG_FAR __far        /* __far modifier definition for an access to FlexRay registers */
//#define FR_DATA_FAR __far       /* __far modifier definition for an access to FlexRay memory */

/* Used only for MC9S12 microcontrollers with intergrated FlexRay module */
//#define FR_REG_FAR              /* __far modifier is not used for an access to FlexRay registers */
//#define FR_DATA_FAR __far       /* __far modifier definition for an access to FlexRay memory */

/* Used for MAC71xx, MPC5xx, MPC55xx, 56F86xx microcontroller families */
/* or the MC9S12 microcontrollers with integrated FlexRay module and FlexRay memory mapped into the Local Memory Map */
#define FR_REG_FAR             /* __far modifier is not used for an access to FlexRay registers */
#define FR_DATA_FAR            /* __far modifier is not used for an access to FlexRay memory */


typedef unsigned char       boolean;

// typedef signed char         sint8;
// typedef unsigned char       uint8;
// typedef signed short int    sint16;
// typedef unsigned short int  uint16;
// typedef signed long int     sint32;
// typedef unsigned long int   uint32;
// typedef unsigned short int  uint8_least;
// typedef unsigned int        uint16_least;
// typedef unsigned long int   uint32_least;
// typedef signed short int    sint8_least;
// typedef signed int          sint16_least;
// typedef signed long int     sint32_least;

typedef signed char         sint8;
typedef unsigned char       uint8;
typedef signed short int    sint16;
typedef unsigned short int  uint16;
typedef signed  int         sint32;
typedef unsigned  int       uint32;

typedef float               float32;
typedef uint8 Fr_return_type;

#define FR_NOT_SUCCESS  0
#define FR_SUCCESS      1

#ifndef TRUE
    #define TRUE ((boolean) 1)
#endif

#ifndef FALSE
    #define FALSE ((boolean) 0)
#endif

#ifndef NULL
    #define NULL (void *)(0)
#endif


#define FLEXRAY_READ_MEM_UINT8(addr)          (*(uint8*)(addr))
#define FLEXRAY_READ_MEM_UINT16(addr)         (*(uint16*)(addr))
//#define FLEXRAY_READ_MEM_UINT32(addr)         (*(uint32*)(addr))
#define FLEXRAY_WRITE_MEM_UINT8(addr,data)    ((*(uint8*)(addr))=(uint8)(data))
#define FLEXRAY_WRITE_MEM_UINT16(addr,data)   ((*(uint16*)(addr))=(uint16)(data))
//#define FLEXRAY_WRITE_MEM_UINT32(addr,data)   ((*(uint32*)(addr))=(uint32)(data))
#endif /* FR_UNIFIED_TYPES */
