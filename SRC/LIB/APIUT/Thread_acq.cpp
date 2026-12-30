// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

//#include <time.h>
#if !defined(_MSC_VER)
   #include <vcl.h>
   #pragma hdrstop
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "Thread_acq.h"
#include "hwdsc_command.h"
#include "tad.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "ut_error_code.h"
#include "ut_info.h"
#include "log.h"
#include "c_buffer_scan_hw_ut.h"
//#include "c_buffer_scan_dsp.h"
#include "ut_reg.h"
#include "hwdsc_reg_gb.h"
#include "ut_statistics.h"

#if defined(_MSC_VER)
   #include "thread_vsapi.h"
#else
   #pragma package(smart_init)
#endif

#include "eth_global.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#if !defined(_MSC_VER)
TShape *gb_getting_data = NULL;
#endif

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

TThread_Acq *gb_process_acq = NULL;

// _____________________________________________________________________________
// ------ Visual Studio Inferface - TThread_AcqScan class Methods
// _____________________________________________________________________________
// =============================================================================
#if defined(_MSC_VER)
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
DWORD WINAPI TThread_Acq_Execute(LPVOID lpParam)
{
DWORD result = 0;

   if (gb_process_acq != NULL)
   {
      gb_process_acq->ThreadFunction();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
HANDLE TThread_Acq_CreateThread (bool CreateSuspended, LPDWORD thread_id)
{
HANDLE result = NULL;
DWORD dwCreationFlags = 0;

   //if (gb_process_acq == NULL) return ELOG(charEUT_IdThreadNULL, EUT_IdThreadNULL);
   if (CreateSuspended) dwCreationFlags = CREATE_SUSPENDED;
   if ((result = CreateThread (   
            NULL,                      // default security attributes
            0,                         // use default stack size
            TThread_Acq_Execute,   // thread function name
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
// ------ TThread_Acq class Methods
// _____________________________________________________________________________
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//bool TThread_Acq::WaitLocked(void)
//{
//bool result = false;
//
//   if (status_ == ST_ThreadAcq_Running) result = !ack_locked_;
//   return result;
//}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
#if defined(_MSC_VER)
TThread_Acq::TThread_Acq (bool CreateSuspended, unsigned long wait_time)
#else
__fastcall TThread_Acq::TThread_Acq (bool CreateSuspended, unsigned long wait_time)
    : TThread(CreateSuspended)
#endif
{
    char file_path[255];

   startup_ready_ = 0;
   error_ = EUT_NONE;
   time_ = wait_time;
   locked_ = false;
   ack_locked_ = false;
   gb_paused = false;
#if !defined(_MSC_VER)
   wake_ = NULL;
#endif
   end_ = true;
   if (gb_log_file_path == "")
   {
       GetCurrentDirectory(255, file_path);
       gb_log_file_path = AnsiString(file_path) + "\\";
   }
   status_file_name_ = gb_log_file_path + UT_THREAD_STATUS_FILE;
   //status_file_name_ = UT_THREAD_STATUS_FILE;
   status_ = ST_ThreadAcq_Stopped;
#if defined(_MSC_VER)
   this->Terminated = false;
   this->ReturnValue = EUT_NONE;
   this->wait_timeout_ = 3000;
   this->Priority = tpNormal;
   this->thread_handle_ = TThread_Acq_CreateThread (CreateSuspended, &this->thread_id_);
   if (thread_handle_ == NULL) error_ = ELOG(charEUT_IdThreadNULL, EUT_IdThreadNULL);
#endif
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
#if defined(_MSC_VER)
void TThread_Acq::ThreadFunction(void)
#else
void __fastcall TThread_Acq::Execute()
#endif
{
if (Terminated) { status_=ST_ThreadAcq_Stopped; end_=true; return; }
int i;
FILE *f=NULL;
time_t t;

    status_ = ST_ThreadAcq_Starting;
   ws_trg_status_ = ST_ThreadAcq_SWTrigger_Ready;
#if !defined(_MSC_VER)
#ifdef _BUILDER6
   wake_ = new TSimpleEvent;
#else
   wake_ = new TEvent(false);
#endif
#endif

   if (LOG_GetEnabledFile() && status_file_name_ != "")
   {
      if ((f = fopen (status_file_name_.c_str(), "at")) != NULL)
      {
         time(&t);
         fprintf(f, "\r\n%s TThread_Acq (id: %d) -> Start", ctime(&t), GetCurrentThreadId());
         fclose(f);
      }
   }

#if !defined(_MSC_VER)
   wake_->ResetEvent();
#endif
   status_ = ST_ThreadAcq_StartingBuffer;
   if (gb_buffer_hw != NULL)
   {
      gb_buffer_hw->Clear_AcquisitionBuffer();
      gb_buffer_hw->DBG_FileOpen();
   }
   for (i = 0; i < gb_no_hw_acq_index.size(); i++) gb_no_hw_acq_index[i] = 0;
   for (i = 0; i < gb_no_hw_log_acq_index.size(); i++) gb_no_hw_log_acq_index[i] = 0;
   gb_no_hw_acq_encoder_value = 0;
   gb_no_hw_acq_encoder_index = 0;

   if (gb_no_hw) gb_no_hw_acq_time_stamp.Start();
   end_ = false;
   InterlockedExchange(&startup_ready_,1);
   while (DSC_StartupWorkersHeld() && !Terminated) Sleep(1);
	status_ = ST_ThreadAcq_Running;
   while (!Terminated)
   {
      if ((gb_trigger_source == TRG_SCAN_SW || gb_trigger_source == TRG_SW) && time_ > 0)
      {
         status_ = ST_ThreadAcq_Waiting;
#if defined(_MSC_VER)
         System::Threading::Thread::Sleep(time_);
#else
         wake_->WaitFor(time_);
#endif
      }

      if (!locked_)
      {
         if (gb_no_hw && gb_trigger_source != TRG_SCAN_SW && gb_trigger_source != TRG_SW)
         {
            status_ = ST_ThreadAcq_Waiting;
#if defined(_MSC_VER)
            System::Threading::Thread::Sleep(200);
#else
            wake_->WaitFor(200);
#endif
         }
         status_ = ST_ThreadAcq_Acquiring;
         Acquire();
      }
      else ack_locked_ = true;
	}
   status_ = ST_ThreadAcq_Stopping;
   if (gb_no_hw) gb_no_hw_acq_time_stamp.Stop();

   gb_buffer_hw->DBG_FileClose();

   for (i=0; i<(int)gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_hwut_ != NULL) 
         gb_virtual_channel[i]->buffer_hwut_->Release();
   }
#if !defined(_MSC_VER)
   delete wake_;
#endif

   // Detiene la adquisición
   status_ = ST_ThreadAcq_StoppingThreadScan;
   gb_acquiring_ = 0;
#if !defined(_MSC_VER)
   this->ReturnValue = EUT_NONE;
#endif

   if (LOG_GetEnabledFile() && status_file_name_ != "")
   {
      if ((f = fopen (status_file_name_.c_str(), "at")) != NULL)
      {
         time(&t);
         fprintf(f, "\r\n%s TThread_Acq (id: %d) -> End", ctime(&t), GetCurrentThreadId());
         fclose(f);
      }
   }
   status_ = ST_ThreadAcq_Stopped;
   end_ = true;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void TThread_Acq::Acquire(void)
{
int result;

   if (!gb_paused && (gb_trigger_source == TRG_SCAN_SW || gb_trigger_source == TRG_SW))
   {
      if (ws_trg_status_ == ST_ThreadAcq_SWTrigger_Ready || ws_trg_status_ == ST_ThreadAcq_SWTrigger_WaitingData)
      {
         result = UT_Run(1);
         if (result == 1) ws_trg_status_ = ST_ThreadAcq_SWTrigger_WaitingData;
      }
   }

   if ((result = UT_Acquire()) < 0)
   {
      error_ = RLOG(result);
      status_ = ST_ThreadAcq_Error;
      return;
   }
   if (result > 0)
   {
      ws_trg_status_ = ST_ThreadAcq_SWTrigger_ReceivingData;
   }
   else
   {
      if (ws_trg_status_ == ST_ThreadAcq_SWTrigger_ReceivingData) 
         ws_trg_status_ = ST_ThreadAcq_SWTrigger_Ready;
   }

#if !defined(_MSC_VER)
   if (gb_getting_data != NULL)
   {
      if (result > 0) gb_getting_data->Brush->Color = clLime;
      else gb_getting_data->Brush->Color = clRed;
   }
#endif

   //if (gb_statistics)
   //{
      //n_ut_rd.Add(1);
   //   n_acq_data.Add((unsigned long)(result * 2));
   //}
}
bool TThread_Acq::Locked(bool data)
{
   bool result = true;
   CTimeout* timeout = NULL;

   locked_ = data;
   if (Locked()) return result;
   //ack_locked_ = false;
   if (data)
   {
      timeout = new CTimeout(1000, MILISECONDS);
      timeout->Start();
      while (!Locked() && !timeout->Timeout());
      result = Locked();
   }
   if (timeout != NULL) delete timeout;
   return result;
}

#if defined(_MSC_VER)

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Acq::Resume(void)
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
   {
      error_ = ELOG(charEUT_ThreadResume, EUT_ThreadResume);
      status_ = ST_ThreadAcq_Error;
      return error_;
   }
   if ((dword_value = ResumeThread(thread_handle_)) == (DWORD)-1)
   {
      error_ = ELOG(charEUT_ThreadResume, EUT_ThreadResume);
      status_ = ST_ThreadAcq_Error;
      return error_;
   }   
   return EUT_NONE;
}

#endif