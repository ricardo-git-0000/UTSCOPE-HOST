//---------------------------------------------------------------------------

#ifndef uscH
#define uscH

#include <Classes.hpp>

// ______________________________________________________________________
// ------ C O N S T A N T S
// ======================================================================

#ifdef _WIN32
   #ifdef _DLLCode
      #define _TYPE_usc __declspec (dllexport)
      #define _TYPE_uscload //__declspec (dllexport)
      #define _TYPE_uscled //__declspec (dllexport)
      #define _TYPE_uscdev //__declspec (dllexport)
      #define _TYPE_usceeprom //__declspec (dllexport)
      #define _TYPE_usccalgain //__declspec (dllexport)
   #else
      #define _TYPE_usc //__declspec (dllimport)
      #define _TYPE_uscload //__declspec (dllimport)
      #define _TYPE_uscled //__declspec (dllimport)
      #define _TYPE_uscdev //__declspec (dllimport)
      #define _TYPE_usceeprom //__declspec (dllimport)
      #define _TYPE_usccalgain //__declspec (dllimport)
   #endif
#endif

// ______________________________________________________________________
// ------ F U N C T I O N S   P R O T O T Y P E
// ======================================================================

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ P R O T O T I P O S   D E   F U N C I O N E S -----------------
// ======================================================================

