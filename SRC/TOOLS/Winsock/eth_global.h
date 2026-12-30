#ifndef eth_globalH
#define eth_globalH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#if !defined(_MSC_VER)
   #include <vcl.h>
#endif
#include <stdio.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define SEND_BUFFER_SIZE  (128*1024*2)

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

extern int gb_eth_connect_timeout;
extern int gb_eth_comm_timeout;

//extern char *gb_eth_buffer_receiver;

extern int gb_winsock_minor_version;
extern int gb_winsock_major_version;
extern AnsiString gb_winsock_description;
extern AnsiString gb_winsock_status;
extern int gb_no_hw;
extern int gb_ethernet_file_log_enabled;
extern FILE *gb_ethernet_file_log_handle;

#endif
