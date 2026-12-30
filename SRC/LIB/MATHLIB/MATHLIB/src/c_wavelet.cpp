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
#include "c_wavelet.h"
#include "c_xml_wavelet.h"
#include "math_error_code.h"
#include "log.h"
#include "mathlib_arma.h"
#include "mathlib.h"
#include "utils.h"
#include "global.h"

using namespace std;
using namespace arma;

// _____________________________________________________________________________
// ------ C_Wavelet class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_Wavelet::C_Wavelet()
{
    logarirthmic_enabled_ = false;
    hilbert_enabled_ = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_Wavelet::~C_Wavelet()
{
    Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int C_Wavelet::HilbertEnabled(bool data)
//{
//    int result = EMATH_NONE, i;
//    CXML_WAVELET* xml_file;
//    vector<double> vector_float;
//    float fft_max;
//    fvec arma_fft_red;
//    float fa_max;
//    double* ptr = NULL;
//    vector<double> v_double;
//
//    if ((xml_file = new CXML_WAVELET()) != NULL)
//    {
//        if (xml_file->Hilbert(vector_float) > 0)
//        {
//            hilbert_.resize(vector_float.size());
//            ptr = hilbert_.memptr();
//            memcpy(ptr, &vector_float[0], vector_float.size() * sizeof(float));
//            max_signal_ = 65535;
//        }
//        else max_signal_ = 32767;
//    }
//    return EMATH_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_Wavelet::Set(char* file, float sampling_frequency)
{
    int result = EMATH_NONE, i;
    CXML_WAVELET* xml_file;
    vector<double> vector_double;
    float fft_max;
    fvec arma_fft_red;
    float fa_max;
    double* ptr = NULL;
	vector<double> v_double;

    if (sampling_frequency > 0 && (xml_file = new CXML_WAVELET(file)) != NULL)
    {
        if ((result = xml_file->GetError()) < 0) return RLOG(result);
        Clear();
        sampling_frequency_ = sampling_frequency;        
        gain_after_ = std::pow(10.0f, xml_file->AfterGain_dB() / (float)20.);
        gain_before_ = std::pow(10.0f, xml_file->BeforeGain_dB() / (float)20.);
        //n_coefficients_ = xml_file->CoefficientsNumber();
        logarirthmic_enabled_ = xml_file->LogarithmicEnabled();

        if (xml_file->SizeWaveletFilters() == _lengthFilter)
        {
            v_double = xml_file->WaveletLowFilters();
            _loFilter = vec(&v_double[0], v_double.size(), false, true);

            v_double = xml_file->WaveletHighFilters();
            _hiFilter = vec(&v_double[0], v_double.size(), false, true);

            //if (_loFilter.n_elem != _lengthFilter) _loFilter.resize(_lengthFilter);
            //ptr = _loFilter.memptr();
            //for (i = 0; i < _lengthFilter; i++)
            //{
            //    ptr[i] = v_double[i];
            //}

            //v_double = xml_file->WaveletHighFilters();
            //if (_hiFilter.n_elem != _lengthFilter) _hiFilter.resize(_lengthFilter);
            //ptr = _hiFilter.memptr();
            //for (i = 0; i < _lengthFilter; i++)
            //{
            //    ptr[i] = v_double[i];
            //}
        }
        else
        {
            _loFilter = _loFilterDefault;
            _hiFilter = _hiFilterDefault;
        }

        if (xml_file->SizeWaveletThresholds() == _numberOfLevels)
        {
            v_double = xml_file->WaveletThresholds();
            _compressionThresholds = vec(&v_double[0], v_double.size(), false, true);
        }
        else
        {
            _compressionThresholds = _compressionThresholdsDefault;
        }        

        if (xml_file->AfterFIR_Enabled())
        {
            fir_after_.low_frequency = xml_file->AfterFIR_LowFrequency();
            fir_after_.high_frequency = xml_file->AfterFIR_HighFrequency();
            fir_after_.weighting_factor = xml_file->AfterFIR_WeightingFactor();
            if ((fir_after_.n_coefficients = xml_file->AfterFIR_Coefficients(vector_double)) > 0)
            {
                fir_after_.coefficients = vec(&vector_double[0], vector_double.size(), false, true);
                fir_after_.n_fft_points = fir_after_.n_coefficients / 2 + 1;

                if ((fir_after_.factor = xml_file->AfterFIR_Factor()) == 0)
                {
                    fir_after_.fft = ARMA_fft<arma::vec>(fir_after_.coefficients, (unsigned int)fir_after_.coefficients.size() / 2 + 1, &fft_max, NULL);
                    fir_after_.factor = fft_max != 0 ? 1 / fft_max : 1;
                }
            }
            else
            {
                fir_after_.n_coefficients = xml_file->AfterFIR_CoefficientsNumber();
                if (fir_after_.n_coefficients <= 0 || fir_after_.low_frequency < 0 || fir_after_.high_frequency <= 0 || fir_after_.n_coefficients <= 0)
                    return ELOG(charEMATH_DataInconsistency, EMATH_DataInconsistency);
                if (fir_after_.high_frequency > sampling_frequency_ / 2.) fir_after_.high_frequency = sampling_frequency_ / (float)2.;
                fa_max = sampling_frequency_ / (float)2. - sampling_frequency_ / fir_after_.n_coefficients;
                if (fir_after_.high_frequency > fa_max) fir_after_.high_frequency = sampling_frequency_ / (float)2.;
                fir_after_.coefficients.resize(fir_after_.n_coefficients);
                ptr = fir_after_.coefficients.memptr();
                MATH_BandPassFilter_double((double)2. * fir_after_.low_frequency / sampling_frequency_, (double)2. * fir_after_.high_frequency / sampling_frequency_, ptr, fir_after_.n_coefficients);
                //fir_after_.coefficients = fvec(&coefficients[0], coefficients.size(), false, true);
                fir_after_.fft = ARMA_fft<arma::vec>(fir_after_.coefficients, fir_after_.n_coefficients / 2 + 1, &fft_max, NULL);
                fir_after_.factor = fft_max != 0 ? 1 / fft_max : 1;
            }

            fir_after_.offset_fir_start = fir_after_.n_coefficients / 2;
            if ((fir_after_.n_coefficients % 2) == 0) fir_after_.offset_fir_end = fir_after_.offset_fir_start - fir_after_.n_coefficients + 1;
            else fir_after_.offset_fir_end = fir_after_.offset_fir_start - fir_after_.n_coefficients + 2;
        }
        else fir_after_.coefficients.clear();

        if (xml_file->BeforeFIR_Enabled())
        {
            fir_before_.low_frequency = xml_file->BeforeFIR_LowFrequency();
            fir_before_.high_frequency = xml_file->BeforeFIR_HighFrequency();
            fir_before_.weighting_factor = xml_file->BeforeFIR_WeightingFactor();
            if ((fir_before_.n_coefficients = xml_file->BeforeFIR_Coefficients(vector_double)) > 0)
            {
                fir_before_.coefficients = vec(&vector_double[0], vector_double.size(), false, true);
                fir_before_.n_fft_points = fir_before_.n_coefficients / 2 + 1;

                if ((fir_before_.factor = xml_file->BeforeFIR_Factor()) == 0)
                {
                    fir_before_.fft = ARMA_fft<arma::vec>(fir_before_.coefficients, (unsigned int)fir_before_.coefficients.size() / 2 + 1, &fft_max, NULL);
                    fir_before_.factor = fft_max != 0 ? 1 / fft_max : 1;
                }
            }
            else
            {
                fir_before_.n_coefficients = xml_file->BeforeFIR_CoefficientsNumber();
                if (fir_before_.n_coefficients <= 0 || fir_before_.low_frequency < 0 || fir_before_.high_frequency <= 0 || fir_before_.n_coefficients <= 0)
                    return ELOG(charEMATH_DataInconsistency, EMATH_DataInconsistency);
                if (fir_before_.high_frequency > sampling_frequency_ / 2.) fir_before_.high_frequency = sampling_frequency_ / (float)2.;
                fa_max = sampling_frequency_ / (float)2. - sampling_frequency_ / fir_before_.n_coefficients;
                if (fir_before_.high_frequency > fa_max) fir_before_.high_frequency = sampling_frequency_ / (float)2.;
                fir_before_.coefficients.resize(fir_before_.n_coefficients);
                ptr = fir_before_.coefficients.memptr();
                MATH_BandPassFilter_double((double)2. * fir_before_.low_frequency / sampling_frequency_, (double)2. * fir_before_.high_frequency / sampling_frequency_, ptr, fir_before_.n_coefficients);
                //fir_before_.coefficients = fvec(&coefficients[0], coefficients.size(), false, true);
                fir_before_.fft = ARMA_fft<arma::vec>(fir_before_.coefficients, fir_before_.n_coefficients / 2 + 1, &fft_max, NULL);
                fir_before_.factor = fft_max != 0 ? 1 / fft_max : 1;
            }

            fir_before_.offset_fir_start = fir_before_.n_coefficients / 2;
            if ((fir_before_.n_coefficients % 2) == 0) fir_before_.offset_fir_end = fir_before_.offset_fir_start - fir_before_.n_coefficients + 1;
            else fir_before_.offset_fir_end = fir_before_.offset_fir_start - fir_before_.n_coefficients + 2;
        }
        else fir_before_.coefficients.clear();

        if (xml_file->Hilbert(vector_double) > 0)
        {
            hilbert_.resize(vector_double.size());
            ptr = hilbert_.memptr();
            memcpy(ptr, &vector_double[0], vector_double.size() * sizeof(double));
            //max_signal_ = 65535;
        }
        //else max_signal_ = 32767;
        n_data_ = 0;

        offset_hilbert_start_ = (int)hilbert_.size() / 2;
        if ((hilbert_.size() % 2) == 0) offset_hilbert_end_ = offset_hilbert_start_ - (int)hilbert_.size() + 1;
        else offset_hilbert_end_ = offset_hilbert_start_ - (int)hilbert_.size() + 2;

        // -------------------------
        // MODWT con conv
        // -------------------------
        _lowMODWT.resize(_numberOfLevels);
        _highMODWT.resize(_numberOfLevels);

        for (int j = 1; j <= _numberOfLevels; ++j)
        {
            int paso = 1 << (j - 1);

            _lowMODWT[j - 1] = dilata_filtro(_loFilter, paso);
            _highMODWT[j - 1] = dilata_filtro(_hiFilter, paso);
        }

        // -------------------------
        // IMODWT con conv
        // -------------------------
        _lowIMODWT.resize(_numberOfLevels);
        _highIMODWT.resize(_numberOfLevels);
        for (int j = _numberOfLevels; j >= 1; --j)
        {
            int paso = std::pow(2, j - 1);

            _lowIMODWT[j - 1] = dilata_filtro(_loFilter, paso);
            _highIMODWT[j - 1] = dilata_filtro(_hiFilter, paso);
        }

        // -------------------------
        // Thresholds (Umbralizado Duro)
        // -------------------------
		_thresholds.resize(_compressionThresholds.n_elem);
        for (int j = 0; j < _compressionThresholds.n_elem; ++j)
        {
            _thresholds[j] = std::abs(_compressionThresholds(j));
        }


        PrintFile("ARMA_WAVELET.TXT");
    }
    return hilbert_.size();
}
// -----------------------------------------------------------------------------
/**
Equivalente a dilata_filtro
*/
// -----------------------------------------------------------------------------
arma::vec C_Wavelet::dilata_filtro(const arma::vec& h, int paso)
{
    int n_h = h.n_elem;
    int n_h2 = (n_h - 1) * paso + 1;
    arma::vec h2 = arma::zeros<arma::vec>(n_h2);

    // Inserta los elementos saltando según el paso
    int idx = 0;
    for (int i = 0; i < n_h2; i += paso) {
        h2(i) = h(idx++);
    }
    return h2;
}
// -----------------------------------------------------------------------------
/**
Equivalente a conv_circular (Preserva el comportamiento de truncado y solapamiento circular)
*/
// -----------------------------------------------------------------------------
arma::vec C_Wavelet::conv_circular(const arma::vec& x, const arma::vec& h, int N)
{
    // arma::conv realiza la convolución lineal estándar (tamaño: N + len(h) - 1)
    arma::vec z = arma::conv(x, h);

    arma::vec y = z.head(N);
    if (z.n_elem > static_cast<arma::uword>(N)) {
        arma::vec resto = z.tail(z.n_elem - N);
        y.head(resto.n_elem) += resto;
    }
    return y;
}
// -----------------------------------------------------------------------------
/**
Equivalente a conv_circular_adjoint
*/
// -----------------------------------------------------------------------------
arma::vec C_Wavelet::conv_circular_adjoint(const arma::vec& x, const arma::vec& h, int N)
{
    arma::vec hrev = arma::flipud(h); // fliplr en vector columna/línea genérico
    arma::vec y = conv_circular(x, hrev, N);

    // circshift(y, -(length(h)-1)) en MATLAB equivale a shift en Armadillo con signo opuesto
    int shift_val = -(static_cast<int>(h.n_elem) - 1);
    return arma::shift(y, shift_val);
}
arma::vec C_Wavelet::conv_circular_adjoint_modwt(
    const arma::vec& x,
    const arma::vec& h,
    arma::uword step)
{
    const arma::uword N = x.n_elem;
    const arma::uword L = h.n_elem;

    arma::vec y(N);

    const double* px = x.memptr();
    const double* ph = h.memptr();
    double* py = y.memptr();

    for (arma::uword n = 0; n < N; ++n)
    {
        double acc = 0.0;

        for (arma::uword k = 0; k < L; ++k)
        {
            const arma::uword offset = (k * step) % N;

            arma::uword idx = n + offset;
            if (idx >= N)
                idx -= N;

            acc += ph[k] * px[idx];
        }

        py[n] = acc;
    }

    return y;
}
void C_Wavelet::conv_circular_adjoint_modwt(
    const arma::vec& x,
    const arma::vec& h,
    arma::uword step,
    arma::vec& y)
{
    const arma::uword N = x.n_elem;
    const arma::uword L = h.n_elem;

    if (y.n_elem != N)
        y.set_size(N);

    const double* px = x.memptr();
    const double* ph = h.memptr();
    double* py = y.memptr();

    for (arma::uword n = 0; n < N; ++n)
    {
        double acc = 0.0;

        for (arma::uword k = 0; k < L; ++k)
        {
            const arma::uword offset =
                (k * step) % N;

            arma::uword idx = n + offset;

            if (idx >= N)
                idx -= N;

            acc += ph[k] * px[idx];
        }

        py[n] = acc;
    }
}
// -----------------------------------------------------------------------------
/**
Equivalente a conv_circular_adjoint
*/
// -----------------------------------------------------------------------------
arma::vec C_Wavelet::conv_circular_modwt(
    const arma::vec& x,
    const arma::vec& h,
    arma::uword step)
{
    const arma::uword N = x.n_elem;
    const arma::uword L = h.n_elem;

    arma::vec y(N);

    const double* px = x.memptr();
    const double* ph = h.memptr();
    double* py = y.memptr();

    for (arma::uword n = 0; n < N; ++n)
    {
        double acc = 0.0;

        for (arma::uword k = 0; k < L; ++k)
        {
            const arma::uword offset = (k * step) % N;
            const arma::uword idx =
                (n >= offset) ? n - offset : n + N - offset;

            acc += ph[k] * px[idx];
        }

        py[n] = acc;
    }

    return y;
}
void C_Wavelet::conv_circular_modwt(
    const arma::vec& x,
    const arma::vec& h,
    arma::uword step,
    arma::vec& y)
{
    const arma::uword N = x.n_elem;
    const arma::uword L = h.n_elem;

    if (y.n_elem != N)
        y.set_size(N);

    const double* px = x.memptr();
    const double* ph = h.memptr();
    double* py = y.memptr();

    for (arma::uword n = 0; n < N; ++n)
    {
        double acc = 0.0;

        for (arma::uword k = 0; k < L; ++k)
        {
            const arma::uword offset =
                (k * step) % N;

            const arma::uword idx =
                (n >= offset)
                ? n - offset
                : n + N - offset;

            acc += ph[k] * px[idx];
        }

        py[n] = acc;
    }
}
// -----------------------------------------------------------------------------
/**
Algoritmo Principal
*/
// -----------------------------------------------------------------------------
//arma::vec C_Wavelet::Wavelet_db5_conv(const arma::vec& signal_in, bool save)
//{
//    using clock = std::chrono::steady_clock;
//
//    double gain_before_time = 0;
//    double fir_before_time = 0;
//    double modwt_time = 0;
//    double threshold_time = 0;
//    double imodwt_time = 0;
//    double fir_after_time = 0;
//    double hilbert_time = 0;
//    double gain_after_time = 0;
//    double clamp_time = 0;
//    double total_time = 0;
//    auto t = clock::now();
//    auto t_total_ini = clock::now();
//
//    int j;//paso
//    //double thr;
//    vec arma_hilbert, arma_out;
//    int N = signal_in.n_elem;
//    arma::vec W;
//    //arma::vec lo_idx;
//    //arma::vec hi_idx;
//    arma::rowvec w;
//    // Matriz de almacenamiento wt (filas = niveles + 1, columnas = N)
//    arma::mat wt = arma::zeros<arma::mat>(_numberOfLevels + 1, N);
//    arma::vec V = signal_in;
//
//    // -------------------------
//    // Before Wavelet Processing
//    // -------------------------
//
//    if (gain_before_ > 1)
//    {
//        t = clock::now();
//        V *= gain_before_;
//        gain_before_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
//    }
//
//    if (fir_before_.coefficients.size() > 0)
//    {
//        t = clock::now();
//        V = conv_to<vec>::from(conv(V, fir_before_.coefficients)).rows(fir_before_.offset_fir_start, n_data_ - fir_before_.offset_fir_end) * fir_before_.factor;
//        fir_before_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
//    }
//
//    // -------------------------
//    // MODWT con conv
//    // -------------------------
//
//    t = clock::now();
//
//    for (j = 1; j <= _numberOfLevels; ++j) 
//    {
//        //int paso = std::pow(2, j - 1);
//
//        //arma::vec lo_idx = dilata_filtro(_loFilter, paso);
//        //arma::vec hi_idx = dilata_filtro(_hiFilter, paso);
//
//        //W = conv_circular(V, hi_idx, N);
//        //V = conv_circular(V, lo_idx, N);
//        W = conv_circular(V, _highMODWT[j - 1], N);
//        V = conv_circular(V, _lowMODWT[j - 1], N);
//
//        wt.row(j - 1) = W.t(); // Asigna la fila (transpuesta de columna a fila)
//    }
//    wt.row(_numberOfLevels) = V.t();
//
//    modwt_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
//
//    // -------------------------
//    // Thresholds (Umbralizado Duro)
//    // -------------------------
//    //arma::vec compressionThresholds = { 3.936e+04, 2061.0, 2061.0, 3.936e+04, 3.936e+04 };
//    //arma::mat wc = wt;
//
//    t = clock::now();
//
//    for (arma::uword idx = 0; idx < _compressionThresholds.n_elem; ++idx)
//    {
//        const double threshold = _thresholds[idx];
//
//        double* p = wt.colptr(idx);
//
//        for (arma::uword n = 0; n < N; ++n)
//        {
//            if (std::abs(p[n]) < threshold)
//                p[n] = 0.0;
//        }
//    }
//
//    //for (arma::uword idx = 0; idx < _compressionThresholds.n_elem; ++idx) 
//    //{
//    //    w = wt.row(idx);
//
//    //    // Equivalente lógico a: w(abs(w) < thr) = 0
//    //    w.elem(arma::find(arma::abs(w) < _thresholds[idx])).zeros();
//    //    wt.row(idx) = w;
//    //}
//
//    threshold_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
//
//    // -------------------------
//    // IMODWT con conv
//    // -------------------------
//     
//    t = clock::now();
//     
//    //arma_out = wc.row(_numberOfLevels).t();
//    arma_out = wt.row(_numberOfLevels).t();
//
//    for (j = _numberOfLevels; j >= 1; --j) 
//    {
//        //int paso = std::pow(2, j - 1);
//
//        //arma::vec lo_idx = dilata_filtro(_loFilter, paso);
//        //arma::vec hi_idx = dilata_filtro(_hiFilter, paso);
//
//        //W = wc.row(j - 1).t();
//        W = wt.row(j - 1).t();
//
//        //arma_out = conv_circular_adjoint(arma_out, lo_idx, N) + conv_circular_adjoint(W, hi_idx, N);
//        arma_out = conv_circular_adjoint(arma_out, _lowIMODWT[j - 1], N) + conv_circular_adjoint(W, _highIMODWT[j - 1], N);
//    }
//
//    imodwt_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
//
//    // -------------------------
//    // After Wavelet Processing
//    // -------------------------
//
//    t = clock::now();
//
//    if (fir_after_.coefficients.size() > 0)
//    {
//        arma_out = conv_to<vec>::from(conv(arma_out, fir_after_.coefficients)).rows(fir_after_.offset_fir_start, n_data_ - fir_after_.offset_fir_end) * fir_after_.factor;
//        fir_after_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
//    }
//
//    if (hilbert_enabled_ && hilbert_.size() > 0)
//    {
//        t = clock::now();
//
//        //if (save) arma_out.save("cpp_input.txt", arma::raw_ascii);
//        const arma::vec convolution = arma::conv(arma_out, hilbert_);
//
//        const arma::uword delay = (hilbert_.n_elem - 1) / 2;   // 64
//
//        const arma::vec quadrature = convolution.rows(delay, delay + arma_out.n_elem - 1);
//
//        arma_out = 2.0 * arma::sqrt(arma::square(arma_out) + arma::square(quadrature));
//
//
//        //if (save)
//        //{
//        //    hilbert_.save("cpp_hilbert.txt", arma::raw_ascii);
//        //    convolution.save("cpp_convolution.txt", arma::raw_ascii);
//        //    quadrature.save("cpp_quadrature.txt", arma::raw_ascii);
//        //    arma_out.save("cpp_envelope.txt", arma::raw_ascii);
//        //}
//
//        //arma_out = arma::clamp(arma_out,0.0,max_signal);
//
//
//        //arma_hilbert = conv_to<vec>::from(conv(arma_out, hilbert_)).rows(offset_hilbert_start_, n_data_ - offset_hilbert_end_);
//        //arma_out = sqrt(arma_hilbert % arma_hilbert + arma_out % arma_out);// *2;
//        
//        hilbert_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
//    }
//
//    if (gain_after_ > 1)
//    {
//        t = clock::now();
//        arma_out *= gain_after_;
//        gain_after_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
//    }
//
//    t = clock::now();
//
//    // =========================
//    // CLAMP
//    // =========================
//
//    // signal_out = V(:) garantiza un vector columna de salida
//    if (hilbert_enabled_ && hilbert_.size() > 0) arma_out.clamp(gb_min_unsigned_signal, gb_max_unsigned_signal);        
//    else arma_out.clamp(gb_min_signed_signal, gb_max_signed_signal);
//
//    clamp_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
//
//    total_time = std::chrono::duration<double, std::micro>(clock::now() - t_total_ini).count();
//
//    // =========================
//    // TIEMPOS
//    // =========================
//
//    //gain_before_time = 100.0 * gain_before_time / total_time;
//    //fir_before_time = 100.0 * fir_before_time / total_time;
//    //modwt_time = 100.0 * modwt_time / total_time;
//    //threshold_time = 100.0 * threshold_time / total_time;
//    //imodwt_time = 100.0 * imodwt_time / total_time;
//    //fir_after_time = 100.0 * fir_after_time / total_time;
//    //hilbert_time = 100.0 * hilbert_time / total_time;
//    //gain_after_time = 100.0 * gain_after_time / total_time;
//    //clamp_time = 100.0 * clamp_time / total_time;
//
//    char buffer[250];
//    snprintf(buffer, sizeof(buffer), "GAIN_BEFORE: %f%%\nFIR_BEFORE: %f%%\nMODWT: %f%%\nTHRESHOLD: %f%%\nIMODWT: %f%%\nFIR_AFTER: %f%%\nHILBERT: %f%%\nGAIN_AFTER: %f%%\nCLAMP: %f%%\nTOTAL: %f us", 
//        gain_before_time, fir_before_time, modwt_time, threshold_time, imodwt_time, fir_after_time, hilbert_time, gain_after_time, clamp_time, total_time);
//
//    return arma_out;
//}
arma::vec C_Wavelet::Wavelet_db5_conv(const arma::vec& signal_in)
{
    using clock = std::chrono::steady_clock;

    double gain_before_time = 0;
    double fir_before_time = 0;
    double modwt_time = 0;
    double threshold_time = 0;
    double imodwt_time = 0;
    double fir_after_time = 0;
    double hilbert_time = 0;
    double gain_after_time = 0;
    double clamp_time = 0;
    double total_time = 0;
    auto t = clock::now();
    auto t_total_ini = clock::now();

    const arma::uword N = signal_in.n_elem;

    arma::vec V = signal_in;
    arma::vec V2(N);
    arma::vec W(N);

    arma::vec arma_out(N);
    arma::vec tmp1(N);
    arma::vec tmp2(N);

    arma::mat wt(N, _numberOfLevels + 1);

    // -------------------------
    // Before Wavelet Processing
    // -------------------------

    if (gain_before_ > 1)
    {
        t = clock::now();
        V *= gain_before_;
        gain_before_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
    }

    if (fir_before_.coefficients.size() > 0)
    {
        t = clock::now();

        V = arma::conv_to<arma::vec>::from(
            arma::conv(V, fir_before_.coefficients))
            .rows(
                fir_before_.offset_fir_start,
                n_data_ - fir_before_.offset_fir_end)
            * fir_before_.factor;

        fir_before_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
    }

    // =========================
    // MODWT
    // =========================

    t = clock::now();

    for (int j = 1; j <= _numberOfLevels; ++j)
    {
        const arma::uword step =
            static_cast<arma::uword>(1) << (j - 1);

        conv_circular_modwt(
            V,
            _hiFilter,
            step,
            W);

        conv_circular_modwt(
            V,
            _loFilter,
            step,
            V2);

        wt.col(j - 1) = W;

        V.swap(V2);
    }

    wt.col(_numberOfLevels) = V;

    modwt_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();

    // =========================
    // THRESHOLDS
    // =========================

    t = clock::now();

    for (arma::uword idx = 0;
        idx < _compressionThresholds.n_elem;
        ++idx)
    {
        const double threshold = _thresholds[idx];

        double* p = wt.colptr(idx);

        for (arma::uword n = 0; n < N; ++n)
        {
            if (std::abs(p[n]) < threshold)
                p[n] = 0.0;
        }
    }

    threshold_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();

    // =========================
    // IMODWT
    // =========================

    t = clock::now();

    arma_out = wt.col(_numberOfLevels);

    for (int j = _numberOfLevels; j >= 1; --j)
    {
        const arma::uword step =
            static_cast<arma::uword>(1) << (j - 1);

        conv_circular_adjoint_modwt(
            arma_out,
            _loFilter,
            step,
            tmp1);

        W = wt.col(j - 1);

        conv_circular_adjoint_modwt(
            W,
            _hiFilter,
            step,
            tmp2);

        tmp1 += tmp2;

        arma_out.swap(tmp1);
    }

    imodwt_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();

    // -------------------------
    // After Wavelet Processing
    // -------------------------

    t = clock::now();

    if (fir_after_.coefficients.size() > 0)
    {
        arma_out = conv_to<vec>::from(conv(arma_out, fir_after_.coefficients)).rows(fir_after_.offset_fir_start, n_data_ - fir_after_.offset_fir_end) * fir_after_.factor;
        fir_after_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
    }

    if (hilbert_enabled_ && hilbert_.size() > 0)
    {
        t = clock::now();

        //if (save) arma_out.save("cpp_input.txt", arma::raw_ascii);
        const arma::vec convolution = arma::conv(arma_out, hilbert_);

        const arma::uword delay = (hilbert_.n_elem - 1) / 2;   // 64

        const arma::vec quadrature = convolution.rows(delay, delay + arma_out.n_elem - 1);

        arma_out = 2.0 * arma::sqrt(arma::square(arma_out) + arma::square(quadrature));


        //if (save)
        //{
        //    hilbert_.save("cpp_hilbert.txt", arma::raw_ascii);
        //    convolution.save("cpp_convolution.txt", arma::raw_ascii);
        //    quadrature.save("cpp_quadrature.txt", arma::raw_ascii);
        //    arma_out.save("cpp_envelope.txt", arma::raw_ascii);
        //}

        //arma_out = arma::clamp(arma_out,0.0,max_signal);


        //arma_hilbert = conv_to<vec>::from(conv(arma_out, hilbert_)).rows(offset_hilbert_start_, n_data_ - offset_hilbert_end_);
        //arma_out = sqrt(arma_hilbert % arma_hilbert + arma_out % arma_out);// *2;

        hilbert_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
    }

    if (gain_after_ > 1)
    {
        t = clock::now();
        arma_out *= gain_after_;
        gain_after_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();
    }

    // =========================
    // CLAMP
    // =========================

    t = clock::now();

    if (hilbert_enabled_) arma_out.clamp(gb_min_unsigned_signal, gb_max_unsigned_signal);
    else arma_out.clamp(gb_min_signed_signal, gb_max_signed_signal);    

    clamp_time = std::chrono::duration<double, std::micro>(clock::now() - t).count();

    total_time = std::chrono::duration<double, std::micro>(clock::now() - t_total_ini).count();

    // =========================
    // TIEMPOS
    // =========================

    //gain_before_time = 100.0 * gain_before_time / total_time;
    //fir_before_time = 100.0 * fir_before_time / total_time;
    //modwt_time = 100.0 * modwt_time / total_time;
    //threshold_time = 100.0 * threshold_time / total_time;
    //imodwt_time = 100.0 * imodwt_time / total_time;
    //fir_after_time = 100.0 * fir_after_time / total_time;
    //hilbert_time = 100.0 * hilbert_time / total_time;
    //gain_after_time = 100.0 * gain_after_time / total_time;
    //clamp_time = 100.0 * clamp_time / total_time;
 
    //char buffer[250];
    //snprintf(buffer, sizeof(buffer), "GAIN_BEFORE: %f%%\nFIR_BEFORE: %f%%\nMODWT: %f%%\nTHRESHOLD: %f%%\nIMODWT: %f%%\nFIR_AFTER: %f%%\nHILBERT: %f%%\nGAIN_AFTER: %f%%\nCLAMP: %f%%\nTOTAL: %f us",
    //    gain_before_time, fir_before_time, modwt_time, threshold_time, imodwt_time, fir_after_time, hilbert_time, gain_after_time, clamp_time, total_time);

    return arma_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void C_Wavelet::Clear(void)
{
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_Wavelet::Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan, bool save)
{
    arma::vec arma_out;
    double* ptr = NULL;
    int i;
    bool existData = false;
    vec arma_in_;

    n_data_ = n_samples * n_ascan;

    arma_in_.set_size(n_data_);
    ptr = arma_in_.memptr();
    for (arma::uword i = 0; i < n_data_; ++i)
        existData = (ptr[i] = static_cast<double>(ptr_data_in[i])) != 0 ? true : existData;

    //if (existData)
    {
        //arma_out = Wavelet_db5_conv_opt(arma_in_);
        arma_out = Wavelet_db5_conv(arma_in_);
        std::copy(arma_out.memptr(), arma_out.memptr() + n_data_, ptr_data_out);
    }
    //else std::fill(ptr_data_out, ptr_data_out + n_data_, static_cast<short int>(0));

    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_Wavelet::Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_data)
{
    arma::vec arma_out;
    double* ptr = NULL;
    int i;
    bool existData = false;
    vec arma_in_;

    n_data_ = n_data;

    arma_in_.set_size(n_data_);
    ptr = arma_in_.memptr();
    for (arma::uword i = 0; i < n_data_; ++i)
        existData = (ptr[i] = static_cast<double>(ptr_data_in[i])) != 0 ? true : existData;

    if (existData)
    {
        //arma_out = Wavelet_db5_conv_opt(arma_in_);
        arma_out = Wavelet_db5_conv(arma_in_);
        std::copy(arma_out.memptr(), arma_out.memptr() + n_data_, ptr_data_out);
    }
    else std::fill(ptr_data_out, ptr_data_out + n_data_, static_cast<short int>(0));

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
void C_Wavelet::low_pass(float cutoff_frequency, vector<float>& coefficients)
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
void C_Wavelet::band_pass(float low_frequency, float high_frequency, vector<float>& coefficients)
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
void C_Wavelet::invspec(vector<float> &coefficients)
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
float C_Wavelet::get_filter(float low_frequency, float high_frequency, vector<float> &coefficients, vector<float>& fft)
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
void C_Wavelet::PrintFile(char* file)
{
    FILE* f = NULL;
    time_t t;
    char str[255];
    int i, j;

    if ((f = fopen(file, "wt")) != NULL)
    {
        time(&t);
        strftime(str, sizeof(str), "%a %b %d %T %Y", localtime(&t));
        fprintf(f, "\r%s   WAVELET Config", str);
        fprintf(f, "\r---------------------------------------------------------------");

        fprintf(f, "\r Before Gain %.1f", gain_before_);

        fprintf(f, "\r Before FIR %s", fir_before_.coefficients.size() > 0 ? "ENABLED" : "DISABLED");
        fprintf(f, "\r\r Before FIR(%d) - Factor(%.4f) - Coefficients (%d): ", i, fir_before_.factor, (int)fir_before_.coefficients.size());
        for (j = 0; j < fir_before_.coefficients.size(); j++) fprintf(f, "[%2d]%+.4f ", j, fir_before_.coefficients[j]);

        fprintf(f, "\r After FIR %s", fir_after_.coefficients.size() > 0 ? "ENABLED" : "DISABLED");
        fprintf(f, "\r\r After FIR(%d) - Factor(%.4f) - Coefficients (%d): ", i, fir_after_.factor, (int)fir_after_.coefficients.size());
        for (j = 0; j < fir_after_.coefficients.size(); j++) fprintf(f, "[%2d]%+.4f ", j, fir_after_.coefficients[j]);

        fprintf(f, "\r Hilbert %s", hilbert_.size() > 0 ? "ENABLED" : "DISABLED");
        if (hilbert_.size() > 0)
        {
            fprintf(f, "\r\r Hilbert Coefficients (%d):  ", (int)hilbert_.size());
            for (i = 0; i < hilbert_.size(); i++) fprintf(f, "[%2d]%+.4f ", i, hilbert_[i]);
        }

        fprintf(f, "\r After Gain %.1f", gain_after_);

        fflush(f);
        fclose(f);
    }
}