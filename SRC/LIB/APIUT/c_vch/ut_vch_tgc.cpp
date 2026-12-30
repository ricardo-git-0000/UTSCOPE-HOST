// -----------------------------------------------------------------------------
/**
 @file st_vch_tgc.cpp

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

#include "ut_vch_tgc.h"
#include "ut_reg.h"
#include "ut_error_code.h"
#include "log.h"
//#include "c_buffer_scan_dsp.h"
#include "apiut.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DeleteTGCPoint (int point, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->DeleteTGCPoint(point)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_AddTGCPoint(int point, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->AddTGCPoint(point)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_AddTGCPointTime (float time, float gain, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->AddTGCPointTime(time, gain)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_AddTGCPointDistance (float distance, float gain, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->AddTGCPointDistance(distance, gain)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadVirtualChannel_TGCSlopeDistance (float start_point_distance, float start_gain, float end_gain, float width_distance, float slope, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->LoadTGCSlopeDistance(start_point_distance, start_gain, end_gain, width_distance, slope)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCSlopeDistance (float start_point_distance, float start_gain, float end_gain, float width_distance, float slope, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCSlopeDistance(start_point_distance, start_gain, end_gain, width_distance, slope)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCPoint(float *time, float *gain, int point, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->GetTGCPoint(time, gain, point)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetTGCPointGain(int point, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCPointGain(point);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetTGCPointTime(int point, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCPointTime(point);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetTGCPointDistance(int point, int id_vch)
{
float result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->GetTGCPointDistance(point)) < 0)
      return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadVirtualChannel_TGCTime(float *time, float *gain, unsigned short n_points, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->LoadTGCTime(time, gain, n_points)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCTime(float *time, float *gain, unsigned short n_points, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCTime(time, gain, n_points)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadVirtualChannel_TGCOffsetGain (float data, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->LoadTGCOffsetGain(data)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCOffsetGain (float data, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCOffsetGain(data)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadVirtualChannel_TGCExtended (bool extended_start, bool extended_end, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->LoadTGCExtended(extended_start, extended_end)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCExtended (bool extended_start, bool extended_end, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCExtended(extended_start, extended_end)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCSlopeExtendedStartGain (int data, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   if ((result = gb_virtual_channel[id_vch]->SetTGCSlopeExtendedStartGain(data)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCSlopeExtendedEndGain (int data, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   if ((result = gb_virtual_channel[id_vch]->SetTGCSlopeExtendedEndGain(data)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCSlopeExtendedStartGain (int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   if ((result = gb_virtual_channel[id_vch]->GetTGCSlopeExtendedStartGain()) < 0)
      return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCSlopeExtendedEndGain (int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   if ((result = gb_virtual_channel[id_vch]->GetTGCSlopeExtendedEndGain()) < 0)
      return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadVirtualChannel_TGCPointDistance (float distance, float gain, int point, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->LoadTGCPointDistance(distance, gain, point)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCPointDistance (float distance, float gain, int point, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   if ((result = gb_virtual_channel[id_vch]->LoadTGCPointDistance(distance, gain, point)) < 0) return RLOG(result);
   if ((result = UT_PRG()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadVirtualChannel_TGCPointTime (float time, float gain, int point, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->LoadTGCPointTime(time, gain, point)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCPointTime (float time, float gain, int point, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCPointTime(time, gain, point)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadVirtualChannel_TGCDistance (float *distance, float *gain, unsigned short n_points, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->LoadTGCDistance(distance, gain, n_points)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCDistance (float *distance, float *gain, unsigned short n_points, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCDistance(distance, gain, n_points)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_TGCReset (int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->ResetTGC()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadVirtualChannel_TGCEnabled (int data, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->LoadTGCEnabled(data)) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCEnable (int data, int id_vch)
{
int result;
float gain;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCEnabled(data)) < 0) return RLOG(result);
   if ((gain = UT_GetGain(id_vch)) < 0) return RLOG(gain);
   if ((result = UT_SetGain(gain, id_vch)) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCEnable (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCEnabled();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSwTGCEnabled (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetSwTGCEnabled();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCType (int data, int id_vch)
{
int result;
float gain;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->LoadTGCType(data)) < 0) return RLOG(result);
   if ((gain = UT_GetGain(id_vch)) < 0) return RLOG(gain);
   if ((result = UT_SetGain(gain, id_vch)) < 0) return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCType (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCType();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *UT_GetPtrTGCdBGain(int *n_points, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return NULL;
   }
   return gb_virtual_channel[id_vch]->GetPtrTGCdBGain(n_points);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *UT_GetPtrHwTGC_StepsTime(int *n_points, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return NULL;
   }
   return gb_virtual_channel[id_vch]->GetPtrHwTGC_StepsTime(n_points);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *UT_GetPtrTGCTime(int *n_points, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return NULL;
   }
   return gb_virtual_channel[id_vch]->GetPtrTGCTime(n_points);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *UT_GetPtrPointsTGCTime(int *n_points, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return NULL;
   }
   return gb_virtual_channel[id_vch]->GetPtrPointsTGCTime(n_points);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *UT_GetPtrSlopeTGCTime(int *n_points, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return NULL;
   }
   return gb_virtual_channel[id_vch]->GetPtrSlopeTGCTime(n_points);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *UT_GetPtrTGCdBGainInterpolated(int *n_points, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return NULL;
   }
   return gb_virtual_channel[id_vch]->GetPtrTGCdBGainInterpolated(n_points);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *UT_GetPtrTGCLinearGainInterpolated(int *n_points, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return NULL;
   }
   return gb_virtual_channel[id_vch]->GetPtrTGCLinearGainInterpolated(n_points);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCLinearGainInterpolated (  vector<float> &tgc,
                                                      float *hw_offset_lin_gain,
                                                      int *tgc_start_sample,
                                                      int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCLinearGainInterpolated ( tgc,
                                                                     hw_offset_lin_gain,
                                                                     tgc_start_sample);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *UT_GetPtrTGCTimeInterpolated(int *n_points, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return NULL;
   }
   return gb_virtual_channel[id_vch]->GetTGCPtrTimeInterpolated(n_points);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCLinkedEchoStartDistance(float data, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCLinkedEchoStartDistance(data)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCLinkedEchoStartEnable(int enabled, int eco_start_gate, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCLinkedEchoStartEnable(enabled, eco_start_gate)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// ----------------------------------------------------------------------------
int UT_GetPointsTGCSize(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetPointsTGCSize();
}
// -----------------------------------------------------------------------------
/**

*/
// ----------------------------------------------------------------------------
int UT_GetSlopeTGCSize(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetSlopeTGCSize();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGC(float *time, float *gain, int length, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGC(time, gain, length);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetPointsTGCGain(float *gain, int mem_size, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetPointsTGCGain(gain, mem_size);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSlopeTGCGain(float *gain, int mem_size, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetSlopeTGCGain(gain, mem_size);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetPointsTGCTime(float *time, int mem_size, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetPointsTGCTime (time, mem_size);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSlopeTGCTime(float *time, int mem_size, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetSlopeTGCTime (time, mem_size);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetPointsTGCDistance(float *distance, int mem_size, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetPointsTGCDistance (distance, mem_size);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSlopeTGCDistance(float *distance, int mem_size, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetSlopeTGCDistance (distance, mem_size);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCPointsStartExtended(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return 0;
   }
   return gb_virtual_channel[id_vch]->GetTGCExtendedStartPoint() ? 1 : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCPointsEndExtended(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
   {
      ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
      return false;
   }
   return gb_virtual_channel[id_vch]->GetTGCExtendedEndPoint() ? 1 : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetTGCOffsetGain(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCOffsetGain();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCEntryPoint(float *entry_point_tof, int n_lines, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCEntryPoint(entry_point_tof, n_lines)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCPointsStartPointDistance(float *distance, float *gain, int id_vch)    
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->GetTGCStartPointDistance(distance, gain)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetPointsTGCStartPointDistance(float *distance, float *gain, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->GetPointsTGCStartPointDistance(distance, gain)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCSlopeStartPointDistance(float *distance, float *gain, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->GetSlopeTGCStartPointDistance(distance, gain)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetTGCLinkedEchoStartDistance(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCLinkedEchoStartDistance();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetTGCSlope(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCSlope();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetTGCSlopeEndGain(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCSlopeEndGain();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCLinkedEchoStartEnable(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCLinkedEchoStartEnabled();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCLinkedEchoStartGate(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCLinkedEchoStartGate();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCConfigType(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCConfigType();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetTGCWidthDistance(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetTGCWidthDistance();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCConfigType(int data, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SET_TGC_ConfigType(data)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetPointsTGCCurveDistance (float *distance, float *gain, int mem_size, int id_vch)
{
int result, tgc_size;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->GetPointsTGCDistance(distance, mem_size)) < 0)
      return RLOG(result);
   tgc_size = result;
   if ((result = gb_virtual_channel[id_vch]->GetPointsTGCGain(gain, mem_size)) < 0)
      return RLOG(result);
   if (result != tgc_size) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   return tgc_size;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSlopeTGCCurveDistance (float *distance, float *gain, int mem_size, int id_vch)
{
int result, tgc_size;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->GetSlopeTGCDistance(distance, mem_size)) < 0)
      return RLOG(result);
   tgc_size = result;
   if ((result = gb_virtual_channel[id_vch]->GetSlopeTGCGain(gain, mem_size)) < 0)
      return RLOG(result);
   if (result != tgc_size) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   return tgc_size;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTGCCurveDistance (float *distance, float *gain, unsigned short n_points, int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->SetTGCDistance(distance, gain, n_points)) < 0)
      return RLOG(result);
   //BufDSP_UpdateConfig(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCInterpolatedPointsDistance(float* distance, float* gain, int mem_size, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->GET_TGCInterpolatedPointsDistance(distance, gain, mem_size);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCSoftwareEnabled(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetSwTGCEnabled();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCHardwareEnabled(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GetHwTGCEnabled();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCInterpolatedPointsNumber(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->GET_TGCInterpolatedPointsNumber();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCInterpolatedPointsTime(float* time, float* gain, int mem_size, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   return gb_virtual_channel[id_vch]->GET_TGCInterpolatedPointsTime(time, gain, mem_size);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCPtoCfgPointsTime(float* time, float* gain, int size_data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GET_TGCPtoCfgPointsTime(time, gain, size_data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCPtoCfgPointsDistance(float* distance, float* gain, int size_data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GET_TGCPtoCfgPointsDistance(distance, gain, size_data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCPointsDistance(float* distance, float* gain, int length, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GET_TGCPointsDistance(distance, gain, length);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCPointsTime(float* time, float* gain, int length, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   return gb_virtual_channel[id_vch]->GET_TGCPointsTime(time, gain, length);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTGCPtos_PointsNumber(int id_vch)
{
   int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

   if ((result = gb_virtual_channel[id_vch]->GET_TGC_PTOS_PointsNumber()) < 0) return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_TGCPrintFileConfig(char* file)
{
   int i;
   FILE* f = NULL;
   time_t t;

   if ((f = fopen(file, "wt")) == NULL) return ELOG(charEUT_FILE, EUT_FILE);

   time(&t);
   fprintf(f, "\nDifraScope/AirScope TCG Curve Parameters - %s", ctime(&t));
   fprintf(f, "\n-------------------------------------------------------------");
   for (i = 0; i < gb_virtual_channel.size(); i++)
      gb_virtual_channel[i]->TGCPrintFileConfig(f);

   fclose(f);
   return EUT_NONE;
}







