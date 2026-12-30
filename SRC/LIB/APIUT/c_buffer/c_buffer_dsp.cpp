// -----------------------------------------------------------------------------
/**
 @file c_buffer_dsp.cpp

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
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <limits>
#include <math.h>
#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_dsp.h"
#include "buffer_data.h"
#include "buffer_error_code.h"
#include "dsp_error_code.h"
#include "log.h"
#include "utils.h"
#include "apiut.h"
#include "c_virtual_channel.h"
#include "hwdsc.h"
#include "ut_acq_file.h"
#include "ut_reg.h"
#include "mathlib.h"

using namespace std;

// _____________________________________________________________________________
// ------ CBufferDSP class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferDSP::CBufferDSP (T_VCH_ConfigData *vch)
   : CDSP_TGC(vch), CLOG(vch)
{
int i, n_gates;

   this->lshift_ = false;
   this->n_lines_trg_ = 0;
   this->n_lines_aux_ = 0;
   this->offset_line_ = 0;

   this->buffer_dsp_data_ = NULL;
   this->buffer_dsp_data_int8_ = NULL;
   this->buffer_dsp_data_db_int8_ = NULL;
   this->buffer_dsp_data_double_ = NULL;
   //this->buffer_tgc_data_ = NULL;

   this->save_data_ = false;
   this->update_scan_data_ = true;
   this->auxiliar_index_bscan_ = 0;
   this->id_gate_ = 1;
   this->lshift_ = false;
   this->vch_ = vch;
   this->tgc_enabled_ = false;
   this->ema_filter_enabled_ = false;
   this->sma_filter_enabled_ = false;
   this->ema_filter_factor_ = 0.8;
   this->sma_filter_kernel_ = 4;
   this->ascan_alignment_enabled_ = true;
   this->ascan_alignment_threshold_ = 10000;
   this->ascan_alignment_start_ = 10;
   this->ascan_alignment_end_ = 100;

   n_gates = UT_RangeSWGatesNumber();
   sw_gate_.resize(n_gates);
   for (i=0; i<sw_gate_.size(); i++)
      sw_gate_[i] = new CDSP_Gate(this->vch_, i);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferDSP::~CBufferDSP()
{
int i;

   MemoryFree();
   for (i=0; i<sw_gate_.size(); i++)
   {
      if (sw_gate_[i] != NULL) delete sw_gate_[i];
      sw_gate_[i] = NULL;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::SetVCHConfig(T_VCH_ConfigData* vch)
{
   vch_ = vch;
   CDSP_TGC::SetVCHConfig(vch);
   CLOG::SetVCHConfig(vch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferDSP::Print(FILE *f)
{
unsigned long size_mem = 0;
int i;

   if (buffer_dsp_data_ != NULL) size_mem += buffer_dsp_data_->Print(f);
   if (buffer_dsp_data_int8_ != NULL) size_mem += buffer_dsp_data_int8_->Print(f);
   if (buffer_dsp_data_db_int8_ != NULL) size_mem += buffer_dsp_data_db_int8_->Print(f);
   if (buffer_dsp_data_double_ != NULL) size_mem += buffer_dsp_data_double_->Print(f);
   //if (buffer_tgc_data_ != NULL) size_mem += buffer_tgc_data_->Print(f);

   for (i=0; i<sw_gate_.size(); i++)
   {
      if (sw_gate_[i] != NULL) size_mem += sw_gate_[i]->Print(f);
   }
   return size_mem;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferDSP::GetMemory(void)
{
unsigned long result = 0;
int i;

   if (buffer_dsp_data_ != NULL) result += buffer_dsp_data_->GetMemory();
   if (buffer_dsp_data_int8_ != NULL) result += buffer_dsp_data_int8_->GetMemory();
   if (buffer_dsp_data_db_int8_ != NULL) result += buffer_dsp_data_db_int8_->GetMemory();
   if (buffer_dsp_data_double_ != NULL) result += buffer_dsp_data_double_->GetMemory();

   for (i=0; i<sw_gate_.size(); i++)
   {
      if (sw_gate_[i] != NULL) result += sw_gate_[i]->GetMemory();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::Clear(void)
{
    int i;

    if (buffer_dsp_data_ != NULL) buffer_dsp_data_->Clear();
    if (buffer_dsp_data_int8_ != NULL) buffer_dsp_data_int8_->Clear();
    if (buffer_dsp_data_db_int8_ != NULL) buffer_dsp_data_db_int8_->Clear();
    if (buffer_dsp_data_double_ != NULL) buffer_dsp_data_double_->Clear();
    for (i = 0; i < sw_gate_.size(); i++)
    {
        if (sw_gate_[i] != NULL) sw_gate_[i]->Clear();
    }
    for (i = 0; i < hw_gate_.size(); i++)
    {
        if (hw_gate_[i].alarm != NULL) hw_gate_[i].alarm->Clear();
        if (hw_gate_[i].peak_ad_value != NULL) hw_gate_[i].peak_ad_value->Clear();
        if (hw_gate_[i].position_sample != NULL) hw_gate_[i].position_sample->Clear();
        if (hw_gate_[i].start_sample != NULL) hw_gate_[i].start_sample->Clear();
    }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::ClearData (void)
{
   if (buffer_dsp_data_ != NULL) buffer_dsp_data_->Clear();
   if (buffer_dsp_data_int8_ != NULL) buffer_dsp_data_int8_->Clear();
   if (buffer_dsp_data_db_int8_ != NULL) buffer_dsp_data_db_int8_->Clear();
   if (buffer_dsp_data_double_ != NULL) buffer_dsp_data_double_->Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::ClearGates(void)
{
    int i;

    for (i = 0; i < sw_gate_.size(); i++)
    {
        if (sw_gate_[i] != NULL) sw_gate_[i]->Clear();
    }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::MemoryFree_SWGate(int id_gate)
{
int i;

   if (id_gate < 0)
   {
      for (i=0; i<sw_gate_.size(); i++)
      {
         if (sw_gate_[i] != NULL) sw_gate_[i]->MemoryFree();
      }
   }
   else if (id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL) sw_gate_[id_gate]->MemoryFree();
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::MemoryFree_HWGate(int id_gate)
{
    int i;

    if (id_gate < 0)
    {
        for (i = 0; i < hw_gate_.size(); i++)
        {
            if (hw_gate_[i].peak_ad_value != NULL) delete hw_gate_[i].peak_ad_value;
            if (hw_gate_[i].position_sample != NULL) delete hw_gate_[i].position_sample;
            if (hw_gate_[i].start_sample != NULL) delete hw_gate_[i].start_sample;
            if (hw_gate_[i].alarm != NULL) delete hw_gate_[i].alarm;
            hw_gate_[i].peak_ad_value = NULL;
            hw_gate_[i].position_sample = NULL;
            hw_gate_[i].start_sample = NULL;
            hw_gate_[i].alarm = NULL;
        }
    }
    else if (id_gate < hw_gate_.size() && sw_gate_[id_gate] != NULL)
    {
        if (hw_gate_[id_gate].peak_ad_value != NULL) delete hw_gate_[id_gate].peak_ad_value;
        if (hw_gate_[id_gate].position_sample != NULL) delete hw_gate_[id_gate].position_sample;
        if (hw_gate_[id_gate].start_sample != NULL) delete hw_gate_[id_gate].start_sample;
        if (hw_gate_[id_gate].alarm != NULL) delete hw_gate_[id_gate].alarm;
        hw_gate_[id_gate].peak_ad_value = NULL;
        hw_gate_[id_gate].position_sample = NULL;
        hw_gate_[id_gate].start_sample = NULL;
        hw_gate_[id_gate].alarm = NULL;
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::MemoryFree_Data(void)
{
int i;

   if (buffer_dsp_data_ != NULL) delete buffer_dsp_data_;
   if (buffer_dsp_data_int8_ != NULL) delete buffer_dsp_data_int8_;
   if (buffer_dsp_data_db_int8_ != NULL) delete buffer_dsp_data_db_int8_;
   if (buffer_dsp_data_double_ != NULL) delete buffer_dsp_data_double_;
   buffer_dsp_data_ = NULL;
   buffer_dsp_data_int8_ = NULL;
   buffer_dsp_data_db_int8_ = NULL;
   buffer_dsp_data_double_ = NULL;

   if (image_fsh_double_.size() > 0) image_fsh_double_.clear();
   if (image_int8_.size() > 0) image_int8_.clear();
   image_fsh_double_.clear();
   image_int8_.clear();

   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::MemoryFree(void)
{
   MemoryFree_Data();
   MemoryFree_SWGate();
   MemoryFree_HWGate();
   n_lines_trg_ = 0;
   n_lines_aux_ = 0;
   n_samples_ = 0;
   ResetUpdateFlag();

   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::UpdateConfig (void)
{
int result;
unsigned long n_lines_trg, n_lines_aux, n_samples;
float sampling_frequency;

    if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
    if ((result = UT_GetScanLinesTrigger()) < 0) return RLOG(result);
    n_lines_trg = result;

    if ((result = UT_GetScanLinesAuxiliar()) < 0) return RLOG(result);
    n_lines_aux = result;

    if ((result = DSC_GetAScanDataNumber(vch_->id)) < 0) return RLOG(result);
    n_samples = result;

    if ((result = UpdateConfig(n_lines_trg, n_lines_aux, n_samples)) < 0) return RLOG(result);

    if ((sampling_frequency = DSC_GetSamplingFrequency(vch_->id)) > 0)
    {
        result = MATH_WAVELET_Set("WAVELET.XML", sampling_frequency);
        //if ((result = MATH_WAVELET_Set("WAVELET.XML", sampling_frequency)) < 0) return RLOG(result);
        //vch_->wavelet_hilbert = result > 0;
        WAVELET_HilbertEnabled(vch_->wavelet_hilbert);
	}
    result = MATH_HILBERT_Set("HILBERT.XML");
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::UpdateConfig(unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned long n_samples)
{
    int i, result, error;
    char str[255];

    if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);

    if (DataEnabled())
    {
        sprintf(str, "(Ch %d) DSP Data", vch_->id);
        buffer_dsp_data_ = CBufferScan_Resize(buffer_dsp_data_, n_lines_trg, n_lines_aux, n_samples, sizeof(short int), lshift_, &error, AnsiString(str));
        if (error < 0) return RLOG(error);

        if (gb_enabled_trg_line_fsh_int8)
        {
            sprintf(str, "(Ch %d) DSP Data FSH (int8)", vch_->id);
            buffer_dsp_data_int8_ = CBufferScan_Resize(buffer_dsp_data_int8_, n_lines_trg, n_lines_aux, n_samples, sizeof(char), lshift_, &error, AnsiString(str));
            if (error < 0) return RLOG(error);
        }

        if (gb_enabled_trg_line_db_int8)
        {
            sprintf(str, "(Ch %d) DSP Data dB (int8)", vch_->id);
            buffer_dsp_data_db_int8_ = CBufferScan_Resize(buffer_dsp_data_db_int8_, n_lines_trg, n_lines_aux, n_samples, sizeof(char), lshift_, &error, AnsiString(str));
            if (error < 0) return RLOG(error);
        }

        if (gb_enabled_trg_line_fsh_double)
        {
            sprintf(str, "(Ch %d) DSP Data FSH (double)", vch_->id);
            buffer_dsp_data_double_ = CBufferScan_Resize(buffer_dsp_data_double_, n_lines_trg, n_lines_aux, n_samples, sizeof(double), lshift_, &error, AnsiString(str));
            if (error < 0) return RLOG(error);
        }

        for (i = 0; i < DSCHW_N_GATES; i++)
        {
            if (vch_->hw_gate[i].enable)
            {
                sprintf(str, "(Ch %d) DSP HW Gate %d (Peak AD)", vch_->id, i);
                hw_gate_[i].peak_ad_value = CBufferScan_Resize(hw_gate_[i].peak_ad_value, n_lines_trg, n_lines_aux, 1, sizeof(short int), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);

                sprintf(str, "(Ch %d) DSP HW Gate %d (Position)", vch_->id, i);
                hw_gate_[i].position_sample = CBufferScan_Resize(hw_gate_[i].position_sample, n_lines_trg, n_lines_aux, 1, sizeof(short int), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);

                sprintf(str, "(Ch %d) DSP HW Gate %d (Start Sample)", vch_->id, i);
                hw_gate_[i].start_sample = CBufferScan_Resize(hw_gate_[i].start_sample, n_lines_trg, n_lines_aux, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);

                sprintf(str, "(Ch %d) DSP HW Gate %d (Alarm)", vch_->id, i);
                hw_gate_[i].alarm = CBufferScan_Resize(hw_gate_[i].alarm, n_lines_trg, n_lines_aux, 1, sizeof(unsigned short), lshift_, &error, AnsiString(str));
                if (error < 0) return RLOG(error);
            }
            else MemoryFree_HWGate(i);
        }
    }
    else
    {
        MemoryFree_Data();
        MemoryFree_HWGate();
    }

    if ((result = CDSP_TGC::UpdateConfig()) < 0) return RLOG(result);
    if ((result = CLOG::UpdateConfig()) < 0) return RLOG(result);
    if ((result = UpdateConfig_SWGate(n_lines_trg, n_lines_aux)) < 0) return RLOG(result);

    n_lines_trg_ = n_lines_trg;
    n_lines_aux_ = n_lines_aux;
    n_samples_ = n_samples;
    if (UT_Acquiring() == 1) Clear();
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::UpdateConfig_SWGate(int id_gate)
{
    int i, result;

    if (id_gate < 0)
    {
        for (i = 0; i < sw_gate_.size(); i++)
        {
            if (sw_gate_[i] != NULL && (result = sw_gate_[i]->UpdateConfig()) < 0) return RLOG(result);
        }
    }
    else
    {
        if (id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL && (result = sw_gate_[id_gate]->UpdateConfig()) < 0) return RLOG(result);
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::UpdateConfig_SWGate(unsigned long n_lines_trg, unsigned long n_lines_aux, int id_gate)
{
    int i, result;

    if (id_gate < 0)
    {
        for (i = 0; i < sw_gate_.size(); i++)
        {
            if (sw_gate_[i] != NULL && (result = sw_gate_[i]->UpdateConfig(n_lines_trg, n_lines_aux)) < 0) return RLOG(result);
        }
    }
    else
    {
        if (id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL && (result = sw_gate_[id_gate]->UpdateConfig(n_lines_trg, n_lines_aux)) < 0) return RLOG(result);
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::CreateRangeImage_SWGate(int id_gate)
{
    int i, result;

    if (id_gate < 0)
    {
        for (i = 0; i < sw_gate_.size(); i++)
        {
            if (sw_gate_[i] != NULL && (result = sw_gate_[i]->CreateRangeImage()) < 0) return RLOG(result);
        }
    }
    else
    {
        if (id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL && (result = sw_gate_[id_gate]->UpdateConfig()) < 0) return RLOG(result);
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::Release (void)
{
int i;

   if (buffer_dsp_data_ != NULL) buffer_dsp_data_->Release();

   for (i = 0; i < hw_gate_.size(); i++)
   {
      if (hw_gate_[i].peak_ad_value != NULL) hw_gate_[i].peak_ad_value->Release();
      if (hw_gate_[i].position_sample != NULL) hw_gate_[i].position_sample->Release();
      if (hw_gate_[i].start_sample != NULL) hw_gate_[i].start_sample->Release();
      if (hw_gate_[i].alarm != NULL) hw_gate_[i].alarm->Release();
   }

   for (i=0; i<sw_gate_.size(); i++)
   {
      if (sw_gate_[i] != NULL) sw_gate_[i]->Release();
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::Get(CBufferScan* ptrbuf_data, CBufferScan* ptrbuf_data_lost, unsigned long n_samples, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
    int result, i, j;
    //unsigned long i, j;
    uint64 i_data, i_data_lost, n_data, n_data_lost;
    CPtr* cptr_data = NULL, * cptr_data_lost = NULL;
    short int* data;
    unsigned char* data_lost = NULL;
    float n_lines;

    try
    {
        if (progress_status != NULL) sprintf(progress_status, "Processing Data (DSP)...");
        if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
        if (ptrbuf_data != NULL)
        {
            if ((cptr_data = ptrbuf_data->GetPtrBufferData(0, 0, false)) != NULL && cptr_data->data != NULL && cptr_data->n_data > 0)
            {
                data = (short int*)cptr_data->data;
                n_data = cptr_data->n_data;
                if (n_data != n_samples * n_lines_trg * n_lines_aux)
                {
                    //cptr_data->Release();
                    return ELOG(charEDSP_DataInconsistency, EDSP_DataInconsistency);
                }
                if (ptrbuf_data_lost != NULL)
                {
                    if ((cptr_data_lost = ptrbuf_data_lost->GetPtrBufferData(0, 0, false)) != NULL && cptr_data_lost->data != NULL && cptr_data_lost->n_data > 0)
                    {
                        n_data_lost = cptr_data_lost->n_data;
                        if (n_data_lost == n_lines_trg * n_lines_aux) data_lost = (unsigned char*)cptr_data_lost->data;
                    }
                }

                i_data = i_data_lost = 0;
                currentAuxiliarUpdateScanPercent = 0;
                currentAuxiliarUpdateScan = 0;
                n_lines = n_lines_trg;
                if (progress_auxiliar == NULL) n_lines *= n_lines_aux;
    
                #pragma omp parallel for collapse(2)
                for (int i = 0; i < n_lines_aux; i++)
                {
                    if (progress_auxiliar != NULL) *progress_auxiliar = Round32(100 * (float)(i + 1) / (float)n_lines_aux);
                    for (int j = 0; j < n_lines_trg; j++)
                    {
                        size_t idx = ((size_t)i * n_lines_trg + j) * n_samples;

                        if (idx + n_samples > n_data)
                            continue;

                        if ((result = WriteData(&data[idx], n_samples, j, i)) < 0) continue;

                        if (progress_trigger != NULL)
                        {
                            if (progress_auxiliar == NULL) *progress_trigger = Round32(100 * (float)(j * i + 1) / n_lines);
                            else *progress_trigger = Round32(100 * (float)(j + 1) / (float)n_lines);
                        }
                        currentAuxiliarUpdateScan++;
                        currentAuxiliarUpdateScanPercent = Round32(100 * (float)currentAuxiliarUpdateScan / ((float)n_lines_trg * (float)n_lines_aux));
                    }
                }
                //cptr_data->Release();
                //if (cptr_data_lost != NULL) cptr_data_lost->Release();
            }
        }
    }
    __finally
    {
        if (cptr_data != NULL) cptr_data->Release();
        if (cptr_data_lost != NULL) cptr_data_lost->Release();
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::Get(short int *data, uint64 n_data, unsigned long n_samples, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
    int result;
    unsigned long i, j;
    uint64 i_data;

   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);

   if (progress_status != NULL) sprintf(progress_status, "Processing Data (DSP)...");
   if (data != NULL && n_samples > 0)
   {
      if (n_data != n_samples * n_lines_trg * n_lines_aux) return ELOG(charEDSP_DataInconsistency, EDSP_DataInconsistency);

      for (i_data = i = 0; i < n_lines_aux && i_data < n_data; i++)
      {
         if (progress_auxiliar != NULL) *progress_auxiliar = Round32(100 * (float)(i+1) / (float)n_lines_aux);
         for (j = 0; j < n_lines_trg && i_data < n_data; j++, i_data+=n_samples)
         {
             if (progress_trigger != NULL) *progress_trigger = Round32(100 * (float)(j + 1) / (float)n_lines_trg);
             if ((result = WriteData(&data[i_data], n_samples, j, i)) < 0) return RLOG(result);
         }
      }
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetRectifiedWave(short int* data_in, unsigned long n_data_in, short int* data_out, unsigned long n_data_out, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
   int acq_mode;
   unsigned int i;
   unsigned short data;
   unsigned long n_data, i_sample = 0;

   if ((acq_mode = vch_->rectified) < 2) return EDSP_NONE;
   if (data_in == NULL || n_data_in == 0) return EDSP_NONE;
   if (data_out == NULL || n_data_out == 0) return EDSP_NONE;
   n_data = n_data_in > n_data_out ? n_data_out : n_data_in;

   if (progress_auxiliar != NULL) (*progress_auxiliar) = 0;
   if (progress_trigger != NULL) (*progress_trigger) = 0;
   for (i = 0; i < n_data; i++, i_sample++)
   {
      switch (acq_mode)
      {
         // FW
      case 2:
         if (data_in[i] == SHRT_MIN) data = SHRT_MAX;
         else data = (unsigned short)abs(data_in[i]);
         break;
         // +HW
      case 3:
         if (data_in[i] < 0) data = 0;
         else data = (unsigned short)data_in[i];
         break;
         // -HW
      case 4:
         if (data_in[i] > 0) data = 0;
         else if (data_in[i] == SHRT_MIN) data = SHRT_MAX;
         else data = (unsigned short)abs(data_in[i]);
         break;
      default: data = (unsigned short)data_in[i];
      }
      data_out[i] = data * 2;
      if (progress_trigger != NULL)
      {
         if (i_sample >= n_samples_)
         {
            i_sample = 0;
            if ((*progress_trigger) >= n_lines_trg_)
            {
               if (progress_auxiliar != NULL) (*progress_auxiliar)++;
               (*progress_trigger) = 0;
            }
            else (*progress_trigger)++;
         }
      }
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::OffsetLine(int data)
{
    int i;

    offset_line_ = data;
    for (i = 0; i < sw_gate_.size(); i++)
    {
        if (sw_gate_[i] != NULL) sw_gate_[i]->OffsetLine(data);
    }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::WriteData(short int *data, unsigned long n_data, unsigned long index_trg, unsigned long index_aux)
{
    int result, i, j;
    short int *ptr_data = NULL, peak, position;
    unsigned short data_ushort, start_sample, alarm, linked_alarm = 0;    
    short int linked_start = 0;
    float data_float;
    int alignment_index;
    vector<short int> buffer_swap_;

    if (!DataEnabled() && !SWGateEnabled()) return EDSP_NONE;
    ptr_data = data;
    if (ptr_data == NULL || n_data != n_samples_) return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
    if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
try
{
    if (DataEnabled())
    {
        if (buffer_swap_.size() != n_samples_) buffer_swap_.resize(n_samples_);

        if (ascan_alignment_enabled_)
        {
            alignment_index = 0;
            if (vch_->hw_hilbert)
            {
                for (i = ascan_alignment_start_; i < ascan_alignment_end_ && i < n_data; ++i)
                {
                    if ((unsigned short)ptr_data[i] > ascan_alignment_threshold_)
                    {
                        alignment_index = i;
                        break;
                    }
                }
            }
            else
            {
                for (i = ascan_alignment_start_; i < ascan_alignment_end_ && i < n_data; ++i)
                {
                    if (ptr_data[i] > ascan_alignment_threshold_)
                    {
                        alignment_index = i;
                        break;
                    }
                }

            }
            if (alignment_index > 0)
            {
                std::copy(ptr_data + alignment_index, ptr_data + n_data, buffer_swap_.begin());
                std::fill(buffer_swap_.end() - alignment_index, buffer_swap_.end(), 0);
                ptr_data = &buffer_swap_[0];
            }
        }

        if (ema_filter_enabled_)
        {
            if (vch_->acq_mode == 0)
            {
                buffer_swap_[0] = Round16(ema_filter_factor_ * ptr_data[0]);
                for (i = 1; i < n_samples_; i++) buffer_swap_[i] = Round16(ema_filter_factor_ * ptr_data[i] + (1 - ema_filter_factor_) * buffer_swap_[i - 1]);
            }
            else
            {
                buffer_swap_[0] = Round16(ema_filter_factor_ * (unsigned short)ptr_data[0]);
                for (i = 1; i < n_samples_; i++) buffer_swap_[i] = Round16u(ema_filter_factor_ * (unsigned short)ptr_data[i] + (1 - ema_filter_factor_) * (unsigned short)buffer_swap_[i - 1]);
            }
            ptr_data = &buffer_swap_[0];
        }

        if (sma_filter_enabled_)
        {
            if (vch_->acq_mode == 0)
            {
                for (i = 0; i < n_samples_ - sma_filter_kernel_; i++)
                {
                    for (data_float = j = 0; j < sma_filter_kernel_ && i + j < n_samples_; j++) data_float += ptr_data[i + j];
                    data_float /= sma_filter_kernel_;
                    buffer_swap_[i] = Round16(data_float);
                }
            }
            else
            {
                for (i = 0; i < n_samples_ - sma_filter_kernel_; i++)
                {
                    for (data_float = j = 0; j < sma_filter_kernel_ && i + j < n_samples_; j++) data_float += (unsigned short)ptr_data[i + j];
                    data_float /= sma_filter_kernel_;
                    buffer_swap_[i] = Round16u(data_float);
                }
            }
            ptr_data = &buffer_swap_[0];
        }

        if (CDSP_TGC::enabled_)
        {
            if ((result = CDSP_TGC::Get(ptr_data, &buffer_swap_[0], n_samples_, 1)) < 0) return RLOG(result);
            ptr_data = &buffer_swap_[0];
        }

        if (MATH_GetWaveletEnabled() == 1)
        {
            if ((result = MATH_WAVELET_Get(ptr_data, &buffer_swap_[0], n_samples_, 1, false)) < 0) return RLOG(result);
            ptr_data = &buffer_swap_[0];
        }

        if (CLOG::enabled_)
        {
            if ((result = CLOG::Get(ptr_data, &buffer_swap_[0], n_samples_)) < 0) return RLOG(result);
            ptr_data = &buffer_swap_[0];
        }

        else if (vch_->sw_hilbert && MATH_GetWaveletEnabled() == 0)
        {
            if ((result = MATH_HILBERT_Get(ptr_data, &buffer_swap_[0], n_samples_, 1)) < 0) return RLOG(result);
            ptr_data = &buffer_swap_[0];
        }

        else if (vch_->rectified > 1)
        {
            for (i = 0; i < n_data; i++)
            {
                switch (vch_->rectified)
                {
                    // FW
                case 2:
                    if (ptr_data[i] == SHRT_MIN) data_ushort = SHRT_MAX;
                    else data_ushort = (unsigned short)abs(ptr_data[i]);
                    break;
                    // +HW
                case 3:
                    if (ptr_data[i] < 0) data_ushort = 0;
                    else data_ushort = (unsigned short)ptr_data[i];
                    break;
                    // -HW
                case 4:
                    if (ptr_data[i] > 0) data_ushort = 0;
                    else if (ptr_data[i] == SHRT_MIN) data_ushort = SHRT_MAX;
                    else data_ushort = (unsigned short)abs(ptr_data[i]);
                    break;
                default: data_ushort = (unsigned short)ptr_data[i];
                }
                buffer_swap_[i] = data_ushort * 2;
            }
            ptr_data = &buffer_swap_[0];
        }

        //if (CDSP_TGC::enabled_)
        //{
        //    if ((result = CDSP_TGC::Get(ptr_data, &buffer_swap_[0], n_samples_, 1)) < 0) return RLOG(result);
        //    ptr_data = &buffer_swap_[0];
        //}

        if (buffer_dsp_data_ == NULL) UpdateConfig();
        if (buffer_dsp_data_ != NULL && (result = buffer_dsp_data_->Write(ptr_data, n_samples_, index_trg, index_aux)) < 0) return RLOG(result);
    }
    else if (buffer_dsp_data_ != NULL) MemoryFree_Data();

    for (i = 0; i < sw_gate_.size(); i++)
    {
        if (sw_gate_[i] != NULL && sw_gate_[i]->Enabled())
        {
            if ((result = sw_gate_[i]->Get(ptr_data, n_samples_, index_trg, index_aux, linked_alarm == 0 ? 0 : linked_start)) < 0) return RLOG(result);
            sw_gate_[i]->SetTriggerIndexLast(index_trg);
            sw_gate_[i]->SetAuxiliarIndexLast(index_aux);
            sw_gate_[i]->SetDataNumberLast(n_data);
            if (i == 0) sw_gate_[i]->GetBufferSWGate(NULL, &linked_start, NULL, NULL, &linked_alarm, index_trg, index_aux, false);
        }
    }
}
__finally
{
    Release();
}
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetSWGate(vector<short int>& data, short int* peak, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, int id_gate, short int linked_start)
{
int result;

   if (id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL && (result = sw_gate_[id_gate]->Get(&data[0], data.size(), peak, position, start_sample, end_sample, alarm, linked_start)) < 0)
      return RLOG(result);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetAScan(vector<short int> &data)
{
   int result, i, n_data;
   short int* ptr_data = NULL, peak, position;
   unsigned short data_value, start_sample, alarm;
   vector<short int> buffer_swap_;

   if (!DataEnabled() && !SWGateEnabled()) return EDSP_NONE;
   n_data = data.size();
   if (n_data == 0) return EDSP_NONE;
   if (n_data != n_samples_) return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
   ptr_data = &data[0];
   try
   {
      if (buffer_dsp_data_ != NULL && DataEnabled())
      {
         if (buffer_swap_.size() != n_samples_) buffer_swap_.resize(n_samples_);

         if (CDSP_TGC::enabled_)
         {
            if ((result = CDSP_TGC::Get(ptr_data, &buffer_swap_[0], n_samples_)) < 0) return RLOG(result);
            ptr_data = &buffer_swap_[0];
         }

         if (CLOG::enabled_)
         {
            if ((result = CLOG::Get(ptr_data, &buffer_swap_[0], n_samples_)) < 0)
               return RLOG(result);
            ptr_data = &buffer_swap_[0];
         }
         else if (vch_->rectified > 1)
         {
            for (i = 0; i < n_data; i++)
            {
               switch (vch_->rectified)
               {
                  // FW
               case 2:
                  if (ptr_data[i] == SHRT_MIN) data_value = SHRT_MAX;
                  else data_value = (unsigned short)abs(ptr_data[i]);
                  break;
                  // +HW
               case 3:
                  if (ptr_data[i] < 0) data_value = 0;
                  else data_value = (unsigned short)ptr_data[i];
                  break;
                  // -HW
               case 4:
                  if (ptr_data[i] > 0) data_value = 0;
                  else if (ptr_data[i] == SHRT_MIN) data_value = SHRT_MAX;
                  else data_value = (unsigned short)abs(ptr_data[i]);
                  break;
               default: data_value = (unsigned short)ptr_data[i];
               }
               buffer_swap_[i] = data_value * 2;
            }
            ptr_data = &buffer_swap_[0];
         }
         data.assign(&ptr_data[0], &ptr_data[n_samples_-1]);
      }
   }
   __finally
   {
      Release();
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::WriteHWGate(short int peak_ad_value, short int position, unsigned short start_sample, unsigned short alarm, unsigned long index_trg, unsigned long index_aux, int id_gate)
{
   int result, i;
   short int* ptr_data = NULL;
   unsigned short data_value;

   if (!DataEnabled()) return EDSP_NONE;
   if (vch_ == NULL) return ELOG(charEBUF_CONFIG_NULL, EBUF_CONFIG_NULL);
   try
   {
      if (id_gate >= 0 && id_gate < DSCHW_N_GATES && id_gate < hw_gate_.size() && hw_gate_[id_gate].peak_ad_value != NULL)
      {
         if (CDSP_TGC::enabled_) peak_ad_value = CDSP_TGC::GetPeak(peak_ad_value, position);
         if (CLOG::enabled_)
         {
            peak_ad_value = CLOG::GetPeak(peak_ad_value, position);
            alarm = peak_ad_value > vch_->hw_gate[id_gate].threshold_ad ? 1 : 0;
         }
         else if (vch_->rectified > 1)
         {
            switch (vch_->rectified)
            {
               // FW
            case 2:
               if (peak_ad_value == SHRT_MIN) peak_ad_value = SHRT_MAX;
               else peak_ad_value = (unsigned short)abs(peak_ad_value) * 2;
               alarm = (unsigned short)peak_ad_value > (unsigned short)vch_->hw_gate[id_gate].threshold_ad ? 1 : 0;
               break;
               // +HW
            case 3:
               if (peak_ad_value < 0) peak_ad_value = 0;
               else peak_ad_value = (unsigned short)peak_ad_value * 2;
               alarm = (unsigned short)peak_ad_value > (unsigned short)vch_->hw_gate[id_gate].threshold_ad ? 1 : 0;
               break;
               // -HW
            case 4:
               if (peak_ad_value > 0) peak_ad_value = 0;
               else if (peak_ad_value == SHRT_MIN) peak_ad_value = USHRT_MAX;
               else peak_ad_value = (unsigned short)abs(peak_ad_value) * 2;
               alarm = (unsigned short)peak_ad_value > (unsigned short)vch_->hw_gate[id_gate].threshold_ad ? 1 : 0;
               break;
            default: 
               switch (vch_->hw_gate[id_gate].type)
               {
               case 0: // Minimum
                  if (vch_->acq_mode == 1 || vch_->rectified > 1 || (vch_->wavelet_enabled && vch_->wavelet_hilbert) || vch_->sw_hilbert) alarm = (unsigned short)peak_ad_value < (unsigned short)vch_->hw_gate[id_gate].threshold_ad ? 1 : 0;
                  else alarm = peak_ad_value < vch_->hw_gate[id_gate].threshold_ad ? 1 : 0;
                  break;
               case 1: // Maximum
                  if (vch_->acq_mode == 1 || vch_->rectified > 1 || (vch_->wavelet_enabled && vch_->wavelet_hilbert) || vch_->sw_hilbert) alarm = (unsigned short)peak_ad_value > (unsigned short)vch_->hw_gate[id_gate].threshold_ad ? 1 : 0;
                  else alarm = peak_ad_value > vch_->hw_gate[id_gate].threshold_ad ? 1 : 0;
                  break;
               case 2: // Positive Edge
               case 3: // Negative Edge
               default: alarm = 0; break;
               }        
            }
         }

         if ((result = hw_gate_[id_gate].peak_ad_value->Write(&peak_ad_value, 1, index_trg, index_aux)) < 0)
            return RLOG(result);

         if ((result = hw_gate_[id_gate].position_sample->Write(&position, 1, index_trg, index_aux)) < 0)
            return RLOG(result);

         if ((result = hw_gate_[id_gate].start_sample->Write(&start_sample, 1, index_trg, index_aux)) < 0)
            return RLOG(result);   

         if ((result = hw_gate_[id_gate].alarm->Write(&alarm, 1, index_trg, index_aux)) < 0)
            return RLOG(result);
      }
   }
   __finally
   {
      Release();
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::UpdateScanData_SWGate(CBufferScan* ptrbuf_data, CBufferScan* ptrbuf_data_lost, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
    int id_gate, i_data, i_data_lost, index_aux, index_trg, result;
    CPtr *cptr_data = NULL, *cptr_data_lost = NULL;
    short* data = NULL;
    unsigned char *data_lost = NULL;
    unsigned long n_data, n_data_lost;
    unsigned short linked_alarm = 0;
    short int linked_start = 0;

    try
    {
        if (ptrbuf_data != NULL &&
            (cptr_data = ptrbuf_data->GetPtrBufferData(0, 0, true)) != NULL &&
            (data = (short int*)cptr_data->data) != NULL &&
            (n_data = cptr_data->n_data) > 0)
        {
            if (ptrbuf_data_lost != NULL &&
                (cptr_data_lost = ptrbuf_data_lost->GetPtrBufferData(0, 0, false)) != NULL &&
                (n_data_lost = cptr_data_lost->n_data) > 0 &&
                n_data_lost == n_lines_trg_ * n_lines_aux_)
            {
                data_lost = (unsigned char*)cptr_data_lost->data;
            }

            for (i_data = i_data_lost = index_aux = 0; index_aux < n_lines_aux_ && i_data < n_data; index_aux++)
            {
                if (progress_auxiliar != NULL) *progress_auxiliar = Round32(100 * (float)(index_aux + 1) / (float)n_lines_aux_);
                for (index_trg = 0; index_trg < n_lines_trg_ && i_data < n_data; index_trg++, i_data += n_samples_, i_data_lost++)
                {
                    if (progress_trigger != NULL) *progress_trigger = Round32(100 * (float)(index_trg + 1) / (float)n_lines_trg_);
                    if (data_lost == NULL || data_lost[i_data_lost] == 1)
                    {
                        for (id_gate = 0; id_gate < sw_gate_.size(); id_gate++)
                        {
                            if (sw_gate_[id_gate] != NULL && sw_gate_[id_gate]->Enabled())
                            {
                                if ((result = sw_gate_[id_gate]->Get(&data[i_data], n_samples_, index_trg, index_aux, linked_alarm == 0 ? 0 : linked_start)) < 0) return RLOG(result);
                                sw_gate_[id_gate]->SetTriggerIndexLast(index_trg);
                                sw_gate_[id_gate]->SetAuxiliarIndexLast(index_aux);
                                sw_gate_[id_gate]->SetDataNumberLast(n_data);
                                if (id_gate == 0) sw_gate_[id_gate]->GetBufferSWGate(NULL, &linked_start, NULL, NULL, &linked_alarm, index_trg, index_aux, false);
                            }
                        }
                    }
                }
            }
        }
    }
    __finally
    {
        if (cptr_data != NULL) cptr_data->Release();
        if (cptr_data_lost != NULL) cptr_data_lost->Release();
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::UpdateScanData (CBufferScan *ptrbuf_data, CBufferScan* ptrbuf_data_lost, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end)
{
int result;
CPtr *cptr_data=NULL, * cptr_data_lost = NULL;
unsigned long i;

    if (ptrbuf_data != NULL && (DataEnabled() || SWGateEnabled()))
    {
        if (ptrbuf_data->GetTriggerLinesNumber() != n_lines_trg_) return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
        if (ptrbuf_data->GetAuxiliarLinesNumber() != n_lines_aux_) return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
        if (ptrbuf_data->GetBufferBlockSize() != n_samples_) return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
        if ((result = Get(ptrbuf_data, ptrbuf_data_lost, n_samples_, n_lines_trg_, n_lines_aux_, progress_auxiliar, progress_trigger, progress_status, signal_end)) < 0)
            return RLOG(result);
    }
    return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBuffer_ImageData (  short int *data,
                                       unsigned long size_data,
                                       unsigned long *n_data,
                                       unsigned long index_trigger,
                                       unsigned long index_auxiliar)
{
int result = EBUF_NONE;
unsigned long block_size;

   if (n_data != NULL) *n_data = 0;
   if (buffer_dsp_data_ != NULL)
   {
      block_size = buffer_dsp_data_->GetBlockSize();
      if (size_data < block_size) 
         return ELOG(charEBUF_Parameter, EBUF_Parameter);
      if ((result = buffer_dsp_data_->GetBufferData ( (unsigned char *)data,
                                                      block_size,
                                                      n_data,
                                                      //NULL,
                                                      //NULL,
                                                      index_trigger,
                                                      index_auxiliar)) < 0)
         return RLOG(result);
      if (n_data != NULL) *n_data = block_size;
      result = 1;
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBuffer_LastData(short int *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_trigger, unsigned long *index_auxiliar)
{
int result = EBUF_NONE;
unsigned long block_size;

   if (n_data != NULL) *n_data = 0;
   if (buffer_dsp_data_ != NULL)// && CDSP_SAF::enabled_)
   {
      block_size = buffer_dsp_data_->GetBlockSize();
      if (size_data < block_size) return ELOG(charEBUF_Parameter, EBUF_Parameter);
      if ((result = buffer_dsp_data_->GetBufferLastData ((unsigned char *)data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      if (n_data != NULL) *n_data = block_size;
      result = 1;
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBuffer_NextDataCounter(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar, int timeout_ms)
{
   int result = EBUF_NONE;
   unsigned long block_size;

   if (n_data != NULL) *n_data = 0;
   if (buffer_dsp_data_ != NULL)// && CDSP_SAF::enabled_)
   {
      block_size = buffer_dsp_data_->GetBlockSize();
      if (size_data < block_size) return ELOG(charEBUF_Parameter, EBUF_Parameter);
      if ((result = buffer_dsp_data_->GetBufferLastData((unsigned char*)data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      if (n_data != NULL) *n_data = block_size;
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBuffer_HWGateData(short int* peak_ad_value, short int* position_sample, unsigned short* start_sample, unsigned short* alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate)
{
   int result = 0;
   short int l_peak_ad_value = 0, l_position_sample = 0;
   
   if (id_gate >= 0 && id_gate < hw_gate_.size() && hw_gate_[id_gate].peak_ad_value != NULL && hw_gate_[id_gate].position_sample != NULL && hw_gate_[id_gate].start_sample != NULL && hw_gate_[id_gate].alarm != NULL)
   {
      if ((result = hw_gate_[id_gate].peak_ad_value->GetBufferData((unsigned char*)peak_ad_value, 1, NULL, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      if ((result = hw_gate_[id_gate].position_sample->GetBufferData((unsigned char*)position_sample, 1, NULL, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      if ((result = hw_gate_[id_gate].alarm->GetBufferData((unsigned char*)alarm, 1, NULL, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      if ((result = hw_gate_[id_gate].start_sample->GetBufferData((unsigned char*)start_sample, 1, NULL, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBuffer_LastHWGateData(short int *peak_ad_value, short int *position, unsigned short *start_sample, unsigned short *alarm, unsigned long* index_trigger, unsigned long* index_auxiliar, int id_gate)
{
   int result = EBUF_NONE;

   if (id_gate >= 0 && id_gate < hw_gate_.size() && hw_gate_[id_gate].peak_ad_value != NULL && hw_gate_[id_gate].position_sample != NULL && hw_gate_[id_gate].start_sample != NULL && hw_gate_[id_gate].alarm != NULL)
   {
      if ((result = hw_gate_[id_gate].peak_ad_value->GetBufferLastData((unsigned char*)peak_ad_value, 1, NULL, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      if ((result = hw_gate_[id_gate].position_sample->GetBufferLastData((unsigned char*)position, 1, NULL, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      if ((result = hw_gate_[id_gate].start_sample->GetBufferLastData((unsigned char*)start_sample, 1, NULL, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      if ((result = hw_gate_[id_gate].alarm->GetBufferLastData((unsigned char*)alarm, 1, NULL, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferScanData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images)
{
   int result = EBUF_NONE;

   if (buffer_dsp_data_ != NULL)
   {
      if ((result = buffer_dsp_data_->GetBufferData((unsigned char*)data, size_data, n_data, 0, 0)) < 0)
         return RLOG(result);
      result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferTriggerLineData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar, unsigned long *n_acquisitions_to_end, unsigned char *available_images)
{
int result = EBUF_NONE;

    if (buffer_dsp_data_ != NULL)
    {
        if ((result = buffer_dsp_data_->GetBufferData ((unsigned char *)data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
            return RLOG(result);
        result = 1;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferTriggerLineData_FSH_double (  double *data,
                                                            unsigned long size_data,
                                                            unsigned long *n_data,
                                                            unsigned long *n_acquisitions_to_end,
                                                            unsigned char *available_images)
{
int result = EBUF_NONE;

//   if (Enabled() && buffer_dsp_data_double_ != NULL)
   if (buffer_dsp_data_double_ != NULL)
   {
      if ((result = buffer_dsp_data_double_->GetBufferData ( (unsigned char *)data,
                                                         size_data,
                                                         n_data,
                                                         //n_acquisitions_to_end,
                                                         //available_images,
                                                         0,
                                                         0)) < 0)
         return RLOG(result);
      result = 1;
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferTriggerLineData_FSH_int8 ( char *data,
                                                         unsigned long size_data,
                                                         unsigned long *n_data,
                                                         unsigned long *n_acquisitions_to_end,
                                                         unsigned char *available_images)
{
int result = EBUF_NONE;

//   if (Enabled() && buffer_dsp_data_int8_ != NULL)
   if (buffer_dsp_data_int8_ != NULL)
   {
      if ((result = buffer_dsp_data_int8_->GetBufferData (   (unsigned char *)data,
                                                      size_data,
                                                      n_data,
                                                      //n_acquisitions_to_end,
                                                      //available_images,
                                                      0,
                                                      0)) < 0)
         return RLOG(result);
      result = 1;
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferTriggerLineData_dB_int8 (  char *data,
                                                         unsigned long size_data,
                                                         unsigned long *n_data,
                                                         unsigned long *n_acquisitions_to_end,
                                                         unsigned char *available_images)
{
int result = EBUF_NONE;

//   if (Enabled() && buffer_dsp_data_db_int8_ != NULL)
   if (buffer_dsp_data_db_int8_ != NULL)
   {
      if ((result = buffer_dsp_data_db_int8_->GetBufferData (   (unsigned char *)data,
                                                            size_data,
                                                            n_data,
                                                            //n_acquisitions_to_end,
                                                            //available_images,
                                                            0,
                                                            0)) < 0)
         return RLOG(result);
      result = 1;
   }
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::SetTriggerIndexLast (int index_last)
{
   if (buffer_dsp_data_ != NULL) buffer_dsp_data_->SetTriggerIndexLast(index_last);
   if (buffer_dsp_data_int8_ != NULL) buffer_dsp_data_int8_->SetTriggerIndexLast(index_last);
   if (buffer_dsp_data_db_int8_ != NULL) buffer_dsp_data_db_int8_->SetTriggerIndexLast(index_last);
   if (buffer_dsp_data_double_ != NULL) buffer_dsp_data_double_->SetTriggerIndexLast(index_last);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::SetAuxiliarIndexLast (int index_aux)
{
   if (buffer_dsp_data_ != NULL) buffer_dsp_data_->SetAuxiliarIndexLast(index_aux);
   if (buffer_dsp_data_int8_ != NULL) buffer_dsp_data_int8_->SetAuxiliarIndexLast(index_aux);
   if (buffer_dsp_data_db_int8_ != NULL) buffer_dsp_data_db_int8_->SetAuxiliarIndexLast(index_aux);
   if (buffer_dsp_data_double_ != NULL) buffer_dsp_data_double_->SetAuxiliarIndexLast(index_aux);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::SetDataNumberLast (unsigned long n_data)
{
   if (buffer_dsp_data_ != NULL) buffer_dsp_data_->SetDataNumberLast(n_data);
   if (buffer_dsp_data_int8_ != NULL) buffer_dsp_data_int8_->SetDataNumberLast(n_data);
   if (buffer_dsp_data_db_int8_ != NULL) buffer_dsp_data_db_int8_->SetDataNumberLast(n_data);
   if (buffer_dsp_data_double_ != NULL) buffer_dsp_data_double_->SetDataNumberLast(n_data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CBufferDSP::DataEnabled (void)
{
   return   sma_filter_enabled_ || 
            ema_filter_enabled_ || 
            CDSP_TGC::enabled_ || 
            MATH_GetWaveletEnabled() == 1 ||
	        vch_->sw_hilbert ||
	        ascan_alignment_enabled_ ||
            (CLOG::enabled_ || vch_ != NULL && (vch_->rectified > 1) && vch_ != NULL && !vch_->alog_enabled);
   //return sma_filter_enabled_ || ema_filter_enabled_ || CDSP_TGC::enabled_ || (CLOG::enabled_ || (vch_ != NULL && vch_->rectified > 1)) && !vch_->alog_enabled;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::DataDisabled(void)
{
    sma_filter_enabled_ = false;
    ema_filter_enabled_ = false;
    CDSP_TGC::enabled_ = false;
    MATH_SetWaveletEnabled(false);
    ascan_alignment_enabled_ = false;
    CLOG::enabled_ = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CBufferDSP::SWGateEnabled (void)
{
int i;
bool result = false;

   for (i = 0; !result && i < sw_gate_.size(); i++)
   {
      if (sw_gate_[i] != NULL && sw_gate_[i]->Enabled())
         result = true;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::Enabled_LOG(bool data)
{
    CLOG::Enabled(data);
   // int result;
   // bool data_enabled = sma_filter_enabled_ || ema_filter_enabled_ || CDSP_TGC::enabled_ || (vch_ != NULL && (vch_->rectified > 1) && vch_ != NULL && !vch_->alog_enabled);

   // if (CLOG::Enabled() == data) return EBUF_NONE;
   // if (UT_Acquiring() == 1)
   // {
   //     if (!data_enabled && (data || CLOG::Enabled()))
   //     {
   //         UT_AcquireLocked(true);
   //         CLOG::Enabled(data);
   //         if ((result = UpdateConfig(n_lines_trg_, n_lines_aux_, n_samples_)) < 0) return RLOG(result);
   //         UT_AcquireLocked(false);
   //     }
   //     else CLOG::Enabled(data);
   //     //else
   //     //{
   //     //    UT_AcquireLocked(true);
   //     //    Clear();
   //     //    UT_AcquireLocked(false);
   //     //}
   // }
   // else CLOG::Enabled(data);
    return EBUF_NONE;
   ////if ((result = UpdateConfig()) < 0) { RLOG(result); }
   ////if ((result = MemoryResize()) < 0) { RLOG(result); }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferDSP::SetLeftShift(bool data)
{
   int i;

   lshift_ = data;

   if (buffer_dsp_data_ != NULL) buffer_dsp_data_->SetLeftShift(lshift_);
   if (buffer_dsp_data_int8_ != NULL) buffer_dsp_data_int8_->SetLeftShift(lshift_);
   if (buffer_dsp_data_db_int8_ != NULL) buffer_dsp_data_db_int8_->SetLeftShift(lshift_);
   if (buffer_dsp_data_double_ != NULL) buffer_dsp_data_double_->SetLeftShift(lshift_);

   for (i = 0; i < sw_gate_.size(); i++)
   {
      if (sw_gate_[i] != NULL) sw_gate_[i]->SetLeftShift(lshift_);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBuffer_HWGate_PeakADValue(void* data, unsigned long size_data, unsigned long* n_data, int gate)
{
   int result = EBUF_NONE;

   if (gate >= 0 && gate < hw_gate_.size() && hw_gate_[gate].peak_ad_value != NULL)
   {
      if ((result = hw_gate_[gate].peak_ad_value->GetBufferData((unsigned char*)data, size_data, n_data, 0, 0)) < 0)
         return RLOG(result);
      return 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferSWGate_PeakADValue(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate)
{
   int result = EBUF_NONE;

   if (gate >= 0 && gate < sw_gate_.size() && sw_gate_[gate] != NULL)
   {
      if ((result = sw_gate_[gate]->GetBufferSWGate_PeakADValue(data, size_data, n_data)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferSWGate_PositionSample(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate)
{
   int result = EBUF_NONE;

   if (gate >= 0 && gate < sw_gate_.size() && sw_gate_[gate] != NULL)
   {
      if ((result = sw_gate_[gate]->GetBufferSWGate_PositionSample(data, size_data, n_data)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferSWGate_Alarm(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate)
{
   int result = EBUF_NONE;

   if (gate >= 0 && gate < sw_gate_.size() && sw_gate_[gate] != NULL)
   {
      if ((result = sw_gate_[gate]->GetBufferSWGate_Alarm(data, size_data, n_data)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferSWGate_StartSample(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* n_acquisitions_to_end, unsigned char* available_images, int gate)
{
   int result = EBUF_NONE;

   if (gate >= 0 && gate < sw_gate_.size() && sw_gate_[gate] != NULL)
   {
      if ((result = sw_gate_[gate]->GetBufferSWGate_StartSample(data, size_data, n_data)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferSWGate_Alarm(unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access)
{
   int result = EBUF_NONE;

   if (gate >= 0 && gate < sw_gate_.size() && sw_gate_[gate] != NULL)
   {
      if ((result = sw_gate_[gate]->GetBufferSWGate_Alarm(index_trg, index_aux, safe_access)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferSWGate(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access)
{
   int result = EBUF_NONE;

   if (gate >= 0 && gate < sw_gate_.size() && sw_gate_[gate] != NULL)
   {
      if ((result = sw_gate_[gate]->GetBufferSWGate(peak_ad_value, position, start_sample, end_sample, alarm, index_trg, index_aux, safe_access)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferSWGate_MultiplePeaks(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* alarm, int n_peaks, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access)
{
   int result = EBUF_NONE;

   if (gate >= 0 && gate < sw_gate_.size() && sw_gate_[gate] != NULL)
   {
      if ((result = sw_gate_[gate]->GetBufferSWGate_MultiplePeaks(peak_ad_value, position, start_sample, alarm, n_peaks, index_trg, index_aux, safe_access)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetBufferSWGate(vector<TPtrBufferGate>& sw_gate, bool safe_access)
{
   int result = EBUF_NONE;
   int g, n_sw_gates;

   n_sw_gates = (int)sw_gate_.size();
   sw_gate.resize(n_sw_gates);
   for (g = 0; g < n_sw_gates; g++)
   {
      if (sw_gate_[g] != NULL)
      {
         if ((result = sw_gate_[g]->GetBufferSWGate(&sw_gate[g], safe_access)) < 0)
            return RLOG(result);
      }
      else
      {
         sw_gate[g].peak_ad_value = NULL;
         sw_gate[g].position_sample = NULL;
         sw_gate[g].start_sample = NULL;
         sw_gate[g].alarm = NULL;
      }
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *CBufferDSP::GetPtrBuffer_SWGate_PeakADValue(int id_gate, bool safe_access)
{
   CPtr *result = NULL;

   if (id_gate >= 0 && id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL)
      result = sw_gate_[id_gate]->GetPtrBuffer_PeakADValue(safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferDSP::GetPtrBuffer_SWGate_PositionSample(int id_gate, bool safe_access)
{
   CPtr* result = NULL;

   if (id_gate >= 0 && id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL)
      result = sw_gate_[id_gate]->GetPtrBuffer_PositionSample(safe_access);
      return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferDSP::GetPtrBuffer_SWGate_Alarm(int id_gate, bool safe_access)
{
   CPtr* result = NULL;

   if (id_gate >= 0 && id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL)
      result = sw_gate_[id_gate]->GetPtrBuffer_Alarm(safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr* CBufferDSP::GetPtrBuffer_SWGate_StartSample(int id_gate, bool safe_access)
{
   CPtr* result = NULL;

   if (id_gate >= 0 && id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL)
      result = sw_gate_[id_gate]->GetPtrBuffer_StartSample(safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::SetLinkedSWGate(int id_gate, int id_linked_gate)
{
   int result = NULL;

   if (id_gate >= 0 && id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL)
   {
      sw_gate_[id_gate]->SetLinkedGate(id_linked_gate);
      return EBUF_NONE;
   }     
   else return ELOG(charEBUF_IdGate, EBUF_IdGate);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::GetLinkedSWGate(int id_gate, int *id_linked_gate)
{
   int result = NULL;

   if (id_gate >= 0 && id_gate < sw_gate_.size() && sw_gate_[id_gate] != NULL)
   {
      if (id_linked_gate != NULL) *id_linked_gate = sw_gate_[id_gate]->GetLinkedGate();
      return EBUF_NONE;
   }
   else return ELOG(charEBUF_IdGate, EBUF_IdGate);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::SetEMAFilter(bool enabled, float factor)
{
   ema_filter_enabled_ = enabled;
   ema_filter_factor_ = factor;
   ema_filter_factor_ = ema_filter_factor_ < 0 ? 0 : ema_filter_factor_;
   ema_filter_factor_ = ema_filter_factor_ > 1 ? 1 : ema_filter_factor_;
   return EDSP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferDSP::SetSMAFilter(bool enabled, int kernel)
{
   sma_filter_enabled_ = enabled;
   sma_filter_kernel_ = kernel;
   return EDSP_NONE;
}






























