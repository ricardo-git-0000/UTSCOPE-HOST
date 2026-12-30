// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if !defined(_MSC_VER)
   #include <vcl.h>
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "Thread_scan.h"
#include "hwdsc_command.h"
#include "tad.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "ut_reg.h"
#include "ut_error_code.h"
#include "ut_info.h"
#include "log.h"
#include "c_buffer_scan_hw_ut.h"
#include "ctimer.h"
#include "hwdsc_reg.h"
#include "Thread_server.h"
#include "buffer_data.h"

#if defined(_MSC_VER)
   #include "thread_vsapi.h"
#else
   #pragma hdrstop
   #pragma package(smart_init)
#endif

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

TThread_AcqScan *gb_process_acq_scan = NULL;
int gb_process_acq_scan_type = Thread_AcqScan_SCAN;

unsigned long gb_trg_error_prf = 0;
unsigned long gb_trg_error_no_armed = 0;
unsigned long gb_trg_error_no_memory = 0;

// _____________________________________________________________________________
// ------ Visual Studio Inferface - TThread_AcqScan class Methods
// _____________________________________________________________________________
// =============================================================================
#if defined(_MSC_VER)
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
DWORD WINAPI TThread_AcqScan_Execute(LPVOID lpParam)
{
DWORD result = 0;

   if (gb_process_acq_scan != NULL)
   {
	  gb_process_acq_scan->ThreadFunction();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
HANDLE TThread_AcqScan_CreateThread (bool CreateSuspended, LPDWORD thread_id)
{
HANDLE result = NULL;
DWORD dwCreationFlags = 0;

   //if (gb_process_acq_scan == NULL) return ELOG(charEUT_IdThreadNULL, EUT_IdThreadNULL);

   if (CreateSuspended) dwCreationFlags = CREATE_SUSPENDED;
//SECURITY_ATTRIBUTES security_attributes;
//
//   security_attributes.bInheritHandle = TRUE;
//   security_attributes.nLength = sizeof(security_attributes);
   if ((result = CreateThread (   
            NULL,                      // default security attributes
            0,                         // use default stack size
            TThread_AcqScan_Execute,   // thread function name
            NULL,                      // argument to thread function
            dwCreationFlags,           // use default creation flags
            thread_id)) == NULL)     // returns the thread identifier
   {
      //Microsoft::VisualStudio::ErrorHandler(TEXT("CreateThread"));
      ELOG(charEUT_IdThreadNULL, EUT_IdThreadNULL);
   }
   return result;
}

#endif

// _____________________________________________________________________________
// ------ TThread_AcqScan class Methods
// _____________________________________________________________________________
// =============================================================================

//---------------------------------------------------------------------------

//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
//
//      Synchronize(&UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall TThread_AdqImg::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//bool TThread_AcqScan::WaitLocked(void)
//{
//bool result = false;
//
//   if (status_ == ST_ThreadAcqScan_Running) result = !ack_locked_;
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
#if defined(_MSC_VER)
TThread_AcqScan::TThread_AcqScan(bool CreateSuspended, int process_type, int auxiliary_start_index)
#else
__fastcall TThread_AcqScan::TThread_AcqScan(bool CreateSuspended)
	: TThread(CreateSuspended)
#endif
{
	char file_path[255];
	
	startup_ready_ = 0;
	error_ = EUT_NONE;
   file_scan_data_ = NULL;
   index_trigger_ = 0;
   index_auxiliar_ = 0;
   locked_ = false;
   end_ = true;
   gb_trg_error_prf = 0;
   gb_trg_error_no_armed = 0;
   gb_trg_error_no_memory = 0;
   clear_flag_ = 0;
   auxiliary_start_index_ = auxiliary_start_index;

   //if (LOG_GetEnabledFile())
   {
	   if (gb_log_file_path == "")
	   {
		   GetCurrentDirectory(255, file_path);
		   gb_log_file_path = AnsiString(file_path) + "\\";
	   }
	}
	status_file_name_ = gb_log_file_path + UT_THREAD_STATUS_FILE;
	file_acq_scan_data_ = gb_log_file_path + FILE_ACQ_SCAN_DATA;
	status_ = ST_ThreadAcqScan_Stopped;
	process_type_ = process_type;

#if defined(_MSC_VER)
   this->Terminated = false;
   this->ReturnValue = EUT_NONE;
   this->wait_timeout_ = 3000;
   this->Priority = tpNormal;
   this->thread_handle_ = TThread_AcqScan_CreateThread (CreateSuspended, &this->thread_id_);
   if (thread_handle_ == NULL) error_ = ELOG(charEUT_IdThreadNULL, EUT_IdThreadNULL);
#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
#if defined(_MSC_VER)
void TThread_AcqScan::ThreadFunction(void)
#else
void __fastcall TThread_AcqScan::Execute()
#endif
{
    gb_trg_error_prf = 0;
    gb_trg_error_no_armed = 0;
    gb_trg_error_no_memory = 0;

    if (Terminated) { status_=ST_ThreadAcqScan_Stopped; end_=true; return; }
    if (process_type_ == Thread_AcqScan_ACQUIRE) ThreadAcquireFunction();
    else ThreadScanFunction();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_AcqScan::ThreadScanFunction(void)
{
   int i, new_acq, result, n_encoder, n_ch, n_aux_lines, ch, gate, n_sw_gates, n_hw_gates;
   vector<unsigned long> n_samples;
   vector<float> sampling_frequency, acq_time;
   vector<unsigned short> reduction_factor;
   float length_trg, length_aux, resolution_trg, resolution_aux;
   short int* ptr_acq_data = NULL;
   TAcqGate acq_gate;
   CPtr* ptrbuffer_data;
   vector<TPtrBufferGate> ptrbuffer_hw_gate, ptrbuffer_sw_gate;
   vector<CPtr*> ptrbuffer_encoder;
   CPtr* ptrbuffer_counter;
   CPtr* ptrbuffer_time_stamp;
   CPtr* ptrbuffer_status;
   CPtr* ptrbuffer_control;
   FILE* f = NULL;
   time_t t;
   struct tm* timeinfo;
   short int save_acq_gate_peak, save_acq_gate_position;
   CAcqData* ptr_data;

   process_type_ = Thread_AcqScan_SCAN;
   status_ = ST_ThreadAcqScan_Starting;
   if (LOG_GetEnabledFile() && status_file_name_ != "")
   {
      if ((f = fopen(status_file_name_.c_str(), "at")) != NULL)
      {
         time(&t);
         fprintf(f, "\r\n%s TThread_AcqScan (id: %d) -> Start", ctime(&t), GetCurrentThreadId());
         fclose(f);
      }
   }

   status_ = ST_ThreadAcqScan_StartingBuffer;
   error_ = 0;
   if ((n_ch = BufHWUT_UpdateConfig()) < 0)
   {
       error_ = RLOG(n_ch);
       status_ = ST_ThreadAcqScan_Error;
       return;
   }

   //gb_buffer_acq->SetStartAuxiliaryIndex(auxiliary_start_index_);

   //if ((n_ch = UT_MemoryResize()) <= 0)
   //{
   //   error_ = RLOG(n_ch);
   //   status_ = ST_ThreadAcqScan_Error;
   //   return;
   //}

   UT_BufferPrint();

   if ((n_sw_gates = UT_RangeSWGatesNumber()) <= 0)
   {
      error_ = RLOG(n_sw_gates);
      status_ = ST_ThreadAcqScan_Error;
      return;
   }
   if ((n_hw_gates = UT_RangeHWGatesNumber()) <= 0)
   {
      error_ = RLOG(n_hw_gates);
      status_ = ST_ThreadAcqScan_Error;
      return;
   }
   if ((result = gb_buffer_acq->GetScanLinesTrigger()) <= 0)
   {
      error_ = RLOG(result);
      status_ = ST_ThreadAcqScan_Error;
      return;
   }
   n_trg_lines_ = result;
   n_aux_lines = gb_buffer_acq->GetScanLinesAuxiliar();
   if ((n_encoder = UT_RangeEncodersNumber()) <= 0)
   {
      error_ = RLOG(n_encoder);
      status_ = ST_ThreadAcqScan_Error;
      return;
   }

   sampling_frequency.resize(n_ch);
   reduction_factor.resize(n_ch);
   acq_time.resize(n_ch);
   n_samples.resize(n_ch);
   for (i = 0; i < n_ch; i++)
   {
      if ((result = gb_buffer_acq->GetSamplesNumber(i)) < 0)
      {
         error_ = RLOG(result);
         status_ = ST_ThreadAcqScan_Error;
         return;
      }
      n_samples[i] = result;
      sampling_frequency[i] = UT_GetSamplingFrequency(i);
      reduction_factor[i] = (unsigned short)UT_GetReductionFactor(i);
      acq_time[i] = UT_GetAcqTime(i);
   }
   if ((length_trg = UT_GetScanLengthTrigger()) < 0)
   {
      error_ = RLOG((int)length_trg);
      status_ = ST_ThreadAcqScan_Error;
      return;
   }
   if ((resolution_trg = UT_GetScanResolutionTrigger()) < 0)
   {
      error_ = RLOG((int)resolution_trg);
      status_ = ST_ThreadAcqScan_Error;
      return;
   }
   if ((length_aux = UT_GetScanLengthAuxiliar()) < 0)
   {
      error_ = RLOG((int)length_aux);
      status_ = ST_ThreadAcqScan_Error;
      return;
   }
   if ((resolution_aux = UT_GetScanResolutionAuxiliar()) < 0)
   {
      error_ = RLOG((int)resolution_aux);
      status_ = ST_ThreadAcqScan_Error;
      return;
   }

   if (file_scan_data_ != NULL) delete file_scan_data_;
   file_scan_data_ = NULL;
   if (gb_fs_enabled)
   {
#if defined(_MSC_VER)
      if ((file_scan_data_ = new C_FAT(&file_acq_scan_data_[0],
#else
      if ((file_scan_data_ = new C_FAT(file_acq_scan_data_.c_str(),
#endif
         n_ch,
         n_samples,
         sampling_frequency,
         reduction_factor,
         acq_time,
         n_trg_lines_,
         length_trg,
         resolution_trg,
         n_aux_lines,
         length_aux,
         resolution_aux,
         true)) != NULL)
      {
         if ((result = file_scan_data_->GetError()) < 0)
         {
            delete file_scan_data_;
            file_scan_data_ = NULL;
            error_ = RLOG(result);
            status_ = ST_ThreadAcqScan_Error;
            return;
         }
      }
      else
      {
         error_ = ELOG(charEUT_FILE, EUT_FILE);
         status_ = ST_ThreadAcqScan_Error;
         return;
      }
      gb_file_acq_scan_data = file_acq_scan_data_;
   }

   if ((result=UT_ClearMemory())<0) {
      error_=RLOG(result); status_=ST_ThreadAcqScan_Error;
      if (file_scan_data_!=NULL) { delete file_scan_data_; file_scan_data_=NULL; }
      return;
   }
   index_auxiliar_saved_ = -1;
   full_memory_times_ = 0;

   gb_buffer_acq->ResetLastAcqCounter();
   gb_buffer_acq->DBG_FileOpen();

   if (gb_save_acq_data == 1 && gb_save_acq_data_time > 0)
   {
      gb_save_acq_timer = new CTimeout(gb_save_acq_data_time, MILISECONDS);
      gb_save_acq_timer->Start();
   }
   else if (gb_save_acq_timer != NULL)
   {
      delete gb_save_acq_timer;
      gb_save_acq_timer = NULL;
   }

   gb_no_hw_acq_encoder_value = 0;
   gb_no_hw_acq_encoder_index = 0;

   ResetAcquisitionsCounter();
   index_auxiliar_ = index_trigger_ = 0;
   end_ = false;
   try
   {
   InterlockedExchange(&startup_ready_,1);
   while (DSC_StartupWorkersHeld() && !Terminated) Sleep(1);
   do
   {
       if (Terminated) break;
       if (clear_flag_ == (long)1)
       {
           BufHWUT_Clear();
           ::_InterlockedExchange((volatile long*)&clear_flag_, (long)0);
       }
      if (locked_) status_ = ST_ThreadAcqScan_Locked;
      else
      {
         status_ = ST_ThreadAcqScan_Running;
         if (gb_buffer_hw != NULL) gb_buffer_hw->ReadSwap_AllBuffer();
         if ((result = gb_buffer_hw->DecoDataBuffer(&ch)) >= 0)
         {
            if (result > 0 && ch >= 0 && ch < gb_virtual_channel.size())
            {
               if (gb_virtual_channel[ch] != NULL && (ptr_data = gb_virtual_channel[ch]->acq_data) != NULL && gb_virtual_channel[ch]->buffer_hwut_ != NULL)
               {
                  if (gb_buffer_acq->GetTriggerSource() != CBufferAcq_TRG_SCAN_ENCODER)
                  {
                      if ((new_acq = gb_buffer_acq->GetAcqIndex(ptr_data, ch, &index_trigger_, &index_auxiliar_)) < 0)
                      {
                          error_ = RLOG(new_acq);
                          status_ = ST_ThreadAcqScan_Error;
                          return;
                      }

                      //if (gb_buffer_acq->GetAuxiliarEncoderEnabled())
                      //{
                      //    // Get Scan Index (No Trg. Encoder - Aux. Encoder)
                      //    if ((new_acq = gb_buffer_acq->GetNoEncoder_AcqIndex(ptr_data, ch, &index_trigger_, &index_auxiliar_)) < 0)
                      //    {
                      //        error_ = RLOG(new_acq);
                      //        status_ = ST_ThreadAcqScan_Error;
                      //        return;
                      //    }
                      //}
                      //else
                      //{
                      //    // Get Scan Index (No Encoder)
                      //    if ((new_acq = gb_buffer_acq->GetNoEncoder_AcqIndex(ptr_data, ch, &index_trigger_, &index_auxiliar_)) < 0)
                      //    {
                      //        error_ = RLOG(new_acq);
                      //        status_ = ST_ThreadAcqScan_Error;
                      //        return;
                      //    }
                      //}
                  }
                  else
                  {
                     // Get Scan Index
                     if ((new_acq = gb_buffer_acq->GetEncoder_AcqIndex(ptr_data, ch, &index_trigger_, &index_auxiliar_)) < 0)
                     {
                        error_ = RLOG(new_acq);
                        status_ = ST_ThreadAcqScan_Error;
                        return;
                     }
                  }
                  if (new_acq > 0)
                  {
                        index_auxiliar_ += auxiliary_start_index_;
                      if (n_aux_lines > 1 && gb_buffer_acq->GetEndAuxiliarLine(ch) && file_scan_data_ != NULL)
                     {                         
                         if (gb_buffer_acq->GetEndScan()) index_auxiliar_saved_ = index_auxiliar_;
                        else index_auxiliar_saved_ = index_auxiliar_ - 1;

                        if (gb_virtual_channel[ch]->buffer_hwut_->SelectAcquisitionData_AScan())
                        {
                           // CFAT Save: B-Scan Data
                            if ((ptrbuffer_data = gb_virtual_channel[ch]->buffer_hwut_->GetPtrBufferBScanData(index_auxiliar_saved_, false)) != NULL)
                            {
                                file_scan_data_->Write_TriggerLineScanData(ptrbuffer_data, ch, index_auxiliar_saved_, (unsigned long)n_trg_lines_);
                                ptrbuffer_data->Release();
                            }
                        }
                        gb_buffer_acq->ResetEndAuxiliarLine(ch);
                     }

                     // _________________________________________________________________
                     // SCAN DATA
                     if (gb_virtual_channel[ch]->buffer_hwut_->SelectAcquisitionData_AScan())
                     {
                        // Get Scan Data from acquisition buffer
                        if (ptr_data->data.size() > 0)
                        {
                           // Load Scan Data to scan buffer
                           if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteData(&ptr_data->data[0],
                              (int)ptr_data->data.size(),
                              index_trigger_,
                              index_auxiliar_)) < 0)
                           {
                              error_ = RLOG(result);
                              status_ = ST_ThreadAcqScan_Error;
                              return;
                           }
                        }
                     }

                     // _________________________________________________________________
                     // SCAN HW Gates
                     if (gb_virtual_channel[ch]->buffer_hwut_->SelectAcquisitionData_HWGate())
                     {
                        for (gate = 0; gate < n_hw_gates; gate++)
                        {
                           if (gb_virtual_channel[ch]->buffer_hwut_->GetHWGateEnabled(gate))
                           {
                              if (gate < ptr_data->hw_gate_peak.size() &&
                                 gate < ptr_data->hw_gate_peak_pos.size() &&
                                 gate < ptr_data->hw_gate_start.size())
                              {
                                 acq_gate.peak_ad_value = ptr_data->hw_gate_peak[gate];
                                 acq_gate.position_sample = ptr_data->hw_gate_peak_pos[gate];
                                 acq_gate.start_sample = ptr_data->hw_gate_start[gate];
                                 switch (gate)
                                 {
                                 case 0: acq_gate.alarm = (int)((ptr_data->hw_gate_alarm & 0x1) == 0x1); break;
                                 case 1: acq_gate.alarm = (int)((ptr_data->hw_gate_alarm & 0x2) == 0x2); break;
                                 case 2: acq_gate.alarm = (int)((ptr_data->hw_gate_alarm & 0x4) == 0x4); break;
                                 default: acq_gate.alarm = 0; break;
                                 }
                                 if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteHWGate(acq_gate.peak_ad_value,
                                    acq_gate.position_sample,
                                    acq_gate.start_sample,
                                    acq_gate.alarm,
                                    index_trigger_,
                                    index_auxiliar_,
                                    gate)) < 0)
                                 {
                                    error_ = RLOG(result);
                                    status_ = ST_ThreadAcqScan_Error;
                                    return;
                                 }
                                 if (gate == 0)
                                 {
                                    save_acq_gate_peak = acq_gate.peak_ad_value;
                                    save_acq_gate_position = acq_gate.position_sample;
                                 }
                              }
                           }
                        }
                     }

                     if (new_acq > 0 && gb_save_acq_data == 1 && gb_save_acq_timer != NULL && gb_save_acq_timer->Timeout())
                     {
                        if (gb_save_acq_clock_file_handle == NULL) gb_save_acq_clock_file_handle = fopen("ACQ_CLOCK.TXT", "wt");
                        if (gb_save_acq_peak_file_handle == NULL) gb_save_acq_peak_file_handle = fopen("ACQ_PEAK_CH0_HWGATE0.TXT", "wt");
                        if (gb_save_acq_position_file_handle == NULL) gb_save_acq_position_file_handle = fopen("ACQ_POSITION_CH0_HWGATE0.TXT", "wt");
                        if (gb_save_acq_ascan_file_handle == NULL) gb_save_acq_ascan_file_handle = fopen("ACQ_ASCAN_CH0.TXT", "wt");

                        if (gb_save_acq_clock_file_handle != NULL &&
                           gb_save_acq_peak_file_handle != NULL &&
                           gb_save_acq_position_file_handle != NULL &&
                           gb_save_acq_ascan_file_handle != NULL)
                        {
                           time(&t);
                           timeinfo = localtime(&t);
                           fprintf(gb_save_acq_clock_file_handle, "%d, %d, %d, %d\n", timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
                           fprintf(gb_save_acq_peak_file_handle, "%d, ", save_acq_gate_peak);
                           fprintf(gb_save_acq_position_file_handle, "%d, ", save_acq_gate_position);
                           fprintf(gb_save_acq_ascan_file_handle, "\r\n");
                        }
                        gb_save_acq_timer->Start();
                     }

                     // _________________________________________________________________
                     // SCAN Encoder Value
                     for (i = 0; i < ptr_data->encoder_value.size(); i++)
                     {
                        if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteEncoderValue(ptr_data->encoder_value[i], index_trigger_, index_auxiliar_, i)) < 0)
                        {
                           error_ = RLOG(result);
                           status_ = ST_ThreadAcqScan_Error;
                           return;
                        }
                     }

                     // _________________________________________________________________
                     // SCAN Encoder Index
                     for (i = 0; i < ptr_data->encoder_index.size(); i++)
                     {
                        if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteEncoderIndex(ptr_data->encoder_index[i], index_trigger_, index_auxiliar_, i)) < 0)
                        {
                           error_ = RLOG(result);
                           status_ = ST_ThreadAcqScan_Error;
                           return;
                        }
                     }

                     // _________________________________________________________________
                     // SCAN Acq. Counter
                     if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteAcqCounter(ptr_data->acq_counter, index_trigger_, index_auxiliar_)) < 0)
                     {
                        error_ = RLOG(result);
                        status_ = ST_ThreadAcqScan_Error;
                        return;
                     }

                     // _________________________________________________________________
                     // SCAN Trg. Counter
                     if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteTrgCounter(ptr_data->trg_counter, index_trigger_, index_auxiliar_)) < 0)
                     {
                        error_ = RLOG(result);
                        status_ = ST_ThreadAcqScan_Error;
                        return;
                     }

                     // _________________________________________________________________
                     // SCAN Time Stamp
                     if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteTimeStamp(ptr_data->time_stamp, index_trigger_, index_auxiliar_)) < 0)
                     {
                        error_ = RLOG(result);
                        status_ = ST_ThreadAcqScan_Error;
                        return;
                     }

                     // _________________________________________________________________
                     // SCAN Status Word
                     if (ptr_data->trigger_error & MASK_TRIGGER_ERROR) gb_trg_error_prf++;
                     if (ptr_data->trigger_error & MASK_TRIGGER_NO_ARMED) gb_trg_error_no_armed++;
                     if (ptr_data->trigger_error & MASK_TRIGGER_NO_MEMORY) gb_trg_error_no_memory++;
                     if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteStatus(ptr_data->trigger_error, index_trigger_, index_auxiliar_)) < 0)
                     {
                        error_ = RLOG(result);
                        status_ = ST_ThreadAcqScan_Error;
                        return;
                     }

                    // _________________________________________________________________
                    // SCAN Free Memory
                    if (ptr_data->free_memory < 8192) // 8 MB
                        full_memory_times_++;

                    if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteFreeMemory(ptr_data->free_memory, index_trigger_, index_auxiliar_)) < 0)
                    {
                        error_ = RLOG(result);
                        status_ = ST_ThreadAcqScan_Error;
                        return;
                    }

                    // _________________________________________________________________
                    // SCAN User Tag
                    if ((result = gb_virtual_channel[ch]->buffer_hwut_->WriteUserTag(ptr_data->user_tag, index_trigger_, index_auxiliar_)) < 0)
                    {
                        error_ = RLOG(result);
                        status_ = ST_ThreadAcqScan_Error;
                        return;
                    }
                    
                    if (ch < acq_counter_trigger_.size() && acq_counter_trigger_[ch] > 0)
                     {
                        acq_counter_trigger_[ch]--;
                     }

                     if (gb_process_server != NULL && gb_process_server->Connected())
                     {
                        for (i=0; i<ptr_data->sw_gate_peak.size() && i < ptr_data->sw_gate_peak_pos.size() && i < ptr_data->sw_gate_start.size() && i < ptr_data->sw_gate_end.size() && i < ptr_data->sw_gate_alarm.size(); i++)
                           gb_virtual_channel[ch]->buffer_hwut_->DSP_GetBufferSWGate(&ptr_data->sw_gate_peak[i], &ptr_data->sw_gate_peak_pos[i], &ptr_data->sw_gate_start[i], &ptr_data->sw_gate_end[i], &ptr_data->sw_gate_alarm[i], index_trigger_, index_auxiliar_, i);
                        gb_process_server->Send(ptr_data, ch);
                     }
                  }
               }
            }
         }
      }
   } while (!Terminated && error_ >= 0);

   UT_PrintFileAcqEncoder("encoder.txt");

   if (gb_save_acq_timer != NULL)
   {
      delete gb_save_acq_timer;
      gb_save_acq_timer = NULL;
   }
   if (gb_save_acq_clock_file_handle != NULL)
   {
      fclose(gb_save_acq_clock_file_handle);
      gb_save_acq_clock_file_handle = NULL;
   }
   if (gb_save_acq_peak_file_handle != NULL)
   {
      fclose(gb_save_acq_peak_file_handle);
      gb_save_acq_peak_file_handle = NULL;
   }
   if (gb_save_acq_position_file_handle != NULL)
   {
      fclose(gb_save_acq_position_file_handle);
      gb_save_acq_position_file_handle = NULL;
   }
   if (gb_save_acq_ascan_file_handle != NULL)
   {
      fclose(gb_save_acq_ascan_file_handle);
      gb_save_acq_ascan_file_handle = NULL;
   }

   status_ = ST_ThreadAcqScan_Stopping;
   gb_buffer_acq->DBG_FileClose();
   gb_buffer_hw->Clear_AcquisitionBuffer();

   if (file_scan_data_ != NULL)
   {
      for (ch = 0; error_ >= 0 && ch < gb_virtual_channel.size(); ch++)
      {
         if (gb_virtual_channel[ch]->buffer_hwut_ != NULL)
         {
            // CFAT Save: SW Gates
            gb_virtual_channel[ch]->buffer_hwut_->DSP_GetBufferSWGate(ptrbuffer_sw_gate, false);
            file_scan_data_->Write_SWGate(ptrbuffer_sw_gate, ch);
            for (int g = 0; g < ptrbuffer_sw_gate.size(); g++)
            {
                if (ptrbuffer_sw_gate[g].peak_ad_value != NULL) ptrbuffer_sw_gate[g].peak_ad_value->Release();
                if (ptrbuffer_sw_gate[g].position_sample != NULL) ptrbuffer_sw_gate[g].position_sample->Release();
                if (ptrbuffer_sw_gate[g].start_sample != NULL) ptrbuffer_sw_gate[g].start_sample->Release();
                if (ptrbuffer_sw_gate[g].end_sample != NULL) ptrbuffer_sw_gate[g].end_sample->Release();
                if (ptrbuffer_sw_gate[g].alarm != NULL) ptrbuffer_sw_gate[g].alarm->Release();
            }

            // CFAT Save: HW Gates
            gb_virtual_channel[ch]->buffer_hwut_->GetPtrBufferHWGate(ptrbuffer_hw_gate, false);
            file_scan_data_->Write_HWGate(ptrbuffer_hw_gate, ch);
            for (int g = 0; g < ptrbuffer_hw_gate.size(); g++)
            {
                if (ptrbuffer_hw_gate[g].peak_ad_value != NULL) ptrbuffer_hw_gate[g].peak_ad_value->Release();
                if (ptrbuffer_hw_gate[g].position_sample != NULL) ptrbuffer_hw_gate[g].position_sample->Release();
                if (ptrbuffer_hw_gate[g].start_sample != NULL) ptrbuffer_hw_gate[g].start_sample->Release();
                if (ptrbuffer_hw_gate[g].end_sample != NULL) ptrbuffer_hw_gate[g].end_sample->Release();
                if (ptrbuffer_hw_gate[g].alarm != NULL) ptrbuffer_hw_gate[g].alarm->Release();
            }

            if (index_auxiliar_ == 0 || index_auxiliar_ != index_auxiliar_saved_)
            {
               // CFAT Save: B-Scan Data
                if ((ptrbuffer_data = gb_virtual_channel[ch]->buffer_hwut_->GetPtrBufferBScanData(index_auxiliar_, false)) != NULL)
                {
                    file_scan_data_->Write_TriggerLineScanData(ptrbuffer_data, ch, index_auxiliar_, (unsigned long)n_trg_lines_);
                    ptrbuffer_data->Release();
                }
                  
            }
         }
      }
      gb_buffer_acq->ResetEndAuxiliarLine(ch);
      file_scan_data_->SetWriteEnd();
   }

   status_ = ST_ThreadAcqScan_StoppingThreadAcq;
   if (gb_process_server != NULL) gb_process_server->LOG_Terminate();

   this->ReturnValue = EUT_NONE;
}
__finally
{
   for (i = 0; i < (int)gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_hwut_ != NULL)
         gb_virtual_channel[i]->buffer_hwut_->Release();
   }
   if (file_scan_data_ != NULL) delete file_scan_data_;
   file_scan_data_ = NULL;
   if (LOG_GetEnabledFile() && status_file_name_ != "")
   {
      if ((f = fopen(status_file_name_.c_str(), "at")) != NULL)
      {
         time(&t);
         fprintf(f, "\r\n%s TThread_AcqScan (id: %d) -> End", ctime(&t), GetCurrentThreadId());
         fclose(f);
      }
   }
   status_ = ST_ThreadAcqScan_Stopped;
   end_ = true;
}
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void TThread_AcqScan::Clear(void)
{
    ::_InterlockedExchange((volatile long*)&clear_flag_, (long)1);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_AcqScan::ThreadAcquireFunction(void)
{
   int i, result, n_ch, ch;
   vector<unsigned long> n_samples;
   vector<float> sampling_frequency, acq_time;
   vector<unsigned short> reduction_factor;
   short int* ptr_acq_data = NULL;
   vector<TPtrBufferGate> ptrbuffer_hw_gate, ptrbuffer_sw_gate;
   vector<CPtr*> ptrbuffer_encoder;
   FILE* f = NULL;
   time_t t;
   CAcqData* ptr_data;

   process_type_ = Thread_AcqScan_ACQUIRE; 
   status_ = ST_ThreadAcqScan_Starting;
   if (LOG_GetEnabledFile() && status_file_name_ != "")
   {
      if ((f = fopen(status_file_name_.c_str(), "at")) != NULL)
      {
         time(&t);
         fprintf(f, "\r\n%s TThread_AcqScan (id: %d) -> Start", ctime(&t), GetCurrentThreadId());
         fclose(f);
      }
   }

   status_ = ST_ThreadAcqScan_StartingBuffer;
   error_ = 0;
   if ((n_ch = UT_MemoryResize()) <= 0)
   {
      error_ = RLOG(n_ch);
      status_ = ST_ThreadAcqScan_Error;
      return;
   }
   UT_BufferPrint();

   if (file_scan_data_ != NULL) delete file_scan_data_;
   file_scan_data_ = NULL;

   if ((result = BufHWUT_UpdateConfig()) < 0)
   {
       error_ = RLOG(result);
       status_ = ST_ThreadAcqScan_Error;
       return;
   }
   if ((result=UT_ClearMemory())<0) {
      error_=RLOG(result); status_=ST_ThreadAcqScan_Error;
      if (file_scan_data_!=NULL) { delete file_scan_data_; file_scan_data_=NULL; }
      return;
   }

   gb_buffer_acq->ResetLastAcqCounter();
   gb_buffer_acq->DBG_FileOpen();

   if (gb_save_acq_data == 1 && gb_save_acq_data_time > 0)
   {
      gb_save_acq_timer = new CTimeout(gb_save_acq_data_time, MILISECONDS);
      gb_save_acq_timer->Start();
   }
   else if (gb_save_acq_timer != NULL)
   {
      delete gb_save_acq_timer;
      gb_save_acq_timer = NULL;
   }

   gb_no_hw_acq_encoder_value = 0;
   gb_no_hw_acq_encoder_index = 0;
   end_ = false;
   InterlockedExchange(&startup_ready_,1);
   while (DSC_StartupWorkersHeld() && !Terminated) Sleep(1);
   do
   {
       if (Terminated) break;
       if (clear_flag_ == (long)1)
       {
           BufHWUT_Clear();
           ::_InterlockedExchange((volatile long*)&clear_flag_, (long)0);
       }
       if (locked_) status_ = ST_ThreadAcqScan_Locked;
      else
      {
         status_ = ST_ThreadAcqScan_Running;
         if (gb_buffer_hw != NULL) gb_buffer_hw->ReadSwap_AllBuffer();
         if ((result = gb_buffer_hw->DecoDataBuffer(&ch)) >= 0)
         {
            if (result > 0 && ch >= 0 && ch < gb_virtual_channel.size())
            {
               if (gb_virtual_channel[ch] != NULL && (ptr_data = gb_virtual_channel[ch]->acq_data) != NULL && gb_virtual_channel[ch]->buffer_frame_ != NULL)
               {
                  gb_virtual_channel[ch]->buffer_frame_->Add(ptr_data);
               }
            }
         }
      }
   } while (!Terminated);

   if (gb_save_acq_timer != NULL)
   {
      delete gb_save_acq_timer;
      gb_save_acq_timer = NULL;
   }
   if (gb_save_acq_clock_file_handle != NULL)
   {
      fclose(gb_save_acq_clock_file_handle);
      gb_save_acq_clock_file_handle = NULL;
   }
   if (gb_save_acq_peak_file_handle != NULL)
   {
      fclose(gb_save_acq_peak_file_handle);
      gb_save_acq_peak_file_handle = NULL;
   }
   if (gb_save_acq_position_file_handle != NULL)
   {
      fclose(gb_save_acq_position_file_handle);
      gb_save_acq_position_file_handle = NULL;
   }
   if (gb_save_acq_ascan_file_handle != NULL)
   {
      fclose(gb_save_acq_ascan_file_handle);
      gb_save_acq_ascan_file_handle = NULL;
   }

   status_ = ST_ThreadAcqScan_Stopping;
   gb_buffer_acq->DBG_FileClose();
   gb_buffer_hw->Clear_AcquisitionBuffer();

   for (i = 0; i < (int)gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_hwut_ != NULL)
         gb_virtual_channel[i]->buffer_hwut_->Release();
   }
   if (file_scan_data_ != NULL) delete file_scan_data_;
   file_scan_data_ = NULL;

   status_ = ST_ThreadAcqScan_StoppingThreadAcq;

   this->ReturnValue = EUT_NONE;

   if (LOG_GetEnabledFile() && status_file_name_ != "")
   {
      if ((f = fopen(status_file_name_.c_str(), "at")) != NULL)
      {
         time(&t);
         fprintf(f, "\r\n%s TThread_AcqScan (id: %d) -> End", ctime(&t), GetCurrentThreadId());
         fclose(f);
      }
   }
   status_ = ST_ThreadAcqScan_Stopped;
   end_ = true;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool TThread_AcqScan::Locked(bool data)
{
    bool result = true;
    CTimeout* timeout = NULL;

    locked_ = data;
    if (data)
    {
        if (Locked()) return result;
        timeout = new CTimeout(1000, MILISECONDS);
        timeout->Start();
        while (!Locked() && !timeout->Timeout());
        result = Locked();
        delete timeout;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_AcqScan::GetScanIndex ( unsigned long *index_trigger,
                                    unsigned long *index_auxiliar)
{
   if (index_trigger != NULL) *index_trigger = index_trigger_;
   if (index_auxiliar != NULL) *index_auxiliar = index_auxiliar_;
   return EUT_NONE;
}

#if defined(_MSC_VER)

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_AcqScan::Resume(void)
{
DWORD dword_value;
int priority;
   
   switch(Priority)
   {
   case tpIdle: priority = THREAD_PRIORITY_IDLE; break;
   case tpLowest: priority = THREAD_PRIORITY_LOWEST; break;
   case tpLower: priority = THREAD_PRIORITY_BELOW_NORMAL; break;
   case tpNormal: priority = THREAD_PRIORITY_NORMAL; break;
   case tpHigher: priority = THREAD_PRIORITY_ABOVE_NORMAL; break;
   case tpHighest: priority = THREAD_PRIORITY_HIGHEST; break;
   case tpTimeCritical: priority = THREAD_PRIORITY_TIME_CRITICAL; break;
   default: return ELOG(charEUT_RANGE, EUT_RANGE); break;
   }

   if (SetThreadPriority(thread_handle_, priority) == 0) 
      return ELOG(charEUT_ThreadResume, EUT_ThreadResume);

   if ((dword_value = ResumeThread(thread_handle_)) == (DWORD)-1)
      return ELOG(charEUT_ThreadResume, EUT_ThreadResume);
   
   return EUT_NONE;
}
#endif
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_AcqScan::ResetAcquisitionsCounter(void)
{
int i, n_ch = (int)gb_virtual_channel.size();

   acq_counter_trigger_.resize(n_ch);
   for (i = 0; i < acq_counter_trigger_.size(); i++)
      acq_counter_trigger_[i] = n_trg_lines_ - 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long TThread_AcqScan::GetAcquisitionsToEndLine(void)
{
unsigned long i, result = 0;

   for (i = 0; i < acq_counter_trigger_.size(); i++)
      result = result < acq_counter_trigger_[i] ? acq_counter_trigger_[i] : result;
   return result;
}

