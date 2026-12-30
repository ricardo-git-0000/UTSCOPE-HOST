#ifndef ctgc_configH
#define ctgc_configH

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

#define TGCCFG_VERSION         "TGC-0000.0000.0000.0002"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// A C T U A L   C O N F I G   F O R M A T

typedef struct T_TGC_PointsConfig {
   float extended_start_gain;
   float extended_start_time;
   float extended_end_gain;
   float extended_end_time;
   bool extended_start;
   bool extended_end;

   float tgc_time;
   vector<float> gain;
   vector<float> tgc_offset_gain;
   vector<float> time;
   vector<float> gain_db_interpolated;
   vector<float> gain_lin_interpolated;
   vector<float> time_interpolated;
} T_TGC_PointsConfig;

typedef struct T_TGC_SlopeConfig {
   float start_point_time;
   float start_gain;
   float width_time;
   float end_gain;
   float slope;
   int extended_start_gain;
   int extended_end_gain;

   float tgc_time;
   vector<float> gain;
   vector<float> tgc_offset_gain;
   vector<float> time;
   vector<float> gain_db_interpolated;
   vector<float> gain_lin_interpolated;
   vector<float> time_interpolated;
} T_TGC_SlopeConfig;

typedef struct T_TGC_AttenuationConfig {
   float start_gain;
   float attn_coefficient;
   float frequency;
   float material_velocity;

   float tgc_time;
   vector<float> gain;
   vector<float> time;
   vector<float> gain_db_interpolated;
   vector<float> gain_lin_interpolated;
   vector<float> time_interpolated;
} T_TGC_AttenuationConfig;

typedef struct T_TGC_LoadConfig {
   bool config_update;
   float max_gain;
   float min_gain;
   int max_point;
   float time_step_max;
   float time_step_min;
   float offset_gain;
   int linked_echo_start;
   int echo_start_gate;
   float echo_start_time;
   float time_step;
   float tgc_interpolated_inc;
   int n_points_tgc_interpolated;
   int start_point;
   int start_point_step;
   int end_point;
   float acq_start_time;
   float acq_end_time;
   int config_type;

   T_TGC_SlopeConfig slope_config;
   T_TGC_PointsConfig points_config;

} T_TGC_LoadConfig;

#endif
