#ifndef ut_rangeH
#define ut_rangeH

#define MAX_TGC_GAIN	100
#define MIN_TGC_GAIN	0
#define SIZE_MEM_GAN 2048

float UT_RangeMaxClockFrequency (void);

int UT_RangeMinFFTSignalAmplitude (void);

int UT_RangeMaxFFTSignalAmplitude (void);

float UT_RangeMaxFFTFrequency (int ch);

float UT_RangeMinFFTFrequency (int ch);

float UT_RangeMinDynamicRange(void);

float UT_RangeTGCMaxGain (void);

float UT_RangeTGCMinGain (void);

int UT_RangeMaxTGCSize (void);

int UT_CheckAcqTime(int ch, int* code_limit = NULL, float* max_acq_time = NULL);

#endif
