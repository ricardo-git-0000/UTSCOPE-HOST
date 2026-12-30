// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>
#include <vector>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "armadillo"
#include "c_hilbert.h"
#include "log.h"
#include "math_error_code.h"
#include "utils.h"
#include "c_xml_hilbert.h"
#include "global.h"

using namespace std;
using namespace arma;

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ C_Hilbert class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
C_Hilbert::C_Hilbert()
{
   this->enabled_ = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_Hilbert::~C_Hilbert()
{
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_Hilbert::Set(char* file)
{
    int result = EMATH_NONE;
    CXML_HILBERT* xml_file;
    vector<double> vector_double;
    double* ptr = NULL;

    if ((xml_file = new CXML_HILBERT(file)) != NULL)
    {
        if (xml_file->Hilbert(vector_double) > 0)
        {
            hilbert_.resize(vector_double.size());
            ptr = hilbert_.memptr();
            memcpy(ptr, &vector_double[0], vector_double.size() * sizeof(double));
        }
    }
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_Hilbert::Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan)
{
    arma::vec arma_out;
    double* ptr = NULL;
    bool existData = false;
    vec arma_in;
	size_t i, j, n_data = n_samples * n_ascan;

    if (hilbert_.size() > 0)
    {
        arma::vec arma_out(n_samples);
        arma_in.set_size(n_samples);
        ptr = arma_in.memptr();
        for (i = 0; i < n_ascan; i++)
        {
            for (j = 0; j < n_samples; ++j)
                existData = (ptr[j] = static_cast<double>(ptr_data_in[i * n_samples + j])) != 0 ? true : existData;

            if (existData)
            {
                const arma::vec convolution = arma::conv(arma_in, hilbert_);
                const arma::uword delay = (hilbert_.n_elem - 1) / 2;   // 64
                const arma::vec quadrature = convolution.rows(delay, delay + arma_in.n_elem - 1);
                arma_out = 2.0 * arma::sqrt(arma::square(arma_in) + arma::square(quadrature));
                arma_out.clamp(gb_min_unsigned_signal, gb_max_unsigned_signal);
                std::copy(arma_out.memptr(), arma_out.memptr() + n_samples, ptr_data_out);
            }
            else std::fill(ptr_data_out + i * n_samples, ptr_data_out + n_samples, static_cast<short int>(0));
        }
        //for (arma::uword i = 0; i < n_data; ++i)
        //    existData = (ptr[i] = static_cast<double>(ptr_data_in[i])) != 0 ? true : existData;

        //if (existData)
        //{
        //    const arma::vec convolution = arma::conv(arma_out, hilbert_);
        //    const arma::uword delay = (hilbert_.n_elem - 1) / 2;   // 64
        //    const arma::vec quadrature = convolution.rows(delay, delay + arma_out.n_elem - 1);
        //    arma_out = 2.0 * arma::sqrt(arma::square(arma_out) + arma::square(quadrature));
        //    std::copy(arma_out.memptr(), arma_out.memptr() + n_data, ptr_data_out);
        //}
        //else std::fill(ptr_data_out, ptr_data_out + n_data, static_cast<short int>(0));
    }
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void C_Hilbert::PrintFile(char* file)
{
    FILE* f = NULL;
    time_t t;
    char str[255];
    int i, j;

    if ((f = fopen(file, "wt")) != NULL)
    {
        time(&t);
        strftime(str, sizeof(str), "%a %b %d %T %Y", localtime(&t));
        fprintf(f, "\r%s   HILBERT Config", str);
        fprintf(f, "\r---------------------------------------------------------------");

        fprintf(f, "\r Hilbert %s", hilbert_.size() > 0 ? "ENABLED" : "DISABLED");
        if (hilbert_.size() > 0)
        {
            fprintf(f, "\r\r Hilbert Coefficients (%d):  ", (int)hilbert_.size());
            for (i = 0; i < hilbert_.size(); i++) fprintf(f, "[%2d]%+.4f ", i, hilbert_[i]);
        }

        fflush(f);
        fclose(f);
    }
}