#ifndef uscH
#define uscH

typedef unsigned char		BYTE;
typedef unsigned short 		WORD;
typedef unsigned long		LWORD;

int USC_LoadAcqMode (WORD data, int ch);

int USC_LoadOffset (short par, short impar, int ch);

int USC_LoadAttenuatorEnable (WORD data, int ch);

int USC_LoadReceive (WORD data, int ch);

int USC_LoadAscanEnable (WORD data);

int USC_LoadTrigLevelEnable (WORD data);

int USC_LoadTrigLevel (WORD data);

int USC_LoadPRF (WORD data);

int USC_LoadGain (float data, int ch);

int USC_LoadAcqTime (float data, int ch);

int USC_LoadReductionFactor (WORD data, int ch);

int USC_LoadSamplingFreq (WORD data, int ch);

int USC_LoadDelay (float data, int ch);

int USC_LoadTrigSource (WORD data);

int USC_LoadPulseWidth (float data, int ch);

int USC_LoadPulserEnable (WORD data);

int USC_LoadPulsesNum (WORD data, int ch);

int USC_LoadEMIFilterEnable (WORD data, int ch);

int USC_LoadRFFilterEnable (WORD data, int ch);

int USC_LoadRFLowFreq (WORD data, int ch);

int USC_LoadRFHighFreq (WORD data, int ch);

int USC_LoadStartGate (float ini, int g, int ch);

int USC_LoadEndGate (float fin, int g, int ch);

int USC_LoadThrGate (int umbral, int g, int ch);

int USC_LoadTypeGate (WORD data, int g, int ch);

int USC_LoadTrigLevelTimeout (float data);

int USC_LoadTransducerFreq (WORD data, int ch);

int USC_LoadEMIFilterNum (WORD data, int ch);

int USC_LoadGainRFEnable (WORD data, int ch);

int USC_LoadAverageEnable (WORD data, int ch);

int USC_LoadAverageNum (WORD data, int ch);

void USC_SetEncoderXSign (void);

void USC_SetEncoderYSign (void);

int USC_SetMotorDCEnable (WORD data);

int USC_SetMotorPAPEnable (WORD data);

int USC_SetMotorPAPDir (WORD data);

int USC_SetMotorDCDir (WORD data);

int USC_SetMotorDCSpeed (WORD data);

int USC_SetMotorNPAP (WORD data);

int USC_SetAcqMode (WORD data, int ch);

int USC_SetOffset (short par, short impar, int ch);

int USC_SetAttenuatorEnable (WORD data, int ch);

int USC_SetReceive (WORD data, int ch);

int USC_SetAscanEnable (WORD data);

int USC_SetTrigLevelEnable (WORD data);

int USC_SetTrigLevel (WORD data);

int USC_SetPRF (WORD data);

int USC_SetGain (float data, int ch);

int USC_SetAcqTime (float data, int ch);

int USC_SetReductionFactor (WORD data, int ch);

int USC_SetSamplingFreq (WORD data, int ch);

int USC_SetDelay (float data, int ch);

int USC_SetTrigSource (WORD data);

int USC_SetPulseWidth (float data, int ch);

int USC_SetPulseAmplitude (WORD data, WORD save);

int USC_SetPulserEnable (WORD data);

int USC_SetPulsesNum (WORD data, int ch);

int USC_SetTransducerFreq (WORD data, int ch);

int USC_SetEMIFilterEnable (WORD data, int ch);

int USC_SetEMIFilterNum (WORD data, int ch);

int USC_SetRFFilterEnable (WORD data, int ch);

int USC_SetRFLowFreq (WORD data, int ch);

int USC_SetRFHighFreq (WORD data, int ch);

int USC_SetAverageEnable (WORD data, int ch);

int USC_SetAverageNum (WORD data, int ch);

int USC_SetReject (int data, int ch);

int USC_SetGateEnable (WORD data, int g, int ch);

int USC_SetLinkedGate (WORD data, int ch);

int USC_SetStartGate(float ini, int g, int ch);

int USC_SetEndGate(float fin, int g, int ch);

int USC_SetThrGate (int umbral, int g, int ch);

int USC_SetTypeGate (WORD data, int g, int ch);

int USC_SetEncoderConfig (int enc, WORD data);

int USC_SetTrigLevelTimeout (float data);

int USC_SetSamplesNumMAX (WORD data);

int USC_SetGainRFEnable (WORD data, int ch);

int USC_SetCAT (BYTE *cat, WORD ncat, WORD icat, int ch);

int USC_SetCATEnable (WORD data, int ch);

int USC_SetEncoderZero (void);

int USC_PRG (void);

int USC_PRGAll (void);

int USC_SetConfigGates (int ch);

int USC_GetAcqMode (int ch);

//int USC_GetVideoFullRect (int ch);

int USC_GetOffset (short *par, short *impar, int ch);

int USC_GetAttenuatorEnable (int ch);

WORD USC_GetAscanEnable (void);

WORD USC_GetTrigLevelEnable (void);

WORD USC_GetTrigLevel (void);

int USC_GetPRF (void);

float USC_GetGain (int ch);

