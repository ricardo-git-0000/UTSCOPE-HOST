/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
   ====================================================================== */

#include <math.h>

/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */

#include "ut_range.h"
#include "ut_reg.h"
#if !defined(_MSC_VER)
   #include "usc.h"
   #include "uscreg.h"
   #include "usccalc.h"
   #include "hwreg_v1.h"
#endif
#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_range.h"
#include "hwdsc_reg.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "log.h"
#include "ut_error_code.h"
#include "hwdsc_config.h"
#include "hwdsc.h"
#include "cfg_hw.h"
#include "ut_calc.h"
#include "ut_alog.h"
#include "buffer_data.h"

/* ______________________________________________________________________
   ------ F U N C I O N E S   N O   E X P O R T A D A S -----------------
   ====================================================================== */

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */
// -----------------------------------------------------------------------------
/**
 Devuelve el valor máximo del factor de reducción que se puede
 configurar con la función \c UT_SetReductionFactor()
                     
 @return Valor máximo del factor de reducción.
*/
// -----------------------------------------------------------------------------
int UT_RangeMaxReductionFactor (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MAX_FACTOR_R;
#endif
   }
   else return MAX_rgMISC_CHANNEL_RED_FACTOR;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor mínimo del factor de reducción que se puede
 configurar con la función \c UT_SetReductionFactor()
                     
 @return Valor mínimo del factor de reducción.
*/
// -----------------------------------------------------------------------------
int UT_RangeMinReductionFactor (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return gb_min_reductor_factor;
#endif
   }
   else return MIN_rgMISC_CHANNEL_RED_FACTOR;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMaxGain (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MAX_GAIN;
#endif
   }
   else return DSC_MAX_GAIN;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMinGain (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MIN_GAIN;
#endif
   }
   else return DSC_MIN_GAIN;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeTGCMaxGain (void) {return MAX_TGC_GAIN;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeTGCMinGain (void) {return MIN_TGC_GAIN;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RangeMaxTGCSize (void) {return SIZE_MEM_GAN;}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor máximo de la frecuencia de repetición de pulsos que se puede
 configurar con la función \c UT_SetPRF()
                     
 @return (KHz) Valor máximo de la frecuencia PRF.
*/
// -----------------------------------------------------------------------------
float UT_RangeMaxPRF (void)// {return UT_MAX_PRF;}
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MAX_PRF / (float)1000.;
#endif
   }
   else return DSC_MAX_PRF;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor mínimo de la frecuencia de repetición de pulsos que se puede
 configurar con la función \c UT_SetPRF()
                     
 @return (KHz) Valor mínimo de la frecuencia PRF.
*/
// -----------------------------------------------------------------------------
float UT_RangeMinPRF (void)// {return UT_MIN_PRF;}
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MIN_PRF / (float)1000.;
#endif
   }   
   else return (float)DSC_MIN_PRF;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor máximo de la frecuencia de corte del filtro que se puede
 configurar con la función \c UT_SetRFFilter()

 @return (MHz) Valor máximo de la frecuencia de corte del filtro.
*/
// -----------------------------------------------------------------------------
float UT_RangeMaxRFFilter (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return (float)USC_RangeMaxRFFilterFrequency() / (float)1000.;
#endif
   }   
   else return DSC_RangeMaxRFFilter();
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor mínimo de la frecuencia de corte del filtro que se puede
 configurar con la función \c UT_SetRFFilter()

 @return (MHz) Valor mínimo de la frecuencia de corte del filtro.
*/
// -----------------------------------------------------------------------------
float UT_RangeMinRFFilter (void)
{
	if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return (float)USC_MIN_RF_FREC / (float)1000.;
#endif
   }   
   else return DSC_RangeMinRFFilter();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMaxAcqDelayDistance (int ch)
{
int pe_tx;
float result = 0;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);

   if ((pe_tx = UT_GetVirtualChannelMode(ch)) < 0) return (float)RLOG(pe_tx);
   result = UT_RangeMaxAcqDelayTime() * gb_virtual_channel[ch]->cfg_.material_velocity;
   if (pe_tx == 0) result /= (float)2.;
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor máximo del tiempo de retardo de la adquisición que se puede
 configurar con la función \c UT_SetAcqDelay()

 @return (µs) Valor máximo del tiempo de retardo de adquisición.
*/
// -----------------------------------------------------------------------------
float UT_RangeMaxAcqDelayTime (void)
{
	if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMaxDelay();
#endif
   }
   else return (float)MAX_rgACQ_DELAY_ACQ_DELAY * (float)DSC_PRESCALER_ACQ_DELAY / (float)1000.;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMinAcqDelayDistance (int ch)
{
int pe_tx;
float result = 0;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);

   if ((pe_tx = UT_GetVirtualChannelMode(ch)) < 0) return (float)RLOG(pe_tx);
   result = UT_RangeMinAcqDelayTime() * gb_virtual_channel[ch]->cfg_.material_velocity;
   if (pe_tx == 0) result /= (float)2.;
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor mínimo del tiempo de retardo de la adquisición que se puede
 configurar con la función \c UT_SetAcqDelay()

 @return (µs) Valor mínimo del tiempo de retardo de adquisición.
