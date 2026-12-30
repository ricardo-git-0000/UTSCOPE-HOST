#ifndef hwdsc_config_v0H
#define hwdsc_config_v0H

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================
//#include <SyncObjs.hpp>
#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

//#include "hwdsc_protocol.h"
//#include "hwdsc_comm.h"
#include "tad.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define DSCHW_N_CHANNEL_v0		   32
#define DSCHW_UT_N_CHANNEL_v0		8
#define DSCHW_N_GATES_v0		   3
#define DSCHW_N_ENCODERS_v0	   2

#define HWDSC_CFG_v0_PARAM       '-'
#define HWDSC_CFG_v0_iCAMPO      '['
#define HWDSC_CFG_v0_fCAMPO      ']'
#define HWDSC_CFG_v0_iCFG        '('
#define HWDSC_CFG_v0_fCFG        ')'
#define HWDSC_CFG_v0_SIZE        6
#define HWDSC_CFG_v0             "DSC-HW"
#define HWDSC_CFG_v0_SIZE_DATE   20
#define HWDSC_CFG_v0_N_CH_REG    15
#define HWDSC_CFG_v0_N_GB_REG    9

extern vector<vector<uint32> > thw_ch_v0;
extern vector<uint32> thw_gb_v0;
extern vector<vector<int> > tgate_enable_v0;
extern vector<vector<int> > tgate_type_v0;
extern int gb_load_config_high_voltage_code_v0;

int DSC_LoadConfig_v0 (char *file, char *date, long filepos);

#endif


