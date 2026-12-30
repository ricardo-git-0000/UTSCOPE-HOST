// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <limits>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "apiut.h"
#include "apiut_dev.h"
#include "ut_reg.h"
#include "ut_get.h"
#include "ut_error_code.h"
#include "log.h"
#include "c_buffer_scan_hw_ut.h"
#include "buffer_data.h"
#include "CFG_HW.h"
#include "utils.h"
#include "buffer_error_code.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc.h"
#include "ut_acq_file.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

bool gb_buffer_hwut_lock = false;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void ResetGlobalVariables_c_buffer_scan_hw_ut (void)
{
   gb_buffer_hwut_lock = false;
}

// _____________________________________________________________________________
// ------ CBufferScanHWUT class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferScanHWUT::CBufferScanHWUT (T_VCH_ConfigData* vch)
{
   //this->ch_ = ch;
   this->vch_ = vch;
   this->get_data_ = true;
   this->get_data_lost = true;
   this->get_hw_gate_ = true;
   this->n_lines_trg_ = 0;
   this->lshift_ = false;
   this->buffer_hw_gate_.clear();
   this->buffer_data_ = NULL;
   this->buffer_data_lost_ = NULL;
   this->buffer_data_int8_ = NULL;   
   this->buffer_acq_counter_ = NULL;
   this->buffer_trg_counter_ = NULL;
   this->buffer_time_stamp_ = NULL;
   this->buffer_trigger_error_ = NULL;
   this->buffer_memory_free_ = NULL;
   this->buffer_user_tag_ = NULL;
   this->get_time_stamp_ = true;
   this->get_encoder_ = true;
   this->get_counter_ = true;
   this->get_status_ = true;

   last_index_trigger_hw_gate_ = 0;
   last_index_auxiliar_hw_gate_ = 0;
   dsp_buffer_ = new CBufferDSP(vch_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferScanHWUT::~CBufferScanHWUT (void)
{
   MemoryFree();
   if (dsp_buffer_ != NULL) delete dsp_buffer_;
   dsp_buffer_ = NULL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferScanHWUT::OffsetLine(int data)
{
    if (dsp_buffer_ != NULL) dsp_buffer_->OffsetLine(data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::OffsetLine(void)
{
    if (dsp_buffer_ != NULL) return dsp_buffer_->OffsetLine();
    return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferScanHWUT::SetVCHConfig(T_VCH_ConfigData* vch)
{ 
   vch_ = vch; 
   if (dsp_buffer_ != NULL) dsp_buffer_->SetVCHConfig(vch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 CBufferScanHWUT::Print(FILE *f)
{
int i;
uint64 size_mem = 0;

   if (buffer_data_ != NULL) size_mem += buffer_data_->Print(f);
   if (buffer_data_lost_ != NULL) size_mem += buffer_data_lost_->Print(f);
   if (buffer_data_int8_ != NULL) size_mem += buffer_data_int8_->Print(f);
   if (dsp_buffer_ != NULL) size_mem += dsp_buffer_->Print(f);
   if (buffer_acq_counter_ != NULL) size_mem += buffer_acq_counter_->Print(f);
   if (buffer_trg_counter_ != NULL) size_mem += buffer_trg_counter_->Print(f);
   if (buffer_time_stamp_ != NULL) size_mem += buffer_time_stamp_->Print(f);
   if (buffer_trigger_error_ != NULL) size_mem += buffer_trigger_error_->Print(f);
   if (buffer_memory_free_ != NULL) size_mem += buffer_memory_free_->Print(f);
   if (buffer_user_tag_ != NULL) size_mem += buffer_user_tag_->Print(f);

   for (i=0; i<buffer_hw_gate_.size(); i++)
   {
      if (buffer_hw_gate_[i].peak_ad_value != NULL)
         size_mem += buffer_hw_gate_[i].peak_ad_value->Print(f);
      if (buffer_hw_gate_[i].position_sample != NULL)
         size_mem += buffer_hw_gate_[i].position_sample->Print(f);
      if (buffer_hw_gate_[i].start_sample != NULL)
         size_mem += buffer_hw_gate_[i].start_sample->Print(f);
      if (buffer_hw_gate_[i].alarm != NULL)
         size_mem += buffer_hw_gate_[i].alarm->Print(f);
   }
   for (i = 0; i < buffer_encoder_value_.size(); i++)
   {
       if (buffer_encoder_value_[i] != NULL)
           size_mem += buffer_encoder_value_[i]->Print(f);
   }
   for (i = 0; i < buffer_encoder_index_.size(); i++)
   {
       if (buffer_encoder_index_[i] != NULL)
           size_mem += buffer_encoder_index_[i]->Print(f);
   }
   return size_mem;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 CBufferScanHWUT::GetMemory(void)
{
int i;
uint64 result = 0;

   if (buffer_data_ != NULL) result += buffer_data_->GetMemory();
   if (buffer_data_lost_ != NULL) result += buffer_data_lost_->GetMemory();
   if (buffer_data_int8_ != NULL) result += buffer_data_int8_->GetMemory();
   if (buffer_acq_counter_ != NULL) result += buffer_acq_counter_->GetMemory();
   if (buffer_trg_counter_ != NULL) result += buffer_trg_counter_->GetMemory();
   if (buffer_time_stamp_ != NULL) result += buffer_time_stamp_->GetMemory();
   if (buffer_trigger_error_ != NULL) result += buffer_trigger_error_->GetMemory();
   if (buffer_memory_free_ != NULL) result += buffer_memory_free_->GetMemory();
   if (buffer_user_tag_ != NULL) result += buffer_user_tag_->GetMemory();   
   if (dsp_buffer_ != NULL) result += dsp_buffer_->GetMemory();

   for (i=0; i<buffer_hw_gate_.size(); i++)
   {
      if (buffer_hw_gate_[i].peak_ad_value != NULL)
         result += buffer_hw_gate_[i].peak_ad_value->GetMemory();
      if (buffer_hw_gate_[i].position_sample != NULL)
         result += buffer_hw_gate_[i].position_sample->GetMemory();
      if (buffer_hw_gate_[i].start_sample != NULL)
         result += buffer_hw_gate_[i].start_sample->GetMemory();
      if (buffer_hw_gate_[i].alarm != NULL)
         result += buffer_hw_gate_[i].alarm->GetMemory();
   }
   for (i = 0; i < buffer_encoder_value_.size(); i++)
   {
       if (buffer_encoder_value_[i] != NULL)
           result += buffer_encoder_value_[i]->GetMemory();
   }
   for (i = 0; i < buffer_encoder_index_.size(); i++)
   {
       if (buffer_encoder_index_[i] != NULL)
           result += buffer_encoder_index_[i]->GetMemory();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::MemoryResize(int n_samples, int n_lines_trg, int n_lines_aux)
{
   int i, n_encoders, result = EBUF_NONE, size_data, error;
   char str[255];

   try
   {
       if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);

       // Memory Resize --> Data Scan
       if (get_data_)
       {
           sprintf(str, "(ch %d) Original Data", vch_->id);
           switch (gb_ascan_data_format)
           {
           case ACQ_DATA_FORMAT_db_int8: size_data = sizeof(char); break;
           case ACQ_DATA_FORMAT_db_uint8: size_data = sizeof(char); break;
           default: gb_ascan_data_format = ACQ_DATA_FORMAT_int16; size_data = sizeof(short int); break;
           }
           buffer_data_ = CBufferScan_Resize(buffer_data_, n_lines_trg, gb_memory_data_cube ? n_lines_aux : 1, n_samples, size_data, lshift_, &error, AnsiString(str));
           if (error < 0) return RLOG(error);
       }
       else
       {
           if (buffer_data_ != NULL) delete buffer_data_;
           buffer_data_ = NULL;
           if (buffer_data_int8_ != NULL) delete buffer_data_int8_;
           buffer_data_int8_ = NULL;
       }

       // Memory Resize --> Data Scan Lost
       if (get_data_lost)
       {
           sprintf(str, "(ch %d) Data Lost", vch_->id);
           buffer_data_lost_ = CBufferScan_Resize(buffer_data_lost_, n_lines_trg, n_lines_aux, 1, sizeof(unsigned char), lshift_, &error, AnsiString(str));
           if (error < 0) return RLOG(error);
           buffer_data_lost_->ClearBufferValue(1);
       }
       else
       {
           if (buffer_data_lost_ != NULL) delete buffer_data_lost_;
           buffer_data_lost_ = NULL;
       }

       // Memory Resize --> Acq. Counter Scan
       if (get_counter_)
       {
           buffer_acq_counter_ = CBufferScan_Resize(buffer_acq_counter_, n_lines_trg, n_lines_aux, 1, sizeof(unsigned long), lshift_, &error, "Acq. Counter");
           if (error < 0) return RLOG(error);
           buffer_trg_counter_ = CBufferScan_Resize(buffer_trg_counter_, n_lines_trg, n_lines_aux, 1, sizeof(unsigned long), lshift_, &error, "Trg. Counter");
           if (error < 0) return RLOG(error);
           buffer_memory_free_ = CBufferScan_Resize(buffer_memory_free_, n_lines_trg, n_lines_aux, 1, sizeof(unsigned short), lshift_, &error, "Trg. Counter");
           if (error < 0) return RLOG(error);
           buffer_user_tag_ = CBufferScan_Resize(buffer_user_tag_, n_lines_trg, n_lines_aux, 1, sizeof(unsigned long), lshift_, &error, "User Tag");
           if (error < 0) return RLOG(error);
       }
       else
       {
           if (buffer_acq_counter_ != NULL) delete buffer_acq_counter_;
           buffer_acq_counter_ = NULL;
           if (buffer_trg_counter_ != NULL) delete buffer_trg_counter_;
           buffer_trg_counter_ = NULL;
           if (buffer_memory_free_ != NULL) delete buffer_memory_free_;
           buffer_memory_free_ = NULL;
           if (buffer_user_tag_ != NULL) delete buffer_user_tag_;
           buffer_user_tag_ = NULL; 
       }

       // Memory Resize --> Time Stamp Scan
       if (get_time_stamp_)
       {
           buffer_time_stamp_ = CBufferScan_Resize(buffer_time_stamp_, n_lines_trg, n_lines_aux, 1, sizeof(unsigned long), lshift_, &error, "Time Stamp");
            if (error < 0) return RLOG(error);
        }
      else
      {
         if (buffer_time_stamp_ != NULL) delete buffer_time_stamp_;
         buffer_time_stamp_ = NULL;
      }

        // Memory Resize --> Encoders Scan
        if (get_encoder_)
        {
            n_encoders = UT_InfoMaxEncodersNumber();
            if (n_encoders != buffer_encoder_value_.size()) buffer_encoder_value_.resize(n_encoders);
            for (i = 0; i < n_encoders; i++)
            {
                sprintf(str, "Encoder Value %d", i);
                buffer_encoder_value_[i] = CBufferScan_Resize(buffer_encoder_value_[i], n_lines_trg, n_lines_aux, 1, sizeof(long), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);
            }

            if (n_encoders != buffer_encoder_index_.size()) buffer_encoder_index_.resize(n_encoders);
            for (i = 0; i < n_encoders; i++)
            {
                sprintf(str, "Encoder index %d", i);
                buffer_encoder_index_[i] = CBufferScan_Resize(buffer_encoder_index_[i], n_lines_trg, n_lines_aux, 1, sizeof(unsigned long), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);
            }
        }
        else
        {
            for (i = 0; i < buffer_encoder_value_.size(); i++)
            {
                if (buffer_encoder_value_[i] != NULL) delete buffer_encoder_value_[i];
                buffer_encoder_value_[i] = NULL;
            }
            buffer_encoder_value_.clear();

            for (i = 0; i < buffer_encoder_index_.size(); i++)
            {
                if (buffer_encoder_index_[i] != NULL) delete buffer_encoder_index_[i];
                    buffer_encoder_index_[i] = NULL;
            }
            buffer_encoder_index_.clear();
        }

      // Memory Resize --> Status Scan
      if (get_status_)
      {
          buffer_trigger_error_ = CBufferScan_Resize(buffer_trigger_error_, n_lines_trg, n_lines_aux, 1, sizeof(unsigned short), lshift_, &error, "Status Word");
          if (error < 0) return RLOG(error);
      }
      else
      {
         if (buffer_trigger_error_ != NULL) delete buffer_trigger_error_;
         buffer_trigger_error_ = NULL;
      }

      if ((result = MemoryResize_HWGates(n_lines_trg, n_lines_aux)) < 0) { RLOG(result); }

      n_samples_ = n_samples;
      n_lines_trg_ = n_lines_trg;
      n_lines_aux_ = n_lines_aux;
      index_auxiliar_ = 0;
   }
   __finally
   {
      if (result < 0) MemoryFree();
      update_memory_resize_ = false;
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::UpdateConfig(void)
{
   int result, n_samples, n_lines_trg, n_lines_aux;

try
{
   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
   if ((n_lines_trg = UT_GetScanLinesTrigger()) < 0) return RLOG(n_lines_trg);
   if ((n_lines_aux = UT_GetScanLinesAuxiliar()) < 0) return RLOG(n_lines_aux);
   if ((n_samples = DSC_GetAScanDataNumber(vch_->id)) < 0) return RLOG(n_samples);
   if ((result = MemoryResize(n_samples, n_lines_trg, n_lines_aux)) < 0) { RLOG(result); }

   if (dsp_buffer_ != NULL)
   {
       dsp_buffer_->UpdateConfig();
      //if ((result = dsp_buffer_->UpdateConfig()) < 0) return RLOG(result);
   }
}
__finally
{
   if (result < 0) MemoryFree();
   update_memory_resize_ = false;
}
return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::UpdateMemoryResize(void)
{
   int result = EBUF_NONE;

   if (update_memory_resize_)
   {
      if ((result = UpdateConfig()) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferScanHWUT::SetUpdateMemoryResize(void)
{
   update_memory_resize_ = true;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::MemoryResize_HWGates(int n_lines_trg, int n_lines_aux)
{
   int result, gate, size_data, error;
   char str[255];
   int n_hw_gates = UT_RangeHWGatesNumber();

    // Memory Resize --> HW Gate Scan
    if (n_hw_gates != buffer_hw_gate_.size())
    {
        MemoryFree_HWGate();
        buffer_hw_gate_.resize(n_hw_gates);
    }
    if (get_hw_gate_)
    {
        for (gate = 0; gate < buffer_hw_gate_.size(); gate++)
        {
            if (vch_->id < 0 || vch_->id >= hw_ch.size()) return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
            if ((result = hw_ch[vch_->id]->GetGateEnable(gate)) < 0) MemoryFree_HWGate(gate);
            else if (result == 1)
            {
                sprintf(str, "(Ch %d) HW Gate %d - Peak AD value", vch_->id, gate);
                switch (gb_hw_gate_data_format)
                {
                case ACQ_DATA_FORMAT_db_int8: size_data = sizeof(char); break;
                case ACQ_DATA_FORMAT_db_uint8: size_data = sizeof(char); break;
                default: gb_hw_gate_data_format = ACQ_DATA_FORMAT_int16; size_data = sizeof(short int); break;
                }

                buffer_hw_gate_[gate].peak_ad_value = CBufferScan_Resize(buffer_hw_gate_[gate].peak_ad_value, n_lines_trg, n_lines_aux, 1, size_data, lshift_, &error, AnsiString(str));
                sprintf(str, "(Ch %d) HW Gate %d - Position Sample", vch_->id, gate);
                buffer_hw_gate_[gate].position_sample = CBufferScan_Resize(buffer_hw_gate_[gate].position_sample, n_lines_trg, n_lines_aux, 1, sizeof(short int), lshift_, &error, AnsiString(str));
                sprintf(str, "(Ch %d) HW Gate %d - Start Sample", vch_->id, gate);
                buffer_hw_gate_[gate].start_sample = CBufferScan_Resize(buffer_hw_gate_[gate].start_sample, n_lines_trg, n_lines_aux, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
                sprintf(str, "(Ch %d) HW Gate %d - Alarm", vch_->id, gate);
                buffer_hw_gate_[gate].alarm = CBufferScan_Resize(buffer_hw_gate_[gate].alarm, n_lines_trg, n_lines_aux, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
                buffer_hw_gate_[gate].enabled = true;
            }
            else MemoryFree_HWGate(gate);
        }
    }
    else MemoryFree_HWGate();
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::MemoryResize_HWGate(void)
{
   int result, n_lines_trg, n_lines_aux;
  
   if ((n_lines_trg = UT_GetScanLinesTrigger()) < 0) return RLOG(n_lines_trg);
   if ((n_lines_aux = UT_GetScanLinesAuxiliar()) < 0) return RLOG(n_lines_aux);
   if ((result = MemoryResize_HWGates(n_lines_trg, n_lines_aux)) < 0) return RLOG(result);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::MemoryResize_HWGate (int n_lines_trg, int n_lines_aux, int gate)
{
int size_data, error;
char str[255];

    if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);

   // Memory Resize --> HW Gate Scan
    if (gate < buffer_hw_gate_.size())
    {
        if (vch_->id < 0 || vch_->id >= hw_ch.size()) return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
        sprintf(str, "(Ch %d) HW Gate %d - Peak AD value",vch_->id, gate);
        switch (gb_hw_gate_data_format)
        {
        case ACQ_DATA_FORMAT_db_int8: size_data = sizeof(char); break;
        case ACQ_DATA_FORMAT_db_uint8: size_data = sizeof(char); break;
        default: gb_hw_gate_data_format = ACQ_DATA_FORMAT_int16; size_data = sizeof(short int); break;
        }

        buffer_hw_gate_[gate].peak_ad_value = CBufferScan_Resize (buffer_hw_gate_[gate].peak_ad_value, n_lines_trg_, n_lines_aux_, 1, size_data, lshift_, &error, AnsiString(str));
        if (error < 0) return RLOG(error);
        sprintf(str, "(Ch %d) HW Gate %d - Position Sample",vch_->id, gate);
        buffer_hw_gate_[gate].position_sample = CBufferScan_Resize (buffer_hw_gate_[gate].position_sample, n_lines_trg_, n_lines_aux_, 1, sizeof(short int), lshift_, &error, AnsiString(str));
        if (error < 0) return RLOG(error);
        sprintf(str, "(Ch %d) HW Gate %d - Start Sample",vch_->id, gate);
        buffer_hw_gate_[gate].start_sample = CBufferScan_Resize (buffer_hw_gate_[gate].start_sample, n_lines_trg_, n_lines_aux_, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
        if (error < 0) return RLOG(error);
        sprintf(str, "(Ch %d) HW Gate %d - Alarm",vch_->id, gate);
        buffer_hw_gate_[gate].alarm = CBufferScan_Resize (buffer_hw_gate_[gate].alarm, n_lines_trg_, n_lines_aux_, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
        if (error < 0) return RLOG(error);
        buffer_hw_gate_[gate].enabled = true;
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::MemoryResize_HWGate(int gate)
{
   int result, size_data, error;
   char str[255];

   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);

   // Memory Resize --> HW Gate Scan
   if (gate < buffer_hw_gate_.size())
   {
      if (vch_->id < 0 || vch_->id >= hw_ch.size()) return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
      if ((result = hw_ch[vch_->id]->GetGateEnable(gate)) < 0) MemoryFree_HWGate(gate);
      else if (result == 1)
      {
         sprintf(str, "(Ch %d) HW Gate %d - Peak AD value", vch_->id, gate);
         switch (gb_hw_gate_data_format)
         {
         case ACQ_DATA_FORMAT_db_int8: size_data = sizeof(char); break;
         case ACQ_DATA_FORMAT_db_uint8: size_data = sizeof(char); break;
         default: gb_hw_gate_data_format = ACQ_DATA_FORMAT_int16; size_data = sizeof(short int); break;
         }

         buffer_hw_gate_[gate].peak_ad_value = CBufferScan_Resize(buffer_hw_gate_[gate].peak_ad_value, n_lines_trg_, n_lines_aux_, 1, size_data, lshift_, &error, AnsiString(str));
         if (error < 0) return RLOG(error);
         sprintf(str, "(Ch %d) HW Gate %d - Position Sample", vch_->id, gate);
         buffer_hw_gate_[gate].position_sample = CBufferScan_Resize(buffer_hw_gate_[gate].position_sample, n_lines_trg_, n_lines_aux_, 1, sizeof(short int), lshift_, &error, AnsiString(str));
         if (error < 0) return RLOG(error);
         sprintf(str, "(Ch %d) HW Gate %d - Start Sample", vch_->id, gate);
         buffer_hw_gate_[gate].start_sample = CBufferScan_Resize(buffer_hw_gate_[gate].start_sample, n_lines_trg_, n_lines_aux_, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
         if (error < 0) return RLOG(error);
         sprintf(str, "(Ch %d) HW Gate %d - Alarm", vch_->id, gate);
         buffer_hw_gate_[gate].alarm = CBufferScan_Resize(buffer_hw_gate_[gate].alarm, n_lines_trg_, n_lines_aux_, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
         if (error < 0) return RLOG(error);
         buffer_hw_gate_[gate].enabled = true;
      }
      else MemoryFree_HWGate(gate);
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::MemoryFree_HWGate(int id_gate)
{
int gate;

   if (id_gate < 0)
   {
      for (gate=0; gate<buffer_hw_gate_.size(); gate++)
      {
         if (buffer_hw_gate_[gate].peak_ad_value != NULL) delete buffer_hw_gate_[gate].peak_ad_value;
         buffer_hw_gate_[gate].peak_ad_value = NULL;

         if (buffer_hw_gate_[gate].position_sample != NULL) delete buffer_hw_gate_[gate].position_sample;
         buffer_hw_gate_[gate].position_sample = NULL;

         if (buffer_hw_gate_[gate].start_sample != NULL) delete buffer_hw_gate_[gate].start_sample;
         buffer_hw_gate_[gate].start_sample = NULL;

         if (buffer_hw_gate_[gate].alarm != NULL) delete buffer_hw_gate_[gate].alarm;
         buffer_hw_gate_[gate].alarm = NULL;
         buffer_hw_gate_[gate].enabled = false;
      }
      buffer_hw_gate_.clear();
   }
   else if (id_gate < buffer_hw_gate_.size())
   {
      if (buffer_hw_gate_[id_gate].peak_ad_value != NULL) delete buffer_hw_gate_[id_gate].peak_ad_value;
      buffer_hw_gate_[id_gate].peak_ad_value = NULL;

      if (buffer_hw_gate_[id_gate].position_sample != NULL) delete buffer_hw_gate_[id_gate].position_sample;
      buffer_hw_gate_[id_gate].position_sample = NULL;

      if (buffer_hw_gate_[id_gate].start_sample != NULL) delete buffer_hw_gate_[id_gate].start_sample;
      buffer_hw_gate_[id_gate].start_sample = NULL;

      if (buffer_hw_gate_[id_gate].alarm != NULL) delete buffer_hw_gate_[id_gate].alarm;
      buffer_hw_gate_[id_gate].alarm = NULL;
      buffer_hw_gate_[id_gate].enabled = false;
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::MemoryFree(void)
{
    int i;

   last_index_trigger_hw_gate_ = 0;
   last_index_auxiliar_hw_gate_ = 0;
   MemoryFree_HWGate();
   if (buffer_data_ != NULL) delete buffer_data_;
   buffer_data_ = NULL;
   if (buffer_data_lost_ != NULL) delete buffer_data_lost_;
   buffer_data_lost_ = NULL;
   if (buffer_data_int8_ != NULL) delete buffer_data_int8_;
   buffer_data_int8_ = NULL;
   // Memory Free --> Acq. Counter Scan
   if (buffer_acq_counter_ != NULL) delete buffer_acq_counter_;
   buffer_acq_counter_ = NULL;

   // Memory Free --> Trg. Counter Scan
   if (buffer_trg_counter_ != NULL) delete buffer_trg_counter_;
   buffer_trg_counter_ = NULL;

   // Memory Free --> HE Free Memory
   if (buffer_memory_free_ != NULL) delete buffer_memory_free_;
   buffer_memory_free_ = NULL;

   // Memory Free --> User Tag Scan
   if (buffer_user_tag_ != NULL) delete buffer_user_tag_;
   buffer_user_tag_ = NULL;

   // Memory Free --> Time Stamp Scan
   if (buffer_time_stamp_ != NULL) delete buffer_time_stamp_;
   buffer_time_stamp_ = NULL;

   // Memory Free --> Encoders Scan
   for (i = 0; i < buffer_encoder_value_.size(); i++)
   {
       if (buffer_encoder_value_[i] != NULL) delete buffer_encoder_value_[i];
       buffer_encoder_value_[i] = NULL;
   }
   buffer_encoder_value_.clear();

   for (i = 0; i < buffer_encoder_index_.size(); i++)
   {
       if (buffer_encoder_index_[i] != NULL) delete buffer_encoder_index_[i];
       buffer_encoder_index_[i] = NULL;
   }
   buffer_encoder_index_.clear();

   // Memory Free --> Status Scan
   if (buffer_trigger_error_ != NULL) delete buffer_trigger_error_;
   buffer_trigger_error_ = NULL;

   //if (dsp_buffer_ != NULL) delete dsp_buffer_;
   //dsp_buffer_ = NULL;
   n_lines_trg_ = 0;
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CBufferScanHWUT::GetHWGateEnabled (int gate)
{
bool result = false;

   if (gate < buffer_hw_gate_.size()) result = buffer_hw_gate_[gate].enabled;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteData (short int *data, unsigned long n_data, unsigned long index_trg, unsigned long index_aux)
{
int result;
unsigned char data_uchar;
vector<__int8> data_int8;
CPtr* cptr_data = NULL;

   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
   if (data == NULL || n_data == 0) return EBUF_NONE;
   if (buffer_data_ != NULL)
   {
       if (cfg_hw != NULL && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[vch_->id]->cfg_.rx) == 1)
       {
           switch (gb_ascan_data_format)
           {
           case ACQ_DATA_FORMAT_db_int8:
               data_int8.resize(n_data);
               for (int i = 0; i < n_data; i++) data_int8[i] = Round8((float)data[i] / (float)10.);
               if ((result = buffer_data_->Write(&data_int8[0], n_data, index_trg, index_aux)) < 0) return RLOG(result);
               break;
           case ACQ_DATA_FORMAT_db_uint8:
               data_int8.resize(n_data);
               for (int i = 0; i < n_data; i++) data_int8[i] = Round8((float)data[i] / (float)-10.);
               if ((result = buffer_data_->Write(&data_int8[0], n_data, index_trg, index_aux)) < 0) return RLOG(result);
               break;
           default:
               if ((result = buffer_data_->Write(data, n_data, index_trg, index_aux)) < 0) return RLOG(result);
               break;
           }
       }
       else
       {
           if ((result = buffer_data_->Write(data, n_data, index_trg, index_aux)) < 0) return RLOG(result);
       }
   }

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->WriteData(data, n_data, index_trg, index_aux)) < 0) return RLOG(result);
   }

   if (buffer_data_lost_ != NULL)
   {
       data_uchar = 1;
       if ((result = buffer_data_lost_->Write(&data_uchar, 1, index_trg, index_aux)) < 0) return RLOG(result);
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteHWGate (short int peak_ad_value, short int position_sample, unsigned short start_sample, unsigned short alarm, unsigned long index_trg, unsigned long index_aux, int gate)
{
int result;
__int8 data_int8, rd = 0;

   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
   if (gate < 0 || gate >= buffer_hw_gate_.size()) return ELOG(charEBUF_Parameter, EBUF_Parameter);
   if (buffer_hw_gate_[gate].peak_ad_value != NULL)
   {
      if (cfg_hw != NULL && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[vch_->id]->cfg_.rx) == 1)
      {
         switch(gb_hw_gate_data_format)
         {
         case ACQ_DATA_FORMAT_db_int8:
            data_int8 = Round8((float)peak_ad_value / (float)10.);
            if ((result = buffer_hw_gate_[gate].peak_ad_value->Write (&data_int8, 1, index_trg, index_aux)) < 0)
               return RLOG(result);
            break;
         case ACQ_DATA_FORMAT_db_uint8:
            data_int8 = Round8((float)peak_ad_value / (float)-10.);
            if ((result = buffer_hw_gate_[gate].peak_ad_value->Write (&data_int8, 1, index_trg, index_aux)) < 0)
               return RLOG(result);
            break;
         default:
            if ((result = buffer_hw_gate_[gate].peak_ad_value->Write (&peak_ad_value, 1, index_trg, index_aux)) < 0)
               return RLOG(result);
            break;
         }
      }
      else
      {
         if ((result = buffer_hw_gate_[gate].peak_ad_value->Write (&peak_ad_value, 1, index_trg, index_aux)) < 0)
            return RLOG(result);
      }
   }
   else {ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);}

   if (buffer_hw_gate_[gate].position_sample != NULL)
   {
      if ((result = buffer_hw_gate_[gate].position_sample->Write (&position_sample, 1, index_trg, index_aux)) < 0)
         return RLOG(result);
   }

   if (buffer_hw_gate_[gate].start_sample != NULL)
   {
      if ((result = buffer_hw_gate_[gate].start_sample->Write (&start_sample, 1, index_trg, index_aux)) < 0)
         return RLOG(result);
   }

   if (buffer_hw_gate_[gate].alarm != NULL)
   {
      if ((result = buffer_hw_gate_[gate].alarm->Write (&alarm, 1, index_trg, index_aux)) < 0)
         return RLOG(result);
   }
   last_index_trigger_hw_gate_ = index_trg;
   last_index_auxiliar_hw_gate_ = index_aux;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->WriteHWGate(peak_ad_value, position_sample, start_sample, alarm, index_trg, index_aux, gate)) < 0)
         return RLOG(result);
   }

   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteEncoderValue(long encoder_value, unsigned long index_trg, unsigned long index_aux, int id_encoder)
{
    int result;

    if (id_encoder < buffer_encoder_value_.size() && buffer_encoder_value_[id_encoder] != NULL)
    {
        if ((result = buffer_encoder_value_[id_encoder]->Write(&encoder_value, 1, index_trg, index_aux)) < 0)
            return RLOG(result);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteEncoderIndex(unsigned long encoder_index, unsigned long index_trg, unsigned long index_aux, int id_encoder)
{
    int result;

    if (id_encoder < buffer_encoder_index_.size() && buffer_encoder_index_[id_encoder] != NULL)
    {
        if ((result = buffer_encoder_index_[id_encoder]->Write(&encoder_index, 1, index_trg, index_aux)) < 0)
            return RLOG(result);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteAcqCounter(unsigned long data, unsigned long index_trg, unsigned long index_aux)
{
   int result;

   if (buffer_acq_counter_ != NULL)
   {
      if ((result = buffer_acq_counter_->Write(&data, 1, index_trg, index_aux)) < 0)
         return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteTrgCounter(unsigned long data, unsigned long index_trg, unsigned long index_aux)
{
   int result;

   if (buffer_trg_counter_ != NULL)
   {
      if ((result = buffer_trg_counter_->Write(&data, 1, index_trg, index_aux)) < 0)
         return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteTimeStamp(unsigned long data, unsigned long index_trg, unsigned long index_aux)
{
   int result;

   if (buffer_time_stamp_ != NULL)
   {
      if ((result = buffer_time_stamp_->Write(&data, 1, index_trg, index_aux)) < 0)
         return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteStatus(unsigned short data, unsigned long index_trg, unsigned long index_aux)
{
   int result;

   if (buffer_trigger_error_ != NULL)
   {
      if ((result = buffer_trigger_error_->Write(&data, 1, index_trg, index_aux)) < 0)
         return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteFreeMemory(unsigned short data, unsigned long index_trg, unsigned long index_aux)
{
    int result;

    if (buffer_memory_free_ != NULL)
    {
        if ((result = buffer_memory_free_->Write(&data, 1, index_trg, index_aux)) < 0)
            return RLOG(result);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::WriteUserTag(unsigned long data, unsigned long index_trg, unsigned long index_aux)
{
    int result;

    if (buffer_user_tag_ != NULL)
    {
        if ((result = buffer_user_tag_->Write(&data, 1, index_trg, index_aux)) < 0)
            return RLOG(result);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBuffer_TimeStamp(unsigned long* data, unsigned long size_data, unsigned long* n_data)
{
    int result = EBUF_NONE;

    if (buffer_time_stamp_ != NULL)
    {
        if ((result = buffer_time_stamp_->GetBufferData((unsigned char*)data, size_data, n_data, 0, 0)) < 0)
            return RLOG(result);
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBuffer_EncoderValue(long* data, unsigned long size_data, unsigned long* n_data, int id_encoder)
{
    int result = EBUF_NONE;

    if (id_encoder < buffer_encoder_value_.size() && buffer_encoder_value_[id_encoder] != NULL)
    {
        if ((result = buffer_encoder_value_[id_encoder]->GetBufferData((unsigned char*)data, size_data, n_data, 0, 0)) < 0)
            return RLOG(result);
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long CBufferScanHWUT::GetEncoderValue(unsigned long index_trg, unsigned long index_aux, int id_encoder)
{
    long result = 0;

    if (id_encoder >= 0 && id_encoder < buffer_encoder_value_.size() && buffer_encoder_value_[id_encoder] != NULL)
        buffer_encoder_value_[id_encoder]->GetBufferData(&result, 1, NULL, index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetEncoderIndex(unsigned long index_trg, unsigned long index_aux, int id_encoder)
{
    unsigned long result = 0;

    if (id_encoder >= 0 && id_encoder < buffer_encoder_index_.size() && buffer_encoder_index_[id_encoder] != NULL)
        buffer_encoder_index_[id_encoder]->GetBufferData(&result, 1, NULL, index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetAcqCounter(unsigned long index_trg, unsigned long index_aux)
{
    unsigned long result = 0;

    if (buffer_acq_counter_ != NULL) buffer_acq_counter_->GetBufferData(&result, 1, NULL, index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetTrgCounter(unsigned long index_trg, unsigned long index_aux)
{
    unsigned long result = 0;

    if (buffer_trg_counter_ != NULL) buffer_trg_counter_->GetBufferData(&result, 1, NULL, index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetTimeStamp(unsigned long index_trg, unsigned long index_aux)
{
    unsigned long result = 0;

    if (buffer_time_stamp_ != NULL) buffer_time_stamp_->GetBufferData(&result, 1, NULL, index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short CBufferScanHWUT::GetTriggerError(unsigned long index_trg, unsigned long index_aux)
{
    unsigned short result = 0;

    if (buffer_trigger_error_ != NULL) buffer_trigger_error_->GetBufferData(&result, 1, NULL, index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned char CBufferScanHWUT::GetDataLost(unsigned long index_trg, unsigned long index_aux)
{
    unsigned char result = 1;

    if (buffer_data_lost_ != NULL) buffer_data_lost_->GetBufferData(&result, 1, NULL, index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short CBufferScanHWUT::GetFreeMemory(unsigned long index_trg, unsigned long index_aux)
{
    unsigned short result = 0;

    if (buffer_memory_free_ != NULL) buffer_memory_free_->GetBufferData(&result, 1, NULL, index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetUserTag(unsigned long index_trg, unsigned long index_aux)
{
    unsigned long result = 0;

    if (buffer_user_tag_ != NULL) buffer_user_tag_->GetBufferData(&result, 1, NULL, index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long CBufferScanHWUT::GetEncoderValueLast(unsigned long *index_trg, unsigned long *index_aux, int id_encoder)
{
    long result = 0;
    unsigned long i_trg, i_aux;

    if (id_encoder >= 0 && id_encoder < buffer_encoder_value_.size() && buffer_encoder_value_[id_encoder] != NULL)
    {
        i_trg = buffer_encoder_value_[id_encoder]->GetTriggerIndexLast();
        i_aux = buffer_encoder_value_[id_encoder]->GetAuxiliarIndexLast();
        buffer_encoder_value_[id_encoder]->GetBufferData(&result, 1, NULL, i_trg, i_aux);
        if (index_trg != NULL) *index_trg = i_trg;
        if (index_aux != NULL) *index_aux = i_aux;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetEncoderIndexLast(unsigned long *index_trg, unsigned long *index_aux, int id_encoder)
{
    unsigned long result = 0;
    unsigned long i_trg, i_aux;

    if (id_encoder >= 0 && id_encoder < buffer_encoder_index_.size() && buffer_encoder_index_[id_encoder] != NULL)
    {
        i_trg = buffer_encoder_value_[id_encoder]->GetTriggerIndexLast();
        i_aux = buffer_encoder_value_[id_encoder]->GetAuxiliarIndexLast();
        buffer_encoder_index_[id_encoder]->GetBufferData(&result, 1, NULL, i_trg, i_aux);
        if (index_trg != NULL) *index_trg = i_trg;
        if (index_aux != NULL) *index_aux = i_aux;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetAcqCounterLast(unsigned long* index_trg, unsigned long* index_aux)
{
    unsigned long result = 0;
    unsigned long i_trg, i_aux;

    if (buffer_acq_counter_ != NULL)
    {
        i_trg = buffer_acq_counter_->GetTriggerIndexLast();
        i_aux = buffer_acq_counter_->GetAuxiliarIndexLast();
        buffer_acq_counter_->GetBufferData(&result, 1, NULL, i_trg, i_aux);
        if (index_trg != NULL) *index_trg = i_trg;
        if (index_aux != NULL) *index_aux = i_aux;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetTrgCounterLast(unsigned long* index_trg, unsigned long* index_aux)
{
    unsigned long result = 0;
    unsigned long i_trg, i_aux;

    if (buffer_trg_counter_ != NULL)
    {
        i_trg = buffer_trg_counter_->GetTriggerIndexLast();
        i_aux = buffer_trg_counter_->GetAuxiliarIndexLast();
        buffer_trg_counter_->GetBufferData(&result, 1, NULL, i_trg, i_aux);
        if (index_trg != NULL) *index_trg = i_trg;
        if (index_aux != NULL) *index_aux = i_aux;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetTimeStampLast(unsigned long* index_trg, unsigned long* index_aux)
{
    unsigned long result = 0;
    unsigned long i_trg, i_aux;

    if (buffer_time_stamp_ != NULL)
    {
        i_trg = buffer_time_stamp_->GetTriggerIndexLast();
        i_aux = buffer_time_stamp_->GetAuxiliarIndexLast();
        buffer_time_stamp_->GetBufferData(&result, 1, NULL, i_trg, i_aux);
        if (index_trg != NULL) *index_trg = i_trg;
        if (index_aux != NULL) *index_aux = i_aux;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short CBufferScanHWUT::GetTriggerErrorLast(unsigned long* index_trg, unsigned long* index_aux)
{
    unsigned short result = 0;
    unsigned long i_trg, i_aux;

    if (buffer_time_stamp_ != NULL)
    {
        i_trg = buffer_trigger_error_->GetTriggerIndexLast();
        i_aux = buffer_trigger_error_->GetAuxiliarIndexLast();
        buffer_trigger_error_->GetBufferData(&result, 1, NULL, i_trg, i_aux);
        if (index_trg != NULL) *index_trg = i_trg;
        if (index_aux != NULL) *index_aux = i_aux;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned char CBufferScanHWUT::GetDataLostLast(unsigned long* index_trg, unsigned long* index_aux)
{
    unsigned char result = 1;
    unsigned long i_trg, i_aux;

    if (buffer_data_lost_ != NULL)
    {
        i_trg = buffer_data_lost_->GetTriggerIndexLast();
        i_aux = buffer_data_lost_->GetAuxiliarIndexLast();
        buffer_data_lost_->GetBufferData(&result, 1, NULL, i_trg, i_aux);
        if (index_trg != NULL) *index_trg = i_trg;
        if (index_aux != NULL) *index_aux = i_aux;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short CBufferScanHWUT::GetFreeMemoryLast(unsigned long* index_trg, unsigned long* index_aux)
{
    unsigned short result = 0;
    unsigned long i_trg, i_aux;

    if (buffer_memory_free_ != NULL)
    {
        i_trg = buffer_memory_free_->GetTriggerIndexLast();
        i_aux = buffer_memory_free_->GetAuxiliarIndexLast();
        buffer_memory_free_->GetBufferData(&result, 1, NULL, i_trg, i_aux);
        if (index_trg != NULL) *index_trg = i_trg;
        if (index_aux != NULL) *index_aux = i_aux;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferScanHWUT::GetUserTagLast(unsigned long* index_trg, unsigned long* index_aux)
{
    unsigned long result = 0;
    unsigned long i_trg, i_aux;

    if (buffer_user_tag_ != NULL)
    {
        i_trg = buffer_user_tag_->GetTriggerIndexLast();
        i_aux = buffer_user_tag_->GetAuxiliarIndexLast();
        buffer_user_tag_->GetBufferData(&result, 1, NULL, i_trg, i_aux);
        if (index_trg != NULL) *index_trg = i_trg;
        if (index_aux != NULL) *index_aux = i_aux;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferScanData(void* data, unsigned long size_data, unsigned long* n_data)
{
   int result = EBUF_NONE;

   if ((result = DSP_GetBuffer_ScanData((short int*)data, size_data, n_data)) < 0)
      return RLOG(result);

   if (result == 0 && buffer_data_ != NULL)
   {
      if ((result = buffer_data_->GetBufferData((unsigned char*)data, size_data, n_data, 0, 0)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *CBufferScanHWUT::GetPtrBufferBScanData (unsigned long index_aux, bool safe_access)
{
CPtr *result = NULL;

   if (buffer_data_ != NULL) result = buffer_data_->GetPtrBufferData(index_aux, 0, safe_access);
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferBScanData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar)
{
int result = EBUF_NONE;
unsigned long idx_trigger = 0, n_zeros = 0, bscan_offset = 0;
int offset_line = OffsetLine();

    if (offset_line != 0 && index_auxiliar % 2 == 0)
    {
        n_zeros = abs(offset_line) * n_samples_;
        if (offset_line < 0)
        {
            size_data - n_zeros;
            memset((short int*)data + (size_data - n_zeros), 0, n_zeros * 2);
            idx_trigger = abs(offset_line);
        }
        else if (offset_line > 0)
        {
            memset((short int*)data, 0, n_zeros * 2);
            bscan_offset = n_zeros;
        }
        if (idx_trigger < 0) idx_trigger = 0;
        else if (index_trigger > n_lines_trg_) idx_trigger = index_trigger;
        size_data -= n_zeros;
    }

    if ((result = DSP_GetBuffer_TriggerLineData((short int *)data + bscan_offset, size_data, n_data, idx_trigger, index_auxiliar)) < 0) return RLOG(result);
    if (result == 0 && buffer_data_ != NULL)
    {
        if ((result = buffer_data_->GetBufferData ((unsigned char *)data + bscan_offset * 2, size_data, n_data, idx_trigger, index_auxiliar)) < 0) return RLOG(result);
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferBScanLastData ( void *data,
                                          unsigned long size_data,
                                          unsigned long *n_data,
                                          unsigned long *index_auxiliar)
{
int result = EBUF_NONE;

    if (buffer_data_ != NULL)
    {
        if ((result = buffer_data_->GetBufferAuxiliarLineLastData (data, size_data, n_data, index_auxiliar)) < 0) return RLOG(result);
    }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferBScanTriggerData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, unsigned long start_ascan)
{
int result = EBUF_NONE;

    if (buffer_data_ != NULL)
    {
        if ((result = buffer_data_->GetBufferData ((unsigned char *)data, size_data, n_data, start_ascan, index_auxiliar)) < 0) return RLOG(result);
    }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferAScanLastData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_trigger, unsigned long *index_auxiliar)
{
int result = EBUF_NONE;

   if ((result = DSP_GetBuffer_LastData((short int*)data, size_data, n_data, index_trigger, index_auxiliar)) < 0) return RLOG(result);

   if (result == 0 && buffer_data_ != NULL)
   {
      if ((result = buffer_data_->GetBufferLastData (data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferLastIndex(unsigned long* index_trigger, unsigned long* index_auxiliar)
{
   int result = EBUF_NONE;

   if ((result = buffer_data_->GetBufferLastIndex(index_trigger, index_auxiliar)) < 0)
      return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferAScanData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar)
{
int result = EBUF_NONE;
unsigned long block_size;
unsigned long idx_trigger = index_trigger;
int offset_line = OffsetLine();

   if (n_data != NULL) *n_data = 0;

   if (offset_line != 0 && index_auxiliar % 2 == 0)
   {
       idx_trigger = index_trigger - offset_line;
       if (idx_trigger < 0) idx_trigger = 0;
       else if (index_trigger > n_lines_trg_) idx_trigger = index_trigger;
   }

   if ((result = DSP_GetBuffer_ImageData((short int*)data, size_data, n_data, idx_trigger, index_auxiliar)) < 0) return RLOG(result);

   if (result == 0 && buffer_data_ != NULL)
   {
      block_size = buffer_data_->GetBufferBlockSize();
      if (size_data < block_size) return ELOG(charEBUF_Parameter, EBUF_Parameter);
      if ((result = buffer_data_->GetBufferData(data, block_size, n_data, idx_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      if (n_data != NULL) *n_data = block_size;
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferHWGateLastData (void *peak_ad_value,
                                                short int *position_sample,
                                                unsigned short *start_sample,
                                                float *peak_value,
                                                float *position_time,
                                                unsigned short *alarm,
                                                unsigned long *index_trigger,
                                                unsigned long *index_auxiliar,
                                                int id_gate)
{
int result = 0;
unsigned long data_ulong = numeric_limits<unsigned long>::max(), index_trg = numeric_limits<unsigned long>::max();
unsigned long index_aux = numeric_limits<unsigned long>::max();
bool trg_line = false;


   if (id_gate < 0 || id_gate >= buffer_hw_gate_.size()) return EBUF_NONE;
   if (buffer_hw_gate_[id_gate].peak_ad_value != NULL)
   {
      index_trg = buffer_hw_gate_[id_gate].peak_ad_value->GetTriggerIndexLast();
      index_trg = index_trg < data_ulong ? index_trg : data_ulong;
      index_aux = buffer_hw_gate_[id_gate].peak_ad_value->GetAuxiliarIndexLast();
      index_aux = index_aux < data_ulong ? index_aux : data_ulong;
      trg_line = true;
   }
   if (buffer_hw_gate_[id_gate].position_sample != NULL)
   {
      data_ulong = buffer_hw_gate_[id_gate].position_sample->GetTriggerIndexLast();
      index_trg = index_trg < data_ulong ? index_trg : data_ulong;
      data_ulong = buffer_hw_gate_[id_gate].position_sample->GetAuxiliarIndexLast();
      index_aux = index_aux < data_ulong ? index_aux : data_ulong;
      trg_line = true;
   }
   if (buffer_hw_gate_[id_gate].start_sample != NULL)
   {
      data_ulong = buffer_hw_gate_[id_gate].start_sample->GetTriggerIndexLast();
      index_trg = index_trg < data_ulong ? index_trg : data_ulong;
      data_ulong = buffer_hw_gate_[id_gate].start_sample->GetAuxiliarIndexLast();
      index_aux = index_aux < data_ulong ? index_aux : data_ulong;
      trg_line = true;
   }
   if (buffer_hw_gate_[id_gate].alarm != NULL)
   {
      data_ulong = buffer_hw_gate_[id_gate].alarm->GetTriggerIndexLast();
      index_trg = index_trg < data_ulong ? index_trg : data_ulong;
      data_ulong = buffer_hw_gate_[id_gate].alarm->GetAuxiliarIndexLast();
      index_aux = index_aux < data_ulong ? index_aux : data_ulong;
      trg_line = true;
   }

   if (trg_line)
   {
      if ((result = GetPtrBufferHWGate ((short int *)peak_ad_value, position_sample, start_sample, alarm, index_trg, index_aux, id_gate)) < 0)
         return RLOG(result);

      if (index_trigger != NULL) *index_trigger = index_trg;
      if (index_auxiliar != NULL) *index_auxiliar = index_aux;
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferHWGate_PeakADValue (void *data, unsigned long size_data, unsigned long *n_data, int gate)
{
int result = EBUF_NONE;

    if (n_data != NULL) *n_data = 0;
    if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->GetBuffer_HWGate_PeakADValue(data, size_data, n_data, gate)) < 0)
         return RLOG(result);
   }
   if (result == 0)
   {
      if (gate >= 0 && gate < buffer_hw_gate_.size() && buffer_hw_gate_[gate].peak_ad_value != NULL)
      {
         if ((result = buffer_hw_gate_[gate].peak_ad_value->GetBufferData((unsigned char*)data, size_data, n_data, 0, 0)) < 0)
            return RLOG(result);
      }
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferHWGate_PositionSample (  short int *data,
                                                            unsigned long size_data,
                                                            unsigned long *n_data,
                                                            int gate)
{
int result = EBUF_NONE;

   if (gate >= 0 && gate < buffer_hw_gate_.size() && buffer_hw_gate_[gate].position_sample != NULL)
   {
      if ((result = buffer_hw_gate_[gate].position_sample->GetBufferData ( (unsigned char *)data,
                                                                           size_data,
                                                                           n_data,
                                                                           0,
                                                                           0)) < 0)
         return RLOG(result);
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferHWGate_Alarm (  short int *data,
                                                   unsigned long size_data,
                                                   unsigned long *n_data,
                                                   int gate)
{
int result = EBUF_NONE;

   if (gate >= 0 && gate < buffer_hw_gate_.size() && buffer_hw_gate_[gate].alarm != NULL)
   {
      if ((result = buffer_hw_gate_[gate].alarm->GetBufferData (  (unsigned char *)data,
                                                                  size_data,
                                                                  n_data,
                                                                  0,
                                                                  0)) < 0)
         return RLOG(result);
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferHWGate_StartSample(short int* data,
    unsigned long size_data,
    unsigned long* n_data,
    int gate)
{
    int result = EBUF_NONE;

    if (gate >= 0 && gate < buffer_hw_gate_.size() && buffer_hw_gate_[gate].alarm != NULL)
    {
        if ((result = buffer_hw_gate_[gate].start_sample->GetBufferData((unsigned char*)data,
            size_data,
            n_data,
            0,
            0)) < 0)
            return RLOG(result);
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetPtrBufferHWGate (vector<TPtrBufferGate> &ptr_hw_gate, bool safe_access)
{
int g, n_hw_gates;

   n_hw_gates = (int)buffer_hw_gate_.size();
   ptr_hw_gate.resize(n_hw_gates);
   for (g=0; g<n_hw_gates; g++)
   {
      if (buffer_hw_gate_[g].peak_ad_value != NULL)
         ptr_hw_gate[g].peak_ad_value = buffer_hw_gate_[g].peak_ad_value->GetPtrBufferData(0, 0, safe_access);
      else ptr_hw_gate[g].peak_ad_value = NULL;

      if (buffer_hw_gate_[g].position_sample != NULL)
         ptr_hw_gate[g].position_sample = buffer_hw_gate_[g].position_sample->GetPtrBufferData(0, 0, safe_access);
      else ptr_hw_gate[g].position_sample = NULL;

      if (buffer_hw_gate_[g].start_sample != NULL)
         ptr_hw_gate[g].start_sample = buffer_hw_gate_[g].start_sample->GetPtrBufferData(0, 0, safe_access);
      else ptr_hw_gate[g].start_sample = NULL;

      if (buffer_hw_gate_[g].alarm != NULL)
         ptr_hw_gate[g].alarm = buffer_hw_gate_[g].alarm->GetPtrBufferData(0, 0, safe_access);
      else ptr_hw_gate[g].alarm = NULL;
   }
	return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetPtrBufferHWGate (  TPtrBufferGate *ptr_hw_gate,
                                                int gate,
                                                unsigned long index_aux,
                                                bool safe_access)
{
   if (ptr_hw_gate != NULL)
   {
      ptr_hw_gate->peak_ad_value = NULL;
      ptr_hw_gate->position_sample = NULL;
      ptr_hw_gate->start_sample = NULL;
      ptr_hw_gate->alarm = NULL;
   }
   if (ptr_hw_gate == NULL) return EBUF_NONE;
   if (gate >= buffer_hw_gate_.size()) return EBUF_NONE;
   if (buffer_hw_gate_[gate].peak_ad_value != NULL)
      ptr_hw_gate->peak_ad_value = buffer_hw_gate_[gate].peak_ad_value->GetPtrBufferData(index_aux, 0, safe_access);
   else ptr_hw_gate->peak_ad_value = NULL;

   if (buffer_hw_gate_[gate].position_sample != NULL)
      ptr_hw_gate->position_sample = buffer_hw_gate_[gate].position_sample->GetPtrBufferData(index_aux, 0, safe_access);
   else ptr_hw_gate->position_sample = NULL;

   if (buffer_hw_gate_[gate].start_sample != NULL)
      ptr_hw_gate->start_sample = buffer_hw_gate_[gate].start_sample->GetPtrBufferData(index_aux, 0, safe_access);
   else ptr_hw_gate->start_sample = NULL;

   if (buffer_hw_gate_[gate].alarm != NULL)
      ptr_hw_gate->alarm = buffer_hw_gate_[gate].alarm->GetPtrBufferData(index_aux, 0, safe_access);
   else ptr_hw_gate->alarm = NULL;
	return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetPtrBufferHWGate (void *ptr_peak_ad_value,
                                                short int *ptr_position,
                                                unsigned short *ptr_start_sample,
                                                unsigned short *ptr_alarm,
                                                unsigned long index_trg,
                                                unsigned long index_aux,
                                                int gate,
                                                bool safe_access)
{
int acq_mode, result = EBUF_NONE;
CPtr *ptr = NULL;
bool format_8bits = false;

   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL)
   if (gate < 0 || gate >= buffer_hw_gate_.size()) return EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->GetBuffer_HWGateData((short int *)ptr_peak_ad_value, ptr_position, ptr_start_sample, ptr_alarm, index_trg, index_aux, gate)) < 0)
         return RLOG(result);
   }
   if (result == 0)
   {
      if (ptr_peak_ad_value != NULL && buffer_hw_gate_[gate].peak_ad_value != NULL)
      {
         if ((ptr = buffer_hw_gate_[gate].peak_ad_value->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            if (ptr->data_size == 8)
            {
               *(__int8*)ptr_peak_ad_value = *(__int8*)ptr->data;
               format_8bits = true;
            }
            else *(short int*)ptr_peak_ad_value = *(short int*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }

      if (ptr_position != NULL && buffer_hw_gate_[gate].position_sample != NULL)
      {
         if ((ptr = buffer_hw_gate_[gate].position_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_position = *(short int*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }

      if (ptr_alarm != NULL && buffer_hw_gate_[gate].alarm != NULL)
      {
         if ((ptr = buffer_hw_gate_[gate].alarm->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_alarm = *(short int*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }

      if (ptr_start_sample != NULL && buffer_hw_gate_[gate].start_sample != NULL)
      {
         if ((ptr = buffer_hw_gate_[gate].start_sample->GetPtrBufferData(index_aux, index_trg, safe_access)) != NULL)
         {
            *ptr_start_sample = *(short int*)ptr->data;
            ptr->Release();
            result = 1;
         }
      }

      if (vch_->alog_enabled) acq_mode = 0;
      else if (vch_->rectified > 1) acq_mode = vch_->rectified;
      else if ((acq_mode = UT_GetHWAcqMode(vch_->id)) < 0) return RLOG(result);

      if (ptr_peak_ad_value != NULL && acq_mode > 1)
      {
         if (format_8bits) (*(__int8*)ptr_peak_ad_value) *= 2;
         else (*(short int*)ptr_peak_ad_value) *= 2;
      }
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::Release (void)
{
int i;

   if (buffer_data_ != NULL) buffer_data_->Release();
   if (buffer_data_lost_ != NULL) buffer_data_lost_->Release();
   if (dsp_buffer_ != NULL) dsp_buffer_->Release();
   for (i=0; i<buffer_hw_gate_.size(); i++)
   {
      if (buffer_hw_gate_[i].peak_ad_value != NULL) buffer_hw_gate_[i].peak_ad_value->Release();
      if (buffer_hw_gate_[i].position_sample != NULL) buffer_hw_gate_[i].position_sample->Release();
      if (buffer_hw_gate_[i].start_sample != NULL) buffer_hw_gate_[i].start_sample->Release();
      if (buffer_hw_gate_[i].alarm != NULL) buffer_hw_gate_[i].alarm->Release();
      if (buffer_hw_gate_[i].peak_fsh_double != NULL) buffer_hw_gate_[i].peak_fsh_double->Release();
      if (buffer_hw_gate_[i].peak_fsh_int8 != NULL) buffer_hw_gate_[i].peak_fsh_int8->Release();
      if (buffer_hw_gate_[i].peak_db_int8 != NULL) buffer_hw_gate_[i].peak_db_int8->Release();
      if (buffer_hw_gate_[i].position_time_double != NULL) buffer_hw_gate_[i].position_time_double->Release();
      if (buffer_hw_gate_[i].position_time_uint16 != NULL) buffer_hw_gate_[i].position_time_uint16->Release();
      if (buffer_hw_gate_[i].position_distance_double != NULL) buffer_hw_gate_[i].position_distance_double->Release();
      if (buffer_hw_gate_[i].position_distance_uint16 != NULL) buffer_hw_gate_[i].position_distance_uint16->Release();
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferScanHWUT::Clear (void)
{
int i;

   for (i=0; i<buffer_hw_gate_.size(); i++)
   {
      if (buffer_hw_gate_[i].peak_ad_value != NULL) buffer_hw_gate_[i].peak_ad_value->Clear();
      if (buffer_hw_gate_[i].position_sample != NULL) buffer_hw_gate_[i].position_sample->Clear();
      if (buffer_hw_gate_[i].start_sample != NULL) buffer_hw_gate_[i].start_sample->Clear();
      if (buffer_hw_gate_[i].alarm != NULL) buffer_hw_gate_[i].alarm->Clear();
   }
   if (buffer_data_ != NULL) buffer_data_->Clear();
   if (buffer_data_lost_ != NULL) buffer_data_lost_->ClearBufferValue(1); //buffer_data_lost_->Clear();
   if (dsp_buffer_ != NULL) dsp_buffer_->Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferScanHWUT::DSP_Clear(void)
{
    if (dsp_buffer_ != NULL) dsp_buffer_->Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::LoadAcquisition (C_FAT *fat, long index_aux)
{
int result, change_auxiliar_line = 0;
CPtr *ptrbuffer = NULL;

   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
   if (buffer_data_ == NULL) return EBUF_NONE;
   if (buffer_data_->GetAuxiliarIndexLast() == index_aux) return EBUF_NONE;
   if (fat != NULL)
   {
      if ((ptrbuffer = buffer_data_->GetPtrBufferData(index_aux, 0, true)) != NULL)
      {
         if ((result = fat->ReadBScan (   (short int *)ptrbuffer->data,
                                          ptrbuffer->n_data,
                                          vch_->id,
                                          index_aux)) < 0)
            return RLOG(result);

         ptrbuffer->Release();
         buffer_data_->SetTriggerIndexLast(0);
         buffer_data_->SetAuxiliarIndexLast(index_aux);
         buffer_data_->SetDataNumberLast(ptrbuffer->n_data);
         change_auxiliar_line = 1;
      }
   }
   else return ELOG(charEBUF_File, EBUF_File);
   return change_auxiliar_line;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::LoadAcquisition (C_FAT *fat)
{
int g, i, result;
CPtr *ptrbuffer = NULL;
TPtrBufferGate ptr_hw_gate;
unsigned long n_aux;
    
   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
   if (fat == NULL || buffer_data_ == NULL) return EBUF_NONE;

   UpdateConfig();

   gb_progress_file_acquisition = 0;
   sprintf(gb_msg_progress_file_acquisition, "Loading Acquisition Data...");

   if ((n_aux = buffer_data_->GetAuxiliarLinesNumber()) > 0)
   {
      for (i=0; i<buffer_data_->GetAuxiliarLinesNumber(); i++)
      {
          gb_progress_file_acquisition = Round32(100 * (float)i/(float)n_aux);
         if ((ptrbuffer = buffer_data_->GetPtrBufferData(i, 0, true)) != NULL)
         {
            if ((result = fat->ReadBScan ((short int *)ptrbuffer->data, ptrbuffer->n_data, vch_->id, i)) < 0)
               return RLOG(result);

            buffer_data_->SetTriggerIndexLast(0);
            buffer_data_->SetAuxiliarIndexLast(i);
            buffer_data_->SetDataNumberLast(ptrbuffer->n_data);
            ptrbuffer->Release();
         }
      }
   }
   else
   {
      if ((ptrbuffer = buffer_data_->GetPtrBufferData(0, 0, true)) != NULL)
      {
         if ((result = fat->ReadBScan ((short int *)ptrbuffer->data, ptrbuffer->n_data, vch_->id, index_auxiliar_)) < 0)
            return RLOG(result);
         buffer_data_->SetTriggerIndexLast(0);
         buffer_data_->SetAuxiliarIndexLast(index_auxiliar_);
         buffer_data_->SetDataNumberLast(ptrbuffer->n_data);
         ptrbuffer->Release();
      }
   }

   for (g=0; g<buffer_hw_gate_.size(); g++)
   {
      if ((result = GetPtrBufferHWGate(&ptr_hw_gate, g)) < 0) {RLOG(result);}
      else
      {
         if ((result = fat->ReadHWGate (&ptr_hw_gate, g, vch_->id)) < 0)
            return RLOG(result);
      }
      if (ptr_hw_gate.peak_ad_value != NULL) ptr_hw_gate.peak_ad_value->Release();
      if (ptr_hw_gate.position_sample != NULL) ptr_hw_gate.position_sample->Release();
      if (ptr_hw_gate.start_sample != NULL) ptr_hw_gate.start_sample->Release();
      if (ptr_hw_gate.end_sample != NULL) ptr_hw_gate.end_sample->Release();      
      if (ptr_hw_gate.alarm != NULL) ptr_hw_gate.alarm->Release();
   }
   DSP_UpdateScanData(NULL, &gb_progress_file_acquisition, gb_msg_progress_file_acquisition);
   gb_progress_file_acquisition = 100;

   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 CBufferScanHWUT::GetBScanBufferCapacity (void)
{
    uint64 result = 0;

   if (buffer_data_ != NULL) result = buffer_data_->GetTriggerLines() * buffer_data_->GetBlockSize();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 CBufferScanHWUT::GetCScanHWGatePeakADValue_BufferCapacity (int id_gate)
{
    uint64 result = 0;

   if (id_gate < buffer_hw_gate_.size())
   {
      if (buffer_hw_gate_[id_gate].peak_ad_value != NULL) result = buffer_hw_gate_[id_gate].peak_ad_value->GetBufferCapacity();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 CBufferScanHWUT::GetCScanHWGatePositionSample_BufferCapacity (int id_gate)
{
    uint64 result = 0;

   if (id_gate < buffer_hw_gate_.size())
   {
      if (buffer_hw_gate_[id_gate].position_sample != NULL)
         result = buffer_hw_gate_[id_gate].position_sample->GetBufferCapacity();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 CBufferScanHWUT::GetCScanHWGateAlarm_BufferCapacity (int id_gate)
{
    uint64 result = 0;

   if (id_gate < buffer_hw_gate_.size())
   {
      if (buffer_hw_gate_[id_gate].alarm != NULL)
         result = buffer_hw_gate_[id_gate].alarm->GetBufferCapacity();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//void CBufferScanHWUT::Add_AcqEncoder(long value, int id_enc)
//{
//   if (id_enc < acq_encoder_.size()) acq_encoder_[id_enc].push_back(value);
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//void CBufferScanHWUT::Clear_AcqEncoder(void)
//{
//int i;
//
//   for (i=0; i<acq_encoder_.size(); i++) acq_encoder_[i].clear();
////   paint_encoder_.clear();
////   no_paint_encoder_.clear();
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CBufferScanHWUT::Get_AcqEncoderSize(int id_enc)
//{
//int result;
//
//   if (id_enc < acq_encoder_.size()) result = (int)acq_encoder_[id_enc].size();
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//long CBufferScanHWUT::Get_AcqEncoderValue(int id_enc, int idx)
//{
//long result = 0;
//
//   if (id_enc < acq_encoder_.size() && idx < acq_encoder_[id_enc].size()) result = acq_encoder_[id_enc][idx];
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::Print_HWGate(FILE *f, int id_gate)
{
CPtr *ptr = NULL;
unsigned char *data_byte;
short int *data_short;
int i, result;
unsigned long n_data, data_size;
uint64 size;

   if (id_gate < buffer_hw_gate_.size())
   {
      if (buffer_hw_gate_[id_gate].peak_ad_value != NULL)
      {
         fprintf(f, "\nn_lines_trg: %d", buffer_hw_gate_[id_gate].peak_ad_value->GetTriggerLinesNumber());
         fprintf(f, "\ntrigger_index_last: %d", buffer_hw_gate_[id_gate].peak_ad_value->trigger_index_last_);
         fprintf(f, "\nn_lines_aux: %d", buffer_hw_gate_[id_gate].peak_ad_value->GetAuxiliarLinesNumber());
         fprintf(f, "\nauxiliar_index_last: %d", buffer_hw_gate_[id_gate].peak_ad_value->auxiliar_index_last_);
         data_size = buffer_hw_gate_[id_gate].peak_ad_value->GetDataSize();
         fprintf(f, "\nbuffer_data_size: %d", data_size);
         size = buffer_hw_gate_[id_gate].peak_ad_value->GetSize();
         fprintf(f, "\nsize: %llu", size);
         fprintf(f, "\nlshift: %d", lshift_);

         if (data_size == 2)
         {
            if ((data_short = (short int*)Malloc(size*sizeof(short int))) != NULL)
            {
               if ((result = buffer_hw_gate_[id_gate].peak_ad_value->GetBufferData (   (unsigned char *)data_short,
                                                                              size,
                                                                              &n_data,
                                                                              0,
                                                                              0)) >= 0)
               {
                  n_data = n_data / 2;
                  for (i=0; i<n_data; i++)
                     fprintf(f, "\n%d", (int)data_short[i]);
               }
               free(data_short);
            }
         }
         if (data_size == 1)
         {
            if ((data_byte = (unsigned char*)Malloc(size)) != NULL)
            {
               if ((result = buffer_hw_gate_[id_gate].peak_ad_value->GetBufferData (   (unsigned char *)data_byte,
                                                                              size,
                                                                              &n_data,
                                                                              0,
                                                                              0)) >= 0)
               {
                  for (i=0; i<n_data; i++)
                     fprintf(f, "\n%d", (int)data_byte[i]);
               }
               free(data_byte);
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
void CBufferScanHWUT::SetLeftShift(bool data)
{
int i;
   
    lshift_ = data;
   for (i = 0; i < buffer_hw_gate_.size(); i++)
   {
      if (buffer_hw_gate_[i].peak_ad_value != NULL) buffer_hw_gate_[i].peak_ad_value->SetLeftShift(lshift_);
      if (buffer_hw_gate_[i].position_sample != NULL) buffer_hw_gate_[i].position_sample->SetLeftShift(lshift_);
      if (buffer_hw_gate_[i].start_sample != NULL) buffer_hw_gate_[i].start_sample->SetLeftShift(lshift_);
      if (buffer_hw_gate_[i].alarm != NULL) buffer_hw_gate_[i].alarm->SetLeftShift(lshift_);
   }
   if (buffer_data_ != NULL) buffer_data_->SetLeftShift(lshift_);
   if (buffer_data_lost_ != NULL) buffer_data_lost_->SetLeftShift(lshift_);
   if (buffer_data_int8_ != NULL) buffer_data_int8_->SetLeftShift(lshift_);
   if (dsp_buffer_ != NULL) dsp_buffer_->SetLeftShift(lshift_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_UpdateScanData(unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
   int result;

   if (buffer_data_ != NULL && dsp_buffer_ != NULL)
   {
      if (progress_status != NULL) sprintf(progress_status, "Updating Config...");
      if ((result = dsp_buffer_->UpdateConfig()) < 0) return RLOG(result);
      if (progress_status != NULL) sprintf(progress_status, "Updating Scan Data...");
      if ((result = dsp_buffer_->UpdateScanData(buffer_data_, buffer_data_lost_, progress_auxiliar, progress_trigger, progress_status, signal_end)) < 0)
         return RLOG(result);
      if (progress_status != NULL) sprintf(progress_status, "Updating Scan Data... OK");
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_UpdateScanData_SWGate(unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
    int result;

    if (buffer_data_ != NULL && dsp_buffer_ != NULL)
    {
        if (progress_status != NULL) sprintf(progress_status, "Updating Config...");
        if ((result = dsp_buffer_->UpdateConfig()) < 0) return RLOG(result);
        if (progress_status != NULL) sprintf(progress_status, "Updating Scan Data...");
        //if (dsp_buffer_->buffer_dsp_data_ != NULL && dsp_buffer_->buffer_dsp_data_->GetPtrBufferData(0, 0, true) != NULL)
        if (dsp_buffer_->buffer_dsp_data_ != NULL && !dsp_buffer_->buffer_dsp_data_->IsEmpty())            
        {
            if ((result = dsp_buffer_->UpdateScanData_SWGate(dsp_buffer_->buffer_dsp_data_, buffer_data_lost_, progress_auxiliar, progress_trigger, progress_status, signal_end)) < 0)
                return RLOG(result);
        }
        else
        {
            if ((result = dsp_buffer_->UpdateScanData_SWGate(buffer_data_, buffer_data_lost_, progress_auxiliar, progress_trigger, progress_status, signal_end)) < 0)
                return RLOG(result);
        }
        if (progress_status != NULL) sprintf(progress_status, "Updating Scan Data... OK");
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_UpdateConfig(void)
{
   int result;

   if (dsp_buffer_ != NULL && (result = dsp_buffer_->UpdateConfig()) < 0) return RLOG(result);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_UpdateConfig_SWGate(int id_gate)
{
   int result;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->UpdateConfig_SWGate(n_lines_trg_, n_lines_aux_, id_gate)) < 0) return RLOG(result);
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_CreateRangeImage_SWGate(int id_gate)
{
    int result;

    if (dsp_buffer_ != NULL)
    {
        if ((result = dsp_buffer_->CreateRangeImage_SWGate(id_gate)) < 0) return RLOG(result);
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_MemoryResize(void)
{
   int result;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->UpdateConfig()) < 0) return RLOG(result);
      //if ((result = dsp_buffer_->MemoryResize()) < 0) return RLOG(result);
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBuffer_ImageData(short int* data,
   unsigned long size_data,
   unsigned long* n_data,
   unsigned long index_trigger,
   unsigned long index_auxiliar)
{
   int result = EBUF_NONE;

   if (n_data != NULL) *n_data = 0;
   if (dsp_buffer_ != NULL && dsp_buffer_->DataEnabled())
   {
      if ((result = dsp_buffer_->GetBuffer_ImageData(data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBuffer_LastData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar)
{
   int result = EBUF_NONE;

   if (n_data != NULL) *n_data = 0;
   if (dsp_buffer_ != NULL && dsp_buffer_->DataEnabled())
   {
      if ((result = dsp_buffer_->GetBuffer_LastData(data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBuffer_NextDataCounter(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar, int timeout_ms)
{
   int result = EBUF_NONE;

   if (n_data != NULL) *n_data = 0;
   if (dsp_buffer_ != NULL && dsp_buffer_->DataEnabled())
   {
      if ((result = dsp_buffer_->GetBuffer_NextDataCounter(data, size_data, n_data, index_trigger, index_auxiliar, timeout_ms)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBuffer_ScanData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL && dsp_buffer_->DataEnabled())
   {
      if ((result = dsp_buffer_->GetBufferScanData(data, size_data, n_data, n_acquisitions_to_end, available_images)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBuffer_TriggerLineData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long index_trigger, unsigned long index_auxiliar, unsigned long* n_acquisitions_to_end, unsigned char* available_images)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL && dsp_buffer_->DataEnabled())
   {
      if ((result = dsp_buffer_->GetBufferTriggerLineData(data, size_data, n_data, index_trigger, index_auxiliar, n_acquisitions_to_end, available_images)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBuffer_TriggerLineData_FSH_double(double* data,
   unsigned long size_data,
   unsigned long* n_data,
   unsigned long* n_acquisitions_to_end,
   unsigned char* available_images)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL && dsp_buffer_->DataEnabled())
   {
      if ((result = dsp_buffer_->GetBufferTriggerLineData_FSH_double(data,
         size_data,
         n_data,
         n_acquisitions_to_end,
         available_images)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBuffer_TriggerLineData_FSH_int8(char* data,
   unsigned long size_data,
   unsigned long* n_data,
   unsigned long* n_acquisitions_to_end,
   unsigned char* available_images)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL && dsp_buffer_->DataEnabled())
   {
      if ((result = dsp_buffer_->GetBufferTriggerLineData_FSH_int8(data,
         size_data,
         n_data,
         n_acquisitions_to_end,
         available_images)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBuffer_TriggerLineData_dB_int8(char* data,
   unsigned long size_data,
   unsigned long* n_data,
   unsigned long* n_acquisitions_to_end,
   unsigned char* available_images)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL && dsp_buffer_->DataEnabled())
   {
      if ((result = dsp_buffer_->GetBufferTriggerLineData_dB_int8(data,
         size_data,
         n_data,
         n_acquisitions_to_end,
         available_images)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::SET_WaveletEnabled(int data)
{
    int result;

    if (dsp_buffer_ != NULL)
    {
        if ((result = dsp_buffer_->Enabled_WAVELET(data == 1)) < 0) return RLOG(result);
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GET_WaveletEnabled(void)
{
    if (dsp_buffer_ != NULL) return dsp_buffer_->Enabled_WAVELET() ? 1 : 0;
    return EBUF_NONE;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::SET_LogarithmicRepresentation(int data)
{
    int result;

    if (dsp_buffer_ != NULL)
    {
        if ((result = dsp_buffer_->Enabled_LOG(data == 1)) < 0) return RLOG(result);
    }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GET_LogarithmicRepresentation(void)
{
   if (dsp_buffer_ != NULL) return dsp_buffer_->Enabled_LOG() ? 1 : 0;
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::SET_LogarithmicDynamicRange(float data)
{
   if (dsp_buffer_ != NULL) dsp_buffer_->SET_LogarithmicDynamicRange(data);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CBufferScanHWUT::GET_LogarithmicDynamicRange(void)
{
   if (dsp_buffer_ != NULL) return dsp_buffer_->GET_LogarithmicDynamicRange();
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CBufferScanHWUT::TGC_UpdateConfig(void)
//{
//   int result;
//
//   if (dsp_buffer_ != NULL && (result = dsp_buffer_->UpdateConfig()) < 0) return RLOG(result);
//   return EBUF_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBufferSWGate_PeakADValue(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)// && dsp_buffer_->SWGateEnabled())
   {
      if ((result = dsp_buffer_->GetBufferSWGate_PeakADValue(data, size_data, n_data, n_acquisitions_to_end, available_images, gate)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBufferSWGate_PositionSample(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->GetBufferSWGate_PositionSample(data, size_data, n_data, n_acquisitions_to_end, available_images, gate)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBufferSWGate_Alarm(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->GetBufferSWGate_Alarm(data, size_data, n_data, n_acquisitions_to_end, available_images, gate)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBufferSWGate_StartSample(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate)
{
    int result = EBUF_NONE;

    if (dsp_buffer_ != NULL)
    {
        if ((result = dsp_buffer_->GetBufferSWGate_StartSample(data, size_data, n_data, n_acquisitions_to_end, available_images, gate)) < 0)
            return RLOG(result);
        result = 1;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::UpdateScanData(unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->UpdateScanData(buffer_data_, buffer_data_lost_, progress_auxiliar, progress_trigger, progress_status, signal_end)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::UpdateScanData_SWGate(unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
    int result = EBUF_NONE;

    if (dsp_buffer_ != NULL)
    {
        //if (dsp_buffer_->buffer_dsp_data_ != NULL && dsp_buffer_->buffer_dsp_data_->GetPtrBufferData(0, 0, true) != NULL)
        if (dsp_buffer_->buffer_dsp_data_ != NULL && !dsp_buffer_->buffer_dsp_data_->IsEmpty())
        {
            if ((result = dsp_buffer_->UpdateScanData_SWGate(dsp_buffer_->buffer_dsp_data_, buffer_data_lost_, progress_auxiliar, progress_trigger, progress_status, signal_end)) < 0)
                return RLOG(result);
        }
        else
        {
            if ((result = dsp_buffer_->UpdateScanData_SWGate(buffer_data_, buffer_data_lost_, progress_auxiliar, progress_trigger, progress_status, signal_end)) < 0)
                return RLOG(result);
        }
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBufferSWGate_Alarm(unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->GetBufferSWGate_Alarm(index_trg, index_aux, gate, safe_access)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBufferSWGate(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->GetBufferSWGate(peak_ad_value, position, start_sample, end_sample, alarm, index_trg, index_aux, gate, safe_access)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBufferSWGate_MultiplePeaks(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* alarm, int n_peaks, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->GetBufferSWGate_MultiplePeaks(peak_ad_value, position, start_sample, alarm, n_peaks, index_trg, index_aux, gate, safe_access)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetBufferSWGate(vector<TPtrBufferGate>& sw_gate, bool safe_access)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->GetBufferSWGate(sw_gate, safe_access)) < 0)
         return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_SetLinkedSWGate(int id_gate, int id_linked_gate)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->SetLinkedSWGate(id_gate, id_linked_gate)) < 0)
         return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetLinkedSWGate(int id_gate, int *id_linked_gate)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->GetLinkedSWGate(id_gate, id_linked_gate)) < 0)
         return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_SetEMAFilter(int enabled, float factor)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->SetEMAFilter(enabled == 1, factor)) < 0) return RLOG(result);
      if ((result = dsp_buffer_->UpdateConfig()) < 0) return RLOG(result);
      //if ((result = dsp_buffer_->MemoryResize()) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_SetSMAFilter(int enabled, int kernel)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if ((result = dsp_buffer_->SetSMAFilter(enabled == 1, kernel)) < 0) return RLOG(result);
      if ((result = dsp_buffer_->UpdateConfig()) < 0) return RLOG(result);
      //if ((result = dsp_buffer_->MemoryResize()) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetEMAFilter(int *enabled, float *factor)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if (enabled != NULL) *enabled = dsp_buffer_->GetEMAFilterEnabled() ? 1 : 0;
      if (factor != NULL) *factor = dsp_buffer_->GetEMAFilterFactor();
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::DSP_GetSMAFilter(int *enabled, int *kernel)
{
   int result = EBUF_NONE;

   if (dsp_buffer_ != NULL)
   {
      if (enabled != NULL) *enabled = dsp_buffer_->GetSMAFilterEnabled() ? 1 : 0;
      if (kernel != NULL) *kernel = dsp_buffer_->GetSMAFilterKernel();
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScanHWUT::GetBufferTriggerLineData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images)
{
    int result = EBUF_NONE;

    if ((result = DSP_GetBuffer_TriggerLineData(data, size_data, n_data, NULL, NULL)) < 0)
        return RLOG(result);

    if (buffer_data_ != NULL)
    {
        if (result == 0)
        {
            if ((result = buffer_data_->GetBufferData((unsigned char*)data, size_data, n_data, 0, 0)) < 0)
                return RLOG(result);
        }
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_ScanData(bool safe_access)
{
   CPtr* result = NULL;

   if (buffer_data_ != NULL) result = buffer_data_->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_DSP_ScanData(bool safe_access)
{
   CPtr* result = NULL;

   if (dsp_buffer_ != NULL && dsp_buffer_->buffer_dsp_data_ != NULL) result = dsp_buffer_->buffer_dsp_data_->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_SWGate_PeakADValue(int id_gate, bool safe_access)
{
   CPtr* result = NULL;

   if (dsp_buffer_ != NULL) result = dsp_buffer_->GetPtrBuffer_SWGate_PeakADValue(id_gate, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_SWGate_PositionSample(int id_gate, bool safe_access)
{
   CPtr* result = NULL;

   if (dsp_buffer_ != NULL) result = dsp_buffer_->GetPtrBuffer_SWGate_PositionSample(id_gate, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_SWGate_Alarm(int id_gate, bool safe_access)
{
   CPtr* result = NULL;

   if (dsp_buffer_ != NULL) result = dsp_buffer_->GetPtrBuffer_SWGate_Alarm(id_gate, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_SWGate_StartSample(int id_gate, bool safe_access)
{
   CPtr* result = NULL;

   if (dsp_buffer_ != NULL) result = dsp_buffer_->GetPtrBuffer_SWGate_StartSample(id_gate, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_HWGate_PeakADValue(int gate, bool safe_access)
{
   CPtr* result = NULL;

   if (gate >= 0 && gate < buffer_hw_gate_.size() && buffer_hw_gate_[gate].peak_ad_value != NULL) result = buffer_hw_gate_[gate].peak_ad_value->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_HWGate_PositionSample(int gate, bool safe_access)
{
   CPtr* result = NULL;

   if (gate >= 0 && gate < buffer_hw_gate_.size() && buffer_hw_gate_[gate].position_sample != NULL) result = buffer_hw_gate_[gate].position_sample->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_HWGate_Alarm(int gate, bool safe_access)
{
   CPtr* result = NULL;

   if (gate >= 0 && gate < buffer_hw_gate_.size() && buffer_hw_gate_[gate].alarm != NULL) result = buffer_hw_gate_[gate].alarm->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_HWGate_StartSample(int gate, bool safe_access)
{
   CPtr* result = NULL;

   if (gate >= 0 && gate < buffer_hw_gate_.size() && buffer_hw_gate_[gate].start_sample != NULL) result = buffer_hw_gate_[gate].start_sample->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_TimeStamp(bool safe_access)
{
   CPtr* result = NULL;

   if (buffer_time_stamp_ != NULL) result = buffer_time_stamp_->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_TriggerError(bool safe_access)
{
    CPtr* result = NULL;

    if (buffer_trigger_error_ != NULL) result = buffer_trigger_error_->GetPtrBufferData(0, 0, safe_access);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_TrgCounter(bool safe_access)
{
    CPtr* result = NULL;

    if (buffer_trg_counter_ != NULL) result = buffer_trg_counter_->GetPtrBufferData(0, 0, safe_access);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_AcqCounter(bool safe_access)
{
    CPtr* result = NULL;

    if (buffer_acq_counter_ != NULL) result = buffer_acq_counter_->GetPtrBufferData(0, 0, safe_access);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_EncoderValue(int id_encoder, bool safe_access)
{
   CPtr* result = NULL;

   if (id_encoder < buffer_encoder_value_.size() && buffer_encoder_value_[id_encoder] != NULL) result = buffer_encoder_value_[id_encoder]->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_EncoderIndex(int id_encoder, bool safe_access)
{
   CPtr* result = NULL;

   if (id_encoder < buffer_encoder_index_.size() && buffer_encoder_index_[id_encoder] != NULL)
      result = buffer_encoder_index_[id_encoder]->GetPtrBufferData(0, 0, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_MemoryFree(bool safe_access)
{
    CPtr* result = NULL;

    if (buffer_memory_free_ != NULL) result = buffer_memory_free_->GetPtrBufferData(0, 0, safe_access);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_UserTag(bool safe_access)
{
    CPtr* result = NULL;

    if (buffer_user_tag_ != NULL) result = buffer_user_tag_->GetPtrBufferData(0, 0, safe_access);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferScanHWUT::GetPtrBuffer_DataLost(bool safe_access)
{
    CPtr* result = NULL;

    if (buffer_data_lost_ != NULL) result = buffer_data_lost_->GetPtrBufferData(0, 0, safe_access);
    return result;
}













// _____________________________________________________________________________
// ------ 'gb_buffer_scan_hwut' Access Functions
// _____________________________________________________________________________
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int BufHWUT_UpdateConfig(void)
{
   int i, result;

   for (i = 0; i < gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL)
      {
         if ((result = gb_virtual_channel[i]->BUFFER_UpdateConfig()) < 0)
            return RLOG(result);
      }
   }
   if (gb_buffer_acq != NULL) gb_buffer_acq->UpdateConfig();
   UT_BufferPrint();
   return (int)gb_virtual_channel.size();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int BufHWUT_MemoryFree(void)
{
   int i, result;
   bool lock = !gb_buffer_hwut_lock;

   try
   {
      if (lock) gb_buffer_hwut_lock = true;
      for (i = 0; i < gb_virtual_channel.size(); i++)
      {
         if (gb_virtual_channel[i] != NULL)
         {
            if ((result = gb_virtual_channel[i]->BUFFER_MemoryFree()) < 0)
               return RLOG(result);
         }
      }
   }
   __finally
   {
      if (lock) gb_buffer_hwut_lock = false;
   }
   return (int)gb_virtual_channel.size();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int BufHWUT_UpdateMemoryResize(void)
{
   int i, result;
   bool lock = !gb_buffer_hwut_lock;

   try
   {
      if (lock) gb_buffer_hwut_lock = true;
      for (i = 0; i < gb_virtual_channel.size(); i++)
      {
         if (gb_virtual_channel[i] != NULL)
         {
            if ((result = gb_virtual_channel[i]->BUFFER_UpdateMemoryResize()) < 0)
               return RLOG(result);
         }
      }
   }
   __finally
   {
      if (lock) gb_buffer_hwut_lock = false;
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void BufHWUT_Clear (void)
{
int i;

   for (i=0; i< gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL)
         gb_virtual_channel[i]->BUFFER_Clear();
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long BufHWUT_Print (FILE *f)
{
int i;
unsigned long size_mem = 0;

    for (i=0; i< gb_virtual_channel.size(); i++)
    {
        if (gb_virtual_channel[i] != NULL) size_mem += gb_virtual_channel[i]->BUFFER_Print(f);
    }    
    return size_mem;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int BufHWUT_LoadAcquisition (C_FAT *fat)
{
int i;

   for (i=0; i< gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL)
         gb_virtual_channel[i]->BUFFER_LoadAcquisition(fat);
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int BufHWUT_ChannelsResize(int n_ch)
{
int result;
bool lock = !gb_buffer_hwut_lock;

   if (gb_buffer_acq == NULL) return EBUF_NONE;
   if (lock) gb_buffer_hwut_lock = true;
   if (n_ch <= 0)
   {
      gb_buffer_acq->UpdateConfig();
      if ((n_ch = gb_buffer_acq->GetChannelsNumber()) <= 0)
      {
         if (lock) gb_buffer_hwut_lock = false;
         return ELOG(charEBUF_IdVirtualChannel,EBUF_IdVirtualChannel);
      }
   }
   if ((result = BufHWUT_UpdateConfig()) < 0)
   {
      if (lock) gb_buffer_hwut_lock = false;
      return RLOG(result);
   }
   if (lock) gb_buffer_hwut_lock = false;
   return n_ch;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int BufHWUT_ResizeMemory_HWGate(int gate, int ch)
{
int result;

bool lock = !gb_buffer_hwut_lock;

   if (lock) gb_buffer_hwut_lock = true;
   if (ch < gb_virtual_channel.size())
   {
      if ((result = gb_virtual_channel[ch]->BUFFER_MemoryResize_HWGate(gate)) < 0)
      {
         if (lock) gb_buffer_hwut_lock = false;
         return RLOG(result);
      }
   }
   if (lock) gb_buffer_hwut_lock = false;
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int BufHWUT_SelectAcquisitionData_HWGate(bool data)
{
int i;

   for (i = 0; i < gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL)
         gb_virtual_channel[i]->BUFFER_SelectAcquisitionData_HWGate(data);
   }
   return EBUF_NONE;
}