float USC_GetAcqTime (int ch);

int USC_GetSamplesNum (int ch);

int USC_GetReductionFactor (int ch);

int USC_GetDownSamplingFactor (int ch);

float USC_GetSamplingFreq (int ch);

float USC_GetDelay (int ch);

WORD USC_GetTrigSource (void);

float USC_GetPulseWidth (int ch);

float USC_GetPulseAmplitude (void);

WORD USC_GetPulserEnable (void);

int USC_GetPulsesNum (void);

int USC_GetTransducerFreq (int ch);

int USC_GetEMIFilterEnable (int ch);

int USC_GetEMIFilterSW (int ch);

int USC_GetEMIFilterHW (int ch);

int USC_GetEMIFilterNum (int ch);

int USC_GetRFFilterEnable (int ch);

int USC_GetRFLowFreq (int ch);

int USC_GetRFHighFreq (int ch);

int USC_GetAverageEnable (int ch);

int USC_GetAverageNum (int ch);

int USC_GetReject (int ch);

float USC_GetStartGate (WORD g, int ch);

float USC_ReadStartTimeLinkedGate (int ch);

float USC_GetEndGate (WORD g, int ch);

int USC_GetThrGate (WORD g, int ch);

int USC_GetTypeGate (WORD g, int ch);

int USC_GetGateEnable (WORD g, int ch);

int USC_GetLinkedGate (int ch);

WORD USC_GetEncoderConfig (void);

WORD USC_GetEncoderTrigger (void);

int USC_GetNumChannels (void);

float USC_GetTrigLevelTimeout (void);

int USC_GetCATEnable (int ch);

int USC_GetGainRFEnable (int ch);

int USC_GetBuffer (unsigned long *numdat);

int USC_ReadStartSampleLinkedGate (int ch);

int USC_ReadAscanEncoder (long *encx, long *ency, int ch);

int USC_ReadAscan (short *ascan, unsigned long *ndat, int ch);

int USC_ReadAscanStatus (int ch);

int USC_ReadAscanCount (int ch);

int USC_ReadGates (WORD *alarm, WORD *nmpk, short *apk, float *apk_app, float *tpk, int g, int ch);

int USC_RangeMinAcqTime (void);

int USC_RangeMaxAcqTime (void);

int USC_RangeMinGain (void);

int USC_RangeMaxGain (void);

int USC_RangeMinDelay (void);

int USC_RangeMaxDelay (void);

int USC_RangeMinWidthPulse (void);

int USC_RangeMaxWidthPulse (void);

int USC_RangeMinAmplitudePulse (void);

int USC_RangeMaxAmplitudePulse (void);

int USC_RangeMinPulsesNum (void);

int USC_RangeMaxPulsesNum (void);

int USC_RangeMinRFFilterFreq (void);

int USC_RangeMaxRFFilterFreq (void);

int USC_RangeMinPRF (void);

int USC_RangeMaxPRF (void);

int USC_RangeMinTransducerFreq (void);

int USC_RangeMaxTransducerFreq (void);

int USC_RangeMinAverageNum (void);

int USC_RangeMaxAverageNum (void);

int USC_RangeMinEMIFilterNum (void);

int USC_RangeMaxEMIFilterNum (void);

int USC_RangeMinReductionFactor (void);

int USC_RangeMaxReductionFactor (void);

int USC_RangeMinCATPointNum (void);

int USC_RangeMaxCATPointNum (void);

float USC_RangeMaxSamplingFreq (void);

int USC_RangeMinSamplingRate (void);

int USC_RangeMaxSamplingRate (void);

int USC_RangeMaxAmplitudeVideo (void);

int USC_RangeMaxAmplitudeRF (void);

int USC_RangeMinAmplitudeRF (void);

int USC_ReadAscanSamples (unsigned long *ndat, int ch);

int USC_GetReceive (int ch);

int USC_LedOff (void);

int USC_LedGreen (void);

int USC_LedRed (void);

BYTE USC_GetInfoUSBTypeCode (void);

BYTE USC_GetInfoNumChannels (void);

BYTE USC_GetInfoNumGates (void);

BYTE USC_GetInfoInterface (void);

BYTE USC_GetInfoBW (void);

BYTE USC_GetInfoADResolution (void);

void USC_GetInfoDLLVersion (char *data);

void USC_GetInfoUSBDLLVersion (char *data);

void USC_GetInfoFirmwareName (char *data);

void USC_GetInfoFirmwareFPGA (char *data);

void USC_GetInfoFirmwareDate (char *data);

void USC_GetInfoFirmwareTime (char *data);

int USC_SaveConfig (char *file);

long USC_LoadConfig (char *file, char *date);

void USC_ClearMem (void);

int USC_Open (char *path);

int USC_SetAdjustOffset(short *par, short *impar, int ch);

int USC_Acq (WORD *st, unsigned long *numdat);

int USC_Close (void);

int USC_LoadFirmware (char *file);

float USC_SamplesNumToAcqTime(unsigned int data, int ch);

LWORD USC_AcqTimeToSamplesNum(float data, int ch);

float USC_ADToATP (short apk, int ch);

#endif


