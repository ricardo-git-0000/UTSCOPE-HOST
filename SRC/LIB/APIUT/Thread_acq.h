#ifndef Thread_acqH
#define Thread_acqH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#define NOMINMAX
//#include <winsock2.h>
#include <windows.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#if defined(_MSC_VER)
   #include "thread_vsapi.h"
#endif
#include "cfat.h"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef enum TThread_Acq_Status
{
	ST_ThreadAcq_Stopped             = 0,
	ST_ThreadAcq_Starting            = 1,
	ST_ThreadAcq_StartingBuffer      = 2,
	ST_ThreadAcq_Running             = 3,
	ST_ThreadAcq_Waiting             = 4,
	ST_ThreadAcq_Acquiring           = 5,
	ST_ThreadAcq_Stopping            = 6,
   ST_ThreadAcq_StoppingThreadScan  = 7,
   ST_ThreadAcq_Error               = 8,
} TThread_Acq_Status;

typedef enum TThread_Acq_SWTrigger_Status
{
   ST_ThreadAcq_SWTrigger_Ready = 0,
   ST_ThreadAcq_SWTrigger_ReceivingData = 1,
   ST_ThreadAcq_SWTrigger_WaitingData = 2,
} TThread_Acq_SWTrigger_Status;

// _____________________________________________________________________________
// ------ TThread_Acq class
// _____________________________________________________________________________
// =============================================================================

#if defined(_MSC_VER)
class TThread_Acq
#else
class TThread_Acq : public TThread
#endif
{
private:
#if !defined(_MSC_VER)
   #ifdef _BUILDER6
      TSimpleEvent *wake_;
   #else
      TEvent *wake_;
   #endif
#endif
   unsigned long time_;
   bool locked_;
   bool ack_locked_;
   bool end_;
   volatile LONG startup_ready_;
   int error_;
   AnsiString status_file_name_;
   TThread_Acq_Status status_;
   TThread_Acq_SWTrigger_Status ws_trg_status_;

protected:
    
#if !defined(_MSC_VER)   
   void __fastcall Execute();
#endif

public:

#if defined(_MSC_VER)
   HANDLE thread_handle_;
   DWORD thread_id_;
   bool Terminated;
   DWORD ReturnValue;
   DWORD wait_timeout_;
   TThreadPriority Priority;

   TThread_Acq (  bool CreateSuspended,
                  unsigned long wait_time=0);
   void ThreadFunction(void);
   void Terminate(void) {Terminated = true;}
   void WaitFor(void) {WaitForSingleObject(thread_handle_, wait_timeout_);}
   int Resume(void);

#else
   //void __fastcall Execute();
   __fastcall TThread_Acq (	bool CreateSuspended,
//   									unsigned long n_acq=1,
                              unsigned long wait_time=0);
#endif
   bool StartupReady(void) { return InterlockedCompareExchange(&startup_ready_,0,0)!=0; }
   int GetError(void) { return error_; }

   void StatusFileName(AnsiString data) {status_file_name_ = data;}
   void Acquire(void);
   bool End(void) {return end_;}
   TThread_Acq_Status GetStatus(void) {return status_;}
   bool Locked(bool data);// {locked_ = data; ack_locked_ = false; }
   //bool WaitLocked(void);
   bool Locked(void) {return locked_;}
};

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

extern TThread_Acq *gb_process_acq;
#if !defined(_MSC_VER)
extern TShape *gb_getting_data;
#endif

#endif
