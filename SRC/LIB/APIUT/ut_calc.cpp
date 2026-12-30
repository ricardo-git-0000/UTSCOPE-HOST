// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#include <math.h>
#include <limits>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"
#include "utils.h"
#include "ut_calc.h"
#include "ut_reg.h"
#include "ut_range.h"
#include "hwdsc_reg_gb.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "ut_error_code.h"
#include "log.h"
#if !defined(_MSC_VER)
   #include "usc.h"
#endif
#include "ut_get.h"
#include "CFG_HW.h"
#include "ut_alog.h"
#include "buffer_data.h"

using namespace std;

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CalPulseAmplitude(int data, unsigned char* n_pulses)
{
    int result;

    switch (data)
    {
    case 0: result = 20; if (n_pulses != NULL) *n_pulses = 4; break;
    case 1: result = 30; if (n_pulses != NULL) *n_pulses = 36; break;
    case 2: result = 50; if (n_pulses != NULL) *n_pulses = 63; break;
    case 3: result = 75; if (n_pulses != NULL) *n_pulses = 76; break;
    case 4: result = 100; if (n_pulses != NULL) *n_pulses = 84; break;
    case 5: result = 125; if (n_pulses != NULL) *n_pulses = 88; break;
    case 6: result = 150; if (n_pulses != NULL) *n_pulses = 90; break;
    case 7: result = 200; if (n_pulses != NULL) *n_pulses = 93; break;
    case 8: result = 300; if (n_pulses != NULL) *n_pulses = 97; break;
    case 9:
    default: result = 400; if (n_pulses != NULL) *n_pulses = 99; break;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CalPulseAmplitudeCode(int data)
{
    int result;

    if (data >= 400) result = 9;
    else if (data >= 300) result = 8;
    else if (data >= 200) result = 7;
    else if (data >= 150) result = 6;
    else if (data >= 125) result = 5;
    else if (data >= 100) result = 4;
    else if (data >= 75) result = 3;
    else if (data >= 50) result = 2;
    else if (data >= 30) result = 1;
    else result = 0;
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_SampleTime (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) 
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SampleTime();

//int n_samples;
//float acq_time;
//
//   if ((n_samples = UT_GetAScanDataNumber(ch)) < 0) return (float)RLOG(n_samples);
//   if ((acq_time = UT_GetAcqTime(ch)) < 0) return RLOG(acq_time);
//   return acq_time / (float)n_samples;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_SampleDistance (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SampleDistance();
   //return UT_TimeToDistance(UT_SampleTime(ch), ch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_DistanceToTime (float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->DistanceToTime(data);
   
//   int pe_tx;
//float result = 0;
//
//   if (ch < 0) ch = gb_selected_virtual_channel;
//   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
//   if ((pe_tx = UT_GetVirtualChannelMode(ch)) < 0) return (float)RLOG(pe_tx);
//   if (pe_tx == 0) result = data * (float)2. / gb_virtual_channel[ch]->cfg_.material_velocity;
//   else result = data / gb_virtual_channel[ch]->cfg_.material_velocity;
//   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_TimeToDistance (float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->TimeToDistance(data);
   
//   int pe_tx;
//float result = 0;
//
//   if (data == 0) return 0;
//   if (ch < 0) ch = gb_selected_virtual_channel;
//   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
//   if ((pe_tx = UT_GetVirtualChannelMode(ch)) < 0) return (float)RLOG(pe_tx);
//   if (pe_tx == 0) result = data * gb_virtual_channel[ch]->cfg_.material_velocity / (float)2.;
//   else result = data * gb_virtual_channel[ch]->cfg_.material_velocity;
//   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DistanceToSamples_AScan (float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->DistanceToSamples_AScan(data);
   //return UT_TimeToSamples_AScan(UT_DistanceToTime(data, ch),ch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_TimeToSamples_AScan (float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->TimeToSamples_AScan(data);

   //int n_samples, reductor_factor;

   //if (data == 0) return 0;
   //reductor_factor = UT_GetReductionFactor(ch);
   //n_samples = Round32(data * UT_GetSamplingFrequency(ch));
   //if (reductor_factor > 1) // Con el reductor siempre es núemro para de muestras
   //   n_samples = RoundSup((float)n_samples / (reductor_factor + (float)1.)) * 2;
   //return n_samples;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_SamplesToTime_AScan (int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SamplesToTime_AScan(data);
   
//   int n_samples, reductor_factor;
//float sampling_frequency;
//
//   if (data == 0) return 0;
//   reductor_factor = UT_GetReductionFactor(ch);
//   sampling_frequency = UT_GetSamplingFrequency(ch);
//   if (reductor_factor > 1) // Con el reductor siempre es núemro para de muestras
//      n_samples = Round32((float)data * ((float)reductor_factor + (float)1) / (float)2);
//   else n_samples = data;
//   return n_samples / sampling_frequency;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_SamplesToDistance_AScan (int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SamplesToDistance_AScan(data);
   //return UT_TimeToDistance(UT_SamplesToTime_AScan(data, ch), ch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DistanceToSamples_HWGate (float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->DistanceToSamples_HWGate(data);
   //return UT_TimeToSamples_HWGate(UT_DistanceToTime(data, ch),ch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_TimeToSamples_HWGate (float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->TimeToSamples_HWGate(data);
   
   //int n_samples;

   //if (data == 0) return 0;
   //n_samples = Round32(data * UT_GetSamplingFrequency(ch));
   //return n_samples;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_SamplesToTime_HWGate (int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SamplesToTime_HWGate(data);
   
//   float acq_time, result = 0;
//int n_samples;
//
//   if ((n_samples = UT_GetAScanDataNumber(ch)) > 0)
//   {
//      if ((acq_time = UT_GetAcqTime(ch)) > 0)
//         result = data * acq_time / n_samples;
//   }
//   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_SamplesToDistance_HWGate (int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SamplesToDistance_HWGate(data);
   //return UT_TimeToDistance(UT_SamplesToTime_HWGate(data, ch), ch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int UT_PeakPositionToSample (short int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->PeakPositionToSample(data);
   
//   int reductor_factor;
//short int result = data;
//
//   reductor_factor = UT_GetReductionFactor(ch);
//   if (reductor_factor > 1) // Con el reductor siempre es núemro para de muestras
//      result = RoundSup((float)data / (float)(reductor_factor + (float)1.)) * 2;
//   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_AutoSamplingFrequency (float probe_frequency)
{
float f = probe_frequency * (float)10.;
int result;
int decimation_factor_min = UT_RangeMinDecimationFactor();
int decimation_factor_max = UT_RangeMaxDecimationFactor();
float max_sampling_freq = UT_RangeMaxSamplingFrequency();

   if (probe_frequency <= 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   result = Round32(max_sampling_freq / f);
   if (result > decimation_factor_max) result = decimation_factor_max;
   if (result < decimation_factor_min) result = decimation_factor_min;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_AutoRFFilter (   float probe_frequency,
                        float *low_frequency,
                        float *high_frequency,
                        float bw)
{
float half_bw = probe_frequency * bw / 200;
float min_frequency = UT_RangeMinRFFilter();
float max_frequency = UT_RangeMaxRFFilter();

   if (probe_frequency <= 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (low_frequency == NULL) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (high_frequency == NULL) return ELOG(charEUT_RANGE,EUT_RANGE);

   *low_frequency = probe_frequency - half_bw / 2;
   *high_frequency = probe_frequency + half_bw;
   if (*low_frequency < min_frequency) *low_frequency = min_frequency;
   if (*low_frequency > max_frequency) *low_frequency = max_frequency;
   if (*high_frequency < min_frequency) *high_frequency = min_frequency;
   if (*high_frequency > max_frequency) *high_frequency = max_frequency;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CalRangeAcqMin (float vel, int ch)
{
//if (sfreq>40.) sfreq = 40.;
//int d = FCLK / sfreq;
float tmin_nmu = UT_RangeMinAcqTime(ch);// (MIN_rgACQ_CTRL_SCAN_LENGTH*d) / FCLK; //Min nmu que se puede obtener tras el diezmado
float result;

   result = (float)vel * tmin_nmu / (float)1000.;
	if (result < 1) result = 1;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_ADDataToValue (int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->ADDataToValue(data);
   
//float result = 0;
//int acq_mode;
//int range_max_signal = UT_RangeMaxHWSignalAmplitude(ch);
//int range_min_signal = UT_RangeMinHWSignalAmplitude(ch);
//short int rf_data;
//
//   if (UT_GetLogarithmicRepresentation(ch) || UT_ALOG_GetEnabled(ch) == 1)
//      result = data / (float)10.;
//   else
//   {
//      if ((acq_mode = UT_GetAcqMode(ch)) < 0) return (float)RLOG(acq_mode);
//
//      switch (acq_mode)
//      {
//      // Modo RF
//      case 0:
//         rf_data = (short int)data;
//         if (data > 0)
//         {
//            if (range_max_signal != 0)
//               result = (float)rf_data * (float)50. / (float)range_max_signal;
//         }
//         else
//         {
//            if (range_max_signal != 0)
//               result = (float)rf_data * (float)-50. / (float)range_min_signal;
//         }
//         break;
//      // Modo VIDEO
//   //   case 1:
//   //      if (range_max_signal > 0)
//   //         result = (float)((unsigned short)data) * (float)100. / (float)range_max_signal;
//   //      break;
//      // Modo FW, +HW, -HW
//   //   default:
//   //      if (range_max_signal > 0)
//   //         result = (float)((unsigned short)data) * (float)200. / (float)range_max_signal;
//   //      break;
//      default:
//         if (range_max_signal != 0)
//            result = (float)((unsigned short)data) * (float)100. / (float)range_max_signal;
//         break;
//      }
//   }
//	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ValueToADData (float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->ValueToADData(data);

//int result, acq_mode;
//int max_range = UT_RangeMaxHWSignalAmplitude(ch);
//
//   if (UT_GetLogarithmicRepresentation(ch) || UT_ALOG_GetEnabled(ch) == 1)
//      result = Round32(data * (float)10.);
//   else
//   {
//      if ((acq_mode = UT_GetAcqMode(ch)) < 0) return RLOG(acq_mode);
//
//      switch (acq_mode)
//      {
//      // Modo RF
//      case 0: result = Round32(data * max_range / (float)50.); break;
//   //   // Modo VIDE0
//   //   case 1: result = Round32(data * max_range / (float)100.); break;
//      // Modo FW, +HW, -HW
//   //	default: result = Round32(data * max_range / (float)200.); break;
//      default: result = Round32(data * max_range / (float)100.); break;
//      }
//   }
//	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LogDynamicRangeToADData_HWGate (float data, int *ad_data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->LogDynamicRangeToADData_HWGate(data, ad_data);

//int min_range = UT_RangeMinSignalAmplitude_HWGate(ch);
//
//   if (ad_data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
//   switch(gb_hw_gate_data_format)
//   {
//   case ACQ_DATA_FORMAT_db_int8: *ad_data = Round32(data) * 10; break;
//   case ACQ_DATA_FORMAT_db_uint8: *ad_data = Round32(data * (float)-1.) * 10; break;
//   default: *ad_data = Round32(data * (float)10.); break;
//   }
//
//   //if ((result = UT_GetLogDynamicRange(&dynamic_range, ch)) < 0)
//   //   return RLOG(result);
//   //if (dynamic_range != 0)
//   //   *ad_data = Round32(data * min_range / dynamic_range);
//	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LogDynamicRangeToPercentage (float data, float *percent_data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->LogDynamicRangeToPercentage(data, percent_data);
 //  if (percent_data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
 //  *percent_data = pow((float)10., (float)data / (float)20.) * (float)100.;
	//return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_PercentageToLogDynamicRange (float data, float *db_data, int ch)
{
int result;
float dynamic_range;

   if (db_data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
   if ((result = UT_GetLogDynamicRange(&dynamic_range, ch)) < 0)
      return RLOG(result);
   if (data < 1) data = 1;// *db_data = dynamic_range;
   *db_data = (float)20. * (float)log10((float)data / (float)100.);
   if (*db_data > 0) *db_data = 0;
   if (*db_data < dynamic_range) *db_data = dynamic_range;
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int UT_CalPulseAmplitude (int data)
//{
//      return UT_CalPulseAmplitude(data);
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetRectifiedWave (short int *in_data, short int *out_data, unsigned int n_data, int ch)
{
int acq_mode;
unsigned int i;

   if ((acq_mode = UT_GetAcqMode(ch)) < 0)
      return RLOG(acq_mode);

   if (acq_mode < 2) return EUT_NONE;
   if (in_data == NULL) return EUT_NONE;
   if (out_data != NULL)
   {
      for (i=0; i<n_data; i++)
      {
         switch (acq_mode)
         {
         // FW
         case 2: out_data[i] = abs((int)in_data[i]); break;
         // +HW
         case 3:
            if (in_data[i] < 0) out_data[i] = 0;
            else out_data[i] = in_data[i];
            break;
         // -HW
         case 4:
            if (in_data[i] > 0) out_data[i] = 0;
            else out_data[i] = abs(in_data[i]);
            break;
         }
      }
   }
   else
   {
      for (i=0; i<n_data; i++)
      {
         switch (acq_mode)
         {
         // FW
         case 2: in_data[i] = abs((int)in_data[i]); break;
         // +HW
         case 3: if (in_data[i] < 0) in_data[i] = 0; break;
         // -HW
         case 4:
            if (in_data[i] > 0) in_data[i] = 0;
            else in_data[i] = abs(in_data[i]);
            break;
         }
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DistanceToTriggerLine(float distance)
{
    if (gb_encoder_trigger < 0 || gb_encoder_scan_resolution.size() <= gb_encoder_trigger)
        return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

    if (gb_encoder_scan_resolution[gb_encoder_trigger] <= 0)
    {
        ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        gb_encoder_scan_resolution[gb_encoder_trigger] = 1;
    }
    return Round32(distance / gb_encoder_scan_resolution[gb_encoder_trigger]);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DistanceToAuxiliaryLine(float distance)
{
    if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED, EUT_HW_NO_OPENED);

    if (gb_encoder_index_auxiliar == 0)
    {
        if (gb_encoder_auxiliar < 0 ||
            gb_encoder_scan_resolution.size() <= gb_encoder_auxiliar)
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

        if (gb_encoder_scan_resolution[gb_encoder_auxiliar] <= 0)
        {
            ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            gb_encoder_scan_resolution[gb_encoder_auxiliar] = 1;
        }

        if (gb_auxiliar_scan_enabled)
            return Round32(distance / gb_encoder_scan_resolution[gb_encoder_auxiliar]);
        else return 0;
    }
    else
    {
        if (gb_encoder_index_auxiliar < 0 ||
            gb_encoder_index_scan_resolution.size() <= gb_encoder_index_auxiliar)
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

        if (gb_encoder_index_scan_resolution[gb_encoder_index_auxiliar] <= 0)
        {
            ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            gb_encoder_index_scan_resolution[gb_encoder_index_auxiliar] = 1;
        }

        if (gb_auxiliar_scan_enabled)
            return Round32(distance / gb_encoder_index_scan_resolution[gb_encoder_index_auxiliar]);
        else return 0;
    }
}