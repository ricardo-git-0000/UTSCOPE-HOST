#ifndef apiut_devH
#define apiut_devH

// _____________________________________________________________________________
// ------ C O N S T A N T S   D E F I N I T I O N
// =============================================================================

//#ifdef _WIN32
//   #ifdef _DLLCode
//      #define _TYPE __declspec (dllexport)
//   #else
//      #define _TYPEDev __declspec (dllimport)
//   #endif
//#endif

#define _TYPEDev

 //int  UT_InfoUTChannelName (char *data, int size_mem, int ch);
 //int  UT_InfoUTChannelIsEmitter (int ch);
 //int  UT_InfoUTChannelIsReceiver (int ch);
 //int  UT_InfoUTConnectorsNumber (void);

 //int  UT_SaveAcquisitionData (char *file);
 //int  UT_LoadAcquisitionData (char *file);

 //int UT_GetBufferBScanLastData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_auxiliar, int id_vch);
 //int UT_GetBufferBScanTriggerData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch);

 //int UT_GetVirtualChannelMode (int ch);
 //int UT_SetVirtualChannelMode (int data, int ch);





// _____________________________________________________________________________
// ------ F U N C T I O N S   P R O T O T Y P E S
// =============================================================================

void UT_SetMaximumADValueEnabled (int data);
int UT_GetBufferMaximumADValue (short int *data, int id_vch);

int ICSA_SetHardwareConfiguration(void);

int _TYPEDev UT_SetCHR3(int ch, int data);
int _TYPEDev UT_SetCHR4(int ch, int data);

// _____________________________________________________________________________
// ------ Access Library
// =============================================================================

//int _TYPE UT_OpenSys (char *ip_address, int tcp_port, int udp_port);
//int _TYPE UT_CloseSys (void);
int _TYPEDev UT_Connected (void);
//int _TYPEDev UT_ALOGPrintFileConfig(char *file);

// _____________________________________________________________________________
// ------ Information Functions
// =============================================================================

// --> Library Information
//int _TYPEDev UT_InfoLibraryVersion (char *data, int mem_size);
//int _TYPEDev UT_InfoAPIMathVersion (char *data, int mem_size);
//int _TYPEDev UT_InfoMathLibraryVersion (char *data, int mem_size);

// --> System Information
//int _TYPEDev UT_InfoVirtualChannelsNumber (void);
int _TYPEDev UT_InfoUTChannelsNumber (void);

// _____________________________________________________________________________
// ------ Acqusition Data Functions
// =============================================================================

int            _TYPEDev UT_Run (int wait);
int            _TYPEDev UT_Acquire (void);
long           _TYPEDev *UT_GetPtrBufferEncoder (unsigned long *size_data, int ch);
int _TYPEDev UT_GetBufferCounter (unsigned long *ptr_counter, int ch);
int  _TYPEDev UT_GetBufferTimeStamp (unsigned long *ptr_time_stamp, int ch);
int _TYPEDev UT_GetBufferControl (unsigned short *ptr_control, int ch);
int 	         _TYPEDev UT_GetTotalSamplesNumber (void);
// _____________________________________________________________________________
// ------ Acquisition Parameters Functions
// =============================================================================

float _TYPEDev UT_GetSWGain (int ch);
int _TYPEDev UT_SetSWGain (float data, int ch);
void _TYPEDev UT_ResetSWGain (void);
int   _TYPEDev UT_GetSwPRFTime (void);
int 	_TYPEDev UT_SetReject(float data, int ch);
float _TYPEDev UT_GetReject(int ch);

int   _TYPEDev UT_SetTimeoutSWRunWait (int data);

// _____________________________________________________________________________
// ------ Virtual Channels Configuration
// =============================================================================

//int   _TYPEDev UT_AddVirtualChannel (int tx, int rx, float pcs);
int   _TYPEDev UT_DeleteVirtualChannel_CloseSys (int ch);
int 	_TYPEDev UT_DeleteVirtualChannels_CloseSys (void);
int   _TYPEDev UT_DeleteLastVirtualChannel (void);

//int   _TYPEDev UT_GetVirtualChannelsNumber (void);
int 	_TYPEDev UT_GetVirtualChannel (int ind, int *tx, int *rx, float *pcs);

//int 	_TYPEDev UT_GetTXVirtualChannel (int ind);
//int 	_TYPEDev UT_GetRXVirtualChannel (int ind);
//int   _TYPEDev UT_SetTXRXVirtualChannel (int tx, int rx, int ch);

float _TYPEDev UT_GetPCSVirtualChannel (int ind);
int   _TYPEDev UT_SetPCSVirtualChannel (float data, int ch);

