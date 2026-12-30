// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_log.h"
#include "log.h"
#include "apiut.h"
#include "utils.h"
#include "c_buffer_scan.h"
#include "dsp_error_code.h"
#include "buffer_error_code.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CLOG class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CLOG::CLOG (T_VCH_ConfigData *vch)
{
   this->vch_ = vch;
   this->enabled_ = false;
   this->linear_range_ = Round32((float)pow(2, 15));
   SetDynamicRange(20 * log10((float)1. / (float)linear_range_));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CLOG::~CLOG()
{
   conversion_table_.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CLOG::SetVCHConfig(T_VCH_ConfigData* vch)
{
   vch_ = vch;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CLOG::SetDynamicRange (float data)
{
int i;
float db;

   if (dynamic_range_ != data)
   {
      this->dynamic_range_ = data;
      if (this->dynamic_range_ < ST_MIN_DynamicRange)
         this->dynamic_range_ = ST_MIN_DynamicRange;
   }
   conversion_table_.resize(linear_range_ + 1);
   conversion_table_[0] = Round16(dynamic_range_ * 10);
   for (i=1; i<conversion_table_.size(); i++)
   {
      db = (float)20. * log10((float)i / (float)linear_range_);
      if (db < dynamic_range_) db = dynamic_range_;
      conversion_table_[i] = Round16(db * 10);
   }
   return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CLOG::UpdateConfig(void)
{
    if (enabled_)
    {
        if (vch_->acq_mode == 0 || vch_->rectified > 0) this->linear_range_ = SHRT_MAX;
        else this->linear_range_ = USHRT_MAX;
        SetDynamicRange(20 * log10((float)1. / (float)linear_range_));
    }
    return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CLOG::Enabled(bool data)
{
    enabled_ = data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CLOG::WriteData (   unsigned short *data_in,
                        short int *data_out,
                        unsigned long n_data)
{
unsigned short data;
short int db;
unsigned long i;

   if (data_in != NULL && data_out != NULL)
   {
      for (i=0; i<n_data; i++)
      {
         data = (unsigned short)data_in[i];
         if (data > linear_range_) data = linear_range_;
         if (data < 0) ELOG("warnning", -1);
         if (data >= conversion_table_.size()) ELOG("warnning", -1);
         db = conversion_table_[data];
         data_out[i] = db;
      }
   }
   return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CLOG::Get(short int* data_in, short int* data_out, unsigned long n_data, unsigned long n_samples, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
   unsigned long i_trg, i_aux, i_sample, i_buf;
   short int data_short;
   unsigned short data_ushort;

   if (vch_ != NULL && vch_->acq_mode == 1)
   {
      if (progress_auxiliar != NULL) (*progress_auxiliar) = 0;
      for (i_aux = i_buf = 0; i_aux < n_lines_aux; i_aux++)
      {
         if (progress_trigger != NULL) (*progress_trigger) = 0;
         for (i_trg = 0; i_trg < n_lines_trg; i_trg++)
         {
            for (i_sample = 0; i_sample < n_samples && i_buf < n_data; i_sample++, i_buf++)
            {
               data_ushort = data_in[i_buf];
               if (data_ushort > linear_range_) data_ushort = linear_range_;
               if (data_ushort < conversion_table_.size()) data_out[i_buf] = conversion_table_[data_ushort];
            }
            if (progress_trigger != NULL) (*progress_trigger)++;
         }
         if (progress_auxiliar != NULL) (*progress_auxiliar)++;
      }

      for (i_sample = 0; i_sample < n_samples; i_sample++)
      {
         data_ushort = data_in[i_sample];
         if (data_ushort > linear_range_) data_ushort = linear_range_;
         if (data_ushort < conversion_table_.size()) data_out[i_sample] = conversion_table_[data_ushort];
      }
   }
   else
   {
      if (progress_auxiliar != NULL) (*progress_auxiliar) = 0;
      for (i_aux = i_buf = 0; i_aux < n_lines_aux; i_aux++)
      {
         if (progress_trigger != NULL) (*progress_trigger) = 0;
         for (i_trg = 0; i_trg < n_lines_trg; i_trg++)
         {
            for (i_sample = 0; i_sample < n_samples && i_buf < n_data; i_sample++, i_buf++)
            {
               data_short = data_in[i_buf];
               if (data_short == SHRT_MIN) data_short = SHRT_MAX;
               else data_short = data_short < 0 ? data_short * -1 : data_short;
               if (data_short > linear_range_) data_short = linear_range_;
               if (data_short < conversion_table_.size()) data_out[i_buf] = conversion_table_[data_short];
            }
            if (progress_trigger != NULL) (*progress_trigger)++;
         }
         if (progress_auxiliar != NULL) (*progress_auxiliar)++;
      }
   }
   return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CLOG::Get(short int* data_in, short int* data_out, unsigned long n_samples)
{
   unsigned long i_sample;
   short int data_short;
   unsigned short data_ushort;

   if (vch_ != NULL && vch_->acq_mode == 1)
   {
      for (i_sample = 0; i_sample < n_samples; i_sample++)
      {
         data_ushort = data_in[i_sample];
         if (data_ushort > linear_range_) data_ushort = linear_range_;
         if (data_ushort < conversion_table_.size()) data_out[i_sample] = conversion_table_[data_ushort];
      }
   }
   else
   {
      for (i_sample = 0; i_sample < n_samples; i_sample++)
      {
         data_short = data_in[i_sample];
         if (data_short <= SHRT_MIN) data_short = SHRT_MAX;
         else data_short = data_short < 0 ? data_short * -1 : data_short;
         if (data_short > linear_range_) data_short = linear_range_;
         if (data_short < conversion_table_.size()) data_out[i_sample] = conversion_table_[data_short];
      }
   }
   return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int CLOG::GetPeak(short int data_in, short int position)
{
   short int result = data_in;
   short int data_short;
   unsigned short data_ushort;

   if (vch_ != NULL && vch_->acq_mode == 1)
   {
      data_ushort = data_in;
      if (data_ushort > linear_range_) data_ushort = linear_range_;
      if (data_ushort < conversion_table_.size()) result = conversion_table_[data_ushort];
   }
   else
   {
      data_short = data_in;
      if (data_short <= SHRT_MIN) data_short = SHRT_MAX;
      else data_short = data_short < 0 ? data_short * -1 : data_short;
      if (data_short > linear_range_) data_short = linear_range_;
      if (data_short < conversion_table_.size()) result = conversion_table_[data_short];
   }
   return result;
}