#ifdef __cplusplus
extern "C"
{
#endif

/* ______________________________________________________________________
   ------ U S C L O A D . C P P -----------------------------------------
   ====================================================================== */

int _TYPE_uscload USC_LoadAcqMode (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadOffset (short par, short impar, int ch=-1);

int _TYPE_uscload USC_LoadAttenuatorEnable (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadReceive (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadAscanEnable (unsigned short data);

int _TYPE_uscload USC_LoadTrigLevelEnable (unsigned short data);

int _TYPE_uscload USC_LoadTrigLevel (unsigned short data);

int _TYPE_uscload USC_LoadPRF (unsigned short data);

int _TYPE_uscload USC_LoadGain (float data, int ch=-1);

int _TYPE_uscload USC_LoadAcqTime (float data, int ch=-1);

int _TYPE_uscload USC_LoadReductionFactor (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadSamplingFreq (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadDelay (float data, int ch=-1);

int _TYPE_uscload USC_LoadTrigSource (unsigned short data);

int _TYPE_uscload USC_LoadPulseWidth (float data, int ch=-1);

int _TYPE_uscload USC_LoadPulserEnable (unsigned short data);

int _TYPE_uscload USC_LoadPulsesNum (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadEMIFilterEnable (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadRFFilterEnable (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadRFLowFreq (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadRFHighFreq (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadStartGate (float ini, int g, int ch=-1);

int _TYPE_uscload USC_LoadEndGate (float fin, int g, int ch=-1);

int _TYPE_uscload USC_LoadThrGate (int umbral, int g, int ch=-1);

int _TYPE_uscload USC_LoadTypeGate (unsigned short data, int g, int ch=-1);

int _TYPE_uscload USC_LoadTrigLevelTimeout (float data);

int _TYPE_uscload USC_LoadTransducerFreq (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadEMIFilterNum (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadGainRFEnable (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadAverageEnable (unsigned short data, int ch=-1);

int _TYPE_uscload USC_LoadAverageNum (unsigned short data, int ch=-1);



int _TYPE_uscdev USC_LoadAUTOReductionFactor (int ch=-1);

float _TYPE_uscdev USC_LoadAUTOSamplingFreq (int ch=-1);
/* ______________________________________________________________________
   ------ U S C S E T . C P P -------------------------------------------
   ====================================================================== */

unsigned short USC_GetMeasure (unsigned short *nmu, short *ad, float *a, float *t, int ch=-1);

unsigned short USC_GetMeasureDetect (unsigned short *nmu, short *ad, float *a, float *t, int ch=-1);

void USC_SetMeasure (float thr_detect, float thr_calc, int ch=-1);

void _TYPE_usc USC_SetUSBId (int data);

int _TYPE_usc USC_SetEncoderXSign (void);

int _TYPE_usc USC_SetEncoderYSign (void);

int _TYPE_usc USC_SetMotorDCEnable (unsigned short data);

int _TYPE_usc USC_SetMotorPAPEnable (unsigned short data);

int _TYPE_usc USC_SetMotorPAPDir (unsigned short data);

int _TYPE_usc USC_SetMotorDCDir (unsigned short data);

int _TYPE_usc USC_SetMotorDCSpeed (unsigned short data);

int _TYPE_usc USC_SetMotorNPAP (unsigned short data);

int _TYPE_usc USC_SetAcqMode (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetOffset (short par, short impar, int ch=-1);

int _TYPE_usc USC_SetAttenuatorEnable (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetReceive (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetAscanEnable (unsigned short data);

int _TYPE_usc USC_SetTrigLevelEnable (unsigned short data);

int _TYPE_usc USC_SetTrigLevel (unsigned short data);

int _TYPE_usc USC_SetPRF (unsigned short data);

int _TYPE_usc USC_SetGain (float data, int ch=-1);

int _TYPE_usc USC_SetAcqTime (float data, int ch=-1);

int _TYPE_usc USC_SetReductionFactor (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetSamplingFreq (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetDelay (float data, int ch=-1);

int _TYPE_usc USC_SetTrigSource (unsigned short data);

int _TYPE_usc USC_SetPulseWidth (float data, int ch=-1);

int _TYPE_usc USC_SetPulseAmplitude (unsigned short data, unsigned short save);

int _TYPE_usc USC_SetPulserEnable (unsigned short data);

int _TYPE_usc USC_SetPulsesNum (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetTransducerFreq (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetEMIFilterEnable (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetEMIFilterNum (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetRFFilterEnable (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetRFLowFreq (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetRFHighFreq (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetAverageEnable (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetAverageNum (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetReject (int data, int ch=-1);

int _TYPE_usc USC_SetGateEnable (unsigned short data, int g, int ch=-1);

int _TYPE_usc USC_SetLinkedGate (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetStartGate(float ini, int g, int ch=-1);

int _TYPE_usc USC_SetEndGate(float fin, int g, int ch=-1);

int _TYPE_usc USC_SetThrGate (int umbral, int g, int ch=-1);

int _TYPE_usc USC_SetTypeGate (unsigned short data, int g, int ch=-1);

int _TYPE_usc USC_SetEncoderConfig (unsigned short data);

int _TYPE_usc USC_SetEncoderTrigger (unsigned short data);

int _TYPE_usc USC_SetTrigLevelTimeout (float data);

int _TYPE_usc USC_SetSamplesNumMAX (unsigned short data);

int _TYPE_usc USC_SetGainRFEnable (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetCAT (unsigned char *cat, unsigned short ncat, unsigned short icat, int ch=-1);

int _TYPE_usc USC_SetCATEnable (unsigned short data, int ch=-1);

int _TYPE_usc USC_SetEncoderZero (void);

void _TYPE_usc USC_SetUSBId (int data);

int _TYPE_usc USC_SetConfig (void);

int _TYPE_usc UT_SetADBits (int data);



int _TYPE_uscload USC_PRG (void);

int _TYPE_uscload USC_PRGAll (void);

int _TYPE_uscload USC_SetConfigGates (int ch=-1);



int _TYPE_uscdev USC_SetAscanNum (unsigned short data);

int _TYPE_uscdev USC_ReloadAscanNum (void);

int _TYPE_uscdev USC_SetDelayHighResolution (unsigned short data);

int _TYPE_uscdev USC_SetPRFSave (unsigned short data);

int _TYPE_uscdev USC_SetAUTOReductionFactor (int ch=-1);

int _TYPE_uscdev USC_SetChannel (unsigned short ch);

int _TYPE_uscdev USC_SetPreAmpPWR (unsigned short data);

int _TYPE_uscdev USC_SetAir (unsigned short data);

int _TYPE_uscdev USC_Run (void);

int _TYPE_uscdev USC_FuenteOff (unsigned short data);

int _TYPE_uscdev USC_SetGananciaCAL (float gain, unsigned short high, int ch=-1);

int _TYPE_uscdev USC_SetBASANSEL (unsigned short data);

int _TYPE_uscdev USC_SetBASANDAT0 (unsigned short data);

int _TYPE_uscdev USC_SetBASANDAT1 (unsigned short data);

int _TYPE_uscdev USC_Stop (void);

int _TYPE_uscdev USC_Start (void);

int USC_SetRFFilterLimitLow (int data);

/* ______________________________________________________________________
   ------ U S C G E T . C P P -------------------------------------------
   ====================================================================== */
int _TYPE_usc USC_GetDelayHighResolution (void);

int _TYPE_usc USC_GetAcqMode (int ch=-1);

int _TYPE_usc USC_GetAcqModeAnt (void);

int _TYPE_usc USC_GetOffset (short *par, short *impar, int ch=-1);

int _TYPE_usc USC_GetAttenuatorEnable (int ch=-1);

unsigned short _TYPE_usc USC_GetAscanEnable (void);

unsigned short _TYPE_usc USC_GetTrigLevelEnable (void);

unsigned short _TYPE_usc USC_GetTrigLevel (void);

int _TYPE_usc USC_GetPRF (void);

float _TYPE_usc USC_GetGain (int ch=-1);

float _TYPE_usc USC_GetAcqTime (int ch=-1);

int _TYPE_usc USC_GetSamplesNum (int ch=-1);

int _TYPE_usc USC_GetReductionFactor (int ch=-1);

int _TYPE_usc USC_GetDownSamplingFactor (int ch=-1);

float _TYPE_usc USC_GetSamplingFreq (int ch=-1);

float _TYPE_usc USC_GetDelay (int ch=-1);

unsigned short _TYPE_usc USC_GetTrigSource (void);

float _TYPE_usc USC_GetPulseWidth (int ch=-1);

float _TYPE_usc USC_GetPulseAmplitude (void);

int _TYPE_usc USC_GetPulseAmplitudeCode (void);

unsigned short _TYPE_usc USC_GetPulserEnable (void);

int _TYPE_usc USC_GetPulsesNum (void);

int _TYPE_usc USC_GetTransducerFreq (int ch=-1);

int _TYPE_usc USC_GetEMIFilterEnable (int ch=-1);

int _TYPE_usc USC_GetEMIFilterSW (int ch=-1);

int _TYPE_usc USC_GetEMIFilterHW (int ch=-1);

int _TYPE_usc USC_GetEMIFilterNum (int ch=-1);

int _TYPE_usc USC_GetRFFilterEnable (int ch=-1);

int _TYPE_usc USC_GetRFLowFreq (int ch=-1);

int _TYPE_usc USC_GetRFHighFreq (int ch=-1);

int _TYPE_usc USC_GetAverageEnable (int ch=-1);

int _TYPE_usc USC_GetAverageNum (int ch=-1);

int _TYPE_usc USC_GetReject (int ch=-1);

float _TYPE_usc USC_GetStartGate (unsigned short g, int ch=-1);

float _TYPE_usc USC_ReadStartTimeLinkedGate (int ch=-1);

float _TYPE_usc USC_GetEndGate (unsigned short g, int ch=-1);

int _TYPE_usc USC_GetThrGate (unsigned short g, int ch=-1);

int _TYPE_usc USC_GetTypeGate (unsigned short g, int ch=-1);

int _TYPE_usc USC_GetGateEnable (unsigned short g, int ch=-1);

int _TYPE_usc USC_GetLinkedGate (int ch=-1);

unsigned short _TYPE_usc USC_GetEncoderConfig (void);

unsigned short _TYPE_usc USC_GetEncoderTrigger (void);

int _TYPE_usc USC_GetNumChannels (void);

float _TYPE_usc USC_GetTrigLevelTimeout (void);

int _TYPE_usc USC_GetCATEnable (int ch=-1);

int _TYPE_usc USC_GetGainRFEnable (int ch=-1);

int _TYPE_usc USC_GetBuffer (unsigned long *numdat);

int _TYPE_usc USC_GetUSBId (void);

int _TYPE_usc USC_GetRFFilterLimitLow (void);

int _TYPE_usc USC_ReadStartSampleLinkedGate (int ch=-1);

int _TYPE_usc USC_ReadAscanEncoder (long *encx, long *ency, int ch=-1);

int _TYPE_usc USC_ReadAscan (short *ascan, unsigned long *ndat, int ch=-1);

int _TYPE_usc USC_ReadAscanStatus (int ch=-1);

int _TYPE_usc USC_ReadAscanCount (int ch=-1);

int _TYPE_usc USC_ReadGates (unsigned short *alarm, unsigned short *nmpk, short *apk, float *apk_app, float *tpk, int g, int ch=-1);

int _TYPE_usc USC_RangeMinAcqTime (void);

int _TYPE_usc USC_RangeMaxAcqTime (void);

int _TYPE_usc USC_RangeMinGain (void);

int _TYPE_usc USC_RangeMaxGain (void);

int _TYPE_usc USC_RangeMinDelay (void);

int _TYPE_usc USC_RangeMaxDelay (void);

int _TYPE_usc USC_RangeMinWidthPulse (void);

int _TYPE_usc USC_RangeMaxWidthPulse (void);

int _TYPE_usc USC_RangeMinPulseAmplitude (void);

int _TYPE_usc USC_RangeMaxAmplitudePulse (void);

int _TYPE_usc USC_RangeMinPulsesNum (void);

int _TYPE_usc USC_RangeMaxPulsesNum (void);

int _TYPE_usc USC_RangeMinRFFilterFreq (void);

int _TYPE_usc USC_RangeMaxRFFilterFreq (void);

int _TYPE_usc USC_RangeMinPRF (void);

int _TYPE_usc USC_RangeMaxPRF (void);

int _TYPE_usc USC_RangeMinTransducerFrequency (void);

int _TYPE_usc USC_RangeMaxTransducerFrequency (void);

int _TYPE_usc USC_RangeMaxRFFilterFrequency (void);

int _TYPE_usc USC_RangeMinAverageNum (void);

int _TYPE_usc USC_RangeMaxAverageNum (void);

int _TYPE_usc USC_RangeMinEMIFilterNum (void);

int _TYPE_usc USC_RangeMaxEMIFilterNum (void);

int _TYPE_usc USC_RangeMinReductionFactor (void);

int _TYPE_usc USC_RangeMaxReductionFactor (void);

int _TYPE_usc USC_RangeMinCATPointNum (void);

int _TYPE_usc USC_RangeMaxCATPointNum (void);

float _TYPE_usc USC_RangeMaxSamplingFrequency (void);

int _TYPE_usc USC_RangeMinSamplingRate (void);

int _TYPE_usc USC_RangeMaxSamplingRate (void);

int _TYPE_usc USC_RangeMaxAmplitudeVideo (void);

int _TYPE_usc USC_RangeMaxAmplitudeRF (void);

int _TYPE_usc USC_RangeMinAmplitudeRF (void);

int _TYPE_usc USC_ReadAscanSamples (unsigned long *ndat, int ch=-1);

int _TYPE_usc USC_GetReceive (int ch=-1);



unsigned int _TYPE_uscdev USC_ReadNumMuestrasBuffer (int ch=-1);

unsigned int _TYPE_uscdev USC_ReadNumDatosBuffer (int ch=-1);

int _TYPE_uscdev USC_GetHighGain (int ch=-1);

float _TYPE_uscdev USC_GetGananciaCAT (int ch=-1);

int _TYPE_uscdev USC_GetFirmwareProgress (void);

unsigned long _TYPE_uscdev USC_GetAscanLost (void);

int _TYPE_uscdev USC_GetMulticanal (void);

float _TYPE_uscdev USC_GetVideoScale (int ch=-1);

unsigned short _TYPE_uscdev USC_GetChannel (void);

unsigned short _TYPE_uscdev USC_GetAscanNum(void);
/* ______________________________________________________________________
   ------ U S C E E P R O M . C P P -------------------------------------
   ====================================================================== */
int _TYPE_usceeprom USC_inieeprom (void);

int _TYPE_usceeprom USC_rdeeprom (unsigned short dir, unsigned char *data);

int _TYPE_usceeprom USC_wreeprom (unsigned short dir, unsigned char data);

int _TYPE_usceeprom USC_rdeeprombuf (unsigned short dir, unsigned short ndat, void *data, int *progress);

int _TYPE_usceeprom USC_wreeprombuf (unsigned short dir, unsigned short ndat, void *data);
/* ______________________________________________________________________
   ------ U S C R D . C P P ---------------------------------------------
   ====================================================================== */
//int _TYPE_usc USC_Acq (unsigned short *st, unsigned int *data);

void _TYPE_usc USC_RDRegEncoderCounter(long *encx, long *ency);

int _TYPE_usc USC_ErrorCheck_WR (void);

unsigned long _TYPE_usc USC_RDRegAscanSamplesNum (void);

unsigned long _TYPE_usc USC_RDRegMemoryDataNum (void);

int _TYPE_usc USC_RDRegFirmware (void);
/* ______________________________________________________________________
   ------ U S C L E D . C P P -------------------------------------------
   ====================================================================== */

int _TYPE_uscled USC_LedOff (void);

int _TYPE_uscled USC_LedGreen (void);

int _TYPE_uscled USC_LedRed (void);
/* ______________________________________________________________________
   ------ U S C I N F O . C P P -----------------------------------------
   ====================================================================== */
unsigned char _TYPE_usc USC_GetInfoUSBTypeCode (void);

unsigned char _TYPE_usc USC_GetInfoNumChannels (void);

unsigned char _TYPE_usc USC_GetInfoNumGates (void);

unsigned char _TYPE_usc USC_GetInfoInterface (void);

int _TYPE_usc USC_InfoLowFrequencySystem (void);

void _TYPE_usc USC_SetLowFrequencySystem (void);

void _TYPE_usc USC_SetStandardFrequencySystem (void);

unsigned char _TYPE_usc USC_GetInfoADResolution (void);

unsigned char _TYPE_usc USC_GetInfoPulseBurst (void);

unsigned char _TYPE_usc USC_GetInfoEMIFilter (void);

unsigned char _TYPE_usc USC_GetInfoAverage (void);

void _TYPE_usc USC_GetInfoDLLVersion (char *data);

void _TYPE_usc USC_GetInfoUSBDLLVersion (char *data);

void _TYPE_usc USC_GetInfoFirmwareName (char *data);

void _TYPE_usc USC_GetInfoFirmwareFPGA (char *data);

void _TYPE_usc USC_GetInfoFirmwareDate (char *data);

void _TYPE_usc USC_GetInfoFirmwareTime (char *data);



unsigned char _TYPE_uscdev USC_GetInfoCodeDLL (void);

unsigned char _TYPE_uscdev USC_GetInfoCriticalSection (void);

int _TYPE_uscdev USC_IOSpeed (void);

int _TYPE_uscdev USC_IOVersion (char *data);

void _TYPE_uscdev USC_GetInfoUSBTypeString (char *data);

unsigned char _TYPE_uscdev USC_GetInfoOS (void);

unsigned char _TYPE_uscdev USC_GetInfoVIDEO (void);

unsigned char _TYPE_uscdev USC_GetInfoCompressionFactor (void);

unsigned char _TYPE_uscdev USC_GetInfoTriggerLevel (void);

unsigned char _TYPE_uscdev USC_GetInfoSamplingFrequency (void);

unsigned char _TYPE_uscdev USC_GetInfoExternalTrigger (void);

unsigned char _TYPE_uscdev USC_GetInfoEncoderTrigger(void);

unsigned char _TYPE_uscdev USC_GetInfoPRFTrigger (void);

unsigned char _TYPE_uscdev USC_GetInfoEncoderY (void);

int _TYPE_uscdev USC_GetInfoGateLinked (void);

unsigned char _TYPE_uscdev USC_GetInfoGateMinimum (void);

unsigned char _TYPE_uscdev USC_GetInfoCAT (void);

/* ______________________________________________________________________
   ------ U S C B I T C O N F I G . C P P -------------------------------
   ====================================================================== */
int _TYPE_uscdev USC_EEPROM (void);

int _TYPE_uscdev USC_RDCFGair (void);

int _TYPE_uscdev USC_RDCFGmch (void);

int _TYPE_uscdev USC_RDCFGthr (void);

int _TYPE_uscdev USC_RDCFGusb (void);

int _TYPE_uscdev USC_RDCFGrf (void);

int _TYPE_uscdev USC_RDCFGemi (void);

int _TYPE_uscdev USC_RDCFGnpul (void);

int _TYPE_uscdev USC_RDCFGenc (void);

int _TYPE_uscdev USC_RDCFGprf (void);

int _TYPE_uscdev USC_RDCFGext (void);

int _TYPE_uscdev USC_RDCFGglink (void);

int _TYPE_uscdev USC_RDCFGtrg (void);

int _TYPE_uscdev USC_RDCFGrfg (void);

int _TYPE_uscdev USC_RDCFGgmin (void);

int _TYPE_uscdev USC_RDCFGavr (void);

int _TYPE_uscdev USC_RDCFGcat (void);

int _TYPE_uscdev USC_RDCFGsrate (void);

int _TYPE_uscdev USC_RDCFGbscan (void);

int _TYPE_uscdev USC_RDCFGfcomp (void);

int _TYPE_uscdev USC_RDCFGvid (void);

int _TYPE_uscdev USC_RDCFGangt (void);

int _TYPE_uscdev USC_RDCFGcvel (void);

int _TYPE_uscdev USC_RDCFGcscan (void);

int _TYPE_uscdev USC_RDCFGency (void);


/* ______________________________________________________________________
   ------ U S C R E G . C P P -------------------------------------------
   ====================================================================== */
INT64 _TYPE_usc USC_SaveConfig (TFileStream *f, INT64 file_position);

INT64 _TYPE_usc USC_LoadConfig (char *file, INT64 filepos);

void _TYPE_usc USC_ClearMem (void);

int _TYPE_usc USC_Open (char *path);

int _TYPE_usc USC_Connected(void);

int _TYPE_usc USC_SetAdjustOffset(short *par, short *impar, int ch=-1);

int _TYPE_usc USC_Acq (unsigned long *numdat);

int _TYPE_usc USC_Close (void);

int _TYPE_usc USC_LoadFirmware (char *file, int *firmware_progress);



void _TYPE_uscdev USC_AscanCounterIni (void);

int _TYPE_uscdev USC_OpenHW (char *path);
/* ______________________________________________________________________
   ------ U S C D A T . C P P -------------------------------------------
   ====================================================================== */
float _TYPE_usc USC_SamplesNumToAcqTime (unsigned int data, int ch=-1);

unsigned long _TYPE_usc USC_AcqTimeToSamplesNum (float data, int ch=-1);

float _TYPE_usc USC_ADToATP (short apk, int ch=-1);

/* ______________________________________________________________________
   ------ U S C D A T . C P P -------------------------------------------
   ====================================================================== */
int _TYPE_usccalgain USC_CalibraGanancia_MaxAD (int ch=-1);

int _TYPE_usccalgain USC_CalibraGanancia_dB10 (int ch=-1);

int _TYPE_usccalgain USC_CalibraGanancia_dB40 (int ch=-1);

int _TYPE_usccalgain USC_CalibraGanancia_dB49 (int ch=-1);

int _TYPE_usccalgain USC_CalibraGanancia_dB60 (int ch=-1);

int _TYPE_usccalgain USC_CalibraGanancia_Reset (int ch=-1);

int _TYPE_usccalgain USC_CalibracionGainOK (int ch=-1);

int _TYPE_usccalgain USC_SetCalibracionGainOK (int data, int ch=-1);

int _TYPE_usccalgain USC_GetCalibraGanancia_MaxAD (int ch=-1);

int _TYPE_usccalgain USC_GetCalibracion10dB (float *f, float *c, unsigned char *h, int ch=-1);

int _TYPE_usccalgain USC_GetCalibracion40dB (float *f, float *c, unsigned char *h, int ch=-1);

int _TYPE_usccalgain USC_GetCalibracion8dB (float *f, float *c, unsigned char *h, int ch=-1);

int _TYPE_usccalgain USC_GetCalibracion49dB (float *f, float *c, unsigned char *h, int ch=-1);

int _TYPE_usccalgain USC_GetCalibracion60dB (float *f, float *c, unsigned char *h, int ch=-1);

unsigned char _TYPE_usccalgain USC_GetCurvaGanancia (int i, float *f, unsigned char *h, float *c, int ch=-1);

float _TYPE_usccalgain USC_GetCurvaGananciaTg (int ch=-1);

int _TYPE_usccalgain USC_SaveCurvaGanancia (char *file);

int _TYPE_usccalgain USC_LoadCurvaGananciaEEPROM (void);

int _TYPE_usccalgain USC_LoadCurvaGanancia (char *file);

/* ______________________________________________________________________
   ------ U S C C A L C . C P P -----------------------------------------
   ====================================================================== */

float USC_CalPulseAmplitude (int data);


#ifdef __cplusplus
}
#endif

#endif




