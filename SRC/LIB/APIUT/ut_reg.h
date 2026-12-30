#ifndef ut_regH
#define ut_regH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <vcl.h>
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"
#include "c_buffer_hw.h"
#include "c_buffer_acq.h"
#include "c_buffer_frame.h"
//#include "c_buffer_scan_hw_global.h"
#include "c_buffer_scan_hw_ut.h"
#include "Thread_scan.h"
#include "Thread_acq.h"
#include "c_virtual_channel.h"
#include "t_vch_data.h"
#include "ut_error_code.h"
#include "c_xml_config.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define UT_THREAD_STATUS_FILE "ThreadStatus.TXT"

#define ACQ_PulseEcho      0
#define ACQ_Transmission   1
#define ACQ_PitchCatch     2

#define UT_DEF_Rectified   0
#define UT_DEF_AcqMode     0
#define UT_DEF_Gain        20.
#define UT_DEF_NSamples    1000

#define UT_MIN_PRF	1		// Hz
#define UT_MAX_PRF	20000	// Hz

#define UT_MAX_SAMPLES_VID_AVR_EMI     16384
#define UT_MAX_SAMPLES_SF_UP_25_MHZ    21846
#define UT_MAX_SAMPLES_SF_DOWN_25_MHZ  65496

#define UT_MIN_LF_FrequencyProbe    0.050 // MHz
#define UT_MAX_LF_FrequencyProbe    2 // MHz
#define UT_MIN_STD_FrequencyProbe   1 // MHz
#define UT_MAX_STD_FrequencyProbe   20 // MHz

#define UT_MAX_SAMPLES_CODE_LIMIT_VID  1
#define UT_MAX_SAMPLES_CODE_LIMIT_AVR  2
#define UT_MAX_SAMPLES_CODE_LIMIT_EMI  3
#define UT_MAX_SAMPLES_CODE_LIMIT_SF   4

#define UT_MIN_VELOCITY		      200.	// m/s
#define UT_MAX_VELOCITY		      10000.	// m/s
#define UT_DEF_Velocity          5900.
#define UT_DEF_VelocityType      0 // LW
#define UT_DEF_Material          "None"

#define UT_MIN_TRANSDUCER_FREQ	0.02
#define UT_MAX_TRANSDUCER_FREQ	20.
#define UT_DEF_TRANSDUCER_FREQ	5.

#define UT_MIN_TRANSDUCER_ANGLE	0.
#define UT_MAX_TRANSDUCER_ANGLE	90.

#define UT_MIN_DELAY_PROBE	0.
#define UT_MAX_DELAY_PROBE	100.

#define UT_MIN_HIGH_VOLTAGE	20
#define UT_MAX_HIGH_VOLTAGE	400

#define UT_MAX_rgPCS 500.
#define UT_MIN_rgPCS 1.

#define UT_MAX_rgThickness 500.
#define UT_MIN_rgThickness 1.
#define UT_DEF_Thickness   30.

#define UT_MIN_DynamicRange   -96

#define DEFAULT_SW_SCAN_LINES_TRG 100

#define SIZE_BUFFER_UDP		2*1024*1024 //20*1024*8
#define SIZE_BUFFER_SWAP	2*1024*1024//100*1024

#define ACQ_MODE_RF             0
#define ACQ_MODE_VIDEO          1
#define ACQ_MODE_FWR            2
#define ACQ_MODE_HWR_POSITIVE   3
#define ACQ_MODE_HWR_NEGATIVE   4
#define ACQ_MODE_SW_HILBERT     5

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

//------------------------------------------------------------------------------
//Estructura de almacenamiento de los datos multicanal adquiridos
//------------------------------------------------------------------------------

// _____________________________________________________________________________
// ------ CVirtualChannel class
// _____________________________________________________________________________
// =============================================================================
class CVirtualChannel //: public CVCH_TGC
{
private:

public:
   T_VCH_ConfigData cfg_;
   
   float sw_gain;
   int material_velocity_type; // (0) Long. - (1) Transv.
   AnsiString material;

   float pcs;
   float thickness;
   float acq_distance;
   float acq_time;
   float reject;

   // FIR Filter
   float fir_low_frequency;
   float fir_high_frequency;
   int fir_enable;
   int fir_update;

   // SW FIR Filter
   float sw_fir_low_frequency;
   float sw_fir_high_frequency;
   int sw_fir_enable;
   int sw_fir_update;