*/
// -----------------------------------------------------------------------------
float UT_RangeMinAcqDelayTime (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMinDelay();
#endif
   }
   else return MIN_rgACQ_DELAY_ACQ_DELAY * DSC_PRESCALER_ACQ_DELAY / (float)1000.;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMaxAcqDistance (int ch)
{
int pe_tx;
float result = 0;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);

   if ((pe_tx = UT_GetVirtualChannelMode(ch)) < 0) return (float)RLOG(pe_tx);
   if (pe_tx == 0) result = UT_RangeMaxAcqTime(ch) * gb_virtual_channel[ch]->cfg_.material_velocity / (float)2.;
   else result = UT_RangeMaxAcqTime(ch) * gb_virtual_channel[ch]->cfg_.material_velocity;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMinAcqDistance (int ch)
{
int pe_tx;
float result = 0;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);

   if ((pe_tx = UT_GetVirtualChannelMode(ch)) < 0) return (float)RLOG(pe_tx);
   if (pe_tx == 0) result = UT_RangeMinAcqTime(ch) * gb_virtual_channel[ch]->cfg_.material_velocity / (float)2.;
   else result = UT_RangeMinAcqTime(ch) * gb_virtual_channel[ch]->cfg_.material_velocity;
   return result;
//	return UT_RangeMinAcqTime(ch) * gb_virtual_channel[ch]->cfg_.material_velocity;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMaxAcqTime (int ch)
{
   float result = 0;
   int processing_type;
   float sampling_frequency;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMaxAcqTime();
#endif
   }
   else //return (float)MAX_rgACQ_CTRL_SCAN_LENGTH  / UT_GetSamplingFrequency(ch);
   {
      if ((processing_type = DSC_GetProcessingType(ch)) < 0) return (float)RLOG(processing_type);
      if ((sampling_frequency = DSC_GetSamplingFrequency(ch)) < 0) return (float)RLOG((int)sampling_frequency);
      if ((result = UT_GetMaxAcqTime(gb_virtual_channel[ch]->cfg_.acq_mode, sampling_frequency, processing_type, NULL)) < 0) return (float)RLOG((float)result);
      return result;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetMaxAcqTime(int acq_mode, float sampling_frequency, int processing_type, int *code_limit)
{
   int max_samples = 0;

   if (code_limit != NULL) *code_limit = 0;
   if (sampling_frequency <= 0) return (float)ELOG(charEUT_RANGE, EUT_RANGE);
   if (acq_mode == 1)
   {
      max_samples = UT_MAX_SAMPLES_VID_AVR_EMI;
      if (code_limit != NULL) *code_limit = UT_MAX_SAMPLES_CODE_LIMIT_VID;
   }
   else
   {
      if (processing_type > 0)
      {
         max_samples = UT_MAX_SAMPLES_VID_AVR_EMI;
         if (code_limit != NULL)
            *code_limit = processing_type == 1 ? UT_MAX_SAMPLES_CODE_LIMIT_AVR : UT_MAX_SAMPLES_CODE_LIMIT_EMI;
      }
      else
      {
         if (sampling_frequency > 25)
         {
            max_samples = UT_MAX_SAMPLES_SF_UP_25_MHZ;
            if (code_limit != NULL) *code_limit = UT_MAX_SAMPLES_CODE_LIMIT_SF;
         }
         else max_samples = UT_MAX_SAMPLES_SF_DOWN_25_MHZ;
      }
   }
   return (float)max_samples / sampling_frequency;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetMaxAcqDistance(int ch, int acq_mode, float sampling_frequency, int processing_type, int *code_limit)
{
   int pe_tx;
   float acq_time, result = 0;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size() || gb_virtual_channel[ch] == NULL) return (float)ELOG(charEUT_CH, EUT_CH);

   if ((pe_tx = UT_GetVirtualChannelMode(ch)) < 0) return (float)RLOG(pe_tx);
   if ((acq_time = UT_GetMaxAcqTime(acq_mode, sampling_frequency, processing_type, code_limit)) < 0) return RLOG((float)result);

   if (pe_tx == 0) result = acq_time * gb_virtual_channel[ch]->cfg_.material_velocity / (float)2.;
   else result = acq_time * gb_virtual_channel[ch]->cfg_.material_velocity;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CheckAcqTime(int ch, int* code_limit, float *max_acq_time)
{
   int result = 0, processing_type;
   float acq_time, sampling_frequency;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMaxAcqTime();
#endif
   }
   else //return (float)MAX_rgACQ_CTRL_SCAN_LENGTH  / UT_GetSamplingFrequency(ch);
   {
      if ((processing_type = DSC_GetProcessingType(ch)) < 0) return RLOG(processing_type);
      if ((sampling_frequency = DSC_GetSamplingFrequency(ch)) < 0) return RLOG((int)sampling_frequency);
      if ((acq_time = UT_GetMaxAcqTime(gb_virtual_channel[ch]->cfg_.acq_mode, sampling_frequency, processing_type, code_limit)) < 0) 
         return RLOG((int)acq_time);
      result = (acq_time < gb_virtual_channel[ch]->acq_time) ? 0 : 1;
      if (max_acq_time != NULL) *max_acq_time = acq_time;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CheckAcqTime_Video(int ch, int* code_limit, float* max_acq_time)
{
   int result = 0, processing_type;
   float acq_time, sampling_frequency;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMaxAcqTime();
#endif
   }
   else //return (float)MAX_rgACQ_CTRL_SCAN_LENGTH  / UT_GetSamplingFrequency(ch);
   {
      if ((processing_type = DSC_GetProcessingType(ch)) < 0) return RLOG(processing_type);
      if ((sampling_frequency = DSC_GetSamplingFrequency(ch)) < 0) return RLOG((int)sampling_frequency);
      if ((acq_time = UT_GetMaxAcqTime(1, sampling_frequency, processing_type, code_limit)) < 0) return RLOG((int)acq_time);
      result = (acq_time < gb_virtual_channel[ch]->acq_time) ? 0 : 1;
      if (max_acq_time != NULL) *max_acq_time = acq_time;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CheckAcqDistance_Video(int ch, int* code_limit, float* max_acq_distance)
{
   int result = 0, processing_type;
   float acq_distance, sampling_frequency;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMaxAcqTime();
#endif
   }
   else //return (float)MAX_rgACQ_CTRL_SCAN_LENGTH  / UT_GetSamplingFrequency(ch);
   {
      if ((processing_type = DSC_GetProcessingType(ch)) < 0) return RLOG(processing_type);
      if ((sampling_frequency = DSC_GetSamplingFrequency(ch)) < 0) return RLOG((int)sampling_frequency);
      if ((acq_distance = UT_GetMaxAcqDistance(ch, 1, sampling_frequency, processing_type, code_limit)) < 0) return RLOG((int)acq_distance);
      result = (acq_distance < gb_virtual_channel[ch]->acq_distance) ? 0 : 1;
      if (max_acq_distance != NULL) *max_acq_distance = acq_distance;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CheckTransducerFrequency(int id_vch, float transducer_frequency, float* auto_sampling_frequency)
{
   int result = 0, processing_type;
   float acq_time, sampling_frequency;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if ((sampling_frequency = DSC_GetSamplingFrequency(id_vch)) < 0) return RLOG((int)sampling_frequency);

   if (gb_auto_sampling_frequency || gb_virtual_channel[id_vch]->auto_sampling_frequency)
   {
      if ((result = UT_AutoSamplingFrequency(transducer_frequency)) < 0)
         return RLOG(result);
      sampling_frequency = 100 / (float)result;

      if ((processing_type = DSC_GetProcessingType(id_vch)) < 0) return RLOG(processing_type);
      if ((acq_time = UT_GetMaxAcqTime(gb_virtual_channel[id_vch]->cfg_.acq_mode, sampling_frequency, processing_type, NULL)) < 0) 
         return RLOG((int)acq_time);
      result = (acq_time < gb_virtual_channel[id_vch]->acq_time) ? 0 : 1;
   }
   else result = 1;
   if (auto_sampling_frequency != NULL) *auto_sampling_frequency = sampling_frequency;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CheckSamplingFrequency(int id_vch, float sampling_frequency, float* max_acq_time, float *max_acq_distance)
{
   int result = 0, processing_type;
   float acq_time;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);

   if ((processing_type = DSC_GetProcessingType(id_vch)) < 0) return RLOG(processing_type);
   if ((acq_time = UT_GetMaxAcqTime(gb_virtual_channel[id_vch]->cfg_.acq_mode, sampling_frequency, processing_type, NULL)) < 0)
      return RLOG((int)acq_time);
   result = (acq_time < gb_virtual_channel[id_vch]->acq_time) ? 0 : 1;
   if (max_acq_time != NULL) *max_acq_time = acq_time;
   if (max_acq_distance != NULL) *max_acq_distance = gb_virtual_channel[id_vch]->TimeToDistance(acq_time);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CheckDownSamplingFactor(int id_vch, int down_sampling_factor, float* max_acq_time, float* max_acq_distance)
{
   int result = 0, processing_type;
   float acq_time;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);

   if ((processing_type = DSC_GetProcessingType(id_vch)) < 0) return RLOG(processing_type);
   if ((acq_time = UT_GetMaxAcqTime(gb_virtual_channel[id_vch]->cfg_.acq_mode, (float)100 / (float)down_sampling_factor, processing_type, NULL)) < 0)
      return RLOG((int)acq_time);
   result = (acq_time < gb_virtual_channel[id_vch]->acq_time) ? 0 : 1;
   if (max_acq_time != NULL) *max_acq_time = acq_time;
   if (max_acq_distance != NULL) *max_acq_distance = gb_virtual_channel[id_vch]->TimeToDistance(acq_time);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CheckAcqModeVIDEO(int id_vch, float* max_acq_time, float* max_acq_distance)
{
   int result = 0, processing_type;
   float acq_time, sampling_frequency;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);

   if ((sampling_frequency = DSC_GetSamplingFrequency(id_vch)) < 0) return RLOG((int)sampling_frequency);
   if ((processing_type = DSC_GetProcessingType(id_vch)) < 0) return RLOG(processing_type);
   if ((acq_time = UT_GetMaxAcqTime(1, sampling_frequency, processing_type, NULL)) < 0)
      return RLOG((int)acq_time);
   result = (acq_time < gb_virtual_channel[id_vch]->acq_time) ? 0 : 1;
   if (max_acq_time != NULL) *max_acq_time = acq_time;
   if (max_acq_distance != NULL) *max_acq_distance = gb_virtual_channel[id_vch]->TimeToDistance(acq_time);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMinAcqTime (int ch)
{
   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size() || gb_virtual_channel[ch] == NULL) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMinAcqTime();
#endif
   }
   else return MIN_rgACQ_CTRL_SCAN_LENGTH  / UT_GetSamplingFrequency(ch);
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor máximo de la velocidad de propagación del sonido, que es posible 
 configurar con la función \c UT_SetMaterialVelocity()
                     
 @return (m/s) Valor máximo de la velocidad de propagación del sonido.
*/
// -----------------------------------------------------------------------------
float UT_RangeMaxVelocity (void) {return UT_MAX_VELOCITY;}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor mínimo de la velocidad de propagación del sonido, que es posible 
 configurar con la función \c UT_SetMaterialVelocity()
                     
 @return (m/s) Valor mínimo de la velocidad de propagación del sonido.
*/
// -----------------------------------------------------------------------------
float UT_RangeMinVelocity (void) {return UT_MIN_VELOCITY;}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor máximo de la frecuencia del transductor que es posible 
 configurar con la función \c UT_SetProbeFrequency()
                     
 @return (MHz) Valor máximo de la frecuencia del transductor.
*/
// -----------------------------------------------------------------------------
float UT_RangeMaxTransducerFrequency (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return (float)USC_RangeMaxTransducerFrequency() / (float)1000.;
#endif
   }
   else return (float)1000 / (2 *(float)UT_RangeMinPulseWidth()); //UT_MAX_TRANSDUCER_FREQ;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor mínimo de la frecuencia del transductor que es posible
 configurar con la función \c UT_SetProbeFrequency()

 @return (MHz) Valor mínimo de la frecuencia del transductor.
*/
// -----------------------------------------------------------------------------
float UT_RangeMinTransducerFrequency (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return (float)USC_RangeMinTransducerFrequency() / (float)1000.;
#endif
   }
   else return (float)1000 / (2 * (float)UT_RangeMaxPulseWidth()); (float)UT_MIN_TRANSDUCER_FREQ;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor mínimo del ángulo de incidencia del transductor que es posible 
 configurar con la función \c UT_SetProbeAngle()
                     
 @return (º) Valor mínimo del ángulo de incidencia del transductor.
*/
// -----------------------------------------------------------------------------
float UT_RangeMaxTransducerAngle (void) {return UT_MAX_TRANSDUCER_ANGLE;}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor máximo del ángulo de incidencia del transductor que es posible 
 configurar con la función \c UT_SetProbeAngle()
                     
 @return (º) Valor máximo del ángulo de incidencia del transductor.
*/
// -----------------------------------------------------------------------------
float UT_RangeMinTransducerAngle (void) {return UT_MIN_TRANSDUCER_ANGLE;}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor máximo del número de promediados que se puede configurar con la función 
 configurar con la función \c UT_SetProcessingType()
                     
 @return (result) Valor máximo del número de promediados.
         - Equipo Ethernet DifraScope:
           Nº señales promediado = 2^(result + 1)
         - Equipo USB UltraScope:
           Nº señales promediado = result
*/
// -----------------------------------------------------------------------------
int UT_RangeMaxAverageNumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return log(USC_MAX_NAVR) / (float)log(2) - 1; //USC_MAX_NAVR
#endif
   }
   else return MAX_rgMULTITRACE_N_MEAN;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor mínimo del número de promediados que se puede configurar con la función 
 configurar con la función \c UT_SetProcessingType()
                     
 @return (result) Valor mínimo del número de promediados.
         - Equipo Ethernet DifraScope:
           Nº señales promediado = 2^(result + 1)
         - Equipo USB UltraScope:
           Nº señales promediado = result
*/
// -----------------------------------------------------------------------------
int UT_RangeMinAverageNumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return log(USC_MIN_NAVR) / (float)log(2) - 1;//USC_MIN_NAVR
#endif
   }
   return MIN_rgMULTITRACE_N_MEAN;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo número de señales que se puede utilizar para realizar el filtrado EMI.
 Este valor se configura con la función \c UT_SetProcessingType()
                     
 @return (result) Número mínimo de señales para realizar el filtrado EMI.
         - Equipo Ethernet DifraScope:
           Nº señales EMI = result + 2
         - Equipo USB UltraScope:
           Nº señales EMI = result 
*/
// -----------------------------------------------------------------------------
int UT_RangeMaxEMINumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MAX_NEMI;
#endif
   }
   return MAX_rgMULTITRACE_N_EMI;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo número de señales que se puede utilizar para realizar el filtrado EMI.
 Este valor se configura con la función \c UT_SetProcessingType()
                     
 @return (result) Número mínimo de señales para realizar el filtrado EMI.
         - Equipo Ethernet DifraScope:
           Nº señales EMI = result + 2
         - Equipo USB UltraScope:
           Nº señales EMI = result
*/
// -----------------------------------------------------------------------------
int UT_RangeMinEMINumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MIN_NEMI;
#endif
   }
   return MIN_rgMULTITRACE_N_EMI;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el máximo valor del factor de diezmado con el que se configura la frecuencia 
 de muestreo en la función \c UT_SetSamplingFrequency().
                     
 @return Máximo valor del factor de diezmado.
*/
// -----------------------------------------------------------------------------
int UT_RangeMaxDecimationFactor (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MAX_SRATE;
#endif
   }
   else return DSC_RangeMaxDecimationFactor();
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor del factor de diezmado con el que se configura la frecuencia
 de muestreo en la función \c UT_SetSamplingFrequency().

 @return Mínimo valor del factor de diezmado.
*/
// -----------------------------------------------------------------------------
int UT_RangeMinDecimationFactor (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MIN_SRATE;
#endif
   }
   else return DSC_RangeMinDecimationFactor();//MIN_rgACQ_CTRL_DECIMATE_FACTOR+1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RangeUSCMinDecimationFactor (void)
{
#if defined(_MSC_VER)
   return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
   return gb_min_srate;
#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMaxClockFrequency (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMaxSamplingFrequency();
#endif
   }
   else return (float)DSC_FCLK;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMaxSamplingFrequency (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMaxSamplingFrequency();
#endif
   }
   else return DSC_RangeMaxSamplingFrequency(); //DSC_FCLK;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMinSamplingFrequency (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMaxSamplingFrequency() / (float)HW_MAX_WTS_D;
#endif
   }
   else return DSC_RangeMinSamplingFrequency();//DSC_FCLK / MAX_rgACQ_CTRL_DECIMATE_FACTOR;
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
float UT_RangeMaxGateDistance (int ch)
{
   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
	return DSC_MAX_SAMPLES_GATE * gb_virtual_channel[ch]->cfg_.material_velocity / UT_GetSamplingFrequency(ch);
}
float UT_RangeMinGateDistance (int ch)
{
   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
	return DSC_MIN_SAMPLES_GATE * gb_virtual_channel[ch]->cfg_.material_velocity / UT_GetSamplingFrequency(ch);
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
float UT_RangeMaxGateTime (int ch)
{
   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
	return DSC_MAX_SAMPLES_GATE / UT_GetSamplingFrequency(ch);
}
float UT_RangeMinGateTime (int ch)
{
   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
	return DSC_MIN_SAMPLES_GATE / UT_GetSamplingFrequency(ch);
}
// -----------------------------------------------------------------------------
/**
 Devuelve el máximo ancho de puslso que es posible configurar con la función \c UT_SetPulseWidth().
                     
 @return (ns) Máximo ancho del pulso de excitación.
*/
// -----------------------------------------------------------------------------
float UT_RangeMaxPulseWidth (void)
{
//float result;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMaxWidthPulse();
#endif
   }
   else return DSC_RangeMaxPulseWidth();
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo ancho de puslso que es posible configurar con la función \c UT_SetPulseWidth().

 @return (ns) Mínimo ancho del pulso de excitación.
*/
// -----------------------------------------------------------------------------
float UT_RangeMinPulseWidth (void)
{
//float result;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_RangeMinWidthPulse();
#endif
   }
   else return DSC_RangeMinPulseWidth();
}
// -----------------------------------------------------------------------------
/**
 Devuelve el máximo número de pulsos que es posible configurar con la función \c UT_SetPulsesNumber().
                     
 @return Máximo número de pulsos.
*/
// -----------------------------------------------------------------------------
int UT_RangeMaxPulsesNumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MAX_NPULSES;
#endif
   }
   else return MAX_rgPULSER_TRAIN_LENGTH;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo número de pulsos que es posible configurar con la función \c UT_SetPulsesNumber().
                     
 @return Mínimo número de pulsos.
