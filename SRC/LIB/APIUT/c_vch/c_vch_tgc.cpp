// -----------------------------------------------------------------------------
/**
 @file c_virtual_channel.cpp

 @brief Este archivo contiene la implementación de las funciones de conversión de datos de la curva TGC.

 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ut_reg.h"
#include "vch_error_code.h"
#include "log.h"
#include "apiut_dev.h"
#include "apiut.h"
#include "c_buffer_scan_hw_ut.h"
#include "hwdsc_reg.h"
#include "hwdsc_reg_ch.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CVirtualChannel class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetSwTGCEnabled(void)
{
int result = 0;

   if (cfg_.tgc_enabled == 1 && cfg_.tgc_type == 1) result = 1;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetHwTGCEnabled(void)
{
   int result = 0;

   if (cfg_.tgc_enabled == 1 && cfg_.tgc_type == 0) result = 1;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::DeleteTGCPoint (int point)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->DeletePoint(point)) < 0) return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->DeletePoint(point)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)//)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::AddTGCPoint(int point)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->AddPoint(point)) < 0) return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->AddPoint(point)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::AddTGCPointTime (float time, float gain)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->AddPoint(time, gain)) < 0) return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->AddPoint(time, gain)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::AddTGCPointDistance (float distance, float gain)
{
float time, material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   time = distance / material_velocity;

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->AddPoint(time, gain)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->AddPoint(time, gain)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadTGCSlopeDistance (  float start_point_distance,
                                             float start_gain,
                                             float end_gain,
                                             float width_distance,
                                             float slope)
{
float start_point_time, width_time, material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   start_point_time = start_point_distance / material_velocity;
   width_time = width_distance / material_velocity;

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->SetSlope(start_point_time, start_gain, end_gain, width_time, slope)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->SetSlope(start_point_time, start_gain, end_gain, width_time, slope)) < 0)
         return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCSlopeDistance (float distance, float start_gain, float end_gain, float width, float slope)
{
int result;

   if ((result = LoadTGCSlopeDistance(distance, start_gain, end_gain, width, slope)) < 0) return RLOG(result);
   if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadTGCTime(float *time, float *gain, unsigned short n_points)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->Set(time, gain, n_points)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->Set(time, gain, n_points)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL) buffer_hwut_->DSP_UpdateConfig();
      //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
      //{
      //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
      //}
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCTime (float *time, float *gain, unsigned short n_points)
{
int result;

   if ((result = LoadTGCTime(time, gain, n_points)) < 0) return RLOG(result);
   if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadTGCOffsetGain (float data)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->SetOffsetGain(data)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL) cfg_.tgc_sw->SetOffsetGain(0);

   cfg_.gain_db = data;
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCOffsetGain (float data)
{
int result;

   if ((result = LoadTGCOffsetGain(data)) < 0) return RLOG(result);
   if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadTGCExtended (bool extended_start, bool extended_end)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->SetExtended (extended_start, extended_end)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->SetExtended (extended_start, extended_end)) < 0)
         return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadTGCSlopeExtendedStartGain (int data)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->SetSlopeExtendedStartGain (data)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->SetSlopeExtendedStartGain (data)) < 0)
         return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadTGCSlopeExtendedEndGain (int data)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->SetSlopeExtendedEndGain (data)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->SetSlopeExtendedEndGain (data)) < 0)
         return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCExtended(bool extended_start, bool extended_end)
{
int result;

   if ((result = LoadTGCExtended(extended_start, extended_end)) < 0) return RLOG(result);
   if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCSlopeExtendedStartGain(int data)
{
int result;

   if ((result = LoadTGCSlopeExtendedStartGain(data)) < 0) return RLOG(result);
   if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCSlopeExtendedEndGain(int data)
{
int result;

   if ((result = LoadTGCSlopeExtendedEndGain(data)) < 0) return RLOG(result);
   if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadTGCPointDistance (float distance, float gain, int point)
{
float time, material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   time = distance / material_velocity;

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->SetPoint(time, gain, point)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->SetPoint(time, gain, point)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CVirtualChannel::SetTGCPointDistance(float distance, float gain, int point)
//{
//int result;
//
//   if ((result = LoadTGCPointDistance(distance, gain, point)) < 0) return RLOG(result);
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadTGCPointTime (float time, float gain, int point)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->SetPoint(time, gain, point)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->SetPoint(time, gain, point)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCPointTime (float time, float gain, int point)
{
int result;

   if ((result = LoadTGCPointTime (time, gain, point)) < 0) return RLOG(result);
   if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadTGCDistance (float *distance, float *gain, unsigned short n_points)
{
int i, result, ch = cfg_.id;
vector<float> time;
float material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;
int acquiring = UT_Acquiring();

   if (n_points < 2 && n_points > 2048) return ELOG(charEVCH_Parameter, EVCH_Parameter);
   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;

   time.resize(n_points);
   for (i=0; i<n_points; i++) time[i] = distance[i] / material_velocity;

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->Set(&time[0], gain, n_points)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->Set(&time[0], gain, n_points)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCDistance (float *distance, float *gain, unsigned short n_points)
{
int result;

   if ((result = LoadTGCDistance (distance, gain, n_points)) < 0) return RLOG(result);
   if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::ResetTGC (void)
{
int result, ch = cfg_.id;
int acquiring = UT_Acquiring();

   if (cfg_.tgc_hw != NULL && (result = cfg_.tgc_hw->Reset(cfg_.gain_db)) < 0)
      return RLOG(result);
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->Reset(cfg_.gain_db)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::LoadTGCEnabled(int data)
{
int result, acquiring = UT_Acquiring();

   if (cfg_.tgc_type == 1)
   {
      if (cfg_.tgc_sw != NULL)
      {
         cfg_.tgc_sw->Enabled(data == 1);
         cfg_.tgc_enabled = data;
         if (cfg_.tgc_hw != NULL) cfg_.tgc_hw->Enabled(false);
         if (buffer_hwut_ != NULL) buffer_hwut_->DSP_UpdateConfig();
         if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
             return RLOG(result);
      }
   }
   else
   {
      if (cfg_.tgc_hw != NULL)
      {
         cfg_.tgc_hw->Enabled(data == 1);
         cfg_.tgc_enabled = data;
         if (cfg_.tgc_sw != NULL) cfg_.tgc_sw->Enabled(false);
      }
   }
   return EVCH_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::SetTGCEnabled(int data)
{
int result;

   if ((result = LoadTGCEnabled (data)) < 0) return RLOG(result);
   //if (buffer_hwut_ != NULL) 
   //{
   //   //buffer_hwut_->DSP_MemoryResize();
   //   if (cfg_.tgc_enabled == 1 && UT_Acquiring() == 0)
   //   {
   //      if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
   //   }
   //}
   if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   return EVCH_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::LoadTGCType(int data)
{
int result;

   if (data != cfg_.tgc_type)
   {
      cfg_.tgc_type = data;
      if ((result = LoadTGCEnabled(cfg_.tgc_enabled)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && UT_Acquiring() == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return EVCH_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::GetTGCPoint(float *time, float *gain, int point)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetTGCPoint(time, gain, point);
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetTGCPoint(time, gain, point);
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float CVirtualChannel::GetTGCPointGain(int point)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetTGCPointGain(point);
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetTGCPointGain(point);
      else return (float)ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float CVirtualChannel::GetTGCPointTime(int point)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetTGCPointTime(point);
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetTGCPointTime(point);
      else return (float)ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float CVirtualChannel::GetTGCPointDistance(int point)
{
float time = 0;
float material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;

   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      time = cfg_.tgc_hw->GetTGCPointTime(point);
   else
   {
      if (cfg_.tgc_sw != NULL) time = cfg_.tgc_sw->GetTGCPointTime(point);
      else return (float)ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return time * material_velocity;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float *CVirtualChannel::GetPtrTGCdBGain(int *n_points)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetPtrdBGain(n_points);
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetPtrdBGain(n_points);
      else return NULL;
   }
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float *CVirtualChannel::GetPtrHwTGC_StepsTime(int *n_points)
{
   if (cfg_.tgc_hw != NULL) return cfg_.tgc_hw->GetPtrStepsTime(n_points);
   else return NULL;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float *CVirtualChannel::GetPtrTGCTime(int *n_points)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetPtrTime(n_points);
   else if (cfg_.tgc_sw != NULL)
      return cfg_.tgc_sw->GetPtrTime(n_points);
   else return NULL;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float *CVirtualChannel::GetPtrPointsTGCTime(int *n_points)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetPtrPointsTime(n_points);
   else if (cfg_.tgc_sw != NULL)
      return cfg_.tgc_sw->GetPtrPointsTime(n_points);
   else return NULL;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float *CVirtualChannel::GetPtrSlopeTGCTime(int *n_points)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetPtrSlopeTime(n_points);
   else if (cfg_.tgc_sw != NULL)
      return cfg_.tgc_sw->GetPtrSlopeTime(n_points);
   else return NULL;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float *CVirtualChannel::GetPtrTGCdBGainInterpolated(int *n_points)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetPtrdBGainInterpolated(n_points);
   else if (cfg_.tgc_sw != NULL)
      return cfg_.tgc_sw->GetPtrdBGainInterpolated(n_points);
   else return NULL;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float *CVirtualChannel::GetPtrTGCLinearGainInterpolated(int *n_points)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetPtrLinearGainInterpolated(n_points);
   else if (cfg_.tgc_sw != NULL)
      return cfg_.tgc_sw->GetPtrLinearGainInterpolated(n_points);
   else return NULL;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::GetTGCLinearGainInterpolated (   vector<float> &tgc,
                                                      float *hw_offset_lin_gain,
                                                      int *tgc_start_sample)
{
int result;

   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
//      return cfg_.tgc_hw->GetGainInterpolated(tgc);
   }
   else if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->GetLinearGainInterpolated (   tgc,
                                                               tgc_start_sample,
                                                               NULL,
                                                               hw_offset_lin_gain)) < 0)
         return RLOG(result);
   }
   else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   return EVCH_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float *CVirtualChannel::GetTGCPtrTimeInterpolated(int *n_points)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetPtrTimeInterpolated(n_points);
   else if (cfg_.tgc_sw != NULL)
      return cfg_.tgc_sw->GetPtrTimeInterpolated(n_points);
   else return NULL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCLinkedEchoStartDistance(float data)
{
int error = EVCH_NONE, ch = cfg_.id;
float time, material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;
int result;
int acquiring = UT_Acquiring();

   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   time = data / material_velocity;

   if (cfg_.tgc_hw != NULL)
   {
       if ((result = cfg_.tgc_hw->SetLinkedEchoStartTime(time)) < 0) return RLOG(result);
       if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   }
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->SetLinkedEchoStartTime(time)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return error;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::GetTGCLinkedEchoStartDistance(void)
{
float time = 0, material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;

//   if (acq_mode == ACQ_PulseEcho || acq_mode == ACQ_PitchCatch) material_velocity /= 2.;
   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   if (cfg_.tgc_hw != NULL) time = cfg_.tgc_hw->GetLinkedEchoStartTime();
   if (cfg_.tgc_sw != NULL) time = cfg_.tgc_sw->GetLinkedEchoStartTime();
   return time * material_velocity;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCLinkedEchoStartEnable(int enabled, int eco_start_gate)
{
int ch = cfg_.id, result, error = EVCH_NONE;
int acquiring = UT_Acquiring();

    if (cfg_.tgc_hw != NULL)
    {
        if ((result = cfg_.tgc_hw->SetLinkedEchoStartEnable(enabled, eco_start_gate)) < 0) return RLOG(result);
        if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
    }
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->SetLinkedEchoStartEnable(enabled, eco_start_gate)) < 0)
         return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && acquiring == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return error;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetTGCLinkedEchoStartEnabled(void)
{
int result = 0;

   if (cfg_.tgc_hw != NULL) result = cfg_.tgc_sw->GetLinkedEchoStartEnabled();
   if (cfg_.tgc_sw != NULL) result = cfg_.tgc_sw->GetLinkedEchoStartEnabled();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetTGCLinkedEchoStartGate(void)
{
int result = 0;

   if (cfg_.tgc_hw != NULL) result = cfg_.tgc_sw->GetLinkedEchoStartGate();
   if (cfg_.tgc_sw != NULL) result = cfg_.tgc_sw->GetLinkedEchoStartGate();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetPointsTGCSize(void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetPointsTGCSize();
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetPointsTGCSize();
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetSlopeTGCSize(void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetSlopeTGCSize();
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetSlopeTGCSize();
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetTGC (float *time, float *gain, int length)
{
int result = 0;

   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((result = cfg_.tgc_hw->GetTGC (time, gain, length)) < 0)
         return RLOG(result);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((result = cfg_.tgc_sw->GetTGC (time, gain, length)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetPointsTGCGain (float *gain, int mem_size)
{
int n_data = 0;

   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((n_data = cfg_.tgc_hw->GetPointsGain (gain, mem_size)) < 0) return RLOG(n_data);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((n_data = cfg_.tgc_sw->GetPointsGain (gain, mem_size)) < 0) return RLOG(n_data);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetSlopeTGCGain (float *gain, int mem_size)
{
int n_data = 0;

   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((n_data = cfg_.tgc_hw->GetSlopeGain (gain, mem_size)) < 0) return RLOG(n_data);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((n_data = cfg_.tgc_sw->GetSlopeGain (gain, mem_size)) < 0) return RLOG(n_data);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetPointsTGCTime (float *time, int mem_size)
{
int n_data = 0;

   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((n_data = cfg_.tgc_hw->GetTime(time, mem_size)) < 0) return RLOG(n_data);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((n_data = cfg_.tgc_sw->GetTime(time, mem_size)) < 0) return RLOG(n_data);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetSlopeTGCTime (float *time, int mem_size)
{
int n_data = 0;

   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((n_data = cfg_.tgc_hw->GetTime(time, mem_size)) < 0) return RLOG(n_data);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((n_data = cfg_.tgc_sw->GetTime(time, mem_size)) < 0) return RLOG(n_data);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetPointsTGCDistance (float *distance, int mem_size)
{
float *ptr = NULL;
int i, n_data = 0;
float material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;

//   if (acq_mode == ACQ_PulseEcho || acq_mode == ACQ_PitchCatch) material_velocity /= 2.;
   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((ptr = cfg_.tgc_hw->GetPtrPointsTime(&n_data)) == NULL)
         return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((ptr = cfg_.tgc_sw->GetPtrPointsTime(&n_data)) == NULL)
            return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   if (n_data <= mem_size)
   {
      for (i=0; i<n_data; i++) distance[i] = ptr[i] * material_velocity;
   }
   else return ELOG(charEVCH_Parameter, EVCH_Parameter);
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetSlopeTGCDistance (float *distance, int mem_size)
{
float *ptr = NULL;
int i, n_data = 0;
float material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;

//   if (acq_mode == ACQ_PulseEcho || acq_mode == ACQ_PitchCatch) material_velocity /= 2.;
   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((ptr = cfg_.tgc_hw->GetPtrSlopeTime(&n_data)) == NULL)
         return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((ptr = cfg_.tgc_sw->GetPtrSlopeTime(&n_data)) == NULL)
            return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   if (n_data <= mem_size)
   {
      for (i=0; i<n_data; i++) distance[i] = ptr[i] * material_velocity;
   }
   else return ELOG(charEVCH_Parameter, EVCH_Parameter);
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CVirtualChannel::GetTGCExtendedStartPoint (void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->PointStartExtended();
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->PointStartExtended();
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetTGCSlopeExtendedStartGain (void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetSlopeExtendedStartGain();
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetSlopeExtendedStartGain();
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetTGCSlopeExtendedEndGain (void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetSlopeExtendedEndGain();
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetSlopeExtendedEndGain();
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CVirtualChannel::GetTGCExtendedEndPoint (void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->PointEndExtended();
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->PointEndExtended();
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::GetTGCOffsetGain (void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetOffsetGain();
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetOffsetGain();
      else return (float)ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCEntryPoint (float *entry_point_tof, int n_lines)
{
//   if (cfg_.tgc_type == 0)
//   {
//      if (cfg_.tgc_hw != NULL) return cfg_.tgc_hw->SetEntryPointTOF(entry_point_tof, n_lines);
//      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
//   }
//   else
//   {
//      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->SetEntryPointTOF(entry_point_tof, n_lines);
//      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
//   }
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetTGCStartPointDistance (float *distance, float *gain)
{
float time = 0;
float material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;
int result;

//   if (acq_mode == ACQ_PulseEcho || acq_mode == ACQ_PitchCatch) material_velocity /= 2.;
   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((result = cfg_.tgc_hw->GetStartPoint(&time, gain)) < 0)
         return RLOG(result);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((result = cfg_.tgc_sw->GetStartPoint(&time, gain)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   if (distance != NULL) *distance = time * material_velocity;
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetPointsTGCStartPointDistance (float *distance, float *gain)
{
float time = 0;
float material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;
int result;

//   if (acq_mode == ACQ_PulseEcho || acq_mode == ACQ_PitchCatch) material_velocity /= 2.;
   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((result = cfg_.tgc_hw->GetPointsTGCStartPoint(&time, gain)) < 0)
         return RLOG(result);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((result = cfg_.tgc_sw->GetPointsTGCStartPoint(&time, gain)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   if (distance != NULL) *distance = time * material_velocity;
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetSlopeTGCStartPointDistance (float *distance, float *gain)
{
float time = 0;
float material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;
int result;

//   if (acq_mode == ACQ_PulseEcho || acq_mode == ACQ_PitchCatch) material_velocity /= 2.;
   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
   {
      if ((result = cfg_.tgc_hw->GetSlopeTGCStartPoint(&time, gain)) < 0)
         return RLOG(result);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((result = cfg_.tgc_sw->GetSlopeTGCStartPoint(&time, gain)) < 0)
            return RLOG(result);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   if (distance != NULL) *distance = time * material_velocity;
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::GetTGCWidthDistance (void)
{
float time = 0;
float material_velocity = UT_GetMaterialVelocity(-1) / (float)1000.;

//   if (acq_mode == ACQ_PulseEcho || acq_mode == ACQ_PitchCatch) material_velocity /= 2.;
   if (cfg_.pe_tr != ACQ_Transmission) material_velocity /= 2.;
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      time = cfg_.tgc_hw->GetWidthTime();
   else
   {
      if (cfg_.tgc_sw != NULL) time = cfg_.tgc_sw->GetWidthTime();
      else return (float)ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return time * material_velocity;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::GetTGCSlopeEndGain (void)
{
float gain = 0;

   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      gain = cfg_.tgc_hw->GetSlopeEndGain();
   else
   {
      if (cfg_.tgc_sw != NULL) gain = cfg_.tgc_sw->GetSlopeEndGain();
      else return (float)ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return gain;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CVirtualChannel::GetTGCSlope (void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GetSlope();
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GetSlope();
      else return (float)ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetTGCConfigType(void)
{
int result = 0;

   if (cfg_.tgc_type == 0)
   {
      if (cfg_.tgc_sw != NULL) result = cfg_.tgc_sw->GetConfigType();
      else return ELOG(charEVCH_DataInconsistency, EVCH_DataInconsistency);
   }
   else if (cfg_.tgc_hw != NULL) result = cfg_.tgc_hw->GetConfigType();
   else return ELOG(charEVCH_DataInconsistency, EVCH_DataInconsistency);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_TGC_ConfigType(int data)
{
int result = 0;

   if (cfg_.tgc_hw != NULL)
   {
      if ((result = cfg_.tgc_hw->SetConfigType(data)) < 0) return RLOG(result);
      if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
   }
   if (cfg_.tgc_sw != NULL)
   {
      if ((result = cfg_.tgc_sw->SetConfigType(data)) < 0) return RLOG(result);
      if (buffer_hwut_ != NULL)
      {
         buffer_hwut_->DSP_UpdateConfig();
         //if (cfg_.tgc_enabled == 1 && UT_Acquiring() == 0)// && cfg_.update_dsp_scan_data)
         //{
         //   if ((result = buffer_hwut_->UpdateScanData()) < 0) return RLOG(result);
         //}
      }
      if (buffer_frame_ != NULL && (result = buffer_frame_->UpdateConfig()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetTGCType(void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw == NULL) cfg_.tgc_type = 1;
   return cfg_.tgc_type;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SetTGCAcqTime (float acq_start_time, float acq_end_time, unsigned short n_samples)
{
int result;

    if (cfg_.tgc_hw != NULL)
    {
        if ((result = cfg_.tgc_hw->SetAcqTime (acq_start_time, acq_end_time)) < 0)
            return RLOG(result);
        if (cfg_.tgc_type == 0 && (result = UT_PRG()) < 0) return RLOG(result);
    }
    if (  cfg_.tgc_sw != NULL &&
         (result = cfg_.tgc_sw->SetAcquisition (acq_start_time, acq_end_time, n_samples)) < 0)
        return RLOG(result);
    return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::TGC_LoadConfigData (fstream &f)
{
int result, data_int;

   // Virtual Channel Software TGC
   if ((result = ReadField (f, &data_int)) < 0) return ELOG(charEVCH_File,EVCH_File);
   if (data_int == 1)
   {
      if (cfg_.tgc_sw == NULL)
         cfg_.tgc_sw = new CTGC_SW (UT_RangeMinGain(), UT_RangeMaxGain(), cfg_.id);

      // Virtual Channel Software TGC Config
      if (cfg_.tgc_sw != NULL)
      {
         if ((result = cfg_.tgc_sw->LoadFileConfig (f)) < 0) return ELOG(charEVCH_File,EVCH_File);
      }
   }

   if ((result = ReadField (f, &data_int)) < 0) return ELOG(charEVCH_File,EVCH_File);
   if (data_int == 1)
   {
      if (cfg_.tgc_hw == NULL)
         cfg_.tgc_hw = new CTGC_HW (   UT_RangeMinGain(),
                                       UT_RangeMaxGain(),
                                       (float)(DSC_MIN_TGC_TIME_STEP / 1000.),
                                       (float)(DSC_MAX_TGC_TIME_STEP / 1000.),
                                       (float)(DSC_MIN_TGC_TIME_STEP / 1000.),
                                       (int)DSC_TGCPoints_Size,
                                       cfg_.id);

      // Virtual Channel Hardware TGC Config
      if (cfg_.tgc_hw != NULL)
      {
         if ((result = cfg_.tgc_hw->LoadFileConfig (f)) < 0) return ELOG(charEVCH_File,EVCH_File);
         if (cfg_.tgc_sw != NULL)
         {
            if ((result = cfg_.tgc_hw->CopyConfig ((CTGC *)cfg_.tgc_sw)) < 0)
               return ELOG(charEVCH_File,EVCH_File);
         }
      }
   }
   else if (cfg_.tgc_hw != NULL)
   {
      delete cfg_.tgc_hw;
      cfg_.tgc_hw = NULL;
   }

   // Virtual Channel TGC Enabled
   if ((result = ReadField (f, &cfg_.tgc_enabled)) < 0) return ELOG(charEVCH_File,EVCH_File);

   // Virtual Channel TGC Type
   if ((result = ReadField (f, &cfg_.tgc_type)) < 0) return ELOG(charEVCH_File,EVCH_File);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::TGC_SaveConfigData_v0 (TFileStream ^f, int64 file_position)
{
int result;

#if defined(_MSC_VER)
	if (f == nullptr) return ELOG(charEVCH_File,EVCH_File);
#else
	if (f == NULL) return ELOG(charEVCH_File,EVCH_File);
#endif

try
{
   if (file_position > 0)
   {
      if (FS_Seek(f, file_position, FS_SeekBegin) != file_position)
         return ELOG(charEUT_FILE,EUT_FILE);
   }
   else if (file_position < 0)
   {
      if (FS_Seek(f, (int64)0, FS_SeekEnd) != FS_Size(f)) return ELOG(charEUT_FILE,EUT_FILE);
   }

   if (cfg_.tgc_sw != NULL)
   {
      // Virtual Channel Software TGC
      if ((result = WriteField (f, (int)1)) < 0) return ELOG(charEVCH_File,EVCH_File);

      // Virtual Channel Software TGC Config
      if ((result = cfg_.tgc_sw->SaveFileConfig_v0 (f)) < 0) return ELOG(charEVCH_File,EVCH_File);
   }
   else
   {
      // Virtual Channel Software TGC
      if ((result = WriteField (f, (int)-1)) < 0) return ELOG(charEVCH_File,EVCH_File);
   }

   if (cfg_.tgc_hw != NULL)
   {
      // Virtual Channel Hardware TGC
      if ((result = WriteField (f, (int)1)) < 0) return ELOG(charEVCH_File,EVCH_File);

      // Virtual Channel Hardware TGC Config
      if ((result = cfg_.tgc_hw->SaveFileConfig_v0 (f)) < 0) return ELOG(charEVCH_File,EVCH_File);
   }
   else
   {
      // Virtual Channel Hardware TGC
      if ((result = WriteField (f, (int)-1)) < 0) return ELOG(charEVCH_File,EVCH_File);
   }

   // Virtual Channel TGC Enabled
   if ((result = WriteField (f, cfg_.tgc_enabled)) < 0) return ELOG(charEVCH_File,EVCH_File);

   // Virtual Channel TGC Type
   if ((result = WriteField (f, cfg_.tgc_type)) < 0) return ELOG(charEVCH_File,EVCH_File);
}
__finally
{
#if defined(_MSC_VER)
   if (f != nullptr)
#else
   if (f != NULL)
#endif
   {
      FS_Flush(f);
   }
}
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::TGC_SaveConfigData(fstream &f, int64 file_position)
{
    int result;

    try
    {
        if (file_position > 0)
        {
            if (FS_Seek(f, file_position, FS_SeekBegin) != file_position)
                return ELOG(charEUT_FILE, EUT_FILE);
        }
        else if (file_position < 0)
        {
            if (FS_Seek(f, (int64)0, FS_SeekEnd) != FS_Size(f)) return ELOG(charEUT_FILE, EUT_FILE);
        }

        if (cfg_.tgc_sw != NULL)
        {
            // Virtual Channel Software TGC
            if ((result = WriteField(f, (int)1)) < 0) return ELOG(charEVCH_File, EVCH_File);

            // Virtual Channel Software TGC Config
            if ((result = cfg_.tgc_sw->SaveFileConfig(f)) < 0) return ELOG(charEVCH_File, EVCH_File);
        }
        else
        {
            // Virtual Channel Software TGC
            if ((result = WriteField(f, (int)-1)) < 0) return ELOG(charEVCH_File, EVCH_File);
        }

        if (cfg_.tgc_hw != NULL)
        {
            // Virtual Channel Hardware TGC
            if ((result = WriteField(f, (int)1)) < 0) return ELOG(charEVCH_File, EVCH_File);

            // Virtual Channel Hardware TGC Config
            if ((result = cfg_.tgc_hw->SaveFileConfig(f)) < 0) return ELOG(charEVCH_File, EVCH_File);
        }
        else
        {
            // Virtual Channel Hardware TGC
            if ((result = WriteField(f, (int)-1)) < 0) return ELOG(charEVCH_File, EVCH_File);
        }

        // Virtual Channel TGC Enabled
        if ((result = WriteField(f, cfg_.tgc_enabled)) < 0) return ELOG(charEVCH_File, EVCH_File);

        // Virtual Channel TGC Type
        if ((result = WriteField(f, cfg_.tgc_type)) < 0) return ELOG(charEVCH_File, EVCH_File);
    }
    __finally
    {
        FS_Flush(f);
    }
    return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::TGCPrintFileConfig(FILE *f)
{
   if (f == NULL) return;

   if (cfg_.tgc_enabled == 1) fprintf (f, "\r\n\r\n    TGC: ENABLED");
   else fprintf (f, "\r\n\r\n    TGC: DISABLED");
   fprintf (f, "\r\n    -------------------------------------------------------");

   if (cfg_.tgc_sw != NULL) cfg_.tgc_sw->PrintFileConfig(f);

   if (cfg_.tgc_hw != NULL) cfg_.tgc_hw->PrintFileConfig(f);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::GET_TGCInterpolatedPointsNumber(void)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GET_InterpolatedPointsNumber();
   else if (cfg_.tgc_sw != NULL)
      return cfg_.tgc_sw->GET_InterpolatedPointsNumber();
   else return 0;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::GET_TGCPtoCfgPointsTime(float* time, float* gain, int mem_size)
{
   if (cfg_.tgc_type == 0)
   {
      if (cfg_.tgc_hw != NULL) return cfg_.tgc_hw->GET_PtoCfgPointsTime(time, gain, mem_size);
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GET_PtoCfgPointsTime(time, gain, mem_size);
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GET_TGCPtoCfgPointsDistance(float* distance, float* gain, int mem_size)
{
   int i, result = 0;
   vector<float> t;

   //if ((t = (float *)malloc(mem_size * sizeof(float))) == NULL) return ELOG(charEVCH_NoMemory, EVCH_NoMemory);
   //try
   //{
      if (mem_size <= 0) return ELOG(charEVCH_Parameter, EVCH_Parameter);
      t.resize(mem_size);
      if ((result = GET_TGCPtoCfgPointsTime(&t[0], gain, mem_size)) < 0) return RLOG(result);
      for (i = 0; i < result && i < mem_size; i++) distance[i] = TimeToDistance(t[i]);
      //}
      //__finally
      //{
      //   if (t != NULL) free(t);
      //}
      return result;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::GET_TGCInterpolatedPointsTime(float* time, float* gain, int mem_size)
{
   if (cfg_.tgc_type == 0 && cfg_.tgc_hw != NULL)
      return cfg_.tgc_hw->GET_InterpolatedPoints(time, gain, mem_size);
   else if (cfg_.tgc_sw != NULL)
      return cfg_.tgc_sw->GET_InterpolatedPoints(time, gain, mem_size);
   else return 0;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::GET_TGCPointsTime(float* time, float* gain, int point)
{
   if (cfg_.tgc_type == 0)
   {
      if (cfg_.tgc_hw != NULL) return cfg_.tgc_hw->GET_Points(time, gain, point);
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   else
   {
      if (cfg_.tgc_sw != NULL) return cfg_.tgc_sw->GET_Points(time, gain, point);
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GET_TGCPointsDistance(float* distance, float* gain, int length)
{
   int i, n_points, result = 0;
   //float *t = NULL;
   vector<float> t;

   //if ((t = (float *)malloc(length * sizeof(float))) == NULL) return ELOG(charEVCH_NoMemory, EVCH_NoMemory);
   //try
   //{
   if (length <= 0) return ELOG(charEVCH_Parameter, EVCH_Parameter);
   t.resize(length);
   if ((n_points = GET_TGCPointsTime(&t[0], gain, length)) < 0) return RLOG(n_points);
   for (i = 0; i < n_points && i < length; i++) distance[i] = TimeToDistance(t[i]);
   //}
   //__finally
   //{
   //   if (t != NULL) free(t);
   //}
   return n_points;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GET_TGC_PTOS_PointsNumber(void)
{
   int result = 0;

   if (cfg_.tgc_type == 0)
   {
      if (cfg_.tgc_hw != NULL)
      {
         if ((result = cfg_.tgc_hw->GET_PTOS_PointsNumber()) < 0) return RLOG(result);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   else
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((result = cfg_.tgc_sw->GET_PTOS_PointsNumber()) < 0) return RLOG(result);
      }
      else return ELOG(charEVCH_PtrAccess_NULL, EVCH_PtrAccess_NULL);
   }
   return result;
}






