   vector<float> samples_time;
   vector<float> samples_distance;
   bool flg_update_hw;

   CAcqData* acq_data;
   CBufferScanHWUT* buffer_hwut_;
   CBufferFrame* buffer_frame_;

   // Configuraciónes automáticas con le frecuencia del transductor
   int auto_pulse_width;
   int auto_rf_filter;
   int auto_sampling_frequency;

   float probe_frequency;
   float probe_angle;
   float delay_probe;

   CVirtualChannel(int ch, AnsiString name = "Default");

   ~CVirtualChannel();

   void OffsetLine(int data);
   int OffsetLine(void);

   // ----- C_VCH_UTILS.CPP
   
   float SampleTime(void);
   float SampleDistance(void);
   float DistanceToTime(float data);
   float TimeToDistance(float data);
   int DistanceToSamples_AScan(float data);
   int TimeToSamples_AScan(float data);
   float SamplesToTime_AScan(int data);
   float SamplesToDistance_AScan(int data);
   int DistanceToSamples_HWGate(float data);
   int TimeToSamples_HWGate(float data);
   float SamplesToTime_HWGate(int data);
   float SamplesToDistance_HWGate(int data);
   short int PeakPositionToSample(short int data);
   float SamplesToDistance(int data);
   int ValueToADData(float data);
   float ADDataToValue(int data);
   int LogDynamicRangeToADData_HWGate(float data, int* ad_data);
   int LogDynamicRangeToPercentage(float data, float* percent_data);
   int RangeMaxHWSignalAmplitude(void);
   int RangeMinHWSignalAmplitude(void);
   int RangeMinSignalAmplitude_HWGate(void);
   int RangeMaxSignalAmplitude_HWGate(void);
   float RangeMinSignalAmplitude_FSH(void);
   float RangeMaxSignalAmplitude_FSH(void);
   int RangeMinSignalAmplitude_AScan(void);
   int RangeMaxSignalAmplitude_AScan(void);
   int RangeSignalAmplitude_AScan(void);
   int RangeSignalAmplitude_HWGate(void);
   int UPDATE_SamplesIncrement(void);

   // ----- C_VCH_UTILS.CPP

   int CONFIG_Copy(CVirtualChannel* vch, bool copy_connctors);

   void PrintFileConfig(FILE* f);

   void DSP_UpdateScanDataEnabled(bool data) { cfg_.update_dsp_scan_data = data; }

   int LoadXMLConfigData(TXML_VirtualChannel* xml_vch, int id_vch);

   int GetXMLConfigData(TXML_VirtualChannel* xml_vch);

   int DecoFileVersion(AnsiString version_file, unsigned short* field_1, unsigned short* field_2, unsigned short* field_3, unsigned short* field_4);

