#ifndef mathlib_armaH
#define mathlib_armaH

// _____________________________________________________________________________
// ------ C O N S T A N T   D E F I N I T I O N
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "armadillo"

//using namespace std;
using namespace arma;

// _____________________________________________________________________________
// ------ F U N C T I O N S   P R O T O T Y P E
// =============================================================================

fvec ARMA_filtfilt(fvec fir_coefficients, float fir_factor, fvec signal);

//fvec ARMA_fft(fvec signal, unsigned int n_fft_points, float* fft_max, unsigned int* index_fft_max);

template<typename T> 
T ARMA_fft(T signal, unsigned int n_fft_points, float* fft_max, unsigned int* index_fft_max)
{
    T result, arma_fft;
    float arma_fft_max;

    if (n_fft_points > 0)
    {
        arma_fft = abs(fft(signal, (n_fft_points - 1) * 2));
        result = arma_fft.subvec(1, n_fft_points);

        if (index_fft_max != NULL) *index_fft_max = (unsigned int)result.index_max();

        arma_fft_max = result.max();
        if (arma_fft_max > 0)
            result = result / arma_fft_max;

        if (fft_max != NULL) *fft_max = arma_fft_max;
    }
    return result;
}

#endif
