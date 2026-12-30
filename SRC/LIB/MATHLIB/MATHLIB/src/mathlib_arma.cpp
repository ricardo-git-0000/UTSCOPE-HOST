// -----------------------------------------------------------------------------
/**
 @file mathlib.cpp

 @brief Este archivo contiene la implementación de las funciones de interpolación de una imagen UT.
 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------

#define _USE_MATH_DEFINES

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>
#include <vector>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

//#include "armadillo"
#include "mathlib_arma.h"
#include "log.h"
#include "math_error_code.h"
#include "utils.h"

using namespace std;
//using namespace arma;

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
fvec ARMA_filtfilt(fvec fir_coefficients, float fir_factor, fvec signal)
{
fvec result;
int offset;

    //return round(conv(signal, fir_coefficients) * fir_factor);
    result = round(conv(signal, fir_coefficients) * fir_factor);
    offset = (int)fir_coefficients.size() / 2;
    if ((fir_coefficients.size() % 2) == 0) return result.subvec(offset, result.size() - offset);
    else return result.subvec(offset, result.size() - offset - 1);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
//template<typename T> 
//T ARMA_fft(T signal, unsigned int n_fft_points, float* fft_max, unsigned int* index_fft_max)
//{
//   T result, arma_fft;
//   float arma_fft_max;
//
//   if (n_fft_points > 0)
//   {
//       arma_fft = abs(fft(signal, (n_fft_points - 1) * 2));
//       result = arma_fft.subvec(1, n_fft_points);
//
//       if (index_fft_max != NULL) *index_fft_max = (unsigned int)result.index_max();
//
//       arma_fft_max = result.max();
//       if (arma_fft_max > 0)
//           result = result / arma_fft_max;
//
//       if (fft_max != NULL) *fft_max = arma_fft_max;
//   }
//   return result;
//}
// -----------------------------------------------------------------------------
/**
Descripcion: Calcula filtro paso-bajo de orden N,
             frecuencia corte fc (relativa a Nyquist=fs/2)

Parametros:
     N= orden del filtro. Nota: numero de coeficientes = N+1
     fc = frecuencia de corte relativa a la de Nyquist fs/2
     *B = puntero a vector de coeficientes resultantes
*/
// -----------------------------------------------------------------------------
//void MATH_LowPassFilter(float cutoff_frequency, vector<float> coefficients)
//{
//    float win[255];
//    int k;
//    float sB;
//    int n_coefficients = coefficients.size();
//
//    for (k = 0; k < 255; k++) win[k] = 0;
//    sB = 0;
//
//    // Calcular ventana de Hamming
//    for (k = 0; k < n_coefficients; k++) win[k] = 0.54 - 0.46 * cos(2 * M_PI * k / n_coefficients);
//    for (k = 0; k < n_coefficients / 2; k++)
//    {
//        coefficients[k] = win[k] * sin(M_PI * cutoff_frequency * (k - n_coefficients / 2)) / (k - n_coefficients / 2);
//        sB = sB + coefficients[k];
//    }
//
//    coefficients[n_coefficients / 2] = win[n_coefficients / 2] * M_PI * cutoff_frequency;
//    sB = sB + coefficients[n_coefficients / 2];
//
//    for (k = n_coefficients / 2 + 1; k < n_coefficients; k++)
//    {
//        if ((k - n_coefficients / 2) != 0) coefficients[k] = win[k] * sin(M_PI * cutoff_frequency * (k - n_coefficients / 2)) / (k - n_coefficients / 2);
//        sB = sB + coefficients[k];
//    }
//
//    // Normalización para ganancia unidad a frecuencia cero:
//    for (k = 0; k < n_coefficients && sB != 0; k++) coefficients[k] = coefficients[k] / sB;
//}
// -----------------------------------------------------------------------------
/**
Descripcion: Realiza la inversion espectral de N coeficientes pasados en *B

Parametros:
        N= numero de coeficientes
        B= array de coeficientes de entrada/salida

Efectos laterales:
        Modifica los coeficientes pasados por referencia
*/
// -----------------------------------------------------------------------------
//void MATH_SpectralInversion(vector<float> coefficients)
//{
//    int i, m, n_coefficients = coefficients.size();
//
//    m = (n_coefficients + 1) / 2;
//    for (i = 0; i < n_coefficients; i++) coefficients[i] = -coefficients[i];
//    coefficients[m] = 1 + coefficients[m];
//}
// -----------------------------------------------------------------------------
/**
Descripcion: Calcula filtro paso-banda  de orden N

Parametros:
     N = orden del filtro. Nota: numero coeficientes = N+1
     fb = frecuencia baja relativa a la de Nyquist = fmuestreo/2
     fa = frecuencia alta relativa a la de Nyquist = fmuestreo/2
     *BA = puntero a vector de coeficientes
*/
// -----------------------------------------------------------------------------
//void MATH_BandPassFilter(float low_frequency, float high_frequency, vector<float> coefficients)
//{
//    vector<float> coefficients_low;
//    int k, n_coefficients = coefficients.size();
//    float max = numeric_limits<float>::min();
//
//    coefficients_low.resize(coefficients.size());
//
//    MATH_LowPassFilter(low_frequency, coefficients_low);    // Paso-bajo en fb
//    MATH_LowPassFilter(high_frequency, coefficients);   // Paso-bajo en fa
//    MATH_SpectralInversion(coefficients);               // Paso-alto en fa
//    for (k = 0; k < n_coefficients; k++)
//    {
//        coefficients[k] = coefficients_low[k] + coefficients[k];        // Notch entre fb y fa
//        if (max < coefficients[k]) max = coefficients[k];
//    }
//    MATH_SpectralInversion(coefficients);               // Paso-banda entre fb y fa
//    if (max > 0)
//    {
//        for (k = 0; k < n_coefficients; k++) coefficients[k] = coefficients[k] / max;
//    }
//}
