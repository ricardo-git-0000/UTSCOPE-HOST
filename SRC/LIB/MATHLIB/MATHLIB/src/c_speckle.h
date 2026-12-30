#ifndef c_speckleH
#define c_speckleH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#define NOMINMAX
#include <windows.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_logarithmic.h"

using namespace std;
using namespace arma;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define BASE_N_FIR_CPB			63 //!< Número de coeficientes del filtro pasa banda

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================
 
typedef struct T_ThreadParameter {
	int id;
	void* ptr;
	void* logarithmic;
} T_ThreadParameter;

typedef struct T_FIR_SPECKLE
{
	float low_frequency;
	float high_frequency;
	float factor;
	fvec out;
	fvec coefficients;
	fvec fft;
	int n_fft_points;
	float fft_max;
	unsigned int index_fft_max;
	int n_coefficients;
	float weighting_factor;
	T_ThreadParameter* ptr_thread_parameter;
	HANDLE thread;
} T_FIR_SPECKLE;

// _____________________________________________________________________________
// ------ C_Speckle class
// _____________________________________________________________________________
// =============================================================================

class C_Speckle
{
private:

	bool enabled_;
	vector<T_FIR_SPECKLE*> fir_;
	fvec hilbert_;
	fvec arma_in_;
	fmat mean_;
	unsigned long n_data_;
	float sampling_frequency_;
	short max_signal_;
	int n_coefficients_;
	int offset_fir_start_;
	int offset_hilbert_start_;
	int offset_fir_end_;
	int offset_hilbert_end_;
	bool logarirthmic_enabled_;

	void Clear(void);

	void invspec(vector<float> &coefficients);

	void band_pass(float low_frequency, float high_frequency, vector<float>& coefficients);

	void low_pass(float cutoff_frequency, vector<float>& coefficients);

	float get_filter(float low_frequency, float high_frequency, vector<float>& coefficients, vector<float>& fft);

	void PrintFile(char* file);

	DWORD Thread_Function(int id_fir, C_Logarithmic *logarithmic);

protected:

public:

   C_Speckle (char* file, float sampling_frequency, short max_signal);

   ~C_Speckle();

   float GetLowFrequency(int id_fir = 0) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir]->low_frequency : -1; }
   
   float GetHighFrequency(int id_fir = 0) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir]->high_frequency : -1; }

   int Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan, C_Logarithmic *logarithmic, bool multithread = true);

   int Set(char* file, float sampling_frequency, short max_signal);

   bool LogarithmicEnabled(void) { return logarirthmic_enabled_; }

   bool Enabled(void) { return enabled_; }

   void Enabled(bool data) { enabled_ = data; }
};

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

#endif
