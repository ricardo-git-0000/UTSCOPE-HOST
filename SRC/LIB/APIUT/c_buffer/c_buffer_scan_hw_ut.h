//---------------------------------------------------------------------------

#ifndef c_buffer_scan_hw_utH
#define c_buffer_scan_hw_utH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_scan.h"
#include "c_critical_section.h"
#include "cfat.h"
#include "c_buffer_dsp.h"

// _____________________________________________________________________________
// ------ CBufferScanHW class
// _____________________________________________________________________________
// =============================================================================
class CBufferScanHWUT
{
private:

   bool get_time_stamp_;
   bool get_encoder_;
   bool get_counter_;
   bool get_status_;

   int n_lines_trg_, n_lines_aux_;
   unsigned long n_samples_;

   bool lshift_;
   unsigned long index_auxiliar_;

   unsigned long last_index_trigger_hw_gate_, last_index_auxiliar_hw_gate_;
   bool get_data_;
   bool get_data_lost;
   bool get_hw_gate_;
   T_VCH_ConfigData* vch_;

   bool update_memory_resize_;

public:

   CBufferScan *buffer_data_;
   CBufferScan* buffer_data_lost_;
   CBufferScan *buffer_data_int8_;
   CBufferDSP* dsp_buffer_;
   CBufferScan* buffer_acq_counter_;
   CBufferScan* buffer_trg_counter_;
   CBufferScan* buffer_time_stamp_;
   CBufferScan* buffer_trigger_error_;
   vector<CBufferScan*> buffer_encoder_value_;
   vector<CBufferScan*> buffer_encoder_index_;
   vector<TPtrBufferScanGate> buffer_hw_gate_;
   CBufferScan* buffer_memory_free_;
   CBufferScan* buffer_user_tag_;

