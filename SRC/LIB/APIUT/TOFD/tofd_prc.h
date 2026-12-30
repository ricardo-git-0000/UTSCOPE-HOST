#ifndef tofd_prcH
#define tofd_prcH

#define LWS_FIRST_MIN_AVR	0
#define LWS_FIRST_MAX_AVR	1
#define LWS_FIRST_MAX		2
#define LWS_FIRST_MIN		3

#define ST_FIND_PEAK			0
#define ST_POS					1
#define ST_POS_ZERO			2
#define ST_NEG					3
#define ST_NEG_ZERO			4

#include <vector.h>

using namespace std;

/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetSpatialResolution (	int sample,
										float velocity,
										float sampling_frequency,
                        		float delay,
										float pcs,
                              float frequency);
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetDepthSample (	int sample,
								float velocity,
								float sampling_frequency,
                        float delay,
								float pcs);
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetLWDeadZone (  	float velocity,
               			float frequency,
               			float pcs);
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetBWLimit (  	float velocity,
							float frequency,
                     float pcs,
                     float thickness);
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetBWPath (    float pcs,
                     float thickness);
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
int GetLateralWaveStraightening (	short *od,
												short *lws,
                        	         int n_ascan,
                           	      int n_samples,
                              	   int type_lws,
                                 	int start_sample,
	                                 int end_sample,
   	                              int threshold);
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
int GetLinearization (	short *od,
                        short *img_red,
								vector<float> &distance,
                        int n_ascan,
                        int n_samples,
                        int start_sample,
                        float sampling_frequency,
                        float velocity,
                        float pcs,
                        float delay);

/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
int GetSAFT (	short *od,
               short *saft,
               int n_ascan,
               int n_samples,
               int n_signals,
               float velocity,
               float sampling_frequency,
               float delay,
					float scan_step,
               int range_max_signal,
               int range_min_signal,
               float threshold);
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetPCSDelayNull (	float velocity,
								float sampling_frequency,
               			int lateral_wave);
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float Delay(  	float velocity,
               float sampling_frequency,
               float pcs,
               float acq_delay,
               int lateral_wave);
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
int GetHyperbolicCursor (	int n_point,
									int sample,
                           int ascan,
									float velocity,
            					float sampling_frequency,
                           float delay,
                           float scan_step,
            					float *y,
                           float *z);
#endif
