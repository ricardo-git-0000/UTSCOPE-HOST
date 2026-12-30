#ifndef ut_acq_file_v0H
#define ut_acq_file_v0H

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <vector>

using namespace std;

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

typedef struct T_FilePositionGate_v0 {
	__int64 file_gate_amplitude;
	__int64 file_gate_position;
	__int64 file_gate_alarm;
	__int64 file_gate_start_sample;
} T_FilePositionGate_v0;

typedef struct T_FilePositionEncoder_v0 {
	__int64 file_encoder_value;
	__int64 file_encoder_index;
} T_FilePositionEncoder_v0;

typedef struct T_FilePositionData_v0 {
	__int64 file_raw_data;
	__int64 file_dsp_data;
	vector<T_FilePositionGate_v0> file_sw_gate;
	vector<T_FilePositionGate_v0> file_hw_gate;
	__int64 file_counter;
	vector<T_FilePositionEncoder_v0> file_encoder;
	__int64 file_sw_timestamp;
	__int64 file_timestamp;
} T_FilePositionData_v0;

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

int UT_LoadBinFileAcquisitionData_v0(fstream &f, char* file);

#endif
