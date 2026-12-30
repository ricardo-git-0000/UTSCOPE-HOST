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

#include <limits>
#include <math.h>
#include <vector>
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_dsp_speckle.h"
#include "dsp_error_code.h"
#include "buffer_error_code.h"
#include "log.h"
#include "utils.h"
#include "c_virtual_channel.h"
#include "mathlib.h"
#include "c_xml_speckle.h"

using namespace std;

// _____________________________________________________________________________
// ------ CDSP_SPECKLE class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CDSP_SPECKLE::CDSP_SPECKLE (T_VCH_ConfigData *vch, int n_coefficients, int n_filters)
{
    int i;

    this->vch_ = vch;
    enabled_ = false;
    
    fir_.resize(n_filters);
    for (i = 0; i < fir_.size(); i++)
    {
        fir_[i] = new T_FIR_SPECKLE();
        fir_[i]->coefficients.resize(n_coefficients + 1);
        fir_[i]->low_frequency = 0;
        fir_[i]->high_frequency = 40;
        fir_[i]->factor = 1;
        fir_[i]->n_coefficients = n_coefficients;
    }
    swap_fir_.resize(fir_.size());
    n_data_ = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CDSP_SPECKLE::~CDSP_SPECKLE()
{
    Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CDSP_SPECKLE::Clear(void)
{
    int i;

    for (i = 0; i < fir_.size(); i++)
    {
        if (fir_[i] != NULL) delete fir_[i];
        fir_[i] = NULL;
    }
    fir_.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CDSP_SPECKLE::Set(float low_frequency, float high_frequency)
//{
//    int result;
//
//    Clear();
//    fir_.resize(1);
//    fir_[0] = new T_FIR_SPECKLE();
//    fir_[0]->n_coefficients = BASE_N_FIR_CPB;
//    fir_[0]->coefficients.resize(BASE_N_FIR_CPB + 1);
//    fir_[0]->fft.resize(BASE_N_FIR_CPB / 2 + 1);
//    fir_[0]->low_frequency = low_frequency;
//    fir_[0]->high_frequency = high_frequency;
//    if ((fir_[0]->factor = MATH_GetFIRFilter(fir_[0]->low_frequency / 1000, fir_[0]->high_frequency / 1000, vch_->sampling_frequency, BASE_N_FIR_CPB, &fir_[0]->coefficients[0], &fir_[0]->fft[0])) < 0) 
//        return RLOG(fir_[0]->factor);
//    if ((result = FIR_SaveData("SW_FIR.DAT", &fir_[0]->coefficients[0], fir_[0]->n_coefficients, fir_[0]->factor, &fir_[0]->fft[0], (int)fir_[0]->fft.size(), vch_->sampling_frequency, fir_[0]->low_frequency / 1000, fir_[0]->high_frequency / 1000)) < 0)
//        return RLOG(result);
//    //if ((fir_[0]->factor = get_filter(fir_[0]->low_frequency, fir_[0]->high_frequency, fir_[0]->coefficients, fir_[0]->fft)) < 0) return RLOG(fir_[0]->factor);
//    return EDSP_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_SPECKLE::Set(char* file)
{
    int result, i;
    CXML_SPECKLE* fir_file;
    vector<float> factor_compounding;
    vector<vector<float> > fir_compounding;
    float fft_max;
    char str[255];
    T_FIR_SPECKLE *fir = NULL;

    if ((fir_file = new CXML_SPECKLE(file)) != NULL)
    {
        if ((result = fir_file->GetError()) < 0) return RLOG(result);
        Clear();
        n_coefficients_ = fir_file->CoefficientsNumber();
        for (i = 0; i < fir_file->FiltersNumber(); i++)
        {
            fir = new T_FIR_SPECKLE();
            fir->low_frequency = fir_file->LowFrequency(i);
            fir->high_frequency = fir_file->HighFrequency(i);
            fir->weighting_factor = fir_file->WeightingFactor(i);
            if ((fir->n_coefficients = fir_file->Coefficients(fir->coefficients, i)) > 0)
            {
                if ((fir->factor = fir_file->Factor(i)) == 0)
                {
                    fir->fft.resize(fir->coefficients.size() / 2 + 1);
                    if ((result = A_fft(&fir->coefficients[0], fir->coefficients.size(), &fir->fft[0], fir->coefficients.size() / 2 + 1, &fft_max, NULL)) < 0) RLOG(result);
                    fir->factor = 1 / fft_max;
                }
            }
            else
            {
                fir->n_coefficients = n_coefficients_ > 0 ? n_coefficients_ : fir_file->CoefficientsNumber(i);
                if (fir->n_coefficients <= 0 || fir->low_frequency < 0 || fir->high_frequency <= 0 || fir->n_coefficients <= 0)
                    return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
                if (fir->high_frequency > vch_->sampling_frequency / 2.) fir->high_frequency = vch_->sampling_frequency / 2.;
                fir->coefficients.resize(fir->n_coefficients);
                fir->fft.resize(fir->n_coefficients / 2 + 1);
                if ((fir->factor = MATH_GetFIRFilter(fir->low_frequency, fir->high_frequency, vch_->sampling_frequency, fir->n_coefficients, &fir->coefficients[0], &fir->fft[0])) < 0) return RLOG(fir->factor);
            }

            fir_.push_back(fir);

            sprintf(str, "SW_FIR_%d.DAT", i);
            if ((result = FIR_SaveData(str, &fir->coefficients[0], fir->n_coefficients, fir->factor, &fir->fft[0], (int)fir->fft.size(), vch_->sampling_frequency, fir->low_frequency, fir->high_frequency)) < 0)
                return RLOG(result);
        }

        fir_file->Hilbert(hilbert_);
        if (hilbert_.size() > 0 && (result = FIR_SaveData("SW_HILBERT.DAT", &hilbert_[0], hilbert_.size(), 1, NULL, 0, vch_->sampling_frequency, -1, -1)) < 0)
            return RLOG(result);

        if (fir_.size() > 0) swap_fir_.resize(fir_.size());
        n_data_ = 0;
        PrintFile("DSP_SPECKLE.TXT");
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CDSP_SPECKLE::PrintFile(char *file)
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
        fprintf(f, "\r\r FIR Filters: %d", fir_.size());
        fprintf(f, "\r Hilbert %s", hilbert_.size() > 0 ? "ENABLED" : "DISABLED");
        if (hilbert_.size() > 0)
        {
            fprintf(f, "\r\r Hilbert Coefficients (%d):  ", hilbert_.size());
            for (i = 0; i < hilbert_.size(); i++) fprintf(f, "[%2d]%+.4f ", i, hilbert_[i]);
        }

        for (i = 0; i < fir_.size(); i++)
        {
            fprintf(f, "\r\r FIR(%d) - Factor(%.4f) - Coefficients (%d): ", i, fir_[i]->factor, fir_[i]->coefficients.size());
            for (j = 0; j < fir_[i]->coefficients.size(); j++) fprintf(f, "[%2d]%+.4f ", j, fir_[i]->coefficients[j]);
        }
        fflush(f);
    }
    fclose(f);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CDSP_SPECKLE::Set(vector<float> low_frequency, vector<float> high_frequency)
//{
//    int result;
//
//    if (!enabled_ || fir_.size() == 0) return EDSP_NONE;
//    if ((result = A_filtfilt(&fir_[0].coefficients[0], fir_[0].n_coefficients, fir_[0].factor, ptr_data_in, ptr_data_out, n_samples * n_ascan)) < 0) return RLOG(result);
//    return EDSP_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CDSP_SPECKLE::Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan)
{
    int i, j, i_fir, result;
    float s_max = 32767;
    float factor;

    if (!enabled_) return EDSP_NONE;
    //if (n_data_ != n_samples * n_ascan)
    //{
    //    n_data_ = n_samples * n_ascan;
    //    for (i = 0; i < swap_fir_.size(); i++) swap_fir_[i].resize(n_data_);
    //    swap_mean_.resize(n_data_);
    //}
    n_data_ = n_samples * n_ascan;

    for (i = i_fir = 0; i < fir_.size(); i++)
    {
        if (fir_[i] != NULL)
        {
            factor = fir_[i]->factor * fir_[i]->weighting_factor;
            if (swap_fir_[i_fir].size() != n_data_) swap_fir_[i_fir].resize(n_data_);
            if (hilbert_.size() > 0)
            {
                //if ((result = A_filtfilt(&hilbert_[0], hilbert_.size(), 1, ptr_data_in, ptr_data_out, n_data_)) < 0) return RLOG(result);
                //for (j = 0; j < n_data_ - hilbert_.size() / 2; j++)
                //{
                //    ptr_data_out[j] = abs(ptr_data_in[j]);
                //    if ((unsigned short)ptr_data_out[j] > s_max) ptr_data_in[j] = (short int)s_max;
                //}
                //for (j = 0; j < n_data_ - hilbert_.size() / 2; j++)
                //{
                //    ptr_data_out[j] = sqrt(ptr_data_out[j] * ptr_data_out[j] + ptr_data_in[j] * ptr_data_in[j]);
                //    if ((unsigned short)ptr_data_out[j] > s_max) ptr_data_out[j] = (short int)s_max;
                //}
                if ((result = A_filtfilt(&fir_[i]->coefficients[0], fir_[i]->n_coefficients, factor, ptr_data_in, ptr_data_out, n_data_)) < 0) return RLOG(result);
                if ((result = A_filtfilt(&hilbert_[0], hilbert_.size(), 1, ptr_data_out, &swap_fir_[i_fir][0], n_samples * n_ascan)) < 0) return RLOG(result);
                for (j = 0; j < n_data_- hilbert_.size() / 2; j++)
                {
                    //swap_fir_[i_fir][j] = sqrt(ptr_data_out[j] * ptr_data_out[j] + swap_fir_[i_fir][j + hilbert_.size() / 2] * swap_fir_[i_fir][j + hilbert_.size() / 2]);
                    swap_fir_[i_fir][j] = sqrt(ptr_data_out[j] * ptr_data_out[j] + swap_fir_[i_fir][j] * swap_fir_[i_fir][j]);
                }
            }
            else
            {
                if ((result = A_filtfilt(&fir_[i]->coefficients[0], fir_[i]->n_coefficients, factor, ptr_data_in, &swap_fir_[i_fir][0], n_data_)) < 0) return RLOG(result);
            }
            i_fir++;
        }
    }
    if (swap_mean_.size() != n_data_) swap_mean_.resize(n_data_);
    swap_mean_.assign(swap_mean_.size(), 0);
    if (i_fir > 0)
    {
        for (i = 0; i < n_data_; i++)
        {
            for (j = 0; j < i_fir; j++)
            {
                if (hilbert_.size() > 0) swap_mean_[i] += swap_fir_[j][i];
                else swap_mean_[i] += abs(swap_fir_[j][i]);
            }
            ptr_data_out[i] = swap_mean_[i] / i_fir;
        }
    }
    return EDSP_NONE;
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
void CDSP_SPECKLE::low_pass(float cutoff_frequency, vector<float>& coefficients)
{
    //float pi = 3.141592;
    float win[255];
    int k;
    float sB;
    int n = coefficients.size() - 1;

    for (k = 0; k < 255; k++) win[k] = 0;
    sB = 0;

    // Calcular ventana de Hamming
    for (k = 0; k <= n; k++) win[k] = 0.54 - 0.46 * cos(2 * M_PI * k / n);
    for (k = 0; k < n / 2; k++)
    {
        coefficients[k] = win[k] * sin(M_PI * cutoff_frequency * (k - n / 2)) / (k - n / 2);
        sB = sB + coefficients[k];
    }

    coefficients[n / 2] = win[n / 2] * M_PI * cutoff_frequency;
    sB = sB + coefficients[n / 2];

    for (k = n / 2 + 1; k <= n; k++)
    {
        if ((k - n / 2) != 0) coefficients[k] = win[k] * sin(M_PI * cutoff_frequency * (k - n / 2)) / (k - n / 2);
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
void CDSP_SPECKLE::band_pass(float low_frequency, float high_frequency, vector<float>& coefficients)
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
void CDSP_SPECKLE::invspec(vector<float> &coefficients)
{
    int i, m, n = coefficients.size() - 1;

    m = (n + 1) / 2;
    for (i = 0; i <= n; i++) coefficients[i] = -coefficients[i];
    coefficients[m] = 1 + coefficients[m];
}
// -----------------------------------------------------------------------------
/**
Descripcion: Discretiza los coeficientes a b bits, con maxima ganancia
             esto es, el coeficiente mayor se iguala a 2.^(b-1)-1

Parametros:
     N = orden del filtro (numero coeficientes = N+1)
     *B = puntero a vector de coeficientes de entrada
     *Bd = puntero a vector de coeficientes discretizados (salida)
*/
// -----------------------------------------------------------------------------
//void CDSP_SPECKLE::discretiza(int N, int b, float* B, vector<float>& coefficients)
//{
//    float aux, mxB;
//    int i;
//    int mxK;
//
//    mxK = (1 << (b - 1)) - 1;
//    mxB = -1E10;    //un valor exageradamente bajo...
//
//    for (i = 0; i <= N; i++)
//    {
//        if (fabs(B[i]) > mxB)
//            mxB = fabs(B[i]);
//    }
//
//    for (i = 0; mxB > 0 && i < N; i++)
//    {
//        // Normalizar a 1 (todos los coeficientes son < 1)
//        aux = B[i]; // / mxB;  // SOLUCION PARA SEÑALES SATURADAS DE 1 MHZ
//        // Convierte a 10 bits
//        Bd[i] = Round16(mxK * aux);
//    }
//}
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
float CDSP_SPECKLE::get_filter(float low_frequency, float high_frequency, vector<float> &coefficients, vector<float>& fft)
{
    //float  spec[2 * MAX_COEF];               // espectro del filtro
    WORD k = 0;
    float max;
    //float B[MAX_COEF + 1];
    int result;
    int n;

    n = coefficients.size() - 1;
    float fa_max = vch_->sampling_frequency / 2. - vch_->sampling_frequency / n;

    //high_frequency /= 1000.;
    //low_frequency /= 1000.;
    //fs /= 1000.;
    if (vch_->sampling_frequency > 0)
    {
        if (high_frequency > fa_max) high_frequency = vch_->sampling_frequency / 2.;

        band_pass(2. * low_frequency / vch_->sampling_frequency, 2. * high_frequency / vch_->sampling_frequency, coefficients);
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

        if ((result = FIR_SaveData("SW_FIR.DAT", &coefficients[0], BASE_N_FIR_CPB, 1/max, &fft[0], fft.size(), vch_->sampling_frequency, low_frequency, high_frequency)) < 0) RLOG(result);
    }
    return 1;
}
