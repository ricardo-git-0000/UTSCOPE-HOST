#ifndef c_dsp_waveletH
#define c_dsp_waveletH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <vector>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "t_vch_data.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ CDSP_WAVELET class
// _____________________________________________________________________________
// =============================================================================

class CDSP_WAVELET
{
private:

	T_VCH_ConfigData *vch_;
	vector<T_FIR_SPECKLE*> fir_;
	vector<float> hilbert_;
	vector<vector<short int> > swap_fir_;
	vector<long> swap_mean_;
	unsigned long n_data_;
	int n_coefficients_;

	void Clear(void);

	void invspec(vector<float> &coefficients);

	void band_pass(float low_frequency, float high_frequency, vector<float>& coefficients);

	void low_pass(float cutoff_frequency, vector<float>& coefficients);

	float get_filter(float low_frequency, float high_frequency, vector<float>& coefficients, vector<float>& fft);

protected:

public:

   bool enabled_;

   CDSP_WAVELET (T_VCH_ConfigData *vch);

   ~CDSP_WAVELET();

   bool Enabled(void) { return enabled_; }

   void Enabled(bool data) { enabled_ = data; }

   float GetLowFrequency(int id_fir = 0) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir]->low_frequency : -1; }
   
   float GetHighFrequency(int id_fir = 0) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir]->high_frequency : -1; }

   int Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan);

   void PrintFile(char* file);

   int Set(char* file);
};

#endif