//int   _TYPEDev UT_CopyChannel (int ch);

// _____________________________________________________________________________
// ------ Digital Signal Processing Functions
// =============================================================================

//int   _TYPEDev UT_SetSamplingFrequency (int data, int ch);
int   _TYPEDev UT_SetMinSamplingFrequency (int ch);
int   _TYPEDev UT_SetMaxSamplingFrequency (int ch);
//float _TYPEDev UT_GetSamplingFrequency (int ch);
//int   _TYPEDev UT_SetAutoSamplingFrequency (int data, int ch);
//int   _TYPEDev UT_GetAutoSamplingFrequency (int ch);
//int   _TYPEDev UT_GetDownSamplingFactor (int ch);

//int   _TYPEDev UT_SetProcessingType (int type, int n_signals, int ch);
//int   _TYPEDev UT_GetProcessingType (int ch);
//int   _TYPEDev UT_GetProcessingNSignals (int type, int ch);

//int   _TYPEDev UT_SetReductionFactor (int data, int ch);
//int   _TYPEDev UT_GetReductionFactor (int ch);

//int   _TYPEDev UT_GetHWRFFilterLimitLow (void);
//int   _TYPEDev UT_SetHWRFFilterLimitLow (int);

//int   _TYPEDev UT_SetHWRFFilterEnable (int data, int ch);
//int   _TYPEDev UT_GetHWRFFilterEnable (int ch);

//int   _TYPEDev UT_SetHWRFFilter (float low_frequency, float high_frequency, int ch);
//float _TYPEDev UT_GetHWRFFilterLow (int ch);
//float _TYPEDev UT_GetHWRFFilterHigh (int ch);

int   _TYPEDev UT_SetAutoRFFilterChannel (int data, int ch);
int   _TYPEDev UT_GetAutoRFFilterChannel (int ch);

// _____________________________________________________________________________
// ------ Pulser Functions
// =============================================================================


// _____________________________________________________________________________
// ------ Gates Functions
// =============================================================================

// ------ Hardware Gates Functions ---------------------------------------------

int   _TYPEDev UT_SetHWGateAlarm (int gate, int data, int ch);
int	_TYPEDev UT_GetHWGateAlarm (int gate, int ch);

// _____________________________________________________________________________
// ------ Probe Functions
// =============================================================================

//int   _TYPEDev UT_SetProbeFrequency (float data, int ch);
//float _TYPEDev UT_GetProbeFrequency (int ch);

int   _TYPEDev UT_SetProbeAngle (float data, int ch);
float _TYPEDev UT_GetProbeAngle (int ch);

int   _TYPEDev UT_SetProbeDelay (float data, int ch);
float _TYPEDev UT_GetProbeDelay (int ch);

// _____________________________________________________________________________
// ------ Encoder Functions
// =============================================================================

//int _TYPEDev UT_SetEncoderZero (int encoder);
//int _TYPEDev UT_SetEncoderSign (int encoder);
//int _TYPEDev UT_GetEncoderSign (int encoder);
//int _TYPEDev UT_SetEncoderTrigger (int encoder);
//int _TYPEDev UT_SetEncoderScanResolution (float data, int encoder);
//int _TYPEDev UT_SetEncoderCalibration (int data, int encoder);

// _____________________________________________________________________________
// ------ Pulser Functions
// =============================================================================


int 	_TYPEDev UT_GetAutoPulseWidthChannel (int ch);
int   _TYPEDev UT_SetAutoPulseWidthChannel (int data, int ch);
//float _TYPEDev UT_CalPulseAmplitude (int data);

// _____________________________________________________________________________
// ------ Processing Signal Function
// =============================================================================

//int _TYPEDev UT_GetAverageNSignalsRegister (int ch);
//int _TYPEDev UT_GetEMIFilterNSignalsRegister (int ch);
//int _TYPEDev UT_GetEMIFilterHW (int ch);
//int _TYPEDev UT_GetAverageHW (void);

// _____________________________________________________________________________
// ------ Encoders Functions
// =============================================================================

//int   _TYPEDev UT_SetAllEncoderZero(void);
//int 	_TYPEDev UT_RDEncoderValue (long *encoder, int id_encoder);

//int 	_TYPEDev UT_GetEncoderTrigger (void);
//float	_TYPEDev UT_GetEncoderScanResolution (int encoder);
//int   _TYPEDev UT_SetEncoderScanLength (float data, int encoder);
//float _TYPEDev UT_GetEncoderScanLength (int encoder);

