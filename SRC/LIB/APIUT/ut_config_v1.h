#ifndef ut_config_v1H
#define ut_config_v1H

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <vcl.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ P R O J E C T   L I B R A R I E S
// =============================================================================

#include "tad.h"

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define UTCFG_v1_iCAMPO          '['
#define UTCFG_v1_fCAMPO          ']'
#define UTCFG_v1_iCFG            '('
#define UTCFG_v1_fCFG            ')'
#define UTCFG_v1_SIZE            2
#define UTCFG_v1                 "UT"
#define UTCFG_v1_VERSION_SIZE    16

#define UTCFG_v1_VERSION_HW      0
#define UTCFG_v1_VERSION_HW_DSC  '1'
#define UTCFG_v1_VERSION_HW_USC  '2'

#define UTCFG_v1_SIZE_DATE       20

#define SW_N_GATES_v1	         3

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

typedef struct TGate_v1 {
	float start;
	float width;
   float threshold;
   int enable;
   int type;
   int view_type; // 0 --> B-Scan
                  // 1 --> Peak Scan
} TGate_v1;

typedef struct CVirtualChannel_v1 {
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
   TGate_v1 sw_gate[SW_N_GATES_v1];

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
} CVirtualChannel_v1;

extern vector<CVirtualChannel_v1 *> gb_load_config_virtual_channel;
extern int gb_load_scan_time;
extern int gb_load_scan_lines;
extern int gb_load_scan_lines_view;
extern int gb_load_trigger_source;
extern float gb_load_config_velocity;
extern vector<float> gb_load_encoder_scan_length;
extern vector<float> gb_load_encoder_scan_resolution;
extern vector<int> gb_load_encoder_scan_resolution_steps;
extern vector<int> gb_load_encoder_sign;
extern vector<int> gb_load_encoder_steps_mm;
extern int gb_load_encoder_trigger;
extern int gb_load_sw_gate_number;

long UT_LoadConfig_v1 (char *file, char *date, long file_pos);
long UT_LoadConfig_v0 (char *file, char *date, long file_pos);

#endif
