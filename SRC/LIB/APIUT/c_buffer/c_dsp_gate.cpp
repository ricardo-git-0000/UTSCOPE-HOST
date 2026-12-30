
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <limits>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_dsp_gate.h"
#include "ut_error_code.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "log.h"
#include "ut_reg.h"
#include "utils.h"
#include "dsp_error_code.h"
#include "buffer_error_code.h"
#include "cfg_hw.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CDSP_Gate class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CDSP_Gate::CDSP_Gate(T_VCH_ConfigData* vch, int gate)
{
   this->vch_ = vch;
   this->n_ch_ = UT_GetVirtualChannelsNumber();
   this->gate_ = gate;
   this->enabled_ = false;
   this->start_ = 0;
   this->end_ = 0;
   this->width_ = 0;
   this->threshold_ = 0;
   this->type_ = 0;
   this->sw_gain_ = 1;
   this->n_lines_trg_ = 0;
   this->n_lines_aux_ = 0;
   this->acq_mode_ = 0;
   this->linked_gate_ = -1;
   this->lshift_ = false;
   this->offset_line_ = 0;
   this->buffer_sw_gate_.peak_ad_value = NULL;
   this->buffer_sw_gate_.position_sample = NULL;
   this->buffer_sw_gate_.start_sample = NULL;
   this->buffer_sw_gate_.end_sample = NULL;
   this->buffer_sw_gate_.alarm = NULL;
   this->buffer_sw_gate_.multiple_peak_ad_value = NULL;
   this->buffer_sw_gate_.multiple_position_sample = NULL;
   this->update_scan_data_ = true;
   rangeList_.clear();
   rangeImage_.clear();
   rangeListEnabled_ = false;
   SetMultiplePeaksNumber(10);
   UpdateConfig();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CDSP_Gate::~CDSP_Gate()
{
   MemoryFree();
   ClearRangeList();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CDSP_Gate::ClearRangeList(void)
{
	rangeList_.clear();
    rangeImage_.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CDSP_Gate::AddRangeIndex(T_RangeIndex rangeIndex)
//{
//    rangeList_.push_back(rangeIndex);
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::CreateRangeImage(void)
{
    if (n_lines_trg_ > 0 && n_lines_aux_ > 0)
    {
        rangeImage_.resize(n_lines_aux_, vector<T_RangeGate>(n_lines_trg_, T_RangeGate{static_cast<unsigned short>(start_), static_cast<unsigned short>(end_)} ));

        for (const auto& gate : rangeList_)
        {
            for (int y = gate.startAux; y <= gate.endAux && y < rangeImage_.size(); ++y)
            {
                for (int x = gate.startTrg; x <= gate.endTrg && x < rangeImage_[y].size(); ++x)
                {
                    rangeImage_[y][x].start = gate.range.start;
                    rangeImage_[y][x].end = gate.range.end;
                }
            }
        }
    }
	else rangeImage_.clear();
    return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CDSP_Gate::Print(FILE* f)
{
   unsigned long size_mem = 0;

   if (buffer_sw_gate_.peak_ad_value != NULL) size_mem += buffer_sw_gate_.peak_ad_value->Print(f);
   if (buffer_sw_gate_.position_sample != NULL) size_mem += buffer_sw_gate_.position_sample->Print(f);
   if (buffer_sw_gate_.start_sample != NULL) size_mem += buffer_sw_gate_.start_sample->Print(f);
   if (buffer_sw_gate_.end_sample != NULL) size_mem += buffer_sw_gate_.end_sample->Print(f);
   if (buffer_sw_gate_.alarm != NULL) size_mem += buffer_sw_gate_.alarm->Print(f);
   if (buffer_sw_gate_.multiple_peak_ad_value != NULL) size_mem += buffer_sw_gate_.multiple_peak_ad_value->Print(f);
   if (buffer_sw_gate_.multiple_position_sample != NULL) size_mem += buffer_sw_gate_.multiple_position_sample->Print(f);
   return size_mem;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CDSP_Gate::GetMemory(void)
{
   unsigned long result = 0;

   if (buffer_sw_gate_.peak_ad_value != NULL) result += buffer_sw_gate_.peak_ad_value->GetMemory();
   if (buffer_sw_gate_.position_sample != NULL) result += buffer_sw_gate_.position_sample->GetMemory();
   if (buffer_sw_gate_.start_sample != NULL) result += buffer_sw_gate_.start_sample->GetMemory();
   if (buffer_sw_gate_.end_sample != NULL) result += buffer_sw_gate_.end_sample->GetMemory();
   if (buffer_sw_gate_.alarm != NULL) result += buffer_sw_gate_.alarm->GetMemory();
   if (buffer_sw_gate_.multiple_peak_ad_value != NULL) result += buffer_sw_gate_.multiple_peak_ad_value->GetMemory();
   if (buffer_sw_gate_.multiple_position_sample != NULL) result += buffer_sw_gate_.multiple_position_sample->GetMemory();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::MemoryFree(void)
{
   if (buffer_sw_gate_.peak_ad_value != NULL) delete buffer_sw_gate_.peak_ad_value;
   if (buffer_sw_gate_.position_sample != NULL) delete buffer_sw_gate_.position_sample;
   if (buffer_sw_gate_.start_sample != NULL) delete buffer_sw_gate_.start_sample;
   if (buffer_sw_gate_.end_sample != NULL) delete buffer_sw_gate_.end_sample;
   if (buffer_sw_gate_.alarm != NULL) delete buffer_sw_gate_.alarm;
   if (buffer_sw_gate_.multiple_peak_ad_value != NULL) delete buffer_sw_gate_.multiple_peak_ad_value;
   if (buffer_sw_gate_.multiple_position_sample != NULL) delete buffer_sw_gate_.multiple_position_sample;
   buffer_sw_gate_.peak_ad_value = NULL;
   buffer_sw_gate_.position_sample = NULL;
   buffer_sw_gate_.start_sample = NULL;
   buffer_sw_gate_.end_sample = NULL;
   buffer_sw_gate_.alarm = NULL;
   buffer_sw_gate_.multiple_peak_ad_value = NULL;
   buffer_sw_gate_.multiple_position_sample = NULL;

   n_lines_trg_ = 0;
   n_lines_aux_ = 0;
   ResetUpdateFlag();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::UpdateConfig(void)
{
   int result;
   unsigned long n_lines_trg, n_lines_aux;
   char str[255];

   if ((result = UT_GetScanLinesTrigger()) < 0) return RLOG(result);
   n_lines_trg = result;

   if ((result = UT_GetScanLinesAuxiliar()) < 0) return RLOG(result);
   n_lines_aux = result;

   if ((result = UpdateConfig(n_lines_trg, n_lines_aux)) < 0) return RLOG(result);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::UpdateConfig(unsigned long n_lines_trg, unsigned long n_lines_aux)
{
    int result, error;    
    char str[255];

    if (vch_ == NULL) return ELOG(charEDSP_NULLPointer, EDSP_NULLPointer);
    if (gate_ < SW_N_GATES)
    {
        enabled_ = vch_->sw_gate[gate_].enable == 1;;
        if (enabled_)
        {
            if (start_ != vch_->sw_gate[gate_].start_sample) SetUpdateFlag();
            start_ = vch_->sw_gate[gate_].start_sample;

            if (width_ != vch_->sw_gate[gate_].width_sample) SetUpdateFlag();
            width_ = vch_->sw_gate[gate_].width_sample;

            if (threshold_ != vch_->sw_gate[gate_].threshold_ad) SetUpdateFlag();
            threshold_ = vch_->sw_gate[gate_].threshold_ad;

            end_ = start_ + width_;
            width_ = end_ - start_;

            if (type_ != vch_->sw_gate[gate_].type) SetUpdateFlag();
            type_ = vch_->sw_gate[gate_].type;

            result = vch_->acq_mode > 0 || vch_->rectified > 0 ? 1 : 0;
            if (acq_mode_ != result) SetUpdateFlag();
            acq_mode_ = result;

            if (vch_->logarithmic_representation == 1) acq_mode_ = 1;

            if (vch_->alog_enabled || vch_->logarithmic_representation) max_signal_ = 0;
            else
            {
                if (vch_->acq_mode == 1 || vch_->rectified > 1 || (vch_->wavelet_enabled && vch_->wavelet_hilbert) || vch_->sw_hilbert) max_signal_ = gb_max_unsigned_signal;
                else max_signal_ = gb_max_signed_signal;
            }

            if (vch_->alog_enabled && cfg_hw != NULL) min_signal_ = cfg_hw->ALOG_MindBSignal(vch_->rx);
            else
            {
                if (vch_->acq_mode == 1 || vch_->rectified > 1 || (vch_->wavelet_enabled && vch_->wavelet_hilbert) || vch_->sw_hilbert) min_signal_ = gb_min_unsigned_signal;
                else min_signal_ = gb_min_signed_signal;
            }

            n_window_ = gb_image_filter;
            window_.resize(n_window_);

            sprintf(str, "(Ch %d) SW Gate %d - Start Sample", vch_->id, gate_);
            buffer_sw_gate_.start_sample = CBufferScan_Resize(buffer_sw_gate_.start_sample, n_lines_trg, n_lines_aux, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
            if (error < 0) return RLOG(error);

            sprintf(str, "(Ch %d) SW Gate %d - End Sample", vch_->id, gate_);
            buffer_sw_gate_.end_sample = CBufferScan_Resize(buffer_sw_gate_.end_sample, n_lines_trg, n_lines_aux, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
            if (error < 0) return RLOG(error);

            sprintf(str, "(Ch %d) SW Gate %d - Alarm", vch_->id, gate_);
            buffer_sw_gate_.alarm = CBufferScan_Resize(buffer_sw_gate_.alarm, n_lines_trg, n_lines_aux, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
            if (error < 0) return RLOG(error);

            if (type_ == SWGATE_MULTIPLE_PEAK)
            {
                if (buffer_sw_gate_.peak_ad_value != NULL) delete buffer_sw_gate_.peak_ad_value;
                if (buffer_sw_gate_.position_sample != NULL) delete buffer_sw_gate_.position_sample;
                buffer_sw_gate_.peak_ad_value = NULL;
                buffer_sw_gate_.position_sample = NULL;

                sprintf(str, "(Ch %d) SW Gate %d - Multiple Peak AD value", vch_->id, gate_);
                buffer_sw_gate_.multiple_peak_ad_value = CBufferScan_Resize(buffer_sw_gate_.multiple_peak_ad_value, n_lines_trg, n_lines_aux, n_multiple_peaks_, sizeof(short int), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);

                sprintf(str, "(Ch %d) SW Gate %d - Multiple Position Sample", vch_->id, gate_);
                buffer_sw_gate_.multiple_position_sample = CBufferScan_Resize(buffer_sw_gate_.multiple_position_sample, n_lines_trg, n_lines_aux, n_multiple_peaks_, sizeof(short int), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);
            }
            else
            {
                if (buffer_sw_gate_.multiple_peak_ad_value != NULL) delete buffer_sw_gate_.multiple_peak_ad_value;
                if (buffer_sw_gate_.multiple_position_sample != NULL) delete buffer_sw_gate_.multiple_position_sample;
                buffer_sw_gate_.multiple_peak_ad_value = NULL;
                buffer_sw_gate_.multiple_position_sample = NULL;

                sprintf(str, "(Ch %d) SW Gate %d - Peak AD value", vch_->id, gate_);
                buffer_sw_gate_.peak_ad_value = CBufferScan_Resize(buffer_sw_gate_.peak_ad_value, n_lines_trg, n_lines_aux, 1, sizeof(short int), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);

                sprintf(str, "(Ch %d) SW Gate %d - Position Sample", vch_->id, gate_);
                buffer_sw_gate_.position_sample = CBufferScan_Resize(buffer_sw_gate_.position_sample, n_lines_trg, n_lines_aux, 1, sizeof(short int), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);
            }

            SetUpdateFlag();
            n_lines_trg_ = n_lines_trg;
            n_lines_aux_ = n_lines_aux;

            rangeListEnabled_ = vch_->sw_gate[gate_].rangeListEnabled;
            if (vch_->sw_gate[gate_].rangeList.size() > 0)
            {
                rangeList_.assign(vch_->sw_gate[gate_].rangeList.begin(), vch_->sw_gate[gate_].rangeList.end());
                CreateRangeImage();
            }
        }
        else MemoryFree();
    }
    if (UT_Acquiring() == 1) Clear();
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::Get(short int* ascan, unsigned long n_samples, unsigned long index_trg, unsigned long index_aux, short int linked_start)
{
   int result;
   unsigned long index = index_aux * n_lines_trg_ + index_trg;
   short int peak = 0, position = 0;
   unsigned short start_sample = 0, end_sample = 0, alarm = 0;
   CPtr* ptr_peak = NULL;
   CPtr* ptr_position = NULL;
   CPtr* ptr_start_sample = NULL;
   CPtr* ptr_alarm = NULL;

   if (!enabled_) return EUT_NONE;

   if (index_aux % 2 == 0)
   {
       index_trg += offset_line_;
       if (index_trg > n_lines_trg_) return EBUF_NONE;
   }

   if (type_ == SWGATE_MULTIPLE_PEAK)
   {
      if ((result = Get_MultipleMaximumPeak(ascan, n_samples, multiple_peak_, multiple_position_, &start_sample, &alarm, linked_start)) < 0) return RLOG(result);
      if (result > 0)
      {
         if (buffer_sw_gate_.multiple_peak_ad_value != NULL) buffer_sw_gate_.multiple_peak_ad_value->Write(&multiple_peak_[0], multiple_peak_.size(), index_trg, index_aux);
         if (buffer_sw_gate_.multiple_position_sample != NULL) buffer_sw_gate_.multiple_position_sample->Write(&multiple_position_[0], multiple_position_.size(), index_trg, index_aux);
      }
      if (buffer_sw_gate_.start_sample != NULL) buffer_sw_gate_.start_sample->Write(&start_sample, 1, index_trg, index_aux);
      if (buffer_sw_gate_.end_sample != NULL) buffer_sw_gate_.end_sample->Write(&end_sample, 1, index_trg, index_aux);
      if (buffer_sw_gate_.alarm != NULL) buffer_sw_gate_.alarm->Write(&alarm, 1, index_trg, index_aux);
   }
   else
   {

      if (rangeListEnabled_ && rangeImage_.size() >0 && index_aux < rangeImage_.size() && index_trg < rangeImage_[index_aux].size())
      {
          if ((result = Get(ascan, n_samples, rangeImage_[index_aux][index_trg].start, rangeImage_[index_aux][index_trg].end, &peak, &position, &start_sample, &end_sample, &alarm, linked_start)) < 0) return RLOG(result);
	  }
      else if ((result = Get(ascan, n_samples, &peak, &position, &start_sample, &end_sample, &alarm, linked_start)) < 0) return RLOG(result);
#if defined(_OrionUT_RIZA)
      if (n_window_ > 1 && n_ch_ == 2 && ch_ == 1 && index_trg > n_window_)
      {
         for (i = 0; i < n_window_; i++) window_[i] = *(peak - i);
         for (min_window = 0xFFFF, i = 0; i < n_window_; i++)
         {
            if (min_window > window_[i]) min_window = *(peak - i);
         }
         *(peak - n_window_ - 1) = min_window;
      }
#endif

      if (buffer_sw_gate_.peak_ad_value != NULL) buffer_sw_gate_.peak_ad_value->Write(&peak, 1, index_trg, index_aux);
      if (buffer_sw_gate_.position_sample != NULL) buffer_sw_gate_.position_sample->Write(&position, 1, index_trg, index_aux);
      if (type_ != SWGATE_MULTIPLE_PEAK && rangeListEnabled_ && rangeImage_.size() > 0 && index_aux < rangeImage_.size() && index_trg < rangeImage_[index_aux].size())
      {
          if (buffer_sw_gate_.start_sample != NULL) buffer_sw_gate_.start_sample->Write(&rangeImage_[index_aux][index_trg].start, 1, index_trg, index_aux);
          if (buffer_sw_gate_.end_sample != NULL) buffer_sw_gate_.end_sample->Write(&rangeImage_[index_aux][index_trg].end, 1, index_trg, index_aux);
      }
      else
      {
          if (buffer_sw_gate_.start_sample != NULL) buffer_sw_gate_.start_sample->Write(&start_sample, 1, index_trg, index_aux);
          if (buffer_sw_gate_.end_sample != NULL) buffer_sw_gate_.end_sample->Write(&end_sample, 1, index_trg, index_aux);
      }
      if (buffer_sw_gate_.alarm != NULL) buffer_sw_gate_.alarm->Write(&alarm, 1, index_trg, index_aux);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::Get(short int* data, unsigned long n_data, unsigned long n_samples, unsigned long n_lines_trg, unsigned long n_lines_aux, short int linked_start, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
   unsigned long i_trg, i_aux, i_buf_data, i_buf_gate, n_data_gate;
   CPtr* ptr_peak = NULL, *ptr_position = NULL, *ptr_start_sample = NULL, * ptr_end_sample = NULL, *ptr_alarm = NULL;
   short int* peak = NULL, *position = NULL;
   unsigned short* start_sample = NULL, *end_sample = NULL, *alarm = NULL;
   int result;

   if (!enabled_) return EUT_NONE;

   n_data_gate = n_lines_trg * n_lines_aux;
   try
   {
      if (buffer_sw_gate_.peak_ad_value != NULL)
      {
         if ((ptr_peak = buffer_sw_gate_.peak_ad_value->GetPtrBufferData(0, 0, true)) != NULL)
         {
            if (ptr_peak->n_data != n_data_gate) return ELOG(charEDSP_DataInconsistency, EDSP_DataInconsistency);
            peak = (short int*)ptr_peak->data;
         }
      }

      if (buffer_sw_gate_.position_sample != NULL)
      {
         if ((ptr_position = buffer_sw_gate_.position_sample->GetPtrBufferData(0, 0, true)) != NULL)
         {
            if (ptr_position->n_data != n_data_gate) return ELOG(charEDSP_DataInconsistency, EDSP_DataInconsistency);
            position = (short int*)ptr_position->data;
         }
      }

      if (buffer_sw_gate_.end_sample != NULL)
      {
         if ((ptr_end_sample = buffer_sw_gate_.end_sample->GetPtrBufferData(0, 0, true)) != NULL)
         {
            if (ptr_end_sample->n_data != n_data_gate) return ELOG(charEDSP_DataInconsistency, EDSP_DataInconsistency);
            end_sample = (unsigned short*)ptr_end_sample->data;
         }
      }

      if (buffer_sw_gate_.start_sample != NULL)
      {
          if ((ptr_start_sample = buffer_sw_gate_.start_sample->GetPtrBufferData(0, 0, true)) != NULL)
          {
              if (ptr_start_sample->n_data != n_data_gate) return ELOG(charEDSP_DataInconsistency, EDSP_DataInconsistency);
              start_sample = (unsigned short*)ptr_start_sample->data;
          }
      }

      if (buffer_sw_gate_.alarm != NULL)
      {
         if ((ptr_alarm = buffer_sw_gate_.alarm->GetPtrBufferData(0, 0, true)) != NULL)
         {
            if (ptr_alarm->n_data != n_data_gate) return ELOG(charEDSP_DataInconsistency, EDSP_DataInconsistency);
            alarm = (unsigned short*)ptr_alarm->data;
         }
      }

      if (progress_auxiliar != NULL) (*progress_auxiliar) = 0;
      for (i_aux = i_buf_data = i_buf_gate = 0; i_aux < n_lines_aux; i_aux++)
      {
         if (progress_trigger != NULL) (*progress_trigger) = 0;
         for (i_trg = 0; i_trg < n_lines_trg && i_buf_gate < n_data_gate && i_buf_data < n_data - n_samples; i_trg++, i_buf_data += n_samples, i_buf_gate++)
         {
            if ((result = Get (  &data[i_buf_data], 
                     n_samples, 
                     peak == NULL ? NULL : &peak[i_buf_gate], 
                     position == NULL ? NULL : &position[i_buf_gate],
                     start_sample == NULL ? NULL : &start_sample[i_buf_gate],
                    end_sample == NULL ? NULL : &end_sample[i_buf_gate],
                     alarm == NULL ? NULL : &alarm[i_buf_gate],
                     linked_start)) < 0)
               return RLOG(result);

#if defined(_OrionUT_RIZA)
            if (n_window_ > 1 && n_ch_ == 2 && ch_ == 1 && index_trg > n_window_)
            {
               for (i = 0; i < n_window_; i++) window_[i] = *(peak - i);
               for (min_window = 0xFFFF, i = 0; i < n_window_; i++)
               {
                  if (min_window > window_[i]) min_window = *(peak - i);
               }
               *(peak - n_window_ - 1) = min_window;
            }
#endif
            if (progress_trigger != NULL) (*progress_trigger)++;
         }
         if (progress_auxiliar != NULL) (*progress_auxiliar)++;
      }
   }
   __finally
   {
      if (ptr_peak != NULL) ptr_peak->Release();
      if (ptr_position != NULL) ptr_position->Release();
      if (ptr_start_sample != NULL) ptr_start_sample->Release();
	  if (ptr_end_sample != NULL) ptr_end_sample->Release();
      if (ptr_alarm != NULL) ptr_alarm->Release();
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::Get(short int* ascan, unsigned long n_samples, short int* peak, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, short int linked_start)
{
    int result;

	if ((result = Get(ascan, n_samples, start_, end_, peak, position, start_sample, end_sample, alarm, linked_start)) < 0) return RLOG(result);
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::Get(short int* ascan, unsigned long n_samples, unsigned short start, unsigned short end, short int* peak, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, short int linked_start)
{
int result, data, threshold, aux, data_ant = 0;
int max_signal, min_signal;
unsigned long i;
bool signed_signal;
unsigned short start_gate, end_gate;

    if (!enabled_) return EUT_NONE;
    if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);

    if (peak != NULL) *peak = 0;
    if (position != NULL) *position = 0;
    if (alarm != NULL) *alarm = 0;

    if (vch_->alog_enabled)
    {
        if (cfg_hw == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
        max_signal = 0;
        min_signal = cfg_hw->ALOG_GetDynamicRange(vch_->rx) * 10;
        signed_signal = true;
    }
    else if ((acq_mode_ > 0 && !vch_->logarithmic_representation) || vch_->rectified > 1 || (vch_->wavelet_enabled && vch_->wavelet_hilbert) || vch_->sw_hilbert)
    {
        max_signal = gb_max_unsigned_signal;
        min_signal = gb_min_unsigned_signal;
        signed_signal = false;
    }
    else
    {
        max_signal = gb_max_signed_signal;
        min_signal = gb_min_signed_signal;
        signed_signal = true;
    }
    //else if (acq_mode_ == 0 || vch_->logarithmic_representation)
    //{
    //    max_signal = gb_max_signed_signal;
    //    min_signal = gb_min_signed_signal;
    //}
    //else
    //{
    //    max_signal = gb_max_unsigned_signal;
    //    min_signal = gb_min_unsigned_signal;
    //}

    start_gate = start;// start_;
    end_gate = end;// end_;
    if (linked_gate_ >= 0)
    {
        if (linked_start == 0)
        {
            if (start_sample != NULL) *start_sample = (unsigned short)start_gate;
            if (end_sample != NULL) *end_sample = (unsigned short)end_gate;
            return EUT_NONE;
        }
        else
        {
            start_gate += linked_start;
            end_gate += linked_start;
        }
    }
    if (start_sample != NULL) *start_sample = (unsigned short)start_gate;
    if (end_sample != NULL) *end_sample = (unsigned short)end_gate;

    if (ascan != NULL && (peak != NULL || position != NULL || alarm != NULL))
    {        
        if (!signed_signal) threshold = (unsigned short)threshold_;
        else threshold = (short int)threshold_;

        switch (type_)
        {
        case SWGATE_MINIMMUM: //Mínimo
            aux = numeric_limits<int>::max();
            // Recorro todos los puntos del Ascan
            for (i = start_gate; i < n_samples && i < end_gate; i++)
            {
                if (vch_->alog_enabled) data = Round32(ascan[i] * sw_gain_);
                else if (!signed_signal) data = Round32((unsigned short)ascan[i] * sw_gain_);
                else data = Round32(ascan[i] * sw_gain_);
                if (data > max_signal) data = max_signal;
                if (data < min_signal) data = min_signal;

                // Me guardo el máximo de las muestras dentro de la puerta
                if (aux > data)
                {
                    if (data < threshold)
                    {
                        if (peak != NULL) *peak = data;
                        if (position != NULL) *position = (unsigned short)i;
                        if (alarm != NULL) *alarm = 1;
                        aux = data;
                    }
                }
            }
            break;

        case SWGATE_MAXIMMUM: //Máximo
            aux = numeric_limits<int>::min();
            //Recorro todos los puntos del Ascan
            for (i = start_gate; i < n_samples && i < end_gate; i++)
            {
                if (vch_->alog_enabled) data = Round32(ascan[i] * sw_gain_);
                else if (!signed_signal) data = Round32((unsigned short)ascan[i] * sw_gain_);
                else data = Round32(ascan[i] * sw_gain_);
                if (data > max_signal) data = max_signal;
                if (data < min_signal) data = min_signal;
                // Me guardo el máximo de las muestras dentro de la puerta
                if (aux < data)
                {
                    if (data > threshold)
                    {
                        if (peak != NULL) *peak = data;
                        if (position != NULL) *position = (unsigned short)i;
                        if (alarm != NULL) *alarm = 1;
                        aux = data;
                    }
                }
            }
            break;

        case SWGATE_RISE: //Flanco ascendente
            //Recorro todos los puntos del Ascan
            for (i = start_gate + 1; i < n_samples && i < end_gate; i++)
            {
                if (vch_->alog_enabled) data = Round32(ascan[i] * sw_gain_);
                else if (!signed_signal) data = Round32((unsigned short)ascan[i] * sw_gain_);
                else data = Round32(ascan[i] * sw_gain_);
                //if (acq_mode_ > 0) data = Round32((unsigned short)ascan[i] * sw_gain_);
                //else data = Round32(ascan[i] * sw_gain_);
                if (data > max_signal) data = max_signal;
                if (data < min_signal) data = min_signal;

                if (i > 0)
                {
                    if (acq_mode_ > 0) data_ant = Round32((unsigned short)ascan[i - 1] * sw_gain_);
                    else data_ant = Round32(ascan[i - 1] * sw_gain_);
                }
                else data = 0;

                if (data_ant > max_signal) data_ant = max_signal;
                if (data_ant < min_signal) data_ant = min_signal;

                // Me guardo el máximo de las muestras dentro de la puerta
                if (data > threshold && data_ant <= threshold)
                {
                    if (peak != NULL) *peak = data;
                    if (position != NULL) *position = (unsigned short)i;
                    if (alarm != NULL) *alarm = 1;
                    aux = data;
                    break;
                }
            }
            break;

        case SWGATE_FALL: //Flanco descendente
            //Recorro todos los puntos del Ascan
            for (i = start_gate + 1; i < n_samples && i < end_gate; i++)
            {
                if (vch_->alog_enabled) data = Round32(ascan[i] * sw_gain_);
                else if (!signed_signal) data = Round32((unsigned short)ascan[i] * sw_gain_);
                else data = Round32(ascan[i] * sw_gain_);
                //if (acq_mode_ > 0) data = Round32((unsigned short)ascan[i] * sw_gain_);
                //else data = Round32(ascan[i] * sw_gain_);
                if (data > max_signal) data = max_signal;
                if (data < min_signal) data = min_signal;

                if (i > 0)
                {
                    if (acq_mode_ > 0) data_ant = Round32((unsigned short)ascan[i - 1] * sw_gain_);
                    else data_ant = Round32(ascan[i - 1] * sw_gain_);
                }
                else data = 0;

                if (data_ant > max_signal) data_ant = max_signal;
                if (data_ant < min_signal) data_ant = min_signal;

                // Me guardo el máximo de las muestras dentro de la puerta
                if (data < threshold && data_ant >= threshold)
                {
                    if (peak != NULL) *peak = data;
                    if (position != NULL) *position = (unsigned short)i;
                    if (alarm != NULL) *alarm = 1;
                    aux = data;
                    break;
                }
            }
            break;

        //case SWGATE_MINIMMUM:
        case SWGATE_LAST_MAX: // Primer Maximo mayor o igual al umbral
            if ((result = Get_MaximumLastPeak(ascan, &start_gate, &end_gate, n_samples, peak, position, alarm)) < 0) return RLOG(result);
            if (start_sample != NULL) *start_sample = (unsigned short)start_gate;
            if (end_sample != NULL) *end_sample = (unsigned short)end_gate;
            break;

        case SWGATE_FIRST_MAX: // Primer Maximo mayor o igual al umbral
            if ((result = Get_MaximumFirstPeak(ascan, n_samples, peak, position, start_sample, alarm, linked_start)) < 0) return RLOG(result);
            break;

        case SWGATE_PEAK_MAX: // Pico Máximo
            aux = numeric_limits<int>::min();

            // Elimina la parte de la señal descentente
            for (i = start_gate + 1, data = ascan[start_gate]; i < n_samples && i < end_gate && ascan[i] < data; data = ascan[i], i++);

            // Recorro todos los puntos del Ascan
            for (; i < n_samples && i < end_gate; i++)
            {
            if (vch_->alog_enabled) data = Round32(ascan[i] * sw_gain_);
            else if (!signed_signal) data = Round32((unsigned short)ascan[i] * sw_gain_);
            else data = Round32(ascan[i] * sw_gain_);
            if (data > max_signal) data = max_signal;
            if (data < min_signal) data = min_signal;
            // Me guardo el máximo de las muestras dentro de la puerta
            if (aux < data)
            {
                if (data > threshold)
                {
                    if (peak != NULL) *peak = data;
                    if (position != NULL) *position = (unsigned short)i;
                    if (alarm != NULL) *alarm = 1;
                    aux = data;
                }
            }
            }
            break;

        //case SWGATE_MULTIPLE_PEAK:
        //   Get_MultipleMaximumPeak(ascan, n_samples, vector<short int> &peak, vector<short int>&position, alarm, linked_start);
        //   break;

        default:
            return ELOG(charEUT_RANGE, EUT_RANGE);
        }
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::GetMaximum(short int* ascan, unsigned short start, unsigned short end, unsigned long n_samples, short int* peak, short int* position, unsigned short* alarm)
{
    int data, aux, data_ant = 0;
    unsigned long i;

    aux = numeric_limits<int>::min();
    //Recorro todos los puntos del Ascan
    for (i = start; i < n_samples && i < end; i++)
    {
        if (min_signal_ >= 0) data = Round32((unsigned short)ascan[i] * sw_gain_);
        else data = Round32(ascan[i] * sw_gain_);
        if (data > max_signal_) data = max_signal_;
        if (data < min_signal_) data = min_signal_;
        // Me guardo el máximo de las muestras dentro de la puerta
        if (aux < data)
        {
            if (data >= threshold_)
            {
                if (peak != NULL) *peak = data;
                if (position != NULL) *position = (unsigned short)i;
                if (alarm != NULL) *alarm = 1;
                aux = data;
            }
        }
    }
    return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::Get_MaximumDynamicLastPeak(short int* ascan, unsigned short *start, unsigned short *end, unsigned long n_samples, short int* peak, short int* position, unsigned short* alarm)
{
    int result, data, data_ant = 0, position_ant = 0, value_position, last_down = 0;
    bool slope_down;
    int status = SWGate_Starting;
    unsigned long i;
    //unsigned short start, end;
    int threshold_start_gate, filter_samples, diff, inc = 1;
    bool flag_equal = false;
    unsigned short start_gate = 0, end_gate = n_samples;
    short int min_peak = 32000;

    for (i = 0; i < n_samples; i++) if (ascan[i] > 0 && min_peak > ascan[i]) min_peak = ascan[i];

    filter_samples = Round32((max_signal_ - min_signal_) * (float)0.03);
    threshold_start_gate = Round32((max_signal_ - min_signal_) * (float)0.15);

    if (peak != NULL) *peak = min_peak;
    if (position != NULL) *position = 0;
    if (alarm != NULL) *alarm = 1;
    if (start != NULL) *start = 0;
    if (end != NULL) *end = 1;

    if (ascan != NULL && (peak != NULL || position != NULL || alarm != NULL))
    {
        value_position = 0;
        data_ant = min_signal_;
        slope_down = true;
        //Recorro todos los puntos del Ascan
        for (i = 0; i < n_samples && status != SWGate_Finish; i+=inc)
        {
            if (min_signal_ >= 0) data = Round32((unsigned short)ascan[i] * sw_gain_);
            else data = Round32(ascan[i] * sw_gain_);
            if (data > max_signal_) data = max_signal_;
            if (data < min_signal_) data = min_signal_;
            if (data_ant > max_signal_) data_ant = max_signal_;
            if (data_ant < min_signal_) data_ant = min_signal_;

            //if (data > threshold_)
            {
                switch (status)
                {
                case SWGate_Starting:
                    value_position = i;
                    data_ant = data;
                    status = SWGate_FindStart;
                    break;
                case SWGate_FindStart:
                    diff = data_ant - data;
                    if (abs(diff) > filter_samples)
                    {
                        if (diff < 0) status = SWGate_FindStartUp;
                        else status = SWGate_FindStartDown;
                        data_ant = data;
                    }
                    break;
                case SWGate_FindStartDown:
                    if (data_ant < data) status = SWGate_FindStartUp;
                    data_ant = data;
                    break;
                case SWGate_FindStartUp:
                    if (data_ant > data)
                    {
                        if (!flag_equal)
                        {
                            value_position = i + 1;
                        }
                        if (data - last_down < threshold_start_gate)
                        {
                            start_gate = i;
                            status = SWGate_FindEnd;
                        }
                        else status = SWGate_FindStartDown;
                    }
                    else if (data_ant == data)
                    {
                        if (!flag_equal)
                        {
                            flag_equal = true;
                            value_position = i;
                        }
                    }
                    else flag_equal = false;
                    data_ant = data;
                    break;
                case SWGate_FindEnd:
                    if ((unsigned short)data > (unsigned short)50000)
                    {
                        status = SWGate_FindEndDown;
                        inc = -1;
                    }
                    data_ant = data;
                    break;
                case SWGate_FindEndDown:
                    if (data_ant < data)
                    {
                        end_gate = i - 4;
                        if (start_gate < end_gate - 5) start_gate = end_gate - 5;
                        if ((result = GetMaximum(ascan, start_gate, end_gate, n_samples, peak, position, alarm)) < 0) return RLOG(result);
                        if (start != NULL) *start = start_gate;
                        if (end != NULL) *end = end_gate;
                        status = SWGate_Finish;
                    }
                    data_ant = data;
                    break;
                }
            }
        }
    }
    return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::Get_MaximumLastPeak(short int* ascan, unsigned short* start, unsigned short* end, unsigned long n_samples, short int* peak, short int* position, unsigned short* alarm)
{
    int result, data, data_ant = 0, position_ant = 0, value_position, last_down = 0;
    bool slope_down;
    int status = SWGate_Starting;
    unsigned long i;
    //unsigned short start, end;
    int threshold_start_gate, filter_samples, diff, inc = 1;
    bool flag_equal = false;
    unsigned short start_gate = start_, end_gate = n_samples;
    short int min_peak = 32000;

    for (i = 0; i < n_samples; i++) if (ascan[i] > 0 && min_peak > ascan[i]) min_peak = ascan[i];

    filter_samples = Round32((max_signal_ - min_signal_) * (float)0.03);
    threshold_start_gate = Round32((max_signal_ - min_signal_) * (float)0.15);

    if (peak != NULL) *peak = min_peak;
    if (position != NULL) *position = 0;
    if (alarm != NULL) *alarm = 1;
    if (start != NULL) *start = start_gate;
    if (end != NULL) *end = 1;

    if (ascan != NULL && (peak != NULL || position != NULL || alarm != NULL))
    {
        value_position = 0;
        data_ant = min_signal_;
        slope_down = true;
        //Recorro todos los puntos del Ascan
        for (i = start_gate; i < n_samples && status != SWGate_Finish; i += inc)
        {
            if (min_signal_ >= 0) data = Round32((unsigned short)ascan[i] * sw_gain_);
            else data = Round32(ascan[i] * sw_gain_);
            if (data > max_signal_) data = max_signal_;
            if (data < min_signal_) data = min_signal_;
            if (data_ant > max_signal_) data_ant = max_signal_;
            if (data_ant < min_signal_) data_ant = min_signal_;

            switch (status)
            {
            case SWGate_Starting:
                value_position = i;
                data_ant = data;
                status = SWGate_FindEnd;
                break;
            case SWGate_FindEnd:
                if ((unsigned short)data > (unsigned short)50000)
                {
                    status = SWGate_FindEndDown;
                    inc = -1;
                }
                data_ant = data;
                break;
            case SWGate_FindEndDown:
                if (data_ant < data)
                {
                    end_gate = i;
                    //if (start_gate < end_gate - 5) start_gate = end_gate - 5;
                    if ((result = GetMaximum(ascan, start_gate, end_gate, n_samples, peak, position, alarm)) < 0) return RLOG(result);
                    if (start != NULL) *start = start_gate;
                    if (end != NULL) *end = end_gate;
                    status = SWGate_Finish;
                }
                data_ant = data;
                break;
            }
        }
    }
    return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::Get_MaximumFirstPeak(short int* ascan, unsigned long n_samples, short int* peak, short int* position, unsigned short* start_sample, unsigned short* alarm, short int linked_start, short int start_offset)
{
   int data, data_ant = 0, position_ant = 0, value_position;
   bool slope_down;
   int max_signal, min_signal, status = SWGate_Starting;
   unsigned long i;
   unsigned short start, end;
   int filter_samples, diff;
   bool flag_equal = false;
   bool signed_signal;

   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
   if (vch_->alog_enabled)
   {
      if (cfg_hw == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
      max_signal = 0;
      min_signal = cfg_hw->ALOG_GetDynamicRange(vch_->rx) * 10;
      signed_signal = true;
   }
   else if ((acq_mode_ > 0 && !vch_->logarithmic_representation) || vch_->rectified > 1 || (vch_->wavelet_enabled && vch_->wavelet_hilbert) || vch_->sw_hilbert)
   {
       max_signal = gb_max_unsigned_signal;
       min_signal = gb_min_unsigned_signal;
       signed_signal = false;
   }
   else
   {
       max_signal = gb_max_signed_signal;
       min_signal = gb_min_signed_signal;
       signed_signal = true;
   }

   //else if (acq_mode_ == 0 || vch_->logarithmic_representation)
   //{
   //   max_signal = gb_max_signed_signal;
   //   min_signal = gb_min_signed_signal;
   //}
   //else
   //{
   //   max_signal = gb_max_unsigned_signal;
   //   min_signal = gb_min_unsigned_signal;
   //}
   filter_samples = Round32((max_signal - min_signal) * 0.03);

   start = start_;
   end = end_;
   if (linked_gate_ >= 0)
   {
      start += linked_start;
      end += linked_start;
   }
   start = start > start_offset ? start : start_offset;
   if (peak != NULL) *peak = 0;
   if (position != NULL) *position = 0;
   if (alarm != NULL) *alarm = 0;
   if (start_sample != NULL) *start_sample = (unsigned short)start;

   if (ascan != NULL && (peak != NULL || position != NULL || alarm != NULL))
   {
      value_position = 0;
      data_ant = min_signal;
      slope_down = true;
      //Recorro todos los puntos del Ascan
      for (i = start + 1; i < n_samples && i < end && status != SWGate_Finish; i++)
      {
         if (vch_->alog_enabled) data = Round32(ascan[i] * sw_gain_);
         else if (!signed_signal) data = Round32((unsigned short)ascan[i] * sw_gain_);
         else data = Round32(ascan[i] * sw_gain_);
         if (data > max_signal) data = max_signal;
         if (data < min_signal) data = min_signal;
         if (data_ant > max_signal) data_ant = max_signal;
         if (data_ant < min_signal) data_ant = min_signal;

         if (data > threshold_)
         {
            switch (status)
            {
            case SWGate_Starting:
               value_position = i;
               if (peak != NULL) *peak = data;
               if (position != NULL) *position = value_position;
               if (alarm != NULL) *alarm = 0;
               data_ant = data;
               status = SWGate_FindSlope;
               break;
            case SWGate_FindSlope:
               diff = data_ant - data;
               if (abs(diff) > filter_samples)
               {
                  if (diff < 0) status = SWGate_WaitFirstUp;
                  else status = SWGate_WaitFirstDown;
                  data_ant = data;
               }
               break;
            case SWGate_WaitFirstDown:
               if (data_ant < data) status = SWGate_CheckPeak;
               data_ant = data;
               break;
            case SWGate_CheckPeak:
               diff = data_ant - data;
               if (abs(diff) > filter_samples)
               {
                  if (diff > 0) status = SWGate_WaitFirstDown;
                  else status = SWGate_WaitFirstUp;
                  data_ant = data;
               }
               break;
            case SWGate_WaitFirstUp:
               if (data_ant > data)
               {
                  if (!flag_equal)
                  {
                     value_position = i;
                     if (peak != NULL) *peak = data;
                     if (position != NULL) *position = value_position;
                     if (alarm != NULL) *alarm = 1;
                  }
                  status = SWGate_Finish;
               }
               else if (data_ant == data)
               {
                  if (!flag_equal)
                  {
                     flag_equal = true;
                     value_position = i;
                     if (peak != NULL) *peak = data;
                     if (position != NULL) *position = value_position;
                     if (alarm != NULL) *alarm = 1;
                  }
               }
               else flag_equal = false;
               data_ant = data;
               break;
            }
         }
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::Get_MultipleMaximumPeak(short int* ascan, unsigned long n_samples, vector<short int> &peak, vector<short int>& position, unsigned short* start_sample, unsigned short* alarm, short int linked_start)
{
   int i, result, counter = 0;
   short int peak_data = 0, position_data = 0, start_offset = 0;
   unsigned short start_sample_data = 0, alarm_data = 1;
   bool flag_end = false;

   if (peak.size() != position.size()) return ELOG(charEDSP_DataInconsistency, EDSP_DataInconsistency);
   if (alarm != NULL) *alarm = 0;
   if (start_sample != NULL)
   {
      *start_sample = start_;
      if (linked_gate_ >= 0) *start_sample += linked_start;
   }

   while (alarm_data == 1 && counter < peak.size())
   {
      if ((result = Get_MaximumFirstPeak(ascan, n_samples, &peak_data, &position_data, &start_sample_data, &alarm_data, linked_start, start_offset)) < 0)
         return RLOG(result);
      if (alarm_data == 1)
      {
         if (alarm != NULL) *alarm = 1;
         peak[counter] = peak_data;
         position[counter] = position_data;
         start_offset = position_data + 1;
         counter++;
      }      
   }
   for (i = counter; i < peak.size(); i++)
   {
      peak[i] = 0;
      position[i] = -1;
   }
   return counter;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::SetMultiplePeaksNumber(int data)
{
   multiple_peak_.resize(data);
   multiple_position_.resize(data);
   n_multiple_peaks_ = data;
   return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short CDSP_Gate::GetSWGateAlarm(long index_trg, long index_aux)
{
   unsigned short result = 0;
   CPtr* ptr = NULL;

   if (!enabled_) return EUT_NONE;
   if (buffer_sw_gate_.alarm != NULL)
   {
      if ((ptr = buffer_sw_gate_.alarm->GetPtrBufferData(index_aux,
         index_trg,
         true)) != NULL)
      {
         result = *((unsigned short*)ptr->data);
         ptr->Release();
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int CDSP_Gate::GetSWGatePositionSample(long index_trg, long index_aux)
{
   short int result = 0;
   CPtr* ptr = NULL;

   if (!enabled_) return EUT_NONE;
   if (buffer_sw_gate_.position_sample != NULL)
   {
      if ((ptr = buffer_sw_gate_.position_sample->GetPtrBufferData(index_aux,
         index_trg,
         true)) != NULL)
      {
         result = *((short int*)ptr->data);
         ptr->Release();
      }
   }
   return result;
}
// -----------------------------------------------------------------------------

/**

*/
// -----------------------------------------------------------------------------
short int CDSP_Gate::GetSWGatePeakADValue(long index_trg, long index_aux)
{
   short int result = 0;
   CPtr* ptr = NULL;

   if (!enabled_) return EUT_NONE;
   if (buffer_sw_gate_.peak_ad_value != NULL)
   {
      if ((ptr = buffer_sw_gate_.peak_ad_value->GetPtrBufferData(index_aux,
         index_trg,
         true)) != NULL)
      {
         result = *(short int*)ptr->data;
         ptr->Release();
      }
   }
   return result;
}
// -----------------------------------------------------------------------------

/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::Release(void)
{
   if (buffer_sw_gate_.peak_ad_value != NULL) buffer_sw_gate_.peak_ad_value->Release();
   if (buffer_sw_gate_.position_sample != NULL) buffer_sw_gate_.position_sample->Release();
   if (buffer_sw_gate_.start_sample != NULL) buffer_sw_gate_.start_sample->Release();
   if (buffer_sw_gate_.end_sample != NULL) buffer_sw_gate_.end_sample->Release();
   if (buffer_sw_gate_.alarm != NULL) buffer_sw_gate_.alarm->Release();
   if (buffer_sw_gate_.multiple_peak_ad_value != NULL) buffer_sw_gate_.multiple_peak_ad_value->Release();
   if (buffer_sw_gate_.multiple_position_sample != NULL) buffer_sw_gate_.multiple_position_sample->Release();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::GetBufferSWGate_PeakADValue(short int* data, unsigned long size_data, unsigned long* n_data, int index_auxiliar)
{
   int result = EUT_NONE;

   if (n_data != NULL) *n_data = 0;
   if (!enabled_) return NULL;
   if (buffer_sw_gate_.peak_ad_value != NULL)
   {
      if ((result = buffer_sw_gate_.peak_ad_value->GetBufferData((unsigned char*)data,
         size_data,
         n_data,
         0,
         index_auxiliar)) < 0)
            return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::GetBufferSWGate_PositionSample(short int* data, unsigned long size_data, unsigned long* n_data, int index_auxiliar)
{
   int result = EUT_NONE;

   if (n_data != NULL) *n_data = 0;
   if (!enabled_) return NULL;
   if (buffer_sw_gate_.position_sample != NULL)
   {
      if ((result = buffer_sw_gate_.position_sample->GetBufferData((unsigned char*)data,
         size_data,
         n_data,
         0,
         index_auxiliar)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::GetBufferSWGate_Alarm(short int* data, unsigned long size_data, unsigned long* n_data, int index_auxiliar)
{
   int result = EUT_NONE;

   if (!enabled_) return NULL;
   if (buffer_sw_gate_.alarm != NULL)
   {
      if ((result = buffer_sw_gate_.alarm->GetBufferData((unsigned char*)data,
         size_data,
         n_data,
         0,
         index_auxiliar)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::GetBufferSWGate_StartSample(short int* data, unsigned long size_data, unsigned long* n_data, int index_auxiliar)
{
   int result = EUT_NONE;

   if (!enabled_) return NULL;
   if (buffer_sw_gate_.start_sample != NULL)
   {
      if ((result = buffer_sw_gate_.start_sample->GetBufferData((unsigned char*)data,
         size_data,
         n_data,
         0,
         index_auxiliar)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::GetBufferSWGate_Alarm(unsigned long index_trg, unsigned long index_aux, bool safe_access)
{
   int result = EUT_NONE;
   CPtr* ptr = NULL;

   if (!enabled_) return EUT_NONE;
   if (buffer_sw_gate_.alarm != NULL)
   {
      if ((ptr = buffer_sw_gate_.alarm->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
      {
         result = (int)(*(unsigned short*)ptr->data);
         ptr->Release();
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::GetBufferSWGate(short int* ptr_peak_ad_value, short int* ptr_position, unsigned short* ptr_start_sample, unsigned short* ptr_end_sample, unsigned short* ptr_alarm, unsigned long index_trg, unsigned long index_aux, bool safe_access)
{
   int result = EUT_NONE;
   CPtr* ptr = NULL;

   if (!enabled_) return EUT_NONE;
   if (ptr_peak_ad_value != NULL)
   {
      if (buffer_sw_gate_.peak_ad_value != NULL)
      {
         if ((ptr = buffer_sw_gate_.peak_ad_value->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_peak_ad_value = *(short int*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }
      else if (buffer_sw_gate_.multiple_peak_ad_value != NULL)
      {
         if ((ptr = buffer_sw_gate_.multiple_peak_ad_value->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_peak_ad_value = *(short int*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }
   }

   if (ptr_position != NULL)      
   {
      if (buffer_sw_gate_.position_sample != NULL)
      {
         if ((ptr = buffer_sw_gate_.position_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_position = *(short int*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }
      else if (buffer_sw_gate_.multiple_position_sample != NULL)
      {
         if ((ptr = buffer_sw_gate_.multiple_position_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_position = *(short int*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }
   }

   if (result > 0)
   {
      if (ptr_start_sample != NULL && buffer_sw_gate_.start_sample != NULL)
      {
         if ((ptr = buffer_sw_gate_.start_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_start_sample = *(unsigned short*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }
      if (ptr_end_sample != NULL && buffer_sw_gate_.end_sample != NULL)
      {
          if ((ptr = buffer_sw_gate_.end_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
          {
              *ptr_end_sample = *(unsigned short*)ptr->data;
              ptr->Release();
              result = 1;
          }
      }
      if (ptr_end_sample != NULL && buffer_sw_gate_.end_sample != NULL)
      {
          if ((ptr = buffer_sw_gate_.end_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
          {
              *ptr_end_sample = *(unsigned short*)ptr->data;
              ptr->Release();
              result = 1;
          }
      }
      if (ptr_alarm != NULL && buffer_sw_gate_.alarm != NULL)
      {
         if ((ptr = buffer_sw_gate_.alarm->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_alarm = *(unsigned short*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::GetBufferSWGate_MultiplePeaks(short int *ptr_peak_ad_value, short int *ptr_position, unsigned short* ptr_start_sample, unsigned short* ptr_alarm, int n_peaks, unsigned long index_trg, unsigned long index_aux, bool safe_access)
{
   int i, n_data, result = EUT_NONE;
   CPtr* ptr = NULL;

   if (!enabled_ || n_peaks <= 0) return EUT_NONE;
   for (i = 0; i < n_peaks; i++) ptr_position[i] = -1;
   if (ptr_peak_ad_value != NULL)
   {
      if (buffer_sw_gate_.multiple_peak_ad_value != NULL)
      {
         if ((ptr = buffer_sw_gate_.multiple_peak_ad_value->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            if (ptr->data_size != sizeof(*ptr_peak_ad_value));
            n_data = n_peaks < ptr->n_data ? n_peaks : ptr->n_data;
            memcpy(ptr_peak_ad_value, (short int*)ptr->data, n_data * ptr->data_size);
            ptr->Release();
            result = 1;
         }
      }
      else if (buffer_sw_gate_.peak_ad_value != NULL)
      {
         if ((ptr = buffer_sw_gate_.peak_ad_value->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            ptr_peak_ad_value[0] = *(short int*)ptr->data;
            ptr->Release();            
            n_data = result = 1;
         }
      }
   }
   if (ptr_position != NULL)
   {
      if (buffer_sw_gate_.multiple_position_sample != NULL)
      {
         if ((ptr = buffer_sw_gate_.multiple_position_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            if (ptr->data_size != sizeof(*ptr_position));
            n_data = n_peaks < ptr->n_data ? n_peaks : ptr->n_data;
            memcpy(ptr_position, (short int*)ptr->data, n_data * ptr->data_size);
            ptr->Release();
            result = 1;
         }
      }
      else if (buffer_sw_gate_.position_sample != NULL)
      {
         if ((ptr = buffer_sw_gate_.position_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            ptr_position[0] = *(short int*)ptr->data;
            ptr->Release();
            n_data = result = 1;
         }
      }
   }
   if (result > 0)
   {
      if (ptr_start_sample != NULL && buffer_sw_gate_.start_sample != NULL)
      {
         if ((ptr = buffer_sw_gate_.start_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_start_sample = *(unsigned short*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }

      if (ptr_alarm != NULL && buffer_sw_gate_.alarm != NULL)
      {
         if ((ptr = buffer_sw_gate_.alarm->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_alarm = *(unsigned short*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_Gate::GetBufferSWGate(TPtrBufferGate* ptr_sw_gate, bool safe_access)
{
   if (ptr_sw_gate == NULL) return EUT_NONE;

   ptr_sw_gate->peak_ad_value = NULL;
   ptr_sw_gate->position_sample = NULL;
   ptr_sw_gate->start_sample = NULL;
   ptr_sw_gate->alarm = NULL;

   if (!enabled_) return EUT_NONE;

   if (buffer_sw_gate_.peak_ad_value != NULL)
      ptr_sw_gate->peak_ad_value = buffer_sw_gate_.peak_ad_value->GetPtrBufferData(0, 0, safe_access);

   if (buffer_sw_gate_.position_sample != NULL)
      ptr_sw_gate->position_sample = buffer_sw_gate_.position_sample->GetPtrBufferData(0, 0, safe_access);

   if (buffer_sw_gate_.start_sample != NULL)
      ptr_sw_gate->start_sample = buffer_sw_gate_.start_sample->GetPtrBufferData(0, 0, safe_access);

   if (buffer_sw_gate_.end_sample != NULL)
       ptr_sw_gate->end_sample = buffer_sw_gate_.end_sample->GetPtrBufferData(0, 0, safe_access);

   if (buffer_sw_gate_.alarm != NULL)
      ptr_sw_gate->alarm = buffer_sw_gate_.alarm->GetPtrBufferData(0, 0, safe_access);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CDSP_Gate::SetTriggerIndexLast(unsigned long data)
{
   if (!enabled_) return;
   if (buffer_sw_gate_.peak_ad_value != NULL) buffer_sw_gate_.peak_ad_value->SetTriggerIndexLast(data);
   if (buffer_sw_gate_.position_sample != NULL) buffer_sw_gate_.position_sample->SetTriggerIndexLast(data);
   if (buffer_sw_gate_.start_sample != NULL) buffer_sw_gate_.start_sample->SetTriggerIndexLast(data);
   if (buffer_sw_gate_.end_sample != NULL) buffer_sw_gate_.end_sample->SetTriggerIndexLast(data);
   if (buffer_sw_gate_.alarm != NULL) buffer_sw_gate_.alarm->SetTriggerIndexLast(data);
   if (buffer_sw_gate_.multiple_peak_ad_value != NULL) buffer_sw_gate_.multiple_peak_ad_value->SetTriggerIndexLast(data);
   if (buffer_sw_gate_.multiple_position_sample != NULL) buffer_sw_gate_.multiple_position_sample->SetTriggerIndexLast(data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CDSP_Gate::SetAuxiliarIndexLast(unsigned long data)
{
   if (!enabled_) return;
   if (buffer_sw_gate_.peak_ad_value != NULL) buffer_sw_gate_.peak_ad_value->SetAuxiliarIndexLast(data);
   if (buffer_sw_gate_.position_sample != NULL) buffer_sw_gate_.position_sample->SetAuxiliarIndexLast(data);
   if (buffer_sw_gate_.start_sample != NULL) buffer_sw_gate_.start_sample->SetAuxiliarIndexLast(data);
   if (buffer_sw_gate_.end_sample != NULL) buffer_sw_gate_.end_sample->SetAuxiliarIndexLast(data);
   if (buffer_sw_gate_.alarm != NULL) buffer_sw_gate_.alarm->SetAuxiliarIndexLast(data);
   if (buffer_sw_gate_.multiple_peak_ad_value != NULL) buffer_sw_gate_.multiple_peak_ad_value->SetAuxiliarIndexLast(data);
   if (buffer_sw_gate_.multiple_position_sample != NULL) buffer_sw_gate_.multiple_position_sample->SetAuxiliarIndexLast(data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CDSP_Gate::SetDataNumberLast(unsigned long n_data)
{
   if (!enabled_) return;
   if (buffer_sw_gate_.peak_ad_value != NULL) buffer_sw_gate_.peak_ad_value->SetDataNumberLast(n_data);
   if (buffer_sw_gate_.position_sample != NULL) buffer_sw_gate_.position_sample->SetDataNumberLast(n_data);
   if (buffer_sw_gate_.start_sample != NULL) buffer_sw_gate_.start_sample->SetDataNumberLast(n_data);
   if (buffer_sw_gate_.end_sample != NULL) buffer_sw_gate_.end_sample->SetDataNumberLast(n_data);
   if (buffer_sw_gate_.alarm != NULL) buffer_sw_gate_.alarm->SetDataNumberLast(n_data);
   if (buffer_sw_gate_.multiple_peak_ad_value != NULL) buffer_sw_gate_.multiple_peak_ad_value->SetDataNumberLast(n_data);
   if (buffer_sw_gate_.multiple_position_sample != NULL) buffer_sw_gate_.multiple_position_sample->SetDataNumberLast(n_data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CDSP_Gate::Clear(void)
{
   if (buffer_sw_gate_.peak_ad_value != NULL) buffer_sw_gate_.peak_ad_value->Clear();
   if (buffer_sw_gate_.position_sample != NULL) buffer_sw_gate_.position_sample->Clear();
   if (buffer_sw_gate_.start_sample != NULL) buffer_sw_gate_.start_sample->Clear();
   if (buffer_sw_gate_.end_sample != NULL) buffer_sw_gate_.end_sample->Clear();
   if (buffer_sw_gate_.alarm != NULL) buffer_sw_gate_.alarm->Clear();
   if (buffer_sw_gate_.multiple_peak_ad_value != NULL) buffer_sw_gate_.multiple_peak_ad_value->Clear();
   if (buffer_sw_gate_.multiple_position_sample != NULL) buffer_sw_gate_.multiple_position_sample->Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CDSP_Gate::SetLeftShift(bool data)
{
    lshift_ = data;
   if (buffer_sw_gate_.peak_ad_value != NULL) buffer_sw_gate_.peak_ad_value->SetLeftShift(lshift_);
   if (buffer_sw_gate_.position_sample != NULL) buffer_sw_gate_.position_sample->SetLeftShift(lshift_);
   if (buffer_sw_gate_.start_sample != NULL) buffer_sw_gate_.start_sample->SetLeftShift(lshift_);
   if (buffer_sw_gate_.end_sample != NULL) buffer_sw_gate_.end_sample->SetLeftShift(lshift_);
   if (buffer_sw_gate_.alarm != NULL) buffer_sw_gate_.alarm->SetLeftShift(lshift_);
   if (buffer_sw_gate_.multiple_peak_ad_value != NULL) buffer_sw_gate_.multiple_peak_ad_value->SetLeftShift(lshift_);
   if (buffer_sw_gate_.multiple_position_sample != NULL) buffer_sw_gate_.multiple_position_sample->SetLeftShift(lshift_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *CDSP_Gate::GetPtrBuffer_PeakADValue(bool safe_access)
{
   CPtr *result = NULL;

   if (buffer_sw_gate_.peak_ad_value != NULL) result = buffer_sw_gate_.peak_ad_value->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CDSP_Gate::GetPtrBuffer_PositionSample(bool safe_access)
{
   CPtr* result = NULL;

   if (buffer_sw_gate_.position_sample != NULL) result = buffer_sw_gate_.position_sample->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CDSP_Gate::GetPtrBuffer_Alarm(bool safe_access)
{
   CPtr* result = NULL;

   if (buffer_sw_gate_.alarm != NULL) result = buffer_sw_gate_.alarm->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CDSP_Gate::GetPtrBuffer_StartSample(bool safe_access)
{
   CPtr* result = NULL;

   if (buffer_sw_gate_.start_sample != NULL) result = buffer_sw_gate_.start_sample->GetPtrBufferData(0, 0, safe_access);
   return result;
}
