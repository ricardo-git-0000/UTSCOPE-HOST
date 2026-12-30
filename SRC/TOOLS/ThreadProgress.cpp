//---------------------------------------------------------------------------

//#if defined(_MSC_VER)
//   #include "vc_tad.h"
//#else
   #include <vcl.h>
   #pragma hdrstop
//#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ThreadProgress.h"
#include "CVisualAcqChannel.h"
#include "app_err.h"
#include "bin_fileformat.h"
#include "ctimer.h"
#include "ut_load.h"
#include "ut_reg.h""
#include "cfat.h""

#pragma package(smart_init)

#pragma resource "*.dfm"
TFormProgress *FormProgress = NULL;
TThread_Progress *process_progress = NULL;
TProgressBar *gb_progress_bar_pri = NULL;
TProgressBar *gb_progress_bar_sec = NULL;
TStatusBar *gb_status_bar = NULL;

bool gb_update_scan_data_enabled = true;

//---------------------------------------------------------------------------

//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
//
//      Synchronize(UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall Unit1::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------

// _____________________________________________________________________________
// ------ TFormProgress class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
__fastcall TFormProgress::TFormProgress(TComponent* Owner)
    : TForm(Owner)
{
}
// _____________________________________________________________________________
// ------ TThread_Progress class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
__fastcall TThread_Progress::TThread_Progress ( int progress_type,
                                                void *parameter,
                                                unsigned int *progress_max_pri,
                                                unsigned int *progress_max_sec,
                                                bool CreateSuspended)
    : TThread(CreateSuspended)
{
int n_parameters = 0;

   error_ = 0;
   progress_type_ = progress_type;
   progress_auxiliar_ = 0;
   progress_trigger_ = 0;
   progress_status_[0] = 0;
   progress_status_auxiliar_[0] = 0;
   progress_status_trigger_[0] = 0;
   progress_status_caption_[0] = 0;
   wake_event_ = NULL;
   channel_ = -1;
   signal_end_ = false;
   progress_bar_pri_enabled_ = true;
   progress_bar_sec_enabled_ = true;
#ifdef _BUILDER6
	wake_event_ = new TSimpleEvent;
#else
	wake_event_ = new TEvent(false);
#endif
   wake_event_->ResetEvent();

   switch (progress_type_)
   {
   case Pogress_UpdateAuxiliarLineData:
      if (parameter != NULL)
      {
         if ((n_parameters = *((int *)parameter)) > 2)
         {
            auxiliar_line_ = *(++((int *)parameter));
            channel_ = *(++((int *)parameter));
            if ((error_ = UpdateScanData_ProgressMax (   channel_,
                                                         progress_max_pri,
                                                         progress_max_sec)) < 0)
            {
               RLOG(error_);
               return;
            }
         }
         else if ((n_parameters = *((int *)parameter)++) > 1)
         {
            auxiliar_line_ = *(++((int *)parameter));
            if ((error_ = UpdateScanData_ProgressMax (   progress_max_pri,
                                                         progress_max_sec)) < 0)
            {
               RLOG(error_);
               return;
            }
         }
      }
      break;

   case Pogress_UpdateScanData:
      if (parameter != NULL)
      {
         channel_ = *(int *)parameter;
         if ((error_ = UpdateScanData_ProgressMax (   channel_,
                                                      progress_max_pri,
                                                      progress_max_sec)) < 0)
         {
            RLOG(error_);
            return;
         }
      }
      else
      {
         if ((error_ = UpdateScanData_ProgressMax (   progress_max_pri,
                                                      progress_max_sec)) < 0)
         {
            RLOG(error_);
            return;
         }
      }
      break;
   case Pogress_SaveBINData:
      if (parameter != NULL)
      {
         file_ = AnsiString((char *)parameter);
         if ((error_ = SaveBINData_ProgressMax (   progress_max_pri,
                                                   progress_max_sec)) < 0)
         {
            RLOG(error_);
            return;
         }
      }
      break;
   case Pogress_SaveACQData:
      if (parameter != NULL)
      {
         file_ = AnsiString((char *)parameter);
//         if (progress_max_pri != NULL) (*progress_max_pri) = SYS->GetVirtualChannelsNumber();
         if (progress_max_sec != NULL) FAT_SaveACQData_ProgressMax (progress_max_sec);
         progress_bar_pri_enabled_ = false;
      }
      break;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
__fastcall TThread_Progress::~TThread_Progress()
{
   if (wake_event_ != NULL) delete wake_event_;
   wake_event_ = NULL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void __fastcall TThread_Progress::Execute()
{
int i;

   switch (progress_type_)
   {
   case Pogress_UpdateAuxiliarLineData:
      if (channel_ < 0)
      {
         for (i=0; i<gb_visual_acq_channels.size(); i++)
         {
            if ((error_ = UT_UpdateScanData2 (   i,
                                                &progress_auxiliar_,
                                                &progress_trigger_,
                                                progress_status_,
                                                &signal_end_)) < 0)
               RLOG(error_);
         }
      }
      else
      {
         if ((error_ = UT_UpdateScanData2 (   channel_,
                                             &progress_auxiliar_,
                                             &progress_trigger_,
                                             progress_status_,
                                             &signal_end_)) < 0)
            RLOG(error_);
      }
      break;
   case Pogress_UpdateScanData:
      if (channel_ < 0)
      {
         for (i=0; i<gb_visual_acq_channels.size(); i++)
         {
            progress_auxiliar_ = 0;
            progress_trigger_ = 0;
            if ((error_ = UT_UpdateScanData2 (   i,
                                                &progress_auxiliar_,
                                                &progress_trigger_,
                                                progress_status_,
                                                &signal_end_)) < 0)
               RLOG(error_);
         }
      }
      else
      {
         if ((error_ = UT_UpdateScanData2 (   channel_,
                                             &progress_auxiliar_,
                                             &progress_trigger_,
                                             progress_status_,
                                             &signal_end_)) < 0)
            RLOG(error_);
      }
      break;
   case Pogress_SaveBINData:
      if ((error_ = APP_SaveBINData (  file_.c_str(),
                                       &progress_auxiliar_,
                                       &progress_trigger_,
                                       progress_status_auxiliar_,
                                       progress_status_trigger_,
                                       &signal_end_)) < 0)
         RLOG(error_);
      break;
   case Pogress_SaveACQData:
      if ((error_ = FAT_SaveACQData (  file_.c_str(),
//                                       &progress_auxiliar_,
                                       &progress_trigger_,
//                                       progress_status_auxiliar_,
                                       progress_status_trigger_,
                                       &signal_end_)) < 0)
         RLOG(error_);
      break;
   }

   wake_event_->SetEvent();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TWaitResult TThread_Progress::WakeEvent(LongWord timeout)
{
   if (wake_event_ != NULL)
      return wake_event_->WaitFor(timeout);
   else
      return wrTimeout;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Progress::SetSignalEnd(bool wait)
{
TWaitResult wait_result = wrTimeout;
CTimeout *timeout = NULL;

   signal_end_ = true;
   if (wait)
   {
      timeout = new CTimeout(1000., MILISECONDS);
      timeout->Start();
      while ((wait_result = WakeEvent(1)) == wrTimeout && !timeout->Timeout());
      if (timeout != NULL) delete timeout;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ShowFormProgress (int progress_type, AnsiString caption, void *parameter)
{
int result;
unsigned int progress_max_pri, progress_max_sec;
TWaitResult wait = wrTimeout;

   switch (progress_type)
   {
   case Pogress_UpdateAuxiliarLineData:
      if (!gb_update_scan_data_enabled) return EAPP_NONE;
      if (!SWProcessing()) return EAPP_NONE;
      break;
   case Pogress_UpdateScanData:
      if (!gb_update_scan_data_enabled) return EAPP_NONE;
      break;
   }

   FormProgress->Caption = caption;
   FormProgress->StatusBar->SimplePanel = true;

   FormProgress->StatusBar->Font->Size = 10;
   FormProgress->StatusBar->Font->Style = TFontStyles()<< fsBold;
   FormProgress->StatusBar->SimplePanel = true;
   FormProgress->ProgressBar_Pri->Position = 0;
   FormProgress->ProgressBar_Sec->Position = 0;

   process_progress = new TThread_Progress ( progress_type,
                                             parameter,
                                             &progress_max_pri,
                                             &progress_max_sec,
                                             true); // create but don’t run;
   process_progress->Priority = tpHighest; // set the priority lower than normal
   process_progress->Resume(); // now start the thread running

   FormProgress->ProgressBar_Pri->Max = progress_max_pri;
   if (progress_max_sec > 0)
   {
      FormProgress->ProgressBar_Sec->Max = progress_max_sec;
      FormProgress->ProgressBar_Sec->Visible = true;
   }
   else FormProgress->ProgressBar_Sec->Visible = false;

   gb_progress_bar_pri = FormProgress->ProgressBar_Pri;
   gb_progress_bar_sec = FormProgress->ProgressBar_Sec;
   gb_status_bar = FormProgress->StatusBar;

   FormProgress->ProgressBar_Pri->Visible = process_progress->ProgressBarPriEnabled();

   FormProgress->Timer->Enabled = true;
   FormProgress->ShowModal();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ShowProgress (   int progress_type,
                     void *parameter,
                     TProgressBar *progress_bar_pri,
                     TProgressBar *progress_bar_sec,
                     TStatusBar *status_bar)
{
int result;
unsigned int progress_max_pri, progress_max_sec;
TWaitResult wait = wrTimeout;
bool fin;

   if (!SYS->FileLoaded()) return EAPP_NONE;
   switch (progress_type)
   {
   case Pogress_UpdateAuxiliarLineData:
      if (!gb_update_scan_data_enabled) return EAPP_NONE;
      if (!SWProcessing()) return EAPP_NONE;
      break;
   case Pogress_UpdateScanData:
      if (!gb_update_scan_data_enabled) return EAPP_NONE;
      break;
   }

   if (progress_bar_pri != NULL) progress_bar_pri->Position = 0;
   if (progress_bar_sec != NULL) progress_bar_sec->Position = 0;

   if (!SYS->GetCScanEnabled())
//   {
      progress_bar_pri->Visible = false;
//      progress_bar_pri->Height = p_Progress->Height / 2;
   else progress_bar_pri->Visible = true;

   if (process_progress != NULL) CloseProgress();
   process_progress = new TThread_Progress ( progress_type,
                                             parameter,
                                             &progress_max_pri,
                                             &progress_max_sec,
                                             true); // create but don’t run;
   process_progress->Priority = tpHighest; // set the priority lower than normal
   process_progress->Resume(); // now start the thread running

   if (progress_bar_pri != NULL) progress_bar_pri->Max = progress_max_pri;
   if (progress_bar_sec != NULL)
   {
      if (progress_bar_sec > 0)
      {
         progress_bar_sec->Max = progress_max_sec;
         progress_bar_sec->Visible = true;
      }
      else progress_bar_sec->Visible = false;
   }

   gb_progress_bar_pri = progress_bar_pri;
   gb_progress_bar_sec = progress_bar_sec;
   gb_status_bar = status_bar;
   FormProgress->Timer->Enabled = true;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CloseProgress (void)
{
   if (process_progress != NULL)
   {
      process_progress->SetSignalEnd();
      process_progress->Terminate();
      process_progress->WaitFor();
      delete process_progress;
      process_progress = NULL;
   }
   FormProgress->Timer->Enabled = false;
   gb_progress_bar_pri = NULL;
   gb_progress_bar_sec = NULL;
   gb_status_bar = NULL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void __fastcall TFormProgress::FormClose(TObject *Sender, TCloseAction &Action)
{
   CloseProgress();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void __fastcall TFormProgress::TimerTimer(TObject *Sender)
{
TWaitResult wait = wrTimeout;
AnsiString auxiliar_status, trigger_status;

   if ((wait = process_progress->WakeEvent(1)) == wrTimeout)
   {
      if (gb_progress_bar_pri != NULL) gb_progress_bar_pri->Position = process_progress->GetProgressAuxiliar();
      if (gb_progress_bar_sec != NULL && gb_progress_bar_sec->Visible)
      {
         gb_progress_bar_sec->Position = process_progress->GetProgressTrigger();
         if (gb_status_bar != NULL)
         {
            if (gb_progress_bar_pri != NULL && process_progress->ProgressBarPriEnabled())
               auxiliar_status.sprintf("Aux. Line %d/%d",gb_progress_bar_pri->Position, gb_progress_bar_pri->Max);
            else auxiliar_status = "";

            if (gb_progress_bar_sec != NULL)
            {
               if (process_progress->GetProcessType() == Pogress_SaveACQData)
                  trigger_status.sprintf("Creating .ACQ File %d/%d MBytes",
                     gb_progress_bar_sec->Position * gb_progress_bar_steps,
                     gb_progress_bar_sec->Max * gb_progress_bar_steps);
               else
                  trigger_status.sprintf("Trig. Line %d/%d",gb_progress_bar_sec->Position, gb_progress_bar_sec->Max);
            }
            gb_status_bar->SimpleText =  AnsiString ( process_progress->GetProgressStatus() +
                                                      + " (" +
                                                      auxiliar_status + //process_progress->GetProgressStatusAuxiliar() +
                                                      + " - " +
                                                      trigger_status + //process_progress->GetProgressStatusTrigger() +
                                                      + ")");
         }
      }
      else
      {
         if (gb_status_bar != NULL)
            gb_status_bar->SimpleText =  process_progress->GetProgressStatusAuxiliar();
      }
   }
   if (wait != wrTimeout)
   {
      if (gb_progress_bar_pri != NULL) gb_progress_bar_pri->Position = gb_progress_bar_pri->Max;
      if (gb_progress_bar_sec != NULL) gb_progress_bar_sec->Position = gb_progress_bar_sec->Max;
      if (FormProgress != NULL && FormProgress->Visible) FormProgress->Close();
      else CloseProgress();
   }
}


void __fastcall TFormProgress::FormKeyUp(TObject *Sender, WORD &Key, TShiftState Shift)

{
   if (Key == 0x1B) Close();
}
//---------------------------------------------------------------------------