   CBufferScanHWUT (T_VCH_ConfigData* vch);
   ~CBufferScanHWUT();
   void OffsetLine(int data);
   int OffsetLine(void);
   int UpdateMemoryResize(void);
   void SetUpdateMemoryResize(void);
   void SetVCHConfig(T_VCH_ConfigData* vch);
   uint64 Print(FILE *f);
   uint64 GetMemory(void);
   int MemoryResize(int n_samples, int n_lines_trg, int n_lines_aux);
   int UpdateConfig(void);
   int MemoryResize_HWGates(int n_lines_trg, int n_lines_aux);
   int MemoryResize_HWGate(int n_lines_trg, int n_lines_aux, int gate);
   int MemoryResize_HWGate(void);
   int MemoryResize_HWGate(int gate);
   int MemoryFree_HWGate(int id_gate=-1);
   int MemoryFree(void);
   int GetScanLinesTrigger(void) {return n_lines_trg_;}
   int GetScanLinesAuxiliar(void) {return n_lines_aux_;}
   void SetLeftShift(bool data);
   bool GetLeftShift(void) {return lshift_;}
   unsigned long GetSamplesNumber (void) {return n_samples_;};
   bool GetHWGateEnabled(int gate);
   int WriteData (short int *data, unsigned long n_data, unsigned long index_trg, unsigned long index_aux);
   int WriteHWGate (short int peak_ad_value, short int position_sample, unsigned short start_sample, unsigned short alarm, unsigned long index_trg, unsigned long index_aux, int gate);
   int WriteEncoderValue(long encoder_value, unsigned long index_trg, unsigned long index_aux, int id_encoder);
   int WriteEncoderIndex(unsigned long encoder_index, unsigned long index_trg, unsigned long index_aux, int id_encoder);
   int WriteTrgCounter(unsigned long data, unsigned long index_trg, unsigned long index_aux);
   int WriteAcqCounter(unsigned long data, unsigned long index_trg, unsigned long index_aux);
   int WriteTimeStamp(unsigned long data, unsigned long index_trg, unsigned long index_aux);
   int WriteStatus(unsigned short data, unsigned long index_trg, unsigned long index_aux);
   int WriteFreeMemory(unsigned short data, unsigned long index_trg, unsigned long index_aux);
   int WriteUserTag(unsigned long data, unsigned long index_trg, unsigned long index_aux);
   int GetBufferScanData(void* data, unsigned long size_data, unsigned long* n_data);
   CPtr *GetPtrBufferBScanData (unsigned long index_aux, bool safe_access=true);
   int GetBufferBScanData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar);
   int GetBufferBScanLastData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_auxiliar);
   int GetBufferLastIndex(unsigned long* index_trigger, unsigned long* index_auxiliar);
   int GetBufferBScanTriggerData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, unsigned long start_ascan=0);

   int GetBufferAScanLastData (  void *data,
                                 unsigned long size_data,
                                 unsigned long *n_data,
                                 unsigned long *index_trigger,
                                 unsigned long *index_auxiliar);
   int GetBufferAScanData (   void *data,
                              unsigned long size_data,
                              unsigned long *n_data,
                              unsigned long index_trigger,
                              unsigned long index_auxiliar);

   int GetBufferHWGateLastData (void *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, unsigned short *alarm, unsigned long *index_trigger, unsigned long *index_auxiliar, int id_gate);

   int GetBufferHWGate_PeakADValue (   void *data,
                                       unsigned long size_data,
                                       unsigned long *n_data,
                                       int gate);
   int GetBufferHWGate_PositionSample (   short int *data,
                                          unsigned long size_data,
                                          unsigned long *n_data,
                                          int gate);
   int GetBufferHWGate_Alarm (   short int *data,
                                 unsigned long size_data,
                                 unsigned long *n_data,
                                 int gate);
   int GetBufferHWGate_StartSample(short int* data,
       unsigned long size_data,
       unsigned long* n_data,
       int gate);
   int GetPtrBufferHWGate (   TPtrBufferGate *ptr_sw_gate,
                              int gate,
                              unsigned long index_aux=0,
                              bool safe_access=true);
   int GetPtrBufferHWGate (void *ptr_peak_ad_value, short int *ptr_position, unsigned short *ptr_start_sample, unsigned short *ptr_alarm, unsigned long index_trg, unsigned long trigger_aux, int gate, bool safe_access=true);
   int GetPtrBufferHWGate (   vector<TPtrBufferGate> &ptr_hw_gate,
                              bool safe_access=true);
   int Release (void);
   void IndexAuxiliar(unsigned long data) {index_auxiliar_ = data;}
   void SelectAcquisitionData_AScan(bool data) { get_data_ = data; }
   bool SelectAcquisitionData_AScan(void) { return get_data_; }
   void SelectAcquisitionData_Lost (bool data) {get_data_lost = data;}
   bool SelectAcquisitionData_Lost (void) {return get_data_lost;}
   void SelectAcquisitionData_HWGate (bool data) {get_hw_gate_ = data;}
   bool SelectAcquisitionData_HWGate (void) {return get_hw_gate_;}
   void Clear (void);
   void DSP_Clear(void);
   int LoadAcquisition (C_FAT *fat, long index_aux);
   int LoadAcquisition (C_FAT *fat);
   uint64 GetBScanBufferCapacity (void);
   uint64 GetCScanHWGatePeakADValue_BufferCapacity (int id_gate);
   uint64 GetCScanHWGatePositionSample_BufferCapacity (int id_gate);
   uint64 GetCScanHWGateAlarm_BufferCapacity (int id_gate);

   int UpdateScanData(unsigned int* progress_auxiliar = NULL, unsigned int* progress_trigger = NULL, char* progress_status = NULL, int* signal_end = NULL);
   int UpdateScanData_SWGate(unsigned int* progress_auxiliar = NULL, unsigned int* progress_trigger = NULL, char* progress_status = NULL, int* signal_end = NULL);

   int Print_HWGate(FILE *f, int id_gate);

   int DSP_UpdateScanData(unsigned int* progress_auxiliar = NULL, unsigned int* progress_trigger = NULL, char* progress_status = NULL, int* signal_end = NULL);
   int DSP_UpdateScanData_SWGate(unsigned int* progress_auxiliar = NULL, unsigned int* progress_trigger = NULL, char* progress_status = NULL, int* signal_end = NULL);
   int DSP_UpdateConfig(void);
   int DSP_GetBuffer_ImageData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long index_trigger, unsigned long index_auxiliar);
   int DSP_GetBuffer_LastData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar);
   int DSP_GetBuffer_NextDataCounter(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar, int timeout_ms);
   int DSP_GetBuffer_ScanData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end = NULL, unsigned char* available_images=NULL);
   int DSP_GetBuffer_TriggerLineData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long index_trigger, unsigned long index_auxiliar, unsigned long* n_acquisitions_to_end=NULL, unsigned char* available_images=NULL);
   int DSP_GetBuffer_TriggerLineData_FSH_double(double* data,
      unsigned long size_data,
      unsigned long* n_data,
      unsigned long* n_acquisitions_to_end,
      unsigned char* available_images);
   int DSP_GetBuffer_TriggerLineData_FSH_int8(char* data,
      unsigned long size_data,
      unsigned long* n_data,
      unsigned long* n_acquisitions_to_end,
      unsigned char* available_images);
   int DSP_GetBuffer_TriggerLineData_dB_int8(char* data,
      unsigned long size_data,
      unsigned long* n_data,
      unsigned long* n_acquisitions_to_end,
      unsigned char* available_images);
   int SET_WaveletEnabled(int data);
   int GET_WaveletEnabled(void);
   int SET_LogarithmicRepresentation(int data);
   int GET_LogarithmicRepresentation(void);
   int SET_LogarithmicDynamicRange(float data);
   float GET_LogarithmicDynamicRange(void);
   int DSP_MemoryResize(void);
   int DSP_UpdateConfig_SWGate(int id_gate = -1);
   int DSP_CreateRangeImage_SWGate(int id_gate = -1);

   int DSP_GetBufferSWGate_PeakADValue(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate);
   int DSP_GetBufferSWGate_PositionSample(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate);
   int DSP_GetBufferSWGate_Alarm(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate);
   int DSP_GetBufferSWGate_StartSample(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate);
   int DSP_GetBufferSWGate_Alarm(unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access = true);
   int DSP_GetBufferSWGate(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access=true);
   int DSP_GetBufferSWGate_MultiplePeaks(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* alarm, int n_peaks, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access = true);
   int DSP_GetBufferSWGate(vector<TPtrBufferGate>& sw_gate, bool safe_access);
   int DSP_SetLinkedSWGate(int id_gate, int id_linked_gate);
   int DSP_GetLinkedSWGate(int id_gate, int *id_linked_gate);
   int DSP_SetEMAFilter(int enabled, float factor);
   int DSP_SetSMAFilter(int enabled, int kernel);
   int DSP_GetEMAFilter(int *enabled, float *factor);
   int DSP_GetSMAFilter(int *enabled, int *kernel);
   int GetBufferTriggerLineData(short int* data, unsigned long size_data, unsigned long* n_data = NULL, unsigned long* n_acquisitions_to_end = NULL, unsigned char* available_images = NULL);
   int GetBuffer_TimeStamp(unsigned long* data, unsigned long size_data, unsigned long* n_data);
   int GetBuffer_EncoderValue(long* data, unsigned long size_data, unsigned long* n_data, int id_encoder);
   long GetEncoderValue(unsigned long index_trg, unsigned long index_aux, int id_encoder);
   unsigned long GetEncoderIndex(unsigned long index_trg, unsigned long index_aux, int id_encoder);
   unsigned long GetAcqCounter(unsigned long index_trg, unsigned long index_aux);
   unsigned long GetTrgCounter(unsigned long index_trg, unsigned long index_aux);
   unsigned long GetTimeStamp(unsigned long index_trg, unsigned long index_aux);
   unsigned short GetTriggerError(unsigned long index_trg, unsigned long index_aux);
   unsigned short GetFreeMemory(unsigned long index_trg, unsigned long index_aux);
   unsigned long GetUserTag(unsigned long index_trg, unsigned long index_aux);
   long GetEncoderValueLast(unsigned long* index_trg, unsigned long* index_aux, int id_encoder);
   unsigned long GetEncoderIndexLast(unsigned long* index_trg, unsigned long* index_aux, int id_encoder);
   unsigned long GetAcqCounterLast(unsigned long* index_trg, unsigned long* index_aux);
   unsigned long GetTrgCounterLast(unsigned long* index_trg, unsigned long* index_aux);
   unsigned long GetTimeStampLast(unsigned long* index_trg, unsigned long* index_aux);
   unsigned short GetTriggerErrorLast(unsigned long* index_trg, unsigned long* index_aux);
   unsigned short GetFreeMemoryLast(unsigned long* index_trg, unsigned long* index_aux);
   unsigned long GetUserTagLast(unsigned long* index_trg, unsigned long* index_aux);
   unsigned char GetDataLostLast(unsigned long* index_trg, unsigned long* index_aux);
   unsigned char GetDataLost(unsigned long index_trg, unsigned long index_aux);

   bool HilbertEnabled(void) { return dsp_buffer_ != NULL ? dsp_buffer_->WAVELET_HilbertEnabled() : false; }
   void HilbertEnabled(bool data) { if (dsp_buffer_ != NULL) dsp_buffer_->WAVELET_HilbertEnabled(data); };
   void SetAScanAlignmentEnabled(bool data) { if (dsp_buffer_ != NULL) dsp_buffer_->SetAScanAlignmentEnabled(data); }
   void SetAScanAlignmentThreshold(int data) { if (dsp_buffer_ != NULL) dsp_buffer_->SetAScanAlignmentThreshold(data); }
   void SetAScanAlignmentStart(int data) { if (dsp_buffer_ != NULL) dsp_buffer_->SetAScanAlignmentStart(data); }
   void SetAScanAlignmentEnd(int data) { if (dsp_buffer_ != NULL) dsp_buffer_->SetAScanAlignmentEnd(data); }

   CPtr* GetPtrBuffer_ScanData(bool safe_access);
   CPtr* GetPtrBuffer_DSP_ScanData(bool safe_access);
   CPtr* GetPtrBuffer_SWGate_PeakADValue(int id_gate, bool safe_access);
   CPtr* GetPtrBuffer_SWGate_PositionSample(int id_gate, bool safe_access);
   CPtr* GetPtrBuffer_SWGate_Alarm(int id_gate, bool safe_access);
   CPtr* GetPtrBuffer_SWGate_StartSample(int id_gate, bool safe_access);
   CPtr* GetPtrBuffer_HWGate_PeakADValue(int gate, bool safe_access);
   CPtr* GetPtrBuffer_HWGate_PositionSample(int gate, bool safe_access);
   CPtr* GetPtrBuffer_HWGate_Alarm(int gate, bool safe_access);
   CPtr* GetPtrBuffer_HWGate_StartSample(int gate, bool safe_access);
   CPtr* GetPtrBuffer_TimeStamp(bool safe_access);
   CPtr* GetPtrBuffer_TriggerError(bool safe_access);
   CPtr* GetPtrBuffer_AcqCounter(bool safe_access);
   CPtr* GetPtrBuffer_TrgCounter(bool safe_access);
   CPtr* GetPtrBuffer_EncoderValue(int id_encoder, bool safe_access);
   CPtr* GetPtrBuffer_EncoderIndex(int id_encoder, bool safe_access);
   CPtr* GetPtrBuffer_MemoryFree(bool safe_access);
   CPtr* GetPtrBuffer_UserTag(bool safe_access);
   CPtr* GetPtrBuffer_DataLost(bool safe_access);  
};

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

extern bool gb_buffer_hwut_lock;

// _____________________________________________________________________________
// ------ 'gb_buffer_scan_hwut' Access Functions
// =============================================================================

int BufHWUT_UpdateConfig(void);
int BufHWUT_MemoryFree(void);
int BufHWUT_UpdateMemoryResize(void);
void BufHWUT_Clear (void);
void BufHWUT_DSP_Clear(void);
int BufHWUT_LoadAcquisition (C_FAT *fat);
unsigned long BufHWUT_Print (FILE *f);
int BufHWUT_ChannelsResize(int n_ch=-1);
int BufHWUT_ResizeMemory_HWGate(int gate, int ch);
int BufHWUT_SelectAcquisitionData_HWGate(bool data);
void ResetGlobalVariables_c_buffer_scan_hw_ut (void);

#endif


