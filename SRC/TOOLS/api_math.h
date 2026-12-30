#ifndef api_mathH
#define api_mathH
 
// ______________________________________________________________________________
// ------ C O N S T A N T S
// ==============================================================================

#ifdef _WIN32
    #ifdef _DLLCode
      #define _TYPEdeclspec __declspec (dllexport)
    #else
      #define _TYPEdeclspec __declspec (dllimport)
    #endif
#endif

#ifdef __cplusplus
extern "C"
{
#endif

   int _TYPEdeclspec A_APIMathVersion (char *version, int mem_size);

   int _TYPEdeclspec A_MathLibraryVersion (char *version, int mem_size);

   float _TYPEdeclspec A_min (float *data, unsigned int n_data);

   float _TYPEdeclspec A_max (float *data, unsigned int n_data);

   int _TYPEdeclspec A_filtfilt (  float *fir_coefficients, 
                           unsigned int n_fir_coefficients,
                           float fir_factor,
                           float *signal, 
                           short int *filtered_signal,
                           unsigned int n_samples, 
                           unsigned int *progress,
                           char *status_progress);

   int _TYPEdeclspec A_bscan_filtfilt (  float *fir_coefficients, 
                                 unsigned int n_fir_coefficients,
                                 float fir_factor,
                                 float *signal,
                                 short int *filtered_signal,
                                 unsigned int n_samples, 
                                 unsigned int n_ascan,
                                 unsigned int *progress,
                                 char *progress_status);

   int _TYPEdeclspec A_conv (   float *in1, 
                        float *in2, 
                        unsigned int size_in1, 
                        unsigned int size_in2, 
                        float *out,
                        unsigned int size_out);

   int _TYPEdeclspec A_double_conv (  double *in1, 
                              double *in2, 
                              unsigned int size_in1, 
                              unsigned int size_in2, 
                              double *out,
                              unsigned int size_out);

   int _TYPEdeclspec A_bscan_fft ( float *signal,
                           unsigned int n_samples, 
                           float *fft_signal,
                           unsigned int n_fft_points, 
                           unsigned int n_ascan,
                           unsigned int *progress,
                           char *progress_status);

   int _TYPEdeclspec A_int16_bscan_fft (  float *bscan,
                                          short int *fft_bscan,
                                          unsigned int n_samples,
                                          unsigned int n_ascan,
                                          unsigned int n_fft_points,
                                          float *fft_max,
                                          unsigned int *index_fft_max,
                                          unsigned int *progress,
                                          char *progress_status);

   int _TYPEdeclspec A_int16_cscan_fft (  float *scan,
                                          short int *fft_scan_amplitude,
                                          short int *fft_scan_position,
                                          unsigned int n_samples,
                                          unsigned int n_ascan,
                                          unsigned int n_fft_points,
                                          int start_gate,
                                          int width_gate,
                                          float *fft_max,
                                          unsigned int *index_fft_max,
                                          unsigned int *progress,
                                          char *progress_status);

   int _TYPEdeclspec A_int16_bcscan_fft ( float *bscan,
                                          short int *fft_bscan_magintude,
                                          short int *fft_bscan_phase,
                                          unsigned int n_samples,
                                          unsigned int n_ascan,
                                          unsigned int n_fft_points,
                                          unsigned int signal_start_gate,
                                          unsigned int signal_width_gate,
                                          short int *fft_bscan_magnitude,
                                          short int *fft_cscan_phase,
                                          short int *fft_bscan_position,
                                          unsigned int fft_start_gate,
                                          unsigned int fft_width_gate,
                                          float *fft_max,
                                          unsigned int *index_fft_max,
                                          int *signal_end,
                                          unsigned int *progress);
                                          //char *progress_status);

   int _TYPEdeclspec A_fft ( float *signal,
                     unsigned int n_signal_data,
                     float *fft_signal,
                     unsigned int n_fft_points,
                     float *fft_max,                     
                     unsigned int *index_fft_max);

   //int _TYPEdeclspec A_int16_fft (  float *signal,
   //                                 unsigned int n_signal_data,
   //                                 short int *fft_signal,
   //                                 unsigned int n_fft_points,
   //                                 float *fft_max,
   //                                 unsigned int *index_fft_max);

   int _TYPEdeclspec A_int16_fft (  float *signal,
                                    short int *fft_magnitude,
                                    short int *fft_phase,
                                    unsigned int n_samples,
                                    unsigned int n_fft_points,
                                    unsigned int signal_start_gate,
                                    unsigned int signal_width_gate,
                                    float *fft_max,
                                    unsigned int *index_fft_max);

   int _TYPEdeclspec A_double_fft (   double *in,
                              unsigned int size_in,
                              double *out,
                              unsigned int size_out,
                              double *fft_max);

/* Antes de habilitar las funciones que estan debajo, es necesario exportar/importar una funcion sola*/

	int _TYPEdeclspec A_polyfitval_n_grado( float* x, 
									float* y, 
									int size, 
									float* Coeficientes,
									float* puntos,
									int size_out,
									int N);

	int _TYPEdeclspec A_Distancias_Vectores(float* Vector1X,
								    float* Vector1Y,
								    int size_Vector1,
								    float* Vector2X,
								    float* Vector2Y,
								    int size_Vector2,
								    float* Distancias,
								    int size_total);

	//fmat _TYPE A_matriz(int x, int y);

	/*fvec _TYPE A_vector(int size1);
	fmat _TYPE A_matriz(int x, int y);
	fvec _TYPE A_max (const fvec &X);
	fvec _TYPE A_min (const fvec &X);
	fvec _TYPE A_strans(const fvec &X);
	int  _TYPE A_size(const fvec &X);
	fvec _TYPE A_linespace(float inicio, float fin, float paso);
	fmat _TYPE A_solveM(const fmat &A, const fmat &B);
	fvec _TYPE A_solveV(const fmat &A, const fvec &b);
	int  _TYPE A_qr(fmat &Q, fmat &R, const fmat &X );*/                                              

#ifdef __cplusplus
}
#endif

#endif
