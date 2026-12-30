#ifndef c_acq_dataH
#define c_acq_dataH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <vcl.h>
#endif
#include <hwdsc_config.h>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================
typedef struct T_EncoderScan
{
	uint16 trigger_error;
	uint32 acq_counter;
	uint32 trg_counter;
	int32 encoder_value[DSCHW_N_ENCODERS];
	uint32 encoder_index[DSCHW_N_ENCODERS];
} T_EncoderScan;

// _____________________________________________________________________________
// ------ CAcqData class
// _____________________________________________________________________________
// =============================================================================
class CAcqData
{
public:
	bool update;
	bool flg_data;
	vector<bool> flg_hw_gate;
	vector<bool> flg_sw_gate;
   bool flg_encoder;
   bool flg_counter;
   bool flg_time_stamp;
   bool flg_trigger_error;
   bool flg_control;
   bool flg_free_memory;
   bool flg_max_ad_value;

   vector<int16> data;
   uint16 trigger_error;
   uint32 acq_counter;
   uint32 trg_counter;
   uint32 n_samples;
   vector<int16> hw_gate_peak;
   vector<uint16> hw_gate_peak_pos;
   vector<uint16> hw_gate_start;
   uint16 hw_gate_alarm;
   vector<int16> sw_gate_peak;
   vector<int16> sw_gate_peak_pos;
   vector<uint16> sw_gate_start;
   vector<uint16> sw_gate_end;
   vector<uint16> sw_gate_alarm;
   uint32 time_stamp;
   uint16 temperature;
   vector<int32> encoder_value;
   vector<uint32> encoder_index;
   vector<T_EncoderScan> encoder_scan;
   vector<vector<int16> > hw_gate_peak_scan;
   uint16 control;
   uint16 free_memory;
   uint32 user_tag;

   int16 max_ad_value;
   int16 idx_max_ad_value;

   CAcqData();
   CAcqData(CAcqData* data);
   ~CAcqData() {}
	void ResetFlag (void);
	void SetFlag (void);
   unsigned long Size(void);
};

#endif
