#ifndef c_tgc_sw_configH
#define c_tgc_sw_configH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define SWTGCCFG_VERSION         "SWTGC-0000.0000.0000.0001"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// A C T U A L   C O N F I G   F O R M A T


typedef struct T_TGC_SW_LoadConfig {
   bool config_update;
   float hw_offset_db_gain;
   float hw_offset_lin_gain;
   bool enabled;
} T_TGC_SW_LoadConfig;

#endif
