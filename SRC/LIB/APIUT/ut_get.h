#ifndef ut_getH
#define ut_getH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_ptr.h"

using namespace std;

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ P R O T O T I P O S   D E   F U N C I O N E S -----------------
// ======================================================================

int UT_GetStatistics (void);

int UT_GetHWAcqMode (int ch);

int UT_GetHWRFFilterCoefficients (vector<short int> &cofficients, int ch);

int UT_GetSWRFFilterCoefficients (vector<float> &cofficients, int ch);

int UT_GetSWRFFilterCoefficientsFFT (vector<float> &cofficients_fft, int ch);

float UT_GetSWRFFilterFactor (int ch);

int UT_GetSWRFFilterEnable (int ch);

float UT_GetSWRFFilterLow (int ch);

float UT_GetSWRFFilterHigh (int ch);


float UT_GetHWGain (int ch);



int UT_GetBufferScanEnabled (void);

CPtr *UT_GetPtrBufferBScanFFTData_Magnitude (int ch);

int UT_GetBufferBScanFFTData_Magnitude (  short int *data,
                                          unsigned long size_data,
                                          unsigned long *n_data,
                                          int ch);

CPtr *UT_GetPtrBufferAScanFFTData_Magnitude (unsigned long index_trg, int ch);

//CPtr *UT_GetPtrBufferBScanFFTData_Phase (int ch);

CPtr *UT_GetPtrBufferAScanFFTData_Phase (unsigned long index_trg, int ch);

short int UT_GetPtrBufferCScanFFTData_Magnitude (unsigned long index_aux, unsigned long index_trg, int ch);

//CPtr *UT_GetPtrBufferCScanFFTData_Magnitude (int ch);

short int UT_GetPtrBufferCScanFFTData_Phase (unsigned long index_aux, unsigned long index_trg, int ch);

CPtr *UT_GetPtrBufferCScanFFTData_Phase (int ch);

short int UT_GetPtrBufferCScanFFTData_FrequencyPosition (   unsigned long index_aux,
                                                            unsigned long index_trg,
                                                            int ch);
float UT_GetPtrBufferCScanFFTData_Frequency (   unsigned long index_aux,
                                                unsigned long index_trg,
                                                int ch);
CPtr *UT_GetPtrBufferCScanFFTData_FrequencyPosition(int ch);

float UT_GetPtrBufferCScanFFTData_IndexMax (unsigned long index_aux, unsigned long index_trg, int ch);

CPtr *UT_GetPtrBufferScanLastFFTData_Magnitude (   unsigned long *index_trigger,
                                                   unsigned long *index_auxiliar,
                                                   unsigned int *index_frequency_max,
                                                   float *main_frequency,
                                                   int ch);

int UT_GetBufferScanLastFFTData_Magnitude (  short int *data,
                                             unsigned long size_data,
                                             unsigned long *n_data,
                                             unsigned long *index_trigger,
                                             unsigned long *index_auxiliar,
                                             unsigned int *index_frequency_max,
                                             float *main_frequency,
                                             int id_vch);

CPtr *UT_GetPtrBufferScanLastFFTData_Phase ( unsigned long *index_trigger,
                                             unsigned long *index_auxiliar,
                                             unsigned int *index_frequency_max,
                                             float *main_frequency,
                                             int id_vch);

int UT_GetBufferScanLastFFTData_Phase (   short int *data,
                                          unsigned long size_data,
                                          unsigned long *n_data,
                                          unsigned long *index_trigger,
                                          unsigned long *index_auxiliar,
                                          unsigned int *index_frequency_max,
                                          float *main_frequency,
                                          int id_vch);

vector<float> UT_GetFFTFrequencyValues(int ch);

long UT_GetBufferScanLastEncoder (int id_encoder, unsigned long *index_trg=NULL, unsigned long *index_aux=NULL);

CPtr *UT_GetPtrBufferScanSWGate_PeakADValue (int gate, int id_vch);

CPtr *UT_GetPtrBufferScanSWGate_PositionSample (int gate, int ch);

unsigned int UT_GetFFTGateStart(int ch);

unsigned int UT_GetFFTGateEnd(int ch);

float UT_GetFFTGateStartFrequency(int ch);

float UT_GetFFTGateWidthFrequency(int ch);

float UT_GetFFTGateEndFrequency(int ch);

unsigned long UT_GetFFTPointsNumber(int ch);

float UT_GetFFTFrequencyResolution(int ch);

int UT_GetFFTSignalType(int ch);

int UT_GetEnabled_FFT(int ch);

unsigned long UT_GetAuxiliarScanLineSelected(int ch);

unsigned short UT_GetLastAcqCounter (int id_vch);

unsigned long UT_GetMemory_DSPDataChannel(void);

bool UT_GetSelectAcquisitionData_AScan (void);

bool UT_GetSelectLogData_HWCircularBuffer (void);

bool UT_GetSelectLogData_AcqBufferCounter (void);

bool UT_GetSelectLogData_AcqEncoder (void);

bool UT_GetSelectLogData_AcqBufferSize (void);

bool UT_GetSelectLogData_AcqBufferNumber (void);

bool UT_GetSelectLogData_GetBufferCounter (void);


unsigned long UT_GetFullMemoryTimes(void);

int UT_GetBufferScanFreeMemory ( unsigned short *ptr_free_memory,
                                 unsigned long index_trigger,
                                 unsigned long index_auxiliar);

int UT_GetAppEndScan(void);

int UT_GetLogHWDynamicRange(float *data, int ch);

int UT_GetBufferEncoder (long *data, unsigned long size_data, int ch);

int UT_GetBufferPartialCScanSWGate_PeakADValue ( short int *data,
                                          unsigned long size_data,
                                          unsigned long *n_data,
                                          int gate,
                                          int ch,
                                          int index_auxiliar);


int UT_GetEncoderAuxiliarScanResolutionSteps (void);


int UT_GetAuxliarIndexLast (int ch);

//int UT_GetEncoderStep(vector<uint32>& encoder_index);
int UT_GetEncoderStep(uint32 encoder_index);

int UT_GetEncoderStepTableEnabled(void);

#endif
