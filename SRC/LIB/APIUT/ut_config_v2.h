#ifndef ut_config_v2H
#define ut_config_v2H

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

#define UTCFG_v2_iCAMPO          '['
#define UTCFG_v2_fCAMPO          ']'
#define UTCFG_v2_iCFG            '('
#define UTCFG_v2_fCFG            ')'
#define UTCFG_v2_SIZE            2
#define UTCFG                    "UT"
#define UTCFG_v2_VERSION_SIZE    16
#define UTCFG_v2_SW_VERSION_SIZE 25

#define UTCFG_v2_VERSION_HW      0
#define UTCFG_v2_VERSION_HW_DSC  '1'
#define UTCFG_v2_VERSION_HW_USC  '2'

#define UTCFG_v2_SIZE_DATE       20

#define SW_N_GATES_v2	         3

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

typedef struct TGate_v2 {
	float start;
	float width;
   float threshold;
   int enable;
   int type;
   int view_type; // 0 --> B-Scan
                  // 1 --> Peak Scan
} TGate_v2;

typedef struct CVirtualChannel_v2 {
	int id;
	int tx;
	int rx;
   int pe_tr;
   int rectified;
   int acq_mode;
   float gain_db;

   float material_velocity;
   int material_velocity_type; // (0) Long. - (1) Transv.
   AnsiString material;

   float pcs;
   float thickness;
	float acq_distance;
	float acq_time;
   float reject;
   int auto_sampling_frequency;
   TGate_v2 sw_gate[SW_N_GATES_v2];

// FIR Filter
	float fir_low_frequency;
   float fir_high_frequency;
   int fir_enable;
   int fir_update;

// SW FIR Filter
	float sw_fir_low_frequency;
   float sw_fir_high_frequency;
   int sw_fir_enable;
   int sw_fir_update;

   vector<float> samples_time;
   bool flg_update_hw;

//   CAcqData *acq_data;

   // Pulser
   int auto_pulse_width;

	float probe_frequency;
   float probe_angle;
   float delay_probe;
} CVirtualChannel_v2;

typedef struct TUT_ConfigData_v2 {
   vector<CVirtualChannel_v2 *> virtual_channel;
   vector<int> encoder_sign;
   vector<float> encoder_scan_length;
   vector<int> encoder_steps_mm;
   vector<float> encoder_scan_resolution;
   vector<int> encoder_scan_resolution_steps;
   int trigger_source;
   int encoder_trigger;
   int encoder_auxiliar;
   int scan_time;
   int scan_lines;
   int scan_lines_view;
} TUT_ConfigData_v2;

extern TUT_ConfigData_v2 gb_ut_cfg_v2;

long UT_LoadConfig_v2 (char *file, char *date, long file_position);

#endif
