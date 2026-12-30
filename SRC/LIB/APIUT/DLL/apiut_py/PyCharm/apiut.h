#ifndef apiutH
#define apiutH

// _____________________________________________________________________________
// ------ C O N S T A N T S   D E F I N I T I O N
// =============================================================================

#ifdef _WIN32
#ifdef _DLLCode
#define _TYPE __declspec (dllexport)
#else
#define _TYPE __declspec (dllimport)
#endif
#endif

// _____________________________________________________________________________
// ------ F U N C T I O N S   P R O T O T Y P E S
// =============================================================================

#ifdef __cplusplus
extern "C"
{
#endif

// _____________________________________________________________________________
// ------ System Functions
// =============================================================================

int  _TYPE UT_OpenSys (char *ip_address, int tcp_port, int udp_port);
int  _TYPE UT_CloseSys (void);
int  _TYPE UT_SetNoHardware (int data);
int  _TYPE UT_GetNoHardware (void);

int  _TYPE UT_InfoLibraryVersion (char *data, int mem_size);
int  _TYPE UT_InfoAPIMathVersion (char *data, int mem_size);
int  _TYPE UT_InfoMathLibraryVersion (char *data, int mem_size);
int  _TYPE UT_GetDSC_HWVersion (int *branch, int *major, int *minor);
int  _TYPE UT_GetDSC_SWVersion (int *branch, int *major, int *minor);

int  _TYPE UT_LoadFileConfig (char *file);
int  _TYPE UT_SaveFileConfig (char *file);
int  _TYPE UT_PrintFileConfig(char *file);
int  _TYPE UT_PrintFileHWConfig(char *file);

int  _TYPE UT_SaveACQFileAcquisition (char *file);
int  _TYPE UT_LoadACQFileAcquisition (char *file);

int _TYPE UT_SaveFileAcquisition(char* file);
int _TYPE UT_LoadFileAcquisition(char* file);

int _TYPE UT_SetFileLogPath(char* data);
void _TYPE UT_SetFileLogEnabled(int data);

int _TYPE UT_SetNetConfig(char* ip_address, int tcp_port, int udp_port);
int _TYPE UT_GetNetConfig(char* ip_address, int* tcp_port, int* udp_port);

int _TYPE UT_SetServerLogEnabled(int data);
int _TYPE UT_GetServerLogEnabled(void);

// ------ private

int  _TYPE UT_SetSignalTest(int data);
int  _TYPE UT_GetSignalTest(void);

int   _TYPE UT_InfoBandwidthSystem(void);
void  _TYPE UT_ResetBandwidthSystem(void); 
void  _TYPE UT_SetLowFrequencySystem(void);
void  _TYPE UT_SetStandardFrequencySystem(void);

int  _TYPE UT_InfoUTChannelName (char *data, int size_mem, int ch);
int  _TYPE UT_InfoUTChannelIsEmitter (int ch);
int  _TYPE UT_InfoUTChannelIsReceiver (int ch);
int  _TYPE UT_InfoUTConnectorsNumber (void);

int  _TYPE UT_GetError (int error_code, char *str);
void _TYPE UT_SetFileScanDataEnabled(int data);
int  _TYPE UT_GetFileScanDataEnabled(void);
int  _TYPE UT_GetFileLogEnabled(void);
int _TYPE UT_LoadXMLFileConfig (char *file);
int _TYPE UT_SaveXMLFileConfig (char *file);
int _TYPE UT_SaveXMLFileHWConfig (char *file);

int  _TYPE UT_PrintFileHWConfigALOG(char *file);

int _TYPE UT_SetDefaultConfig_LOG2Ch(void);

int _TYPE UT_UpdateScanData(int id_vch);
int _TYPE UT_UpdateScanData_SWGate(int id_vch);
int _TYPE UT_UpdateScanData_Progress(char* str, int* progress_auxiliar, int* progress_trigger);

int  _TYPE UT_FileAcquisition_Progress (char* str, int *progress);

unsigned long _TYPE UT_GetMemory_BufferDifraScope(void);
unsigned long _TYPE UT_GetMemoryUsed_BufferDifraScope(void);
unsigned long _TYPE UT_GetMemoryUsed_BufferAcquisitions(void);
unsigned long _TYPE UT_GetMemoryUsed_BufferAcquisitionsNumber(void);
unsigned long _TYPE UT_GetMemoryUsed_BufferFrames(int id_vch);
unsigned long _TYPE UT_GetMemoryUsed_BufferFramesNumber(int id_vch);
unsigned long _TYPE UT_GetMemory_AcquisitionDataChannel(void);

// _____________________________________________________________________________
// ------ Acqusition Data Functions
// =============================================================================

// ------ Control Acquisition Functions ----------------------------------------

int _TYPE UT_SetAScanDataFormat(int data);
int _TYPE UT_GetAScanDataFormat(void);
int _TYPE UT_SetHWGateDataFormat(int data);
int _TYPE UT_GetHWGateDataFormat(void);
void _TYPE UT_MemoryClear(void);
void _TYPE UT_BufferClear(void);
int _TYPE UT_Acquiring (void);
int _TYPE UT_Stop(void);
int _TYPE UT_Start(void);
int _TYPE UT_Pause(void);
int _TYPE UT_Continue(void);

// ------ Automatic Acquire Acquisition Functions -------------------------

int _TYPE UT_ACQ_StartPRF(void);
int _TYPE UT_ACQ_StartExternalTrigger(void);
int _TYPE UT_ACQ_StartEncoder(int id_encoder);

unsigned long _TYPE UT_ACQ_GetBufferAcquisitionNumber(void);
void _TYPE UT_ACQ_ClearMemory(void);
int _TYPE UT_ACQ_GetBuffer_1 (short int* data, unsigned long size_data, unsigned long* counter, unsigned long* time_stamp, unsigned short* status, int timeout_ms, int id_vch);
int _TYPE UT_ACQ_GetBuffer_2 (short int* data, unsigned long size_data, unsigned long* counter, unsigned long* time_stamp, short int* hw_gate_peak, short int* hw_gate_peak_pos, short int* hw_gate_alarm, short int* sw_gate_peak, short int* sw_gate_peak_pos, short int* sw_gate_alarm, unsigned short* status, int timeout_ms, int id_vch);
int _TYPE UT_ACQ_GetBuffer_3(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned short* status, int n_max_acq, int timeout_ms, int id_vch);
int _TYPE UT_ACQ_GetBuffer_4(short int* data, unsigned long* counter, unsigned long* time_stamp, short int* hw_gate_peak, short int* hw_gate_peak_pos, short int* hw_gate_alarm, short int* sw_gate_peak, short int* sw_gate_peak_pos, short int* sw_gate_alarm, unsigned short* status, int n_max_acq, int timeout_ms, int id_vch);
int _TYPE UT_ACQ_GetBuffer_5(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned long* encoder_index_1, unsigned long* encoder_index_2, unsigned short* status, int n_max_acq, int timeout_ms, int id_vch);
int _TYPE UT_ACQ_GetBuffer_6(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned long* encoder_index_1, unsigned long* encoder_index_2, short int* hw_gate_peak, short int* hw_gate_peak_pos, short int* hw_gate_alarm, short int* sw_gate_peak, short int* sw_gate_peak_pos, short int* sw_gate_alarm, unsigned short* status, int n_max_acq, int timeout_ms, int id_vch);

// ------ Automatic Scan Acquisition Functions -------------------------

int  _TYPE UT_StartEncoderScan (int id_encoder);
int  _TYPE UT_StartExternalTriggerScan (void);
int  _TYPE UT_StartPRFScan (void);
int  _TYPE UT_StartSwPRFScan (int freq_hz);
int  _TYPE UT_SetExternalTriggerMask(int data);
int  _TYPE UT_GetExternalTriggerMask(void);

int _TYPE UT_GetBufferAScanData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar, int id_vch);
int _TYPE UT_GetBufferAScanData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar, int id_vch);
int _TYPE UT_GetBufferAScanLastData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar, int id_vch);
int _TYPE UT_GetBufferAScanLastData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_trigger, unsigned long *index_auxiliar, int id_vch);

