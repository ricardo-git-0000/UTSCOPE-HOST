#ifndef c_dsp_speckleH
#define c_dsp_speckleH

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

#define SPECKLE_N_FIR_CPB			63 //!< Número de coeficientes del filtro pasa banda

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef struct T_FIR_SPECKLE
{
	float low_frequency;
	float high_frequency;
	float factor;
	vector<float> coefficients;
	vector<float> fft;
	int n_coefficients;
	float weighting_factor;
} T_FIR_SPECKLE;

// _____________________________________________________________________________
// ------ CDSP_SPECKLE class
// _____________________________________________________________________________
// =============================================================================

class CDSP_SPECKLE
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

   CDSP_SPECKLE (T_VCH_ConfigData *vch, int n_coefficients = SPECKLE_N_FIR_CPB, int n_filters = 1);

   ~CDSP_SPECKLE();

   bool Enabled(void) { return enabled_; }

   void Enabled(bool data) { enabled_ = data; }

   float GetLowFrequency(int id_fir = 0) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir]->low_frequency : -1; }
   
   float GetHighFrequency(int id_fir = 0) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir]->high_frequency : -1; }

   int Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan);

   void PrintFile(char* file);

   int Set(char* file);
};

#endif
