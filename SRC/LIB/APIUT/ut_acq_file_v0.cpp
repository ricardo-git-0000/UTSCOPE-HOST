// -----------------------------------------------------------------------------
/**
 @file ut_acq_file_v0.cpp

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

#include "ut_acq_file_v0.h"
#include "ut_acq_file.h"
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
#include "ut_config_v7.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadBinFilePositions_v0(fstream &f, T_FilePositionData_v0* file_position)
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

    if ((result = ReadField(f, &data_uint64)) < 0) return RLOG(result);
    if (data_uint64 > 0) PositionField(f, &file_position->file_timestamp, sizeof(unsigned long), false);
    else file_position->file_timestamp = -1;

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
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadBinFileAcquisitionData_v0(fstream &f, char *file)
{
    int i, j, result, data_int, n_trg_lines, n_aux_lines, n_sw_gates, n_hw_gates, n_encoders;
    float data_float;
    AnsiString ansi_str;
    vector<short int> data;
    vector<T_FilePositionData_v0> file_pos;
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

    // _____________________________________________________________________________
    // ----- Virtual Channels Data

    if ((result = ReadField(f, &data_int)) < 0) return RLOG(result);
    if (data_int <= 0) return ELOG(charEUT_FILE, EUT_FILE);
    file_pos.resize(data_int);
    for (i = 0; i < data_int; i++)
    {
        if ((result = UT_LoadBinFilePositions_v0(f, &file_pos[i])) < 0) return RLOG(result)
    }

    gb_progress_file_acquisition++;
    if ((file_position = UT_LoadConfigData_v7(f)) < 0) return RLOG((int)file_position);
    if ((result = UT_UpdateConfigData_v7()) < 0) return RLOG(result);
    gb_progress_file_acquisition++;

    if ((file_position = DSC_LoadConfig(f, file, file_position)) < 0) return RLOG((int)file_position);
    gb_progress_file_acquisition++;
    if ((result = UT_SetConfig()) < 0) return RLOG(result);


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
                    if ((result = buffer->buffer_hw_gate_[j].peak_ad_value->SetFileData(f, file_pos[i].file_sw_gate[j].file_gate_amplitude, sizeof(short int))) < 0)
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

            // TimeStamp
            if (file_pos[i].file_timestamp > 0 && buffer->buffer_time_stamp_ != NULL)
            {
                if ((result = buffer->buffer_acq_counter_->SetFileData(f, file_pos[i].file_timestamp, sizeof(unsigned long))) < 0)
                    return RLOG(result);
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
            gb_progress_file_acquisition++;
            UT_UpdateScanData(i);
        }
    }
    return EUT_NONE;
}
