#ifndef c_tgc_hwH
#define c_tgc_hwH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_tgc.h"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef struct T_TGC_DIFRASCOPE_Config {
   vector<unsigned char> gain_register;
   uint32 atce;
   uint32 atc_step_time;
//   uint32 atc_addr_start;
//   uint32 atc_addr_end;
   uint32 atc_static_steps;
   uint32 static_analog_gain;
   uint32 static_digital_gain;
   float pclk;
} T_TGC_DIFRASCOPE_Config;

// _____________________________________________________________________________
// ------ CTGC_HW class
// _____________________________________________________________________________
// =============================================================================
class CTGC_HW : public CTGC
{
private:

   T_TGC_DIFRASCOPE_Config cfg_;
   vector<float> hw_time_;
   float offset_analog_start_steps_;
   float offset_digital_start_steps_;
   int ch_;

public:

   CTGC_HW (   float min_gain,
               float max_gain,
               float time_step_min,
               float time_step_max,
               float time_step,
               int max_point,
               int ch);

   ~CTGC_HW();

   void Clear(void);

   int HardwareConfig (void);

   int GetHardwareConfig (void);

   //int PrintFile (char *file=NULL);

   //int SaveConfig (FILE *f);

   //int LoadConfig (FILE *f);

   int Enabled (bool data);

   int Reset (float gain);

   int Set(void);

   int Set (float *tgc_time, float *tgc_gain, unsigned short n_points);

   int SetOffsetGain (float data);

   int SetSlope ( float start_point_time,
                  float start_gain,
                  float end_gain,
                  float width_time,
                  float slope);

   int SetAttenuationCoefficient (float start_point_time, float start_gain, float attn_coefficient);

   int SetPoint (float time, float gain, int point);

   int AddPoint(float time, float gain);

   int AddPoint(int point);

   int DeletePoint(int point);

   int SetExtended (bool extended_start, bool extended_end);

   int SetSlopeExtendedStartGain (int data);

   int SetSlopeExtendedEndGain (int data);

   int SetAcqTime (float acq_start_time, float acq_end_time);

   int SetConfigType(int data);

   void PrintFileConfig (FILE *f);

   float *GetPtrStepsTime (int *n_points);

   int CopyConfig (CTGC *src);
};

#endif
