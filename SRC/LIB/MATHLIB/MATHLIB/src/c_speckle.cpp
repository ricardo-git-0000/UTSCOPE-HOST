// -----------------------------------------------------------------------------
/**
 @file ctgc_sw.cpp

 @brief Este archivo contiene la implementación de las funciones de conversión de datos de la curva TGC.

 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// 
#define _USE_MATH_DEFINES

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

//#include <windows.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <limits>
#include <math.h>
#include <vector>
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "armadillo"
#include "c_speckle.h"
#include "c_xml_speckle.h"
#include "math_error_code.h"
#include "log.h"
#include "mathlib_arma.h"
#include "mathlib.h"
#include "utils.h"

using namespace std;
using namespace arma;

// _____________________________________________________________________________
// ------ C_Speckle class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_Speckle::C_Speckle (char* file, float sampling_frequency, short max_signal)
{
    logarirthmic_enabled_ = false;
    Set(file, sampling_frequency, max_signal);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_Speckle::~C_Speckle()
{
    Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void C_Speckle::Clear(void)
{
    int i;

    for (i = 0; i < fir_.size(); i++)
    {
        if (fir_[i]->ptr_thread_parameter != NULL)
        {
            HeapFree(GetProcessHeap(), 0, fir_[i]->ptr_thread_parameter);
            fir_[i]->ptr_thread_parameter = NULL;
        }
        if (fir_[i] != NULL) delete fir_[i];
        fir_[i] = NULL;
    }
    fir_.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_Speckle::Set(char* file, float sampling_frequency, short max_signal)
{
    int result = EMATH_NONE, i;
    CXML_SPECKLE* fir_file;
    vector<float> vector_float;
    float fft_max;    
    fvec arma_fft_red;
    float fa_max;
    float* ptr = NULL;
    T_FIR_SPECKLE *fir = NULL;

    if (sampling_frequency > 0 && (fir_file = new CXML_SPECKLE(file)) != NULL)
    {
        if ((result = fir_file->GetError()) < 0) return RLOG(result);
        Clear();
        sampling_frequency_ = sampling_frequency;
        max_signal_ = max_signal;
        n_coefficients_ = fir_file->CoefficientsNumber();
        logarirthmic_enabled_ = fir_file->LogarithmicEnabled();
        for (i = 0; i < fir_file->FiltersNumber(); i++)
        {
            fir = new T_FIR_SPECKLE();
            fir->low_frequency = fir_file->LowFrequency(i);
            fir->high_frequency = fir_file->HighFrequency(i);
            fir->weighting_factor = fir_file->WeightingFactor(i);
            if ((fir->n_coefficients = fir_file->Coefficients(vector_float, i)) > 0)
            {
                fir->coefficients = fvec(&vector_float[0], vector_float.size(), false, true);
                fir->n_fft_points = fir->n_coefficients / 2 + 1;

                if ((fir->factor = fir_file->Factor(i)) == 0)
                {
                    fir->fft = ARMA_fft(fir->coefficients, (unsigned int)fir->coefficients.size() / 2 + 1, &fft_max, NULL);
                    fir->factor = fft_max != 0 ? 1 / fft_max : 1;
                }
            }
            else
            {
                fir->n_coefficients = n_coefficients_ > 0 ? n_coefficients_ : fir_file->CoefficientsNumber(i);
                if (fir->n_coefficients <= 0 || fir->low_frequency < 0 || fir->high_frequency <= 0 || fir->n_coefficients <= 0) 
                    return ELOG(charEMATH_DataInconsistency, EMATH_DataInconsistency);
                if (fir->high_frequency > sampling_frequency_ / 2.) fir->high_frequency = sampling_frequency_ / (float)2.;
                fa_max = sampling_frequency_ / (float)2. - sampling_frequency_ / fir->n_coefficients;
                if (fir->high_frequency > fa_max) fir->high_frequency = sampling_frequency_ / (float)2.;

                fir->coefficients.resize(fir->n_coefficients);
                ptr = fir->coefficients.memptr();
                MATH_BandPassFilter_float((float)2. * fir->low_frequency / sampling_frequency_, (float)2. * fir->high_frequency / sampling_frequency_, ptr, fir->n_coefficients);
                //fir->coefficients = fvec(&coefficients[0], coefficients.size(), false, true);
                fir->fft = ARMA_fft(fir->coefficients, fir->n_coefficients / 2 + 1, &fft_max, NULL);
                fir->factor = fft_max != 0 ? 1 / fft_max : 1;
            }
            if ((fir->ptr_thread_parameter = (T_ThreadParameter*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(T_ThreadParameter))) == NULL)
                return ELOG(charEMATH_DataInconsistency, EMATH_DataInconsistency);

            fir_.push_back(fir);
        }
        if (fir_file->Hilbert(vector_float) > 0)
        {
            hilbert_.resize(vector_float.size());
            ptr = hilbert_.memptr();
            memcpy(ptr, &vector_float[0], vector_float.size() * sizeof(float));
        }
        n_data_ = 0;

        offset_fir_start_ = n_coefficients_ / 2;
        if ((n_coefficients_ % 2) == 0) offset_fir_end_ = offset_fir_start_ - n_coefficients_ + 1;
        else offset_fir_end_ = offset_fir_start_ - n_coefficients_ + 2;

        offset_hilbert_start_ = (int)hilbert_.size() / 2;
        if ((hilbert_.size() % 2) == 0) offset_hilbert_end_ = offset_hilbert_start_ - (int)hilbert_.size() + 1;
        else offset_hilbert_end_ = offset_hilbert_start_ - (int)hilbert_.size() + 2;
        PrintFile("ARMA_SPECKLE.TXT");
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
DWORD C_Speckle::Thread_Function(int id_fir, C_Logarithmic *logarithmic)
{
    fvec arma_fir;
    float factor;
    int result = EMATH_NONE;

    factor = fir_[id_fir]->factor * fir_[id_fir]->weighting_factor;
    if (hilbert_.size() > 0)
    {
        arma_fir = conv_to<fvec>::from(conv(arma_in_, fir_[id_fir]->coefficients)).rows(offset_fir_start_, n_data_ - offset_fir_end_) * factor;
        mean_.col(id_fir) = conv_to<fvec>::from(conv(arma_fir, hilbert_)).rows(offset_hilbert_start_, n_data_ - offset_hilbert_end_);
        mean_.col(id_fir) = sqrt(mean_.col(id_fir) % mean_.col(id_fir) + arma_fir % arma_fir) + 0.01;
    }
    else
    {
        mean_.col(id_fir) = conv_to<fvec>::from(conv(arma_in_, fir_[id_fir]->coefficients)).rows(offset_fir_start_, n_data_ - offset_fir_end_) * factor;
    }
    return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_Speckle::Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan, C_Logarithmic* logarithmic, bool multithread)
{
    int i_fir;
    unsigned long i;
    float s_max = 32767;
    fvec arma_fir, arma_out;
    float* ptr = NULL;
    float factor;
    HANDLE thread;
    vector<HANDLE> threads;
    float dynamic_range;
    int linear_range;

    n_data_ = n_samples * n_ascan;
    if (mean_.n_rows != n_data_ || mean_.n_cols != fir_.size())
        mean_ = fmat(n_data_, fir_.size());

    arma_in_.resize(n_data_);
    ptr = arma_in_.memptr();
    for (i = 0; i < n_data_; i++) ptr[i] = (float)ptr_data_in[i];

    for (i = i_fir = 0; i < fir_.size(); i++)
    {
        if (fir_[i] != NULL)
        {
            if (multithread)
            {
                fir_[i]->ptr_thread_parameter->id = i;
                fir_[i]->ptr_thread_parameter->ptr = this;
                fir_[i]->ptr_thread_parameter->logarithmic = logarirthmic_enabled_ ? logarithmic : NULL;
                thread = ::CreateThread(nullptr, 0,
                    [](auto param)
                    {
                        return ((C_Speckle *)((T_ThreadParameter*)param)->ptr)->Thread_Function(((T_ThreadParameter*)param)->id, (C_Logarithmic *)((T_ThreadParameter*)param)->logarithmic);
                    },
                    fir_[i]->ptr_thread_parameter, 0, nullptr);
                threads.push_back(thread);
            }
            else
            {
                factor = fir_[i]->factor * fir_[i]->weighting_factor;
                if (hilbert_.size() > 0)
                {
                    arma_fir = conv_to<fvec>::from(conv(arma_in_, fir_[i]->coefficients)).rows(offset_fir_start_, n_data_ - offset_fir_end_) * factor;
                    mean_.col(i) = conv_to<fvec>::from(conv(arma_fir, hilbert_)).rows(offset_hilbert_start_, n_data_ - offset_hilbert_end_);
                    mean_.col(i) = sqrt(mean_.col(i) % mean_.col(i) + arma_fir % arma_fir);
                }
                else
                {
                    mean_.col(i) = conv_to<fvec>::from(conv(arma_in_, fir_[i]->coefficients)).rows(offset_fir_start_, n_data_ - offset_fir_end_) * factor;
                }
            }
            i_fir++;
        }
    }

    if (multithread)
    {
        WaitForMultipleObjects((DWORD)threads.size(), &threads[0], TRUE, INFINITE);
        for (int i = 0; i < threads.size(); i++)
        {
            CloseHandle(threads[i]);
        }
    }

    if (logarirthmic_enabled_ && logarithmic != NULL && logarithmic->Enabled())
    {
        //tic();
        mean_ = 200 * log10(mean_ * (float)0.000030517578125);
        //float k1 = toc();

        //tic();
        //logarithmic->Get(mean_.memptr(), mean_.memptr(), n_data_);
        //float k2 = toc();

        //FILE* f = fopen("RATE_ARMA_LOG.TXT", "at");
        //fprintf(f, "\rlog10(%f) - Table(%f) - %f", k1, k2, k1/k2);
        //fclose(f);


        //logarithmic->Get(mean_.memptr(), mean_.size());
    }

    //mean_ = mean(mean_, 1);
    //ptr = conv_to<fvec>::from(mean(mean_, 1)).memptr();
    arma_out = mean(mean_, 1);
    ptr = arma_out.memptr();

    //ptr = arma_out.memptr();
    if (logarirthmic_enabled_ && logarithmic != NULL && logarithmic->Enabled())
    {
        dynamic_range = logarithmic->GetDynamicRange() * 10;
        linear_range = logarithmic->GetLinearRange();
        for (i = 0; i < n_data_; i++, ptr++)
        {
            if ((*ptr) > 0) *(ptr_data_out + i) = 0;
            else if ((*ptr) < dynamic_range) *(ptr_data_out + i) = (short)dynamic_range;
            else *(ptr_data_out + i) = (short)(*ptr);
            //ptr_data_out[i] = mean_(i, 0) < dynamic_range ? (short)dynamic_range : (short)mean_(i, 0);
            //ptr_data_out[i] = mean_(i, 0) > 0 ? (short)0 : (short)mean_(i, 0);
        }
    }
    else
    {
        for (i = 0; i < n_data_; i++, ptr++)
        {
            if ((unsigned short)(*ptr) > 32767) *(ptr_data_out + i) = 32767;
            else *(ptr_data_out + i) = (short)(*ptr);
        }
    }
    return EMATH_NONE;
}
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
void C_Speckle::low_pass(float cutoff_frequency, vector<float>& coefficients)
{
    //float pi = 3.141592;
    float win[255];
    int k;
    float sB;
    int n = (int)coefficients.size() - 1;

    for (k = 0; k < 255; k++) win[k] = 0;
    sB = 0;

    // Calcular ventana de Hamming
    for (k = 0; k <= n; k++) win[k] = (float)0.54 - (float)0.46 * cos((float)2 * (float)M_PI * k / n);
    for (k = 0; k < n / 2; k++)
    {
        coefficients[k] = win[k] * sin((float)M_PI * cutoff_frequency * (k - n / (float)2)) / (k - n / (float)2);
        sB = sB + coefficients[k];
    }

    coefficients[n / 2] = win[n / 2] * (float)M_PI * cutoff_frequency;
    sB = sB + coefficients[n / 2];

    for (k = n / 2 + 1; k <= n; k++)
    {
        if ((k - n / 2) != 0) coefficients[k] = win[k] * sin((float)M_PI * cutoff_frequency * (k - n / 2)) / (k - n / 2);
        sB = sB + coefficients[k];
    }

    // Normalización para ganancia unidad a frecuencia cero:
    for (k = 0; k <= n && sB != 0; k++) coefficients[k] = coefficients[k] / sB;
}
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
void C_Speckle::band_pass(float low_frequency, float high_frequency, vector<float>& coefficients)
{
    vector<float> coefficients_low;
    int k;
    float max = numeric_limits<float>::min();

    coefficients_low.resize(coefficients.size());

    low_pass(low_frequency, coefficients_low);            // Paso-bajo en fb
    low_pass(high_frequency, coefficients);            // Paso-bajo en fa
    invspec(coefficients);               // Paso-alto en fa
    for (k = 0; k < coefficients.size(); k++) 
    {
        coefficients[k] = coefficients_low[k] + coefficients[k];    // Notch entre fb y fa
        if (max < coefficients[k]) max = coefficients[k];
    }
    invspec(coefficients);               // Paso-banda entre fb y fa
    if (max > 0)
    {
        for (k = 0; k < coefficients.size(); k++) coefficients[k] = coefficients[k] / max;
    }
}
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
void C_Speckle::invspec(vector<float> &coefficients)
{
    int i, m, n = (int)coefficients.size() - 1;

    m = (n + 1) / 2;
    for (i = 0; i <= n; i++) coefficients[i] = -coefficients[i];
    coefficients[m] = 1 + coefficients[m];
}
// -----------------------------------------------------------------------------
/**
Descripcion: Obtiene los coeficientes discretizados para un filtro FIR
         de orden NFIL (global), con NBITCOE bits cada uno (global)

Parametros:
     fb: frecuencia baja (MHz)
     fa: frecuencia alta (MHz)
     fs: frecuencia de muestreo (KHz)

Notas: si fb <= fs/NFIL crea un paso-bajo con frecuencia de corte fa
       si, adem s, fa >= fs/2, crea un paso-todo (filtro unidad)

Devuelve: el valor te¢rico del escalado ¢ptimo para ecualizar la amplitud
      de la respuesta a la del filtro unidad.
*/
// -----------------------------------------------------------------------------
float C_Speckle::get_filter(float low_frequency, float high_frequency, vector<float> &coefficients, vector<float>& fft)
{
    //float  spec[2 * MAX_COEF];               // espectro del filtro
    unsigned short k = 0;
    float max;
    //float B[MAX_COEF + 1];
    int result;
    int n;

    n = (int)coefficients.size() - 1;
    float fa_max = sampling_frequency_ / 2 - sampling_frequency_ / n;

    //high_frequency /= 1000.;
    //low_frequency /= 1000.;
    //fs /= 1000.;
    if (sampling_frequency_ > 0)
    {
        if (high_frequency > fa_max) high_frequency = sampling_frequency_ / 2;

        band_pass(2 * low_frequency / sampling_frequency_, 2 * high_frequency / sampling_frequency_, coefficients);
        //discretiza(NBITCOE, B, coefficients);
        //for (k = 0; k < NFIL; k++)
        //    B[k] = (float)Bd[k];
        //max = espectro(NFIL, B, spec);            //maximo de espectro

        fft.resize(n / 2 + 1);
        if ((result = A_fft(&coefficients[0], n, &fft[0], n / 2 + 1, &max, NULL)) < 0)
            RLOG(result);
    }

    //	k = 32767; // SOLUCION PARA SEÑALES SATURADAS DE 1 MHZ
    //k = 16384;//0x4000
    //if (fir_print_file_)
    {
        FILE* fd = fopen("sw_mcfir.txt", "w+");
        for (int j = 0; fd != NULL && j < n; j++) fprintf(fd, "%f ", coefficients[j]);
        if (fd != NULL) fclose(fd);

        //if ((result = FIR_SaveData("SW_FIR.DAT", &coefficients[0], BASE_N_FIR_CPB, 1/max, &fft[0], fft.size(), sampling_frequency_, low_frequency, high_frequency)) < 0) RLOG(result);
    }
    return 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void C_Speckle::PrintFile(char* file)
{
    FILE* f = NULL;
    time_t t;
    char str[255];
    int i, j;

    if ((f = fopen(file, "wt")) != NULL)
    {
        time(&t);
        strftime(str, sizeof(str), "%a %b %d %T %Y", localtime(&t));
        fprintf(f, "\r%s   SPECKLE Config", str);
        fprintf(f, "\r---------------------------------------------------------------");
        fprintf(f, "\r\r FIR Filters: %d", (int)fir_.size());
        fprintf(f, "\r Hilbert %s", hilbert_.size() > 0 ? "ENABLED" : "DISABLED");
        if (hilbert_.size() > 0)
        {
            fprintf(f, "\r\r Hilbert Coefficients (%d):  ", (int)hilbert_.size());
            for (i = 0; i < hilbert_.size(); i++) fprintf(f, "[%2d]%+.4f ", i, hilbert_[i]);
        }

        for (i = 0; i < fir_.size(); i++)
        {
            fprintf(f, "\r\r FIR(%d) - Factor(%.4f) - Coefficients (%d): ", i, fir_[i]->factor, (int)fir_[i]->coefficients.size());
            for (j = 0; j < fir_[i]->coefficients.size(); j++) fprintf(f, "[%2d]%+.4f ", j, fir_[i]->coefficients[j]);
        }
        fflush(f);
        fclose(f);
    }
}