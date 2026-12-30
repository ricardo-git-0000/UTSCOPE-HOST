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

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "armadillo"
#include "mathlib.h"
#include "log.h"
#include "math_error_code.h"
#include "utils.h"
#include "c_speckle.h"
#include "c_wavelet.h"
#include "c_hilbert.h"
#include "c_logarithmic.h"
#include "c_xml_config.h"

using namespace std;
using namespace arma;

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

C_Speckle speckle_("SPECKLE.XML", 40, 32767);
C_Wavelet wavelet_;
C_Hilbert hilbert_;
C_Logarithmic logarithmic_(32767);
//int gb_max_signal_amplitude = 32767;
//float gb_log_dynamic_range = 20*log10(1/32767);
//float gb_log_factor = 1 / 32767;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float A_min(float* data, unsigned int n_data)
{
    fvec arma_data = fvec(data, n_data, false, true);
    return min(arma_data);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
float A_max(float* data, unsigned int n_data)
{
   fvec arma_data;

   arma_data = fvec(data, n_data, false, true);
   return max(arma_data);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_conv(float* in1,
   float* in2,
   unsigned int size_in1,
   unsigned int size_in2,
   float* out,
   unsigned int size_out)
{
   fvec arma_in1, arma_in2, arma_out;
   float* ptr_out = NULL;
   unsigned int arma_size_out;

   arma_in1 = fvec(in1, size_in1, false, true);
   arma_in2 = fvec(in2, size_in2, false, true);

   //arma_out = conv(arma_in1, arma_in2);
   ptr_out = arma_out.memptr();

   arma_size_out = (unsigned int)arma_out.size();
   if (arma_size_out > size_out) arma_size_out = size_out;
   memcpy(out, ptr_out, arma_size_out * sizeof(float));
   return (int)arma_out.size();
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_double_conv(double* in1,
   double* in2,
   unsigned int size_in1,
   unsigned int size_in2,
   double* out,
   unsigned int size_out)
{
   vec arma_in1, arma_in2, arma_out;
   double* ptr_out = NULL;
   unsigned int arma_size_out = 0, offset = 0;

   arma_in1 = vec(in1, size_in1, false, true);
   arma_in2 = vec(in2, size_in2, false, true);

   //arma_out = conv(arma_in1, arma_in2);
   ptr_out = arma_out.memptr();

   arma_size_out = (unsigned int)arma_out.size();
   if (arma_size_out > size_out)
   {
      if (arma_size_out - size_out >= size_in2 / 2)
         offset = size_in2 / 2;
   }
   else size_out = arma_size_out;
   memcpy(out, ptr_out + offset, size_out * sizeof(double));
   return (int)arma_out.size();
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_double_filtfilt(double* fir_coefficients,
   unsigned int n_fir_coefficients,
   double fir_factor,
   double* signal,
   double* filtered_signal,
   unsigned int n_samples,
   unsigned int* progress,
   char* status_progress)
{
   vec arma_in1, arma_in2, arma_out;
   double* ptr_out = NULL;
   unsigned int arma_size_out = 0, offset = 0;

   arma_in1 = vec(signal, n_samples, false, true);
   arma_in2 = vec(fir_coefficients, n_fir_coefficients, false, true);

   //arma_out = conv(arma_in1, arma_in2) * fir_factor;
   ptr_out = arma_out.memptr();

   arma_size_out = (unsigned int)arma_out.size();
   if (arma_size_out > n_samples)
   {
      if (arma_size_out - n_samples >= n_fir_coefficients / 2)
         offset = n_fir_coefficients / 2;
   }
   else n_samples = arma_size_out;
   memcpy(filtered_signal, ptr_out + offset, n_samples * sizeof(double));
   return n_samples;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_filtfilt(float* fir_coefficients, unsigned int n_fir_coefficients, float fir_factor, short int* signal, short int* filtered_signal, unsigned int n_samples)
{
   fvec arma_in1, arma_in2, arma_out;
   float* ptr = NULL;
   unsigned int i_result, i, arma_size_out = 0, offset = 0;
   float s_min = -32768;
   float s_max = 32767;

   //arma_in1 = fvec(signal, n_samples, false, true);
   arma_in1.resize(n_samples);
   ptr = arma_in1.memptr();
   for (i = 0; i < n_samples; i++) ptr[i] = (float)signal[i];
   arma_in2 = fvec(fir_coefficients, n_fir_coefficients, false, true);

   arma_out = round(conv(arma_in1, arma_in2) * fir_factor);
   arma_size_out = (unsigned int)arma_out.size();

   ptr = arma_out.memptr();

   if (arma_size_out > n_samples)
   {
      if (arma_size_out - n_samples >= n_fir_coefficients / 2) offset = n_fir_coefficients / 2;
   }
   else n_samples = arma_size_out;

   for (i_result = 0, i = offset; i < arma_size_out && i_result < n_samples; i++, i_result++)
   {
       if (ptr[i] > s_max) filtered_signal[i_result] = (short int)s_max;
       else if (ptr[i] < s_min) filtered_signal[i_result] = (short int)s_min;
       else filtered_signal[i_result] = (short int)ptr[i];
   }
   return n_samples;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_bscan_filtfilt(float* fir_coefficients, unsigned int n_fir_coefficients, float fir_factor, float* signal, short int* filtered_signal, unsigned int n_samples, unsigned int n_ascan, unsigned int* progress, char* progress_status)
{
   fvec arma_in1, arma_in2, arma_out;
   float* ptr_signal = NULL, * ptr_out = NULL;
   short int* ptr_filtered_signal = NULL;
   unsigned int i_ascan, i_result, i_out, arma_size_out = 0, offset = 0;

   if (signal == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (filtered_signal == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (fir_coefficients == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_fir_coefficients == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_samples == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_ascan == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);

   arma_in2 = fvec(fir_coefficients, n_fir_coefficients, false, true);

   for (i_ascan = 0; i_ascan < n_ascan; i_ascan++)
   {
      if (progress_status != NULL) sprintf(progress_status, "Trigger Line %d", i_ascan);
      ptr_signal = signal + (i_ascan * n_samples);
      ptr_filtered_signal = filtered_signal + (i_ascan * n_samples);
      arma_in1 = fvec(ptr_signal, n_samples, false, true);

      //arma_out = round(conv(arma_in1, arma_in2) * fir_factor);
      arma_size_out = (unsigned int)arma_out.size();

      ptr_out = arma_out.memptr();

      if (arma_size_out > n_samples)
      {
         if (arma_size_out - n_samples >= n_fir_coefficients / 2) offset = n_fir_coefficients / 2;
      }
      else n_samples = arma_size_out;

      for (i_result = 0, i_out = offset; i_out < arma_size_out && i_result < n_samples; i_out++, i_result++) ptr_filtered_signal[i_result] = (short int)ptr_out[i_out];
      if (progress != NULL) (*progress)++;
   }
   return n_samples;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_bscan_fft(float* signal, unsigned int n_samples, float* fft_signal, unsigned int n_fft_points, unsigned int n_ascan, unsigned int* progress, char* progress_status)
{
   fvec arma_signal, arma_fft;
   float arma_fft_max, * ptr_signal = NULL, * ptr_fft = NULL;
   float* ptr_fft_signal = NULL;
   unsigned int i_ascan, arma_size_fft;

   for (i_ascan = 0; i_ascan < n_ascan; i_ascan++)
   {
      if (progress_status != NULL) sprintf(progress_status, "Trigger Line %d/%d", i_ascan, n_ascan);
      ptr_signal = signal + (i_ascan * n_samples);
      ptr_fft_signal = fft_signal + (i_ascan * n_fft_points);
      arma_signal = fvec(ptr_signal, n_samples, false, true);

      //arma_fft = abs(fft(arma_signal));
      arma_size_fft = (unsigned int)arma_fft.size();
      arma_fft_max = max(arma_fft);

      if (arma_fft_max > 0) arma_fft = arma_fft / arma_fft_max;

      ptr_fft = arma_fft.memptr();

      if (arma_size_fft > n_fft_points) arma_size_fft = n_fft_points;
      memcpy(ptr_fft_signal, ptr_fft, arma_size_fft * sizeof(float));

      if (progress != NULL) (*progress)++;
   }
   return arma_size_fft;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_int16_cscan_fft(float* bscan, short int* fft_bscan_amplitude, short int* fft_bscan_position, unsigned int n_samples, unsigned int n_ascan, unsigned int n_fft_points, unsigned int start_gate, unsigned int width_gate, float* fft_max, unsigned int* index_fft_max, unsigned int* progress, char* progress_status)
{
   unsigned int i, end_gate;
   fvec arma_signal, arma_fft, arma_fft_red;
   float arma_fft_max, * ptr_signal = NULL, * ptr_fft = NULL;
   unsigned int i_ascan;
   short int peak, value;

   if (bscan == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (fft_bscan_amplitude == NULL && fft_bscan_position == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_samples == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_ascan == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_fft_points == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (start_gate + width_gate > n_fft_points)
   {
      start_gate = 0;
      width_gate = n_fft_points;
   }

   end_gate = start_gate + width_gate;
   for (i_ascan = 0; i_ascan < n_ascan; i_ascan++)
   {
      if (progress_status != NULL) sprintf(progress_status, "Trigger Line %d/%d", i_ascan, n_ascan);

      ptr_signal = bscan + (i_ascan * n_samples);
      arma_signal = fvec(ptr_signal, n_samples, false, true);

      //arma_fft = abs(fft(arma_signal, (n_fft_points - 1) * 2));
      arma_fft_red = arma_fft.subvec(1, n_fft_points);

      arma_fft_max = arma_fft_red.max(); 
      if (index_fft_max != NULL) *(index_fft_max + i_ascan) = (unsigned int)arma_fft_red.index_max();

      if (arma_fft_max > 0) arma_fft_red = arma_fft_red / arma_fft_max * numeric_limits<short int>::max();

      for (peak = numeric_limits<short int>::min(), i = start_gate; i < end_gate; i++)
      {
         value = Round16(arma_fft_red[i]);
         if (peak < value)
         {
            if (fft_bscan_amplitude != NULL) fft_bscan_amplitude[i_ascan] = value;
            if (fft_bscan_position != NULL) fft_bscan_position[i_ascan] = i;
         }
      }

      if (fft_max != NULL) fft_max[i_ascan] = arma_fft_max;
      if (progress != NULL) (*progress)++;
   }
   return n_fft_points;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_int16_bscan_fft(float* bscan, short int* fft_bscan, unsigned int n_samples, unsigned int n_ascan, unsigned int n_fft_points, float* fft_max, unsigned int* index_fft_max, unsigned int* progress, char* progress_status)
{
   unsigned int i, n_data_bscan, n_data_fft_bscan;
   fvec arma_signal, arma_fft, arma_fft_red;
   float arma_fft_max, * ptr_signal = NULL, * ptr_fft = NULL;
   unsigned int i_ascan, i_fft_bscan;

   if (bscan == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (fft_bscan == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_samples == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_ascan == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_fft_points == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   n_data_bscan = n_ascan * n_samples;
   n_data_fft_bscan = n_ascan * n_fft_points;

   for (i_ascan = 0; i_ascan < n_ascan; i_ascan++)
   {
      if (progress_status != NULL) sprintf(progress_status, "Trigger Line %d", i_ascan);
      ptr_signal = bscan + (i_ascan * n_samples);
      arma_signal = fvec(ptr_signal, n_samples, false, true);

      //arma_fft = abs(fft(arma_signal, (n_fft_points - 1) * 2));
      arma_fft_red = arma_fft.subvec(1, n_fft_points);

      arma_fft_max = arma_fft_red.max(); 
      if (index_fft_max != NULL) *(index_fft_max + i_ascan) = (unsigned int)arma_fft_red.index_max();

      if (arma_fft_max > 0) arma_fft_red = arma_fft_red / arma_fft_max * numeric_limits<short int>::max();

      for (i = 0, i_fft_bscan = i_ascan * n_fft_points; i < n_fft_points && i_fft_bscan < n_data_fft_bscan; i++, i_fft_bscan++) fft_bscan[i_fft_bscan] = Round16(arma_fft_red[i]);

      if (fft_max != NULL) fft_max[i_ascan] = arma_fft_max;
      if (progress != NULL) (*progress)++;
   }
   return n_fft_points;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_int16_bcscan_fft(float* bscan,
   short int* fft_bscan_magnitude,
   short int* fft_bscan_phase,
   unsigned int n_samples,
   unsigned int n_ascan,
   unsigned int n_fft_points,
   unsigned int signal_start_gate,
   unsigned int signal_width_gate,
   short int* fft_cscan_magnitude,
   short int* fft_cscan_phase,
   short int* fft_cscan_position,
   unsigned int fft_start_gate,
   unsigned int fft_width_gate,
   float* fft_max,
   unsigned int* index_fft_max,
   int* signal_end,
   unsigned int* progress)
{
   unsigned int i, n_data_bscan, n_data_fft_bscan, fft_end_gate;
   fvec arma_signal, arma_fft_real, arma_fft_magnitude, arma_fft_phase;
   cx_fvec arma_fft, arma_fft_red;
   float arma_fft_max, * ptr_signal = NULL, * ptr_fft = NULL;
   unsigned int i_ascan, i_fft_bscan;
   short int int16_value_magnitude, int16_value_phase, peak;
   int* ptr_signal_end, default_signal_end = false;

   if (signal_end != NULL) ptr_signal_end = signal_end;
   else ptr_signal_end = &default_signal_end;

   if (bscan == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_samples == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_ascan == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_fft_points == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   n_data_bscan = n_ascan * n_samples;
   n_data_fft_bscan = n_ascan * n_fft_points;
   if (signal_start_gate + signal_width_gate > n_samples)
   {
      signal_start_gate = 0;
      signal_width_gate = n_samples;
   }
   if (fft_start_gate + fft_width_gate > n_fft_points)
   {
      fft_start_gate = 0;
      fft_width_gate = n_fft_points;
   }
   fft_end_gate = fft_start_gate + fft_width_gate;

   for (i_ascan = 0; !(*ptr_signal_end) && i_ascan < n_ascan; i_ascan++)
   {
      ptr_signal = bscan + (i_ascan * n_samples + signal_start_gate);
      arma_signal = fvec(ptr_signal, signal_width_gate, false, true);

      arma_fft = fft(arma_signal, (n_fft_points - 1) * 2);
      arma_fft_red = arma_fft.subvec(1, n_fft_points);
      //arma_fft_real = real(arma_fft_red);
      //arma_fft_magnitude = abs(arma_fft_real);
      //arma_fft_phase = atan(imag(arma_fft_red) / arma_fft_real) * 180 / (float)datum::pi;

      arma_fft_max = arma_fft_magnitude.max();

      if (arma_fft_max > 0)
         arma_fft_magnitude = arma_fft_magnitude / arma_fft_max * numeric_limits<short int>::max();

      if (fft_bscan_magnitude == NULL && fft_bscan_phase == NULL)
      {
         for (peak = numeric_limits<short int>::min(),
            i = fft_start_gate;
            !(*ptr_signal_end) &&
            i < fft_end_gate;
            i++)
         {
            int16_value_magnitude = Round16(arma_fft_magnitude[i]);
            int16_value_phase = Round16(arma_fft_phase[i]);
            if (peak < int16_value_magnitude)
            {
               peak = int16_value_magnitude;
               if (fft_cscan_magnitude != NULL) fft_cscan_magnitude[i_ascan] = int16_value_magnitude;
               if (fft_cscan_phase != NULL) fft_cscan_phase[i_ascan] = int16_value_phase;
               if (fft_cscan_position != NULL) fft_cscan_position[i_ascan] = i;
            }
         }
      }
      else
      {
         for (peak = numeric_limits<short int>::min(),
            i = 0,
            i_fft_bscan = i_ascan * n_fft_points;
            !(*ptr_signal_end) &&
            i < n_fft_points &&
            i_fft_bscan < n_data_fft_bscan;
            i++,
            i_fft_bscan++)
         {
            int16_value_magnitude = Round16(arma_fft_magnitude[i]);
            int16_value_phase = Round16(arma_fft_phase[i]);
            if (fft_bscan_magnitude != NULL) fft_bscan_magnitude[i_fft_bscan] = int16_value_magnitude;
            if (fft_bscan_phase != NULL) fft_bscan_phase[i_fft_bscan] = int16_value_phase;
            if (i >= fft_start_gate && i <= fft_end_gate)
            {
               if (peak < int16_value_magnitude)
               {
                  peak = int16_value_magnitude;
                  if (fft_cscan_magnitude != NULL) fft_cscan_magnitude[i_ascan] = int16_value_magnitude;
                  if (fft_cscan_phase != NULL) fft_cscan_phase[i_ascan] = int16_value_phase;
                  if (fft_cscan_position != NULL) fft_cscan_position[i_ascan] = i;
               }
            }
         }
      }

      if (index_fft_max != NULL) index_fft_max[i_ascan] = (unsigned int)arma_fft_magnitude.index_max();

      if (fft_max != NULL) fft_max[i_ascan] = arma_fft_max;

      if (progress != NULL) (*progress)++;
   }
   if (progress != NULL) (*progress) = n_ascan;
   return n_fft_points;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_int16_bscan_fft(float* bscan,
   short int* fft_bscan_magnitude,
   short int* fft_bscan_phase,
   unsigned int n_samples,
   unsigned int n_ascan,
   unsigned int n_fft_points,
   unsigned int signal_start_gate,
   unsigned int signal_width_gate,
   float* fft_max,
   unsigned int* index_fft_max,
   unsigned int* progress)
{
   unsigned int i, n_data_bscan, n_data_fft_bscan;
   fvec arma_signal, arma_fft_real, arma_fft_magnitude, arma_fft_phase;
   cx_fvec arma_fft, arma_fft_red;
   float arma_fft_max, * ptr_signal = NULL, * ptr_fft = NULL;
   unsigned int i_ascan, i_fft_bscan;
   short int int16_value_magnitude, int16_value_phase, peak;

   if (bscan == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_samples == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_ascan == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_fft_points == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   n_data_bscan = n_ascan * n_samples;
   n_data_fft_bscan = n_ascan * n_fft_points;
   if (signal_start_gate + signal_width_gate > n_samples)
   {
      signal_start_gate = 0;
      signal_width_gate = n_samples;
   }

   for (i_ascan = 0; i_ascan < n_ascan; i_ascan++)
   {
      ptr_signal = bscan + (i_ascan * n_samples + signal_start_gate);
      arma_signal = fvec(ptr_signal, signal_width_gate, false, true);

      arma_fft = fft(arma_signal, (n_fft_points - 1) * 2);
      arma_fft_red = arma_fft.subvec(1, n_fft_points);
      arma_fft_real = real(arma_fft_red);
      arma_fft_magnitude = abs(arma_fft_real);
      arma_fft_phase = atan(imag(arma_fft_red) / arma_fft_real) * 180 / (float)datum::pi;

      arma_fft_max = arma_fft_magnitude.max();

      if (arma_fft_max > 0)
         arma_fft_magnitude = arma_fft_magnitude / arma_fft_max * numeric_limits<short int>::max();

      for (peak = numeric_limits<short int>::min(),
         i = 0,
         i_fft_bscan = i_ascan * n_fft_points;
         i < n_fft_points &&
         i_fft_bscan < n_data_fft_bscan;
         i++,
         i_fft_bscan++)
      {
         int16_value_magnitude = Round16(arma_fft_magnitude[i]);
         int16_value_phase = Round16(arma_fft_phase[i]);
         if (fft_bscan_magnitude != NULL) fft_bscan_magnitude[i_fft_bscan] = int16_value_magnitude;
         if (fft_bscan_phase != NULL) fft_bscan_phase[i_fft_bscan] = int16_value_phase;
      }

      if (index_fft_max != NULL) index_fft_max[i_ascan] = (unsigned int)arma_fft_magnitude.index_max();

      if (fft_max != NULL) fft_max[i_ascan] = arma_fft_max;

      if (progress != NULL) (*progress)++;
   }
   if (progress != NULL) (*progress) = n_ascan;
   return n_fft_points;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_fft(float* signal, unsigned int n_signal_data, float* fft_signal, unsigned int n_fft_points, float* fft_max, unsigned int* index_fft_max)
{
   fvec arma_signal, arma_fft, arma_fft_red;
   float* ptr_fft = NULL;
   float arma_fft_max;

   if (signal == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (fft_signal == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_signal_data == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_fft_points == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);

   arma_signal = fvec(signal, n_signal_data, false, true);
   memset(fft_signal, 0, n_fft_points * sizeof(float));

   arma_fft = abs(fft(arma_signal, (n_fft_points - 1) * 2));
   arma_fft_red = arma_fft.subvec(1, n_fft_points);

   arma_fft_max = arma_fft_red.max();
   if (index_fft_max != NULL) *index_fft_max = (unsigned int)arma_fft_red.index_max();

   if (arma_fft_max > 0)
      arma_fft_red = arma_fft_red / arma_fft_max;

   ptr_fft = arma_fft_red.memptr();
   memcpy(fft_signal, ptr_fft, n_fft_points * sizeof(float));

   if (fft_max != NULL) *fft_max = arma_fft_max;

   return n_fft_points;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_int16_fft(float* signal,
   short int* fft_magnitude,
   short int* fft_phase,
   unsigned int n_samples,
   unsigned int n_fft_points,
   unsigned int signal_start_gate,
   unsigned int signal_width_gate,
   float* fft_max,
   unsigned int* index_fft_max)
{
   unsigned int i;
   fvec arma_signal, arma_fft_real, arma_fft_magnitude, arma_fft_phase;
   cx_fvec arma_fft, arma_fft_red;
   float arma_fft_max;
   short int int16_value_magnitude, int16_value_phase;

   if (signal == NULL) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_samples == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_fft_points == 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (signal_start_gate + signal_width_gate > n_samples)
   {
      signal_start_gate = 0;
      signal_width_gate = n_samples;
   }

   arma_signal = fvec(signal, signal_width_gate, false, true);
   arma_fft = fft(arma_signal, (n_fft_points - 1) * 2);
   arma_fft_red = arma_fft.subvec(1, n_fft_points);
   arma_fft_real = real(arma_fft_red);
   arma_fft_magnitude = abs(arma_fft_real);
   arma_fft_phase = atan(imag(arma_fft_red) / arma_fft_real) * 180 / (float)datum::pi;

   arma_fft_max = arma_fft_magnitude.max();
   if (index_fft_max != NULL) *index_fft_max = (unsigned int)arma_fft_magnitude.index_max();

   if (arma_fft_max > 0)
      arma_fft_magnitude = arma_fft_magnitude / arma_fft_max * numeric_limits<short int>::max();

   for (i = 0; i < n_fft_points; i++)
   {
      int16_value_magnitude = Round16(arma_fft_magnitude[i]);
      int16_value_phase = Round16(arma_fft_phase[i]);
      if (fft_magnitude != NULL) fft_magnitude[i] = int16_value_magnitude;
      if (fft_phase != NULL) fft_phase[i] = int16_value_phase;
   }

   if (fft_max != NULL) *fft_max = arma_fft_max;

   return n_fft_points;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_double_fft(double* in,
   unsigned int size_in,
   double* out,
   unsigned int size_out,
   double* fft_max)
{
   vec arma_in;
   vec arma_out;
   double* ptr_out = NULL;
   unsigned int arma_size_out;

   arma_in = vec(in, size_in, false, true);

   arma_out = abs(fft(arma_in));
   ptr_out = arma_out.memptr();

   arma_size_out = (unsigned int)arma_out.size();
   if (arma_size_out > size_out) arma_size_out = size_out;
   memcpy(out, ptr_out, arma_size_out * sizeof(double));

   if (fft_max != NULL) *fft_max = max(arma_out);
   return (int)arma_out.size();
}
//------------------------------------------------------------------------------
/**
   Funcion para encontrar el polyfit
   @param[in] x : parametros del vector X
   @param[in] y : parametros del vector Y
   @param[in] size : tamaño de los vectores "x", "y"
   @param[out] Coeficientes: vector de salida con el valor de los coeficientes del polinomio
   @param[out] Punto : vector de los puntos evaluados con los coeficientes en X.
   @param[in] size_ount : tamaño que tendra el vector de coeficientes.
   @param[in] N : grado del polinomio a evaluar.
*/
//------------------------------------------------------------------------------
int A_polyfitval_n_grado(float* x, float* y, int size, float* Coeficientes, float* puntos, int size_out, int N)
{
   mat Q, R;
   vec P;
   vec X = zeros<vec>(size);
   vec Y = zeros<vec>(size);
   int i, j;
   double temp;

   for (i = 0; i < size; i++)
   {
      X(i) = x[i];
      Y(i) = y[i];
   }
   /* construimos primero la Matriz Vandermonde */

   mat V = zeros<mat>(X.size(), N);
   vec V1;
   V1.ones(X.size());
   V = join_rows(V, V1);
   //for (i=N;i<=1;i--)
   i = N;
   while (i >= 1)
   {
      V.col(i - 1) = X % V.col(i);
      i--;
   }
   /*  Resolver por minimos cuadrados  */
   Q.zeros();
   R.zeros();

   qr_econ(Q, R, V);
   solve(P, R, (strans(Q) * Y));
   /* ------------------------------- */
   if (size_out == P.size())
   {
      //Retornamos los Coeficientes
      for (i = 0; i <= (int)P.size(); i++)
         Coeficientes[i] = (float)P[N - i];
      // Retornamos los puntos evaluados
      for (i = 0; i <= size; i++)
      {
         temp = Coeficientes[0];
         for (j = 1; j <= size_out; j++)
         {
            temp = temp + (Coeficientes[j] * pow(x[i], (float)(j)));
         }
         puntos[i] = (float)temp;
      }
      return 1;
   }
   else
      return -1;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_Distancias_Vectores(float* Vector1X,
   float* Vector1Y,
   int size_Vector1,
   float* Vector2X,
   float* Vector2Y,
   int size_Vector2,
   float* Distancias,
   int size_total)
{
   vec V1X = zeros<vec>(size_Vector1);
   vec V1Y = zeros<vec>(size_Vector1);
   vec V2X = zeros<vec>(size_Vector2);
   vec V2Y = zeros<vec>(size_Vector2);
   vec distancia = zeros<vec>(size_total);
   int i;

   if (size_total == (size_Vector1 * size_Vector2))
   {

      for (i = 0; i < size_Vector1; i++)
      {
         V1X(i) = (double)Vector1X[i];
         V1Y(i) = (double)Vector1Y[i];
      }

      for (i = 0; i < size_Vector2; i++)
      {
         V2X(i) = (double)Vector2X[i];
         V2Y(i) = (double)Vector2Y[i];
      }

      vec V2XX = repmat(V2X, size_Vector1, 1);
      vec V2YY = repmat(V2Y, size_Vector1, 1);


      mat V1XX = repmat(strans(V1X), size_Vector2, size_Vector1);
      V1XX.reshape(1, size_Vector2 * size_Vector1);

      mat V1YY = repmat(strans(V1Y), size_Vector2, size_Vector1);
      V1YY.reshape(1, size_Vector2 * size_Vector1);

      distancia = sqrt(square(strans(V1XX) - (V2XX)) + square(strans(V1YY) - (V2YY)));


      for (i = 0; i < size_total; i++)
         Distancias[i] = (float)distancia(i);
      return 1;
   }
   else
      return -1;
}
//------------------------------------------------------------------------------
/**
The main function that implements QuickSort
arr[] --> Array to be sorted,
low --> Starting index,
high --> Ending index
*/
//------------------------------------------------------------------------------
void A_QuickSort(unsigned char* array, int low, int high)
{
   int pivot, i, j;// , pi;
   unsigned char data;

   if (low < high)
   {
      /* pi is partitioning index, arr[p] is now
      at right place */
      pivot = array[high]; // pivot  
      i = (low - 1); // Index of smaller element  

      for (j = low; j <= high - 1; j++)
      {
         // If current element is smaller than the pivot  
         if (array[j] < pivot)
         {
            i++; // increment index of smaller element  
            data = array[i];
            array[i] = array[j];
            array[j] = data;
         }
      }
      data = array[i + 1];
      array[i + 1] = array[high];
      array[high] = data;
      //pi = i + 1;

      // Separately sort elements before  
      // partition and after partition  
      A_QuickSort(array, low, i);
      A_QuickSort(array, i + 2, high);
   }
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
unsigned char A_QuickSortMean(unsigned char *array, int low, int high)
{
   int j, i = (low - 1);
   unsigned char t, pivot = array[high];
   unsigned long sum = 0;

   if (low < high)
   {
      for (j = low; j < high; j++)
      {
         //if current element is smaller than pivot, increment the low element
         //swap elements at i and j
         if (array[j] <= pivot)
         {
            i++; // increment index of smaller element
            t = array[i];
            array[i] = array[j];
            array[j] = t;
         }
         sum += array[j];
      }
      t = array[i + 1];
      array[i + 1] = array[high];
      array[high] = t;
      pivot = i + 1;
      //sort the sub arrays independently
      A_QuickSort(array, low, pivot - 1);
      A_QuickSort(array, pivot + 1, high);
   }
   return (unsigned char)sum / (high - low);
}
//------------------------------------------------------------------------------
/**
Descripcion: Permite aplicar un filtrado a una matriz, utilizando el sparse.
 Se selecciona una ventana de lxl a la cual se le aplica un promedio o la mediana para restaurar la imagen.
 Se calcula utilizando el tamaño de la ventana l y el pixel central de la ventana,
 luego se aplica el promedio o mediana de los pixels adyacentes al central.
  \fn mat Image::Filtering(mat matrix, int l)
  \brief Aplica un filtrado usando el promedio o la mediana para remover ruido.
  \param matrix es la matriz con ruido a la cual se le aplicara el filtrado.
  \param l es el tamaño de la ventana
  \param flag es la bandera que indica si se efectua el promedio o la mediana. Donde el promedio es igual 0 y la mediana igual a 1
  \return filt_matrix: Retorna la matriz con el filtrado.
  \test filtering_median.cpp filtering_mean.cpp
  \n mat matrix;
  \n int l = 5;
  \n int flag = 0;
  \n Filtering(matrix, l, flag);
*/
//------------------------------------------------------------------------------
int A_ImageFilteringMean(unsigned char *image, int n_cols, int n_rows, int col_min, int col_max, int row_min, int row_max, int kernel_x, int kernel_y)
{
   uchar_mat windows(kernel_x, kernel_y);
   int i, j, k, kernel_x2 = kernel_x / 2, kernel_y2 = kernel_y / 2, size_kernel = kernel_x * kernel_y;
   uchar_vec v(size_kernel);
   uchar_mat matrix(image, n_cols, n_rows, false, false);
   uchar_mat filt_matrix(n_cols, n_rows); //Es necesario  
   unsigned long sum = 0;

   if (col_min >= col_max || row_min >= row_max) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_rows < row_max || n_cols < col_max) return ELOG(charEMATH_Parameter, EMATH_Parameter);

   for (i = col_min + kernel_x2; i < col_max - kernel_x2; i++)
   {
      for (j = row_min + kernel_y2; j < row_max - kernel_y2; j++)
      {
         //windows = matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2), false);
         windows = matrix.submat(i - kernel_x2, j - kernel_y2, i + kernel_x2, j + kernel_y2);
         //windows = matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2), false);
         v = vectorise(windows);
         sum = 0;
         for (k = 0; k < size_kernel; k++) sum += v[k];
         sum /= size_kernel;
         if (sum > 255) sum = 255;
         filt_matrix(i, j) = (unsigned char)sum;
         //matrix(i, j) = median(vector);
         //matrix(i, j) = median(vectorise(matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2))));
         //filt_matrix(i, j) = median(matrix);// (span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2)));
      }
   }
   memcpy(image, filt_matrix.memptr(), n_rows * n_cols);
   return 0;// filt_matrix;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_ImageFilteringMedian(unsigned char* image, int n_cols, int n_rows, int col_min, int col_max, int row_min, int row_max, int kernel_x, int kernel_y)
{
   uchar_mat windows(kernel_x, kernel_y);
   int i, j, kernel_x2 = kernel_x / 2, kernel_y2 = kernel_y / 2, size_kernel = kernel_x * kernel_y;
   uchar_vec v(size_kernel);
   uchar_mat matrix(image, n_cols, n_rows, false, false);
   uchar_mat filt_matrix(n_cols, n_rows); //Es necesario  
   unsigned long sum = 0;

   if (col_min >= col_max || row_min >= row_max) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_rows < row_max || n_cols < col_max) return ELOG(charEMATH_Parameter, EMATH_Parameter);

   for (i = col_min + kernel_x2; i < col_max - kernel_x2; i++)
   {
      for (j = row_min + kernel_y2; j < row_max - kernel_y2; j++)
      {
         //windows = matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2), false);
         windows = matrix.submat(i - kernel_x2, j - kernel_y2, i + kernel_x2, j + kernel_y2);
         //windows = matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2), false);
         v = vectorise(windows);
         //std::sort(v.begin(), v.end());
         A_QuickSort(v.memptr(), 0, (int)v.size()-1);
         filt_matrix(i, j) = size_kernel % 2 != 0 ? v[size_kernel / 2] : (v[(size_kernel - 1) / 2] + v[size_kernel / 2]) / 2;
         //matrix(i, j) = median(vector);
      }
   }
   memcpy(image, filt_matrix.memptr(), n_rows * n_cols);
   return 0;// filt_matrix;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int A_ImageFilteringMedianMean(unsigned char* image, int n_cols, int n_rows, int col_min, int col_max, int row_min, int row_max, int kernel_median_x, int kernel_median_y, int kernel_mean_x, int kernel_mean_y)
{
   int i, j, k, kernel_x2, kernel_y2, size_kernel;
   uchar_mat matrix(image, n_cols, n_rows, false, false);
   uchar_mat filt_matrix(n_cols, n_rows); //Es necesario  
   unsigned long sum = 0;

   if (col_min >= col_max || row_min >= row_max) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (n_rows < row_max || n_cols < col_max) return ELOG(charEMATH_Parameter, EMATH_Parameter);
   if (kernel_median_x <= 0 || kernel_median_y <= 0 || kernel_mean_x <= 0 || kernel_mean_y <= 0) return ELOG(charEMATH_Parameter, EMATH_Parameter);

   kernel_x2 = kernel_median_x / 2;
   kernel_y2 = kernel_median_y / 2;
   size_kernel = kernel_median_x * kernel_median_y;
   uchar_mat windows_median(kernel_median_x, kernel_median_y);
   uchar_vec v_median(size_kernel);
   for (i = col_min + kernel_x2; i < col_max - kernel_x2; i++)
   {
      for (j = row_min + kernel_y2; j < row_max - kernel_y2; j++)
      {
         //windows = matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2), false);
         windows_median = matrix.submat(i - kernel_x2, j - kernel_y2, i + kernel_x2, j + kernel_y2);
         //windows = matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2), false);
         v_median = vectorise(windows_median);
         //std::sort(v.begin(), v.end());
         A_QuickSort(v_median.memptr(), 0, size_kernel);
         filt_matrix(i, j) = size_kernel % 2 != 0 ? v_median[size_kernel / 2] : (v_median[(size_kernel - 1) / 2] + v_median[size_kernel / 2]) / 2;
         //matrix(i, j) = median(vector);
      }
   }
   //memcpy(image, filt_matrix.memptr(), n_rows * n_cols);

   kernel_x2 = kernel_mean_x / 2;
   kernel_y2 = kernel_mean_y / 2;
   size_kernel = kernel_mean_x * kernel_mean_y;
   uchar_mat windows_mean(kernel_mean_x, kernel_mean_y);
   uchar_vec v_mean(size_kernel);
   //if (kernel_median != kernel_mean)
   //{
   //   windows(kernel_mean, kernel_mean);
   //   v(size_kernel);
   //}
   for (i = col_min + kernel_x2; i < col_max - kernel_x2; i++)
   {
      for (j = row_min + kernel_y2; j < row_max - kernel_y2; j++)
      {
         //windows = matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2), false);
         windows_mean = filt_matrix.submat(i - kernel_x2, j - kernel_x2, i + kernel_y2, j + kernel_y2);
         //windows = matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2), false);
         v_mean = vectorise(windows_mean);
         sum = 0;
         for (k = 0; k < size_kernel; k++) sum += v_mean[k];
         sum /= size_kernel;
         if (sum > 255) sum = 255;
         matrix(i, j) = (unsigned char)sum;
         //matrix(i, j) = median(vector);
         //matrix(i, j) = median(vectorise(matrix(span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2))));
         //filt_matrix(i, j) = median(matrix);// (span(i - kernel2, i + kernel2), span(j - kernel2, j + kernel2)));
      }
   }
   //memcpy(image, filt_matrix.memptr(), n_rows * n_cols);
   //memcpy(image, matrix.memptr(), n_rows * n_cols);
   return 0;// filt_matrix;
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
template <typename T>
void MATH_LowPassFilter(T cutoff_frequency, T* coefficients, int n_coefficients)
{
    T win[255];
    int k;
    T sB;
    for (k = 0; k < 255; k++) win[k] = 0;
    sB = 0;

    // Calcular ventana de Hamming
    for (k = 0; k < n_coefficients; k++) win[k] = (T)0.54 - (T)0.46 * cos(2 * (T)M_PI * k / n_coefficients);
    for (k = 0; k < n_coefficients / 2; k++)
    {
        coefficients[k] = win[k] * sin((T)M_PI * cutoff_frequency * (k - n_coefficients / 2)) / (k - n_coefficients / 2);
        sB = sB + coefficients[k];
    }

    coefficients[n_coefficients / 2] = win[n_coefficients / 2] * (T)M_PI * cutoff_frequency;
    sB = sB + coefficients[n_coefficients / 2];

    for (k = n_coefficients / 2 + 1; k < n_coefficients; k++)
    {
        if ((k - n_coefficients / 2) != 0) coefficients[k] = win[k] * sin((T)M_PI * cutoff_frequency * (k - n_coefficients / 2)) / (k - n_coefficients / 2);
        sB = sB + coefficients[k];
    }

    // Normalización para ganancia unidad a frecuencia cero:
    for (k = 0; k < n_coefficients && sB != 0; k++) coefficients[k] = coefficients[k] / sB;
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
template <typename T>
void MATH_SpectralInversion(T* coefficients, int n_coefficients)
{
    int i, m;

    m = (n_coefficients + 1) / 2;
    for (i = 0; i < n_coefficients; i++) coefficients[i] = -coefficients[i];
    coefficients[m] = 1 + coefficients[m];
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
template <typename T>
void BandPassFilter(T low_frequency, T high_frequency, T* coefficients, int n_coefficients)
{
    vector<T> coefficients_low;
    int k;
    T max = numeric_limits<T>::min();

    coefficients_low.resize(n_coefficients);

    MATH_LowPassFilter(low_frequency, &coefficients_low[0], n_coefficients);    // Paso-bajo en fb
    MATH_LowPassFilter(high_frequency, coefficients, n_coefficients);   // Paso-bajo en fa
    MATH_SpectralInversion(coefficients, n_coefficients);               // Paso-alto en fa
    for (k = 0; k < n_coefficients; k++)
    {
        coefficients[k] = coefficients_low[k] + coefficients[k];        // Notch entre fb y fa
        if (max < coefficients[k]) max = coefficients[k];
    }
    MATH_SpectralInversion(coefficients, n_coefficients);               // Paso-banda entre fb y fa
    if (max > 0)
    {
        for (k = 0; k < n_coefficients; k++) coefficients[k] = coefficients[k] / max;
    }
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
void MATH_BandPassFilter_float(float low_frequency, float high_frequency,float* coefficients, int n_coefficients)
{
    BandPassFilter(low_frequency, high_frequency, coefficients, n_coefficients);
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
void MATH_BandPassFilter_double(double low_frequency, double high_frequency, double* coefficients, int n_coefficients)
{
    BandPassFilter(low_frequency, high_frequency, coefficients, n_coefficients);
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
//template <typename T_fir>
//void BandPassFilter(T_fir low_frequency, T_fir high_frequency, T_fir*coefficients, int n_coefficients)
//{
//    vector<T> coefficients_low;
//    int k;
//    T max = numeric_limits<T>::min();
//
//    coefficients_low.resize(n_coefficients);
//
//    MATH_LowPassFilter(low_frequency, &coefficients_low[0], n_coefficients);    // Paso-bajo en fb
//    MATH_LowPassFilter(high_frequency, coefficients, n_coefficients);   // Paso-bajo en fa
//    MATH_SpectralInversion(coefficients, n_coefficients);               // Paso-alto en fa
//    for (k = 0; k < n_coefficients; k++)
//    {
//        coefficients[k] = coefficients_low[k] + coefficients[k];        // Notch entre fb y fa
//        if (max < coefficients[k]) max = coefficients[k];
//    }
//    MATH_SpectralInversion(coefficients, n_coefficients);               // Paso-banda entre fb y fa
//    if (max > 0)
//    {
//        for (k = 0; k < n_coefficients; k++) coefficients[k] = coefficients[k] / max;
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
float MATH_GetFIRFilter(float low_frequency, float high_frequency, float sampling_frequency, int n_coefficients, float *coefficients, float *fft)
{
    int k = 0;
    float max, fa_max;
    int result;
    vector<float> coeff;
    FILE* fd = NULL;

    if (sampling_frequency > 0)
    {
        coeff.resize(n_coefficients + 1);
        fa_max = sampling_frequency / 2 - sampling_frequency / n_coefficients;
        if (high_frequency > fa_max) high_frequency = sampling_frequency / 2;
        MATH_BandPassFilter_float(2 * low_frequency / sampling_frequency, 2 * high_frequency / sampling_frequency, coefficients, n_coefficients);
        if (fft != NULL && (result = A_fft(&coefficients[0], n_coefficients, fft, n_coefficients / 2 + 1, &max, NULL)) < 0)
            { RLOG(result); }
        else
        {
            fd = fopen("sw_mcfir.txt", "w+");
            for (int j = 0; fd != NULL && j < n_coefficients; j++) fprintf(fd, "%f ", coefficients[j]);
            if (fd != NULL) fclose(fd);
        }
    }
    return max != 0 ? 1 / max : 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_SPECKLE(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan)
{

    speckle_.Get(ptr_data_in, ptr_data_out, n_samples, n_ascan, &logarithmic_);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int SPECKLE_Set(char* file, float sampling_frequency, short max_signal)
{
    speckle_.Set(file, sampling_frequency, max_signal);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int SPECKLE_Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan, int multithread)
{
    speckle_.Get(ptr_data_in, ptr_data_out, n_samples, n_ascan, &logarithmic_, multithread == 1);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_HILBERT_Set(char* file)
{
    return hilbert_.Set(file);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_HILBERT_Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan)
{
    return hilbert_.Get(ptr_data_in, ptr_data_out, n_samples, n_ascan);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int MATH_HILBERT_GetBScan(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_data)
//{
//    return hilbert_.Get(ptr_data_in, ptr_data_out, n_data);
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_WAVELET_Set(char* file, float sampling_frequency)
{
    return wavelet_.Set(file, sampling_frequency);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_WAVELET_Get(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan, bool save)
{
    wavelet_.Get(ptr_data_in, ptr_data_out, n_samples, n_ascan, save);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_WAVELET_GetBScan(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_data)
{
    wavelet_.Get(ptr_data_in, ptr_data_out, n_data);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_WAVELET_SetHilbertEnabled(int data)
{
    wavelet_.HilbertEnabled(data != 0);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_WAVELET_GetHilbertEnabled(void)
{
    return wavelet_.HilbertEnabled() ? 1 : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int SPECKLE_LogarithmicEnabled(void)
{
    return (speckle_.Enabled() && speckle_.LogarithmicEnabled() && logarithmic_.Enabled()) ? 1 : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_GetWaveletEnabled(void)
{
    return wavelet_.Enabled() ? 1 : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_SetWaveletEnabled(int data)
{
    wavelet_.Enabled(data != 0);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_GetSpeckleEnabled(void)
{
    return speckle_.Enabled() ? 1 : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_SetSpeckleEnabled(int data)
{
    speckle_.Enabled(data != 0);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_LoadConfig(char* file)
{
    CXML_Config cfg(file);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_Init(void)
{
    CXML_Config cfg();
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void MATH_PrintConfig(char *file)
{
    FILE* f = NULL;
    time_t t;
    char str[255], math_version[255], arma_version[255], blas_version[255];
    arma::arma_config cfg;

    if (file != NULL) f = fopen(file, "wt");
    else f = fopen("MATHLIB_CONFIG.TXT", "wt");
    if (f != NULL)
    {
        time(&t);
        strftime(str, sizeof(str), "%a %b %d %T %Y", localtime(&t));
        MATH_LibraryVersion(math_version);
        MATH_AlgebraLibraryVersion(arma_version);
        MATH_BLASLibraryVersion(blas_version);
        fprintf(f, "\r%s   MathLib v%s - AlgebraLib v%s - BLASLib %s", str, math_version, arma_version, blas_version);
        fprintf(f, "\r--------------------------------------------------------------------------------\r");
        fprintf(f, "\r [ARMA_MAT_PREALLOC]                  (%d)\tThe number of pre-allocated elements used by matrices and vectors.", (int)cfg.mat_prealloc);
        fprintf(f, "\r [ARMA_OPENMP_THRESHOLD]              (%d)\tThe minimum number of elements in a matrix to enable OpenMP based parallelisation of computationally expensive element-wise functions.",(int)cfg.mp_threshold);
        fprintf(f, "\r [ARMA_OPENMP_THREADS]                (%d)\tThe maximum number of threads for OpenMP based parallelisation of computationally expensive element-wise functions.", (int)cfg.mp_threads);
        fprintf(f, "\r [ARMA_WARN_LEVEL]                    (%d)\tThe level of warning messages printed to ARMA_CERR_STREAM.", (int)cfg.warn_level);
        fprintf(f, "\r                                          \t\t0 = no warnings; generally not recommended.");
        fprintf(f, "\r                                          \t\t1 = only critical warnings about arguments and/or data which are likely to lead to incorrect results.");
        fprintf(f, "\r                                          \t\t2 = as per level 1, and warnings about poorly conditioned systems (low rcond) detected by solve(), spsolve(), etc.");
        fprintf(f, "\r                                          \t\t3 = as per level 2, and warnings about failed decompositions, failed saving/loading, etc.");
        fprintf(f, "\r");
        fprintf(f, "\r [ARMA_OPTIMISE_BAND]                 %sOptimised handling of band matrices by solve() and chol()", cfg.optimise_band ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_OPTIMISE_SYM]                  %sOptimised handling of symmetric/hermitian matrices by various functions: solve(), inv(), pinv(), expmat(), logmat(), sqrtmat(), rcond(), rank()", cfg.optimise_sym ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_OPTIMISE_INVEXPR]              %sOptimised handling of inv() and inv_sympd() within compound expressions.", cfg.optimise_invexpr ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_CHECK_CONFORMANCE]             %sConformance checks for bounds and size.", cfg.check_conform ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_CHECK_NONFINITE]               %sChecking for nonfinite matrices.", cfg.check_nonfinite ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_USE_LAPACK]                    %sUse of LAPACK, or a high-speed replacement for LAPACK, it is required for functions such as svd(), inv(), eig_sym(), solve(), etc...", cfg.lapack ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_USE_BLAS]                      %sUse of BLAS, or a high-speed replacement for BLAS, it is used for matrix multiplication.", cfg.blas ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r                                                \tWithout BLAS, Armadillo will use a built-in matrix multiplication routine, which might be slower for large matrices.");
        fprintf(f, "\r [ARMA_USE_ATLAS]                     %sSupport for ATLAS is deprecated and will be removed", cfg.atlas ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_USE_NEWARP]                    %sThe built-in partial emulation of ARPACK.", cfg.newarp ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r                                                \tThis is used for eigen decompositions of real (non-complex) sparse matrices, eg. eigs_sym(), svds()");
        fprintf(f, "\r [ARMA_USE_ARPACK]                    %sUse of ARPACK, or a high-speed replacement for ARPACK.", cfg.arpack ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r                                                \tArmadillo requires ARPACK for the eigen decomposition of complex sparse matrices, ie. eigs_gen(), eigs_sym() and svds().");
        fprintf(f, "\r                                                \tIf use of NEWARP is disabled, ARPACK will also be used for the eigen decomposition of real sparse matrices.");
        fprintf(f, "\r [ARMA_USE_SUPERLU]                   %sUse of SuperLU, which is used by spsolve() for finding the solutions of sparse systems, as well as eigs_sym() and eigs_gen() in shift-invert mode.", cfg.superlu ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r                                                \tYou will need to link with the superlu library, for example -lsuperlu.");
        fprintf(f, "\r [ARMA_USE_HDF5]                      %sThe ability to save and load matrices stored in the HDF5 format.", cfg.hdf5 ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r                                                \tThe hdf5.h header file must be available on your system and you will need to link with the hdf5 library (eg. -lhdf5).");
        fprintf(f, "\r [ARMA_GOOD_COMPILER]                 %s", cfg.good_comp ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_EXTRA_...]                     %s", cfg.extra_code ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_HAVE_CXX14]                    %s", cfg.cxx14 ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_HAVE_CXX17]                    %s", cfg.cxx17 ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_HAVE_CXX20]                    %s", cfg.cxx20 ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_HAVE_CXX23]                    %s", cfg.cxx23 ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_USE_STD_MUTEX]                 %sUse of std::mutex.", cfg.std_mutex ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [_POSIX_C_SOURCE]                    %s", cfg.posix ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_USE_WRAPPER]                   %sDirectly link with BLAS, LAPACK, etc instead of the Armadillo runtime library.", cfg.wrapper ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r                                                \tYou will need to link your programs directly with -lopenblas -llapack instead of -larmadillo.");
        fprintf(f, "\r [ARMA_USE_OPENMP]                    %sUse OpenMP for parallelisation of computationally expensive element-wise operations (such as exp(), log(), cos(), etc).", cfg.openmp ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r                                                \tAutomatically enabled when using a compiler which has OpenMP 3.1+ active (eg. the -fopenmp option for gcc and clang).");
        fprintf(f, "\r [ARMA_USE_FORTRAN_HIDDEN_ARGS]       %sUse so-called 'hidden arguments' when calling BLAS and LAPACK functions.", cfg.hidden_args ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r                                                \tEnabled by default.See Fortran argument passing conventions for more details.");
        fprintf(f, "\r [ARMA_FAST_MATH]                     %sUse Intel TBB scalable_malloc() and scalable_free() instead of standard malloc() and free().", cfg.fast_math ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_DONT_PRINT_FAST_MATH_WARNING]  %s", cfg.fast_math_warn ? "(ENABLED)\t\t" : "(DISABLED)\t");
        fprintf(f, "\r [ARMA_DONT_TREAT_TEXT_AS_BINARY]     %s", cfg.text_as_binary ? "(ENABLED)\t\t" : "(DISABLED)\t");

#if defined(ARMA_USE_FFTW3)
        fprintf(f, "\r [ARMA_USE_FFTW3]                     (ENABLED)\t\tAllow the use of the FFTW3 library by fft() and ifft() functions you will need to link with the FFTW3 library (eg. -lfftw3).");
#else
        fprintf(f, "\r [ARMA_USE_FFTW3]                     (DISABLED)\tAllow the use of the FFTW3 library by fft() and ifft() functions you will need to link with the FFTW3 library (eg. -lfftw3).");
#endif
#if defined(ARMA_64BIT_WORD)
        fprintf(f, "\r [ARMA_64BIT_WORD]                    (ENABLED)\t\tAvailable matrices/vectors capable of holding more than 4 billion elements.");
        fprintf(f, "\r                                               \t\tNote that ARMA_64BIT_WORD is automatically enabled when std::size_t has 64 bits and ARMA_32BIT_WORD is not defined.");
#else
        fprintf(f, "\r [ARMA_64BIT_WORD]                    (DISABLED)\tAvailable matrices/vectors capable of holding more than 4 billion elements.");
        fprintf(f, "\r                                                \tNote that ARMA_64BIT_WORD is automatically enabled when std::size_t has 64 bits and ARMA_32BIT_WORD is not defined.");
#endif
#if defined(ARMA_SUPERLU_INCLUDE_DIR)
        fprintf(f, "\r [ARMA_SUPERLU_INCLUDE_DIR]           ('')", (char *)ARMA_SUPERLU_INCLUDE_DIR);
#else
        fprintf(f, "\r [ARMA_SUPERLU_INCLUDE_DIR]           (DISABLED)");
#endif
        fflush(f);
    }
    fclose(f);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_SetLogarithmicDynamicRange(float data)
{
    logarithmic_.SetDynamicRange(data);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_SetMaxSignalAmplitude(int data)
{
    logarithmic_.SetLinearRange(data);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_LogarithmicEnabled(int data)
{
    logarithmic_.Enabled(data);
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MATH_GetLogarithm(short int* ptr_data_in, short int* ptr_data_out, unsigned long n_samples, unsigned long n_ascan)
{
    logarithmic_.Get(ptr_data_in, ptr_data_out, n_samples * n_ascan);
    return EMATH_NONE;
}
