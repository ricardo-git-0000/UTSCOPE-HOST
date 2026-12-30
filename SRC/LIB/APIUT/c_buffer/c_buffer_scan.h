#ifndef c_buffer_scanH
#define c_buffer_scanH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

//#include <SyncObjs.hpp>
#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_ptr.h"
#include "c_critical_section.h"

// _____________________________________________________________________________
// ------ D E F I N E S
// =============================================================================

#define CBufferScan_NameSize 100

// _____________________________________________________________________________
// ------ CScanBuffer class
// _____________________________________________________________________________
// =============================================================================
class CBufferScan : public CBufferPtr
{
private:
   int error_code_;

public:

   AnsiString name_;
   unsigned long trigger_index_last_;
   unsigned long auxiliar_index_last_;
   unsigned long n_data_last_;
   bool swap_;

   CBufferScan (unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned long block_size, unsigned long data_size, bool lshift, int* error, AnsiString name="");
   ~CBufferScan();
   unsigned long  long Print(FILE *f);
   unsigned long long GetMemory(void) {return size_;}
   int Clear (bool clear_mem = true);
   int ClearBufferValue(int value);
   int Resize (   unsigned long n_lines_trg,
                  unsigned long n_lines_aux,
                  unsigned long block_size,
                  unsigned long data_size,
                  bool lshift);
   int Write ( void *data,
               unsigned long n_data,
               unsigned long index_trg,
               unsigned long index_aux,
               unsigned long index_block=0);
   int Write ( CPtr *ptr_buffer,
               unsigned long index_trg,
               unsigned long index_aux,
               unsigned long index_block=0);
   int Write_ShortToFloat (   short int *data,
                              unsigned long n_data,
                              unsigned long index_trg,
                              unsigned long index_aux,
                              unsigned long index_block=0,
                              unsigned int *progress=NULL);
   CPtr *GetPtrBufferData (   unsigned long index_aux,
                              unsigned long index_trg,
                              bool safe_access);
   int GetBufferData (void *data, unsigned long n_data, unsigned long* n_data_read, unsigned long index_trigger, unsigned long index_auxiliar);
   int GetBufferLastAuxiliarLineData ( void *data,
                                 unsigned long size_data,
                                 unsigned long *n_data,
                                 unsigned long *index_auxiliar,
                                 unsigned long n_blocks=0);
   int GetBufferLastData ( void *data,
                           unsigned long size_data,
                           unsigned long *n_data,
                           unsigned long *index_trg,
                           unsigned long *index_aux);
   int GetBufferLastIndex(unsigned long* index_trg, unsigned long* index_aux);
   int GetBufferAuxiliarLineLastData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_aux);
   void SetTriggerIndexLast(unsigned long data) {trigger_index_last_ = data;}
   void SetAuxiliarIndexLast(unsigned long data) {auxiliar_index_last_ = data;}
   void SetDataNumberLast(unsigned long data) {n_data_last_ = data;}
   unsigned long GetTriggerIndexLast(void) {return trigger_index_last_;}
   unsigned long GetAuxiliarIndexLast(void) {return auxiliar_index_last_;}
   int Release (void);
   unsigned long GetTriggerLines() {return n_lines_trg_;}
   unsigned long GetAuxiliarLines() {return n_lines_aux_;}
   unsigned long GetBlockSize() {return buffer_block_size_;}
   bool Swap(void) {return swap_;}
   void Swap(bool data) {swap_ = data;}
   unsigned long long GetBufferCapacity(void) {return CBufferPtr::GetBufferCapacity();}
   int Error(void) { return error_code_; }
   //int SetBufferData(unsigned char* data, unsigned long size_data, unsigned long* n_data, unsigned long index_trigger, unsigned long index_auxiliar);
   int LoadData(unsigned char* data, unsigned long n_data, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned long block_size, unsigned long data_size);
};

// _____________________________________________________________________________
// ------ D A T A   T Y P E S
// =============================================================================

typedef struct TPtrBufferScanGate
{
   bool enabled;
   CBufferScan *peak_ad_value;
   CBufferScan* peak_fsh_double;
   CBufferScan* peak_fsh_int8;
   CBufferScan* peak_db_int8;
   CBufferScan *position_sample;
   CBufferScan *start_sample;
   CBufferScan* position_time_double;
   CBufferScan* position_time_uint16;
   CBufferScan* position_distance_double;
   CBufferScan* position_distance_uint16;
   CBufferScan *alarm;
   bool echo_start_linked_enabled;
} TPtrBufferScanGate;

// _____________________________________________________________________________
// ------ 'CBufferScan' Access Functions
// _____________________________________________________________________________
// =============================================================================


CBufferScan* CBufferScan_Resize(CBufferScan* buffer_scan, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned long block_size, unsigned long data_size, bool lshift, int* error, AnsiString name = "");

#endif
