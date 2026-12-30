//---------------------------------------------------------------------------

#ifndef hwdscH
#define hwdscH

// ______________________________________________________________________
// ------ C O N S T A N T S
// ======================================================================

// ______________________________________________________________________
// ------ F U N C T I O N S   P R O T O T Y P E
// ======================================================================


// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================


// _____________________________________________________________________________
// ------ P R O T O T I P O S   D E   F U N C I O N E S
// =============================================================================

//#ifdef __cplusplus
//extern "C"
//{
//#endif

   // _____________________________________________________________________________
   // ------ H W D S C _ L O A D . H
   // =============================================================================

   int DSC_LoadHWRFFilter(float low_frequency, float high_frequency, int ch);
   int DSC_LoadHWRFUnitFilter(int ch);

// _____________________________________________________________________________
// ------ H W D S C _ S E T . H
// =============================================================================

int DSC_SetEncoderZero(int encoder);

int DSC_SetAllEncoderZero(void);

int DSC_SetEncoderTrigger (int encoder);

int DSC_SetEncoderTriggerSteps (int data, int encoder);

int DSC_SetAcqMode (int data, int ch);

int DSC_SetAttenuator (int data, int ch);

int DSC_SetTriggerSource (int data);

int DSC_SetTriggerLevelEnable (int data, int ch);

int DSC_SetTriggerLevel (float data, int ch);

int DSC_SetSignalTest (int data);

int DSC_SetProcessingType (int type, int n_signals, int ch);

int DSC_SetPRF (float data);

//int DSC_SetMinSamplingFrequency (int ch);
//
//int DSC_SetMaxSamplingFrequency (int ch);

int DSC_SetSamplingFrequency (int data, int ch);

int DSC_SetAcqDelay (float data, int ch);

int DSC_SetPulserEnable (int data);

int DSC_SetExternalTriggerMask(int data);

int DSC_SetPulseWidth (float pulse_width, int ch);

int DSC_SetPulsesNumber (int n_pulses, int ch);

int DSC_SetReductionFactor (int data, int ch);

int DSC_SetGateEnable (int gate, int data, int ch);

int DSC_SetLinkedGate (int data, int ch);

int DSC_SetGateAlarm (int gate, int data, int ch);

int DSC_SetGateType (int gate, int data, int ch);

//int DSC_SetGateStartSamples (int gate, int data, int ch);

//int DSC_SetWidthGate (int gate, int data, int ch);

int DSC_SetThresholdGate (int gate, int data, int ch);

int DSC_SetCATEnable (int data, int ch);

int DSC_SetGain (float data, int ch);

int DSC_SetHWRFFilter (float low_frequency, float high_frequency, int ch);

int DSC_SetSWRFFilter (float low_frequency, float high_frequency, int ch);

int DSC_SetHWRFUnitFilter (int ch);

int DSC_SetSWRFUnitFilter (int ch);

int DSC_SetPulseAmplitude (int data);

int DSC_SetEncoderTableEnabled(unsigned char index_sel, unsigned char encoder_sel, int index_offset, int index_start, int index_end, unsigned long index_interval, unsigned char reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled);

int DSC_SetEncoderStepTableDisabled(void);

int DSC_SetEncoderStepTable(short* table_encoder_steps, short* table_start_lines, unsigned short n_data);

int DSC_SetAcqTime (float data, int ch);

int DSC_SetHWRFFilterLimitLow (int data);

void DSC_ResetBandwidthSystem(void);

void DSC_SetLowFrequencySystem (void);

void DSC_SetStandardFrequencySystem (void);

// _____________________________________________________________________________
// ------ H W D S C _ G E T . H
// =============================================================================

float DSC_GetGain (int ch);

int DSC_GetAcqMode (int ch);

int DSC_GetAttenuator (int ch);

int DSC_GetAScanDataNumber (int ch);

int DSC_GetTriggerLevelEnable (int ch);

float DSC_GetTriggerLevel (int ch);

int DSC_GetEncoderTriggerSteps (int encoder);

int DSC_GetReductionFactor (int ch);

float DSC_GetPRF (void);

int DSC_GetProcessingType (int ch);

int DSC_GetProcessingNSignals (int type, int ch);

int DSC_GetAverageNSignalsRegister (int ch);

int DSC_GetEMIFilterNSignalsRegister (int ch);

int DSC_GetDownSamplingFactor (int ch);

float DSC_GetSamplingFrequency (int ch);

float DSC_GetAcqDelay (int ch);

int DSC_GetExternalTriggerMask(void);

int DSC_GetPulserEnable (void);

int DSC_GetPulsesNumber (int ch);

int DSC_GetPulseWidth (int ch);

int DSC_GetSignalTest (void);

int DSC_GetGateEnable (int gate, int ch);

int DSC_GetLinkedGate (int ch);

int DSC_GetGateAlarm (int gate, int ch);

int DSC_GetGateType (int gate, int ch);

int DSC_GetStartGate (int gate, int ch);

int DSC_GetStartSampleGate (int gate, int ch);

int DSC_GetGateWidthSamples (int gate, int ch);

int DSC_GetWidthSamplesGate (int gate, int ch);

int DSC_GetThresholdGate (int gate, int ch);

//short int DSC_GetThresholdADGate (int gate, int ch);

int DSC_GetCATEnable (int ch);

int DSC_GetPulseAmplitude (void);

int DSC_GetPulseAmplitudeCode (void);

int DSC_GetSWVersion (int *branch, int *major, int *minor);

int DSC_GetHWVersion (int *branch, int *major, int *minor);

//unsigned short DSC_GetSWVersionRegister(void);

unsigned short DSC_GetHWVersionRegister(void);

int DSC_GetHWRFFilterLimitLow (void);

int DSC_GetHWRFFilterCoefficients (vector<short int> &coefficients, int ch);

int DSC_GetSWRFFilterCoefficients (vector<float> &coefficients, int ch);

int DSC_GetSWRFFilterCoefficientsFFT (vector<float> &coefficients_fft, int ch);

float DSC_GetSWRFFilterFactor (int ch);

// _____________________________________________________________________________
// ------ H W D S C _ R E G . H
// =============================================================================

int DSC_Connected(void);

int DSC_Run (int wait);

int DSC_CopyChannel(int ch);

// _____________________________________________________________________________
// ------ H W D S C _ C O N F I G . H
// =============================================================================

#if defined(_MSC_VER)
int64 DSC_SaveConfig (TFileStream ^f, int64 file_position);
int64 DSC_SaveConfig(fstream &f, int64 file_position);
#else
int64 DSC_SaveConfig (TFileStream *f, int64 file_position);
#endif

#if defined(_MSC_VER)
int64 DSC_LoadConfig (char *file, int64 file_position);
#else
int64 DSC_LoadConfig (char *file, int64 file_position);
#endif

int64 DSC_LoadConfig(fstream &f, char* file, int64 file_position);

// _____________________________________________________________________________
// ------ H W D S C _ I N F O . H
// =============================================================================

int DSC_InfoBandwidthSystem(void);


//#ifdef __cplusplus
//}
//#endif

#endif




