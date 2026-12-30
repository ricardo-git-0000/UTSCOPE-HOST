#ifndef c_waveletH
#define c_waveletH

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

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef struct T_FIR_WAVELET
{
	float low_frequency;
	float high_frequency;
	float factor;
	vec out;
	vec coefficients;
	vec fft;
	int n_fft_points;
	float fft_max;
	unsigned int index_fft_max;
	int n_coefficients;
	float weighting_factor;
	int offset_fir_start;
	int offset_fir_end;
} T_FIR_WAVELET;

// _____________________________________________________________________________
// ------ C_Wavelet class
// _____________________________________________________________________________
// =============================================================================

class C_Wavelet
{
private:

	const int _numberOfLevels = 5;
	const int _lengthFilter = 10;

	const arma::vec _loFilterDefault =
	{
		0.0023587139692000242,
		-0.0088959350509300907,
		-0.0044134000543300453,
		0.054851329321080562,
		-0.022800565942050228,
		-0.17132835769133176,
		0.097883480673751008,
		0.51216347213016522,
		0.42697177135271441,
		0.11320949129173116
	};

	const arma::vec _hiFilterDefault =
	{
		-0.11320949129173116,
		0.42697177135271441,
		-0.51216347213016522,
		0.097883480673751008,
		0.17132835769133176,
		-0.022800565942050228,
		-0.054851329321080562,
		-0.0044134000543300453,
		0.0088959350509300907,
		0.0023587139692000242
	};

	const arma::vec _compressionThresholdsDefault = { 3.936e+04, 2061.0, 2061.0, 3.936e+04, 3.936e+04 };

	arma::vec _compressionThresholds;
	arma::vec _loFilter;
	arma::vec _hiFilter;
	std::vector<arma::vec> _lowMODWT;
	std::vector<arma::vec> _highMODWT;
	std::vector<arma::vec> _lowIMODWT;
	std::vector<arma::vec> _highIMODWT;
	std::vector<double> _thresholds;
	T_FIR_WAVELET fir_after_;
	T_FIR_WAVELET fir_before_;
	bool enabled_;
	bool hilbert_enabled_;
	vec hilbert_;
	//vec arma_in_;
	unsigned long n_data_;
	float sampling_frequency_;
	//short max_signal_;	
	float gain_after_;
	float gain_before_;
	int offset_hilbert_start_;
	int offset_hilbert_end_;
	bool logarirthmic_enabled_;

	void Clear(void);

	void invspec(vector<float> &coefficients);

	void band_pass(float low_frequency, float high_frequency, vector<float>& coefficients);

	void low_pass(float cutoff_frequency, vector<float>& coefficients);

	float get_filter(float low_frequency, float high_frequency, vector<float>& coefficients, vector<float>& fft);

	void PrintFile(char* file);

	DWORD Thread_Function(int id_fir, C_Logarithmic *logarithmic);

	arma::vec dilata_filtro(const arma::vec& h, int paso);

	arma::vec conv_circular(const arma::vec& x, const arma::vec& h, int N);

	arma::vec conv_circular_adjoint(const arma::vec& x, const arma::vec& h, int N);

	arma::vec Wavelet_db5_conv(const arma::vec& signal_in);

	//arma::vec Wavelet_db5_conv_opt(const arma::vec& signal_in);

	arma::vec conv_circular_modwt(
		const arma::vec& x,
		const arma::vec& h,
		arma::uword step);

	void conv_circular_modwt(
		const arma::vec& x,
		const arma::vec& h,
		arma::uword step,
		arma::vec& y);

	arma::vec conv_circular_adjoint_modwt(
		const arma::vec& x,
		const arma::vec& h,
		arma::uword step);

	void conv_circular_adjoint_modwt(
		const arma::vec& x,
		const arma::vec& h,
		arma::uword step,
		arma::vec& y);

protected:

public:

   C_Wavelet();

   ~C_Wavelet();

   int Set(char* file, float sampling_frequency);

   int Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan, bool save);

   int Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_data);

   void HilbertEnabled(bool data) { hilbert_enabled_ = data; }

   bool HilbertEnabled(void) { return hilbert_enabled_; }

   bool LogarithmicEnabled(void) { return logarirthmic_enabled_; }

   bool Enabled(void) { return enabled_; }

   void Enabled(bool data) { enabled_ = data; }
};

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

#endif
