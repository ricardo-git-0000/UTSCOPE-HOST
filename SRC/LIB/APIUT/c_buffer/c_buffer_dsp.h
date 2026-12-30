#ifndef c_buffer_dspH
#define c_buffer_dspH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_dsp_tgc.h"
#include "c_dsp_gate.h"
#include "c_buffer_scan.h"
#include "t_vch_data.h"
#include "c_log.h"
#include "c_dsp_speckle.h"
#include "c_dsp_wavelet.h"
#include "mathlib.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef struct T_PtrBufferScanHWGate
{
   CBufferScan* peak_ad_value;
   CBufferScan* position_sample;
   CBufferScan* start_sample;
   CBufferScan* alarm;
} T_PtrBufferScanHWGate;

// _____________________________________________________________________________
// ------ CBufferDSP class
// _____________________________________________________________________________
// =============================================================================

class CBufferDSP : public CDSP_TGC, public CLOG
{
private:

   T_VCH_ConfigData *vch_;
   bool lshift_;

   bool save_data_;
   bool update_scan_data_;
   unsigned long auxiliar_index_bscan_;
   int tgc_start_sample_;
   vector<float> gain_lin_tgc_;
   bool tgc_enabled_;

   unsigned long n_lines_trg_;
   unsigned long n_lines_aux_;
   int id_gate_;

   vector<double> image_fsh_double_;
   vector<char> image_int8_;
   vector<T_PtrBufferScanHWGate> hw_gate_;
   vector<short int> hw_gate_threshold_;
   //vector<short int> buffer_swap_;

   bool ema_filter_enabled_;
   float ema_filter_factor_;

   bool sma_filter_enabled_;
   int sma_filter_kernel_;

   bool ascan_alignment_enabled_;
   int ascan_alignment_threshold_;
   int ascan_alignment_start_;
   int ascan_alignment_end_;

   int offset_line_;

protected:

   CBufferScan *buffer_dsp_data_int8_;
   CBufferScan *buffer_dsp_data_db_int8_;
   CBufferScan *buffer_dsp_data_double_;

   void SetUpdateFlag(void) {update_scan_data_ = true;}

   void ResetUpdateFlag(void) {update_scan_data_ = false;}

public:

   vector<CDSP_Gate*> sw_gate_;
   CBufferScan* buffer_dsp_data_;
   unsigned long n_samples_;
   std::atomic<int> currentAuxiliarUpdateScanPercent;
   std::atomic<int> currentAuxiliarUpdateScan;

   CBufferDSP (T_VCH_ConfigData *vch);

   ~CBufferDSP();

   void SetVCHConfig(T_VCH_ConfigData* vch);

   void OffsetLine(int data);
   int OffsetLine(void) { return offset_line_; }

   unsigned long Print(FILE *f);

   unsigned long GetMemory(void);

   void Clear(void);
   void ClearData (void);
   void ClearGates(void);

   int MemoryFree(void);
   int MemoryFree_SWGate(int id_gate=-1);
   int MemoryFree_HWGate(int id_gate=-1);
   int MemoryFree_Data(void);

   int UpdateConfig (void);
   int UpdateConfig(unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned long n_samples);
   int UpdateConfig_SWGate(int id_gate = -1);
   int UpdateConfig_SWGate(unsigned long n_lines_trg, unsigned long n_lines_aux, int id_gate = -1);
   int CreateRangeImage_SWGate(int id_gate = -1);

   int Release (void);

   int Get(CBufferScan* ptrbuf_data, CBufferScan* ptrbuf_data_lost, unsigned long n_samples, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end);
       
   int Get(short int* data, uint64 n_data, unsigned long n_samples, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end);

   int GetRectifiedWave(short int* data_in, unsigned long n_data_in, short int* data_out, unsigned long n_data_out, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end);
      
   int WriteData(short int* data, unsigned long n_data, unsigned long index_trg, unsigned long index_aux);

   int GetSWGate(vector<short int>& data, short int* peak, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, int id_gate, short int linked_start);
   
   int GetAScan(vector<short int> &data);

   int WriteHWGate(short int peak_ad_value, short int position, unsigned short start_sample, unsigned short alarm, unsigned long index_trg, unsigned long index_aux, int id_gate);   
      
   int UpdateScanData_SWGate(CBufferScan* ptrbuf_data, CBufferScan* ptrbuf_data_lost, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end);
       
