#ifndef mathlibH
#define mathlibH

// _____________________________________________________________________________
// ------ C O N S T A N T   D E F I N I T I O N
// =============================================================================

#ifdef _WIN32
#ifdef _DLLCode
#define _TYPE __declspec (dllexport)
#else
#define _TYPE __declspec (dllimport)
#endif
#endif

// _____________________________________________________________________________
// ------ F U N C T I O N S   P R O T O T Y P E
// =============================================================================

#ifdef __cplusplus
extern "C"
{
#endif

// _____________________________________________________________________________
// ------ mathlib Functions
// =============================================================================

    int _TYPE MATH_Init(void);

    void _TYPE MATH_LibraryVersion(char* version);

    void _TYPE MATH_AlgebraLibraryVersion(char* version);

    void _TYPE MATH_BLASLibraryVersion(char* version);

    void _TYPE MATH_PrintConfig(char* file);

    float _TYPE A_min(float* data, unsigned int n_data);

    float _TYPE A_max(float* data, unsigned int n_data);

    int _TYPE A_conv(float* in1, float* in2, unsigned int size_in1, unsigned int size_in2, float* out, unsigned int size_out);

    int _TYPE A_double_conv(double* in1, double* in2, unsigned int size_in1, unsigned int size_in2, double* out, unsigned int size_out);

    int _TYPE A_double_filtfilt (double* fir_coefficients, unsigned int n_fir_coefficients, double fir_factor, double* signal, double* filtered_signal, unsigned int n_samples, unsigned int* progress, char* status_progress);

    int _TYPE A_filtfilt (float* fir_coefficients, unsigned int n_fir_coefficients, float fir_factor, short int* signal, short int* filtered_signal, unsigned int n_samples);

    int _TYPE A_bscan_filtfilt (float* fir_coefficients, unsigned int n_fir_coefficients, float fir_factor, float* signal, short int* filtered_signal, unsigned int n_samples, unsigned int n_ascan, unsigned int* progress, char* progress_status);
      
    int _TYPE A_bscan_fft (float* signal, unsigned int n_samples, float* fft_signal, unsigned int n_fft_points, unsigned int n_ascan, unsigned int* progress, char* progress_status);

    int _TYPE A_int16_cscan_fft (float* bscan, short int* fft_bscan_amplitude, short int* fft_bscan_position, unsigned int n_samples, unsigned int n_ascan, unsigned int n_fft_points, unsigned int start_gate, unsigned int width_gate, float* fft_max, unsigned int* index_fft_max, unsigned int* progress, char* progress_status);
    
    int _TYPE A_int16_bcscan_fft(float* bscan, short int* fft_bscan_magnitude, short int* fft_bscan_phase, unsigned int n_samples, unsigned int n_ascan, unsigned int n_fft_points, unsigned int signal_start_gate, unsigned int signal_width_gate, short int* fft_cscan_magnitude, short int* fft_cscan_phase, short int* fft_cscan_position, unsigned int fft_start_gate, unsigned int fft_width_gate, float* fft_max, unsigned int* index_fft_max, int* signal_end, unsigned int* progress);
            
    int _TYPE A_fft(float* signal, unsigned int n_signal_data, float* fft_signal, unsigned int n_fft_points, float* fft_max, unsigned int* index_fft_max);
         
    int _TYPE A_int16_fft(float* signal, short int* fft_magnitude, short int* fft_phase, unsigned int n_samples, unsigned int n_fft_points, unsigned int signal_start_gate, unsigned int signal_width_gate, float* fft_max, unsigned int* index_fft_max);

    int _TYPE A_double_fft(double* in, unsigned int size_in, double* out, unsigned int size_out, double* fft_max);
         
    int _TYPE A_polyfitval_n_grado(float* x, float* y, int size, float* Coeficientes, float* puntos, int size_out, int N);
         
    int _TYPE A_Distancias_Vectores(float* Vector1X, float* Vector1Y, int size_Vector1, float* Vector2X, float* Vector2Y, int size_Vector2, float* Distancias, int size_total);

    int _TYPE A_ImageFilteringMean(unsigned char* image, int n_cols, int n_rows, int col_min, int col_max, int row_min, int row_max, int kernel_x, int kernel_y);

    int _TYPE A_ImageFilteringMedian(unsigned char* image, int n_cols, int n_rows, int col_min, int col_max, int row_min, int row_max, int kernel_x, int kernel_y);

    int _TYPE A_ImageFilteringMedianMean(unsigned char* image, int n_cols, int n_rows, int col_min, int col_max, int row_min, int row_max, int kernel_median_x, int kernel_median_y, int kernel_mean_x, int kernel_mean_y);

    int _TYPE INTP_GetError (int error_code, char *str);

    void _TYPE MATH_BandPassFilter_float(float low_frequency, float high_frequency, float* coefficients, int n_coefficients);
    
    void _TYPE MATH_BandPassFilter_double(double low_frequency, double high_frequency, double* coefficients, int n_coefficients);

    float _TYPE MATH_GetFIRFilter(float low_frequency, float high_frequency, float sampling_frequency, int n_coefficients, float* coefficients, float* fft);

    int _TYPE MATH_GetWaveletEnabled(void);

    int _TYPE MATH_SetWaveletEnabled(int data);

    int _TYPE MATH_HILBERT_Set(char* file);

    int _TYPE MATH_HILBERT_Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan);

    //int _TYPE MATH_HILBERT_GetBScan(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_data);

    int _TYPE MATH_WAVELET_Set(char* file, float sampling_frequency);
        
    int _TYPE MATH_WAVELET_Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan, bool save);

    int _TYPE MATH_WAVELET_GetBScan(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_data);

    int _TYPE MATH_WAVELET_SetHilbertEnabled(int data);

    int _TYPE MATH_WAVELET_GetHilbertEnabled(void);

    int _TYPE SPECKLE_Set(char* file, float sampling_frequency, short max_signal);

    int _TYPE SPECKLE_Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan, int multithread);

    int _TYPE SPECKLE_LogarithmicEnabled(void);

    int _TYPE MATH_GetSpeckleEnabled(void);

    int _TYPE MATH_SetSpeckleEnabled(int data);

    int _TYPE MATH_SetLogarithmicDynamicRange(float data);

    int _TYPE MATH_SetMaxSignalAmplitude(int data);

    int _TYPE MATH_LogarithmicEnabled(int data);

    int _TYPE MATH_GetLogarithm(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan);

#ifdef __cplusplus
}
#endif

#endif