   void TGCPrintFileConfig(FILE* f);
   #if defined(_MSC_VER)
      int TGC_LoadConfigData (fstream &f);
      int TGC_SaveConfigData_v0 (TFileStream ^f, int64 file_position);
      int TGC_SaveConfigData(fstream &f, int64 file_position);
   #else
      int TGC_LoadConfigData (TFileStream *f);
      int TGC_SaveConfigData (TFileStream *f, int64 file_position);
   #endif
   int GET_TGCInterpolatedPointsDistance(float* distance, float* gain, int mem_size);
   int GET_TGCInterpolatedPointsTime(float* time, float* gain, int mem_size);
   int GetTGCEnabled(void) { return cfg_.tgc_enabled; }
   int GetSwTGCEnabled(void);
   int GetHwTGCEnabled(void);
   int GetTGCType(void);
   int DeleteTGCPoint(int point);
   int AddTGCPoint(int point);
   int AddTGCPointTime(float time, float gain);
   int AddTGCPointDistance(float distance, float gain);
   int LoadTGCSlopeDistance(float start_point_distance, float start_gain, float end_gain, float width_distance, float slope);
   int SetTGCSlopeDistance(float distance, float start_gain, float end_gain, float width, float slope);
   int LoadTGCTime(float* time, float* gain, unsigned short n_points);
   int SetTGCTime(float* time, float* gain, unsigned short n_points);
   int LoadTGCOffsetGain(float data);
   int SetTGCOffsetGain(float data);
   int LoadTGCExtended(bool extended_start, bool extended_end);
   int LoadTGCSlopeExtendedStartGain(int data);
   int LoadTGCSlopeExtendedEndGain(int data);
   int SetTGCExtended(bool extended_start, bool extended_end);
   int SetTGCSlopeExtendedStartGain(int data);
   int SetTGCSlopeExtendedEndGain(int data);
   int LoadTGCPointDistance(float distance, float gain, int point);
   //int SetTGCPointDistance(float distance, float gain, int point);
   int LoadTGCPointTime(float time, float gain, int point);
   int SetTGCPointTime(float time, float gain, int point);
   int LoadTGCDistance(float* distance, float* gain, unsigned short n_points);
   int SetTGCDistance(float* distance, float* gain, unsigned short n_points);
   int ResetTGC(void);
   int LoadTGCEnabled(int data);
   int SetTGCEnabled(int data);
   int LoadTGCType(int data);
   int GetTGCPoint(float* time, float* gain, int point);
   float GetTGCPointGain(int point);
   float GetTGCPointTime(int point);
   float GetTGCPointDistance(int point);
   float* GetPtrTGCdBGain(int* n_points);
   float* GetPtrHwTGC_StepsTime(int* n_points);
   float* GetPtrTGCTime(int* n_points);
   float* GetPtrPointsTGCTime(int* n_points);
   float* GetPtrSlopeTGCTime(int* n_points);
   float* GetPtrTGCdBGainInterpolated(int* n_points);
   float* GetPtrTGCLinearGainInterpolated(int* n_points);
   int GetTGCLinearGainInterpolated(vector<float>& tgc, float* hw_offset_lin_gain, int* tgc_start_sample);
   float* GetTGCPtrTimeInterpolated(int* n_points);
   int SetTGCLinkedEchoStartDistance(float data);
   float GetTGCLinkedEchoStartDistance(void);
   int SetTGCLinkedEchoStartEnable(int enabled, int eco_start_gate);
   int GetTGCLinkedEchoStartEnabled(void);
   int GetTGCLinkedEchoStartGate(void);
   int GetPointsTGCSize(void);
   int GetSlopeTGCSize(void);
   int GetTGC(float* time, float* gain, int length);
   int GetPointsTGCGain(float* gain, int mem_size);
   int GetSlopeTGCGain(float* gain, int mem_size);
   int GetPointsTGCTime(float* time, int mem_size);
   int GetSlopeTGCTime(float* time, int mem_size);
   int GetPointsTGCDistance(float* distance, int mem_size);
   int GetSlopeTGCDistance(float* distance, int mem_size);
   bool GetTGCExtendedStartPoint(void);
   int GetTGCSlopeExtendedStartGain(void);
   int GetTGCSlopeExtendedEndGain(void);
   bool GetTGCExtendedEndPoint(void);
   float GetTGCOffsetGain(void);
   int SetTGCEntryPoint(float* entry_point_tof, int n_lines);
   int GetTGCStartPointDistance(float* distance, float* gain);
   int GetPointsTGCStartPointDistance(float* distance, float* gain);
   int GetSlopeTGCStartPointDistance(float* distance, float* gain);
   float GetTGCWidthDistance(void);
   float GetTGCSlopeEndGain(void);
   float GetTGCSlope(void);
   int GetTGCConfigType(void);
   int SET_TGC_ConfigType(int data);
   int SetTGCAcqTime(float acq_start_time, float acq_end_time, unsigned short n_samples);

   int GET_TGCInterpolatedPointsNumber(void);
   int GET_TGCPtoCfgPointsTime(float* time, float* gain, int mem_size);
   int GET_TGCPtoCfgPointsDistance(float* distance, float* gain, int mem_size);
   int GET_TGCPointsTime(float* time, float* gain, int length);
   int GET_TGCPointsDistance(float* distance, float* gain, int length);
   int GET_TGC_PTOS_PointsNumber(void);

   int BUFFER_UpdateConfig(void);
   int BUFFER_UpdateConfig_SWGate(int id_gate = -1);
   int BUFFER_CreateRangeImage_SWGate(int id_gate);

