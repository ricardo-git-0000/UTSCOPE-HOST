#ifndef c_xml_speckleH
#define c_xml_speckleH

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

#define eFIRCompounding				"FIR_Compounding"
#define eFIR						"FIR"
#define eHILBERT					"HILBERT"

#define pNameFIRCoefficients		"Coefficients"
#define pNameFIRFactor				"Factor"
#define pNameFIRLowFrequency		"Low Frequency"
#define pNameFIRHighFrequency		"High Frequency"
#define pNameFIRCoeficcientsNumber	"Coeficcients Number"
#define pNameFIRWeightingFactor		"Weighting Factor"
#define pNameLogarithmic			"Logarithmic Enabled"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S
// =============================================================================

typedef struct TXML_SPECKLE
{
	vector<float> coefficients;
	CXMLParameter<float> factor;
	CXMLParameter<float> low_frequency;
	CXMLParameter<float> high_frequency;
	CXMLParameter<int> n_coefficients;
	CXMLParameter<float> weighting_factor;
} TXML_SPECKLE;

// _____________________________________________________________________________
// ------ CXML_SPECKLE class
// _____________________________________________________________________________
// =============================================================================
class CXML_SPECKLE : public CXML
{
private:

	vector<TXML_SPECKLE> fir_;
	TXML_SPECKLE hilbert_;
	CXMLParameter<int> n_coefficients_;
	CXMLParameter<bool> logarithmic_enabled_;
	int error_;

	int GetData(void);
	int ResetData(TXML_SPECKLE* data);

public:

	CXML_SPECKLE(string file_name);
   ~CXML_SPECKLE() {};

   int FiltersNumber(void) { return (int)fir_.size(); }
   float Factor(int id_fir) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir].factor.Value() : 0; }
   float LowFrequency(int id_fir) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir].low_frequency.Value() : 0; }
   float HighFrequency(int id_fir) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir].high_frequency.Value() : 0; }
   float WeightingFactor(int id_fir) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir].weighting_factor.Value() : 1; }
   int CoefficientsNumber(int id_fir) { return id_fir >= 0 && id_fir < fir_.size() ? fir_[id_fir].n_coefficients.Value() : 0; }
   int Coefficients(vector<float>& coefficients, int id_fir);
   bool LogarithmicEnabled(void) { return logarithmic_enabled_.Value(); }
   int Hilbert(vector<float>& coefficients);
   int CoefficientsNumber(void) { return n_coefficients_.Value(); }
};

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#endif
