// -----------------------------------------------------------------------------
/**
 @file ut_alog.cpp

 @brief Este archivo contiene la implementación de las funciones de de configuración del tipo UT_ALOG_XXX()

 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 02/29/20 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ut_alog.h"
#include "apiut.h"
#include "ut_error_code.h"
#include "CFG_HW.h"
//#include "c_buffer_scan_dsp.h"
#include "log.h"
#include "ut_reg.h"
#include "hwdsc.h"
#include "ut_load.h"
#include "utils.h"
#include "ut_set.h"
#include "ut_calc.h"
#include "hwdsc_reg_ch.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

// -----------------------------------------------------------------------------
/**
 Devuelve el valor máximo del factor de reducción que se puede
 configurar con la función \c UT_SetReductionFactor()
                     
 @return Valor máximo del factor de reducción.
*/
// -----------------------------------------------------------------------------
int UT_SetLogDynamicRange(float data, int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   UT_ALOG_SetDynamicRange(data, id_vch);

   if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      gb_virtual_channel[id_vch]->buffer_hwut_->SET_LogarithmicDynamicRange(data);

   //if (id_vch < 0)
   //{
   //   for (i=0; i<gb_buffer_scan_dsp.size(); i++)
   //   {
   //      if (gb_buffer_scan_dsp[i] != NULL)
   //         gb_buffer_scan_dsp[i]->SetLogDynamicRange(data);
   //   }
   //}
   //else
   //{
   //   if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   {
   //      gb_buffer_scan_dsp[id_vch]->SetLogDynamicRange(data);
   //   }
   //   else return ELOG(charEUT_CH, EUT_CH);
   //}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_SetDynamicRange(float data, int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         cfg_hw->ALOG_SetDynamicRange(data, gb_virtual_channel[id_vch]->cfg_.rx);
      }
      else 
         return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetDynamicRange(float *data, int id_vch)
{
float result = 0;

   if (data == NULL) return ELOG(charEUT_PtrAccess_NULL, EUT_PtrAccess_NULL);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   *data = 0;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
         *data = cfg_hw->ALOG_GetDynamicRange(gb_virtual_channel[id_vch]->cfg_.rx);
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetLogDynamicRange(float *data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->GET_LogDynamicRange(data);

   //if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   //if (data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
   //if (UT_ALOG_GetEnabled(id_vch) == 1)
   //{
   //   if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   //      *data = cfg_hw->ALOG_GetDynamicRange(gb_virtual_channel[id_vch]->rx);
   //   else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   //}
   //else
   //{
   //   if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //      *data = gb_buffer_scan_dsp[id_vch]->GetLogDynamicRange();
   //}
   //return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetLogHWDynamicRange(float *data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (UT_ALOG_GetEnabled(id_vch) == 1)
   {
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
         *data = cfg_hw->ALOG_GetHWDynamicRange(gb_virtual_channel[id_vch]->cfg_.rx);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetLogarithmicAmplifierFilterEnable(int data, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (UT_ALOG_GetEnabled(id_vch) == 1 && id_vch < gb_virtual_channel.size())
   {
      if (data == 1)
      {
         if ((result = UT_SetSamplingFrequency(1, id_vch)) < 0) return RLOG(result);
         if ((result = UT_SetHWRFFilterEnable(1, id_vch)) < 0) return RLOG(result);
         if ((result = UT_SetHWRFFilter(0, 2, id_vch)) < 0) return RLOG(result);
         if ((result = cfg_hw->ALOG_SetEnvelopeSmoothingEnable(gb_virtual_channel[id_vch]->cfg_.rx, 1)) < 0) return RLOG(result);
      }
      else
      {
         if ((result = UT_SetSamplingFrequency(1, id_vch)) < 0) return RLOG(result);
         if ((result = UT_SetHWRFFilterEnable(0, id_vch)) < 0) return RLOG(result);
         if ((result = cfg_hw->ALOG_SetEnvelopeSmoothingEnable(gb_virtual_channel[id_vch]->cfg_.rx, 0)) < 0) return RLOG(result);
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetLogarithmicAmplifierFilter(int data, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (UT_ALOG_GetEnabled(id_vch) == 1)
   {
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_SetEnvelopeSmoothingEnable(gb_virtual_channel[id_vch]->cfg_.rx, data)) < 0) return RLOG(result);
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_AddCalibration ( char *name,
         float *db,
         float *ad_value,
         int n_points,
         int degree,
         float dynamic_range,
         int id_vch)
{
int i, result;//, decimate_factor;
vector<float> v_db, v_ad_value;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (UT_ALOG_GetEnabled(id_vch) == 1)
   {
      if (cfg_hw != NULL && id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
//         if ((decimate_factor = DSC_GetDownSamplingFactor(id_vch)) < 0) return RLOG(decimate_factor);
         v_db.clear();
         v_ad_value.clear();
         for (i=0; i<n_points; i++)
         {
            v_db.push_back(db[i]);
            v_ad_value.push_back(ad_value[i]);
         }
//         v_db.push_back(-95);
//         v_ad_value.push_back(-3717);

         if ((result = cfg_hw->AddLogarithmicAmplifierCalibrate ( name,
                        &v_db[0],
                        &v_ad_value[0],
                        n_points,
                        degree,
                        //min_signal,
                        dynamic_range,
                        gb_virtual_channel[id_vch]->cfg_.alog_fir_enable == 1,
                        gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency,
                        gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency,
                        gb_virtual_channel[id_vch]->cfg_.alog_down_sampling_frequency,
                        gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(result);
      }
      //cfg_hw->Print("DSC_HW.TXT");
      cfg_hw->SystemConfigFileText();
   }
   else return ELOG(charEUT_AmplifierType, EUT_AmplifierType);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_ChangeCalibration ( char *name,
         vector<float> &db,
         vector<float> &ad_value,
         int degree,
         float dynamic_range,
         int id_smoothing,
         int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (UT_ALOG_GetEnabled(id_vch) == 1)
   {
      if (cfg_hw != NULL && id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ChangeLogarithmicAmplifierCalibrate ( name,
                        db,
                        ad_value,
                        degree,
                        dynamic_range,
                        gb_virtual_channel[id_vch]->cfg_.alog_fir_enable == 1,
                        gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency,
                        gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency,
                        gb_virtual_channel[id_vch]->cfg_.alog_down_sampling_frequency,
                        id_smoothing,
                        gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(result);
      }
      cfg_hw->SystemConfigFileText();
      //cfg_hw->Print("DSC_HW.TXT");
   }
   else return ELOG(charEUT_AmplifierType, EUT_AmplifierType);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_ClearCalibration (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
         cfg_hw->ClearLogarithmicAmplifierCalibrate(gb_virtual_channel[id_vch]->cfg_.rx);
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_SetSmoothing (int data, int id_vch)
{
float fir_low_frequency;
float fir_high_frequency;
bool fir_enabled;
int decimate_factor, result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_GetEnabled(gb_virtual_channel[id_vch]->cfg_.rx)) < 0) return RLOG(result);
         if (result == 1)
         {
            if ((result = cfg_hw->ALOG_GetDSP ( &decimate_factor,
                                                &fir_low_frequency,
                                                &fir_high_frequency,
                                                &fir_enabled,
                                                NULL,
                                                NULL,
                                                data,
                                                gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
               return RLOG(result);

            gb_virtual_channel[id_vch]->cfg_.alog_enabled = true;
            //if ((result = UT_SetSamplingFrequency(decimate_factor, id_vch)) < 0) return RLOG(result);
            if (fir_enabled)
            {
               if ((result = UT_SetHWRFFilterEnable(1, id_vch)) < 0) return RLOG(result);
               if ((result = UT_SetHWRFFilter(fir_low_frequency, fir_high_frequency, id_vch)) < 0)
                  return RLOG(result);
            }
            else
            {
               if ((result = UT_SetHWRFFilterEnable(0, id_vch)) < 0) return RLOG(result);
            }
            cfg_hw->ALOG_SetSmoothing(data, gb_virtual_channel[id_vch]->cfg_.rx);
         }
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_SetEnabled (int data, int id_vch)
{
   int result;

   if ((result = UT_ALOG_Enabled(data, id_vch)) < 0) return RLOG(result);
   if (result == 1)
   {
      if ((result = UT_ALOG_UpdateGates(id_vch)) < 0) return RLOG(result);
      if ((result = UT_LoadHWVirtualChannels()) < 0) return RLOG(result);
      if ((result = UT_MemoryResize()) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_Enabled(int data, int id_vch)
{
   int amplifier_type, result = EUT_NONE;
   int i, mux_sel;
   
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((amplifier_type = cfg_hw->GetAmplifierType(gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(amplifier_type);

         if (amplifier_type == HWCFG_AmplifierType_LINEAR)
         {
            if (!gb_virtual_channel[id_vch]->cfg_.alog_enabled) return 0;
            //if (gb_virtual_channel[id_vch]->cfg_.alog_enabled == data) return 0;
            data = 0;
         }
         else if (amplifier_type == HWCFG_AmplifierType_LOGARITHMIC)
         {
            if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) return 0;
            //if (gb_virtual_channel[id_vch]->cfg_.alog_enabled == data) return 0;
            data = 1;
         }

         if ((result = cfg_hw->ALOG_SetEnabled(data, gb_virtual_channel[id_vch]->cfg_.rx)) < 0) return RLOG(result);
         if (data == 1)
         {
            if ((result = cfg_hw->ALOG_GetSmoothing(gb_virtual_channel[id_vch]->cfg_.rx)) < 0) return RLOG(result);
            if ((result = UT_ALOG_SetSmoothing(result, id_vch)) < 0) return RLOG(result);
            if ((result = DSC_SetAcqMode(0, id_vch)) < 0) return RLOG(result);
            if ((result = DSC_SetGain(0, id_vch)) < 0) return RLOG(result);
            if ((result = UT_SetTGCEnable(0, id_vch)) < 0) return RLOG(result);
            for (i = 0; i < DSCHW_N_GATES; i++)
            {
               if ((result = DSC_GetGateType(i, id_vch)) < 0) return RLOG(result);
               if (result > 1 && (result = DSC_SetGateType(i, 1, id_vch)) < 0) return RLOG(result);
            }
            gb_virtual_channel[id_vch]->cfg_.alog_enabled = true;
         }
         else
         {
            gb_virtual_channel[id_vch]->cfg_.alog_enabled = false;
            if ((result = UT_ReloadHWRFFilter(id_vch)) < 0) return RLOG(result);
            if ((result = UT_ReloadAcqMode(id_vch)) < 0) return RLOG(result);
            if ((result = UT_SetGain(gb_virtual_channel[id_vch]->cfg_.gain_db, id_vch)) < 0) return RLOG(result);
         }
         if ((mux_sel = cfg_hw->GetConnetorReceiverMultiplexerSelect(gb_virtual_channel[id_vch]->cfg_.rx, data ? HWCFG_AmplifierType_LOGARITHMIC : HWCFG_AmplifierType_LINEAR)) < 0)
            return RLOG(mux_sel);
         if ((result = hw_ch[id_vch]->MISC_CHANNEL->RECV_CH(mux_sel)) < 0) return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_UpdateGates(int id_vch)
{
   int result = EUT_NONE;
   int g;
   float value, value_thr;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         for (g = 0; g < DSCHW_N_GATES; g++)
         {
            value_thr = gb_virtual_channel[id_vch]->cfg_.hw_gate[g].threshold;
            if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
            {
               if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0)
                  value_thr = (float)fabs((float)50 + value_thr);
               if ((result = UT_PercentageToLogDynamicRange(value_thr, &value, id_vch)) < 0)
                  return RLOG(result);
            }
            else
            {
               if ((result = UT_LogDynamicRangeToPercentage(value_thr, &value, id_vch)) < 0)
                  return RLOG(result);
               if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0)
                  value = value - 50;
            }
            if ((result = UT_SetHWGateThresholdValue(g, value, id_vch)) < 0) return RLOG(result);

            if (gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation() == 1 || // LOG: NONE
               (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 2)) // FW: NONE
            {
               if ((result = DSC_SetGateEnable(g, 0, id_vch)) < 0) return RLOG(result);
            }
            else if ((result = DSC_SetGateEnable(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].enable, id_vch)) < 0) return RLOG(result);

            if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) // ALOG: MIN, MAX
            {
               if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_alog, id_vch)) < 0) return RLOG(result);
            }
            else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 3) // +HW: MAX,EDGEp
            {
               if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_hwp, id_vch)) < 0) return RLOG(result);
            }
            else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 4) // -HW
            {
               if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_hwn, id_vch)) < 0) return RLOG(result);
            }
            else if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_rf_vid, id_vch)) < 0) return RLOG(result);
         }
         for (g = 0; g < SW_N_GATES; g++)
         {
            value_thr = gb_virtual_channel[id_vch]->cfg_.sw_gate[g].threshold;
            if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
            {
               if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0)
                  value_thr = (float)fabs((float)50 + value_thr);
               if ((result = UT_PercentageToLogDynamicRange(value_thr, &value, id_vch)) < 0)
                  return RLOG(result);
            }
            else
            {
               if ((result = UT_LogDynamicRangeToPercentage(value_thr, &value, id_vch)) < 0)
                  return RLOG(result);
               if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0)
                  value = value - 50;
            }
            if ((result = UT_SetSWGateThresholdValue(g, value, id_vch)) < 0) return RLOG(result);
         }
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_SetAllChannelsEnabled (void)
{
int i, result = EUT_NONE;

   for (i=0; i<gb_virtual_channel.size(); i++)
   {
      if ((result = UT_ALOG_SetEnabled (1, i)) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetEnabled (int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         result = gb_virtual_channel[id_vch]->cfg_.alog_enabled ? 1 : 0;
         //if ((result = cfg_hw->ALOG_GetEnabled(gb_virtual_channel[id_vch]->rx)) < 0)
         //   return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetSmoothingName(char *data, int size_mem, int id_alog, int id_vch)
{
AnsiString result;
int n_char;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         result = cfg_hw->ALOG_GetSmoothingName(id_alog, gb_virtual_channel[id_vch]->cfg_.rx);
         if (StrLength(result) > 0)
         {
            n_char = size_mem - 1;
            if (StrLength(result) < n_char) n_char = StrLength(result);
            memcpy(data, result.c_str(), n_char);
            data[n_char] = 0;
         }
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetSmoothingNumber(int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         result = cfg_hw->ALOG_GetSmoothingNumber(gb_virtual_channel[id_vch]->cfg_.rx);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetDSP ( int *decimate_factor,
                     float *fir_low_frequency,
                     float *fir_high_frequency,
                     int *fir_enabled,
                     float *dynamic_range,
                     int *degree,
                     int id_smoothing,
                     int id_vch)
{
bool enabled;
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_GetDSP ( decimate_factor,
                                             fir_low_frequency,
                                             fir_high_frequency,
                                             &enabled,
                                             dynamic_range,
                                             degree,
                                             id_smoothing,
                                             gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(result);
         if (*fir_enabled != NULL) *fir_enabled = enabled ? 1 : 0;
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetErrordB (vector<float> &db, vector<float> &error, float *max_error, int id_smoothing, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_GetErrordB (db, error, max_error, id_smoothing, gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetErrorLinear (vector<float> &conversion, vector<float> &linear, vector<float> &error, float *max_error, int id_smoothing, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_GetErrorLinear (conversion, linear, error, max_error, id_smoothing, gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetErrorLinearMax (float *max_error, int id_smoothing, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_GetErrorLinearMax (max_error, id_smoothing, gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetRangeSignal (int *min_signal, int *max_signal, int id_smoothing, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_GetRangeSignal (min_signal, max_signal, id_smoothing, gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_CalibrationSourceData (vector<float> &db, vector<float> &ad_value, int id_smoothing, int id_vch)
{
int result;
vector<float> v_db, v_error;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_CalibrationSourceData (db, ad_value, id_smoothing, gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetAmplifierType (int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->GetAmplifierType(gb_virtual_channel[id_vch]->cfg_.rx)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetSmoothing (int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_GetSmoothing(gb_virtual_channel[id_vch]->cfg_.rx)) < 0) return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_GetChannel (int id_vch)
{
int result = -1;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
         result = gb_virtual_channel[id_vch]->cfg_.rx;
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ALOG_SaveBINData (char *file, int id_vch)
{
int result = -1;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL)
   {
      if (id_vch >= 0 && id_vch<gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
      {
         if ((result = cfg_hw->ALOG_SaveBINData(file)) < 0) return RLOG(result);
      }
      else return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return result;
}



