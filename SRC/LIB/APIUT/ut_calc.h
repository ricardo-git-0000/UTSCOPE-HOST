#ifndef ut_calcH
#define ut_calcH

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

#include "tad.h"

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================


int UT_CalPulseAmplitude(int data, unsigned char* n_pulses=NULL);

int UT_CalPulseAmplitudeCode(int data);

float UT_SampleTime (int ch);

float UT_SampleDistance (int ch);

short int UT_PeakPositionToSample (short int data, int ch);

int UT_LogDynamicRangeToADData_HWGate (float data, int *ad_data, int ch);

int UT_LogDynamicRangeToPercentage (float data, float *percent_data, int ch);

int UT_PercentageToLogDynamicRange (float data, float *db_data, int ch);

int UT_AutoSamplingFrequency (float probe_frequency);

int UT_AutoRFFilter (   float probe_frequency,
                        float *low_frequency,
                        float *high_frequency,
                        float bw=100);

int UT_GetRectifiedWave (short int *in_data, short int *out_data, unsigned int n_data, int ch);

int UT_DistanceToTriggerLine(float distance);
int UT_DistanceToAuxiliaryLine(float distance);


#endif