unsigned long _TYPE UT_GetBScanDataNumber (int id_vch);
int _TYPE UT_GetBufferBScanData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch);
int _TYPE UT_GetBufferBScanData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch);

unsigned long _TYPE UT_GetCScanHWGatePeakADValue_DataNumber (int id_gate, int id_vch);
int _TYPE UT_GetBufferCScanHWGate_PeakADValue (short int *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch);
int _TYPE UT_GetBufferCScanHWGate_PeakADValue_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch); // caetano

unsigned long _TYPE UT_GetCScanHWGatePositionSample_DataNumber (int id_gate, int id_vch);
int _TYPE UT_GetBufferCScanHWGate_PositionSample (short int *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch);

unsigned long _TYPE UT_GetCScanHWGateAlarm_DataNumber (int id_gate, int id_vch);
int _TYPE UT_GetBufferCScanHWGate_Alarm (short int *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch);

unsigned long _TYPE UT_GetCScanSWGatePeakADValue_DataNumber (int id_gate, int id_vch);
int _TYPE UT_GetBufferCScanSWGate_PeakADValue (short int *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch);

unsigned long _TYPE UT_GetCScanSWGatePositionSample_DataNumber (int id_gate, int id_vch);
int _TYPE UT_GetBufferCScanSWGate_PositionSample (short int *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch);

unsigned long _TYPE UT_GetCScanSWGateAlarm_DataNumber (int id_gate, int id_vch);
int _TYPE UT_GetBufferCScanSWGate_Alarm (short int *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch);

int _TYPE UT_GetBufferHWGate (short int *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short *alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);
int _TYPE UT_GetBufferHWGate_int8 (__int8 *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short *alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);
int _TYPE UT_GetBufferSWGate (short int *peak_ad_value, short int * position_sample, unsigned short *start_sample, unsigned short* end_sample, float* peak_value, float* position_time, float* position_distance, unsigned short *alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);
int _TYPE UT_GetBufferSWGate_MultiplePeaks(short int* peak_ad_value, short int* position_sample, unsigned short* start_sample, float* peak_value, float* position_time, float* position_distance, unsigned short* alarm, int n_peaks, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);
int _TYPE UT_GetBufferSWGate_Alarm(unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);

int _TYPE UT_GetBufferHWGateLastData (short int *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short *alarm, unsigned long *index_trigger, unsigned long *index_auxiliar, int id_gate, int id_vch);
int _TYPE UT_GetBufferHWGateLastData_int8 (__int8 *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short *alarm, unsigned long *index_trigger, unsigned long *index_auxiliar, int id_gate, int id_vch);

int _TYPE UT_GetBufferScanData(short int* data, unsigned long size_data, unsigned long* n_data, int id_vch);

