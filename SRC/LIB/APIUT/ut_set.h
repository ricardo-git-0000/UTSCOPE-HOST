#ifndef ut_setH
#define ut_setH

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ P R O T O T I P O S   D E   F U N C I O N E S -----------------
// ======================================================================

int UT_ReloadHWRFFilter (int id_vch);
int UT_ReloadSamplingFrequency (int id_vch);
int UT_ReloadAcqMode (int id_vch);

int UT_SetStatistics (int data);

int UT_SetSWRFFilterEnable (int data, int ch);

int UT_SetSWRFFilter (float low_frequency, float high_frequency, int ch);

int UT_SetSelectAcquisitionData_AScan (bool data);
int UT_SetSelectLogData_HWCircularBuffer (bool data);
int UT_SetSelectLogData_AcqBufferCounter (bool data);
int UT_SetSelectLogData_AcqEncoder (bool data);
int UT_SetSelectLogData_AcqBufferSize (bool data);
int UT_SetSelectLogData_AcqBufferNumber (bool data);
int UT_SetSelectLogData_GetBufferCounter (bool data);
int UT_SetFFTGateFrequency(float start_gate, float width_gate, int ch);
int UT_SetFFTGatePoint(unsigned int start_gate, unsigned int width_gate, int ch);
int UT_SetFFTSignalType(int data, int ch=-1);
int UT_SetEnabled_FFT(int data, int ch=-1);
int UT_SetEnabled_FIR(int data, int ch=-1);

int UT_SetSWGateCScan(int data, int ch);
int UT_SetHWGateCScan(int data, int ch);

void UT_ResetAppEndScan(void);
int UT_SetSWFIRCoeffcientsNumber (int data);

int UT_SetEncoderScanResolutionValue (float data, int encoder);
int UT_SetScanResolutionAuxiliarValue (float data);

int UT_SetHWVirtualChannels (void);

int UT_SetEncoderIndexScanLength (float data, int encoder);
int UT_SetEncoderIndexScanResolution (float data, int encoder);

void UT_SetImageFilter(int data);

int UT_SetConfig(void);

#endif
