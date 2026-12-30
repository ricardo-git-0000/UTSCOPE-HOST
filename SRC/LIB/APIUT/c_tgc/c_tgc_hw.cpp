// -----------------------------------------------------------------------------
/**
 @file c_tgc_hw.cpp

 @brief Este archivo contiene la implementación de las funciones de configuración
 de la curva TGC, para los sistemas SITAU.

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

#include <limits>
#include <math.h>
#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_tgc_hw.h"
#include "c_tgc.h"
#include "tgc_error_code.h"
#include "log.h"
#include "utils.h"
#include "hwdsc_calc.h"
#include "hwdsc_set.h"
#include "hwdsc_load.h"
#include "hwdsc_reg_ch.h"

using namespace std;

// _____________________________________________________________________________
// ------ CTGC_HW class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CTGC_HW::CTGC_HW (   float min_gain,
                     float max_gain,
                     float time_step_min,
                     float time_step_max,
                     float time_step,
                     int max_point,
                     int ch)
   : CTGC ( min_gain,
            max_gain,
            time_step_min,
            time_step_max,
            time_step,
            max_point)
{
   ch_ = ch;
   cfg_.gain_register.clear();
   cfg_.atce = 0;
   cfg_.atc_step_time;
//   cfg_.atc_addr_start;
//   cfg_.atc_addr_end;
   cfg_.atc_static_steps;
   cfg_.static_analog_gain;
   cfg_.static_digital_gain;
   cfg_.pclk = 100; // ns
   offset_analog_start_steps_ = 0;// 8;
   offset_digital_start_steps_ = 0;// 6;//4;//8;
   config_type_ = TGC_POINTS;
   CTGC_HW::Reset(20);
   GetHardwareConfig();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CTGC_HW::~CTGC_HW()
{
//   this->Clear();
};
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CTGC_HW::Clear(void)
{
   cfg_.gain_register.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::HardwareConfig (void)
{
int result;

   if ((result = GetHardwareConfig()) < 0) return RLOG(result);
   if ((result = DSC_LoadTGC (cfg_.gain_register, cfg_.atce, cfg_.atc_step_time, cfg_.atc_static_steps, cfg_.static_analog_gain, cfg_.static_digital_gain, ch_)) < 0)
      return RLOG(result);

   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::GetHardwareConfig (void)
{
float *ptr_tgc = NULL, *ptr_tgc_time = NULL, *ptr_tgc_gain = NULL;
int i, j, result, n_points, data_int, n_gain_points, n_time_points;
unsigned short data_ushort, digital_gain;
unsigned char analog_gain, last_analog_gain, *ptr_uchar = NULL;
bool digital;

   if ((ptr_tgc = CTGC::GetPtrdBGainInterpolated(&n_points)) == NULL)
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

   if ((ptr_tgc_gain = CTGC::GetPtrdBGain(&n_gain_points)) == NULL)
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

   if ((ptr_tgc_time = CTGC::GetPtrTime(&n_time_points)) == NULL)
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

   if (CTGC::tgc_interpolated_inc_ <= 0 || n_points <= 0)
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

	if (CTGC::tgc_interpolated_inc_ < CTGC::time_step_min_)
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

	if (CTGC::tgc_interpolated_inc_ > CTGC::time_step_max_)
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

	cfg_.atc_step_time = Round16u(CTGC::tgc_interpolated_inc_ * 1000 / cfg_.pclk);
   cfg_.atce = CTGC::enabled_ ? 1 : 0;
   cfg_.atc_static_steps = 0;
   cfg_.static_digital_gain = 64;
   cfg_.gain_register.clear();

   hw_time_.clear();
   for (i=0; i<n_time_points; i++)
   {
      data_int = Round32(ptr_tgc_time[i] / time_step_min_);
      hw_time_.push_back((float)(data_int) * (float)time_step_min_);
   }

   if ((result = DSC_TGCGainToRegisters(ptr_tgc[0], &analog_gain, &digital_gain)) < 0)
      return RLOG(result);
   last_analog_gain = analog_gain > 254 ? 254 : analog_gain;
   cfg_.static_analog_gain = analog_gain;
   cfg_.static_digital_gain = digital_gain;

	for (digital=false,i=1; i < n_points && i<max_point_; i++)
	{
      if ((result = DSC_TGCGainToRegisters(ptr_tgc[i], &analog_gain, &digital_gain)) < 0)
         return RLOG(result);
      if (i > offset_analog_start_steps_ || analog_gain == 0xFF)
      {
         if (analog_gain == 0xFF)
         {
            if (!digital)
            {
               cfg_.gain_register.push_back(analog_gain);
               if ((int)cfg_.gain_register.size()%2 != 0)
                  cfg_.gain_register.push_back(analog_gain);

               for (j=0; i>1 && j<offset_digital_start_steps_; j++)
               {
                  data_ushort = 64;
                  ptr_uchar = (unsigned char *)&data_ushort;
                  cfg_.gain_register.push_back(ptr_uchar[1]);
                  cfg_.gain_register.push_back(ptr_uchar[0]);
               }
               digital = true;
            }
            ptr_uchar = (unsigned char *)&digital_gain;
            cfg_.gain_register.push_back(ptr_uchar[1]);
            cfg_.gain_register.push_back(ptr_uchar[0]);
         }
         else
         {
            if (digital)
            {
               digital_gain = 0;
               ptr_uchar = (unsigned char *)&digital_gain;
               cfg_.gain_register.push_back(ptr_uchar[1]);
               cfg_.gain_register.push_back(ptr_uchar[0]);
               digital = false;
            }
            cfg_.gain_register.push_back(analog_gain);
         }
         last_analog_gain = analog_gain;
      }
	}
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CTGC_HW::PrintFile (char *file)
//{
//   return ETGC_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CTGC_HW::SaveConfig (FILE *f)
//{
//   return ETGC_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CTGC_HW::LoadConfig (FILE *f)
//{
//   return ETGC_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::Enabled (bool data)
{
int result;

   if ((result = CTGC::Enabled(data)) < 0) return RLOG(result);
   if ((result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::Reset (float gain)
{
int result;

   if ((result = CTGC::Reset(gain)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::Set(void)
{
int result;

   if ((result = CTGC::Set()) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::Set (float *tgc_time, float *tgc_gain, unsigned short n_points)
{
int result;

   if ((result = CTGC::Set(tgc_time, tgc_gain, n_points)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::SetOffsetGain (float data)
{
int result;

   if ((result = CTGC::SetOffsetGain(data)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::SetSlope ( float start_point_time,
                     float start_gain,
                     float end_gain,
                     float width_time,
                     float slope)
{
int result;

   if ((result = CTGC::SetSlope (   start_point_time,
                                    start_gain,
                                    end_gain,
                                    width_time,
                                    slope)) < 0)
      return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::SetAttenuationCoefficient (float start_point_time, float start_gain, float attn_coefficient)
{
int result;

   if ((result = CTGC::SetAttenuationCoefficient(start_point_time, start_gain, attn_coefficient)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::SetPoint (float time, float gain, int point)
{
int result;

   if ((result = CTGC::SetPoint(time, gain, point)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::AddPoint(float time, float gain)
{
int result;

   if ((result = CTGC::AddPoint(time, gain)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::AddPoint(int point)
{
int result;

   if ((result = CTGC::AddPoint(point)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::DeletePoint(int point)
{
int result;

   if ((result = CTGC::DeletePoint(point)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::SetExtended (bool extended_start, bool extended_end)
{
int result;

   if ((result = CTGC::SetExtended(extended_start, extended_end)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::SetSlopeExtendedStartGain (int data)
{
int result;

   if ((result = CTGC::SetSlopeExtendedStartGain(data)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::SetSlopeExtendedEndGain (int data)
{
int result;

   if ((result = CTGC::SetSlopeExtendedEndGain(data)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::SetAcqTime (float acq_start_time, float acq_end_time)
{
int result;

   if ((result = CTGC::SetAcqTime(acq_start_time, acq_end_time)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::SetConfigType(int data)
{
int result;

   if ((result = CTGC::SetConfigType(data)) < 0) return RLOG(result);
   if (CTGC::enabled_ && (result = HardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CTGC_HW::PrintFileConfig (FILE *f)
{
int i;

   if (f != NULL)
   {
      if (enabled_) fprintf (f, "\r\n\r\n    -> HW TCG Curve Parameters (Channel %d).- (ENABLED)\r\n", ch_);
      else fprintf (f, "\r\n\r\n    -> HW TCG Curve Parameters (Channel %d).- (DISABLED)\r\n", ch_);

      fprintf(f, "\r\n       Clock Period:           %.2f us", cfg_.pclk);
      fprintf(f, "\r\n       ATCE:                   %d", cfg_.atce);
      fprintf(f, "\r\n       ATC_STEP_TIME:          %d", cfg_.atc_step_time);
//      fprintf(f, "\r\n       ATC_ADDR_START:         %d", cfg_.atc_addr_start);
//      fprintf(f, "\r\n       ATC_ADDR_END:           %d", cfg_.atc_addr_end);
      fprintf(f, "\r\n       ATC_STATIC_STEPS:       %d", cfg_.atc_static_steps);
      fprintf(f, "\r\n       STATIC_ANALOG_GAIN:     %d", cfg_.static_analog_gain);
      fprintf(f, "\r\n       STATIC_DIGITAL_GAIN:    %d", cfg_.static_digital_gain);
      fprintf(f, "\r\n       TCG Points Number:      %d", (int)cfg_.gain_register.size());
      fprintf(f, "\r\n       TCG Points (ADC Value): ");
      for (i=0; i<cfg_.gain_register.size(); i++)
         fprintf(f, "0x%02X ", cfg_.gain_register[i]);
      fprintf(f, "\r\n");

      CTGC::PrintFileConfig(f);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *CTGC_HW::GetPtrStepsTime (int *n_points)
{
float *result = NULL;

   if (n_points != NULL) *n_points = 0;
   if (hw_time_.size() > 0)
   {
      if (n_points != NULL) *n_points = (int)hw_time_.size();
      result = &hw_time_[0];
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_HW::CopyConfig (CTGC *src)
{
int result;

   if ((result = CTGC::CopyConfig(src)) < 0) return RLOG(result);
   if ((result = GetHardwareConfig()) < 0) return RLOG(result);
   return ETGC_NONE;
}






