// -----------------------------------------------------------------------------
/**
 @file ctgc_sw.cpp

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

#include "c_tgc_sw.h"
#include "c_tgc.h"
#include "tgc_error_code.h"
#include "log.h"
#include "utils.h"

using namespace std;

// _____________________________________________________________________________
// ------ CTGC_SW class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CTGC_SW::CTGC_SW (float min_gain, float max_gain, int ch)
   : CTGC ( min_gain,
            max_gain,
            (float)0.02,
            (float)0.02,
            (float)0.02,
            20478)
{
//   this->hw_offset_db_gain_ = 0;
//   this->hw_offset_lin_gain_ = 1;
   this->enabled_ = false;
   CTGC::Reset(20);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CTGC_SW::~CTGC_SW()
{
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_SW::SetAcquisition (float acq_start_time, float acq_end_time, unsigned short n_samples)
{
int result;

   acq_start_time_ = acq_start_time;
   acq_end_time_ = acq_end_time;
//   if ((result = CTGC::SetAcqTime (acq_start_time, acq_end_time)) < 0)
//      return RLOG(result);
   if (n_samples > 0)
   {
//      time_step_ = (acq_end_time - acq_start_time) / ((float)2. * n_samples);
//      time_step_ = (float)2. *  (acq_end_time - acq_start_time) / n_samples;
      time_step_ = (acq_end_time - acq_start_time) / n_samples;
      if (time_step_ == 0) time_step_ = (float)0.1;
      time_step_min_ = time_step_;
      time_step_max_ = time_step_;
      if ((result = CTGC::Set()) < 0) return RLOG(result);
   }
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_SW::GetLinearGainInterpolated (  vector<float> &tgc,
                                          int *tgc_start_sample,
                                          int *tgc_end_sample,
                                          float *hw_offset_lin_gain)
{
int i, result;

   if ((result = CTGC::GetLinearGainInterpolated(tgc)) < 0) return RLOG(result);
   if (tgc_start_sample != NULL)
   {
      for ( (*tgc_start_sample) = 0,
            i = 0;
               i < tgc.size() &&
               tgc[i] == 1;
                  i++,
                  (*tgc_start_sample)++);
   }
   if (tgc_end_sample != NULL)
   {
      for ( (*tgc_end_sample) = 0,
            i = (int)tgc.size() - 1;
               i >= 0 &&
               tgc[i] == 1;
                  i--,
                  (*tgc_end_sample)--);
   }
//   if (hw_offset_lin_gain != NULL) *hw_offset_lin_gain = hw_offset_lin_gain_;
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_SW::SetSlope ( float start_point_time,
                        float start_gain,
                        float end_gain,
                        float width_time,
                        float slope)
{
int result;


//   hw_offset_db_gain_ = start_gain;
//   hw_offset_lin_gain_ = dB2Linear(start_gain);
//   start_gain = 0;
   if ((result = CTGC::SetSlope (   start_point_time,
                                    start_gain,
                                    end_gain,
                                    width_time,
                                    slope)) < 0)
      return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CTGC_SW::PrintFileConfig (FILE *f)
{
   if (f != NULL)
   {

      if (enabled_) fprintf (f, "\r\n\r\n    -> SW TCG Curve Parameters.- (ENABLED)\r\n");
      else fprintf (f, "\r\n\r\n    -> SW TCG Curve Parameters.- (DISABLED)\r\n");

      CTGC::PrintFileConfig(f);
      fprintf(f, "\r\n");
   }
}

