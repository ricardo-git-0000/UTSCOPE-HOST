#ifndef ut_configH
#define ut_configH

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

#define UTCFG_v1_VERSION	"0000000000000001"
#define UTCFG_v2_VERSION	"0000000000000002"
#define UTCFG_v3_VERSION	"0000000000000003"
#define UTCFG_v4_VERSION	"0000000000000004"
#define UTCFG_v5_VERSION	"0000000000000005"
#define UTCFG_v6_VERSION	"0000000000000006"
#define UTCFG_v7_VERSION	"1000000000000007"
#define UTCFG_VERSION		"1000000000000008"
#define UTCFG_VERSION_SIZE    16

#define UTCFG_iCAMPO          '['
#define UTCFG_fCAMPO          ']'
#define UTCFG_iCFG            '('
#define UTCFG_fCFG            ')'
#define UTCFG_SIZE            2
#define UTCFG                 "UT"

#define UTCFG_VERSION_HW      0
#define UTCFG_VERSION_HW_DSC  '1'
#define UTCFG_VERSION_HW_USC  '2'

#define UTCFG_SIZE_DATE       20

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

typedef struct TUT_ConfigData {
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
   bool carriage_return;
   bool start_left;
   bool start_up;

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
} TUT_ConfigData;

extern TUT_ConfigData gb_ut_cfg;

int UT_LoadConfig (char *file, int64 file_position, bool set_config);

int64 UT_LoadConfig(fstream& f);

int64 UT_SaveConfig (char *file, bool create);

int64 UT_SaveConfig (TFileStream ^f, int64 file_position=-1);

int64 UT_SaveConfigData(fstream &f);

void UT_ClearConfigData (void);

int64 UT_LoadConfigData(fstream &f);

int UT_UpdateConfigData_v7(void);

#endif
