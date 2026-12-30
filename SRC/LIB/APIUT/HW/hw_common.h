#ifndef hw_commonH
#define hw_commonH

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

#define SIZE_VERSION_DLL        20
#define SIZE_VERSION_USB_DLL    20
#define SIZE_SPEED_USB_DLL      20
#define SIZE_NAME_BIT           20
#define SIZE_FPGA_BIT           20
#define SIZE_DATE_BIT           20
#define SIZE_TIME_BIT           20

#define SIZE_INFO    10 + SIZE_VERSION_DLL + SIZE_VERSION_USB_DLL + SIZE_NAME_BIT + SIZE_FPGA_BIT + SIZE_DATE_BIT + SIZE_TIME_BIT

#define HWCFG_PARAM     '-'
#define HWCFG_iCAMPO    '['
#define HWCFG_fCAMPO    ']'
#define HWCFG_iCFG      '('
#define HWCFG_fCFG      ')'
#define HWCFG_SIZE      3
#define HWCFG           "HW"
#define HWCFG_SIZE_DATE 20


#endif


