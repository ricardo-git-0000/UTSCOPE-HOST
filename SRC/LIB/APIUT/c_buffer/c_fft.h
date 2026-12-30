#ifndef c_fftH
#define c_fftH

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

typedef struct TPtrBufferScanFFT_CScan
{
   CBufferScan *magnitude;
   CBufferScan *phase;
   CBufferScan *frequency_position;
   CBufferScan *max;
   CBufferScan *index_max;
} TPtrBufferScanFFT_CScan;

typedef struct TPtrBufferScanFFT_BScan
{
   CBufferScan *magnitude;
   CBufferScan *phase;
} TPtrBufferScanFFT_BScan;

// _____________________________________________________________________________
// ------ CFFT class
// _____________________________________________________________________________
// =============================================================================
class CFFT
{
private:

   vector<float> fft_frequency_values_;
   unsigned long n_fft_points_;
   float fft_resolution_;

   bool fft_cscan_;
   int fft_signal_type_;
   unsigned int signal_start_gate_;
   unsigned int signal_width_gate_;
   unsigned int signal_end_gate_;
   float fft_start_gate_frequency_;
   float fft_width_gate_frequency_;
   unsigned int fft_start_gate_point_;
   unsigned int fft_width_gate_point_;
   unsigned int fft_end_gate_point_;
   int n_samples_;
   unsigned int n_lines_trg_;
   unsigned int n_lines_aux_;
   int sw_scan_gate_;
   int hw_scan_gate_;
   float sampling_frequency_;
   bool low_frequency_system_;
   bool save_data_;
   bool enabled_;
   int ch_;
   unsigned long auxiliar_index_bscan_;
   bool update_scan_data_;
   bool processing_;

   void SetTriggerIndexLast (unsigned long index_trg);
   void SetAuxiliarIndexLast (unsigned long index_aux);

protected:

   TPtrBufferScanFFT_BScan buffer_fft_bscan_;
   TPtrBufferScanFFT_CScan buffer_fft_cscan_;

   bool get_fft_bscan_magnitude_;
   bool get_fft_bscan_phase_;
   bool get_fft_cscan_max_;
   bool get_fft_cscan_index_max_;
   bool get_fft_cscan_magnitude_;
   bool get_fft_cscan_phase_;
   bool get_fft_cscan_frequency_position_;

   void SetUpdateFlag(void) {update_scan_data_ = true;}

   void ResetUpdateFlag(void) {update_scan_data_ = false;}

   void SetLeftShift(bool data);

public:

   CFFT::CFFT(int ch);

   CFFT::~CFFT();

   int UpdateConfig (bool lshift);

   void MemoryResize_Swap (void);

   int MemoryResize (   unsigned long n_lines_trg,
                        unsigned long n_lines_aux,
                        int n_samples,
                        bool lshift);

   int MemoryFree(void);

   bool Enabled(void) {return enabled_;}

   void Enabled(bool data, bool lshift);

   int UpdateScanData ( CBufferScan *ptrbuffer_data,
                        unsigned long index_aux,
                        unsigned int *progress_trigger,
                        int *signal_end);

   int SaveData ( float *signal,
                  short int *fft_magnitude,
                  short int *fft_phase,
                  float fft_max,
                  unsigned int index_fft_max,
                  char *file=NULL);

   int GetFFT (   CBufferScan *ptrbuffer_float_data,
                  unsigned long index_trg,
                  unsigned long index_aux,
                  unsigned long n_signals=1,
                  int *signal_end=NULL,
                  unsigned int *progress_sec=NULL);

   void Clear(void);

   void ResetEndAuxiliarLine (void);

   int UpdateFFTGatePosition(void);

   int UpdateFFTGateFrequency(void);

   int SetFFTGateFrequency(float start_gate, float width_gate);

   int SetFFTSignalType(int data);

   void SetFFTCscan(bool data);

   float GetFFTGateStartFrequency(void);

   float GetFFTGateWidthFrequency(void);

   float GetFFTGateEndFrequency(void);

   int SetFFTGatePoint(unsigned int start_gate, unsigned int width_gate);

   void SetLowFrequencySystem (void);

   void SetStandardFrequencySystem (void);

   vector<float> GetFFTFrequencyValues(void) {return fft_frequency_values_;}

   float GetMinFFTFrequency(void);

   float GetMaxFFTFrequency(void);

   unsigned int GetFFTGateStart(void) {return fft_start_gate_point_;}

   unsigned int GetFFTGateEnd(void) {return fft_end_gate_point_;}

   unsigned long GetFFTPointsNumber(void) {return n_fft_points_;}

   float GetFFTFrequencyResolution(void) {return fft_resolution_;}

   int GetFFTSignalType(void) {return fft_signal_type_;}

   int Release (void);

   void SaveData(void) {save_data_ = true;}

   void SetAuxiliarIndexBScan(unsigned long data) {auxiliar_index_bscan_ = data;}

   //bool UpdateFlag(void) {return update_scan_data_;}

   int SetSWGateCScan(int data);

   int SetHWGateCScan(int data);

   float GetFrequency(unsigned int index);

   bool Porcessing(void) {return processing_;}
};

void CFFT_MemoryFree_Swap(void);

extern TPtrBufferScanFFT_BScan gb_buffer_fft_bscan_swap;

#endif
