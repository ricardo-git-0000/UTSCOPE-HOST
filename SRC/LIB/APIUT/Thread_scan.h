//---------------------------------------------------------------------------

#ifndef Thread_scanH
#define Thread_scanH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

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
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define Thread_AcqScan_TRG_SW					0
#define Thread_AcqScan_TRG_SCAN_ENCODER	3
#define Thread_AcqScan_TRG_SCAN_SW			4
#define Thread_AcqScan_SCAN			0
#define Thread_AcqScan_ACQUIRE			1

#define MASK_TRIGGER_ERROR		0x01
#define MASK_TRIGGER_NO_ARMED	0x02
#define MASK_TRIGGER_NO_MEMORY	0x04

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef enum TThread_AcqScan_Status
{
	ST_ThreadAcqScan_Stopped            = 0,
	ST_ThreadAcqScan_Starting           = 1,
	ST_ThreadAcqScan_StartingBuffer     = 2,
	ST_ThreadAcqScan_Running            = 3,
	ST_ThreadAcqScan_Stopping           = 4,
	ST_ThreadAcqScan_StoppingThreadAcq  = 5,
	ST_ThreadAcqScan_Locked             = 6,
	ST_ThreadAcqScan_Error              = 7,
} TThread_AcqScan_Status;

// _____________________________________________________________________________
// ------ TThread_AcqScan class
// _____________________________________________________________________________
// =============================================================================

#if defined(_MSC_VER)
class TThread_AcqScan
#else
class TThread_AcqScan : public TThread
#endif
{
private:
	C_FAT* file_scan_data_;
	AnsiString file_acq_scan_data_;
	bool locked_;
	bool end_;
	TThread_AcqScan_Status status_;
	volatile LONG startup_ready_;
	int error_;
	int process_type_;
	unsigned long index_trigger_, index_auxiliar_;
	unsigned long n_trg_lines_, lines_to_end_line_;
	long index_auxiliar_saved_;
	AnsiString status_file_name_;
	unsigned long full_memory_times_;
	unsigned short acq_free_memory_;
	long acq_encoder_[10];
	vector<unsigned long> acq_counter_trigger_;
	long clear_flag_;
	int auxiliary_start_index_;

protected:

public:

	HANDLE thread_handle_;
	DWORD thread_id_;
	bool Terminated;
	DWORD ReturnValue;
	DWORD wait_timeout_;
	TThreadPriority Priority;

	TThread_AcqScan(bool CreateSuspended, int process_type = Thread_AcqScan_SCAN, int auxiliary_start_index = 0);
	void Terminate(void) { Terminated = true; }
	void WaitFor(void) { WaitForSingleObject(thread_handle_, wait_timeout_); }
	int Resume(void);
	void Clear(void);
	void ThreadFunction(void);
	void ThreadScanFunction(void);
	void ThreadAcquireFunction(void);
	bool StartupReady(void) { return InterlockedCompareExchange(&startup_ready_,0,0)!=0; }
   int GetError(void) { return error_; }
	int GetScanIndex(unsigned long* index_trigger, unsigned long* index_auxiliar);
	bool End(void) { return end_; }
	void StatusFileName(AnsiString data) { status_file_name_ = data; }
	unsigned long GetFullMemoryTimes(void) { return full_memory_times_; }
	unsigned short GetAcqFreeMemory(void) { return acq_free_memory_; }
	TThread_AcqScan_Status GetStatus(void) { return status_; }
	bool Locked(void) { return status_ != ST_ThreadAcqScan_Running; }
	bool Locked(bool data);
	void ResetAcquisitionsCounter(void);
	unsigned long GetAcquisitionsToEndLine(void);
	void SetAuxiliaryStartIndex(int data) { auxiliary_start_index_ = data; }
};

DWORD Execute(void);

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

extern TThread_AcqScan *gb_process_acq_scan;
extern int gb_process_acq_scan_type;
extern unsigned long gb_trg_error_prf;
extern unsigned long gb_trg_error_no_armed;
extern unsigned long gb_trg_error_no_memory;

#endif
