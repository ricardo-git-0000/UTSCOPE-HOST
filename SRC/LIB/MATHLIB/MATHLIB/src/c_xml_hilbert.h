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

#define eHILBERT					"HILBERT"
#define pNameHILBERTCoefficients	"Coefficients"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S
// =============================================================================

// _____________________________________________________________________________
// ------ CXML_HILBERT class
// _____________________________________________________________________________
// =============================================================================
class CXML_HILBERT : public CXML
{
private:

	vector<float> hilbert_;

	int error_;

	int GetData(void);

public:

	CXML_HILBERT(string file_name);
	CXML_HILBERT();
	~CXML_HILBERT() {};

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