//int 	_TYPEDev UT_GetEncoderScanResolutionSteps (int encoder);
int   _TYPEDev UT_SetEncoderTriggerSteps (int data, int encoder);
int   _TYPEDev UT_GetEncoderTriggerSteps (int encoder);
//int   _TYPEDev UT_GetEncoderCalibration (int encoder);

//int   _TYPEDev UT_SetEncoderValueAuxiliar (int encoder);
//int   _TYPEDev UT_GetEncoderValueAuxiliar (void);

// _____________________________________________________________________________
// ------ CAT curve Functions
// =============================================================================

int 	_TYPEDev UT_SetCATEnable (int data, int ch);
int 	_TYPEDev UT_GetCATEnable (int ch);

// _____________________________________________________________________________
// ------ Scan Functions
// =============================================================================

//int _TYPEDev UT_GetScanLinesTrigger (void);
//int _TYPEDev UT_GetScanLinesAuxiliar (void);
int _TYPEDev UT_SetScanLinesView (int data);
int _TYPEDev UT_GetScanLinesView (void);

int _TYPEDev UT_SetMinLinesToChangeDirection (unsigned long data);
//
//float _TYPEDev UT_GetScanResolutionTrigger (void);
//int   _TYPEDev UT_GetScanResolutionTriggerSteps (void);
//float _TYPEDev UT_GetScanResolutionAuxiliar (void);
//int   _TYPEDev UT_GetScanResolutionAuxiliarSteps (void);
//float _TYPEDev UT_GetScanLengthTrigger (void);
//float _TYPEDev UT_GetScanLengthAuxiliar (void);

// _____________________________________________________________________________
// ------ System Functions
// =============================================================================

// --> Access Functions

int  _TYPEDev UT_OpenConnection (char *ip_address, int tcp_port, int udp_port);
int  _TYPEDev UT_NetConfigToFlash ( unsigned char ip_part1,
                                 unsigned char ip_part2,
                                 unsigned char ip_part3,
                                 unsigned char ip_part4,
                                 unsigned char gw_part1,
                                 unsigned char gw_part2,
                                 unsigned char gw_part3,
                                 unsigned char gw_part4,
                                 unsigned char mask_part1,
                                 unsigned char mask_part2,
                                 unsigned char mask_part3,
                                 unsigned char mask_part4,
                                 unsigned short tcp_port,
                                 unsigned short udp_port);
int  _TYPEDev UT_SetConnectTimeout (int timeout, int retry);
int  _TYPEDev UT_SetCommunicationTimeout (int timeout);
//int  _TYPEDev UT_SetNoHardware (int data);
int  _TYPEDev UT_SetHardwareType (int data);
int  _TYPEDev UT_GetHardwareType (void);
int  _TYPEDev UT_SetGlobalRegisterToFile (int data);
int  _TYPEDev UT_SetChannelRegisterToFile (int data);
int  _TYPEDev UT_SetFIRCoefficientsToFile (int data);
int  _TYPEDev UT_GetGlobalRegisterToFile (void);
int  _TYPEDev UT_GetChannelRegisterToFile (void);
int  _TYPEDev UT_GetFIRCoefficientsToFile (void);
int  _TYPEDev UT_CloseConnection (void);
int  _TYPEDev UT_GetTCPPort(void);
int  _TYPEDev UT_GetUDPPort(void);
char _TYPEDev *UT_GetIPAddress(void);
void _TYPEDev UT_ResetSystem(void);
int  _TYPEDev UT_SetConfig (void);

void _TYPEDev UT_OffsetNull(void);



// _____________________________________________________________________________
// ------ Information Functions
// =============================================================================

// --> System Information
//int 	_TYPEDev UT_InfoEncodersNumber (void);
//int 	_TYPEDev UT_InfoSWGatesNumber (void);
//int 	_TYPEDev UT_InfoHWGatesNumber (void);
int   _TYPEDev UT_InfoGateLinked (void);

// --> Hardware Information
int 	_TYPEDev UT_InfoMaxEncodersNumber (void);
int 	_TYPEDev UT_GetADBits (void);
//int   _TYPEDev UT_GetDSC_HWVersion (int *branch, int *major, int *minor);
//int   _TYPEDev UT_GetDSC_SWVersion (int *branch, int *major, int *minor);

// _____________________________________________________________________________
// ------ Range Functions
// =============================================================================

//float _TYPEDev UT_RangeMaxGain (void);
//float _TYPEDev UT_RangeMinGain (void);
//
//float _TYPEDev UT_RangeMaxAcqDistance (int ch);
//float _TYPEDev UT_RangeMinAcqDistance (int ch);
//
//float _TYPEDev UT_RangeMaxAcqTime (int ch);
//float _TYPEDev UT_RangeMinAcqTime (int ch);

