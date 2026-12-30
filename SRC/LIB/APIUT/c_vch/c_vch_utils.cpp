// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

//#if defined(_MSC_VER)
//   #include <string>  
//#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_vch_utils.h"
#include "ut_reg.h"
//#include "apiut_dev.h"
#include "vch_error_code.h"
#include "log.h"
//#include "c_xml_config.h"
//#include "apiut.h"
#include "cfg_hw.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc.h"
//#include "c_buffer_scan_hw_global.h"
#include "c_buffer_scan_hw_ut.h"
//#include "c_buffer_scan_dsp.h"
#include "buffer_data.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::SampleTime(void)
{
   int n_samples;
   //float acq_time;

   if ((n_samples = DSC_GetAScanDataNumber(cfg_.id)) < 0) return RLOG(n_samples);
   //if ((acq_time = SamplesToTime_AScan(n_samples)) < 0) return RLOG(acq_time);
   return n_samples > 0 ? acq_time / (float)n_samples : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::SampleDistance(void)
{
   return TimeToDistance(SampleTime());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::DistanceToTime(float data)
{
   float result = 0;

   if (data == 0) return 0;
   if (cfg_.material_velocity > 0)
   {
      if (cfg_.pe_tr == 0) result = data * (float)2. / cfg_.material_velocity;
      else result = data / cfg_.material_velocity;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::TimeToDistance(float data)
{
   float result = 0;

   if (data == 0) return 0;
   if (cfg_.material_velocity > 0)
   {
      if (cfg_.pe_tr == 0) result = data * cfg_.material_velocity / (float)2.;
      else result = data * cfg_.material_velocity;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::DistanceToSamples_AScan(float data)
{
   return TimeToSamples_AScan(DistanceToTime(data));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::TimeToSamples_AScan(float data)
{
   int n_samples, reductor_factor;
   float sampling_frequency;

   if (data == 0) return 0;
   if ((reductor_factor = DSC_GetReductionFactor(cfg_.id)) < 0) return RLOG(reductor_factor);
   if ((sampling_frequency = DSC_GetSamplingFrequency(cfg_.id)) < 0) return (float)RLOG(sampling_frequency);
   n_samples = Round32(data * sampling_frequency);
   if (reductor_factor > 1) // Con el reductor siempre es núemro para de muestras
      n_samples = RoundUp32((float)n_samples / (reductor_factor + (float)1.)) * 2;
   return n_samples;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::SamplesToTime_AScan(int data)
{
   int n_samples, reductor_factor;
   float sampling_frequency;

   if (data == 0) return 0;
   if ((reductor_factor = DSC_GetReductionFactor(cfg_.id)) < 0) return RLOG(reductor_factor);
   if ((sampling_frequency = DSC_GetSamplingFrequency(cfg_.id)) < 0) return (float)RLOG(sampling_frequency);
   if (reductor_factor > 1) // Con el reductor siempre es núemro para de muestras
      n_samples = Round32((float)data * ((float)reductor_factor + (float)1) / (float)2);
   else n_samples = data;
   return n_samples / sampling_frequency;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::SamplesToDistance_AScan(int data)
{
   return TimeToDistance(SamplesToTime_AScan(data));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::DistanceToSamples_HWGate(float data)
{
   return TimeToSamples_HWGate(DistanceToTime(data));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::TimeToSamples_HWGate(float data)
{
   int n_samples;
   float sampling_frequency;

   if (data == 0) return 0;
   if ((sampling_frequency = DSC_GetSamplingFrequency(cfg_.id)) < 0) return (float)RLOG(sampling_frequency);
   n_samples = Round32(data * sampling_frequency);
   return n_samples;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::SamplesToTime_HWGate(int data)
{
   float result = 0;
   int n_samples;

   if ((n_samples = DSC_GetAScanDataNumber(cfg_.id)) < 0) return RLOG(n_samples);
   return n_samples > 0 ? data * acq_time / n_samples : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::SamplesToDistance_HWGate(int data)
{
   return TimeToDistance(SamplesToTime_HWGate(data));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int CVirtualChannel::PeakPositionToSample(short int data)
{
   int reductor_factor;
   short int result = data;

   if ((reductor_factor = DSC_GetReductionFactor(cfg_.id)) < 0) return RLOG(reductor_factor);
   if (reductor_factor > 1) // Con el reductor siempre es núemro para de muestras
      result = RoundUp32((float)data / (float)(reductor_factor + (float)1.)) * 2;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::SamplesToDistance(int data)
{
   int n_samples, reductor_factor;
   float sampling_frequency;
   float result = 0;

   if (data == 0) return 0;
   if ((reductor_factor = DSC_GetReductionFactor(cfg_.id)) < 0) return result;
   if ((sampling_frequency = DSC_GetSamplingFrequency(cfg_.id)) < 0) return (float)RLOG(result);
   if (reductor_factor > 1) // Con el reductor siempre es núemro para de muestras
      n_samples = Round32((float)data * ((float)reductor_factor + (float)1) / (float)2);
   else n_samples = data;
   return TimeToDistance(n_samples / sampling_frequency);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
//float CVirtualChannel::PeakADValueToAmplitude(short int data)
//{
//   float dynamic_range, result = 0;
//   int min_signal, max_signal, acq_mode;
//   unsigned short udata;
//
//   if (cfg_.id >= gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[cfg_.id] == NULL) return result;
//   if (gb_buffer_scan_dsp[cfg_.id]->Enabled_LOG() == 1 || cfg_hw->ALOG_GetEnabled(cfg_.rx) == 1)
//   {
//      if (cfg_hw->ALOG_GetEnabled(cfg_.rx) == 1)
//      {
//         dynamic_range = cfg_hw->ALOG_GetDynamicRange(cfg_.rx);
//         max_signal = 0;
//      }
//      else
//      {
//         dynamic_range = gb_buffer_scan_dsp[cfg_.id]->GetLogDynamicRange();
//         max_signal = 0;
//      }
//      switch (gb_ascan_data_format)
//      {
//      case ACQ_DATA_FORMAT_db_int8: result = 0; break;
//      case ACQ_DATA_FORMAT_db_uint8: result = abs(Round32(dynamic_range)); break;
//      default: result = 0; break;
//      }
//   }
//   else
//   {
//      if (cfg_.alog_enabled) acq_mode = 0;
//      else if (cfg_.rectified > 1) acq_mode = cfg_.rectified;
//      else if ((acq_mode = DSC_GetAcqMode(cfg_.id)) < 0) acq_mode = 0;
//      else acq_mode = 0;
//      switch (acq_mode)
//      {
//      case 0: // Modo RF
//         if (data > 0) result = (float)data * 50. / (float)gb_max_signed_signal;
//         else result = (float)data * -50. / (float)gb_min_signed_signal;
//         if (result > 50) result = 50;
//         if (result < -50) result = -50;
//         break;
//      default: // Modo VIDEO, FW, +HW, -HW
//         udata = (unsigned short)data;
//         result = (float)udata * 100. / (float)gb_max_unsigned_signal;
//         if (result > 100) result = 100;
//         if (result < 0) result = 0;
//      }
//   }
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::ValueToADData(float data)
{
   int result;
   int max_range = RangeMaxHWSignalAmplitude();

   if (cfg_.logarithmic_representation || cfg_.alog_enabled) result = Round16(data * (float)10.);
   else
   {
       if (cfg_.acq_mode == 1 || cfg_.rectified > 1 || (cfg_.wavelet_enabled && cfg_.wavelet_hilbert) || cfg_.sw_hilbert) result = Round16u(data * max_range / (float)100.);
       else result = Round16(data * max_range / (float)50.);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::ADDataToValue(int data)
{
   float result = 0;
   int range_max_signal = RangeMaxHWSignalAmplitude();
   int range_min_signal = RangeMinHWSignalAmplitude();
   short int rf_data;

   if (cfg_.logarithmic_representation || cfg_.alog_enabled) result = data / (float)10.;
   else
   {
       if (cfg_.acq_mode == 1 || cfg_.rectified > 1 || (cfg_.wavelet_enabled && cfg_.wavelet_hilbert) || cfg_.sw_hilbert)
       {
           if (range_max_signal != 0) result = (float)((unsigned short)data) * (float)100. / (float)range_max_signal;
       }
       else
       {
           rf_data = (short int)data;
           if (data > 0)
           {
               if (range_max_signal != 0)
                   result = (float)rf_data * (float)50. / (float)range_max_signal;
           }
           else
           {
               if (range_max_signal != 0)
                   result = (float)rf_data * (float)-50. / (float)range_min_signal;
           }
       }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LogDynamicRangeToADData_HWGate(float data, int* ad_data)
{
   int min_range = RangeMinSignalAmplitude_HWGate();

   if (ad_data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
   switch (gb_hw_gate_data_format)
   {
   case ACQ_DATA_FORMAT_db_int8: *ad_data = Round32(data) * 10; break;
   case ACQ_DATA_FORMAT_db_uint8: *ad_data = Round32(data * (float)-1.) * 10; break;
   default: *ad_data = Round32(data * (float)10.); break;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LogDynamicRangeToPercentage(float data, float* percent_data)
{
   if (percent_data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (data > 40) *percent_data = 100;
   else if (data < -40) *percent_data = 0;
   else *percent_data = pow((float)10., (float)data / (float)20.) * (float)100.;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el máximo valor posible de la señal.

 @return Máximo valor de la señal.
*/
// -----------------------------------------------------------------------------
int CVirtualChannel::RangeMaxHWSignalAmplitude(void)
{
   int result;

   if (cfg_.alog_enabled || cfg_.logarithmic_representation) result = 0;
   else
   {
       if (cfg_.acq_mode == 1 || cfg_.rectified > 1 || (cfg_.wavelet_enabled && cfg_.wavelet_hilbert) || cfg_.sw_hilbert) result = gb_max_unsigned_signal;
       else result = gb_max_signed_signal;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int CVirtualChannel::RangeMinHWSignalAmplitude(void)
{
   int result;

   if (cfg_.alog_enabled)
   {
      if (cfg_hw == NULL) return ELOG(charEVCH_SYSTEM_NULL, EVCH_SYSTEM_NULL);
      result = cfg_hw->ALOG_MindBSignal(cfg_.rx);
   }
   else
   {
       if (cfg_.acq_mode == 1 || cfg_.rectified > 1 || (cfg_.wavelet_enabled && cfg_.wavelet_hilbert) || cfg_.sw_hilbert) result = 0;
       else result = gb_min_signed_signal;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int CVirtualChannel::RangeMinSignalAmplitude_HWGate(void)
{
   int result = EUT_NONE;//, acq_mode;
   float dynamic_range;

   if (cfg_.logarithmic_representation || cfg_.alog_enabled)
   {
      if ((result = GET_LogDynamicRange(&dynamic_range)) < 0) return RLOG(result);
      switch (gb_hw_gate_data_format)
      {
      case ACQ_DATA_FORMAT_db_int8: result = Round32(dynamic_range); break;
      case ACQ_DATA_FORMAT_db_uint8: result = 0; break;
      default: result = Round32(dynamic_range * (float)10.); break;
      }
   }
   else result = RangeMinHWSignalAmplitude();
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int CVirtualChannel::RangeMaxSignalAmplitude_HWGate(void)
{
   int result = EUT_NONE;//, acq_mode;
   float dynamic_range;

   if (cfg_.alog_enabled || cfg_.logarithmic_representation)
   {
      if ((result = GET_LogDynamicRange(&dynamic_range)) < 0) return RLOG(result);
      switch (gb_hw_gate_data_format)
      {
      case ACQ_DATA_FORMAT_db_int8: result = 0; break;
      case ACQ_DATA_FORMAT_db_uint8: result = abs(Round32(dynamic_range)); break;
      default: result = 0; break;
      }
   }
   else return RangeMaxHWSignalAmplitude();
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
float CVirtualChannel::RangeMinSignalAmplitude_FSH(void)
{
   int error;
   float result;

   if (cfg_.logarithmic_representation || cfg_.alog_enabled)
   {
      if ((error = GET_LogDynamicRange(&result)) < 0) return (float)RLOG(error);
      switch (gb_ascan_data_format)
      {
      case ACQ_DATA_FORMAT_db_int8: result = Round32(result); break;
      case ACQ_DATA_FORMAT_db_uint8: result = abs(Round32(result)); break;
      default: result = result; break;
      }
   }
   else
   {
       if (cfg_.acq_mode == 1 || cfg_.rectified > 1 || (cfg_.wavelet_enabled && cfg_.wavelet_hilbert) || cfg_.sw_hilbert) result = (float)0;
       else result = (float)-50.;

   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
float CVirtualChannel::RangeMaxSignalAmplitude_FSH(void)
{
   float result;

   if (cfg_.logarithmic_representation || cfg_.alog_enabled) result = 0;
   else
   {
       if (cfg_.acq_mode == 1 || cfg_.rectified > 1 || (cfg_.wavelet_enabled && cfg_.wavelet_hilbert) || cfg_.sw_hilbert) result = (float)100;
       else result = (float)50.;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int CVirtualChannel::RangeMinSignalAmplitude_AScan(void)
{
   int result = EUT_NONE;//, acq_mode;
   float dynamic_range;

   if (cfg_.logarithmic_representation || cfg_.alog_enabled)
   {
      if ((result = GET_LogDynamicRange(&dynamic_range)) < 0) return RLOG(result);
      switch (gb_ascan_data_format)
      {
      case ACQ_DATA_FORMAT_db_int8: result = Round32(dynamic_range); break;
      case ACQ_DATA_FORMAT_db_uint8: result = 0; break;
      default: result = Round32(dynamic_range * (float)10.); break;
      }
   }
   else return RangeMinHWSignalAmplitude();
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int CVirtualChannel::RangeMaxSignalAmplitude_AScan(void)
{
   int result = EUT_NONE;//, acq_mode;
   float dynamic_range;

   if (cfg_.logarithmic_representation || cfg_.alog_enabled)
   {
      if ((result = GET_LogDynamicRange(&dynamic_range)) < 0) return RLOG(result);
      switch (gb_ascan_data_format)
      {
      case ACQ_DATA_FORMAT_db_int8: result = 0; break;
      case ACQ_DATA_FORMAT_db_uint8: result = abs(Round32(dynamic_range)); break;
      default: result = 0; break;
      }
   }
   else return RangeMaxHWSignalAmplitude();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::RangeSignalAmplitude_AScan(void)
{
   int result;

   result = RangeMaxSignalAmplitude_AScan() - RangeMinSignalAmplitude_AScan();
   if (result <= 0) result = 1;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::RangeSignalAmplitude_HWGate(void)
{
   int result;

   result = RangeMaxSignalAmplitude_HWGate() - RangeMinSignalAmplitude_HWGate();
   if (result <= 0) result = 1;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::UPDATE_SamplesIncrement(void)
{
   float inc_time = 0, inc_distance = 0;
   int i, n_samples;

   if ((n_samples = DSC_GetAScanDataNumber(cfg_.id)) < 0) return RLOG(n_samples);
   if (n_samples > 0)
   {
      inc_time = acq_time / (n_samples - 1);
      inc_distance = acq_distance / (n_samples - 1);
      if (n_samples != acq_data->n_samples) acq_data->n_samples = n_samples;
      if (n_samples != samples_time.size()) samples_time.resize(n_samples);
      if (n_samples != samples_distance.size()) samples_distance.resize(n_samples);
      for (i = 0; i < n_samples; i++)
      {
         samples_time[i] = i * inc_time;
         samples_distance[i] = i * inc_distance;
      }
   }
   return EVCH_NONE;
}
