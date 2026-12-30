#ifndef ut_config_v4H
#define ut_config_v4H

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ut_reg.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define UTCFG_v4_iCAMPO          '['
#define UTCFG_v4_fCAMPO          ']'
#define UTCFG_v4_iCFG            '('
#define UTCFG_v4_fCFG            ')'
#define UTCFG_v4_SIZE            2
#define UTCFG_v4                 "UT"
#define UTCFG_v4_VERSION_SIZE    16

#define UTCFG_v4_VERSION_HW      0
#define UTCFG_v4_VERSION_HW_DSC  '1'
#define UTCFG_v4_VERSION_HW_USC  '2'

#define UTCFG_v4_SIZE_DATE       20

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

typedef struct TUT_ConfigData_v4 {
   vector<CVirtualChannel *> virtual_channel;
   vector<int> encoder_sign;
   vector<float> encoder_scan_length;
   vector<int> encoder_steps_mm;
   vector<float> encoder_scan_resolution;
   vector<int> encoder_scan_resolution_steps;
   int trigger_source;
   int encoder_trigger;
   int encoder_auxiliar;
   int auxiliar_scan_enabled;
   int scan_time;
   int scan_lines;
   int scan_lines_view;
} TUT_ConfigData_v4;

extern TUT_ConfigData_v4 gb_ut_cfg_v4;

int UT_LoadConfig_v4 (char *file, int64 file_position, bool set_config);
int64 UT_SaveConfig_v4 (char *file, int64 file_position);

int64 UT_SaveConfig_v4 (TFileStream ^f, int64 file_position=-1);
int64 UT_LoadConfigData_v4 (fstream &f);

#endif
