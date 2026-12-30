#ifndef c_dsp_tgcH
#define c_dsp_tgcH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_tgc.h"
#include "t_vch_data.h"
#include "c_buffer_ptr.h"

// _____________________________________________________________________________
// ------ CDSP_TGC class
// _____________________________________________________________________________
// =============================================================================

class CDSP_TGC
{
private:

   T_VCH_ConfigData *vch_;
   int tgc_start_sample_;
   int tgc_end_sample_;
   vector<int> linked_tgc_start_sample_;
   vector<float> gain_lin_interpolated_;

protected:

public:

   bool enabled_;

   CDSP_TGC (T_VCH_ConfigData *vch);

   ~CDSP_TGC();

   void SetVCHConfig(T_VCH_ConfigData* vch);

   bool Enabled(void) {return enabled_;}

   int UpdateConfig (void);

   int Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan);
               //unsigned long index_trg,
               //unsigned long index_aux,
               //int* signal_end,
               //unsigned int* progress_trigger);

   int Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples);

   short int GetPeak(short int data_in, int position);
};

#endif
