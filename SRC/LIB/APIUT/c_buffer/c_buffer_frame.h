//---------------------------------------------------------------------------

#ifndef c_buffer_frameH
#define c_buffer_frameH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"
#include "ut_tad.h"
#include "c_acq_data.h"
#include "c_critical_section.h"
#include "t_vch_data.h"
#include "c_buffer_dsp.h"

using namespace std;

typedef struct T_Frame
{
   T_Frame* sig;
   CAcqData *frame;
} T_Frame;

class CBufferFrame
{
private:

   CCriticalSection* plock_;
   T_Frame* wr_;
   T_Frame* rd_;
   unsigned long node_size_;
   unsigned long counter_;
   T_VCH_ConfigData* vch_;

protected:

public:
	
	CBufferDSP* dsp_;

   CBufferFrame(T_VCH_ConfigData* vch);
   ~CBufferFrame();
   void Clear(void);
   int Add(CAcqData* acq_data);
   T_Frame* Get(int timeout_ms);
   int GetAll(vector<T_Frame*>& data, int n_max_acq, int timeout_ms);
   unsigned long Size(void) { return node_size_ * counter_; }
   unsigned long Counter(void) { return counter_; }
   unsigned long Print(FILE* f);
   int UpdateConfig(void);
   int GetBuffer_1(short int* data, unsigned long size_data, unsigned long* counter, unsigned long* time_stamp, unsigned short* status, int timeout_ms);
   int GetBuffer_2(short int* data, unsigned long size_data, unsigned long* counter, unsigned long* timestamp, short int* hw_gate_peak, short int* hw_gate_peak_pos, short int* hw_gate_alarm, short int* sw_gate_peak, short int* sw_gate_peak_pos, short int* sw_gate_alarm, unsigned short* status, int timeout_ms);
   int GetBuffer_3(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned short* status, int n_max_acq, int timeout_ms);
   int GetBuffer_4(short int* data, unsigned long* counter, unsigned long* timestamp, short int* hw_gate_peak, short int* hw_gate_peak_pos, short int* hw_gate_alarm, short int* sw_gate_peak, short int* sw_gate_peak_pos, short int* sw_gate_alarm, unsigned short* status, int n_max_acq, int timeout_ms);
   int GetBuffer_5(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned long* encoder_index_1, unsigned long* encoder_index_2, unsigned short* status, int n_max_acq, int timeout_ms);
   int GetBuffer_6(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned long* encoder_index_1, unsigned long* encoder_index_2, short int* hw_gate_peak, short int* hw_gate_peak_pos, short int* hw_gate_alarm, short int* sw_gate_peak, short int* sw_gate_peak_pos, short int* sw_gate_alarm, unsigned short* status, int n_max_acq, int timeout_ms);
};
//---------------------------------------------------------------------------
#endif
