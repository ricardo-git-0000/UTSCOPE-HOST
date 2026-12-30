//---------------------------------------------------------------------------
#ifndef hwdsc_rangeH
#define hwdsc_rangeH
//---------------------------------------------------------------------------

#include "hwdsc_reg_ch.h"

#define DSC_MIN_STD_FIRFilter_Frequency   0.  // MHz
#define DSC_MAX_STD_FIRFilter_Frequency   30. // MHz

#define DSC_MIN_LF_FIRFilter_Frequency    0.  // MHz
#define DSC_MAX_LF_FIRFilter_Frequency    3.  // MHz

#define DSC_MIN_PRF    Round32((float)1000000. * (float)PRESCALER_TRIGGER_PERIOD / (float)MAX_rgTRIGGER_CTRL_TRIGGER_PERIOD) / (float)1000. // KHz
#define DSC_MAX_PRF    120. // KHz

#define DSC_MAX_DecimationFactor       MAX_rgACQ_CTRL_DECIMATE_FACTOR + 1
#define DSC_MIN_STD_DecimationFactor   MIN_rgACQ_CTRL_DECIMATE_FACTOR + 1
#define DSC_MAX_STD_DecimationFactor   20

#define DSC_MIN_LF_DecimationFactor    5
#define DSC_MAX_LF_DecimationFactor    200

#define DSC_MIN_STD_PulseWidth   20    // 85 ns Versión anterior a HWv0.1.8
                                       // 20 ns Versión igual y posterior a HWv0.1.8
#define DSC_MAX_STD_PulseWidth   1000 // ns

#define DSC_MIN_LF_PulseWidth    85//60 // ns
#define DSC_MAX_LF_PulseWidth    25000 // ns

float DSC_RangeMaxRFFilter (void);

float DSC_RangeMinRFFilter (void);

int DSC_RangeMaxDecimationFactor (void);

int DSC_RangeMinDecimationFactor (void);

float DSC_RangeMaxSamplingFrequency (void);

float DSC_RangeMinSamplingFrequency (void);

float DSC_RangeMaxPulseWidth (void);

float DSC_RangeMinPulseWidth (void);

#endif