long _TYPE UT_GetBufferEncoderValueLast(unsigned long* index_trg, unsigned long* index_aux, int id_encoder, int id_vch);
long _TYPE UT_GetBufferEncoderValue(unsigned long index_trg, unsigned long index_aux, int id_encoder, int id_vch);
unsigned long _TYPE UT_GetBufferEncoderIndexLast(unsigned long* index_trg, unsigned long* index_aux, int id_encoder, int id_vch);
unsigned long _TYPE UT_GetBufferEncoderIndex(unsigned long index_trg, unsigned long index_aux, int id_encoder, int id_vch);
unsigned long _TYPE UT_GetBufferTimeStampLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
unsigned long _TYPE UT_GetBufferTimeStamp(unsigned long index_trg, unsigned long index_aux, int id_vch); 
unsigned long _TYPE UT_GetBufferAcqCounterLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
unsigned long _TYPE UT_GetBufferAcqCounter(unsigned long index_trg, unsigned long index_aux, int id_vch);
unsigned long _TYPE UT_GetBufferTrgCounterLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
unsigned long _TYPE UT_GetBufferTrgCounter(unsigned long index_trg, unsigned long index_aux, int id_vch); 
unsigned short _TYPE UT_GetBufferHWFreeMemoryLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
unsigned short _TYPE UT_GetBufferHWFreeMemory(unsigned long index_trg, unsigned long index_aux, int id_vch);
unsigned long _TYPE UT_GetBufferUserTagLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
unsigned long _TYPE UT_GetBufferUserTag(unsigned long index_trg, unsigned long index_aux, int id_vch);
unsigned short _TYPE UT_GetBufferTriggerErrorLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
unsigned short _TYPE UT_GetBufferTriggerError(unsigned long index_trg, unsigned long index_aux, int id_vch);
unsigned char _TYPE UT_GetBufferDataLostLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
unsigned char _TYPE UT_GetBufferDataLost(unsigned long index_trg, unsigned long index_aux, int id_vch);
unsigned long _TYPE UT_GetTriggerErrorPRFCounter(void);
unsigned long _TYPE UT_GetTriggerErrorNoArmedCounter(void);
unsigned long _TYPE UT_GetTriggerErrorNoMemoryCounter(void);

// ------ User Trigger Acquisition Functions -----------------------------------

int  _TYPE UT_Trigger (void);
int  _TYPE UT_GetAScanDataNumber (int id_vch);
int  _TYPE UT_GetTriggerAScanData (short int *data, int size_data, int id_vch);
int  _TYPE UT_GetTriggerHWGate (  short int *peak_ad_value,
                                  short int *position_sample,
                                  unsigned short *start_sample,
                                  float *peak_value,
                                  float *position_time,
                                  float *position_distance,
                                  unsigned short *alarm,
                                  int id_gate,
                                  int id_vch);
								  
// ------ private

int _TYPE UT_StartMode(int mode, int auxiliary_start_index);
int  _TYPE UT_GetEndScan(void);
int  _TYPE UT_GetOutStartLineScan(void);
int  _TYPE UT_GetOutEndLineScan(void);
void _TYPE UT_SetLeftShift(int data);

int _TYPE UT_GetBufferLastIndex(unsigned long* index_trigger, unsigned long* index_auxiliar, int id_vch);

int _TYPE UT_GetBufferBScanLastData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_auxiliar, int id_vch);
int _TYPE UT_GetBufferBScanLastData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_auxiliar, int id_vch);
int _TYPE UT_GetBufferBScanTriggerData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch);
int _TYPE UT_GetBufferBScanTriggerData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch);

int _TYPE UT_GetBufferSWGateValue(float* ptr_peak, float* ptr_position, unsigned short* ptr_start_sample, unsigned short* ptr_alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);

// _____________________________________________________________________________
// ------ Acquisition Parameters Functions
// =============================================================================

int   _TYPE UT_SetGain (float data, int id_vch);
float _TYPE UT_GetGain (int id_vch);

int   _TYPE UT_SetAcqMode (int data, int id_vch);
int   _TYPE UT_GetAcqMode (int id_vch);

int   _TYPE UT_SetAttenuator (int data, int id_vch);
int 	_TYPE UT_GetAttenuator(int id_vch);

int   _TYPE UT_SetTriggerLevelEnable (int data, int id_vch);
int 	_TYPE UT_GetTriggerLevelEnable (int id_vch);

int   _TYPE UT_SetTriggerLevel (float data, int id_vch);
float _TYPE UT_GetTriggerLevel (int id_vch);

int   _TYPE UT_SetMaterialVelocity (float data, int id_vch);
float _TYPE UT_GetMaterialVelocity (int id_vch);

int   _TYPE UT_SetPRF (float data);
float _TYPE UT_GetPRF (void);

int   _TYPE UT_SetSwPRF (int data);
float _TYPE UT_GetSwPRF (void);

float _TYPE UT_SetAcqDistance (float data, int id_vch);
float _TYPE UT_GetAcqDistance (int id_vch);

float	_TYPE UT_SetAcqTime (float data, int id_vch);
float _TYPE UT_GetAcqTime (int id_vch);

int   _TYPE UT_SetAcqDelayTime (float data, int id_vch);
float _TYPE UT_GetAcqDelayTime (int id_vch);

int   _TYPE UT_SetAcqDelayDistance (float data, int id_vch);
float _TYPE UT_GetAcqDelayDistance (int id_vch);

// ------ private

int   _TYPE UT_SetMaterialVelocityType (char *material, int material_velocity_type, int id_vch);
int   _TYPE UT_GetMaterialVelocityType (int id_vch);
int   _TYPE UT_SetMaterial (char *data, int id_vch);
int   _TYPE UT_GetMaterial (char *data, int size_mem, int id_vch);

int   _TYPE UT_SetTriggerSource (int data);
int   _TYPE UT_GetTriggerSource (void);

int   _TYPE UT_GetSamplesTime (float *samples_time, int size_data, int id_vch);
int   _TYPE UT_GetSamplesDistance (float *samples_distance, int size_data, int id_vch);
int   _TYPE UT_GetTriggerEntryPoint (float *x_coordinate, int size_data);
int   _TYPE UT_GetAuxiliarEntryPoint (float *coordinate_auxiliar_line, int size_data);

// _____________________________________________________________________________
// ------ Virtual Channels Configuration
// =============================================================================

int _TYPE UT_AddVirtualChannel (char *name, int tx, int rx, int pe_tr);
int _TYPE UT_DeleteVirtualChannel (int id_vch);
int _TYPE UT_GetVirtualChannelsNumber (void);

int _TYPE UT_SetTXRXVirtualChannel (int tx, int rx, int pe_tr, int id_vch);
int _TYPE UT_GetTXVirtualChannel (int id_vch);
int _TYPE UT_GetRXVirtualChannel (int id_vch);

int _TYPE UT_SetVirtualChannelMode (int data, int id_vch);
int _TYPE UT_GetVirtualChannelMode (int id_ch);

