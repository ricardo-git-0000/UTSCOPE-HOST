// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <vcl.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_acq.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "apiut_dev.h"
#include "ut_reg.h"
#include "ut_error_code.h"
#include "log.h"
#if !defined(_MSC_VER)
   #include "usc.h"
#endif
#include "ctimer.h"
#include "ut_calc.h"
#include "ut_get.h"
#include "utils.h"
#include "ut_statistics.h"
#include "CFG_HW.h"
#include "hwdsc_config.h"
#include "c_log_file.h"
#include "hwdsc_reg_gb.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CBufferAcq class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CBufferAcq::CBufferAcq()
{
int i;

   auxiliar_encoder_start_ = false;
   auxiliar_encoder_wait_first_half_ = true;
   end_scan_ = false;
   app_end_scan_ = false;
   log_buffer_counter_ = false;
   flog_buffer_counter_ = NULL;
   logname_buffer_counter_ = "LogGetBufferCounter.txt";
   start_left_ = true;
   start_up_ = true;
   carriage_return_ = true;
   for (i=0; i<DSCHW_N_CHANNEL; i++) last_acq_counter_[i] = 0;
   min_index_trg_to_change_direction_ = 1;
   auxiliary_encoder_enabled_ = false;
   auxiliary_axis_enabled_ = false;
   encoder_aux_type_ = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferAcq::~CBufferAcq()
{
   DBG_FileClose();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferAcq::UpdateConfig (void)
{
int result, i, j, ch;//, gate;

   auxiliar_encoder_start_ = false;
   auxiliar_encoder_wait_first_half_ = true;
   hardware_type_ = UT_GetHardwareType();
   n_encoders_ = UT_RangeEncodersNumber();
   if ((n_ch_ = (int)gb_virtual_channel.size()) < 0) return ELOG(charEUT_CH, EUT_CH);

   if (n_ch_ != n_samples_.size()) n_samples_.resize(n_ch_);
   if (n_ch_ != acq_mode_.size()) acq_mode_.resize(n_ch_);
   for (ch=0; ch<n_ch_; ch++)
   {
      if((n_samples_[ch] = UT_GetAScanDataNumber(ch)) < 0) return RLOG(n_samples_[ch]);
      if((acq_mode_[ch] = UT_GetAcqMode(ch)) < 0) return RLOG(acq_mode_[ch]);
   }
   trigger_source_ = UT_GetTriggerSource();

	if ((encoder_trg_ = UT_GetEncoderTrigger()) < 0) return RLOG(encoder_trg_);

	if ((result = UT_GetScanLinesTrigger()) < 0) return RLOG(result);
	n_lines_trg_ = result;

   if ((encoder_trg_resolution_steps_ = UT_GetEncoderScanResolutionSteps(encoder_trg_)) <= 0)
      return RLOG(encoder_trg_resolution_steps_);

   if ((encoder_aux_type_ = UT_GetEncoderAuxiliarType()) == 0)
      encoder_aux_ = UT_GetEncoderValueAuxiliar();
   else encoder_aux_ = UT_GetEncoderIndexAuxiliar();

   if ((encoder_aux_resolution_steps_ = UT_GetEncoderAuxiliarScanResolutionSteps()) < 0)
      return RLOG(encoder_aux_resolution_steps_);

   if ((result = UT_GetScanLinesAuxiliar()) < 0) return RLOG(result);
   n_lines_aux_ = result;

   n_steps_trg_max_ = n_lines_trg_ * encoder_trg_resolution_steps_;
   out_of_end_line_ = 0;
   out_of_start_line_ = 0;

   if (n_ch_ != end_auxiliar_line_.size()) end_auxiliar_line_.resize(n_ch_);
   for (ch=0; ch<end_auxiliar_line_.size(); ch++) end_auxiliar_line_[ch] = false;

   if (n_ch_ != encoder_trg_inc_.size()) encoder_trg_inc_.resize(n_ch_);
   for (ch=0; ch<encoder_trg_inc_.size(); ch++) encoder_trg_inc_[ch] = true;

   if (n_ch_ != n_lines_trg_lost_.size()) n_lines_trg_lost_.resize(n_ch_);
   for (ch=0; ch<n_lines_trg_lost_.size(); ch++) n_lines_trg_lost_[ch] = 0;

   if (n_ch_ != index_sw_inc_.size()) index_sw_inc_.resize(n_ch_);
   for (ch=0; ch<index_sw_inc_.size(); ch++) index_sw_inc_[ch] = -1;

   if (n_ch_ != index_trg_change_direction_.size()) index_trg_change_direction_.resize(n_ch_);
   for (ch=0; ch<index_trg_change_direction_.size(); ch++) index_trg_change_direction_[ch] = 0;

   if (n_ch_ != encoder_trg_change_direction_.size()) encoder_trg_change_direction_.resize(n_ch_);
   for (ch=0; ch<encoder_trg_change_direction_.size(); ch++) encoder_trg_change_direction_[ch] = false;

   if (n_ch_ != offset_trg_one_direction_.size()) offset_trg_one_direction_.resize(n_ch_);
   for (ch=0; ch<offset_trg_one_direction_.size(); ch++) offset_trg_one_direction_[ch] = 0;

   if (n_ch_ != index_trg_last_.size()) index_trg_last_.resize(n_ch_);
   for (ch=0; ch<index_trg_last_.size(); ch++) index_trg_last_[ch] = 0;

   if (n_ch_ != index_aux_last_.size()) index_aux_last_.resize(n_ch_);
   for (ch=0; ch<index_aux_last_.size(); ch++) index_aux_last_[ch] = 0;

   if (n_ch_ != index_trg_.size()) index_trg_.resize(n_ch_);
   for (ch=0; ch<index_trg_.size(); ch++) index_trg_[ch] = 0;

   if (n_ch_ != index_aux_.size()) index_aux_.resize(n_ch_);
   for (ch=0; ch<index_aux_.size(); ch++) index_aux_[ch] = 0;

   if (n_ch_ != n_acq_trg_.size()) n_acq_trg_.resize(n_ch_);
   for (ch=0; ch<n_acq_trg_.size(); ch++) n_acq_trg_[ch] = 0;

   if (n_ch_ != n_acq_aux_.size()) n_acq_aux_.resize(n_ch_);
   for (ch=0; ch<n_acq_aux_.size(); ch++) n_acq_aux_[ch] = 0;

   if (n_ch_ != encoder_last_position_.size())
   {
      encoder_last_position_.resize(n_ch_);
      for (i=0; i<encoder_last_position_.size(); i++) encoder_last_position_[i].resize(n_encoders_);
   }
   for (i=0; i<encoder_last_position_.size(); i++)
   {
      for (j=0; j<encoder_last_position_[i].size(); j++) encoder_last_position_[i][j] = 0;
   }

   if (n_ch_ != encoder_last_index_.size())
   {
      encoder_last_index_.resize(n_ch_);
      for (i=0; i<encoder_last_index_.size(); i++) encoder_last_index_[i].resize(n_encoders_);
   }
   for (i=0; i<encoder_last_index_.size(); i++)
   {
      for (j=0; j<encoder_last_index_[i].size(); j++) encoder_last_index_[i][j] = 0;
   }

   if (n_ch_ != encoder_last_index_encoder_value_.size())
   {
       encoder_last_index_encoder_value_.resize(n_ch_);
       for (i = 0; i < encoder_last_index_encoder_value_.size(); i++) encoder_last_index_encoder_value_[i].resize(n_encoders_);
   }
   for (i = 0; i < encoder_last_index_encoder_value_.size(); i++)
   {
       for (j = 0; j < encoder_last_index_encoder_value_[i].size(); j++) encoder_last_index_encoder_value_[i][j] = -1;
   }

   if (n_ch_ != encoder_index_error_.size())
   {
       encoder_index_error_.resize(n_ch_);
       for (i = 0; i < encoder_index_error_.size(); i++) encoder_index_error_[i].resize(n_encoders_);
   }
   for (i = 0; i < encoder_index_error_.size(); i++)
   {
       for (j = 0; j < encoder_index_error_[i].size(); j++) encoder_index_error_[i][j] = 0;
   }

   for (i=0; i<encoder_sign_.size(); i++)
   {
      if (abs((encoder_sign_[i] = UT_GetEncoderSign(i))) > 1) return RLOG(encoder_sign_[i]);
   }
   end_scan_ = false;
   app_end_scan_ = false;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferAcq::GetNoEncoder_AcqIndex(CAcqData* acq_data, int ch, unsigned long* index_trigger, unsigned long* index_auxiliar)
{
    int result = EUT_NONE, index_aux_inc;
    int diff_encoder_trg_index = 0;//diff_acq_counter
    long diff_encoder_aux = 0, diff_encoder_trg = 0;
    char str[255];
    div_t d;

    if (acq_data == NULL) return ELOG(charEUT_PtrAccess_NULL, EUT_PtrAccess_NULL);
    if (trigger_source_ == CBufferAcq_TRG_SCAN_ENCODER) return EUT_NONE;
    if (acq_data->encoder_value.size() == 0) return EUT_NONE;
    if (acq_data->encoder_value.size() < (unsigned long)encoder_trg_) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (acq_data->encoder_value.size() < (unsigned long)encoder_aux_) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (acq_data->encoder_index.size() < (unsigned long)encoder_aux_) return ELOG(charEUT_ENCODER, EUT_ENCODER);

    if (last_acq_counter_[ch] != 0 && acq_data->acq_counter != 0 && trigger_source_ != CBufferAcq_TRG_SW && trigger_source_ != CBufferAcq_TRG_SCAN_SW)
    {
        if (acq_data->acq_counter == last_acq_counter_[ch]) return EUT_NONE;
        //diff_acq_counter = abs((long)(acq_data->acq_counter - last_acq_counter_[ch]));
        //if (diff_acq_counter != n_ch_)
        //{
        //    if (diff_acq_counter < 60000)
        //    {
        //        sprintf(str, "Channel %d: La diferencia entre índice de tramas no es 1 (diff %d): (recibido) %d - (anterior) %d",
        //            ch,
        //            acq_data->acq_counter - last_acq_counter_[ch],
        //            acq_data->acq_counter,
        //            last_acq_counter_[ch]);
        //        ELOG(str, -1);
        //    }
        //}
    }

    n_acq_trg_[ch]++;
    if (n_lines_aux_ > 1 && n_acq_aux_[ch] >= n_lines_aux_ - 1 && n_acq_trg_[ch] >= n_lines_trg_ - 1)
    {
        if (index_aux_[ch] < 0) index_aux_[ch] = 0;
        if (index_trg_[ch] < 0) index_trg_[ch] = 0;
        if (index_aux_[ch] >= n_lines_aux_) index_aux_[ch] = n_lines_aux_ - 1;
        if (index_trg_[ch] >= n_lines_trg_) index_trg_[ch] = n_lines_trg_ - 1;
        end_scan_ = true;
        app_end_scan_ = true;
    }

    last_acq_counter_[ch] = acq_data->acq_counter;
    if (log_buffer_counter_ && flog_buffer_counter_ != NULL) fprintf(flog_buffer_counter_, "%d ", acq_data->acq_counter);

    if (n_lines_aux_ > 1 && auxiliary_encoder_enabled_ && encoder_aux_resolution_steps_ > 0)
    {
        // *********************************************************************
        if (index_sw_inc_[ch] < 0)
        {
            if (start_left_)
            {
                index_sw_inc_[ch] = 1;
                index_trg_last_[ch] = index_trg_[ch] = 0;
            }
            else
            {
                index_sw_inc_[ch] = 0;
                index_trg_last_[ch] = index_trg_[ch] = n_lines_trg_ - 1;
            }
        }
        else if (index_sw_inc_[ch])
        {
            index_trg_[ch]++;
            if (index_trg_[ch] >= n_lines_trg_)
            {
                end_auxiliar_line_[ch] = true;
                index_trg_[ch] = n_lines_trg_ - 1;
                //if (carriage_return_ || n_lines_aux_ <= 1)
                //{
                //    index_trg_[ch] = n_lines_trg_ - 1;
                //}
                //else
                //{
                //    if (start_left_) index_trg_[ch] = n_lines_trg_ - 1; 
                //    else index_trg_[ch] = 0;
                //}
            }
        }
        else
        {
            if (index_trg_[ch] >= 0) index_trg_[ch]--;
            if (index_trg_[ch] < 0)
            {
                end_auxiliar_line_[ch] = true;
                index_trg_[ch] = 0;
                //if (carriage_return_ || n_lines_aux_ <= 1) index_trg_[ch] = 0;
                //else 
                //{
                //    if (start_left_) index_trg_[ch] = 0;
                //    else index_trg_[ch] = n_lines_trg_ - 1;
                //}
            }
        }


        //*************************************************************
        if (encoder_aux_type_ == 0)
        {
            diff_encoder_aux = acq_data->encoder_value[encoder_aux_] - encoder_last_position_[ch][encoder_aux_];
            index_aux_inc = diff_encoder_aux / encoder_aux_resolution_steps_;
        }
        else
        {
            diff_encoder_aux = acq_data->encoder_index[encoder_aux_] - encoder_last_index_[ch][encoder_aux_];
            index_aux_inc = diff_encoder_aux;
        }

        if (abs(index_aux_inc) > 0)
        {
            if (encoder_aux_type_ == 0)
            {
                d = div((int)acq_data->encoder_value[encoder_aux_], encoder_aux_resolution_steps_);
                index_aux_[ch] = d.quot;// acq_data->encoder_value[encoder_aux_] / encoder_aux_resolution_steps_);
                encoder_last_position_[ch][encoder_aux_] = d.quot * encoder_aux_resolution_steps_;
                //index_aux_[ch] = Round32((float)acq_data->encoder_value[encoder_aux_] / (float)encoder_aux_resolution_steps_);
            }
            else
            {
                encoder_last_index_[ch][encoder_aux_] = acq_data->encoder_index[encoder_aux_];
                index_aux_[ch] = acq_data->encoder_index[encoder_aux_];
            }
            if (index_aux_[ch] < 0) index_aux_[ch] = 0;
            if (index_aux_[ch] >= n_lines_aux_)
            {
                index_aux_[ch] = n_lines_aux_ - 1;
                end_auxiliar_line_[ch] = true;
                end_scan_ = true;
                app_end_scan_ = true;
            }
            if (index_aux_[ch] != index_aux_last_[ch])
            {
                end_auxiliar_line_[ch] = true;
                index_aux_last_[ch] = index_aux_[ch];
                if (!carriage_return_)
                {
                    offset_trg_one_direction_[ch] += index_trg_[ch];
                    if (start_left_) index_trg_[ch] = 0;
                    else index_trg_[ch] = n_lines_trg_ - 1;
                    acq_data->encoder_value[encoder_trg_] = 0;
                }
                else index_sw_inc_[ch] = index_sw_inc_[ch] == 1 ? 0 : 1;
            }
        }
    }
    else
    {
        if (index_sw_inc_[ch] < 0)
        {
            if (start_left_)
            {
                index_sw_inc_[ch] = 1;
                index_trg_last_[ch] = index_trg_[ch] = 0;
                if (start_up_) index_aux_last_[ch] = index_aux_[ch] = 0;
                else index_aux_last_[ch] = index_aux_[ch] = n_lines_aux_ - 1;
            }
            else
            {
                index_sw_inc_[ch] = 0;
                index_trg_last_[ch] = index_trg_[ch] = n_lines_trg_ - 1;
                if (start_up_) index_aux_last_[ch] = index_aux_[ch] = 0;
                else index_aux_last_[ch] = index_aux_[ch] = n_lines_aux_ - 1;
            }
        }
        else if (index_sw_inc_[ch])
        {
            index_trg_[ch]++;
            if (index_trg_[ch] >= n_lines_trg_)
            {
                end_auxiliar_line_[ch] = true;
                if (carriage_return_ || n_lines_aux_ <= 1)
                {
                    index_trg_[ch] = n_lines_trg_ - 1;
                    if (n_lines_aux_ > 1) index_sw_inc_[ch] = 0;
                }
                else
                {
                    index_trg_[ch] = 0;
                    if (n_lines_aux_ > 1)
                    {
                        if (start_left_) index_sw_inc_[ch] = 1;
                        else index_sw_inc_[ch] = 0;
                    }
                }
                if (n_lines_aux_ > 1 && !auxiliary_encoder_enabled_)
                {
                    if (start_up_)
                    {
                        index_aux_[ch]++;
                        n_acq_aux_[ch]++;
                        if (index_aux_[ch] >= n_lines_aux_)
                        {
                            index_aux_[ch] = n_lines_aux_ - 1;
                            end_scan_ = true;
                            app_end_scan_ = true;
                        }
                        n_acq_trg_[ch] = 0;
                    }
                    else
                    {
                        index_aux_[ch]--;
                        n_acq_aux_[ch]++;
                        if (index_aux_[ch] < 0)
                        {
                            index_aux_[ch] = 0;
                            end_scan_ = true;
                            app_end_scan_ = true;
                        }
                        n_acq_trg_[ch] = 0;
                    }
                }
                else if (trigger_source_ != CBufferAcq_TRG_SW && trigger_source_ != CBufferAcq_TRG_SCAN_PRF && trigger_source_ != CBufferAcq_TRG_SCAN_SW)
                {
                    end_scan_ = true;
                    app_end_scan_ = true;
                }
            }
        }
        else
        {
            if (index_trg_[ch] >= 0) index_trg_[ch]--;
            if (index_trg_[ch] < 0)
            {
                end_auxiliar_line_[ch] = true;
                if (carriage_return_ || n_lines_aux_ <= 1)
                {
                    index_trg_[ch] = 0;
                    if (n_lines_aux_ > 1) index_sw_inc_[ch] = 1;
                }
                else
                {
                    index_trg_[ch] = n_lines_trg_ - 1;
                    if (n_lines_aux_ > 1)
                    {
                        if (start_left_) index_sw_inc_[ch] = 1;
                        else index_sw_inc_[ch] = 0;
                    }
                }
                if (n_lines_aux_ > 1 && !auxiliary_encoder_enabled_)
                {
                    if (start_up_)
                    {
                        index_aux_[ch]++;
                        n_acq_aux_[ch]++;
                        if (index_aux_[ch] >= n_lines_aux_)
                        {
                            index_aux_[ch] = n_lines_aux_ - 1;
                            end_scan_ = true;
                            app_end_scan_ = true;
                        }
                        n_acq_trg_[ch] = 0;
                    }
                    else
                    {
                        index_aux_[ch]--;
                        n_acq_aux_[ch]++;
                        if (index_aux_[ch] < 0)
                        {
                            index_aux_[ch] = 0;
                            end_scan_ = true;
                            app_end_scan_ = true;
                        }
                        n_acq_trg_[ch] = 0;
                    }
                }
                else if (trigger_source_ != CBufferAcq_TRG_SW)
                {
                    end_scan_ = true;
                    app_end_scan_ = true;
                }
            }
        }
    }
    if (index_aux_[ch] != index_aux_last_[ch]) end_auxiliar_line_[ch] = true;
    index_aux_last_[ch] = index_aux_[ch];
    result = 1;

    if (index_trigger != NULL) *index_trigger = index_trg_[ch];
    if (index_auxiliar != NULL) *index_auxiliar = index_aux_[ch];

    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferAcq::GetAcqIndex (CAcqData *acq_data, int ch, unsigned long *index_trigger, unsigned long *index_auxiliar)
{
    int result = EUT_NONE, index_aux_inc;
    int diff_encoder_trg_index = 0;
    long diff_encoder_aux = 0, diff_encoder_trg = 0;
    char str[255];
    div_t d;
    bool end_trigger_line = false;
    bool auxiliary_axis_enabled = auxiliary_axis_enabled_ && n_lines_aux_ > 1 && encoder_aux_resolution_steps_ > 0;

    if (acq_data == NULL) return ELOG(charEUT_PtrAccess_NULL, EUT_PtrAccess_NULL);
    if (trigger_source_ == CBufferAcq_TRG_SCAN_ENCODER) return EUT_NONE;
    if (acq_data->encoder_value.size() == 0) return EUT_NONE;
    if (acq_data->encoder_value.size() < (unsigned long)encoder_trg_) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (acq_data->encoder_value.size() < (unsigned long)encoder_aux_) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (acq_data->encoder_index.size() < (unsigned long)encoder_aux_) return ELOG(charEUT_ENCODER, EUT_ENCODER);

    if (last_acq_counter_[ch] != 0 && acq_data->acq_counter != 0 && acq_data->acq_counter == last_acq_counter_[ch])
        return EUT_NONE;

    n_acq_trg_[ch]++;
    last_acq_counter_[ch] = acq_data->acq_counter;
    if (log_buffer_counter_ && flog_buffer_counter_ != NULL) fprintf(flog_buffer_counter_, "%d ", acq_data->acq_counter);

    if (n_acq_trg_[ch] >= n_lines_trg_ - 1)
    {
        if (index_trg_[ch] < 0) index_trg_[ch] = 0;
        if (index_trg_[ch] >= n_lines_trg_) index_trg_[ch] = n_lines_trg_ - 1;
        end_trigger_line = true;
    }

    if (index_sw_inc_[ch] < 0)
    {

        if (start_left_)
        {
            index_sw_inc_[ch] = 1;
            index_trg_last_[ch] = index_trg_[ch] = 0;
        }
        else
        {
            index_sw_inc_[ch] = 0;
            index_trg_last_[ch] = index_trg_[ch] = n_lines_trg_ - 1;
        }
        if (auxiliary_axis_enabled)
        {
            if (start_up_) index_aux_last_[ch] = index_aux_[ch] = 0;
            else index_aux_last_[ch] = index_aux_[ch] = n_lines_aux_ - 1;
        }
    }
    else if (index_sw_inc_[ch])
    {
        index_trg_[ch]++;
        if (index_trg_[ch] >= n_lines_trg_)
        {
            end_auxiliar_line_[ch] = true;
            if (carriage_return_ || n_lines_aux_ <= 1)
            {
                index_trg_[ch] = n_lines_trg_ - 1;
                if (n_lines_aux_ > 1) index_sw_inc_[ch] = 0;
            }
            else
            {
                index_trg_[ch] = 0;
                //if (auxiliary_axis_enabled)
                {
                    if (start_left_) index_sw_inc_[ch] = 1;
                    else index_sw_inc_[ch] = 0;
                }
            }

            if (auxiliary_axis_enabled && !auxiliary_encoder_enabled_)
            {
                if (start_up_)
                {
                    index_aux_[ch]++;
                    n_acq_aux_[ch]++;
                    if (index_aux_[ch] >= n_lines_aux_)
                    {
                        index_aux_[ch] = n_lines_aux_ - 1;
                        end_scan_ = true;
                        app_end_scan_ = true;
                    }
                    n_acq_trg_[ch] = 0;
                }
                else
                {
                    index_aux_[ch]--;
                    n_acq_aux_[ch]++;
                    if (index_aux_[ch] < 0)
                    {
                        index_aux_[ch] = 0;
                        end_scan_ = true;
                        app_end_scan_ = true;
                    }
                    n_acq_trg_[ch] = 0;
                }
            }
            else if (trigger_source_ != CBufferAcq_TRG_SW && trigger_source_ != CBufferAcq_TRG_SCAN_PRF && trigger_source_ != CBufferAcq_TRG_SCAN_SW)
            {
                end_scan_ = true;
                app_end_scan_ = true;
            }
        }
    }
    else
    {
        if (index_trg_[ch] >= 0) index_trg_[ch]--;
        if (index_trg_[ch] < 0)
        {
            end_auxiliar_line_[ch] = true;
            if (carriage_return_ || n_lines_aux_ <= 1)
            {
                index_trg_[ch] = 0;
                if (n_lines_aux_ > 1) index_sw_inc_[ch] = 1;
            }
            else
            {
                index_trg_[ch] = n_lines_trg_ - 1;
                //if (auxiliary_axis_enabled)
                {
                    if (start_left_) index_sw_inc_[ch] = 1;
                    else index_sw_inc_[ch] = 0;
                }
            }

            if (auxiliary_axis_enabled)
            {
                if (auxiliary_encoder_enabled_)
                {
                    if (encoder_aux_type_ == 0)
                    {
                        diff_encoder_aux = acq_data->encoder_value[encoder_aux_] - encoder_last_position_[ch][encoder_aux_];
                        index_aux_inc = diff_encoder_aux / encoder_aux_resolution_steps_;
                    }
                    else
                    {
                        diff_encoder_aux = acq_data->encoder_index[encoder_aux_] - encoder_last_index_[ch][encoder_aux_];
                        index_aux_inc = diff_encoder_aux;
                    }

                    if (abs(index_aux_inc) > 0)
                    {
                        if (encoder_aux_type_ == 0)
                        {
                            d = div((int)acq_data->encoder_value[encoder_aux_], encoder_aux_resolution_steps_);
                            index_aux_[ch] = d.quot;
                            encoder_last_position_[ch][encoder_aux_] = d.quot * encoder_aux_resolution_steps_;
                        }
                        else
                        {
                            encoder_last_index_[ch][encoder_aux_] = acq_data->encoder_index[encoder_aux_];
                            index_aux_[ch] = acq_data->encoder_index[encoder_aux_];
                        }
                        if (index_aux_[ch] < 0) index_aux_[ch] = 0;
                        if (index_aux_[ch] >= n_lines_aux_)
                        {
                            index_aux_[ch] = n_lines_aux_ - 1;
                            end_auxiliar_line_[ch] = true;
                            end_scan_ = true;
                            app_end_scan_ = true;
                        }
                        if (index_aux_[ch] != index_aux_last_[ch])
                        {
                            end_auxiliar_line_[ch] = true;
                            index_aux_last_[ch] = index_aux_[ch];
                            if (!carriage_return_)
                            {
                                offset_trg_one_direction_[ch] += index_trg_[ch];
                                if (start_left_) index_trg_[ch] = 0;
                                else index_trg_[ch] = n_lines_trg_ - 1;
                                acq_data->encoder_value[encoder_trg_] = 0;
                            }
                            else index_sw_inc_[ch] = index_sw_inc_[ch] == 1 ? 0 : 1;
                        }
                    }

                }
                else
                {
                    if (start_up_)
                    {
                        index_aux_[ch]++;
                        n_acq_aux_[ch]++;
                        if (index_aux_[ch] >= n_lines_aux_)
                        {
                            index_aux_[ch] = n_lines_aux_ - 1;
                            end_scan_ = true;
                            app_end_scan_ = true;
                        }
                        n_acq_trg_[ch] = 0;
                    }
                    else
                    {
                        index_aux_[ch]--;
                        n_acq_aux_[ch]++;
                        if (index_aux_[ch] < 0)
                        {
                            index_aux_[ch] = 0;
                            end_scan_ = true;
                            app_end_scan_ = true;
                        }
                        n_acq_trg_[ch] = 0;
                    }
                }
            }
            else
            {
                if (auxiliary_axis_enabled)
                {
                    if (trigger_source_ != CBufferAcq_TRG_SW && trigger_source_ != CBufferAcq_TRG_SCAN_PRF && trigger_source_ != CBufferAcq_TRG_SCAN_SW)
                    {
                        end_scan_ = true;
                        app_end_scan_ = true;
                    }
                }
                else
                {
                    if (trigger_source_ != CBufferAcq_TRG_SW)
                    {
                        end_scan_ = true;
                        app_end_scan_ = true;
                    }
                }
            }
        }
    }

    if (index_aux_[ch] != index_aux_last_[ch]) end_auxiliar_line_[ch] = true;
    index_aux_last_[ch] = index_aux_[ch];
    result = 1;

    if (index_trigger != NULL) *index_trigger = index_trg_[ch];
    if (index_auxiliar != NULL) *index_auxiliar = index_aux_[ch];

    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferAcq::GetEncoder_AcqIndex (CAcqData *acq_data, int ch, unsigned long *index_trigger, unsigned long *index_auxiliar)
{
    int result = EUT_NONE, index_aux_inc;
    int diff_acq_counter, diff_encoder_trg_index = 0;
    long diff_encoder_aux = 0, diff_encoder_trg = 0;
    char str[255];
    div_t d;
    long trg_encoder;
    int encoder_trg_steps;

    if (acq_data == NULL) return ELOG(charEUT_PtrAccess_NULL, EUT_PtrAccess_NULL);
    if (trigger_source_ != CBufferAcq_TRG_SCAN_ENCODER) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

    if (acq_data->encoder_value.size() == 0) return ELOG(charEUT_ENCODER, EUT_ENCODER);;
    if (acq_data->encoder_value.size() < (unsigned long)encoder_trg_) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (acq_data->encoder_value.size() < (unsigned long)encoder_aux_) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (acq_data->encoder_index.size() < (unsigned long)encoder_aux_) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (ch >= DSCHW_N_CHANNEL) return ELOG(charEUT_CH, EUT_CH);
    if (ch >= encoder_last_position_.size()) return ELOG(charEUT_CH, EUT_CH);
    if (ch >= encoder_last_index_.size()) return ELOG(charEUT_CH, EUT_CH);

    trg_encoder = acq_data->encoder_value[encoder_trg_];
    diff_encoder_trg = acq_data->encoder_value[encoder_trg_] - encoder_last_position_[ch][encoder_trg_];

    LOG_Info("\r\n[START] trg_encoder: %d - diff_encoder_trg: %d - encoder_last_position_: %d",
        trg_encoder,
        diff_encoder_trg,
        encoder_last_position_[ch][encoder_trg_]);

    if (diff_encoder_trg == 0)
    {
        sprintf(str, "Channel %d: La diferencia entre índice de tramas no es 1 (diff %d): (recibido) %d - (anterior) %d",
            ch,
            diff_encoder_trg,
            acq_data->encoder_value[encoder_trg_],
            encoder_last_position_[ch][encoder_trg_]);
        ELOG(str, -1);
        LOG_Info("\r\nChannel %d: La diferencia entre índice de tramas no es 1 (diff %d): (recibido) %d - (anterior) %d",
            ch,
            diff_encoder_trg,
            acq_data->encoder_value[encoder_trg_],
            encoder_last_position_[ch][encoder_trg_]);
        return EUT_NONE;
    }
    //if (UT_GetEncoderStepTableEnabled() == 1)
    //{
    //    encoder_trg_steps = UT_GetEncoderStep(acq_data->encoder_index[encoder_aux_] - encoder_index_error_[ch][encoder_aux_];
    //    //encoder_trg_steps = UT_GetEncoderStep(acq_data->encoder_index);
    //}
    //else encoder_trg_steps = encoder_trg_resolution_steps_;

    //if (encoder_trg_steps == 0) return EUT_NONE;

    //if (last_acq_counter_[ch] != 0 && acq_data->acq_counter != 0)
    //{
    //    if (acq_data->acq_counter == last_acq_counter_[ch]) return EUT_NONE;
    //    diff_acq_counter = abs((long)(acq_data->acq_counter - last_acq_counter_[ch]));
    //}

    //last_acq_counter_[ch] = acq_data->acq_counter;
    //if (log_buffer_counter_ && flog_buffer_counter_ != NULL) fprintf(flog_buffer_counter_, "%d ", acq_data->acq_counter);

    ////if (!carriage_return_) acq_data->encoder_value[encoder_trg_] -= encoder_trg_steps * offset_trg_one_direction_[ch];
    //if (!carriage_return_) acq_data->encoder_value[encoder_trg_] -= offset_trg_one_direction_[ch];

    //if (acq_data->encoder_value[encoder_trg_] >= n_steps_trg_max_) out_of_end_line_ = 1;
    //else out_of_end_line_ = 0;
    //if (acq_data->encoder_value[encoder_trg_] < 0) out_of_start_line_ = 1;
    //else out_of_start_line_ = 0;

    if (acq_data->encoder_value[encoder_trg_] >= 0 && (acq_data->encoder_value[encoder_trg_] <= n_steps_trg_max_ || !carriage_return_))
    {
        // ... CALCULO DEl INDICE DE AUXILIAR
        if (auxiliary_encoder_enabled_ && encoder_aux_resolution_steps_ > 0)
        {
            if (encoder_aux_type_ == 0)
            {
                diff_encoder_aux = acq_data->encoder_value[encoder_aux_] - encoder_last_position_[ch][encoder_aux_];
                index_aux_inc = diff_encoder_aux / encoder_aux_resolution_steps_;
                if (abs(index_aux_inc) > 0)
                {
                    d = div((int)acq_data->encoder_value[encoder_aux_], encoder_aux_resolution_steps_);
                    index_aux_[ch] = d.quot;
                    encoder_last_position_[ch][encoder_aux_] = trg_encoder;// acq_data->encoder_value[encoder_aux_];
                    if (index_aux_[ch] < 0) index_aux_[ch] = 0;
                    if (index_aux_[ch] >= n_lines_aux_)
                    {
                        index_aux_[ch] = n_lines_aux_ - 1;
                        end_auxiliar_line_[ch] = true;
                        end_scan_ = true;
                        app_end_scan_ = true;
                    }
                    if (index_aux_[ch] != index_aux_last_[ch])
                    {
                        end_auxiliar_line_[ch] = true;
                        index_aux_last_[ch] = index_aux_[ch];
                        if (!carriage_return_)
                        {
                            offset_trg_one_direction_[ch] = trg_encoder;
                            index_trg_[ch] = 0;
                            acq_data->encoder_value[encoder_trg_] = 0;
                        }
                    }
                }
            }
            else
            {
                diff_encoder_aux = acq_data->encoder_index[encoder_aux_] - encoder_last_index_[ch][encoder_aux_];
                index_aux_inc = diff_encoder_aux;
                if (index_aux_[ch] != acq_data->user_tag)
                {
                    encoder_last_index_[ch][encoder_aux_] = acq_data->encoder_index[encoder_aux_];
                    index_aux_[ch] = acq_data->user_tag;
                    if (index_aux_[ch] < 0) index_aux_[ch] = 0;
                    if (index_aux_[ch] >= n_lines_aux_)
                    {
                        index_aux_[ch] = n_lines_aux_ - 1;
                        end_auxiliar_line_[ch] = true;
                        end_scan_ = true;
                        app_end_scan_ = true;
                    }
                    if (index_aux_[ch] != index_aux_last_[ch])
                    {
                        end_auxiliar_line_[ch] = true;
                        index_aux_last_[ch] = index_aux_[ch];
                        if (!carriage_return_)
                        {
                            offset_trg_one_direction_[ch] = trg_encoder;
                            index_trg_[ch] = 0;
                            acq_data->encoder_value[encoder_trg_] = 0;
                        }
                    }                    
                }
            }

            //if (abs(index_aux_inc) > 0)
            //{
                //if (encoder_aux_type_ == 0)
                //{
                //    d = div((int)acq_data->encoder_value[encoder_aux_], encoder_aux_resolution_steps_);
                //    index_aux_[ch] = d.quot;
                //    encoder_last_position_[ch][encoder_aux_] = trg_encoder;// acq_data->encoder_value[encoder_aux_];
                //}
                //else
                //{                    
                    //if ((long)trg_encoder > hw_gb.GetFilterEncoderValue() && abs((long)encoder_last_index_encoder_value_[ch][encoder_aux_] - (long)trg_encoder) < hw_gb.GetFilterEncoderValue())
                    //{
                    //    encoder_index_error_[ch][encoder_aux_] += abs(index_aux_inc);
                    //    sprintf(str, "ERROR index %d (%d) - index_aux_inc: %d - encoder_index: %d - encoder_last_index_encoder_value_: %d - trg_encoder: %d - encoder_last_index_: %d",
                    //        encoder_index_error_[ch][encoder_aux_],
                    //        abs(index_aux_inc),
                    //        acq_data->encoder_index[encoder_aux_],
                    //        encoder_last_index_[ch][encoder_aux_],
                    //        encoder_last_index_encoder_value_[ch][encoder_aux_],
                    //        trg_encoder,
                    //        abs((long)encoder_last_index_encoder_value_[ch][encoder_aux_] - (long)trg_encoder));

                    //    ELOG(str, -1);

                    //    LOG_Info("\r\nERROR index %d (%d) - index_aux_inc: %d - encoder_last_index_: %d - encoder_last_index_encoder_value: %d - encoder_value: %d - encoder_last_position_: %d",
                    //        acq_data->encoder_index[encoder_aux_],
                    //        encoder_index_error_[ch][encoder_aux_],
                    //        abs(index_aux_inc),
                    //        encoder_last_index_[ch][encoder_aux_],
                    //        abs((long)encoder_last_index_encoder_value_[ch][encoder_aux_] - (long)trg_encoder),
                    //        acq_data->encoder_value[encoder_trg_],
                    //        encoder_last_position_[ch][encoder_trg_]);
                    //}
                    //else
                    //{
                    //    index_aux_[ch] = acq_data->encoder_index[encoder_aux_] - encoder_index_error_[ch][encoder_aux_];
                    //    if ((long)trg_encoder > hw_gb.GetFilterEncoderValue()) encoder_last_index_encoder_value_[ch][encoder_aux_] = trg_encoder;
                    //    LOG_Info("\r\nNew Index %d", index_aux_[ch]);
                    //}
                    //encoder_last_index_[ch][encoder_aux_] = acq_data->encoder_index[encoder_aux_];
                //}
            //    if (index_aux_[ch] < 0) index_aux_[ch] = 0;
            //    if (index_aux_[ch] >= n_lines_aux_)
            //    {
            //        index_aux_[ch] = n_lines_aux_ - 1;
            //        end_auxiliar_line_[ch] = true;
            //        end_scan_ = true;
            //        app_end_scan_ = true;
            //    }
            //    if (index_aux_[ch] != index_aux_last_[ch])
            //    {
            //        end_auxiliar_line_[ch] = true;
            //        index_aux_last_[ch] = index_aux_[ch];
            //        if (!carriage_return_)
            //        {
            //            offset_trg_one_direction_[ch] = trg_encoder;                        
            //            index_trg_[ch] = 0;
            //            acq_data->encoder_value[encoder_trg_] = 0;
            //        }
            //    }
            //}
        }
        else if (encoder_trg_change_direction_[ch])
        {
            if (n_lines_aux_ > 1) index_aux_[ch]++;
            if (index_aux_[ch] < 0) index_aux_[ch] = 0;
            if (index_aux_[ch] >= n_lines_aux_)
            {
                index_aux_[ch] = n_lines_aux_ - 1;
                end_auxiliar_line_[ch] = true;
                end_scan_ = true;
                app_end_scan_ = true;
            }
            if (index_aux_[ch] != index_aux_last_[ch])
            {
                end_auxiliar_line_[ch] = true;
                index_aux_last_[ch] = index_aux_[ch];
            }
            encoder_trg_change_direction_[ch] = false;
        }
		// ... CALCULO DEl INDICE DE AUXILIAR

		// ... CALCULO DEl INDICE DE TRIGGER

        if (UT_GetEncoderStepTableEnabled() == 1)
        {
            encoder_trg_steps = UT_GetEncoderStep(acq_data->encoder_index[encoder_aux_] - encoder_index_error_[ch][encoder_aux_]);
            if (diff_encoder_trg != encoder_trg_steps)
            {
                sprintf(str, "diff_encoder_trg: %d - encoder_trg_steps: %d - Index: %d - errores: %d",
                    diff_encoder_trg,
                    encoder_trg_steps,
                    acq_data->encoder_index[encoder_aux_],
                    encoder_index_error_[ch][encoder_aux_]);
                ELOG(str, -1);
                LOG_Info("\r\ndiff_encoder_trg: %d - encoder_trg_steps: %d - Index: %d - errores: %d - encoder_value: %d - encoder_last_position_: %d",
                    diff_encoder_trg,
                    encoder_trg_steps,
                    acq_data->encoder_index[encoder_aux_],
                    encoder_index_error_[ch][encoder_aux_],
                    acq_data->encoder_value[encoder_trg_],
                    encoder_last_position_[ch][encoder_trg_]);
                encoder_trg_steps = diff_encoder_trg;
            }
        }
        else
        {
            encoder_trg_steps = encoder_trg_resolution_steps_;
            if (diff_encoder_trg != encoder_trg_steps)
            {
                sprintf(str, "diff_encoder_trg: %d - encoder_trg_steps: %d - Index: %d - errores: %d",
                    diff_encoder_trg,
                    encoder_trg_steps,
                    acq_data->encoder_index[encoder_aux_],
                    encoder_index_error_[ch][encoder_aux_]);
                ELOG(str, -1);
                LOG_Info("\r\ndiff_encoder_trg: %d - encoder_trg_steps: %d - Index: %d - errores: %d",
                    diff_encoder_trg,
                    encoder_trg_steps,
                    acq_data->encoder_index[encoder_aux_],
                    encoder_index_error_[ch][encoder_aux_]);
            }
        }
        encoder_last_position_[ch][encoder_trg_] = trg_encoder;// acq_data->encoder_value[encoder_trg_];

        if (encoder_trg_steps == 0) 
            return EUT_NONE;

        if (last_acq_counter_[ch] != 0 && acq_data->acq_counter != 0)
        {
            if (acq_data->acq_counter == last_acq_counter_[ch]) return EUT_NONE;
            diff_acq_counter = abs((long)(acq_data->acq_counter - last_acq_counter_[ch]));
        }

        last_acq_counter_[ch] = acq_data->acq_counter;
        if (log_buffer_counter_ && flog_buffer_counter_ != NULL) fprintf(flog_buffer_counter_, "%d ", acq_data->acq_counter);

        if (!carriage_return_) acq_data->encoder_value[encoder_trg_] -= offset_trg_one_direction_[ch];

        if (acq_data->encoder_value[encoder_trg_] >= n_steps_trg_max_) out_of_end_line_ = 1;
        else out_of_end_line_ = 0;
        if (acq_data->encoder_value[encoder_trg_] < 0) out_of_start_line_ = 1;
        else out_of_start_line_ = 0;

		// ... CALCULO DEl INDICE DE TRIGGER

        if (abs(diff_encoder_trg / encoder_trg_steps) > 0)
        {
            //index_trg_last_[ch] = index_trg_[ch];
            if (diff_encoder_trg > 0)
            {
                if (encoder_trg_inc_[ch]) encoder_trg_change_direction_[ch] = false;
                else
                {
                    if ((unsigned long)abs((int)(index_trg_change_direction_[ch] - index_trg_[ch])) > min_index_trg_to_change_direction_)
                    {
                        encoder_trg_inc_[ch] = true;
                        encoder_trg_change_direction_[ch] = true;
                        index_trg_change_direction_[ch] = index_trg_[ch];
                    }
                    else encoder_trg_inc_[ch] = true;
                }
            }
            else if (diff_encoder_trg < 0)
            {
                if (encoder_trg_inc_[ch])
                {
                    if ((unsigned long)abs((int)(index_trg_change_direction_[ch] - index_trg_[ch])) > min_index_trg_to_change_direction_)
                    {
                        encoder_trg_inc_[ch] = false;
                        encoder_trg_change_direction_[ch] = true;
                        index_trg_change_direction_[ch] = index_trg_[ch];
                    }
                    else encoder_trg_inc_[ch] = false;
                }
                else encoder_trg_change_direction_[ch] = false;
            }

            if (index_trg_last_[ch] == 0) index_trg_[ch] = 1;
            else
            {
                d = div((int)acq_data->encoder_value[encoder_trg_], encoder_trg_steps);
                index_trg_[ch] = d.quot;
            }
            //encoder_last_position_[ch][encoder_trg_] = acq_data->encoder_value[encoder_trg_];

            if (abs((long)(index_trg_last_[ch] - index_trg_[ch])) > 1)
            {
                sprintf(str, "SALTO DE LINEA -> index_trg_: %d - index_trg_last_: %d - Index: %d - errores: %d - diff_encoder_trg: %d - encoder: %d - encoder_last: %d",
                    index_trg_[ch],
                    index_trg_last_[ch],
                    acq_data->encoder_index[encoder_aux_],
                    encoder_index_error_[ch][encoder_aux_],
                    diff_encoder_trg,
                    trg_encoder,
                    encoder_last_position_[ch][encoder_trg_]);
                ELOG(str, -1);
                LOG_Info("\r\nSALTO DE LINEA -> index_trg_: %d - index_trg_last_: %d - Index: %d - errores: %d - diff_encoder_trg: %d - encoder: %d - encoder_last: %d",
                    index_trg_[ch],
                    index_trg_last_[ch],
                    acq_data->encoder_index[encoder_aux_],
                    encoder_index_error_[ch][encoder_aux_],
                    diff_encoder_trg,
                    trg_encoder,
                    encoder_last_position_[ch][encoder_trg_]);
            }

            if (index_trg_[ch] < 0) index_trg_[ch] = 0;
            if (index_trg_[ch] >= n_lines_trg_)
            {
                if (!carriage_return_)
                {
                    if ((unsigned long)abs((int)(index_trg_change_direction_[ch] - index_trg_[ch])) > min_index_trg_to_change_direction_)
                    {
                        if (!auxiliary_encoder_enabled_)
                        {
                            encoder_trg_change_direction_[ch] = true;
                            //offset_trg_one_direction_[ch] += index_trg_[ch];
                            offset_trg_one_direction_[ch] = trg_encoder;
                        }
                        index_trg_change_direction_[ch] = index_trg_[ch];
                    }
                }
                else index_trg_[ch] = n_lines_trg_ - 1;
                if (index_aux_[ch] >= n_lines_aux_)
                {
                    index_aux_[ch] = n_lines_aux_ - 1;
                    end_auxiliar_line_[ch] = true;
                    end_scan_ = true;
                    app_end_scan_ = true;
                }
            }
            else
            {
                if (abs((long)(index_trg_last_[ch] - index_trg_[ch])) > 1) 
                    n_lines_trg_lost_[ch] += abs((long)(index_trg_last_[ch] - index_trg_[ch]));
            }
            index_trg_last_[ch] = index_trg_[ch];


            //if (auxiliary_encoder_enabled_ && encoder_aux_resolution_steps_ > 0)
            //{
            //    if (encoder_aux_type_ == 0)
            //    {
            //        diff_encoder_aux = acq_data->encoder_value[encoder_aux_] - encoder_last_position_[ch][encoder_aux_];
            //        index_aux_inc = diff_encoder_aux / encoder_aux_resolution_steps_;
            //    }
            //    else
            //    {
            //        diff_encoder_aux = acq_data->encoder_index[encoder_aux_] - encoder_last_index_[ch][encoder_aux_];
            //        index_aux_inc = diff_encoder_aux;
            //    }

            //    if (abs(index_aux_inc) > 0)
            //    {
            //        if (encoder_aux_type_ == 0)
            //        {
            //            d = div((int)acq_data->encoder_value[encoder_aux_], encoder_aux_resolution_steps_);
            //            index_aux_[ch] = d.quot;
            //            encoder_last_position_[ch][encoder_aux_] = acq_data->encoder_value[encoder_aux_];// d.quot* encoder_aux_resolution_steps_;
            //            //encoder_last_position_[ch][encoder_aux_] = acq_data->encoder_value[encoder_aux_];
            //            //index_aux_[ch] = Round32((float)acq_data->encoder_value[encoder_aux_] / (float)encoder_aux_resolution_steps_);
            //        }
            //        else
            //        {
            //            if (abs((long)encoder_last_index_encoder_value_[ch][encoder_aux_] - (long)trg_encoder) < 1000000)
            //            {
            //                encoder_index_error_[ch][encoder_aux_]++;
            //            }
            //            else
            //            {
            //                index_aux_[ch] = acq_data->encoder_index[encoder_aux_] - encoder_index_error_[ch][encoder_aux_];
            //                encoder_last_index_encoder_value_[ch][encoder_aux_] = trg_encoder;
            //            }
            //            encoder_last_index_[ch][encoder_aux_] = acq_data->encoder_index[encoder_aux_];
            //        }
            //        if (index_aux_[ch] < 0) index_aux_[ch] = 0;
            //        if (index_aux_[ch] >= n_lines_aux_)
            //        {
            //            index_aux_[ch] = n_lines_aux_ - 1;
            //            end_auxiliar_line_[ch] = true;
            //            end_scan_ = true;
            //            app_end_scan_ = true;
            //        }
            //        if (index_aux_[ch] != index_aux_last_[ch])
            //        {
            //            end_auxiliar_line_[ch] = true;
            //            index_aux_last_[ch] = index_aux_[ch];
            //            if (!carriage_return_)
            //            {
            //                //offset_trg_one_direction_[ch] += index_trg_[ch];
            //                offset_trg_one_direction_[ch] = trg_encoder;
            //                
            //                index_trg_[ch] = 0;
            //                acq_data->encoder_value[encoder_trg_] = 0;
            //            }
            //        }
            //    }
            //}
            //else if (encoder_trg_change_direction_[ch])
            //{
            //    if (n_lines_aux_ > 1) index_aux_[ch]++;
            //    if (index_aux_[ch] < 0) index_aux_[ch] = 0;
            //    if (index_aux_[ch] >= n_lines_aux_)
            //    {
            //        index_aux_[ch] = n_lines_aux_ - 1;
            //        end_auxiliar_line_[ch] = true;
            //        end_scan_ = true;
            //        app_end_scan_ = true;
            //    }
            //    if (index_aux_[ch] != index_aux_last_[ch])
            //    {
            //        end_auxiliar_line_[ch] = true;
            //        index_aux_last_[ch] = index_aux_[ch];
            //    }
            //    encoder_trg_change_direction_[ch] = false;
            //}
        }
        else
        {
            sprintf(str, "Error: %d = abs(%d/%d)",
                abs(diff_encoder_trg / encoder_trg_steps),
                diff_encoder_trg,
                encoder_trg_steps);
            ELOG(str, -1);
            LOG_Info("\r\nError: %d = abs(%d/%d)",
                abs(diff_encoder_trg / encoder_trg_steps),
                diff_encoder_trg,
                encoder_trg_steps);
        }
        result = 1;
    }

    acq_data->encoder_value[encoder_trg_] = trg_encoder;
    if (index_trigger != NULL) *index_trigger = index_trg_[ch];
    if (index_auxiliar != NULL) *index_auxiliar = index_aux_[ch];
    LOG_Info("\r\n[END] Index TRG: %d - Index AUX: %d", *index_trigger, *index_auxiliar);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferAcq::GetSamplesNumber (int ch)
{
   if (ch >= n_samples_.size())
      return ELOG(charEUT_CH, EUT_CH);
   return n_samples_[ch];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferAcq::DBG_FileOpen(void)
{
   DBG_FileClose();
   if (log_buffer_counter_)
	   flog_buffer_counter_ = fopen(logname_buffer_counter_.c_str(),"w");
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferAcq::DBG_FileClose(void)
{
	if (flog_buffer_counter_ != NULL) fclose(flog_buffer_counter_);
   flog_buffer_counter_ = NULL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short CBufferAcq::GetLastAcqCounter(int ch)
{
int result = 0;

   if (ch < DSCHW_N_CHANNEL) result = last_acq_counter_[ch];
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferAcq::ResetLastAcqCounter(void)
{
int i;

   for (i=0; i<DSCHW_N_CHANNEL; i++) last_acq_counter_[i] = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferAcq::GetAuxiliarScanLineSelected(int ch)
{
   if (ch < index_aux_.size()) return index_aux_[ch];
   else return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CBufferAcq::GetEndAuxiliarLine(int ch)
{
   if (ch < end_auxiliar_line_.size()) return end_auxiliar_line_[ch];
   else return false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferAcq::ResetEndAuxiliarLine(int ch)
{
   if (ch < end_auxiliar_line_.size()) end_auxiliar_line_[ch] = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferAcq::SetStartAuxiliaryIndex(int data)
{ 
    int i, j, ch;

    //for (ch = 0; ch < end_auxiliar_line_.size(); ch++) end_auxiliar_line_[ch] = false;
    for (ch = 0; ch < encoder_trg_inc_.size(); ch++) encoder_trg_inc_[ch] = true;
    for (ch = 0; ch < encoder_trg_change_direction_.size(); ch++) encoder_trg_change_direction_[ch] = false;
    //for (ch = 0; ch < n_lines_trg_lost_.size(); ch++) n_lines_trg_lost_[ch] = 0;
    //for (ch = 0; ch < index_sw_inc_.size(); ch++) index_sw_inc_[ch] = -1;
    //for (ch = 0; ch < index_trg_change_direction_.size(); ch++) index_trg_change_direction_[ch] = 0;
    //for (ch = 0; ch < encoder_trg_change_direction_.size(); ch++) encoder_trg_change_direction_[ch] = false;
    //for (ch = 0; ch < offset_trg_one_direction_.size(); ch++) offset_trg_one_direction_[ch] = 0;
    //for (ch = 0; ch < index_trg_last_.size(); ch++) index_trg_last_[ch] = 0;
    for (ch = 0; ch < index_aux_last_.size(); ch++) index_aux_last_[ch] = 0;
    //for (ch = 0; ch < index_trg_.size(); ch++) index_trg_[ch] = 0;
    for (ch = 0; ch < index_aux_.size(); ch++) index_aux_[ch] = 0;
    //for (ch = 0; ch < n_acq_trg_.size(); ch++) n_acq_trg_[ch] = 0;
    //for (ch = 0; ch < n_acq_aux_.size(); ch++) n_acq_aux_[ch] = 0;

    //if (n_ch_ != encoder_last_position_.size())
    //{
    //    for (i = 0; i < encoder_last_position_.size(); i++) encoder_last_position_[i].resize(n_encoders_);
    //}
    //for (i = 0; i < encoder_last_position_.size(); i++)
    //{
    //    for (j = 0; j < encoder_last_position_[i].size(); j++) encoder_last_position_[i][j] = 0;
    //}
    //if (n_ch_ != encoder_last_index_.size())
    //{
    //    for (i = 0; i < encoder_last_index_.size(); i++) encoder_last_index_[i].resize(n_encoders_);
    //}
    //for (i = 0; i < encoder_last_index_.size(); i++)
    //{
    //    for (j = 0; j < encoder_last_index_[i].size(); j++) encoder_last_index_[i][j] = 0;
    //}
}