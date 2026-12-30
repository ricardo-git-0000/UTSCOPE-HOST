#ifndef ur_globalH
#define ur_globalH

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#if !defined(_MSC_VER)
   #include <System.hpp>
#endif

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define _UR_VERSION_DLL_MAJOR 	"1"
#define _UR_VERSION_DLL_MINOR 	"0"
#define _UR_VERSION_DLL_RELEASE 	"0"
#define _UR_VERSION_DLL_BUILD 	"0"
#define _UR_VERSION_DLL_DATE 		"30/09/2019"

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

extern AnsiString gb_ur_last_answer;
extern char gb_ur_msg_progress_open_sys[255];
extern int gb_ur_progress_open_sys;
extern bool gb_ur_ethernet_connected;
extern bool gb_ur_no_hw;
extern int gb_ur_tcp_port;
extern char gb_ur_tcp_ip[255];

#endif