int _TYPE UT_SetSelectedVirtualChannel (int id_vch);
int _TYPE UT_GetSelectedVirtualChannel (void);

int _TYPE UT_CopyChannel (int id_vch);

// ------ private

int _TYPE UT_DeleteVirtualChannelName(char* name);
int _TYPE UT_DeleteVirtualChannels (void);
int _TYPE UT_GetVirtualChannelName(char* name, int id_vch);

// _____________________________________________________________________________
// ------ TGC Curve Functions
// =============================================================================

// ------ private 

int _TYPE UT_SetTGCEnable (int data, int id_vch);
int _TYPE UT_SetTGCEnable (int data, int id_vch);
int _TYPE UT_GetTGCEnable (int id_vch);

int _TYPE UT_DeleteTGCPoint(int point, int id_vch);
int _TYPE UT_AddTGCPoint(int point, int id_vch);
int _TYPE UT_AddTGCPointTime(float time, float gain, int id_vch);
int _TYPE UT_AddTGCPointDistance(float distance, float gain, int id_vch);

int _TYPE UT_SetTGCType(int data, int id_vch);
int _TYPE UT_GetTGCType(int id_vch);
int _TYPE UT_GetTGCSoftwareEnabled(int id_vch);
int _TYPE UT_GetTGCHardwareEnabled(int id_vch);

int _TYPE UT_SetTGCPointTime(float time, float gain, int point, int id_vch);
int _TYPE UT_SetTGCPointDistance(float distance, float gain, int point, int id_vch);
int _TYPE UT_SetTGCSlopeDistance(float start_point_distance, float start_gain, float end_gain, float width_distance, float slope, int id_vch);
int _TYPE UT_SetTGCCurveDistance(float* distance, float* gain, unsigned short n_points, int id_vch);

int _TYPE UT_GetTGCInterpolatedPointsNumber(int id_vch);
int _TYPE UT_GetTGCInterpolatedPointsTime(float* time, float* gain, int mem_size, int id_vch);
int _TYPE UT_GetTGCInterpolatedPointsDistance(float* distance, float* gain, int mem_size, int id_vch);
int _TYPE UT_GetTGCPtoCfgPointsTime(float* time, float* gain, int size_data, int id_vch);
int _TYPE UT_GetTGCPtoCfgPointsDistance(float* distance, float* gain, int size_data, int id_vch);
int _TYPE UT_GetTGCPointsDistance(float* distance, float* gain, int length, int id_vch);
int _TYPE UT_GetTGCPointsTime(float* time, float* gain, int length, int id_vch);

int _TYPE UT_SetTGCLinkedEchoStartEnable(int enabled, int eco_start_gate, int id_vch);
int _TYPE UT_GetTGCLinkedEchoStartEnable(int id_vch);
int _TYPE UT_SetTGCLinkedEchoStartDistance(float data, int id_vch);
float _TYPE UT_GetTGCLinkedEchoStartDistance(int id_vch);
int _TYPE UT_GetTGCLinkedEchoStartGate(int id_vch);

int _TYPE UT_GetTGCConfigType(int id_vch);
int _TYPE UT_SetTGCConfigType(int data, int id_vch);

int _TYPE UT_GetTGCPtos_PointsNumber(int id_vch);
int _TYPE UT_GetPointsTGCSize(int id_vch);
int _TYPE UT_GetSlopeTGCSize(int id_vch);

int _TYPE UT_SetTGCExtended(bool extended_start, bool extended_end, int id_vch);
int _TYPE UT_GetTGCPointsStartExtended(int id_vch);
int _TYPE UT_GetTGCPointsEndExtended(int id_vch);

int _TYPE UT_SetTGCSlopeExtendedStartGain(int data, int id_vch);
int _TYPE UT_SetTGCSlopeExtendedEndGain(int data, int id_vch);
int _TYPE UT_GetTGCSlopeExtendedStartGain(int id_vch);
int _TYPE UT_GetTGCSlopeExtendedEndGain(int id_vch);

float _TYPE UT_GetTGCSlope(int id_vch);
float _TYPE UT_GetTGCWidthDistance(int id_vch);
int _TYPE UT_GetTGCPointsStartPointDistance(float* distance, float* gain, int id_vch);
int _TYPE UT_GetTGCSlopeStartPointDistance(float* distance, float* gain, int id_vch);
float _TYPE UT_GetTGCSlopeEndGain(int id_vch);

int _TYPE UT_TGCReset(int id_vch);
int _TYPE UT_TGCPrintFileConfig(char* file);

// _____________________________________________________________________________
// ------ Digital Signal Processing Functions
// =============================================================================

int   _TYPE UT_SetSamplingFrequency (int data, int id_vch);
float _TYPE UT_GetSamplingFrequency (int id_vch);
int   _TYPE UT_GetDownSamplingFactor (int id_vch);

int   _TYPE UT_SetProcessingType (int type, int n_signals, int id_vch);
int   _TYPE UT_GetProcessingType (int id_vch);
int   _TYPE UT_GetProcessingNSignals (int type, int id_vch);

int   _TYPE UT_SetReductionFactor (int data, int id_vch);
int   _TYPE UT_GetReductionFactor (int id_vch);

int   _TYPE UT_SetHWRFFilterEnable (int data, int id_vch);
int   _TYPE UT_GetHWRFFilterEnable (int id_vch);

int   _TYPE UT_SetHWRFFilter (float low_frequency, float high_frequency, int id_vch);
float _TYPE UT_GetHWRFFilterLow (int id_vch);
float _TYPE UT_GetHWRFFilterHigh (int id_vch);

int _TYPE UT_SetLogarithmicRepresentation(int data, int id_vch);
int _TYPE UT_GetLogarithmicRepresentation(int id_vch);
int _TYPE UT_SetLogDynamicRange(float data, int id_vch);
int _TYPE UT_GetLogDynamicRange(float* data, int id_vch);

