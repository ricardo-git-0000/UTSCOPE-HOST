// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_fir.h"
#include "log.h"
#include "ut_error_code.h"
#include "hwdsc.h"
#include "ut_get.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "fileformat.h"
//#include "api_math.h"
#include "mathlib.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CFIR class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CFIR::CFIR (int ch)
{
   this->ch_ = ch;
   this->enabled_ = false;
   this->sampling_frequency_ = 100;
   this->low_frequency_ = 0;
   this->high_frequency_ = 100;
   this->filter_factor_ = 1;
   this->n_samples_ = 0;
   this->n_lines_trg_ = 0;
   this->n_lines_aux_ = 0;
   this->buffer_fir_data_ = NULL;
   this->buffer_fir_swap_ = NULL;
   this->save_data_ = false;
   this->update_scan_data_ = true;
   this->auxiliar_index_bscan_ = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CFIR::~CFIR()
{
   MemoryFree();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFIR::MemoryResize (   unsigned long n_lines_trg,
                           unsigned long n_lines_aux,
                           int n_samples,
                           bool lshift)
{
#if defined(_API_MATH)
char str[255];

   if (enabled_)
   {
      if (n_samples != n_samples_ || n_lines_trg != n_lines_trg_ || n_lines_aux != n_lines_aux_)
      {
//         MemoryFree();
         sprintf(str, "(Ch %d) DSP SW Filter",ch_);
         if ((buffer_fir_data_ = CBufferScan_Resize ( buffer_fir_data_,
                                                      n_lines_trg,
                                                      1,
                                                      n_samples,
                                                      sizeof(short int),
                                                      lshift,
                                                      AnsiString(str))) != NULL)
         {
            n_samples_ = n_samples;
            n_lines_trg_ = n_lines_trg;
            n_lines_aux_ = n_lines_aux;
         }
         if (n_lines_aux_ > 1)
         {
            sprintf(str, "(Ch %d) DSP SW Filter Swap",ch_);
            buffer_fir_swap_ = CBufferScan_Resize (   buffer_fir_swap_,
                                                      n_lines_trg,
                                                      1,
                                                      n_samples,
                                                      sizeof(short int),
                                                      lshift,
                                                      AnsiString(str));
         }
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
int CFIR::MemoryFree(void)
{
//int ch;

   // Memory Free --> (FIR) Data Scan
   if (buffer_fir_data_ != NULL) delete buffer_fir_data_;
   if (buffer_fir_swap_ != NULL) delete buffer_fir_swap_;
   buffer_fir_swap_ = NULL;
   buffer_fir_data_ = NULL;

   n_samples_ = 0;
   n_lines_trg_ = 0;
   n_lines_aux_ = 0;
   ResetUpdateFlag();

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFIR::UpdateConfig (bool lshift)
{
int result;
unsigned long n_lines_trg, n_lines_aux, n_samples;
float data_float;

   if ((result = UT_GetSWRFFilterEnable(ch_)) < 0) return RLOG(result);
   if ((result == 1) != enabled_) SetUpdateFlag();
   enabled_ = (result == 1);
   if (enabled_)
   {
      if ((result = UT_GetScanLinesTrigger()) < 0)
         return RLOG(result);
      n_lines_trg = result;
      if (n_lines_trg != n_lines_trg_) SetUpdateFlag();

      if ((result = UT_GetScanLinesAuxiliar()) < 0)
         return RLOG(result);
      n_lines_aux = result;
      if (n_lines_aux!= n_lines_aux_) SetUpdateFlag();

      if ((result = UT_GetAScanDataNumber(ch_)) < 0)
         return RLOG(result);
      n_samples = result;
      if (n_samples!= n_samples_) SetUpdateFlag();

      if ((result = MemoryResize (  n_lines_trg,
                                    n_lines_aux,
                                    n_samples,
                                    lshift)) < 0)
         return RLOG(result);

      DSC_GetSWRFFilterCoefficients(coefficients_, ch_);
      DSC_GetSWRFFilterCoefficientsFFT(coefficients_fft_, ch_);
      if ((data_float = DSC_GetSWRFFilterFactor(ch_)) < 0)
         return (int)RLOG(data_float);
      if (data_float != filter_factor_) SetUpdateFlag();
      filter_factor_ = data_float;

      // Sampling Frequency
      if ((data_float = UT_GetSamplingFrequency(ch_)) < 0)
         return (int)RLOG(data_float);
      if (data_float!= sampling_frequency_) SetUpdateFlag();
      sampling_frequency_ = data_float;

      // Low Frequency
      if ((data_float = UT_GetSWRFFilterLow(ch_)) < 0)
         return (int)RLOG(data_float);
      if (data_float!= low_frequency_) SetUpdateFlag();
      low_frequency_ = data_float;

      // High Frequency
      if ((data_float = UT_GetSWRFFilterHigh(ch_)) < 0)
         return (int)RLOG(data_float);
      if (data_float!= high_frequency_) SetUpdateFlag();
      high_frequency_ = data_float;
   }
   else MemoryFree();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFIR::GetFIR (   CPtr *buffer_float_data,
                     unsigned long index_trg,
                     unsigned int *progress_sec,
                     char *progress_status_sec)
{
            if (progress_sec != NULL) *progress_sec = 0;

/*            if ((result = A_bscan_filtfilt ( &cfg->fir_coeff[0],
                                             cfg->fir_coeff.size(),
                                             cfg->fir_factor,
                                             cfg->ptr_float_bscan,
                                             cfg->ptr_bscan_fir,
                                             n_samples_,
                                             n_lines_trg_,
                                             progress_sec,
                                             progress_status_sec)) < 0)
               return RLOG(result);*/
   return EUT_NONE;
}

// -----------------------------------------------------------------------------

/**

*/
// -----------------------------------------------------------------------------
int CFIR::Release (void)
{
   if (buffer_fir_data_ != NULL) buffer_fir_data_->Release();
   if (buffer_fir_swap_ != NULL) buffer_fir_swap_->Release();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CFIR::UpdateScanData ( CBufferScan *ptrbuffer_data,
                           unsigned long index_aux,
                           unsigned int *progress_trigger,
                           int *signal_end)
{
#if defined(_API_MATH)
int result;
CPtr *ptrbuffer_fir = NULL;
CPtr *ptrbuffer_signal = NULL;
float *ptr_float = NULL;
short int *ptr_short = NULL;

try
{
   if (update_scan_data_ && enabled_ && ptrbuffer_data != NULL)
//   if (enabled_ && ptrbuffer_float_data != NULL)
   {
      if (index_aux == auxiliar_index_bscan_)
      {
         if ((ptrbuffer_fir = buffer_fir_data_->GetPtrBufferData(0, 0, true)) == NULL)
            return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
      }
      else if (buffer_fir_swap_ != NULL)
      {
         if ((ptrbuffer_fir = buffer_fir_swap_->GetPtrBufferData(0, 0, true)) == NULL)
            return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
      }
      else return EUT_NONE;

      if ((ptrbuffer_signal = ptrbuffer_data->GetPtrBufferData(0, 0, true)) == NULL)
         return ELOG(charEUT_NULLPointer, EUT_NULLPointer);

      if (ptrbuffer_signal->n_data < n_samples_)
         return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

      if (ptrbuffer_fir->n_data < n_samples_)
         return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

      ptr_float = (float *)ptrbuffer_signal->data;
      ptr_short = (short int *)ptrbuffer_fir->data;
      if (progress_trigger != NULL) *progress_trigger = 0;

      if ((result = A_bscan_filtfilt ( &coefficients_[0],
                                       (unsigned int)coefficients_.size(),
                                       filter_factor_,
                                       ptr_float,
                                       ptr_short,
                                       n_samples_,
                                       n_lines_trg_,
                                       progress_trigger,
                                       NULL)) < 0)
         return RLOG(result);

//      if (save_data_ && ind_save_ascan >= 0 && ind_save_ascan < n_lines_trg_)
//      {
//         if ((result = SaveData (   &ptr_float[ind_save_ascan * n_samples_],
//                                    &ptr_short[ind_save_ascan * n_samples_])) < 0)
//            {RLOG(result);}
//         save_data_ = false;
//      }
   }
}
__finally
{
   if (ptrbuffer_fir != NULL) ptrbuffer_fir->Release();
   if (ptrbuffer_signal != NULL) ptrbuffer_signal->Release();
}
#endif
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//void CFIR::Enabled(bool data)
//{
//   enabled_ = data;
//   if (enabled_) UpdateConfig();
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CFIR::Enabled(bool data, bool lshift)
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
int CFIR::SaveData ( float *signal,
                     short int *filtered_signal,
                     char *file)
{
FILE *f = NULL;
unsigned short data_ushort;
int result;
char str[255];

   if (file == NULL) sprintf(str, "SW_FIR_Ch%d.DAT",ch_);
   else strcpy(str, file);

   try
   {
      if ((f = fopen(str,"wb")) == NULL) return ELOG(charEUT_FILE,EUT_FILE);

      // Mascara Big-Little Endian
      data_ushort = 0x1234;
      fwrite((unsigned short *)&data_ushort, sizeof(unsigned short),1,f);

      // High Frequency
      if ((result = WriteField (f, high_frequency_)) < 0)
         return ELOG(charEUT_FILE,EUT_FILE);

      // Low Frequency
      if ((result = WriteField (f, low_frequency_)) < 0)
         return ELOG(charEUT_FILE,EUT_FILE);

      // Sampling Frequency
      if ((result = WriteField (f, sampling_frequency_)) < 0)
         return ELOG(charEUT_FILE,EUT_FILE);

      // N Samples
      if ((result = WriteField (f, n_samples_)) < 0)
         return ELOG(charEUT_FILE,EUT_FILE);

      // FIR Factor
      if ((result = WriteField (f, filter_factor_)) < 0)
         return ELOG(charEUT_FILE,EUT_FILE);

      // N FIR Coefficients
//      if ((result = WriteField (f, (int)coefficients_.size())) < 0)
//         return ELOG(charEUT_FILE,EUT_FILE);

      // FIR Coefficients
      if ((result = WriteField (f, &coefficients_[0], (unsigned long)coefficients_.size())) < 0)
         return ELOG(charEUT_FILE,EUT_FILE);

      // Original Signal
      if ((result = WriteField (f, signal, (unsigned long)n_samples_)) < 0)
         return ELOG(charEUT_FILE,EUT_FILE);

      // Filtered Signal
      if ((result = WriteField (f, filtered_signal, (unsigned long)n_samples_)) < 0)
         return ELOG(charEUT_FILE,EUT_FILE);

      // N FIR Coefficients FFT
//      if ((result = WriteField (f, (int)coefficients_fft_.size())) < 0)
//         return ELOG(charEUT_FILE,EUT_FILE);

      // FIR Coefficients FFT
      if ((result = WriteField (f, &coefficients_fft_[0], (unsigned long)coefficients_fft_.size())) < 0)
         return ELOG(charEUT_FILE,EUT_FILE);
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
void CFIR::SetLeftShift(bool data)
{
   if (buffer_fir_data_ != NULL) buffer_fir_data_->SetLeftShift(data);
   if (buffer_fir_swap_ != NULL) buffer_fir_swap_->SetLeftShift(data);
}