*/
// -----------------------------------------------------------------------------
int UT_RangeMinPulsesNumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_MIN_NPULSES;
#endif
   }
   else return MIN_rgPULSER_TRAIN_LENGTH;
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
float UT_RangeMaxPulseAmplitude (void)
{
    float result;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_CalPulseAmplitude(USC_APUL_NMAX-1);
#endif
   }
   else
   {
       result = UT_CalPulseAmplitude(UT_MAX_HIGH_VOLTAGE);
       if (cfg_hw != NULL && result > cfg_hw->GetHighVoltageMaximumCode())
           result = cfg_hw->GetHighVoltageMaximumCode();
       return result;
   }
}
float UT_RangeMinPulseAmplitude (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return (float)0;
#endif
   }
   else return (float)UT_CalPulseAmplitude(UT_MIN_HIGH_VOLTAGE);
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int UT_RangeMaxPulseAmplitudeCode (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_APUL_NMAX - 1;
#endif
   }
   else return MAX_rgPULSER_PULSE_APMPLITUDE;
}
int UT_RangeMinPulseAmplitudeCode (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return 0;
#endif
   }
   else return MIN_rgPULSER_PULSE_APMPLITUDE;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el máximo valor posible de la señal.
                     
 @return Máximo valor de la señal.
*/
// -----------------------------------------------------------------------------
//int UT_RangeMaxSignalAmplitude (int ch)
//{
//   if (ch < 0) ch = gb_selected_virtual_channel;
//   if (  UT_GetLogarithmicRepresentation(ch) == 1 || UT_ALOG_GetEnabled(ch) == 1)
//      return 0;
//	return UT_RangeMaxHWSignalAmplitude(ch);
//}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
//int UT_RangeMinSignalAmplitude (int id_ch)
//{
//int result = EUT_NONE;//, acq_mode;
//float dynamic_range;
//
//   if (id_ch < 0) id_ch = gb_selected_virtual_channel;
//   if (  UT_GetLogarithmicRepresentation(id_ch) == 1 || UT_ALOG_GetEnabled(id_ch) == 1)
//   {
//      if ((result = UT_GetLogDynamicRange(&dynamic_range, id_ch)) < 0)
//         return RLOG(result);
//      return Round16(dynamic_range * (float)10.);
//   }
//   else return UT_RangeMinHWSignalAmplitude(id_ch);
//   return result;
//}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int UT_RangeMinSignalAmplitude_AScan (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->RangeMinSignalAmplitude_AScan();
   
