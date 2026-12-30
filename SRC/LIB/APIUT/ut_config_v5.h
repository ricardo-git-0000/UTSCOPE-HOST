#ifndef ut_config_v5H
#define ut_config_v5H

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

#define UTCFG_v5_iCAMPO          '['
#define UTCFG_v5_fCAMPO          ']'
#define UTCFG_v5_iCFG            '('
#define UTCFG_v5_fCFG            ')'
#define UTCFG_v5_SIZE            2
#define UTCFG_v5                 "UT"
#define UTCFG_v5_VERSION_SIZE    16

#define UTCFG_v5_VERSION_HW      0
#define UTCFG_v5_VERSION_HW_DSC  '1'
#define UTCFG_v5_VERSION_HW_USC  '2'

#define UTCFG_v5_SIZE_DATE       20

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

typedef struct TUT_ConfigData_v5 {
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

   vector<int> log_dynamic_range_enabled; // Logarithmic Representation Enabled
   vector<float> log_dynamic_range;       // Logarithmic Representation Dynamic Range
   vector<int> fft_enabled;               // FFT Enabled
   vector<int> fft_type;                  // FFT Type

   int auxiliar_encoder_enabled;    // Auxiliar Encoder Enabled
   int gb_auto_sampling_frequency;  // Auto Sampling Frequency
   int gb_auto_pulse_width;         // Auto Pulse Width
   int gb_auto_rf_filter;           // Auto RF Filter
   int gb_fft_enabled;              // Global FFT Enabled
   int gb_log_enabled;              // Global Logarithmic Representation Enabled
   int file_scan_data_enabled;      // File Scan Data Enabled
   int file_log_enabled;            // File Log Enabled
} TUT_ConfigData_v5;

extern TUT_ConfigData_v5 gb_ut_cfg_v5;

int UT_LoadConfig_v5 (char *file, int64 file_position, bool set_config);
int64 UT_SaveConfig_v5 (char *file, int64 file_position);

int64 UT_SaveConfig_v5 (TFileStream ^f, int64 file_position=-1);
int64 UT_LoadConfigData_v5 (fstream &f);

#endif