int _TYPE UT_SetWaveletEnable(int data, int id_vch);
int _TYPE UT_GetWaveletEnable(int id_vch);

int _TYPE UT_SetAScanAlignmentEnabled(int data, int id_vch);
int _TYPE UT_SetAScanAlignmentThreshold(float data, int id_vch);
int _TYPE UT_SetAScanAlignmentStartDistance(float data, int id_vch);
int _TYPE UT_SetAScanAlignmentStartTime(float data, int id_vch);
int _TYPE UT_SetAScanAlignmentEndDistance(float data, int id_vch);
int _TYPE UT_SetAScanAlignmentEndTime(float data, int id_vch);

int _TYPE UT_GetAScanAlignmentEnabled(int id_vch);
float _TYPE UT_GetAScanAlignmentThreshold(int id_vch);
float _TYPE UT_GetAScanAlignmentStartDistance(int id_vch);
float _TYPE UT_GetAScanAlignmentStartTime(int id_vch);
int _TYPE UT_GetAScanAlignmentStartSamples(int id_vch); 
float _TYPE UT_GetAScanAlignmentEndDistance(int id_vch);
float _TYPE UT_GetAScanAlignmentEndTime(int id_vch);
int _TYPE UT_GetAScanAlignmentEndSamples(int id_vch);

// ------ private

int _TYPE UT_SetEMAFilter(int enabled, float factor, int id_vch);
int _TYPE UT_SetSMAFilter(int enabled, int kernel, int id_vch);
int _TYPE UT_GetEMAFilter(int* enabled, float* factor, int id_vch);
int _TYPE UT_GetSMAFilter(int* enabled, int* kernel, int id_vch);

int   _TYPE UT_SetAutoSamplingFrequency (int data, int id_vch);
int   _TYPE UT_GetAutoSamplingFrequency (int id_vch);

int   _TYPE UT_GetHWRFFilterLimitLow (void);
int   _TYPE UT_SetHWRFFilterLimitLow (int);

int   _TYPE UT_SetAutoRFFilter (int data);
int   _TYPE UT_GetAutoRFFilter (void);

int _TYPE UT_GetAverageNSignalsRegister (int id_vch);
int _TYPE UT_GetEMIFilterNSignalsRegister (int id_vch);
int _TYPE UT_GetEMIFilterHW (int id_vch);
int _TYPE UT_GetAverageHW (void);

// _____________________________________________________________________________
// ------ Pulser Functions
// =============================================================================

int _TYPE UT_SetPulserEnable (int data);
int _TYPE UT_GetPulserEnable (void);

int _TYPE UT_SetPulseWidth (float pulse_width, int id_vch);
int _TYPE UT_GetPulseWidth (int id_vch);

int _TYPE UT_SetPulsesNumber (int n_pulses, int id_vch);
int _TYPE UT_GetPulsesNumber (int id_vch);

int _TYPE UT_SetPulseAmplitude (int data);
int _TYPE UT_GetPulseAmplitude (void);

// ------ private

int _TYPE UT_GetPulseAmplitudeCode(void);

int _TYPE UT_SetAutoPulseWidth (int data);
int _TYPE UT_GetAutoPulseWidth (void);

int _TYPE UT_SetPulserPWidthFactor (float factor);

// _____________________________________________________________________________
// ------ Probe Functions
// =============================================================================

int   _TYPE UT_SetTransducerFrequency (float data, int id_vch);
float _TYPE UT_GetTransducerFrequency (int id_vch);

// _____________________________________________________________________________
// ------ Hardware Gates Functions
// =============================================================================

int   _TYPE UT_SetHWGateEnable (int id_gate, int data, int id_vch);
int	_TYPE UT_GetHWGateEnable (int id_gate, int id_vch);

int   _TYPE UT_SetHWGateType (int id_gate, int data, int id_vch);
int	_TYPE UT_GetHWGateType (int id_gate, int id_vch);

int   _TYPE UT_SetHWGateFirstLinked (int id_gate, int data, int id_vch);
int	_TYPE UT_GetHWGateFirstLinked (int id_gate, int id_vch);

int   _TYPE UT_SetHWGateStartDistance (int id_gate, float data, int id_vch);
float	_TYPE UT_GetHWGateStartDistance (int id_gate, int id_vch);

int   _TYPE UT_SetHWGateStartTime (int id_gate, float data, int id_vch);
float	_TYPE UT_GetHWGateStartTime (int id_gate, int id_vch);

int   _TYPE UT_SetHWGateStartSamples (int id_gate, int data, int id_vch);
int	_TYPE UT_GetHWGateStartSamples (int id_gate, int id_vch);

int   _TYPE UT_SetHWGateWidthDistance (int id_gate, float data, int id_vch);
float	_TYPE UT_GetHWGateWidthDistance (int id_gate, int id_vch);

int   _TYPE UT_SetHWGateWidthTime (int id_gate, float data, int id_vch);
float	_TYPE UT_GetHWGateWidthTime (int id_gate, int id_vch);

int   _TYPE UT_SetHWGateWidthSamples (int id_gate, int data, int id_vch);
int	_TYPE UT_GetHWGateWidthSamples (int id_gate, int id_vch);

int   _TYPE UT_SetHWGateThresholdValue (int id_gate, float data, int id_vch);
float	_TYPE UT_GetHWGateThresholdValue (int id_gate, int id_vch);
int   _TYPE UT_GetHWGateThresholdAD(int id_gate, int id_vch);


// _____________________________________________________________________________
// ------ Software Gates Functions
// =============================================================================

int 	_TYPE UT_SetSWGateEnable (int id_gate, int data, int id_vch);
int	_TYPE UT_GetSWGateEnable (int id_gate, int id_vch);

int 	_TYPE UT_SetSWGateType (int id_gate, int data, int id_vch);
int	_TYPE UT_GetSWGateType (int id_gate, int id_vch);