//int result = EUT_NONE;//, acq_mode;
//float dynamic_range;
//
//   if (id_ch < 0) id_ch = gb_selected_virtual_channel;
//   if (  UT_GetLogarithmicRepresentation(id_ch) == 1 || UT_ALOG_GetEnabled(id_ch) == 1)
//   {
//      if ((result = UT_GetLogDynamicRange(&dynamic_range, id_ch)) < 0)
//         return RLOG(result);
//      switch(gb_ascan_data_format)
//      {
//      case ACQ_DATA_FORMAT_db_int8: result = Round32(dynamic_range); break;
//      case ACQ_DATA_FORMAT_db_uint8: result = 0; break;
//      default: result = Round32(dynamic_range * (float)10.); break;
//      }
//   }
//   else return UT_RangeMinHWSignalAmplitude(id_ch);
//   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int UT_RangeMaxSignalAmplitude_AScan (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->RangeMaxSignalAmplitude_AScan();

//int result = EUT_NONE;//, acq_mode;
//float dynamic_range;
//
//   if (id_ch < 0) id_ch = gb_selected_virtual_channel;
//   if (  UT_GetLogarithmicRepresentation(id_ch) == 1 || UT_ALOG_GetEnabled(id_ch) == 1)
//   {
//      if ((result = UT_GetLogDynamicRange(&dynamic_range, id_ch)) < 0)
//         return RLOG(result);
//      switch(gb_ascan_data_format)
//      {
//      case ACQ_DATA_FORMAT_db_int8: result = 0; break;
//      case ACQ_DATA_FORMAT_db_uint8: result = abs(Round32(dynamic_range)); break;
//      default: result = 0; break;
//      }
//   }
//   else return UT_RangeMaxHWSignalAmplitude(id_ch);
//   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int UT_RangeMinSignalAmplitude_HWGate (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->RangeMinSignalAmplitude_HWGate();

