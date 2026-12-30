// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>
#include <vector>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "armadillo"
#include "c_logarithmic.h"
#include "log.h"
#include "math_error_code.h"
#include "utils.h"

using namespace std;
using namespace arma;

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ C_Logarithmic class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
C_Logarithmic::C_Logarithmic (int linear_range)
{
   this->enabled_ = false;
   this->linear_range_ = linear_range;
   this->factor_ = (float)1 / (float)linear_range_;
   conversion_table_ = (short int *)malloc((linear_range_ + 1) * 2);
   SetDynamicRange(20 * (float)log10(factor_));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_Logarithmic::~C_Logarithmic()
{
    if (conversion_table_ != NULL) free(conversion_table_);
    conversion_table_ = NULL;
   //conversion_table_.clear();
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int C_Logarithmic::SetDynamicRange (float data)
{
int i;
float db;

   if (dynamic_range_ != data)
   {
      this->dynamic_range_ = data;
      if (this->dynamic_range_ < ST_MIN_DynamicRange)
         this->dynamic_range_ = ST_MIN_DynamicRange;
   }
   //conversion_table_.resize(linear_range_ + 1);
   conversion_table_[0] = round(dynamic_range_ * 10);
   for (i=1; i<linear_range_ + 1; i++)
   {
      db = (float)20. * (float)log10((float)i * factor_);
      if (db < dynamic_range_) db = dynamic_range_;
      conversion_table_[i] = round(db * 10);
   }
   return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_Logarithmic::SetLinearRange(int data)
{
    linear_range_ = data;
    factor_ = 1 / data;
    conversion_table_ = (short int *)realloc(conversion_table_, (linear_range_ + 1) * 2);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void C_Logarithmic::Enabled(bool data)
{
    enabled_ = data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int C_Logarithmic::Get(float* ptr_data_in, float* ptr_data_out, unsigned long n_data)
//{
//    unsigned long i_data;
//    int data;
//
//    if (ptr_data_in != NULL && ptr_data_out != NULL)
//    {
//        for (i_data = 0; i_data < n_data; i_data++)
//        {
//            data = *(ptr_data_in + i_data);
//            if (data < 0) data = data * -1;
//
//            if (data > linear_range_) *(ptr_data_out + i_data) = linear_range_;
//            else if (data >= conversion_table_.size()) *(ptr_data_out + i_data) = conversion_table_.back();
//            else *(ptr_data_out + i_data) = conversion_table_[data];
//
//
//            //data = *(ptr_data_in + i_data);
//            //if (*(ptr_data_in + i_data) < 0) *(ptr_data_in + i_data) = *(ptr_data_in + i_data) * -1;
//            //if (*(ptr_data_in + i_data) > linear_range_)  *(ptr_data_out + i_data) = linear_range_;
//            //if (*(ptr_data_in + i_data) < 0) { ELOG("warnning", -1); }
//            //else if (*(ptr_data_in + i_data) >= conversion_table_.size()) { ELOG("warnning", -1); }
//            //else *(ptr_data_out + i_data) = conversion_table_[data];
//        }
//    }
//    return EMATH_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_Logarithmic::Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_data)
{
    unsigned long i_data;
    int data;
    fvec arma_in;
    short int *ptr_out;

    if (ptr_data_in != NULL && ptr_data_out != NULL)
    {
        for (i_data = 0; i_data < n_data; i_data++)
        {
            ptr_out = ptr_data_out + i_data;

            data = *(ptr_data_in + i_data);
            if (data < 0) data = data * -1;

            if (data > linear_range_) *ptr_out = *(conversion_table_ + linear_range_);
            else *ptr_out = *(conversion_table_ + data);
        }
    }
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//double C_Logarithmic::Get(float data)
//{
//    int data_int;
//    float result = data;
//
//    data_int = round(data);
//    if (data_int < 0) result = data * -1;
//    if (data_int > linear_range_) result = linear_range_;
//    if (data_int < 0) { ELOG("warnning", -1); }
//    else if (data >= linear_range_) { ELOG("warnning", -1); }
//    else result = conversion_table_[data_int];
//    return result;
//}