int	_TYPE UT_SetSWGateStartDistance (int id_gate, float data, int id_vch);
int	_TYPE UT_SetSWGateStartTime (int id_gate, float data, int id_vch);
int	_TYPE UT_SetSWGateStartSamples (int id_gate, int data, int id_vch);
float	_TYPE UT_GetSWGateStartDistance (int id_gate, int id_vch);
float	_TYPE UT_GetSWGateStartTime (int id_gate, int id_vch);
int	_TYPE UT_GetSWGateStartSamples (int id_gate, int id_vch);

int	_TYPE UT_SetSWGateWidthDistance (int id_gate, float data, int id_vch);
int	_TYPE UT_SetSWGateWidthTime (int id_gate, float data, int id_vch);
int	_TYPE UT_SetSWGateWidthSamples (int id_gate, int data, int id_vch);
float	_TYPE UT_GetSWGateWidthDistance (int id_gate, int id_vch);
float	_TYPE UT_GetSWGateWidthTime (int id_gate, int id_vch);
int	_TYPE UT_GetSWGateWidthSamples (int id_gate, int id_vch);

int	_TYPE UT_SetSWGateThresholdValue (int id_gate, float data, int id_vch);
float	_TYPE UT_GetSWGateThresholdValue (int id_gate, int id_vch);

int	_TYPE UT_SetSWGateThresholdAD(int id_gate, int data, int id_vch);
int	_TYPE UT_GetSWGateThresholdAD (int id_gate, int id_vch);

int _TYPE UT_SetSWGateFirstLinked(int id_gate, int id_linked_gate, int id_vch);
int _TYPE UT_GetSWGateFirstLinked(int id_gate, int *id_linked_gate, int id_vch);

int _TYPE UT_SWGateRangeListDistanceAdd(float start, float end, float startTrg, float endTrg, float startAux, float endAux, int id_gate, int id_vch);
int _TYPE UT_SWGateRangeListClear(int id_gate, int id_vch);
int _TYPE UT_SWGateCreateRangeImage(int id_gate, int id_vch);
int _TYPE UT_SetSWGateRangeListEnabled(int data, int id_gate, int id_vch);

// _____________________________________________________________________________
// ------ Encoder Functions
// =============================================================================

int 	_TYPE UT_RDEncoderValue (long *data, int id_encoder);
int 	_TYPE UT_RDEncoderIndex (unsigned long *data, int id_encoder);

int   _TYPE UT_SetEncoderZero (int id_encoder);

int   _TYPE UT_SetEncoderSign (int id_encoder);
int   _TYPE UT_GetEncoderSign (int id_encoder);

int   _TYPE UT_SetEncoderTrigger (int id_encoder);
int 	_TYPE UT_GetEncoderTrigger (void);

int   _TYPE UT_SetAuxiliarAxisEnabled(int data);
int   _TYPE UT_GetAuxiliarAxisEnabled(void);

int   _TYPE UT_SetEncoderValueAuxiliar (int id_encoder);
int   _TYPE UT_GetEncoderValueAuxiliar (void);
int   _TYPE UT_SetEncoderIndexAuxiliar(int id_encoder);
int   _TYPE UT_GetEncoderIndexAuxiliar(void);
int   _TYPE UT_GetEncoderAuxiliarType(void);

int   _TYPE UT_SetAuxiliarEncoderEnabled(int data);
int   _TYPE UT_GetAuxiliarEncoderEnabled(void);

int _TYPE UT_GetEncoderStepTableConfig(unsigned short *index_sel, unsigned short*encoder_sel, int *index_offset, int* index_start, int* index_end, unsigned long *index_interval, unsigned short* reset_encoder_enabled, unsigned long *filter_encoder_value, unsigned short *log_enabled);
int _TYPE UT_SetEncoderStepTableEnabled(unsigned short index_sel, unsigned short encoder_sel, int index_offset, int index_start, int index_end, unsigned long index_interval, unsigned short reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled);
int _TYPE UT_SetEncoderStepTableDisabled(void);
int _TYPE UT_SetEncoderStepTable(short* table_encoder_steps, short* table_start_lines, unsigned short n_data);

// ------ Encoder Scan Parameters ----------------------------------------------

int   _TYPE UT_SetEncoderCalibration (int data, int id_encoder);
int   _TYPE UT_GetEncoderCalibration (int id_encoder);

// ------ private

int   _TYPE UT_SetEncoderScanResolution (float data, int id_encoder);
float	_TYPE UT_GetEncoderScanResolution (int id_encoder);
int 	_TYPE UT_GetEncoderScanResolutionSteps (int id_encoder);

int   _TYPE UT_SetEncoderScanLength (float data, int id_encoder);
float _TYPE UT_GetEncoderScanLength (int id_encoder);

int   _TYPE UT_SetAllEncoderZero(void);

long  _TYPE UT_GetLastEncoderSteps (int id_encoder, int id_vch);
float _TYPE UT_GetLastEncoderPosition (int id_encoder, int id_vch);
unsigned long _TYPE UT_GetLastEncoderIndex(int id_encoder, int id_vch);

long _TYPE UT_GetBufferScanEncoder(int id_encoder, unsigned long index_trg, unsigned long index_aux);
float _TYPE UT_GetBufferScanEncoderDistance(int id_encoder, unsigned long index_trg, unsigned long index_aux);
unsigned long _TYPE UT_GetBufferScanEncoderIndex(int id_encoder, unsigned long index_trg, unsigned long index_aux);

// _____________________________________________________________________________
// ------ Scan Functions
// =============================================================================

int   _TYPE UT_GetScanLinesTrigger (void);
int   _TYPE UT_GetScanLinesAuxiliar (void);

//int   _TYPE UT_SetScanAuxiliarEnabled (int data);
//int   _TYPE UT_GetScanAuxiliarEnabled(void);

int   _TYPE UT_SetScanResolutionTrigger (float data);
float _TYPE UT_GetScanResolutionTrigger (void);
int   _TYPE UT_GetScanResolutionTriggerSteps (void);

