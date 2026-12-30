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

#include "c_dsp_tgc.h"
#include "buffer_error_code.h"
#include "log.h"
#include "utils.h"
#include "ut_reg.h"
#include "ut_get.h"
#include "apiut.h"
#include "c_virtual_channel.h"
//#include "st_vch_tgc.h"

using namespace std;

// _____________________________________________________________________________
// ------ CDSP_TGC class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CDSP_TGC::CDSP_TGC (T_VCH_ConfigData *vch)
{
   this->vch_ = vch;
   this->enabled_ = false;
   this->tgc_start_sample_ = 0;
   this->tgc_end_sample_ = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CDSP_TGC::~CDSP_TGC()
{
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CDSP_TGC::SetVCHConfig(T_VCH_ConfigData* vch)
{
   vch_ = vch;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_TGC::UpdateConfig (void)
{
int result;

   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
   enabled_ = (vch_->tgc_enabled == 1 && vch_->tgc_type == 1);
   if (vch_->tgc_sw != NULL)
   {
      if ((result = vch_->tgc_sw->GetLinearGainInterpolated (gain_lin_interpolated_, &tgc_start_sample_, &tgc_end_sample_)) < 0)
         return RLOG(result);
   }
   else enabled_ = false;
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_TGC::Get (short int *ptr_data_in, short int *ptr_data_out, unsigned long n_samples, unsigned long n_ascan)
                     //unsigned long index_trg,
                     //unsigned long index_aux,
                     //int* signal_end,
                     //unsigned int* progress_trigger)
{
   int i_sample, i_ascan, i_image, i_tgc;
   float data_float, last_tgc = 1;

   if (vch_->tgc_enabled == 0) return EBUF_NONE;
   if (vch_ == NULL) return EBUF_NONE;

   if (ptr_data_in != NULL && ptr_data_out != NULL)
   {
      for (i_ascan = 0, i_image = 0; i_ascan < n_ascan; i_ascan++)
      {
         for (i_sample = 0, i_tgc = 0; i_sample < n_samples && i_tgc < gain_lin_interpolated_.size(); i_image++, i_sample++, i_tgc++)
         {
            if (ptr_data_in[i_image] != 0 && gain_lin_interpolated_[i_tgc] != 1)
            {
               if (vch_->acq_mode == 0 || vch_->sw_hilbert)
               {
                  data_float = ptr_data_in[i_image] * gain_lin_interpolated_[i_tgc];
                  ptr_data_out[i_image] = Round16(data_float);
               }
               else
               {
                  data_float = (unsigned short)ptr_data_in[i_image] * gain_lin_interpolated_[i_tgc];
                  ptr_data_out[i_image] = Round16u(data_float);
               }
            }
            else ptr_data_out[i_image] = ptr_data_in[i_image];
         }
         for (; i_sample < n_samples; i_image++, i_sample++) ptr_data_out[i_image] = ptr_data_in[i_image];
      }
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_TGC::Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples)
{
   int i_sample, i_image = 0, i_tgc;
   float data_float, last_tgc = 1;

   if (vch_->tgc_enabled == 0) return EBUF_NONE;
   if (vch_ == NULL) return EBUF_NONE;

   if (ptr_data_in != NULL && ptr_data_out != NULL)
   {
      for (i_sample = 0, i_tgc = 0; i_sample < n_samples && i_tgc < gain_lin_interpolated_.size(); i_image++, i_sample++, i_tgc++)
      {
         if (ptr_data_in[i_image] != 0 && gain_lin_interpolated_[i_tgc] != 1)
         {
            if (vch_->acq_mode == 0)
            {
               data_float = ptr_data_in[i_image] * gain_lin_interpolated_[i_tgc];
               ptr_data_out[i_image] = Round16(data_float);
            }
            else
            {
               data_float = (unsigned short)ptr_data_in[i_image] * gain_lin_interpolated_[i_tgc];
               ptr_data_out[i_image] = Round16u(data_float);
            }
         }
         else ptr_data_out[i_image] = ptr_data_in[i_image];
      }
      for (; i_sample < n_samples; i_image++, i_sample++) ptr_data_out[i_image] = ptr_data_in[i_image];
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int CDSP_TGC::GetPeak(short int data_in, int position)
{
   short int result = data_in;
   float data_float;

   if (vch_->tgc_enabled == 0) return EBUF_NONE;
   if (vch_ == NULL) return EBUF_NONE;
   if (position >= 0 && position < gain_lin_interpolated_.size() && data_in != 0 && gain_lin_interpolated_[position] != 1)
   {
      if (vch_->acq_mode == 0)
      {
         data_float = data_in * gain_lin_interpolated_[position];
         result = Round16(data_float);
      }
      else
      {
         data_float = (unsigned short)data_in * gain_lin_interpolated_[position];
         result = Round16u(data_float);
      }
   }
   return result;
}

