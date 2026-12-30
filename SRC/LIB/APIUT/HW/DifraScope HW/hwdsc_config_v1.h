#ifndef hwdsc_config_v1H
#define hwdsc_config_v1H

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

#define DSCHW_v1_N_CHANNEL		32
#define DSCHW_v1_UT_N_CHANNEL		8
#define DSCHW_v1_N_GATES		3
#define DSCHW_v1_N_ENCODERS	2

#define HWDSC_v1_CFG_PARAM          '-'
#define HWDSC_v1_CFG_iCAMPO         '['
#define HWDSC_v1_CFG_fCAMPO         ']'
#define HWDSC_v1_CFG_iCFG           '('
#define HWDSC_v1_CFG_fCFG           ')'
#define HWDSC_v1_CFG_SIZE           6
#define HWDSC_v1_CFG                "DSC-HW"
#define HWDSC_v1_CFG_VERSION        "0000000000000001"
#define HWDSC_v1_CFG_VERSION_SIZE   16
#define HWDSC_v1_CFG_SIZE_DATE      20

// _____________________________________________________________________________
// ------ D A T A   T Y P E   D E F I N I T I O N
// =============================================================================

typedef struct TConfigData_v1 {
   vector<vector<uint32> > hw_ch;
   vector<uint32> hw_gb;
   vector<vector<int> > gate_enable;
   vector<vector<int> > gate_type;
   int config_high_voltage_code;
} TConfigData_v1;

extern TConfigData_v1 gb_cfg_v1;

int DSC_LoadConfig_v1 (char *file, int *id_version, long filepos);
long DSC_SaveConfig_v1 (char *file, long filepos);

#endif


