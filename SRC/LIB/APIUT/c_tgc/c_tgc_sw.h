#ifndef c_tgc_swH
#define c_tgc_swH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <io.h>
#include <cstring>
#include <fstream>
#include <iostream>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_tgc_sw.h"
#include "c_tgc_sw_config.h"
#include "c_tgc.h"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ CTGC_SW class
// _____________________________________________________________________________
// =============================================================================

class CTGC_SW : public CTGC
{
private:

   T_TGC_SW_LoadConfig load_cfg_;

   // c_tgc_sw_config.cpp ______________________________________________________

   int DecoFileVersion (   AnsiString version_file,
                           unsigned short *field_1,
                           unsigned short *field_2,
                           unsigned short *field_3,
                           unsigned short *field_4);

   int LoadConfigData (fstream &f);

   // --------------------------------------------------------------------------

protected:

public:

   float hw_offset_db_gain_;
   float hw_offset_lin_gain_;
   //bool enabled_;

   CTGC_SW (float min_gain, float max_gain, int ch);

   ~CTGC_SW();

   //void Enabled (bool data) {enabled_ = data;}

   //bool Enabled (void) {return enabled_;}

   int SetAcquisition (float acq_start_time, float acq_end_time, unsigned short n_samples);

   int GetLinearGainInterpolated (  vector<float> &tgc,
                                    int *tgc_start_sample=NULL,
                                    int *tgc_end_sample=NULL,
                                    float *hw_offset_lin_gain=NULL);

   int SetSlope ( float start_point_time,
                  float start_gain,
                  float end_gain,
                  float width_time,
                  float slope);

//   float *GetPtrdBGain (int *n_points, float *hw_offset_db_gain);

//   float GetdBHwGain (void) {return hw_offset_db_gain_;}

   // c_tgc_sw_config.cpp ______________________________________________________

   int CopyConfig (CTGC_SW *tgc);

   int SetConfig (void);

   int LoadFileConfig (fstream &f);

#if defined(_MSC_VER)
   int SaveFileConfig_v0 (TFileStream ^f);
   int SaveFileConfig(fstream &f);
#else
   int SaveFileConfig (TFileStream *f);
#endif
   void PrintFileConfig (FILE *f);

};

#endif
