//------------------------------------------------------------------------------

#ifndef uscinfoH
#define uscinfoH
//------------------------------------------------------------------------------

#include "tad.h"

#define i_USB_1_1             0
#define i_USB_2_0             1

#define i_INTERFACE_USB       1
#define i_INTERFACE_PC104     2

#define i_OS_WIN32            1

#define i_BW_AIR              1

#define i_NBITS_8             8
#define i_NBITS_10            10

#define i_CRITICAL_SECTION    1

#define i_CODE_DLL            1

#define SIZE_VERSION_DLL        20
#define SIZE_VERSION_USB_DLL    20
#define SIZE_SPEED_USB_DLL      20
#define SIZE_NAME_BIT           20
#define SIZE_FPGA_BIT           20
#define SIZE_DATE_BIT           20
#define SIZE_TIME_BIT           20

#define SIZE_INFO    10 + SIZE_VERSION_DLL + SIZE_VERSION_USB_DLL + SIZE_NAME_BIT + SIZE_FPGA_BIT + SIZE_DATE_BIT + SIZE_TIME_BIT

//typedef struct TUSCInfo {
//    BYTE VelUSB;
//    BYTE NumChannel;
//    BYTE NumGates;
//    BYTE Interface;
//    BYTE OS;
//    BYTE LowBW;
//    BYTE NBits;
//    BYTE CriticalSection;
//    BYTE CodeDLL;
//    BYTE n_pulses;
//    BYTE emi_filter;
//    BYTE average;
//    BYTE cat;
//    BYTE sampling_frequency;
//    BYTE encoder_trigger;
//    BYTE external_trigger;
//    BYTE prf_trigger;
//    BYTE trigger_level;
//    BYTE factor_comp;
//    BYTE video;
//    BYTE encoder_y;
//    char VersionDLL[255];
//    char VersionUSBDLL[255];
//    char SpeedUSBDLL[255];
//    char NameBIT[255];
//    char FPGABIT[255];
//    char DateBIT[255];
//    char TimeBIT[255];
//} TUSCInfo;

#endif
