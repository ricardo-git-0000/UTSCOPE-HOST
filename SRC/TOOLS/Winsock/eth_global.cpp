// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include "eth_global.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

int gb_eth_connect_timeout = 3;
int gb_eth_comm_timeout = 2;

int gb_winsock_minor_version = 0;
int gb_winsock_major_version = 0;
AnsiString gb_winsock_description = "";
AnsiString gb_winsock_status = "";
int gb_no_hw = 0;
int gb_ethernet_file_log_enabled = 0;
FILE *gb_ethernet_file_log_handle = NULL;

