// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "log.h"
#include "ut_error_code.h"
#include "c_acq_data.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "ut_reg.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CAcqData class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CAcqData::CAcqData()
{
int n_hw_gates = UT_RangeHWGatesNumber();
int n_sw_gates = UT_RangeSWGatesNumber();
int n_encoders = UT_InfoMaxEncodersNumber();

   flg_hw_gate.resize(n_hw_gates);
   hw_gate_peak.resize(n_hw_gates);
   hw_gate_peak_pos.resize(n_hw_gates);
   hw_gate_start.resize(n_hw_gates);
   flg_sw_gate.resize(n_sw_gates);
   sw_gate_peak.resize(n_sw_gates);
   sw_gate_peak_pos.resize(n_sw_gates);
   sw_gate_start.resize(n_sw_gates);
   sw_gate_end.resize(n_sw_gates);
   sw_gate_alarm.resize(n_sw_gates);
	encoder_value.resize(n_encoders);
   encoder_index.resize(n_encoders);
   //if (gb_log_acq_encoder) encoder_scan.resize(n_encoders);
	if (gb_log_acq_hw_gate_peak) hw_gate_peak_scan.resize(n_hw_gates);

   trigger_error = 0;
   acq_counter = 0;
   trg_counter = 0;
   n_samples = 0;
   hw_gate_alarm = 0;
   time_stamp = 0;
   temperature = 0;
   control = 0;
   free_memory = 0;
   max_ad_value = 0;
   idx_max_ad_value = 0;
   user_tag = 0;

	SetFlag();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CAcqData::CAcqData(CAcqData *src)
{
   int i, n_hw_gates, n_sw_gates, n_encoders;

   if (src != NULL)
   {
      update = src->update;
      flg_data = src->flg_data;
      flg_hw_gate.assign(src->flg_hw_gate.begin(), src->flg_hw_gate.end());
      flg_sw_gate.assign(src->flg_sw_gate.begin(), src->flg_sw_gate.end());
      flg_encoder = src->flg_encoder;
      flg_counter = src->flg_counter;
      flg_time_stamp = src->flg_time_stamp;
      flg_trigger_error = src->flg_trigger_error;
      flg_control = src->flg_control;
      flg_free_memory = src->flg_free_memory;
      flg_max_ad_value = src->flg_max_ad_value;
      data.assign(src->data.begin(), src->data.end());
      trigger_error = src->trigger_error;
      acq_counter = src->acq_counter;
      trg_counter = src->trg_counter;
      n_samples = src->n_samples;
      hw_gate_peak.assign(src->hw_gate_peak.begin(), src->hw_gate_peak.end());
      hw_gate_peak_pos.assign(src->hw_gate_peak_pos.begin(), src->hw_gate_peak_pos.end());
      hw_gate_start.assign(src->hw_gate_start.begin(), src->hw_gate_start.end());
      sw_gate_peak.assign(src->sw_gate_peak.begin(), src->sw_gate_peak.end());
      sw_gate_peak_pos.assign(src->sw_gate_peak_pos.begin(), src->sw_gate_peak_pos.end());
      sw_gate_start.assign(src->sw_gate_start.begin(), src->sw_gate_start.end());
      sw_gate_end.assign(src->sw_gate_end.begin(), src->sw_gate_end.end());
      sw_gate_alarm.assign(src->sw_gate_alarm.begin(), src->sw_gate_alarm.end());
      hw_gate_alarm = src->hw_gate_alarm;
      sw_gate_alarm = src->sw_gate_alarm;
      time_stamp = src->time_stamp;
      temperature = src->temperature;
      encoder_value.assign(src->encoder_value.begin(), src->encoder_value.end());
      encoder_index.assign(src->encoder_index.begin(), src->encoder_index.end());     
      encoder_scan.resize(src->encoder_scan.size());
      for (i=0; i<encoder_scan.size(); i++) encoder_scan.assign(src->encoder_scan.begin(), src->encoder_scan.end());
      hw_gate_peak_scan.resize(src->hw_gate_peak_scan.size());
      for (i = 0; i < hw_gate_peak_scan.size(); i++) hw_gate_peak_scan[i].assign(src->hw_gate_peak_scan[i].begin(), src->hw_gate_peak_scan[i].end());
      control = src->control;
      free_memory = src->free_memory;
	  user_tag = src->user_tag;
      max_ad_value = src->max_ad_value;
      idx_max_ad_value = src->idx_max_ad_value;
   }
   else
   {
      n_hw_gates = UT_RangeHWGatesNumber();
      n_sw_gates = UT_RangeSWGatesNumber();
      n_encoders = UT_InfoMaxEncodersNumber();

      trigger_error = 0;
      acq_counter = 0;
      trg_counter = 0;
      n_samples = 0;
      hw_gate_alarm = 0;
      time_stamp = 0;
      temperature = 0;
      control = 0;
      free_memory = 0;
	  user_tag = 0;
      max_ad_value = 0;
      idx_max_ad_value = 0;

      flg_hw_gate.resize(n_hw_gates);
      hw_gate_peak.resize(n_hw_gates);
      hw_gate_peak_pos.resize(n_hw_gates);
      hw_gate_start.resize(n_hw_gates);
      flg_sw_gate.resize(n_sw_gates);
      sw_gate_peak.resize(n_sw_gates);
      sw_gate_peak_pos.resize(n_sw_gates);
      sw_gate_start.resize(n_sw_gates);
      sw_gate_end.resize(n_sw_gates);
      sw_gate_alarm.resize(n_sw_gates);
      encoder_value.resize(n_encoders);
      encoder_index.resize(n_encoders);
      //if (gb_log_acq_encoder) encoder_scan.resize(n_encoders);
      if (gb_log_acq_hw_gate_peak) hw_gate_peak_scan.resize(n_hw_gates);
      SetFlag();
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CAcqData::ResetFlag (void)
{
int i;
int n_hw_gates = (int)flg_hw_gate.size();
int n_sw_gates = (int)flg_sw_gate.size();

   update = false;
	flg_data = false;
//   for (i=0; i<flg_encoder.size(); i++) flg_encoder[i] = false;
   flg_encoder = false;
	flg_counter = false;
	flg_time_stamp = false;
   flg_trigger_error = false;
	flg_control = false;
   flg_free_memory = false;
   flg_max_ad_value = false;
   for (i=0; i<flg_hw_gate.size(); i++) flg_hw_gate[i] = false;
	for (i=0; i<flg_sw_gate.size(); i++) flg_sw_gate[i] = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CAcqData::SetFlag (void)
{
int i;
int n_hw_gates = (int)flg_hw_gate.size();
int n_sw_gates = (int)flg_sw_gate.size();

	update = true;
	flg_data = true;
//   for (i=0; i<flg_encoder.size(); i++) flg_encoder[i] = true;
   flg_encoder = true;
	flg_counter = true;
	flg_time_stamp = true;
   flg_trigger_error = true;
	flg_control = true;
   flg_free_memory = true;
   flg_max_ad_value = true;
   for (i=0; i<flg_hw_gate.size(); i++) flg_hw_gate[i] = true;
	for (i=0; i<flg_sw_gate.size(); i++) flg_sw_gate[i] = true;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CAcqData::Size(void)
{
   unsigned long result = 0;

   result += (sizeof(bool) * 9);
   result += (sizeof(uint16) * 7);
   result += (sizeof(uint32) * 5);
   result += (sizeof(bool) * (int)flg_hw_gate.size());
   result += (sizeof(bool) * (int)flg_sw_gate.size());
   result += (sizeof(int16) * (int)data.size());
   result += (sizeof(int16) * (int)hw_gate_peak.size());
   result += (sizeof(uint16) * (int)hw_gate_peak_pos.size());
   result += (sizeof(uint16) * (int)hw_gate_start.size());
   result += (sizeof(int16) * (int)sw_gate_peak.size());
   result += (sizeof(uint16) * (int)sw_gate_peak_pos.size());
   result += (sizeof(uint16) * (int)sw_gate_start.size());
   result += (sizeof(uint16) * (int)sw_gate_end.size());
   result += (sizeof(int32) * (int)encoder_value.size());
   result += (sizeof(uint32) * (int)encoder_index.size());
   if ((int)encoder_scan.size() > 0) result += sizeof(T_EncoderScan) * (int)encoder_scan.size();
   if ((int)hw_gate_peak_scan.size() > 0) result += (sizeof(int16) * (int)hw_gate_peak_scan.size() * (int)hw_gate_peak_scan[0].size());
   return result;
}