//int result = EUT_NONE;//, acq_mode;
//float dynamic_range;
//
//   if (id_ch < 0) id_ch = gb_selected_virtual_channel;
//   if (  UT_GetLogarithmicRepresentation(id_ch) == 1 || UT_ALOG_GetEnabled(id_ch) == 1)
//   {
//      if ((result = UT_GetLogDynamicRange(&dynamic_range, id_ch)) < 0)
//         return RLOG(result);
//      switch(gb_hw_gate_data_format)
//      {
//      case ACQ_DATA_FORMAT_db_int8: result = Round32(dynamic_range); break;
//      case ACQ_DATA_FORMAT_db_uint8: result = 0; break;
//      default: result = Round32(dynamic_range * (float)10.); break;
//      }
//   }
//   else result = UT_RangeMinHWSignalAmplitude(id_ch);
//   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int UT_RangeMaxSignalAmplitude_HWGate (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->RangeMaxSignalAmplitude_HWGate();
   
//int result = EUT_NONE;//, acq_mode;
//float dynamic_range;
//
//   if (id_ch < 0) id_ch = gb_selected_virtual_channel;
//   if (  UT_GetLogarithmicRepresentation(id_ch) == 1 || UT_ALOG_GetEnabled(id_ch) == 1)
//   {
//      if ((result = UT_GetLogDynamicRange(&dynamic_range, id_ch)) < 0)
//         return RLOG(result);
//      switch(gb_hw_gate_data_format)
//      {
//      case ACQ_DATA_FORMAT_db_int8: result = 0; break;
//      case ACQ_DATA_FORMAT_db_uint8: result = abs(Round32(dynamic_range)); break;
//      default: result = 0; break;
//      }
//   }
//   else return UT_RangeMaxHWSignalAmplitude(id_ch);
//   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el máximo valor posible de la señal.

 @return Máximo valor de la señal.
