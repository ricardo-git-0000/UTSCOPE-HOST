#ifndef buffer_dataH
#define buffer_dataH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <stdio.h>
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

#define ACQ_DATA_FORMAT_int16       0
#define ACQ_DATA_FORMAT_db_int8     1
#define ACQ_DATA_FORMAT_db_uint8    2

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

extern int gb_ascan_data_format;
extern int gb_hw_gate_data_format;

extern bool gb_enabled_trg_line_fsh_double;
extern bool gb_enabled_trg_line_fsh_int8;
extern bool gb_enabled_trg_line_db_int8;
extern bool gb_enabled_gate_position_time_double;
extern bool gb_enabled_gate_position_time_uint16;
extern bool gb_enabled_gate_position_distance_double;
extern bool gb_enabled_gate_position_distance_uint16;
extern bool gb_enabled_gate_peak_ad_value;
extern bool gb_enabled_gate_peak_fsh_double;
extern bool gb_enabled_gate_peak_fsh_int8;
extern bool gb_enabled_gate_peak_db_int8;
extern bool gb_enabled_gate_position_sample;
extern bool gb_enabled_gate_start_sample;
extern bool gb_enabled_gate_alarm;
extern vector<int> gb_enabled_encoder;
extern bool gb_enabled_time_stamp;
extern bool gb_enabled_counter;
extern bool gb_enabled_status;
extern bool gb_enabled_control;
extern bool gb_enabled_free_memory;
extern int gb_hw_gate_image_format;

// _____________________________________________________________________________
// ------ P R O T O T I P O S   D E   F U N C I O N E S
// =============================================================================

#endif
