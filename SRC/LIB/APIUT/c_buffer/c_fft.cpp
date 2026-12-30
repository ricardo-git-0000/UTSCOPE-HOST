// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_fft.h"
#include "log.h"
#include "ut_error_code.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "utils.h"
#include "fileformat.h"
//#include "api_math.h"
#include "mathlib.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

TPtrBufferScanFFT_BScan gb_buffer_fft_bscan_swap = {NULL, NULL};

// _____________________________________________________________________________
// ------ CFFT class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CFFT::CFFT (int ch)
{
   this->n_fft_points_ = 0;
   this->fft_cscan_ = false;
   this->fft_signal_type_ = 0;
   this->signal_start_gate_ = -1;
   this->signal_end_gate_ = -1;
   this->signal_width_gate_ = -1;
   this->fft_start_gate_frequency_ = 0;
   this->fft_width_gate_frequency_ = 100;
   this->fft_resolution_ = 1;
   this->fft_start_gate_point_ = 0;
   this->fft_end_gate_point_ = 1;
   this->fft_width_gate_point_ = 1;
   this->n_samples_ = 0;
   this->n_lines_trg_ = 0;
   this->n_lines_aux_ = 0;
   this->sw_scan_gate_ = -1;
   this->hw_scan_gate_ = -1;
   this->sampling_frequency_ = 20;
   this->save_data_ = false;
   this->low_frequency_system_ = false;
   this->buffer_fft_bscan_.magnitude = NULL;
   this->buffer_fft_bscan_.phase = NULL;
   this->buffer_fft_cscan_.magnitude = NULL;
   this->buffer_fft_cscan_.phase = NULL;
   this->buffer_fft_cscan_.frequency_position = NULL;
   this->buffer_fft_cscan_.max = NULL;
   this->buffer_fft_cscan_.index_max = NULL;
   this->enabled_ = false;
   this->get_fft_bscan_magnitude_ = true;
   this->get_fft_bscan_phase_ = true;
   this->get_fft_cscan_max_ = true;
   this->get_fft_cscan_index_max_ = true;
   this->get_fft_cscan_magnitude_ = true;
   this->get_fft_cscan_phase_ = true;
   this->get_fft_cscan_frequency_position_ = true;
   this->ch_ = ch;
   this->auxiliar_index_bscan_ = 0;
   this->update_scan_data_ = true;
   this->processing_ = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CFFT::~CFFT()
{
   MemoryFree();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::UpdateConfig (bool lshift)
{
#if defined(_API_MATH)
int result;
unsigned long n_lines_trg, n_lines_aux, n_samples;
float data_float;

   if (enabled_)
   {
      if ((result = UT_GetScanLinesTrigger()) < 0)
         return RLOG(result);
      n_lines_trg = result;

      if ((result = UT_GetScanLinesAuxiliar()) < 0)
         return RLOG(result);
      n_lines_aux = result;

      if ((result = UT_GetAScanDataNumber(ch_)) < 0)
         return RLOG(result);
      n_samples = result;

      // Sampling Frequency
      if ((data_float = UT_GetSamplingFrequency(ch_)) < 0)
         return (int)RLOG(data_float);
      if (data_float != sampling_frequency_) SetUpdateFlag();
      sampling_frequency_ = data_float;

      result = UT_InfoBandwidthSystem();
      if ((result == 1) != low_frequency_system_) SetUpdateFlag();
      low_frequency_system_ = (result == 1);

      if ((result = MemoryResize (  n_lines_trg,
                                    n_lines_aux,
                                    n_samples,
                                    lshift)) < 0)
//                                    false)) < 0)
         return RLOG(result);

      if (sw_scan_gate_ >= 0)
      {
         if ((result = UT_GetSWGateStartSamples (sw_scan_gate_, ch_)) < 0)
            return RLOG(result);
         if (fft_signal_type_ == 1 && signal_start_gate_ != result) SetUpdateFlag();
         signal_start_gate_ = result;
         if (signal_start_gate_ > (unsigned int)n_samples_) signal_start_gate_ = n_samples_;

         if ((result = UT_GetSWGateWidthSamples (sw_scan_gate_, ch_)) < 0)
            return RLOG(result);
         if (fft_signal_type_ == 1 && signal_width_gate_ != result) SetUpdateFlag();
         signal_width_gate_ = result;
      }
      else if (hw_scan_gate_ >= 0)
      {
         signal_end_gate_ = signal_start_gate_ + signal_width_gate_;
         if ((result = UT_GetHWGateStartSamples (hw_scan_gate_, ch_)) < 0)
            return RLOG(result);
         if (fft_signal_type_ == 1 && signal_start_gate_ != result) SetUpdateFlag();
         signal_start_gate_ = result;
         if (signal_start_gate_ > (unsigned int)n_samples_) signal_start_gate_ = n_samples_;

         if ((result = UT_GetHWGateWidthSamples (hw_scan_gate_, ch_)) < 0)
            return RLOG(result);
         if (fft_signal_type_ == 1 && signal_width_gate_ != result) SetUpdateFlag();
         signal_width_gate_ = result;

         signal_end_gate_ = signal_start_gate_ + signal_width_gate_;
      }
   }
   else MemoryFree();
#else
   MemoryFree();
#endif
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFFT::MemoryResize_Swap (void)
{
#if defined(_API_MATH)
   // Memory Resize --> (FFT Magnitude) Data Scan
   if (get_fft_bscan_magnitude_)
   {
      gb_buffer_fft_bscan_swap.magnitude = CBufferScan_Resize (   gb_buffer_fft_bscan_swap.magnitude,
                                                                  n_lines_trg_,
                                                                  1,
                                                                  n_fft_points_,
                                                                  sizeof(short int),
                                                                  false,
                                                                  "DSP FFT B-Scan Swap (Magnitude)");
   }

   // Memory Resize --> (FFT Phase) Data Scan
   if (get_fft_bscan_phase_)
   {
      gb_buffer_fft_bscan_swap.phase = CBufferScan_Resize ( gb_buffer_fft_bscan_swap.phase,
                                                            n_lines_trg_,
                                                            1,
                                                            n_fft_points_,
                                                            sizeof(short int),
                                                            false,
                                                            "DSP FFT B-Scan Swap (Phase)");
   }
   SetUpdateFlag();
#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::MemoryResize (   unsigned long n_lines_trg,
                           unsigned long n_lines_aux,
                           int n_samples,
                           bool lshift)
{
#if defined(_API_MATH)
unsigned long i;
char str[255];

   if (enabled_)
   {
      if (n_samples != n_samples_ || n_lines_trg != n_lines_trg_ || n_lines_aux != n_lines_aux_)
      {
         n_lines_trg_ = n_lines_trg;
         n_lines_aux_ = n_lines_aux;
         n_samples_ = n_samples;
         n_fft_points_ = n_samples_ / 2 + 1;

         fft_frequency_values_.resize(n_fft_points_);

         fft_resolution_ = sampling_frequency_ * (float)1000. / ((float)2. * (n_fft_points_ - 1));
         for (i=0; i<n_fft_points_; i++)
            fft_frequency_values_[i] = i * fft_resolution_;

         // Memory Resize --> (FFT Magnitude) Data Scan
         if (get_fft_bscan_magnitude_)
         {
            sprintf(str, "(Ch %d) DSP FFT B-Scan (Magnitude)",ch_);
            buffer_fft_bscan_.magnitude = CBufferScan_Resize ( buffer_fft_bscan_.magnitude,
                                                               n_lines_trg,
                                                               1,
                                                               n_fft_points_,
                                                               sizeof(short int),
                                                               lshift,
                                                               AnsiString(str));
         }

         // Memory Resize --> (FFT Phase) Data Scan
#if defined(_FFT_PHASE)
         if (get_fft_bscan_phase_)
         {
            sprintf(str, "(Ch %d) DSP FFT B-Scan (Phase)",ch_);
            buffer_fft_bscan_.phase = CBufferScan_Resize (  buffer_fft_bscan_.phase,
                                                            n_lines_trg,
                                                            1,
                                                            n_fft_points_,
                                                            sizeof(short int),
                                                            lshift,
                                                            AnsiString(str));
         }
#endif

         // Memory Resize --> (FFT index Max) Data Scan
         if (get_fft_cscan_index_max_)
         {
            sprintf(str, "(Ch %d) DSP FFT C-Scan (Index Maximum)",ch_);
            buffer_fft_cscan_.index_max = CBufferScan_Resize ( buffer_fft_cscan_.index_max,
                                                               n_lines_trg,
                                                               n_lines_aux,
                                                               1,
                                                               sizeof(unsigned int),
                                                               lshift,
                                                               AnsiString(str));
         }

#if defined(_CSCAN_FFT)
         // Memory Resize --> (FFT Max) Data Scan
         if (get_fft_cscan_max_)
         {
            sprintf(str, "(Ch %d) DSP FFT C-Scan (Maximum)",ch_);
            buffer_fft_cscan_.max = CBufferScan_Resize ( buffer_fft_cscan_.max,
                                                         n_lines_trg,
                                                         n_lines_aux,
                                                         1,
                                                         sizeof(float),
                                                         lshift,
                                                         AnsiString(str));
         }

         // Memory Resize --> (FFT Magnitude) C-Scan Gate
         if (get_fft_cscan_magnitude_)
         {
            sprintf(str, "(Ch %d) DSP FFT C-Scan (Magnitude)",ch_);
            buffer_fft_cscan_.magnitude = CBufferScan_Resize ( buffer_fft_cscan_.magnitude,
                                                               n_lines_trg,
                                                               n_lines_aux,
                                                               1,
                                                               sizeof(short int),
                                                               lshift,
                                                               AnsiString(str));
         }

         // Memory Resize --> (FFT Phase) C-Scan Gate
#if defined(_FFT_PHASE)
         if (get_fft_cscan_phase_)
         {
            sprintf(str, "(Ch %d) DSP FFT C-Scan (Phase)",ch_);
            buffer_fft_cscan_.phase = CBufferScan_Resize (  buffer_fft_cscan_.phase,
                                                            n_lines_trg,
                                                            n_lines_aux,
                                                            1,
                                                            sizeof(short int),
                                                            lshift,
                                                            AnsiString(str));
         }
#endif

         // Memory Resize --> (FFT Frequency) C-Scan Gate
         if (get_fft_cscan_frequency_position_)
         {
            sprintf(str, "(Ch %d) DSP FFT C-Scan (Frequency)",ch_);
            buffer_fft_cscan_.frequency_position = CBufferScan_Resize ( buffer_fft_cscan_.frequency_position,
                                                                        n_lines_trg,
                                                                        n_lines_aux,
                                                                        1,
                                                                        sizeof(short int),
                                                                        lshift,
                                                                        AnsiString(str));
         }
         UpdateFFTGateFrequency();
#endif
      }
   }
#endif
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::MemoryFree(void)
{
//int i;

   // Memory Resize --> (FFT Magnitude) Data Scan
   if (buffer_fft_bscan_.magnitude != NULL)
   {
      delete buffer_fft_bscan_.magnitude;
      buffer_fft_bscan_.magnitude = NULL;
   }

   // Memory Resize --> (FFT Phase) Data Scan
   if (buffer_fft_bscan_.phase != NULL)
   {
      delete buffer_fft_bscan_.phase;
      buffer_fft_bscan_.phase = NULL;
   }

   // Memory Resize --> (FFT Max) Data Scan
   if (buffer_fft_cscan_.max != NULL)
   {
      delete buffer_fft_cscan_.max;
      buffer_fft_cscan_.max = NULL;
   }

   // Memory Resize --> (FFT Index Max) Data Scan
   if (buffer_fft_cscan_.index_max != NULL)
   {
      delete buffer_fft_cscan_.index_max;
      buffer_fft_cscan_.index_max = NULL;
   }

   // Memory Resize --> (FFT Magnitude) C-Scan Gate
   if (buffer_fft_cscan_.magnitude != NULL)
   {
      delete buffer_fft_cscan_.magnitude;
      buffer_fft_cscan_.magnitude = NULL;
   }

   // Memory Resize --> (FFT Phase) C-Scan Gate
   if (buffer_fft_cscan_.phase != NULL)
   {
      delete buffer_fft_cscan_.phase;
      buffer_fft_cscan_.phase = NULL;
   }

   // Memory Resize --> (FFT Frequency) C-Scan Gate
   if (buffer_fft_cscan_.frequency_position != NULL)
   {
      delete buffer_fft_cscan_.frequency_position;
      buffer_fft_cscan_.frequency_position = NULL;
   }
   fft_frequency_values_.clear();

   n_lines_trg_ = 0;
   n_lines_aux_ = 0;
   n_samples_ = 0;
   n_fft_points_ = 0;
   ResetUpdateFlag();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::UpdateScanData ( CBufferScan *ptrbuffer_data,
                           unsigned long index_aux,
                           unsigned int *progress_trigger,
                           int *signal_end)
{
int result;

   if (update_scan_data_ && enabled_ && ptrbuffer_data != NULL)
   {
      if ((result = GetFFT (  ptrbuffer_data,
                              0,
                              index_aux,
                              n_lines_trg_,
                              signal_end,
                              progress_trigger)) < 0)
         return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::SaveData ( float *signal,
                     short int *fft_magnitude,
                     short int *fft_phase,
                     float fft_max,
                     unsigned int index_fft_max,
                     char *file)
{
FILE *f = NULL;
unsigned short data_ushort;
////unsigned long n_data;
int result;
char file_name[255];

   if (  signal == NULL ||
         fft_magnitude == NULL ||
         fft_phase == NULL) return EUT_NONE;

   if (file == NULL) sprintf(file_name, "SW_FFT_Ch%d.DAT", ch_);
   else strcpy(file_name, file);
   try
   {
      if ((f = fopen(file_name,"wb")) == NULL) return ELOG(charEUT_FILE,EUT_FILE);

      // Mascara Big-Little Endian
      data_ushort = 0x1234;
      fwrite((unsigned short *)&data_ushort, sizeof(unsigned short),1,f);

      // Type
      if ((result = WriteField (f, fft_signal_type_)) < 0)
         return RLOG(result);

      // Sampling Frequency
      if ((result = WriteField (f, sampling_frequency_)) < 0)
         return RLOG(result);

      // Signal Start Gate
      if ((result = WriteField (f, (unsigned long)signal_start_gate_)) < 0)
         return RLOG(result);

      // Signal Width Gate
      if ((result = WriteField (f, (unsigned long)signal_width_gate_)) < 0)
         return RLOG(result);

      // Signal End Gate
      if ((result = WriteField (f, (unsigned long)signal_end_gate_)) < 0)
         return RLOG(result);

      // N Samples
      if ((result = WriteField (f, n_samples_)) < 0)
         return RLOG(result);

      // FFT Resolution
      if ((result = WriteField (f, fft_resolution_)) < 0)
         return RLOG(result);

      // Original Signal
      if ((result = WriteField (f, signal, (unsigned long)n_samples_)) < 0)
         return RLOG(result);

      // N FFT Points
      if ((result = WriteField (f, (unsigned long)n_fft_points_)) < 0)
         return RLOG(result);

      // FFT Magnitude Signal
      if ((result = WriteField (f, fft_magnitude, (unsigned long)n_fft_points_)) < 0)
         return RLOG(result);

      // FFT Phase Signal
      if ((result = WriteField (f, fft_phase, (unsigned long)n_fft_points_)) < 0)
         return RLOG(result);

      // FFT Max.
      if ((result = WriteField (f, fft_max)) < 0)
         return RLOG(result);

      // Index FFT Max.
      if ((result = WriteField (f, (unsigned long)index_fft_max)) < 0)
         return RLOG(result);

      // N FFT Frequency Values
//      n_data = fft_frequency_values_.size();
//      if ((result = WriteField (f, (unsigned long)n_data)) < 0)
//         return RLOG(result);

      // FFT Frequency Values
      if ((result = WriteField (f, &fft_frequency_values_[0], (unsigned long)fft_frequency_values_.size())) < 0)
         return RLOG(result);
   }
   __finally
   {
      if (f != NULL) fclose(f);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::GetFFT (   CBufferScan *buffer_float_data,
                     unsigned long index_trg,
                     unsigned long index_aux,
                     unsigned long n_signals,
                     int *signal_end,
                     unsigned int *progress_trigger)
{
#if defined(_API_MATH)
int result;
unsigned int signal_start_gate, signal_width_gate, fft_start_gate_point, fft_width_gate_point;
unsigned long size_bscan, size_fft_bscan;
CPtr *cptr_float_data = NULL;
CPtr *cptr_fft_bscan_magnitude = NULL, *cptr_fft_bscan_phase = NULL;
CPtr *cptr_fft_cscan_magnitude = NULL, *cptr_fft_cscan_phase = NULL, *cptr_fft_cscan_frequency_position = NULL;
CPtr *cptr_fft_cscan_max = NULL, *cptr_fft_cscan_index_max = NULL;
float *ptr_float_bscan = NULL;
short int *ptr_fft_bscan_magnitude = NULL, *ptr_fft_bscan_phase = NULL;
short int *ptr_fft_cscan_magnitude = NULL, *ptr_fft_cscan_phase = NULL, *ptr_fft_cscan_frequency_position = NULL;
float *ptr_fft_cscan_max = NULL;
unsigned int *ptr_fft_cscan_index_max = NULL;

   if (progress_trigger != NULL) *progress_trigger = 0;

   if (fft_signal_type_ == 1)
   {
      signal_start_gate = signal_start_gate_;
      signal_width_gate = signal_width_gate_;
   }
   else
   {
      signal_start_gate = 0;
      signal_width_gate = n_samples_;
   }

   if (n_lines_aux_ > 1)
   {
      fft_start_gate_point = fft_start_gate_point_;
      fft_width_gate_point = fft_width_gate_point_;
   }
   else
   {
      fft_start_gate_point = 0;
      fft_width_gate_point = n_fft_points_;
   }

try
{
   this->processing_ = true;
   if (buffer_float_data != NULL)
      cptr_float_data = buffer_float_data->GetPtrBufferData(index_aux, index_trg, true);

   if (n_signals == 1 || index_aux == auxiliar_index_bscan_)
   {
      if (buffer_fft_bscan_.magnitude != NULL)
      {
         buffer_fft_bscan_.magnitude->LeftShift(index_trg);
         cptr_fft_bscan_magnitude = buffer_fft_bscan_.magnitude->GetPtrBufferData(index_aux, index_trg, true);
      }
      if (buffer_fft_bscan_.phase != NULL)
      {
         buffer_fft_bscan_.phase->LeftShift(index_trg);
         cptr_fft_bscan_phase = buffer_fft_bscan_.phase->GetPtrBufferData(index_aux, index_trg, true);
      }
   }

   if (buffer_fft_cscan_.magnitude != NULL)
      cptr_fft_cscan_magnitude = buffer_fft_cscan_.magnitude->GetPtrBufferData(index_aux, index_trg, true);
   if (buffer_fft_cscan_.phase != NULL)
      cptr_fft_cscan_phase = buffer_fft_cscan_.phase->GetPtrBufferData(index_aux, index_trg, true);
   if (buffer_fft_cscan_.frequency_position != NULL)
      cptr_fft_cscan_frequency_position = buffer_fft_cscan_.frequency_position->GetPtrBufferData(index_aux, index_trg, true);
   if (buffer_fft_cscan_.max != NULL)
      cptr_fft_cscan_max = buffer_fft_cscan_.max->GetPtrBufferData(index_aux, index_trg, true);
   if (buffer_fft_cscan_.index_max != NULL)
      cptr_fft_cscan_index_max = buffer_fft_cscan_.index_max->GetPtrBufferData(index_aux, index_trg, true);

   size_bscan = n_samples_ * n_signals;
   size_fft_bscan = n_fft_points_ * n_signals;

   if (cptr_float_data != NULL && size_bscan <= cptr_float_data->n_data)
      ptr_float_bscan = (float *)cptr_float_data->data;
   if (cptr_fft_bscan_magnitude != NULL && size_fft_bscan <= cptr_fft_bscan_magnitude->n_data)
      ptr_fft_bscan_magnitude = (short int *)cptr_fft_bscan_magnitude->data;
   if (cptr_fft_bscan_phase != NULL && size_fft_bscan <= cptr_fft_bscan_phase->n_data)
      ptr_fft_bscan_phase = (short int *)cptr_fft_bscan_phase->data;

   if (cptr_fft_cscan_magnitude != NULL && n_signals <= cptr_fft_cscan_magnitude->n_data)
      ptr_fft_cscan_magnitude = (short int *)cptr_fft_cscan_magnitude->data;
   if (cptr_fft_cscan_phase != NULL && n_signals <= cptr_fft_cscan_phase->n_data)
      ptr_fft_cscan_phase = (short int *)cptr_fft_cscan_phase->data;
   if (cptr_fft_cscan_frequency_position != NULL && n_signals <= cptr_fft_cscan_frequency_position->n_data)
      ptr_fft_cscan_frequency_position = (short int *)cptr_fft_cscan_frequency_position->data;
   if (cptr_fft_cscan_max != NULL && n_signals <= cptr_fft_cscan_max->n_data)
      ptr_fft_cscan_max = (float *)cptr_fft_cscan_max->data;
   if (cptr_fft_cscan_index_max != NULL && n_signals <= cptr_fft_cscan_index_max->n_data)
      ptr_fft_cscan_index_max = (unsigned int *)cptr_fft_cscan_index_max->data;

   if ((result = A_int16_bcscan_fft (  ptr_float_bscan,
                                       ptr_fft_bscan_magnitude,
                                       ptr_fft_bscan_phase,
                                       n_samples_,
                                       n_signals,
                                       n_fft_points_,
                                       signal_start_gate,
                                       signal_width_gate,
                                       ptr_fft_cscan_magnitude,
                                       ptr_fft_cscan_phase,
                                       ptr_fft_cscan_frequency_position,
                                       fft_start_gate_point,
                                       fft_width_gate_point,
                                       ptr_fft_cscan_max,
                                       ptr_fft_cscan_index_max,
                                       signal_end,
                                       progress_trigger)) < 0)
      return RLOG(result);

   SetTriggerIndexLast(index_trg);
   SetAuxiliarIndexLast(index_aux);
   if (buffer_fft_bscan_.magnitude != NULL)
      buffer_fft_bscan_.magnitude->SetDataNumberLast(n_fft_points_);
   if (buffer_fft_bscan_.phase != NULL)
      buffer_fft_bscan_.phase->SetDataNumberLast(n_fft_points_);
   if (buffer_fft_cscan_.magnitude != NULL)
      buffer_fft_cscan_.magnitude->SetDataNumberLast(1);
   if (buffer_fft_cscan_.phase != NULL)
      buffer_fft_cscan_.phase->SetDataNumberLast(1);
   if (buffer_fft_cscan_.frequency_position != NULL)
      buffer_fft_cscan_.frequency_position->SetDataNumberLast(1);
   if (buffer_fft_cscan_.max != NULL)
      buffer_fft_cscan_.max->SetDataNumberLast(1);
   if (buffer_fft_cscan_.index_max != NULL)
      buffer_fft_cscan_.index_max->SetDataNumberLast(1);
}
__finally
{
   if (cptr_float_data != NULL) cptr_float_data->Release();
   if (cptr_fft_bscan_magnitude != NULL) cptr_fft_bscan_magnitude->Release();
   if (cptr_fft_bscan_phase != NULL) cptr_fft_bscan_phase->Release();
   if (cptr_fft_cscan_magnitude != NULL) cptr_fft_cscan_magnitude->Release();
   if (cptr_fft_cscan_phase != NULL) cptr_fft_cscan_phase->Release();
   if (cptr_fft_cscan_frequency_position != NULL) cptr_fft_cscan_frequency_position->Release();
   if (cptr_fft_cscan_max != NULL) cptr_fft_cscan_max->Release();
   if (cptr_fft_cscan_index_max != NULL) cptr_fft_cscan_index_max->
   Release();
}
#endif
   return EUT_NONE;
}

// -----------------------------------------------------------------------------

/**

*/
// -----------------------------------------------------------------------------
void CFFT::Clear (void)
{
   if (buffer_fft_bscan_.magnitude != NULL) buffer_fft_bscan_.magnitude->Clear();
   if (buffer_fft_bscan_.phase != NULL) buffer_fft_bscan_.phase->Clear();
   if (buffer_fft_cscan_.magnitude != NULL) buffer_fft_cscan_.magnitude;
   if (buffer_fft_cscan_.phase != NULL) buffer_fft_cscan_.phase;
   if (buffer_fft_cscan_.frequency_position != NULL) buffer_fft_cscan_.frequency_position;
   if (buffer_fft_cscan_.max != NULL) buffer_fft_cscan_.max;
   if (buffer_fft_cscan_.index_max != NULL) buffer_fft_cscan_.index_max;
}
// -----------------------------------------------------------------------------

/**

*/
// -----------------------------------------------------------------------------
void CFFT::ResetEndAuxiliarLine (void)
{
   if (buffer_fft_bscan_.magnitude != NULL) buffer_fft_bscan_.magnitude->Clear();
   if (buffer_fft_bscan_.phase != NULL) buffer_fft_bscan_.phase->Clear();
}
// -----------------------------------------------------------------------------

/**

*/
// -----------------------------------------------------------------------------
int CFFT::UpdateFFTGatePosition(void)
{
   fft_start_gate_frequency_ = fft_frequency_values_[fft_start_gate_point_];

   fft_width_gate_frequency_ = fft_frequency_values_[fft_end_gate_point_] - fft_frequency_values_[fft_start_gate_point_];
   return EUT_NONE;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::UpdateFFTGateFrequency(void)
{
unsigned int i;
bool fin;
unsigned int n_frequency_values = (int)fft_frequency_values_.size();

   for (i=0,fin=false; !fin && i<n_frequency_values; i++)
   {
      if (fft_frequency_values_[i] > fft_start_gate_frequency_)
      {
         fft_start_gate_point_ = i;
         fin = true;
      }
   }
   fft_width_gate_point_ = Round32u(n_frequency_values * fft_width_gate_frequency_ / fft_frequency_values_.back());
   fft_end_gate_point_ = fft_start_gate_point_ + fft_width_gate_point_;
   if (fft_start_gate_point_ > n_frequency_values)
   {
      fft_start_gate_point_ = 0;
      fft_width_gate_point_ = fft_end_gate_point_ - fft_start_gate_point_;
   }
   if (fft_end_gate_point_ > n_frequency_values)
   {
      fft_end_gate_point_ = n_frequency_values;
      fft_width_gate_point_ = fft_end_gate_point_ - fft_start_gate_point_;
   }

   if (signal_start_gate_ > (unsigned int)n_samples_)
   {
      signal_start_gate_ = 0;
      signal_width_gate_ = signal_end_gate_ - signal_start_gate_;
   }
   if (signal_end_gate_ > (unsigned int)n_samples_)
   {
      signal_end_gate_ = (unsigned int)n_samples_;
      signal_width_gate_ = signal_end_gate_ - signal_start_gate_;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::SetFFTGateFrequency(float start_gate, float width_gate)
{
   if (UT_InfoBandwidthSystem() != 1)
   {
      start_gate *= 1000.;
      width_gate *= 1000.;
   }
   if (fft_start_gate_frequency_ != start_gate) SetUpdateFlag();
   fft_start_gate_frequency_ = start_gate;
   if (fft_width_gate_frequency_ != width_gate) SetUpdateFlag();
   fft_width_gate_frequency_ = width_gate;
   return UpdateFFTGateFrequency();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::SetFFTGatePoint(unsigned int start_gate, unsigned int width_gate)
{
unsigned int n_frequency_values = (int)fft_frequency_values_.size();

   if (fft_start_gate_point_ != start_gate) SetUpdateFlag();
   fft_start_gate_point_ = start_gate;
   if (fft_width_gate_point_ != width_gate) SetUpdateFlag();
   fft_width_gate_point_ = width_gate;
   fft_end_gate_point_ = fft_start_gate_point_ + fft_width_gate_point_;
   if (fft_start_gate_point_ > n_frequency_values)
   {
      fft_start_gate_point_ = 0;
      fft_width_gate_point_ = fft_end_gate_point_ - fft_start_gate_point_;
   }
   if (fft_end_gate_point_ > n_frequency_values)
   {
      fft_end_gate_point_ = n_frequency_values;
      fft_width_gate_point_ = fft_end_gate_point_ - fft_start_gate_point_;
   }
   return UpdateFFTGatePosition();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::SetFFTSignalType(int data)
{
   if (fft_signal_type_ != data) SetUpdateFlag();
   fft_signal_type_ = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CFFT::SetScanGate(int data)
//{
//   scan_gate_ = data;
//   return EUT_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CFFT::SetSignalGate(unsigned int signal_start_gate, unsigned int signal_end_gate)
//{
//   if (signal_start_gate_ != signal_start_gate) SetUpdateFlag();
//   signal_start_gate_ = signal_start_gate;
//   if (signal_width_gate_ != signal_start_gate) SetUpdateFlag();
//   signal_width_gate_ = signal_end_gate;
//   signal_end_gate_ = signal_start_gate_ + signal_width_gate_;
//   return EUT_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFFT::SetFFTCscan(bool data)
{
   fft_cscan_ = data;
   if (fft_width_gate_frequency_ == 0) SetFFTGateFrequency(0, sampling_frequency_/2);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CFFT::GetFFTGateStartFrequency(void)
{
   if (!low_frequency_system_)
      return fft_start_gate_frequency_ / (float)1000.;
   else return fft_start_gate_frequency_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CFFT::GetFFTGateWidthFrequency(void)
{
   if (!low_frequency_system_)
      return fft_width_gate_frequency_ / (float)1000.;
   else return fft_width_gate_frequency_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CFFT::GetFFTGateEndFrequency(void)
{
   if (!low_frequency_system_)
      return (fft_start_gate_frequency_ + fft_width_gate_frequency_) / (float)1000.;
   return fft_start_gate_frequency_ + fft_width_gate_frequency_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CFFT::SetFFTGatePoint(unsigned int start_gate, unsigned int width_gate)
//{
//unsigned int end_gate;
//
//   if (fft_frequency_values_.size() <= start_gate)
//      return ELOG(charEUT_RANGE, EUT_RANGE);
//   if (fft_frequency_values_.size() <= start_gate + width_gate)
//      width_gate = fft_frequency_values_.size() - start_gate - 1;
//
//   end_gate = start_gate + width_gate;
//   fft_start_gate_frequency_ = fft_frequency_values_[start_gate];
//   fft_width_gate_frequency_ = fft_frequency_values_[end_gate] - fft_frequency_values_[start_gate];
//   return UpdateFFTGate();
//}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFFT::SetLowFrequencySystem (void)
{
   this->low_frequency_system_ = true;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFFT::SetStandardFrequencySystem (void)
{
   this->low_frequency_system_ = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CFFT::Write ( CPtr *buffer_float_data,
//                  unsigned long index_trg,
//                  unsigned long index_aux)
//{
//int result;
//
//   if (buffer_float_data == NULL || buffer_float_data->n_data == 0) return EUT_NONE;
//   if ((result = GetFFT (  buffer_float_data,
//                           index_trg,
//                           index_aux)) < 0)
//      return RLOG(result);
//   return EUT_NONE;
//}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::Release (void)
{
   if (buffer_fft_bscan_.magnitude != NULL) buffer_fft_bscan_.magnitude->Release();
   if (buffer_fft_bscan_.phase != NULL) buffer_fft_bscan_.phase->Release();
   if (buffer_fft_cscan_.magnitude != NULL) buffer_fft_cscan_.magnitude->Release();
   if (buffer_fft_cscan_.phase != NULL) buffer_fft_cscan_.phase->Release();
   if (buffer_fft_cscan_.frequency_position != NULL) buffer_fft_cscan_.frequency_position->Release();
   if (buffer_fft_cscan_.max != NULL) buffer_fft_cscan_.max->Release();
   if (buffer_fft_cscan_.index_max != NULL) buffer_fft_cscan_.index_max->Release();
   this->processing_ = false;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFFT::SetTriggerIndexLast (unsigned long index_trg)
{
   if (buffer_fft_bscan_.magnitude != NULL) buffer_fft_bscan_.magnitude->SetTriggerIndexLast(index_trg);
   if (buffer_fft_bscan_.phase != NULL) buffer_fft_bscan_.phase->SetTriggerIndexLast(index_trg);
   if (buffer_fft_cscan_.magnitude != NULL) buffer_fft_cscan_.magnitude->SetTriggerIndexLast(index_trg);
   if (buffer_fft_cscan_.phase != NULL) buffer_fft_cscan_.phase->SetTriggerIndexLast(index_trg);
   if (buffer_fft_cscan_.frequency_position != NULL) buffer_fft_cscan_.frequency_position->SetTriggerIndexLast(index_trg);
   if (buffer_fft_cscan_.max != NULL) buffer_fft_cscan_.max->SetTriggerIndexLast(index_trg);
   if (buffer_fft_cscan_.index_max != NULL) buffer_fft_cscan_.index_max->SetTriggerIndexLast(index_trg);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFFT::SetAuxiliarIndexLast (unsigned long index_aux)
{
   if (buffer_fft_bscan_.magnitude != NULL) buffer_fft_bscan_.magnitude->SetAuxiliarIndexLast(index_aux);
   if (buffer_fft_bscan_.phase != NULL) buffer_fft_bscan_.phase->SetAuxiliarIndexLast(index_aux);
   if (buffer_fft_cscan_.magnitude != NULL) buffer_fft_cscan_.magnitude->SetAuxiliarIndexLast(index_aux);
   if (buffer_fft_cscan_.phase != NULL) buffer_fft_cscan_.phase->SetAuxiliarIndexLast(index_aux);
   if (buffer_fft_cscan_.frequency_position != NULL) buffer_fft_cscan_.frequency_position->SetAuxiliarIndexLast(index_aux);
   if (buffer_fft_cscan_.max != NULL) buffer_fft_cscan_.max->SetAuxiliarIndexLast(index_aux);
   if (buffer_fft_cscan_.index_max != NULL) buffer_fft_cscan_.index_max->SetAuxiliarIndexLast(index_aux);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFFT::Enabled(bool data, bool lshift)
{
#if defined(_API_MATH)
   if (enabled_ != data)
   {
      enabled_ = data;
      if (enabled_)
      {
         UpdateConfig(lshift);
         SetUpdateFlag();
      }
      else
      {
         MemoryFree();
         ResetUpdateFlag();
      }
   }
#else
   if (data) {ELOG(charEUT_FunctionNotAvailable, EUT_FunctionNotAvailable);}
   MemoryFree();
   ResetUpdateFlag();
#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CFFT::GetMinFFTFrequency(void)
{
   if (fft_frequency_values_.size() > 0)
      return fft_frequency_values_.front();
   return 0;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CFFT::GetMaxFFTFrequency(void)
{
   if (fft_frequency_values_.size() > 0)
      return fft_frequency_values_.back();
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::SetSWGateCScan(int data)
{
int result;

   if ((result = UT_GetSWGateStartSamples (data, ch_)) < 0)
      return RLOG(result);
   if (fft_signal_type_ == 1 && signal_start_gate_ != result) SetUpdateFlag();
   signal_start_gate_ = result;
   if (signal_start_gate_ > (unsigned int)n_samples_) signal_start_gate_ = n_samples_;

   if ((result = UT_GetSWGateWidthSamples (data, ch_)) < 0)
      return RLOG(result);
   if (fft_signal_type_ == 1 && signal_width_gate_ != result) SetUpdateFlag();
   signal_width_gate_ = result;

   signal_end_gate_ = signal_start_gate_ + signal_width_gate_;

   hw_scan_gate_ = -1;
   sw_scan_gate_ = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFFT::SetHWGateCScan(int data)
{
int result;

   if ((result = UT_GetHWGateStartSamples (data, ch_)) < 0)
      return RLOG(result);
   if (fft_signal_type_ == 1 && signal_start_gate_ != result) SetUpdateFlag();
   signal_start_gate_ = result;
   if (signal_start_gate_ > (unsigned int)n_samples_) signal_start_gate_ = n_samples_;

   if ((result = UT_GetHWGateWidthSamples (data, ch_)) < 0)
      return RLOG(result);
   if (fft_signal_type_ == 1 && signal_width_gate_ != result) SetUpdateFlag();
   signal_width_gate_ = result;

   signal_end_gate_ = signal_start_gate_ + signal_width_gate_;

   hw_scan_gate_ = data;
   sw_scan_gate_ = -1;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CFFT::GetFrequency(unsigned int index)
{
   if (index < 0 || index >= fft_frequency_values_.size())
      return (float)ELOG(charEUT_RANGE, EUT_RANGE);
   return fft_frequency_values_[index];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFFT::SetLeftShift(bool data)
{
   if (buffer_fft_bscan_.magnitude != NULL) buffer_fft_bscan_.magnitude->SetLeftShift(data);
   if (buffer_fft_bscan_.phase != NULL) buffer_fft_bscan_.phase->SetLeftShift(data);
   if (gb_buffer_fft_bscan_swap.magnitude != NULL) gb_buffer_fft_bscan_swap.magnitude->SetLeftShift(data);
   if (gb_buffer_fft_bscan_swap.phase != NULL) gb_buffer_fft_bscan_swap.phase->SetLeftShift(data);   
}










// _____________________________________________________________________________
// ------ 'gb_buffer_scan_dsp' Access Functions
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFFT_MemoryFree_Swap(void)
{
   // Memory Resize --> (FFT Magnitude) Data Scan
   if (gb_buffer_fft_bscan_swap.magnitude != NULL)
   {
      delete gb_buffer_fft_bscan_swap.magnitude;
      gb_buffer_fft_bscan_swap.magnitude = NULL;
   }

   // Memory Resize --> (FFT Magnitude) Data Scan
   if (gb_buffer_fft_bscan_swap.phase != NULL)
   {
      delete gb_buffer_fft_bscan_swap.phase;
      gb_buffer_fft_bscan_swap.phase = NULL;
   }
}