*/
// -----------------------------------------------------------------------------
int UT_RangeMaxHWSignalAmplitude (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->RangeMaxHWSignalAmplitude();
   
   
//int acq_mode, result;
//
//   if (ch < 0) ch = gb_selected_virtual_channel;
//   if (UT_ALOG_GetEnabled(ch) == 1)
//      result = 0;//gb_max_logarithmic_signal;
//	else
//   {
//      if ((acq_mode = UT_GetAcqMode(ch)) < 0)
//      {
//         RLOG(acq_mode);
//         acq_mode = 0;
//      }
//      switch (acq_mode)
//      {
//      // RF
//      case 0: result = gb_max_signed_signal; break;
//   //   // +HW
//   //   case 3: result = gb_max_signed_signal; break;
//      // VIDEO
//      case 1: result = gb_max_unsigned_signal; break;
//      // FW
//      case 2:
//      // +HW
//      case 3:
//      // -HW
//      case 4: result = gb_max_unsigned_signal; break;//gb_min_signed_signal * (-1); break;
//      }
//   }
//   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
int UT_RangeMinHWSignalAmplitude (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->RangeMinHWSignalAmplitude();
   
   //int result, acq_mode;

   //if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   //if (UT_ALOG_GetEnabled(id_vch) == 1)
   //{
   //   if (cfg_hw != NULL && id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   //      result = cfg_hw->ALOG_MindBSignal(gb_virtual_channel[id_vch]->rx);
   //}
   //else
   //{
   //   if ((acq_mode = UT_GetAcqMode(id_vch)) < 0)
   //   {
   //      RLOG(acq_mode);
   //      acq_mode = 0;
   //   }
   //   switch (acq_mode)
   //   {
   //   // RF
   //   case 0: result = gb_min_signed_signal; break;
   //   // VIDEO, FW, +HW, -HW
   //   default: result = 0; break;
   //   }
   //}
   //return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RangeMinFFTSignalAmplitude (void)
{
   return 0;//gb_min_signed_signal;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RangeMaxFFTSignalAmplitude (void)
{
   return gb_max_signed_signal;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMaxFFTFrequency (int ch)
{
   //if (ch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[ch] != NULL)
   //   return gb_buffer_scan_dsp[ch]->GetMaxFFTFrequency();
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_RangeMinFFTFrequency (int ch)
{
   //if (ch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[ch] != NULL)
   //   return gb_buffer_scan_dsp[ch]->GetMinFFTFrequency();
   return (float)0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RangeSignalAmplitude_AScan (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->RangeSignalAmplitude_AScan();
   
   //int result;

   //result = UT_RangeMaxSignalAmplitude_AScan(id_vch) - UT_RangeMinSignalAmplitude_AScan(id_vch);
   //if (result <= 0) result = 1;
   //return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RangeSignalAmplitude_HWGate (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->RangeSignalAmplitude_HWGate();
   
   //int result;

   //result = UT_RangeMaxSignalAmplitude_HWGate(id_vch) - UT_RangeMinSignalAmplitude_HWGate(id_vch);
   //if (result <= 0) result = 1;
   //return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el máximo valor posible de la señal.

 @return Máximo valor de la señal.
*/
// -----------------------------------------------------------------------------
float UT_RangeMaxSignalAmplitude_FSH (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return (float)ELOG(charEUT_RANGE, EUT_RANGE);
   return gb_virtual_channel[id_vch]->RangeMaxSignalAmplitude_FSH();

//int acq_mode;
//float result;
//
//   if (UT_GetLogarithmicRepresentation(id_vch) == 1 || UT_ALOG_GetEnabled(id_vch) == 1) result = 0.;
//   else
//   {
//      if ((acq_mode = UT_GetAcqMode(id_vch)) < 0) return (float)RLOG(acq_mode);
//      if (acq_mode == 0) result = (float)50.;
//      else return result = (float)100.;
//   }
//   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el mínimo valor posible de la señal.

 @return Mínimo valor de la señal.
*/
// -----------------------------------------------------------------------------
float UT_RangeMinSignalAmplitude_FSH (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return (float)ELOG(charEUT_RANGE, EUT_RANGE);
   return gb_virtual_channel[id_vch]->RangeMinSignalAmplitude_FSH();

//int acq_mode, error;
//float result;
//
//   if (UT_GetLogarithmicRepresentation(id_vch) == 1 || UT_ALOG_GetEnabled(id_vch) == 1)
//   {
//      if ((error = UT_GetLogDynamicRange(&result, id_vch)) < 0)
//         return RLOG(error);
//      switch (gb_ascan_data_format)
//      {
//      case ACQ_DATA_FORMAT_db_int8: result = Round32(result); break;
//      case ACQ_DATA_FORMAT_db_uint8: result = abs(Round32(result)); break;
//      default: result = result; break;
//      }
//   }
//   else
//   {
//      if ((acq_mode = UT_GetAcqMode(id_vch)) < 0) return (float)RLOG(acq_mode);
//      if (acq_mode == 0) result = (float)-50.;
//      else result = (float)0;
//   }
//   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número de canales virtuales que se pueden configurar en el equipo.

 @return Número máximo de canales virtuales del equipo.
*/
// -----------------------------------------------------------------------------
int UT_RangeVirtualChannelsNumber (void)
{
	if (gb_hw_type == HW_TYPE_ULTRASCOPE) {return 1;}
	else {return DSCHW_N_CHANNEL;}
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RangeUTChannelsNumber (void)
{
	if (gb_hw_type == HW_TYPE_ULTRASCOPE) {return 1;}
	else {return DSCHW_UT_N_CHANNEL;}
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RangeEncodersNumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_NUM_ENCODERS;
#endif
   }
   else return DSCHW_N_ENCODERS;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número máximo de puertas hardware que tiene el equipo.

 @return Número máximo de puertas hardawre del equipo.
*/
// -----------------------------------------------------------------------------
int UT_RangeHWGatesNumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_NUM_GATES;
#endif
   }
   else return DSCHW_N_GATES;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número máximo de puertas software que tiene el equipo.

 @return Número máximo de puertas hardawre del equipo.
*/
// -----------------------------------------------------------------------------
int UT_RangeSWGatesNumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return 1;
#endif
   }
   else return SW_N_GATES;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//float UT_RangeMaxFrequencyProbe(void)
//{
//   if (gb_dsc_bandwidth_system == 1)
//      return UT_MAX_LF_FrequencyProbe;
//   return UT_MAX_STD_FrequencyProbe;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//float UT_RangeMinFrequencyProbe(void)
//{
//   if (gb_dsc_bandwidth_system == 1)
//      return UT_MIN_LF_FrequencyProbe;
//   return UT_MIN_STD_FrequencyProbe;
//}

float UT_RangeMaxPCS (void) {return UT_MAX_rgPCS;}
float UT_RangeMinPCS (void) {return UT_MIN_rgPCS;}

float UT_RangeMaxThickness (void) {return UT_MAX_rgThickness;}
float UT_RangeMinThickness (void) {return UT_MIN_rgThickness;}

float UT_RangeMinDynamicRange(void) {return UT_MIN_DynamicRange;}



