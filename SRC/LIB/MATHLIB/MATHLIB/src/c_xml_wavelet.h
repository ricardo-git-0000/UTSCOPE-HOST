#ifndef c_xml_waveletH
#define c_xml_waveletH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <vector>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "pugixml.hpp"
#include "cxml.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define eWAVELET					"WAVELET"
#define eAfterFIR					"After_FIR"
#define eBeforeFIR					"Before_FIR"
#define eHILBERT					"HILBERT"
#define eWAVELET_db5				"Wavelet_db5"

#define pNameAfterFIREnabled		"After FIR Enabled"
#define pNameBeforeFIREnabled		"Before FIR Enabled"
#define pNameFIRCoefficients		"Coefficients"
#define pNameFIRFactor				"Factor"
#define pNameFIRLowFrequency		"Low Frequency"
#define pNameFIRHighFrequency		"High Frequency"
#define pNameFIRCoeficcientsNumber	"Coeficcients Number"
#define pNameFIRWeightingFactor		"Weighting Factor"
#define pNameLogarithmic			"Logarithmic Enabled"
#define pNameHilbertEnabled			"Hilbert Enabled"
#define pNameAfterGain_dB			"After Gain [dB]"
#define pNameBeforeGain_dB			"Before Gain [dB]"
#define pNameLowWavelet_db5			"Low Wavelet db5"
#define pNameHighWavelet_db5		"High Wavelet db5"
#define pNameThresholdsWavelet_db5		"Thresholds Wavelet db5"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S
// =============================================================================

typedef struct TXML_WAVELET
{
	vector<float> coefficients;
	CXMLParameter<float> factor;
	CXMLParameter<float> low_frequency;
	CXMLParameter<float> high_frequency;
	CXMLParameter<int> n_coefficients;
	CXMLParameter<float> weighting_factor;
} TXML_WAVELET;

typedef struct TXML_WAVELET_db5
{
	vector<double> lowFilter;
	vector<double> highFilter;
	vector<double> thresholds;
} TXML_WAVELET_db5;

// _____________________________________________________________________________
// ------ CXML_WAVELET class
// _____________________________________________________________________________
// =============================================================================
class CXML_WAVELET : public CXML
{
private:

	TXML_WAVELET fir_after_;
	TXML_WAVELET fir_before_;
	TXML_WAVELET_db5 db5_;
	//TXML_WAVELET hilbert_;
	vector<float> hilbert_;
	//CXMLParameter<int> n_coefficients_;
	CXMLParameter<bool> logarithmic_enabled_;
	CXMLParameter<bool> fir_enabled_after_;
	CXMLParameter<bool> fir_enabled_before_;
	CXMLParameter<bool> hilbert_enabled_;
	CXMLParameter<float> gain_db_after_;
	CXMLParameter<float> gain_db_before_;
	int error_;

	int GetData(void);
	int ResetData(TXML_WAVELET* data);

public:

	CXML_WAVELET(string file_name);
	CXML_WAVELET();
	~CXML_WAVELET() {};

	bool AfterFIR_Enabled(void) { return fir_enabled_after_.Value(); }
	float AfterFIR_Factor(void) { return fir_after_.factor.Value(); }
	float AfterFIR_LowFrequency(void) { return fir_after_.low_frequency.Value(); }
	float AfterFIR_HighFrequency(void) { return fir_after_.high_frequency.Value(); }
	float AfterFIR_WeightingFactor(void) { return fir_after_.weighting_factor.Value(); }
	int AfterFIR_CoefficientsNumber() { return fir_after_.n_coefficients.Value(); }

	bool BeforeFIR_Enabled(void) { return fir_enabled_before_.Value(); }
	float BeforeFIR_Factor(void) { return fir_before_.factor.Value(); }
	float BeforeFIR_LowFrequency(void) { return fir_before_.low_frequency.Value(); }
	float BeforeFIR_HighFrequency(void) { return fir_before_.high_frequency.Value(); }
	float BeforeFIR_WeightingFactor(void) { return fir_before_.weighting_factor.Value(); }
	int BeforeFIR_CoefficientsNumber() { return fir_before_.n_coefficients.Value(); }

	bool LogarithmicEnabled(void) { return logarithmic_enabled_.Value(); }
	float AfterGain_dB(void) { return gain_db_after_.Value(); }
	float BeforeGain_dB(void) { return gain_db_before_.Value(); }
	int SizeWaveletFilters(void) { return db5_.lowFilter.size() == db5_.highFilter.size() ? db5_.highFilter.size() : 0; }
	int SizeWaveletThresholds(void) { return db5_.thresholds.size(); }
	vector<double> WaveletLowFilters(void) { return db5_.lowFilter; }
	vector<double> WaveletHighFilters(void) { return db5_.highFilter; }
	vector<double> WaveletThresholds(void) { return db5_.thresholds; }
	//template<typename T>
	//int Hilbert(vector<T>& coefficients);
	//int CoefficientsNumber(void) { return n_coefficients_.Value(); }

	template<typename T>
	int AfterFIR_Coefficients(vector<T>& coefficients)
	{
		if (fir_after_.coefficients.size() > 0)
		{
			coefficients.assign(fir_after_.coefficients.begin(), fir_after_.coefficients.end());
			return (int)coefficients.size();
		}
		return 0;
	}

	template<typename T>
	int BeforeFIR_Coefficients(vector<T>& coefficients)
	{
		if (fir_before_.coefficients.size() > 0)
		{
			coefficients.assign(fir_before_.coefficients.begin(), fir_before_.coefficients.end());
			return (int)coefficients.size();
		}
		return 0;
	}

	template<typename T>
	int Hilbert(vector<T>& coefficients)
	{
		if (hilbert_.size() > 0) coefficients.assign(hilbert_.begin(), hilbert_.end());
		else coefficients.clear();
		return (int)coefficients.size();
	}
};

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#endif
