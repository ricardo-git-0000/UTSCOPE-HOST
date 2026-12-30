// -----------------------------------------------------------------------------
/**
 @file ut_acq_file.cpp

 @brief Este archivo contiene la implementación de las funciones de acceso a los archivos de registro de los datos de adquisición

 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 02/29/20 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <io.h>
#include <cstring>
#include <fstream>
#include <iostream>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ut_acq_file.h"
#include "ut_acq_file_v0.h"
#include "apiut.h"
#include "cfat.h"
#include "c_buffer_ptr.h"
#include "log.h"
#include "ut_error_code.h"
#include "c_acq_data.h"
#include "c_buffer_scan_hw_ut.h"
#include "ut_load.h"
#include "ut_reg.h"
#include "ndtkit.h"
#include "utils.h"
#include "ut_config.h"
#include "ut_set.h"
#include "c_vch_acq_file.h"
#include "hwdsc.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

unsigned int gb_progress_file_acquisition = 0;
unsigned int gb_progress_file_acquisition_max = 1;
char gb_msg_progress_file_acquisition[255] = "";

unsigned int gb_progress_trigger_update_scan_data = 0;
unsigned int gb_progress_auxiliar_update_scan_data;
std::atomic<int> gb_progress_auxiliar_update_scan_data_percent{ -1 };
char gb_msg_progress_update_scan_data[255] = "";

//char gb_msg_progress_save_acquisition[255] = "";
//int gb_progress_save_acquisition = 0;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

// -----------------------------------------------------------------------------
/**
 Devuelve el porcentaje del procesamiento que ya ha sido realizado por la función \c UT_LoadFileAcquisition().

 @return Porcentaje de procesamiento realizado por la función \c UT_LoadFileConfig()
         El valor máximo devuelto es 100, es cuando finaliza la ejecución de la 
         función \c UT_LoadFileConfig()
*/
// -----------------------------------------------------------------------------
int UT_FileAcquisition_Progress(char* str, int *progress)
{
int result  = 0;

    if (progress != NULL) *progress = gb_progress_file_acquisition;// Round32((float)100. * gb_progress_file_acquisition / gb_progress_file_acquisition_max);
    if (str != NULL) strcpy(str, gb_msg_progress_file_acquisition);
    return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el porcentaje del procesamiento que ya ha sido realizado por la función \c UT_LoadFileAcquisition().

 @return Porcentaje de procesamiento realizado por la función \c UT_LoadFileConfig()
         El valor máximo devuelto es 100, es cuando finaliza la ejecución de la
         función \c UT_LoadFileConfig()
*/
// -----------------------------------------------------------------------------
//int UT_LoadFileAcquisition_Size(int* n_auxiliar_lines, int* n_trigger_lines)
//{
//   int result = 0;
//
//   if (n_trigger_lines != NULL) *n_trigger_lines = gb_progress_trigger_load_acquisition;
//   if (n_auxiliar_lines != NULL) *n_auxiliar_lines = gb_progress_auxiliar_load_acquisition;
//   return result;
//}
// -----------------------------------------------------------------------------
/**
 Devuelve el porcentaje del procesamiento que ya ha sido realizado por la función \c UT_LoadFileAcquisition().

 @return Porcentaje de procesamiento realizado por la función \c UT_LoadFileConfig()
         El valor máximo devuelto es 100, es cuando finaliza la ejecución de la
         función \c UT_LoadFileConfig()
*/
// -----------------------------------------------------------------------------
int UT_UpdateScanData_Progress(char* str, int* progress_auxiliar, int* progress_trigger)
{
   int result = 0;

   if (progress_auxiliar != NULL) *progress_auxiliar = gb_virtual_channel[gb_selected_virtual_channel]->buffer_hwut_->dsp_buffer_->currentAuxiliarUpdateScanPercent;// gb_progress_auxiliar_update_scan_data;
   if (progress_trigger != NULL) *progress_trigger = gb_progress_trigger_update_scan_data;
   if (str != NULL) strcpy(str, gb_msg_progress_update_scan_data);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadACQFileAcquisition(char *file)
{
int result;

   UT_Stop();
   if ((result = UT_LoadAcquisition(file, true)) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SaveACQFileAcquisition(char *file)
{
C_FAT *fat = NULL;
vector<TPtrBufferGate> ptrbuffer_gate;
vector<CPtr *> ptrbuffer_encoder;
CPtr *ptrbuffer;
int i_ch, n_ch, result;
vector<unsigned long> n_samples;
vector<float> sampling_frequency, acq_time;
vector<unsigned short> reduction_factor;  
unsigned long n_trg_lines, n_aux_lines, i_aux;
float length_trg, resolution_trg, length_aux, resolution_aux;

   n_ch = (int)gb_virtual_channel.size();
   sampling_frequency.resize(n_ch);
   reduction_factor.resize(n_ch);
   acq_time.resize(n_ch);
   n_samples.resize(n_ch);
   for (i_ch=0; i_ch<n_ch; i_ch++)
   {
      if ((result = UT_GetAScanDataNumber(i_ch)) < 0) return RLOG(result);
      n_samples[i_ch] = result;
      if ((sampling_frequency[i_ch] = UT_GetSamplingFrequency(i_ch)) < 0) return RLOG((int)sampling_frequency[i_ch]);
      if ((result = UT_GetReductionFactor(i_ch)) < 0) return RLOG(result);
      reduction_factor[i_ch] = (unsigned short)result;
      if ((acq_time[i_ch] = UT_GetAcqTime(i_ch)) < 0) return RLOG((int)acq_time[i_ch]);
   }
   if ((length_trg = UT_GetScanLengthTrigger()) < 0) return RLOG((int)length_trg);
   if ((resolution_trg = UT_GetScanResolutionTrigger()) < 0) return RLOG((int)resolution_trg);
   if ((length_aux = UT_GetScanLengthAuxiliar()) < 0) return RLOG((int)length_aux);
   if ((resolution_aux = UT_GetScanResolutionAuxiliar()) < 0) return RLOG((int)resolution_aux);

   if ((result = UT_GetScanLinesTrigger()) < 0) return RLOG(result);
   n_trg_lines = result;
   if ((result = UT_GetScanLinesAuxiliar()) < 0) return RLOG(result);
	n_aux_lines = result;

#if defined(_MSC_VER)
   if ((fat = new C_FAT (  file,
#else
   if ((fat = new C_FAT (  file,
#endif
                                       n_ch,
                                       n_samples,
                                       sampling_frequency,
                                       reduction_factor,
                                       acq_time,
                                       n_trg_lines,
                                       length_trg,
                                       resolution_trg,
                                       n_aux_lines,
                                       length_aux,
                                       resolution_aux,
                                       true)) != NULL)
   {
      if ((result = fat->GetError()) < 0)
      {
         delete fat;
         fat = NULL;
         return RLOG(result);
      }
   }
   else return ELOG(charEUT_FILE, EUT_FILE);

   for (i_aux=0; i_aux<n_aux_lines; i_aux++)
   {
      for (i_ch=0; i_ch<n_ch; i_ch++)
      {
         // CFAT Save: B-Scan Data
         if (  i_ch < gb_virtual_channel.size() && 
               gb_virtual_channel[i_ch] != NULL && 
               gb_virtual_channel[i_ch]->buffer_hwut_ != NULL &&
               (ptrbuffer = gb_virtual_channel[i_ch]->buffer_hwut_->GetPtrBufferBScanData(i_aux, false)) != NULL)
         {
            fat->Write_TriggerLineScanData (ptrbuffer, i_ch, i_aux, (unsigned long)n_trg_lines);
            ptrbuffer->Release();
         }
      }
   }

   for (i_ch=0; i_ch < gb_virtual_channel.size(); i_ch++)
   {
      //if (i_ch < (int)gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[i_ch] != NULL)
      //{
      //   // CFAT Save: SW Gates
      //   gb_buffer_scan_dsp[i_ch]->GetPtrBufferSWGate (ptrbuffer_gate, false);
      //   fat->Write_SWGate (ptrbuffer_gate, i_ch);
      //}

      if (gb_virtual_channel[i_ch] != NULL && gb_virtual_channel[i_ch]->buffer_hwut_ != NULL)
      {
         // CFAT Save: HW Gates
         gb_virtual_channel[i_ch]->buffer_hwut_->GetPtrBufferHWGate (ptrbuffer_gate, false);
         fat->Write_HWGate (ptrbuffer_gate, i_ch);
         for (int g = 0; g < ptrbuffer_gate.size(); g++)
         {
             if (ptrbuffer_gate[g].peak_ad_value != NULL) ptrbuffer_gate[g].peak_ad_value->Release();
             if (ptrbuffer_gate[g].position_sample != NULL) ptrbuffer_gate[g].position_sample->Release();
             if (ptrbuffer_gate[g].start_sample != NULL) ptrbuffer_gate[g].start_sample->Release();
             if (ptrbuffer_gate[g].end_sample != NULL) ptrbuffer_gate[g].end_sample->Release();
             if (ptrbuffer_gate[g].alarm != NULL) ptrbuffer_gate[g].alarm->Release();
         }
      }
   }
   fat->SetWriteEnd();
   fat->Close();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_NDTKit_Save(char* file, int id_vch, int id_gate)
{
   int result, n_hw_gate, n_lines_trg, n_lines_aux, n_samples;
   bool hw_gate;
   vector<short> scan;
   unsigned long n_data = 0;
   char str[255];

   n_lines_trg = UT_GetScanLinesTrigger();
   n_lines_aux = UT_GetScanLinesAuxiliar();
   n_samples = UT_GetAScanDataNumber(id_vch);

   NDTKit_Reset();

   if ((result = NDTKit_SetAcqMode(UT_GetAcqMode(id_vch))) < 0) return RLOG(result);

   if ((result = NDTKit_SetAcqRange(UT_GetAcqTime(id_vch), UT_GetAScanDataNumber(id_vch))) < 0) return RLOG(result);

   if ((result = NDTKit_SetScan(n_lines_trg, n_lines_aux, UT_GetScanResolutionTrigger(), UT_GetScanResolutionAuxiliar())) < 0)
      return RLOG(result);

   if ((result = NDTKit_SetUSVelocity(UT_GetMaterialVelocity(id_vch))) < 0) return RLOG(result);

   scan.resize(n_lines_trg * n_lines_aux * n_samples);
   if ((result = UT_GetBufferScanData(&scan[0], (int)scan.size(), &n_data, id_vch)) < 0)
      return result;

   if ((result = NDTKit_NKA_Save(file, &scan[0], n_data)) < 0) return RLOG(result);

   if (id_gate >= 0)
   {
      n_hw_gate = UT_RangeHWGatesNumber();
      if (id_gate < n_hw_gate) hw_gate = true;
      else
      {
         hw_gate = false;
         id_gate -= n_hw_gate;
      }

      if (hw_gate)
      {
         if ((result = NDTKit_SetGate(id_gate,
            UT_GetHWGateThresholdValue(id_gate, id_vch),
            UT_GetHWGateStartTime(id_gate, id_vch),
            UT_GetHWGateWidthTime(id_gate, id_vch),
            UT_GetHWGateType(id_gate, id_vch),
            UT_GetHWGateFirstLinked(id_gate, id_vch))) < 0)
            return RLOG(result);

         sprintf(str, "HW Gate %d", id_gate);
         if (scan.size() < n_lines_aux * n_lines_aux) scan.resize(n_lines_aux * n_lines_aux);
         if ((result = UT_GetBufferCScanHWGate_PeakADValue(&scan[0], (int)scan.size(), &n_data, id_gate, id_vch)) < 0)
            return result;
      }
      else
      {
         if ((result = NDTKit_SetGate(id_gate,
            UT_GetSWGateThresholdValue(id_gate, id_vch),
            UT_GetSWGateStartTime(id_gate, id_vch),
            UT_GetSWGateWidthTime(id_gate, id_vch),
            UT_GetSWGateType(id_gate, id_vch),
            0)) < 0)
            return RLOG(result);

         sprintf(str, "SW Gate %d", id_gate);
         if (scan.size() < n_lines_aux * n_lines_aux) scan.resize(n_lines_trg * n_lines_aux);
         if ((result = UT_GetBufferCScanSWGate_PeakADValue(&scan[0], (int)scan.size(), &n_data, id_gate, id_vch)) < 0)
            return result;
      }

      if ((result = NDTKit_NKC_Save(file, "C-Scan", str, &scan[0], n_data)) < 0) { RLOG(result); }
   }

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadBinFilePositions(fstream &f, T_FilePositionData* file_position)
{
    int i, result, n_sw_gates, n_hw_gates, n_encoders, n_samples, data_int;
    float data_float;
    vector<short int> data;
    vector<double> data_double;
    vector<float> vector_float;
    unsigned long long data_uint64;

    if (file_position == NULL) return ELOG(charEUT_PtrAccess_NULL, EUT_PtrAccess_NULL);

    n_sw_gates = UT_RangeSWGatesNumber();
    n_hw_gates = UT_RangeHWGatesNumber();
    n_encoders = UT_RangeEncodersNumber();

    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_int)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &n_samples)) < 0) return RLOG(result);

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_raw_data, sizeof(short int), false);
    else file_position->file_raw_data = -1;

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_dsp_data, sizeof(short int), false);
    else file_position->file_dsp_data = -1;

    file_position->file_sw_gate.resize(n_sw_gates);
    for (i = 0; i < n_sw_gates; i++)
    {
        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_sw_gate[i].file_gate_amplitude, sizeof(short int), false);
        else file_position->file_sw_gate[i].file_gate_amplitude = -1;

        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_sw_gate[i].file_gate_position, sizeof(short int), false);
        else file_position->file_sw_gate[i].file_gate_position = -1;

        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_sw_gate[i].file_gate_alarm, sizeof(unsigned short), false);
        else file_position->file_sw_gate[i].file_gate_alarm = -1;

        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_sw_gate[i].file_gate_start_sample, sizeof(unsigned short), false);
        else file_position->file_sw_gate[i].file_gate_start_sample = -1;
    }

    file_position->file_hw_gate.resize(n_hw_gates);
    for (i = 0; i < n_hw_gates; i++)
    {
        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_hw_gate[i].file_gate_amplitude, sizeof(short int), false);
        else file_position->file_hw_gate[i].file_gate_amplitude = -1;

        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_hw_gate[i].file_gate_position, sizeof(short int), false);
        else file_position->file_hw_gate[i].file_gate_position = -1;

        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_hw_gate[i].file_gate_alarm, sizeof(unsigned short), false);
        else file_position->file_hw_gate[i].file_gate_alarm = -1;

        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_hw_gate[i].file_gate_start_sample, sizeof(unsigned short), false);
        else file_position->file_hw_gate[i].file_gate_start_sample = -1;
    }

    file_position->file_encoder.resize(n_encoders);
    for (i = 0; i < n_encoders; i++)
    {
        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_encoder[i].file_encoder_value, sizeof(long), false);
        else file_position->file_encoder[i].file_encoder_value = -1;
    }

    for (i = 0; i < n_encoders; i++)
    {
        if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
        if (data_uint64 > 0) PositionField(f, &file_position->file_encoder[i].file_encoder_index, sizeof(unsigned long), false);
        else file_position->file_encoder[i].file_encoder_index = -1;
    }

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_timestamp, sizeof(unsigned long), false);
    else file_position->file_timestamp = -1;

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_acq_counter, sizeof(unsigned long), false);
    else file_position->file_acq_counter = -1;

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_trg_counter, sizeof(unsigned long), false);
    else file_position->file_trg_counter = -1;

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_trigger_error, sizeof(unsigned short), false);
    else file_position->file_trigger_error = -1;

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_memory_free, sizeof(unsigned short), false);
    else file_position->file_memory_free = -1;

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_data_lost, sizeof(unsigned char), false);
    else file_position->file_data_lost = -1;

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_user_tag, sizeof(unsigned long), false);
    else file_position->file_user_tag = -1;

    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadBinFileAcquisitionData(fstream &f, char* file)
{
    int i, j, result, data_int, n_trg_lines, n_aux_lines, n_sw_gates, n_hw_gates, n_encoders;
    float data_float;
    AnsiString ansi_str;
    vector<short int> data;
    vector<T_FilePositionData> file_pos;
    int64 file_position;
    CBufferScanHWUT* buffer;

    // _____________________________________________________________________________
    // ----- DATE, TIME

    if ((result = ReadField(f, &ansi_str)) < 0) return RLOG(result);

    // _____________________________________________________________________________
    // ----- APIUT Version

    if ((result = ReadField(f, &ansi_str)) < 0) return RLOG(result);

    // _____________________________________________________________________________
    // ----- Firmware Version

    if ((result = ReadField(f, &ansi_str)) < 0) return RLOG(result);
    if ((result = ReadField(f, &ansi_str)) < 0) return RLOG(result);

    // _____________________________________________________________________________
    // ----- Acquisition Config

    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_float)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_int)) < 0) return RLOG(result);
    if ((result = ReadField(f, &data_int)) < 0) return RLOG(result);
    if ((result = ReadField(f, &n_trg_lines)) < 0) return RLOG(result);
    if ((result = ReadField(f, &n_aux_lines)) < 0) return RLOG(result);
    if ((result = ReadField(f, &n_sw_gates)) < 0) return RLOG(result);
    if ((result = ReadField(f, &n_hw_gates)) < 0) return RLOG(result);
    if ((result = ReadField(f, &n_encoders)) < 0) return RLOG(result);

    if ((result = ReadField(f, &gb_trg_error_prf)) < 0) return RLOG(result);
    if ((result = ReadField(f, &gb_trg_error_no_armed)) < 0) return RLOG(result);
    if ((result = ReadField(f, &gb_trg_error_no_memory)) < 0) return RLOG(result);

    // _____________________________________________________________________________
    // ----- Virtual Channels Data

    if ((result = ReadField(f, &data_int)) < 0) return RLOG(result);
    if (data_int <= 0) return ELOG(charEUT_FILE, EUT_FILE);
    file_pos.resize(data_int);
    for (i = 0; i < data_int; i++)
    {
        if ((result = UT_LoadBinFilePositions(f, &file_pos[i])) < 0) return RLOG(result)
    }

    if ((file_position = UT_LoadConfig(f)) < 0) return RLOG((int)file_position);

    if ((file_position = DSC_LoadConfig(f, file, file_position)) < 0) return RLOG((int)file_position);

    if ((result = UT_SetConfig()) < 0) return RLOG(result)

    for (i = 0; i < gb_virtual_channel.size(); i++)
    {
        gb_virtual_channel[i]->BUFFER_MemoryResize();
        if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_hwut_ != NULL && i < file_pos.size())
        {
            buffer = gb_virtual_channel[i]->buffer_hwut_;

            // Raw Data
            if (file_pos[i].file_raw_data > 0 && buffer->buffer_data_ != NULL)
            {
                if ((result = buffer->buffer_data_->SetFileData(f, file_pos[i].file_raw_data, sizeof(short int))) < 0)
                    return RLOG(result);
            }

            if (buffer->dsp_buffer_ != NULL)
            {
                // DSP Data
                if (file_pos[i].file_dsp_data > 0 && buffer->dsp_buffer_->buffer_dsp_data_ != NULL)
                {
                    if ((result = buffer->dsp_buffer_->buffer_dsp_data_->SetFileData(f, file_pos[i].file_dsp_data, sizeof(short int))) < 0)
                        return RLOG(result);
                }
                else gb_virtual_channel[i]->DSP_Disabled();

                // SW Gate
                for (j = 0; j < file_pos[i].file_sw_gate.size() && j < buffer->dsp_buffer_->sw_gate_.size() && buffer->dsp_buffer_->sw_gate_[j] != NULL; j++)
                {
                    if (file_pos[i].file_sw_gate[j].file_gate_amplitude > 0 && buffer->dsp_buffer_->sw_gate_[j]->buffer_sw_gate_.peak_ad_value != NULL)
                    {
                        if ((result = buffer->dsp_buffer_->sw_gate_[j]->buffer_sw_gate_.peak_ad_value->SetFileData(f, file_pos[i].file_sw_gate[j].file_gate_amplitude, sizeof(short int))) < 0)
                            return RLOG(result);
                    }
                    if (file_pos[i].file_sw_gate[j].file_gate_position > 0 && buffer->dsp_buffer_->sw_gate_[j]->buffer_sw_gate_.position_sample != NULL)
                    {
                        if ((result = buffer->dsp_buffer_->sw_gate_[j]->buffer_sw_gate_.position_sample->SetFileData(f, file_pos[i].file_sw_gate[j].file_gate_position, sizeof(short int))) < 0)
                            return RLOG(result);
                    }
                    if (file_pos[i].file_sw_gate[j].file_gate_alarm > 0 && buffer->dsp_buffer_->sw_gate_[j]->buffer_sw_gate_.alarm != NULL)
                    {
                        if ((result = buffer->dsp_buffer_->sw_gate_[j]->buffer_sw_gate_.alarm->SetFileData(f, file_pos[i].file_sw_gate[j].file_gate_alarm, sizeof(short int))) < 0)
                            return RLOG(result);
                    }
                    if (file_pos[i].file_sw_gate[j].file_gate_start_sample > 0 && buffer->dsp_buffer_->sw_gate_[j]->buffer_sw_gate_.start_sample != NULL)
                    {
                        if ((result = buffer->dsp_buffer_->sw_gate_[j]->buffer_sw_gate_.start_sample->SetFileData(f, file_pos[i].file_sw_gate[j].file_gate_start_sample, sizeof(short int))) < 0)
                            return RLOG(result);
                    }
                }
            }

            // HW Gate
            for (j = 0; j < file_pos[i].file_hw_gate.size() && j < buffer->buffer_hw_gate_.size(); j++)
            {
                if (file_pos[i].file_hw_gate[j].file_gate_amplitude > 0 && buffer->buffer_hw_gate_[j].peak_ad_value != NULL)
                {
                    if ((result = buffer->buffer_hw_gate_[j].peak_ad_value->SetFileData(f, file_pos[i].file_hw_gate[j].file_gate_amplitude, sizeof(short int))) < 0)
                        return RLOG(result);
                }
                if (file_pos[i].file_hw_gate[j].file_gate_position > 0 && buffer->buffer_hw_gate_[j].position_sample != NULL)
                {
                    if ((result = buffer->buffer_hw_gate_[j].position_sample->SetFileData(f, file_pos[i].file_hw_gate[j].file_gate_position, sizeof(short int))) < 0)
                        return RLOG(result);
                }
                if (file_pos[i].file_hw_gate[j].file_gate_alarm > 0 && buffer->buffer_hw_gate_[j].alarm != NULL)
                {
                    if ((result = buffer->buffer_hw_gate_[j].alarm->SetFileData(f, file_pos[i].file_hw_gate[j].file_gate_alarm, sizeof(short int))) < 0)
                        return RLOG(result);
                }
                if (file_pos[i].file_hw_gate[j].file_gate_start_sample > 0 && buffer->buffer_hw_gate_[j].start_sample != NULL)
                {
                    if ((result = buffer->buffer_hw_gate_[j].start_sample->SetFileData(f, file_pos[i].file_hw_gate[j].file_gate_start_sample, sizeof(short int))) < 0)
                        return RLOG(result);
                }
            }

            // Encoder
            for (j = 0; j < file_pos[i].file_encoder.size() && j < buffer->buffer_encoder_value_.size(); j++)
            {
                if (file_pos[i].file_encoder[j].file_encoder_value > 0 && buffer->buffer_encoder_value_[j] != NULL)
                {
                    if ((result = buffer->buffer_encoder_value_[j]->SetFileData(f, file_pos[i].file_encoder[j].file_encoder_value, sizeof(long))) < 0)
                        return RLOG(result);
                }
                if (file_pos[i].file_encoder[j].file_encoder_index > 0 && buffer->buffer_encoder_index_[j] != NULL)
                {
                    if ((result = buffer->buffer_encoder_index_[j]->SetFileData(f, file_pos[i].file_encoder[j].file_encoder_index, sizeof(long))) < 0)
                        return RLOG(result);
                }
            }

            // Time Stamp
            if (file_pos[i].file_timestamp > 0 && buffer->buffer_time_stamp_ != NULL)
            {
                if ((result = buffer->buffer_time_stamp_->SetFileData(f, file_pos[i].file_timestamp, sizeof(unsigned long))) < 0)
                    return RLOG(result);
            }

            // Acquisition Counter
            if (file_pos[i].file_acq_counter > 0 && buffer->buffer_acq_counter_ != NULL)
            {
                if ((result = buffer->buffer_acq_counter_->SetFileData(f, file_pos[i].file_acq_counter, sizeof(unsigned long))) < 0)
                    return RLOG(result);
            }

            // Trigger Counter
            if (file_pos[i].file_trg_counter > 0 && buffer->buffer_trg_counter_ != NULL)
            {
                if ((result = buffer->buffer_trg_counter_->SetFileData(f, file_pos[i].file_trg_counter, sizeof(unsigned long))) < 0)
                    return RLOG(result);
            }

            // Trigger Error
            if (file_pos[i].file_timestamp > 0 && buffer->buffer_time_stamp_ != NULL)
            {
                if ((result = buffer->buffer_trigger_error_->SetFileData(f, file_pos[i].file_trigger_error, sizeof(unsigned short))) < 0)
                    return RLOG(result);
            }

            // Free Memory
            if (file_pos[i].file_memory_free > 0 && buffer->buffer_memory_free_ != NULL)
            {
                if ((result = buffer->buffer_memory_free_->SetFileData(f, file_pos[i].file_memory_free, sizeof(unsigned short))) < 0)
                    return RLOG(result);
            }

            // User Tag
            if (file_pos[i].file_user_tag > 0 && buffer->buffer_user_tag_ != NULL)
            {
                if ((result = buffer->buffer_user_tag_->SetFileData(f, file_pos[i].file_user_tag, sizeof(unsigned short))) < 0)
                    return RLOG(result);
            }

            // Data Lost
            //if (file_pos[i].file_data_lost > 0 && buffer->buffer_data_lost_ != NULL)
            //{
            //    if ((result = buffer->buffer_data_lost_->SetFileData(f, file_pos[i].file_data_lost, sizeof(unsigned char))) < 0)
            //        return RLOG(result);
            //}
        }
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadFileAcquisition(char* file)
{
    int result, n_bytes;
    unsigned short data_ushort;
    AnsiString ansi_str;

    fstream f(file, ios_base::in | ios_base::binary);
    if (!f.is_open()) return ELOG(charEUT_FILE, EUT_FILE);

    try
    {
        sprintf(gb_msg_progress_file_acquisition, "loading Acquisition Data '%s'...", file);
        gb_progress_file_acquisition = 0;
        gb_progress_file_acquisition_max = 17;

        // _____________________________________________________________________________
        // ----- Mascara Big-Little Endian

        n_bytes = sizeof(data_ushort);
        if (FS_Read(f, (char*)&data_ushort, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
        if (data_ushort != 0x1234) return ELOG(charEUT_FILE, EUT_FILE);

        // _____________________________________________________________________________
        // ----- Configuration File Version

        if ((result = ReadField(f, &ansi_str)) < 0) return ELOG(charEUT_FILE, EUT_FILE);
        if (strcmp(ansi_str.c_str(), BINFILE_VERSION) == 0)
        {
            if ((result = UT_LoadBinFileAcquisitionData(f, file)) < 0) return RLOG(result);
        }
        else if (strcmp(ansi_str.c_str(), BINFILE_VERSION_v0) == 0)
        {
            if ((result = UT_LoadBinFileAcquisitionData_v0(f, file)) < 0) return RLOG(result);
        }
        else return ELOG(charEUT_FILE, EUT_FILE);

        return EUT_NONE;
    }
    __finally
    {
        FS_Close(f);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SaveFileAcquisition(char* file)
{
    int ch, result, data_int;
    float data_float;
    unsigned short data_ushort;
    AnsiString ansi_str;
    char str[255], firmware_sw[255], firmware_hw[255];
    time_t t;
    int branch, major, minor;
    int64 result_int64;

    fstream f(file, ios_base::out | ios_base::binary | ios::trunc);
    //ofstream f(file, ios::binary);
    if (!f.is_open()) return ELOG(charEUT_FILE, EUT_FILE);

    try
    {
        sprintf(gb_msg_progress_file_acquisition, "Saving Acquisition Data '%s'...", file);
        gb_progress_file_acquisition = 0; 
        gb_progress_file_acquisition_max = 14;

        // _____________________________________________________________________________
        // ----- Mascara Big-Little Endian

        data_ushort = 0x1234;
        if (FS_Write(f, (char*)&data_ushort, (uint64)sizeof(unsigned short)) != (uint64)sizeof(unsigned short)) return ELOG(charEUT_FILE, EUT_FILE);

        // _____________________________________________________________________________
        // ----- Configuration File Version

        if ((result = WriteField(f, AnsiString(BINFILE_VERSION))) < 0) return RLOG(result);

        // _____________________________________________________________________________
        // ----- DATE, TIME

        t = time(NULL);
        strftime(str, FATCFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&t));

        if ((result = WriteField(f, AnsiString(str))) < 0) return RLOG(result);

        // _____________________________________________________________________________
        // ----- APIUT Version

        ansi_str = AnsiString(_UT_VERSION_MAJOR) + "." + AnsiString(_UT_VERSION_MINOR) + "." + AnsiString(_UT_VERSION_RELEASE) + "." + AnsiString(_UT_VERSION_BUILD) + " (" + AnsiString(_UT_VERSION_DATE) + ")";
        if ((result = WriteField(f, ansi_str)) < 0) return RLOG(result);

        // _____________________________________________________________________________
        // ----- Firmware Version

        if ((result = UT_GetDSC_HWVersion(&branch, &major, &minor)) < 0) return (result);
        sprintf(firmware_hw, "v%d.%d.%d (HW)", branch, major, minor);

        if ((result = UT_GetDSC_SWVersion(&branch, &major, &minor)) < 0) return (result);
        sprintf(firmware_sw, "v%d.%d.%d (SW)", branch, major, minor);

        if ((result = WriteField(f, AnsiString(firmware_sw))) < 0) return RLOG(result);
        if ((result = WriteField(f, AnsiString(firmware_hw))) < 0) return RLOG(result);

        // _____________________________________________________________________________
        // ----- Acquisition Config

        if ((data_float = UT_GetScanResolutionTrigger()) < 0) return RLOG(Round32(data_float));
        if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

        if ((data_float = UT_GetScanLengthTrigger()) < 0) return RLOG(Round32(data_float));
        if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

        if ((data_float = UT_GetScanResolutionAuxiliar()) < 0) return RLOG(Round32(data_float));
        if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

        if ((data_float = UT_GetScanLengthAuxiliar()) < 0) return RLOG(Round32(data_float));
        if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

        if ((data_int = UT_GetTriggerSource()) < 0) return RLOG(data_int);
        if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

        if ((result = WriteField(f, gb_scan_time)) < 0) return RLOG(result);

        if ((data_int = UT_GetScanLinesTrigger()) < 0) return RLOG(data_int);
        if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

        if ((data_int = UT_GetScanLinesAuxiliar()) < 0) return RLOG(data_int);
        if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

        if ((data_int = UT_RangeSWGatesNumber()) < 0) return RLOG(data_int);
        if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

        if ((data_int = UT_RangeHWGatesNumber()) < 0) return RLOG(data_int);
        if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

        if ((data_int = UT_RangeEncodersNumber()) < 0) return RLOG(data_int);
        if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

        if ((result = WriteField(f, gb_trg_error_prf)) < 0) return RLOG(result);
        if ((result = WriteField(f, gb_trg_error_no_armed)) < 0) return RLOG(result);
        if ((result = WriteField(f, gb_trg_error_no_memory)) < 0) return RLOG(result);

        // _____________________________________________________________________________
        // ----- Virtual Channels Data

        gb_progress_file_acquisition++;

        data_int = (int)gb_virtual_channel.size();
        if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

        for (ch = 0; ch < gb_virtual_channel.size(); ch++)
        {
            if (gb_virtual_channel[ch] != NULL)
            {
                //sprintf(gb_msg_progress_file_acquisition, "Getting UT Configuration Virtual Channel %d / %d...", ch, (int)gb_virtual_channel.size());
                if ((result = gb_virtual_channel[ch]->SaveFileAcquisition(f)) < 0) return RLOG(result);
                gb_progress_file_acquisition++;
            }
        }

        gb_progress_file_acquisition++;

        if ((result_int64 = UT_SaveConfigData(f)) < 0) return RLOG((int)result_int64);

        return EUT_NONE;
    }
    __finally
    {
        f.close();        
    }
    return EUT_NONE;
}
