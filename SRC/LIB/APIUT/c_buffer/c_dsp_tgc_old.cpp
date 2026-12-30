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

#include "c_dsp_tgc_old.h"
#include "buffer_error_code.h"
#include "log.h"
#include "utils.h"
#include "ut_vch_tgc.h"
#include "apiut.h"

using namespace std;

// _____________________________________________________________________________
// ------ CDSP_TGC_OLD class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CDSP_TGC_OLD::CDSP_TGC_OLD (int id_vch)
{
   this->id_vch_ = id_vch;
   this->enabled_ = false;
//   this->n_lines_trg_ = 0;
//   this->n_lines_aux_ = 0;
   this->save_data_ = false;
   this->update_scan_data_ = true;
//   this->auxiliar_index_bscan_ = 0;
   this->acq_mode_ = 0;
//   this->tgc_start_sample_ = 0;
//   this->tgc_end_sample_ = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CDSP_TGC_OLD::~CDSP_TGC_OLD()
{
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_TGC_OLD::UpdateConfig (void)
{
int result, enable;

   if ((result = UT_GetAcqMode(id_vch_)) < 0) return RLOG(result);
   acq_mode_ = result;
   if ((enable = UT_GetSwTGCEnabled(id_vch_)) < 0) return RLOG(enable);
   if ((result = UT_GetTGCLinearGainInterpolated ( gain_lin_interpolated_,
                                                   NULL,
                                                   NULL,
                                                   id_vch_)) < 0)
      return RLOG(result);
   enabled_ = enable == 1 ? true : false;
//   if (vch_->tgc_sw != NULL)
//   {
//      if ((result = vch_->tgc_sw->GetLinearGainInterpolated (  gain_lin_interpolated_,
//                                                               &tgc_start_sample_,
//                                                               &tgc_end_sample_)) < 0)
//         return RLOG(result);
//   }
//   else enabled_ = false;
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_TGC_OLD::Get (short int *data, unsigned long n_data)
{
short int data_short;
int i_sample, i_tgc;
int max_signal = UT_RangeMaxSignalAmplitude_AScan(id_vch_);
int min_signal = UT_RangeMinSignalAmplitude_AScan(id_vch_);
float data_float;

   if (!enabled_) return EBUF_NONE;
   if (data != NULL && n_data > 0)
   {
      for ( i_sample = 0,
            i_tgc = 0;
               i_sample < n_data &&
               i_tgc < gain_lin_interpolated_.size();
                  i_sample++,
                  i_tgc++)
      {
         if (data[i_sample] !=0 && gain_lin_interpolated_[i_tgc] != 1)
         {
            data_float = data[i_sample] * gain_lin_interpolated_[i_tgc];
            data_short = Round16(data_float);
            if (acq_mode_ == 0) // RF
            {
               if (data_short < min_signal) data[i_sample] = min_signal;
               else if (data_short > max_signal) data[i_sample] = max_signal;
               else data[i_sample] = data_short;
            }
            else
            {
               if (data_short < 0) data[i_sample] = max_signal;
               else if (data_short > max_signal) data[i_sample] = max_signal;
               else data[i_sample] = data_short;
            }
         }
      }
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_TGC_OLD::Get (short int *data_in, unsigned long n_data_in, short int *data_out, unsigned long n_data_out)
{
short int data_short;
int i_sample, i_tgc;
int max_signal = UT_RangeMaxSignalAmplitude_AScan(id_vch_);
int min_signal = UT_RangeMinSignalAmplitude_AScan(id_vch_);
float data_float;

   if (!enabled_) return EBUF_NONE;
   if (data_in != NULL && n_data_in > 0 && data_out != NULL && n_data_out > 0)
   {
      for ( i_sample = 0,
            i_tgc = 0;
               i_sample < n_data_in &&
               i_sample < n_data_out &&
               i_tgc < gain_lin_interpolated_.size();
                  i_sample++,
                  i_tgc++)
      {
         if (data_in[i_sample] !=0 && gain_lin_interpolated_[i_tgc] != 1)
         {
            if (acq_mode_ == 1) // VIDEO
            {
               data_float = (unsigned short)data_in[i_sample] * gain_lin_interpolated_[i_tgc];
               data_short = Round16u(data_float);
               if ((unsigned short)data_short >= max_signal) data_out[i_sample] = (unsigned short)max_signal;
               else data_out[i_sample] = (unsigned short)data_short;
            }
            else
            {
               data_float = data_in[i_sample] * gain_lin_interpolated_[i_tgc];
               data_short = Round16(data_float);
               if (data_short < min_signal) data_out[i_sample] = min_signal;
               else if (data_short > max_signal) data_out[i_sample] = max_signal;
               else data_out[i_sample] = data_short;
            }
//            if (acq_mode_ == 0) // RF
//            {
//               data_short = Round16(data_float);
//               if (data_short < min_signal) data_out[i_sample] = min_signal;
//               else if (data_short > max_signal) data_out[i_sample] = max_signal;
//               else data_out[i_sample] = data_short;
//            }
//            else
//            {
//               data_short = Round16u(data_float);
////               if (data_short < 0) data_out[i_sample] = max_signal;
////               else
//               if ((unsigned short)data_short > max_signal) data_out[i_sample] = max_signal;
//               else data_out[i_sample] = data_short;
//            }
         }
         else data_out[i_sample] = data_in[i_sample];
      }
   }
   return EBUF_NONE;
}