   void BUFFER_SetLeftShift(bool data);
   void BUFFER_SelectAcquisitionData_HWGate(bool data);
   int BUFFER_MemoryResize_HWGate(int data);
   int BUFFER_MemoryResize(void);
   int BUFFER_MemoryFree(void);
   int BUFFER_UpdateMemoryResize(void);
   void BUFFER_Clear(void);
   void BUFFER_DSP_Clear(void);
   unsigned long BUFFER_Print(FILE* f);
   int BUFFER_LoadAcquisition(C_FAT* fat);
   int BUFFER_GetBuffer_SWGate_Alarm(unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access=true);
   int BUFFER_GetBuffer_SWGate(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access=true);
   int BUFFER_GetBuffer_SWGate_MultiplePeaks(short int *peak_ad_value, short int *position, unsigned short* start_sample, unsigned short* alarm, int n_peaks, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access = true);
   int BUFFER_SetLinkedSWGate(int id_gate, int id_linked_gate);
   int BUFFER_GetLinkedSWGate(int id_gate, int* id_linked_gate);
   int BUFFER_SetEMAFilter(int enabled, float factor);
   int BUFFER_SetSMAFilter(int enabled, int kernel);
   int BUFFER_GetEMAFilter(int* enabled, float* factor);
   int BUFFER_GetSMAFilter(int* enabled, int* kernel);

   int SET_LogarithmicRepresentation(int data);

   int SET_WaveletEnabled(int data);
   
   int GET_SWGateStartSamples(int gate);
   float GET_HWGateWidthDistance(int gate);
   float GET_HWGateWidthTime(int gate);
   int GET_SWGateWidthSamples(int gate);
   int GET_SWGateThresholdAD(int gate);
   
   int GET_AcqMode(void);
   int GET_LogarithmicRepresentation(void);
   int GET_LogDynamicRange(float* data);

   int SET_SWGateStartDistance(int gate, float data);
   int SET_SWGateStartTime(int gate, float data);
   int SET_SWGateStartSamples(int gate, int data);
   int SET_SWGateWidthDistance(int gate, float data);
   int SET_SWGateWidthTime(int gate, float data);
   int SET_SWGateWidthSamples(int gate, int data);
   int SET_SWGateThresholdValue(int gate, float data);
   int SET_SWGateThresholdAD(int gate, int data);
   int SWGateRangeListDistanceAdd(float start, float end, float startTrg, float endTrg, float startAux, float endAux, int id_gate);
   int SWGateRangeListClear(int id_gate);
   int SWGateRangeListCreateImage(int id_gate);
   int SWGateRangeListEnabled(bool data, int id_gate);

   int SET_HWGateStartDistance(int gate, float data);
   int LOAD_HWGateStartDistance(int gate, float data);
   int LOAD_HWGateStartTime(int gate, float data);
   int LOAD_HWGateStartSamples(int gate, int data);
   int SET_HWGateStartTime(int gate, float data);
   int SET_HWGateStartSamples(int gate, int data);
   int SET_HWGateWidthDistance(int gate, float data);
   int LOAD_HWGateWidthDistance(int gate, float data);
   int LOAD_HWGateWidthTime(int gate, float data);
   int LOAD_HWGateWidthSamples(int gate, int data);
   int SET_HWGateWidthTime(int gate, float data);
   int SET_HWGateWidthSamples(int gate, int data);
   int SET_HWGateThresholdValue(int gate, float data);
   int SET_HWGateThresholdAD(int gate, int data);

   int LOAD_AcqDistance(float data);
   int LOAD_AcqTime(float data);
   int UPDATE_AcqDistance(void);

   int LoadFileAcquisitionData_v0(TFileStream^ f, int n_trg_lines, int n_aux_lines, int n_sw_gates, int n_hw_gates, int n_encoders);
   int SaveFileAcquisition_v0(TFileStream^ f);
   int SaveFileAcquisition(fstream &f);
   int SaveFileConfig_v0(TFileStream^ f);
   int SaveFileConfig(fstream &f);
   int SaveTxtFileAcquisition(char* file);

   bool HilbertEnabled(void);
   void HilbertEnabled(bool data);
   bool HilbertSoftware(void) { return cfg_.sw_hilbert; }
   void HilbertSoftware(bool data) { cfg_.sw_hilbert = data; cfg_.hw_hilbert = false; };
   bool HilbertHardware(void) { return cfg_.hw_hilbert; }
   void HilbertHardware(bool data) { cfg_.hw_hilbert = data; cfg_.sw_hilbert = false; };

   void SetAScanAlignmentEnabled(bool data);
   void SetAScanAlignmentThreshold(float data);
   void SetAScanAlignmentStartDistance(float data);
   void SetAScanAlignmentStartTime(float data);
   void SetAScanAlignmentEndDistance(float data);
   void SetAScanAlignmentEndTime(float data);

