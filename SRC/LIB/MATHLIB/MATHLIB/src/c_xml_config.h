#ifndef c_xml_configH
#define c_xml_configH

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

#define MATH_FILE_CONFIG_DEFAULT		"MATHLIB.XML"

#define eMathLib_Config					"MathLib_Config"

#define pNameARMA_MAT_PREALLOC			"ARMA_MAT_PREALLOC"
#define pNameARMA_OPENMP_THRESHOLD		"ARMA_OPENMP_THRESHOLD"
#define pNameARMA_OPENMP_THREADS		"ARMA_OPENMP_THREADS"
#define pNameARMA_WARN_LEVEL			"ARMA_WARN_LEVEL"
#define pNameARMA_OPTIMISE_BAND			"ARMA_OPTIMISE_BAND"
#define pNameARMA_OPTIMISE_SYM			"ARMA_OPTIMISE_SYM"
#define pNameARMA_OPTIMISE_INVEXPR		"ARMA_OPTIMISE_INVEXPR"
#define pNameARMA_CHECK_CONFORMANCE		"ARMA_CHECK_CONFORMANCE"
#define pNameARMA_CHECK_NONFINITE		"ARMA_CHECK_NONFINITE"
#define pNameARMA_USE_LAPACK			"ARMA_USE_LAPACK"
#define pNameARMA_USE_BLAS				"ARMA_USE_BLAS"
#define pNameARMA_USE_NEWARP			"ARMA_USE_NEWARP"
#define pNameARMA_USE_ARPACK			"ARMA_USE_ARPACK"
#define pNameARMA_USE_SUPERLU			"ARMA_USE_SUPERLU"
#define pNameARMA_USE_HDF5				"ARMA_USE_HDF5"
#define pNameARMA_USE_STD_MUTEX			"ARMA_USE_STD_MUTEX"
#define pNameARMA_USE_OPENMP			"ARMA_USE_OPENMP"
#define pNameARMA_USE_FFTW3				"ARMA_USE_FFTW3"
#define pNameARMA_64BIT_WORD			"ARMA_64BIT_WORD"
#define pNameARMA_SUPERLU_INCLUDE_DIR	"ARMA_SUPERLU_INCLUDE_DIR"


// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S
// =============================================================================

typedef struct TXML_Config
{
	CXMLParameter<int> def_ARMA_MAT_PREALLOC;
	CXMLParameter<int> def_ARMA_OPENMP_THRESHOLD;
	CXMLParameter<int> def_ARMA_OPENMP_THREADS;
	CXMLParameter<int> def_ARMA_WARN_LEVEL;
	CXMLParameter<bool> def_ARMA_OPTIMISE_BAND;
	CXMLParameter<bool> def_ARMA_OPTIMISE_SYM;
	CXMLParameter<bool> def_ARMA_OPTIMISE_INVEXPR;
	CXMLParameter<bool> def_ARMA_CHECK_CONFORMANCE;
	CXMLParameter<bool> def_ARMA_CHECK_NONFINITE;
	CXMLParameter<bool> def_ARMA_USE_LAPACK;
	CXMLParameter<bool> def_ARMA_USE_BLAS;
	CXMLParameter<bool> def_ARMA_USE_ATLAS;
	CXMLParameter<bool> def_ARMA_USE_NEWARP;
	CXMLParameter<bool> def_ARMA_USE_ARPACK;
	CXMLParameter<bool> def_ARMA_USE_SUPERLU;
	CXMLParameter<bool> def_ARMA_USE_HDF5;
	CXMLParameter<bool> def_ARMA_USE_STD_MUTEX;
	CXMLParameter<bool> def_ARMA_USE_OPENMP;
	CXMLParameter<bool> def_ARMA_USE_FFTW3;
	CXMLParameter<bool> def_ARMA_64BIT_WORD;
	CXMLParameter<string> def_ARMA_SUPERLU_INCLUDE_DIR;
} TXML_Config;

// _____________________________________________________________________________
// ------ CXML_Config class
// _____________________________________________________________________________
// =============================================================================
class CXML_Config : public CXML
{
private:

	int error_;
	TXML_Config config_;

	int GetData(void);
	int ResetData(TXML_Config* data);

public:

	CXML_Config(string file_name);
	~CXML_Config() {};
	int LoadConfig(string file_name);
};

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#endif
