#ifndef ut_config_v6H
#define ut_config_v6H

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

#define UTCFG_v6_iCAMPO          '['
#define UTCFG_v6_fCAMPO          ']'
#define UTCFG_v6_iCFG            '('
#define UTCFG_v6_fCFG            ')'
#define UTCFG_v6_SIZE            2
#define UTCFG_v6                 "UT"
#define UTCFG_v6_VERSION_SIZE    16

#define UTCFG_v6_VERSION_HW      0
#define UTCFG_v6_VERSION_HW_DSC  '1'
#define UTCFG_v6_VERSION_HW_USC  '2'

#define UTCFG_v6_SIZE_DATE       20

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

typedef struct TUT_ConfigData_v6 {
   vector<CVirtualChannel *> virtual_channel;
   vector<int> encoder_sign;
   vector<float> encoder_scan_length;
   vector<int> encoder_steps_mm;
   vector<float> encoder_scan_resolution;
   vector<int> encoder_scan_resolution_steps;
   vector<float> encoder_index_scan_length;
   vector<int> encoder_index_steps_rev;
   vector<float> encoder_index_scan_resolution;
   vector<int> encoder_index_scan_resolution_steps;
   int encoder_index_auxiliar;
   int encoder_auxiliar_type;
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
} TUT_ConfigData_v6;

extern TUT_ConfigData_v6 gb_ut_cfg_v6;

int64 UT_SaveConfig_v6(char *file, int64 file_position);

int64 UT_SaveConfig_v6(TFileStream ^f, int64 file_position=-1);

int64 UT_SaveConfig_v6(fstream &f, int64 file_position = -1);

int64 UT_SaveConfigData_v6_v0(TFileStream^ f);

int64 UT_SaveConfigData_v6(fstream &f);

int UT_SaveFileConfig_EthernetLog_v6(char *file_log=NULL);

void UT_ClearConfigData_v6(void);

int64 UT_LoadConfigData_v6(fstream &f);

#endif