   int UpdateScanData (CBufferScan * ptrbuf_data, CBufferScan* ptrbufr_data_lost, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end);

   int GetBuffer_ImageData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar);

   int GetBuffer_LastData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_trigger, unsigned long *index_auxiliar);
   
   int GetBuffer_NextDataCounter(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar, int timeout_ms);

   int GetBuffer_LastHWGateData(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* alarm, unsigned long* index_trigger, unsigned long* index_auxiliar, int id_gate);

   int GetBuffer_HWGateData(short int* peak_ad_value, short int* position_sample, unsigned short* start_sample, unsigned short* alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate);

   int GetBufferScanData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images);
   
   int GetBufferTriggerLineData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar, unsigned long *n_acquisitions_to_end, unsigned char *available_images);

   int GetBufferTriggerLineData_FSH_double (double *data, unsigned long size_data, unsigned long *n_data, unsigned long *n_acquisitions_to_end, unsigned char *available_images);

   int GetBufferTriggerLineData_FSH_int8 (char *data, unsigned long size_data, unsigned long *n_data, unsigned long *n_acquisitions_to_end, unsigned char *available_images);

   int GetBufferTriggerLineData_dB_int8 (char *data, unsigned long size_data, unsigned long *n_data, unsigned long *n_acquisitions_to_end, unsigned char *available_images);

   void SetTriggerIndexLast (int index_last);

   void SetAuxiliarIndexLast (int index_aux);

   void SetDataNumberLast (unsigned long n_data);

   bool DataEnabled (void);
   void DataDisabled(void);

   bool SWGateEnabled (void);

   bool Enabled_LOG(void) {return CLOG::Enabled();}
   int Enabled_LOG(bool data);

   bool Enabled_WAVELET(void) { return MATH_GetWaveletEnabled(); }
   int Enabled_WAVELET(bool data) { return MATH_SetWaveletEnabled(data); };

   bool WAVELET_HilbertEnabled(void) { return MATH_WAVELET_GetHilbertEnabled() ? 1 : 0; }
   void WAVELET_HilbertEnabled(bool data) { MATH_WAVELET_SetHilbertEnabled(data ? 1 : 0); };

   int SET_LogarithmicDynamicRange(float data) {return CLOG::SetDynamicRange(data);}
   float GET_LogarithmicDynamicRange(void) {return CLOG::GetDynamicRange();}

   void SetLeftShift(bool data);

   int GetBuffer_HWGate_PeakADValue(void* data, unsigned long size_data, unsigned long* n_data, int gate);

   int GetBufferSWGate_PeakADValue(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate);
   int GetBufferSWGate_PositionSample(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate);
   int GetBufferSWGate_Alarm(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate);
   int GetBufferSWGate_StartSample(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate);

   int GetBufferSWGate_Alarm(unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access);
   int GetBufferSWGate(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access);
   int GetBufferSWGate_MultiplePeaks(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* alarm, int n_peaks, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access);

   int GetBufferSWGate(vector<TPtrBufferGate>& sw_gate, bool safe_access);

   CPtr* GetPtrBuffer_SWGate_PeakADValue(int id_gate, bool safe_access);
   CPtr* GetPtrBuffer_SWGate_PositionSample(int id_gate, bool safe_access);
   CPtr* GetPtrBuffer_SWGate_Alarm(int id_gate, bool safe_access);
   CPtr* GetPtrBuffer_SWGate_StartSample(int id_gate, bool safe_access);

   int SetLinkedSWGate(int id_gate, int id_linked_gate);
   int GetLinkedSWGate(int id_gate, int* id_linked_gate);

   int SetEMAFilter(bool enabled, float factor);
   bool GetEMAFilterEnabled(void) { return ema_filter_enabled_; }
   float GetEMAFilterFactor(void) { return ema_filter_factor_; }

   int SetSMAFilter(bool enabled, int kernel);
   bool GetSMAFilterEnabled(void) { return sma_filter_enabled_; }
   int GetSMAFilterKernel(void) { return sma_filter_kernel_; }

   void SetAScanAlignmentEnabled(bool data) { ascan_alignment_enabled_ = data; }
   void SetAScanAlignmentThreshold(int data) { ascan_alignment_threshold_ = data; }
   void SetAScanAlignmentStart(int data) { ascan_alignment_start_ = data; }
   void SetAScanAlignmentEnd(int data) { ascan_alignment_end_ = data; }

};

#endif
