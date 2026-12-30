//---------------------------------------------------------------------------

#ifndef ThreadProgressH
#define ThreadProgressH


// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <ComCtrls.hpp>

#define Pogress_UpdateScanData         0
#define Pogress_UpdateAuxiliarLineData 1
#define Pogress_SaveBINData            2
#define Pogress_SaveACQData            3

//---------------------------------------------------------------------------
class TFormProgress : public TForm
{
__published:	// IDE-managed Components
    TStatusBar *StatusBar;
   TTimer *Timer;
   TPanel *p_ProgressBar;
   TProgressBar *ProgressBar_Sec;
   TProgressBar *ProgressBar_Pri;
   void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
   void __fastcall TimerTimer(TObject *Sender);
   void __fastcall FormKeyUp(TObject *Sender, WORD &Key, TShiftState Shift);

private:	// User declarations

public:		// User declarations
    __fastcall TFormProgress(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFormProgress *FormProgress;
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
class TThread_Progress : public TThread
{
private:
   char progress_status_[255];
   char progress_status_auxiliar_[255];
   char progress_status_trigger_[255];
   char progress_status_caption_[255];
   AnsiString file_;
   unsigned int progress_auxiliar_;
   unsigned int progress_trigger_;
   int error_;
   int progress_type_;
   int channel_;
   int auxiliar_line_;
   int signal_end_;
   bool progress_bar_pri_enabled_;
   bool progress_bar_sec_enabled_;
#ifdef _BUILDER6
   TSimpleEvent *wake_event_;
#else
   TEvent *wake_event_;
#endif

protected:
    void __fastcall Execute();

public:
   __fastcall TThread_Progress ( int progress_type,
                                 void *parameter,
                                 unsigned int *progress_max_pri,
                                 unsigned int *progress_max_sec,
                                 bool CreateSuspended);
   __fastcall ~TThread_Progress();
   unsigned int GetProgressAuxiliar(void) {return progress_auxiliar_;}
   unsigned int GetProgressTrigger(void) {return progress_trigger_;}
   AnsiString GetProgressStatusAuxiliar(void) {return AnsiString(progress_status_auxiliar_);}
   AnsiString GetProgressStatusTrigger(void) {return AnsiString(progress_status_trigger_);}
   AnsiString GetProgressStatus(void) {return AnsiString(progress_status_);}
   char *GetProgressStatusCaption(void) {return progress_status_caption_;}
   int GetError(void) {return error_;}
   void SetSignalEnd(bool wait=false);
   TWaitResult WakeEvent(LongWord timeout);
   bool ProgressBarPriEnabled (void) {return progress_bar_pri_enabled_;}
   bool ProgressBarSecEnabled (void) {return progress_bar_sec_enabled_;}
   int GetProcessType(void) {return progress_type_;}
};
//---------------------------------------------------------------------------

extern bool gb_update_scan_data_enabled;
extern TThread_Progress *process_progress;

int ShowFormProgress (int progress_type, AnsiString caption, void *parameter);
int ShowProgress (   int progress_type,
                     void *parameter,
                     TProgressBar *progress_bar_pri,
                     TProgressBar *progress_bar_sec,
                     TStatusBar *status_bar);
void CloseProgress (void);

#endif
