#ifndef c_hilbertH
#define c_hilbertH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <vector>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

// _____________________________________________________________________________
// ------ D A T A   T Y P E S
// =============================================================================

using namespace std;
using namespace arma;

// _____________________________________________________________________________
// ------ C_Hilbert class
// _____________________________________________________________________________
// =============================================================================
class C_Hilbert
{
private:

	vec hilbert_;

protected:

public:

   bool enabled_;

   C_Hilbert::C_Hilbert();
   C_Hilbert::~C_Hilbert();
   bool Enabled(void) {return enabled_;}
   void Enabled(bool data) { enabled_ = data; }
   int Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan);
   void PrintFile(char* file);
   int Set(char* file);
};

#endif