int   _TYPE UT_SetScanResolutionAuxiliar (float data);
float _TYPE UT_GetScanResolutionAuxiliar (void);
int   _TYPE UT_GetScanResolutionAuxiliarSteps (void);

int   _TYPE UT_SetScanLengthTrigger (float data);
float _TYPE UT_GetScanLengthTrigger (void);

int   _TYPE UT_SetScanLengthAuxiliar (float data);
float _TYPE UT_GetScanLengthAuxiliar (void);

int _TYPE UT_GetOffsetLine(void);
int _TYPE UT_SetOffsetLine(int data);

void _TYPE UT_SetAuxiliaryStartIndex(int data);

// ------ private

int   _TYPE UT_GetAcquisitionsToEndLine (void);

int   _TYPE UT_SetScanCarriageReturn(int data);
int   _TYPE UT_GetScanCarriageReturn(void);

int   _TYPE UT_SetScanStartLeft(int data);
int   _TYPE UT_GetScanStartLeft(void);

int   _TYPE UT_SetScanStartUp(int data);
int   _TYPE UT_GetScanStartUp(void);

// _____________________________________________________________________________
// ------ Logarithmic Dynamic Range Functions
// =============================================================================

int _TYPE UT_ALOG_GetAmplifierType (int id_vch);
int _TYPE UT_ALOG_SetAllChannelsEnabled (void);
int _TYPE UT_ALOG_SetEnabled (int data, int id_vch);
int _TYPE UT_ALOG_GetEnabled (int id_vch);
int _TYPE UT_ALOG_SetSmoothing (int data, int id_vch);
int _TYPE UT_ALOG_GetSmoothingNumber(int id_vch);
int _TYPE UT_ALOG_GetSmoothing(int id_vch);
int _TYPE UT_ALOG_SetDynamicRange(float data, int id_vch);
int _TYPE UT_ALOG_GetDynamicRange(float *data, int id_vch);

// ------ private

int _TYPE UT_ALOG_GetSmoothingName(char* data, int size_mem, int id_alog, int id_vch);

// _____________________________________________________________________________
// ------ Range Functions
// =============================================================================

float _TYPE UT_RangeMaxGain (void);
float _TYPE UT_RangeMinGain (void);

float _TYPE UT_RangeMaxAcqDistance (int id_vch);
float _TYPE UT_RangeMinAcqDistance (int id_vch);

float _TYPE UT_RangeMaxAcqTime (int id_vch);
float _TYPE UT_RangeMinAcqTime (int id_vch);

float _TYPE UT_RangeMaxSamplingFrequency (void);
float _TYPE UT_RangeMinSamplingFrequency (void);

float _TYPE UT_RangeMaxGateDistance (int id_vch);
float _TYPE UT_RangeMinGateDistance (int id_vch);

float _TYPE UT_RangeMaxGateTime (int id_vch);
float _TYPE UT_RangeMinGateTime (int id_vch);

float _TYPE UT_RangeMaxPulseAmplitude (void);
float _TYPE UT_RangeMinPulseAmplitude (void);

int   _TYPE UT_RangeSignalAmplitude_AScan (int id_vch);
int   _TYPE UT_RangeSignalAmplitude_HWGate (int id_vch);

int   _TYPE UT_RangeMinSignalAmplitude_AScan (int id_ch);
int   _TYPE UT_RangeMaxSignalAmplitude_AScan (int id_ch);

int   _TYPE UT_RangeMinSignalAmplitude_HWGate (int id_ch);
int   _TYPE UT_RangeMaxSignalAmplitude_HWGate (int id_ch);

float _TYPE UT_RangeMinSignalAmplitude_FSH (int id_vch);
float _TYPE UT_RangeMaxSignalAmplitude_FSH (int id_vch);

int   _TYPE UT_RangeMaxReductionFactor (void);
int   _TYPE UT_RangeMinReductionFactor (void);

float _TYPE UT_RangeMaxPRF (void);
float _TYPE UT_RangeMinPRF (void);

float _TYPE UT_RangeMaxRFFilter (void);
float _TYPE UT_RangeMinRFFilter (void);

float _TYPE UT_RangeMaxAcqDelayDistance (int ch);
float _TYPE UT_RangeMaxAcqDelayTime (void);

float _TYPE UT_RangeMinAcqDelayDistance (int ch);
float _TYPE UT_RangeMinAcqDelayTime (void);

float _TYPE UT_RangeMaxVelocity (void);
float _TYPE UT_RangeMinVelocity (void);

float _TYPE UT_RangeMaxTransducerFrequency (void);
float _TYPE UT_RangeMinTransducerFrequency (void);

float _TYPE UT_RangeMaxTransducerAngle (void);
float _TYPE UT_RangeMinTransducerAngle (void);

int _TYPE UT_RangeMaxAverageNumber (void);
int _TYPE UT_RangeMinAverageNumber (void);

int _TYPE UT_RangeMaxEMINumber (void);
int _TYPE UT_RangeMinEMINumber (void);

int _TYPE UT_RangeMaxDecimationFactor (void);
int _TYPE UT_RangeMinDecimationFactor (void);

float _TYPE UT_RangeMaxPulseWidth (void);
float _TYPE UT_RangeMinPulseWidth (void);

int _TYPE UT_RangeMaxPulsesNumber (void);
int _TYPE UT_RangeMinPulsesNumber (void);

int _TYPE UT_RangeVirtualChannelsNumber (void);
int _TYPE UT_RangeUTChannelsNumber (void);
int _TYPE UT_RangeEncodersNumber (void);
int _TYPE UT_RangeHWGatesNumber (void);
int _TYPE UT_RangeSWGatesNumber (void);

// ------ private