int   _TYPEDev UT_RangeUSCMinDecimationFactor (void);

//float _TYPEDev UT_RangeMaxSamplingFrequency (void);
//float _TYPEDev UT_RangeMinSamplingFrequency (void);
//
//float _TYPEDev UT_RangeMaxGateDepth (int ch);
//float _TYPEDev UT_RangeMinGateDepth (int ch);
//
//float _TYPEDev UT_RangeMaxGateTime (int ch);
//float _TYPEDev UT_RangeMinGateTime (int ch);
//
//float _TYPEDev UT_RangeMaxPulseAmplitude (void);
//float _TYPEDev UT_RangeMinPulseAmplitude (void);

int   _TYPEDev UT_RangeMaxPulseAmplitudeCode (void);
int   _TYPEDev UT_RangeMinPulseAmplitudeCode (void);

//int   _TYPEDev UT_RangeSignalAmplitude (int ch);
//int   _TYPEDev UT_RangeMinSignalAmplitude (int ch);
//int   _TYPEDev UT_RangeMaxSignalAmplitude (int ch);

float _TYPEDev UT_RangeMaxPCS (void);
float _TYPEDev UT_RangeMinPCS (void);

float _TYPEDev UT_RangeMaxThickness (void);
float _TYPEDev UT_RangeMinThickness (void);

//int   _TYPEDev UT_RangeMaxReductionFactor (void);
//int   _TYPEDev UT_RangeMinReductionFactor (void);
//
//float _TYPEDev UT_RangeMaxPRF (void);
//float _TYPEDev UT_RangeMinPRF (void);
//
//float _TYPEDev UT_RangeMaxRFFilter (void);
//float _TYPEDev UT_RangeMinRFFilter (void);
//
//float _TYPEDev UT_RangeMaxAcqDelay (void);
//float _TYPEDev UT_RangeMinAcqDelay (void);
//
//float _TYPEDev UT_RangeMaxVelocity (void);
//float _TYPEDev UT_RangeMinVelocity (void);
//
//float _TYPEDev UT_RangeMaxTransducerFrequency (void);
//float _TYPEDev UT_RangeMinTransducerFrequency (void);
//
//float _TYPEDev UT_RangeMaxTransducerAngle (void);
//float _TYPEDev UT_RangeMinTransducerAngle (void);
//
//float _TYPEDev UT_RangeMaxAverageNumber (void);
//float _TYPEDev UT_RangeMinAverageNumber (void);
//
//float _TYPEDev UT_RangeMaxEMINumber (void);
//float _TYPEDev UT_RangeMinEMINumber (void);
//
//float _TYPEDev UT_RangeMaxDecimationFactor (void);
//float _TYPEDev UT_RangeMinDecimationFactor (void);
//
//float _TYPEDev UT_RangeMaxPulseWidth (void);
//float _TYPEDev UT_RangeMinPulseWidth (void);
//
//float _TYPEDev UT_RangeMaxPulsesNumber (void);
//float _TYPEDev UT_RangeMinPulsesNumber (void);

//int   _TYPEDev UT_RangeMaxSignalAmplitude (int ch);
//int   _TYPEDev UT_RangeMinSignalAmplitude (int ch);
int _TYPEDev UT_RangeMaxHWSignalAmplitude (int ch);
int _TYPEDev UT_RangeMinHWSignalAmplitude (int ch);
//int 	_TYPEDev UT_RangeSWGatesNumber (void);

// _____________________________________________________________________________
// ------ Conversion Functions
// =============================================================================

//float _TYPEDev UT_SamplesToDistance (int data, int ch);
//float _TYPEDev UT_SamplesToTime (int data, int ch);
//int   _TYPEDev UT_TimeToSamples (float data, int ch);
//float _TYPEDev UT_SampleTime (int ch);
//float _TYPEDev UT_SampleDistance (int ch);
//float _TYPEDev UT_TimeToDistance (float data, int ch);
//float _TYPEDev UT_ADDataToPercentage (int data, int ch);
//int   _TYPEDev UT_PercentageToADData (float data, int ch);

// _____________________________________________________________________________
// ------ Calculus Functions
// =============================================================================

float _TYPEDev CalRangeAcqMin (float vel, int ch);

// _____________________________________________________________________________
// ------ TOFD Functions
// =============================================================================

int   _TYPEDev UT_SetThickness (float data, int ch);
float _TYPEDev UT_GetThickness (int ch);

int UT_SaveAcqDataEnabled (int data, int miliseconds);

int   UT_SetHWGateThresholdAD(int id_gate, int data, int id_vch);

#endif

