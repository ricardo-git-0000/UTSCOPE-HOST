#ifndef c_firH
#define c_firH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_scan.h"

// _____________________________________________________________________________
// ------ D A T A   T Y P E S
// =============================================================================

// _____________________________________________________________________________
// ------ CFIR class
// _____________________________________________________________________________
// =============================================================================
class CFIR
{
private:

   vector<float> coefficients_;
   vector<float> coefficients_fft_;
   float filter_factor_;
   float sampling_frequency_;
   float low_frequency_;
   float high_frequency_;

   unsigned long n_samples_;
   unsigned long n_lines_trg_;
   unsigned long n_lines_aux_;
   int ch_;
   bool enabled_;
   bool save_data_;
   bool update_scan_data_;
   unsigned long auxiliar_index_bscan_;

protected:

   CBufferScan *buffer_fir_data_;
   CBufferScan *buffer_fir_swap_;

   void SetUpdateFlag(void) {update_scan_data_ = true;}

   void ResetUpdateFlag(void) {update_scan_data_ = false;}

   void SetLeftShift(bool data);

public:

   CFIR::CFIR(int ch);

   CFIR::~CFIR();

//   unsigned long Print(FILE *f);

   int UpdateConfig (bool lshift);

   int SaveData ( float *signal,
                  short int *filtered_signal,
                  char *file=NULL);

   int MemoryResize (   unsigned long n_lines_trg,
                        unsigned long n_lines_aux,
                        int n_samples,
                        bool lshift);

   int MemoryFree(void);

   void SetAuxiliarIndexBScan(unsigned long data) {auxiliar_index_bscan_ = data;}

   bool Enabled(void) {return enabled_;}

   void Enabled(bool data, bool lshift);

   //bool UpdateFlag(void) {return update_scan_data_;}

   int GetFIR (   CPtr *buffer_float_data,
                  unsigned long index_trg,
                  unsigned int *progress_sec=NULL,
                  char *progress_status_sec=NULL);

   int Release (void);

   int UpdateData (CPtr *ptrbuffer_float_data);

   int UpdateScanData ( CBufferScan *ptrbuffer_data,
                        unsigned long index_aux,
                        unsigned int *progress_trigger,
                        int *signal_end);

   void SaveData(void) {save_data_ = true;}
};

#endif