float _TYPE UT_GetMaxAcqTime(int acq_mode, float sampling_frequency, int processing_type, int *code_limit);
float _TYPE UT_GetMaxAcqDistance(int ch, int acq_mode, float sampling_frequency, int processing_type, int* code_limit);
int _TYPE UT_CheckAcqTime_Video(int ch, int* code_limit, float* max_acq_time);
int _TYPE UT_CheckAcqDistance_Video(int ch, int* code_limit, float* max_acq_distance);
int _TYPE UT_CheckTransducerFrequency(int id_vch, float transducer_frequency, float* auto_sampling_frequency);
int _TYPE UT_CheckSamplingFrequency(int id_vch, float sampling_frequency, float* max_acq_time, float* max_acq_distance);
int _TYPE UT_CheckDownSamplingFactor(int id_vch, int down_sampling_factor, float* max_acq_time, float* max_acq_distance);
int _TYPE UT_CheckAcqModeVIDEO(int id_vch, float* max_acq_time, float* max_acq_distance);

// _____________________________________________________________________________
// ------ Conversion Functions
// =============================================================================

float _TYPE UT_SamplesToTime_AScan (int data, int id_vch);
float _TYPE UT_SamplesToTime_HWGate (int data, int id_vch);

int   _TYPE UT_TimeToSamples_AScan (float data, int id_vch);
int   _TYPE UT_TimeToSamples_HWGate (float data, int id_vch);

int   _TYPE UT_DistanceToSamples_AScan (float data, int id_vch);
int   _TYPE UT_DistanceToSamples_HWGate (float data, int id_vch);

float _TYPE UT_SamplesToDistance_AScan (int data, int id_vch);
float _TYPE UT_SamplesToDistance_HWGate (int data, int id_vch);

float _TYPE UT_TimeToDistance (float data, int id_vch);
float _TYPE UT_DistanceToTime (float data, int id_vch);

float _TYPE UT_ADDataToValue (int data, int id_vch);
int   _TYPE UT_ValueToADData (float data, int id_vch);

// _____________________________________________________________________________
// ------ System Configuration
// =============================================================================

int _TYPE UT_CfgExternalTrigger (void);
int _TYPE UT_CfgEncoderTrigger (void);
int _TYPE UT_CfgPRFTrigger (void);
int _TYPE UT_CfgTOFDSoftware (void);
int _TYPE UT_CfgTGCCurve (void);
int _TYPE UT_CfgBScan (void);
int _TYPE UT_CfgCScan (void);
int _TYPE UT_CfgReport (void);
int _TYPE UT_CfgEncoder (int id_encoder);
int _TYPE UT_CfgPulseBurst (void);
int _TYPE UT_CfgEMIFilter (void);
int _TYPE UT_CfgFIRFilter (void);
int _TYPE UT_CfgAverage (void);
int _TYPE UT_CfgCompressionFactor (void);
int _TYPE UT_CfgTriggerLevel (void);
int _TYPE UT_CfgSamplingFrequency (void);

// _____________________________________________________________________________
// ------ NDT Kit Functions
// =============================================================================

int  _TYPE UT_NDTKit_Save(char* file, int id_vch, int id_gate);

// _____________________________________________________________________________
// ------ SITAU Statistics Functions
// =============================================================================

void _TYPE UT_DataRate_ServerSendData(char* data);
void _TYPE UT_DataRate_ServerReceiveData(char* data);
void _TYPE UT_DataRate_ClientSendData(char* data);
void _TYPE UT_DataRate_ClientReceiveData(char* data);
void _TYPE UT_DataRate_EthernetData(char* data);
void _TYPE UT_TimesRate_EthernetData(char* data);
void _TYPE UT_DataRate_ImageAcq(char* data);
void _TYPE UT_TimeOn_ImageAcq(char* data);
void _TYPE UT_DataRate_ImageRead(char* data);
void _TYPE UT_StatisticsReset(void);

// _____________________________________________________________________________
// ------ UTSCOPE Server Functions
// =============================================================================

int _TYPE UT_ServerOpen(int server_port, char* external_app);
int _TYPE UT_ServerClose(void);
int _TYPE UT_ServerReset(void);
int _TYPE UT_ServerSendLog(char* message, int* type);
int _TYPE UT_ServerReceiveLog(char* message, int* type);
int _TYPE UT_GetServerPort(void);
unsigned long _TYPE UT_ServerSendBufferDataNumber(void);
unsigned long _TYPE UT_ServerReceiveBufferDataNumber(void);
unsigned long _TYPE UT_ServerSentDataSize(void);
unsigned long _TYPE UT_ServerSentData(unsigned long* n_data_frames, unsigned long* n_data_struct, unsigned long* n_data_files);
unsigned long _TYPE UT_ServerReceivedDataSize(void);
unsigned long _TYPE UT_ServerReceivedData(void);
unsigned long _TYPE UT_ServerSendBufferLogNumber(void);
unsigned long _TYPE UT_ServerReceiveBufferLogNumber(void);

// _____________________________________________________________________________
// ------ UTSCOPE Client Functions
// =============================================================================

int _TYPE UT_ClientOpen(char* ip_address, int tcp_port);
int _TYPE UT_ClientClose(void);
int _TYPE UT_ClientReset(void);
int _TYPE UT_ClientSendLog(char* message, int* type);
int _TYPE UT_ClientReceiveLog(char* message, int* type);
int _TYPE UT_GetClientInfo(char* ip_address, int* tcp_port);
unsigned long _TYPE UT_ClientSendBufferDataNumber(void);
unsigned long _TYPE UT_ClientReceiveBufferDataNumber(void);
unsigned long _TYPE UT_ClientSentDataSize(void);
unsigned long _TYPE UT_ClientSentData(unsigned long* n_data_frames, unsigned long* n_data_struct, unsigned long* n_data_files);
unsigned long _TYPE UT_ClientReceivedDataSize(void);
unsigned long _TYPE UT_ClientReceivedData(void);
unsigned long _TYPE UT_ClientSendBufferLogNumber(void);
unsigned long _TYPE UT_ClientReceiveBufferLogNumber(void);



int _TYPE UT_SendEthernetConfigPort(char* data, int size_data);
int _TYPE UT_SaveFileConfig_EthernetLog(char* file_log);

#ifdef __cplusplus
}
#endif

#endif