   bool GetAScanAlignmentEnabled(void) { return cfg_.ascan_alignment_enabled; }
   float GetAScanAlignmentThreshold(void) { return cfg_.ascan_alignment_threshold; }   
   float GetAScanAlignmentStartDistance(void) { return cfg_.ascan_alignment_start_distance; }
   float GetAScanAlignmentStartTime(void) { return cfg_.ascan_alignment_start_time; }
   int GetAScanAlignmentStartSamples(void) { return TimeToSamples_AScan(cfg_.ascan_alignment_start_time); }
   float GetAScanAlignmentEndDistance(void) { return cfg_.ascan_alignment_end_distance; }
   float GetAScanAlignmentEndTime(void) { return cfg_.ascan_alignment_end_time; }
   int GetAScanAlignmentEndSamples(void) { return TimeToSamples_AScan(cfg_.ascan_alignment_end_time); }


   void DSP_Disabled(void);
};

extern bool gb_memory_data_cube;
extern bool gb_max_ad_value_enabled;
extern int gb_fs_enabled;
extern vector<CVirtualChannel *> gb_virtual_channel;

extern int gb_fft_enabled;
extern int gb_encoder_trigger;
extern int gb_encoder_auxiliar;
extern int gb_encoder_index_auxiliar;
extern int gb_encoder_auxiliar_type;
extern int gb_auxiliar_scan_enabled;

extern float gb_scan_trigger_resolution;
extern float gb_scan_trigger_length;
extern float gb_scan_auxiliar_resolution;
extern float gb_scan_auxiliar_length;

extern bool gb_scan_planing_start_left;
extern bool gb_scan_planing_start_up;

extern bool gb_thread_server_log_enabled;

extern vector<int> gb_encoder_sign;
extern vector<int> gb_encoder_steps_mm;
extern vector<int> gb_encoder_index_steps_rev;
extern vector<float> gb_encoder_index_scan_resolution;
extern vector<float> gb_encoder_index_scan_length;
extern vector<int> gb_encoder_index_scan_resolution_steps;
extern vector<float> gb_encoder_scan_resolution;
extern vector<float> gb_encoder_scan_length;
extern vector<int> gb_encoder_scan_resolution_steps;
extern int gb_scan_time;
extern int gb_scan_lines_view;
extern int gb_trigger_source;
extern int gb_trigger_source_user;
extern int gb_selected_virtual_channel;
extern int gb_save_acq_data;
extern int gb_save_acq_data_time;
extern CTimeout *gb_save_acq_timer;
extern FILE *gb_save_acq_peak_file_handle;
extern FILE *gb_save_acq_position_file_handle;
extern FILE *gb_save_acq_ascan_file_handle;
extern FILE *gb_save_acq_clock_file_handle;
extern bool gb_log_acq_encoder;
extern bool gb_log_acq_hw_gate_peak;
//extern char gb_save_acq_data_file[255];
extern int gb_hw_opened;
extern int gb_acquiring_;
extern int gb_auto_sampling_frequency;
extern int gb_auto_pulse_width;
extern int gb_auto_rf_filter;

extern int gb_image_filter;
extern bool gb_paused;

int UT_PRG (int check_update=1);
void ResetFlagGetBuffer (void);
int UT_DeleteSys(void);
int GetSamplesIncrement (int ch);
bool UT_UpdateScanFlag(void);
int UT_MemoryResize(void);
void UT_AcquisitionScanLocked(int data);
bool UT_AcquisitionScanIsLocked(void);

int UT_BufferScanDataEnabled (void);
int UT_ClearMemory(void);

int UT_StopAcquisitionProcess(void);
int UT_AcquisitionProcessLocked(bool data);
int UT_AcquisitionProcessIsLocked(void);
int UT_PrintFileAcqEncoder(char *file);
void UT_AcquireLocked(bool data);
bool UT_ScanThreadRunning(void);
int UT_StartAcquisition(int auxiliary_start_index = 0);

extern CBufferHW *gb_buffer_hw;
extern CBufferAcq *gb_buffer_acq;

extern int gb_ad_bits;
extern int gb_max_signed_signal;
extern int gb_min_signed_signal;
extern int gb_max_unsigned_signal;
extern int gb_min_unsigned_signal;
extern int gb_fir_print_file;
extern int gb_statistics;
extern int gb_flg_sw_run_waiting_;
extern int gb_timeout_sw_run_wait;

#endif
