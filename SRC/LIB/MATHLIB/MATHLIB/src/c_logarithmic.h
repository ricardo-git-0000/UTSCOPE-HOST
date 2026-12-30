#ifndef c_logarithmicH
#define c_logarithmicH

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

#define ST_MIN_DynamicRange   -96

// _____________________________________________________________________________
// ------ D A T A   T Y P E S
// =============================================================================

using namespace std;

// _____________________________________________________________________________
// ------ C_Logarithmic class
// _____________________________________________________________________________
// =============================================================================
class C_Logarithmic
{
private:

   //vector<short int> conversion_table_;
   short int *conversion_table_;
   int linear_range_;
   float dynamic_range_;
   float factor_;

protected:

public:

   bool enabled_;

   C_Logarithmic::C_Logarithmic(int linear_range);
   C_Logarithmic::~C_Logarithmic();
   bool Enabled(void) {return enabled_;}
   void Enabled(bool data);
   int SetDynamicRange(float data);
   float GetDynamicRange(void) {return dynamic_range_;}
   int SetLinearRange(int data);
   int GetLinearRange(void) { return linear_range_; }
   //int Get(float* ptr_data_in, float* ptr_data_out, unsigned long n_data);
   int Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_data);
   //double Get(float data);
};

#endif
