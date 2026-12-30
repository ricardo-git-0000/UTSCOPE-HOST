#ifndef c_dsp_tgc_oldH
#define c_dsp_tgc_oldH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_tgc.h"
#include "t_vch_data.h"

// _____________________________________________________________________________
// ------ CDSP_TGC class
// _____________________________________________________________________________
// =============================================================================

class CDSP_TGC_OLD
{
private:

   int id_vch_;
   int acq_mode_;
   bool save_data_;
   bool update_scan_data_;
   vector<int> linked_tgc_start_sample_;
   vector<float> gain_lin_interpolated_;

protected:

public:

   bool enabled_;

   CDSP_TGC_OLD(int id_vch);

   ~CDSP_TGC_OLD();

   bool Enabled(void) {return enabled_;}

   int UpdateConfig (void);

   int Release (void);

   int Get (short int *data, unsigned long n_data);

   int Get (short int *data_in, unsigned long n_data_in, short int *data_out, unsigned long n_data_out);
};

#endif
