// -----------------------------------------------------------------------------
/**
 @file c_virtual_channel.cpp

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

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_virtual_channel.h"
#include "ut_error_code.h"
#include "vch_error_code.h"
#include "log.h"
#include "utils.h"
#include "ut_reg.h"
#include "ut_range.h"
#include "apiut.h"
#include "buffer_data.h"
#include "utils.h"
#include "ut_load.h"
#include "c_buffer_scan_hw_ut.h"
#include "ut_acq_file.h"
#include "hwdsc.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

//vector<vector< short int> > gb_bin_file_data;

// _____________________________________________________________________________
// ------ CVirtualChannel class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SaveFileAcquisition_v0(TFileStream^ f)
{
    int i, data_int, n_sw_gates, n_hw_gates, n_encoders, result, n_samples, n_aux_lines, n_trg_lines;
    unsigned long long n_data_64;
    CPtr* c_ptr = NULL;

    if ((data_int = SaveFileConfig_v0(f)) < 0) return RLOG(data_int);
    if ((n_samples = DSC_GetAScanDataNumber(cfg_.id)) < 0) return RLOG(n_samples);
    if ((n_trg_lines = UT_GetScanLinesTrigger()) < 0) return RLOG(n_trg_lines);
    if ((n_aux_lines = UT_GetScanLinesAuxiliar()) < 0) return RLOG(n_trg_lines);
    n_sw_gates = UT_RangeSWGatesNumber();
    n_hw_gates = UT_RangeHWGatesNumber();
    n_encoders = UT_RangeEncodersNumber();

    if ((result = WriteField(f, n_samples)) < 0) return RLOG(result);

    gb_progress_file_acquisition++;

    if (n_samples * n_trg_lines * n_aux_lines > 0)
    {
        // Cubo de datos crudos
        if (buffer_hwut_ != NULL && buffer_hwut_->buffer_data_ != NULL && buffer_hwut_->buffer_data_->GetBufferCapacity() > 0)
        {
            if ((result = WriteField(f, buffer_hwut_->buffer_data_->GetBufferCapacity())) < 0) return RLOG(result);
            buffer_hwut_->buffer_data_->WriteFile(f);
        }
        else
        {
            if ((result = WriteField(f, (unsigned long long)0)) < 0) return RLOG(result);
        }

        gb_progress_file_acquisition++;

        // Puertas software
        for (i = 0; i < n_sw_gates; i++)
        {
            // Peak AD Value
           if ((c_ptr = buffer_hwut_->GetPtrBuffer_SWGate_PeakADValue(i, false)) != NULL)
           {
              if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
              if (c_ptr->n_data > 0)
              {
                 if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
              }
              c_ptr->Release();
           }
           else
           {
              n_data_64 = 0;
              if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
           }

           // Peak Position Sample
           if ((c_ptr = buffer_hwut_->GetPtrBuffer_SWGate_PositionSample(i, false)) != NULL)
           {
              if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
              if (c_ptr->n_data > 0)
              {
                 if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
              }
              c_ptr->Release();
           }
           else
           {
              n_data_64 = 0;
              if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
           }

           // Gate Alarm
           if ((c_ptr = buffer_hwut_->GetPtrBuffer_SWGate_Alarm(i, false)) != NULL)
           {
              if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
              if (c_ptr->n_data > 0)
              {
                 if ((result = WriteField(f, (unsigned short *)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
              }
              c_ptr->Release();
           }
           else
           {
              n_data_64 = 0;
              if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
           }

           // Gate Start Sample
           if ((c_ptr = buffer_hwut_->GetPtrBuffer_SWGate_StartSample(i, false)) != NULL)
           {
              if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
              if (c_ptr->n_data > 0)
              {
                 if ((result = WriteField(f, (unsigned short*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
              }
              c_ptr->Release();
           }
           else
           {
              n_data_64 = 0;
              if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
           }
        }

        gb_progress_file_acquisition++;

        // Puertas hardware
        for (i = 0; i < n_hw_gates; i++)
        {
           // Peak AD Value
           if ((c_ptr = buffer_hwut_->GetPtrBuffer_HWGate_PeakADValue(i, false)) != NULL)
           {
              if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
              if (c_ptr->n_data > 0)
              {
                 if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
              }
              c_ptr->Release();
           }
           else
           {
              n_data_64 = 0;
              if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
           }

           // Peak Position Sample
           if ((c_ptr = buffer_hwut_->GetPtrBuffer_HWGate_PositionSample(i, false)) != NULL)
           {
              if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
              if (c_ptr->n_data > 0)
              {
                 if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
              }
              c_ptr->Release();
           }
           else
           {
              n_data_64 = 0;
              if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
           }

           // Gate Alarm
           if ((c_ptr = buffer_hwut_->GetPtrBuffer_HWGate_Alarm(i, false)) != NULL)
           {
              if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
              if (c_ptr->n_data > 0)
              {
                 if ((result = WriteField(f, (unsigned short*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
              }
              c_ptr->Release();
           }
           else
           {
              n_data_64 = 0;
              if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
           }

           // Gate Start Sample
           if ((c_ptr = buffer_hwut_->GetPtrBuffer_HWGate_StartSample(i, false)) != NULL)
           {
              if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
              if (c_ptr->n_data > 0)
              {
                 if ((result = WriteField(f, (unsigned short*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
              }
              c_ptr->Release();
           }
           else
           {
              n_data_64 = 0;
              if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
           }
        }

        gb_progress_file_acquisition++;

        // Time Stamp
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_TimeStamp(false)) != NULL)
        {
           if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
           if (c_ptr->n_data > 0)
           {
              if ((result = WriteField(f, (unsigned long*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
           }  
           c_ptr->Release();
        }
        else
        {
           n_data_64 = 0;
           if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
        }

        gb_progress_file_acquisition++;

        // Encoder Value
        for (i = 0; i < n_encoders; i++)
        {
            if ((c_ptr = buffer_hwut_->GetPtrBuffer_EncoderValue(i, false)) != NULL)
            {
                if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
                if (c_ptr->n_data > 0)
                {
                    if ((result = WriteField(f, (long*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
                }
                c_ptr->Release();
            }
            else
            {
                n_data_64 = 0;
                if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
            }
        }

        gb_progress_file_acquisition++;

        // Encoder Index
        for (i = 0; i < n_encoders; i++)
        {
            if ((c_ptr = buffer_hwut_->GetPtrBuffer_EncoderIndex(i, false)) != NULL)
            {
                if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
                if (c_ptr->n_data > 0)
                {
                    if ((result = WriteField(f, (unsigned long*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
                }
				c_ptr->Release();
            }
            else
            {
                n_data_64 = 0;
                if ((result = WriteField(f, n_data_64)) < 0) return RLOG(result);
            }
        }
    }
    return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SaveFileAcquisition(fstream &f)
{
    int i, data_int, n_sw_gates, n_hw_gates, n_encoders, result;
    unsigned long long n_data_64;
    CPtr* c_ptr = NULL;

    if ((data_int = SaveFileConfig(f)) < 0) return RLOG(data_int);
    n_sw_gates = UT_RangeSWGatesNumber();
    n_hw_gates = UT_RangeHWGatesNumber();
    n_encoders = UT_RangeEncodersNumber();

    gb_progress_file_acquisition++;

    // Cubo de datos crudos
    if ((c_ptr = buffer_hwut_->GetPtrBuffer_ScanData(false)) != NULL && c_ptr->data != NULL && c_ptr->n_data> 0)
    {
        if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
        if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
		c_ptr->Release();
    }
    else
    {
        if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
    }

    gb_progress_file_acquisition++;

    // Cubo de datos procesados
    if ((c_ptr = buffer_hwut_->GetPtrBuffer_DSP_ScanData(false)) != NULL)
    {
        if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
        if (c_ptr->n_data > 0)
        {
            if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
        }
        c_ptr->Release();
    }
    else
    {
        if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
    }

    gb_progress_file_acquisition++;

    // Puertas software
    for (i = 0; i < n_sw_gates; i++)
    {
        // Peak AD Value
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_SWGate_PeakADValue(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }

        // Peak Position Sample
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_SWGate_PositionSample(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }

        // Gate Alarm
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_SWGate_Alarm(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (unsigned short*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }

        // Gate Start Sample
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_SWGate_StartSample(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (unsigned short*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }
    }

    gb_progress_file_acquisition++;

    // Puertas hardware
    for (i = 0; i < n_hw_gates; i++)
    {
        // Peak AD Value
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_HWGate_PeakADValue(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }

        // Peak Position Sample
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_HWGate_PositionSample(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (short int*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }

        // Gate Alarm
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_HWGate_Alarm(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (unsigned short*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }

        // Gate Start Sample
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_HWGate_StartSample(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (unsigned short*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }
    }

    gb_progress_file_acquisition++;

    // Encoder Value
    for (i = 0; i < n_encoders; i++)
    {
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_EncoderValue(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (long*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }
    }

    gb_progress_file_acquisition++;

    // Encoder Index
    for (i = 0; i < n_encoders; i++)
    {
        if ((c_ptr = buffer_hwut_->GetPtrBuffer_EncoderIndex(i, false)) != NULL)
        {
            if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
            if (c_ptr->n_data > 0)
            {
                if ((result = WriteField(f, (unsigned long*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
            }
            c_ptr->Release();
        }
        else
        {
            if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
        }
    }

    gb_progress_file_acquisition++;

    // Time Stamp
    if ((c_ptr = buffer_hwut_->GetPtrBuffer_TimeStamp(false)) != NULL)
    {
        if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
        if (c_ptr->n_data > 0)
        {
            if ((result = WriteField(f, (unsigned long*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
        }
        c_ptr->Release();
    }
    else
    {
        if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
    }

    gb_progress_file_acquisition++;

    // Acquisition Counter
    if ((c_ptr = buffer_hwut_->GetPtrBuffer_AcqCounter(false)) != NULL)
    {
        if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
        if (c_ptr->n_data > 0)
        {
            if ((result = WriteField(f, (unsigned long*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
        }
        c_ptr->Release();
    }
    else
    {
        if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
    }

    gb_progress_file_acquisition++;

    // Trigger Counter
    if ((c_ptr = buffer_hwut_->GetPtrBuffer_TrgCounter(false)) != NULL)
    {
        if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
        if (c_ptr->n_data > 0)
        {
            if ((result = WriteField(f, (unsigned long*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
        }
        c_ptr->Release();
    }
    else
    {
        if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
    }

    gb_progress_file_acquisition++;

    // Trigger Error
    if ((c_ptr = buffer_hwut_->GetPtrBuffer_TriggerError(false)) != NULL)
    {
        if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
        if (c_ptr->n_data > 0)
        {
            if ((result = WriteField(f, (unsigned short*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
        }
        c_ptr->Release();
    }
    else
    {
        if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
    }

    gb_progress_file_acquisition++;

    // Memory Free
    if ((c_ptr = buffer_hwut_->GetPtrBuffer_MemoryFree(false)) != NULL)
    {
        if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
        if (c_ptr->n_data > 0)
        {
            if ((result = WriteField(f, (unsigned short*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
        }
        c_ptr->Release();
    }
    else
    {
        if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
    }

    // Acquisition Data Lost
    if ((c_ptr = buffer_hwut_->GetPtrBuffer_DataLost(false)) != NULL)
    {
        if ((result = WriteField(f, c_ptr->n_data)) < 0) return RLOG(result);
        if (c_ptr->n_data > 0)
        {
            if ((result = WriteField(f, (unsigned char*)c_ptr->data, (unsigned long)c_ptr->n_data)) < 0) return RLOG(result);
        }
        c_ptr->Release();
    }
    else
    {
        if ((result = WriteField(f, (uint64)0)) < 0) return RLOG(result);
    }

    gb_progress_file_acquisition++;

    return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SaveFileConfig_v0(TFileStream^ f)
{
    int data_int, result;
    float data_float, delay_time;
    vector<float> x_entry_point;
    vector<float> z_entry_point;
    vector<float> angle_entry_point;

    if (f == nullptr) return ELOG(charEVCH_Parameter, EVCH_Parameter);

    delay_time = DSC_GetAcqDelay(cfg_.id);
    data_float = TimeToDistance(delay_time);
    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    if ((result = WriteField(f, delay_time)) < 0) return RLOG(result);

    if ((result = WriteField(f, acq_distance)) < 0) return RLOG(result);

    if ((result = WriteField(f, acq_time)) < 0) return RLOG(result);

    if ((data_float = DSC_GetSamplingFrequency(cfg_.id)) < 0) return RLOG(Round32(data_float));
    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    if ((data_int = DSC_GetReductionFactor(cfg_.id)) < 0) return RLOG(Round32(data_int));
    if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    if ((result = WriteField(f, cfg_.gain_db)) < 0) return RLOG(result);

    if ((data_float = DSC_GetPRF()) < 0) return RLOG(Round32(data_float));
    if ((result = WriteField(f, data_float * (float)1000.)) < 0) return RLOG(result);

    GET_LogDynamicRange(&data_float);
    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SaveFileConfig(fstream &f)
{
    int data_int, result, n_samples;
    float data_float, delay_time;
    vector<float> x_entry_point;
    vector<float> z_entry_point;
    vector<float> angle_entry_point;

    delay_time = DSC_GetAcqDelay(cfg_.id);
    data_float = TimeToDistance(delay_time);
    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    if ((result = WriteField(f, delay_time)) < 0) return RLOG(result);

    if ((result = WriteField(f, acq_distance)) < 0) return RLOG(result);

    if ((result = WriteField(f, acq_time)) < 0) return RLOG(result);

    if ((data_float = DSC_GetSamplingFrequency(cfg_.id)) < 0) return RLOG(Round32(data_float));
    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    if ((data_int = DSC_GetReductionFactor(cfg_.id)) < 0) return RLOG(Round32(data_int));
    if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    if ((result = WriteField(f, cfg_.gain_db)) < 0) return RLOG(result);

    if ((data_float = DSC_GetPRF()) < 0) return RLOG(Round32(data_float));
    if ((result = WriteField(f, data_float * (float)1000.)) < 0) return RLOG(result);

    GET_LogDynamicRange(&data_float);
    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    if ((n_samples = DSC_GetAScanDataNumber(cfg_.id)) < 0) return RLOG(n_samples);
    if ((result = WriteField(f, n_samples)) < 0) return RLOG(result);

    return EVCH_NONE;

    //int data_int, result;
    //float data_float;
    //vector<float> x_entry_point;
    //vector<float> z_entry_point;
    //vector<float> angle_entry_point;

    //if ((data_int = GET_AScanDataNumber()) < 0) return RLOG(data_int);
    //if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    //if ((data_int = SCAN_GetFocalLawNumber()) < 0) return RLOG(data_int);
    //if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    //if ((data_float = GET_AcqStartDistance()) < 0) return RLOG(Round32(data_float));
    //if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //if ((data_float = GET_AcqStartTime()) < 0) return RLOG(Round32(data_float));
    //if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //if ((data_float = GET_AcqEndDistance()) < 0) return RLOG(Round32(data_float));
    //if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //if ((data_float = GET_AcqEndTime()) < 0) return RLOG(Round32(data_float));
    //if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //if ((data_float = GET_SamplingFrequency()) < 0) return RLOG(Round32(data_float));
    //if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //if ((data_int = GET_ReductionFactor()) < 0) return RLOG(data_int);
    //if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    //if ((data_float = GET_Gain()) < 0) return RLOG(Round32(data_float));
    //if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //if ((data_float = GET_PRFTime()) < 0) return RLOG(Round32(data_float));
    //if ((result = WriteField(f, data_float * (float)1000.)) < 0) return RLOG(result);

    //data_float = GET_LogarithmicDynamicRange();
    //if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //if ((result = SCAN_GetImageEntryPointCoordinates_float(x_entry_point, z_entry_point, angle_entry_point)) < 0)
    //    return RLOG(result);
    //if ((result = WriteField(f, x_entry_point)) < 0) return RLOG(result);
    //if ((result = WriteField(f, z_entry_point)) < 0) return RLOG(result);
    //if ((result = WriteField(f, angle_entry_point)) < 0) return RLOG(result);

    //if (GET_SAF_Enabled() == 1)
    //{
    //    if ((data_float = GET_SAF_AcqStartDistance()) < 0) return RLOG(Round32(data_float));
    //    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //    if ((data_float = GET_SAF_AcqEndDistance()) < 0) return RLOG(Round32(data_float));
    //    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //    if ((data_float = GET_SAF_AcqStartTime()) < 0) return RLOG(Round32(data_float));
    //    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //    if ((data_float = GET_SAF_AcqEndTime()) < 0) return RLOG(Round32(data_float));
    //    if ((result = WriteField(f, data_float)) < 0) return RLOG(result);

    //    if ((data_int = GET_RAW_AScanDataNumber()) < 0) return RLOG(data_int);
    //    if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    //    if ((data_int = SCAN_SAF_GetFocalLawNumber()) < 0) return RLOG(data_int);
    //    if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    //    if ((result = SCAN_SAF_GetImageEntryPointCoordinates_float(x_entry_point, z_entry_point, angle_entry_point)) < 0)
    //        return RLOG(result);
    //    if ((result = WriteField(f, x_entry_point)) < 0) return RLOG(result);
    //    if ((result = WriteField(f, z_entry_point)) < 0) return RLOG(result);
    //    if ((result = WriteField(f, angle_entry_point)) < 0) return RLOG(result);
    //}
    //return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SaveTxtFileAcquisition(char *file)
{
   int i, j, result, n_samples, n_trg_lines, max_signal, min_signal;
   float max_signal_fsh, min_signal_fsh, data_float;
   unsigned long n_data;
   FILE *f = NULL;
   vector<short int> ascan;
   short l_peak_ad_value, l_position_sample;
   
   try
   {
      if ((f = fopen(file, "wt")) == NULL) return ELOG(charEVCH_File, EVCH_File);
      max_signal = RangeMaxSignalAmplitude_AScan();
      min_signal = RangeMinSignalAmplitude_AScan();
      max_signal_fsh = RangeMaxSignalAmplitude_FSH();
      min_signal_fsh = RangeMinSignalAmplitude_FSH();


      if ((n_samples = DSC_GetAScanDataNumber(cfg_.id)) < 0) return RLOG(n_samples);
      if ((n_trg_lines = UT_GetScanLinesTrigger()) < 0) return RLOG(n_trg_lines);
      //if ((n_aux_lines = UT_GetScanLinesAuxiliar()) < 0) return RLOG(n_trg_lines);

      if (n_samples * n_trg_lines > 0)
      {
         ascan.resize(n_samples);
         for (j = 0; j < n_trg_lines; j++)
         {
            if ((result = buffer_hwut_->GetBufferAScanData(&ascan[0], ascan.size(), &n_data, j, 0)) < 0) return RLOG(result);
            for (i = 0; i < n_data; i++)
            {
               if (min_signal_fsh < 0)
               {
                  if (ascan[i] < 0) data_float = (float)ascan[i] / (float)min_signal * min_signal_fsh;
                  else data_float = (float)ascan[i] / (float)max_signal * max_signal_fsh;
               }
               else data_float = (float)ascan[i] / (float)max_signal * max_signal_fsh;
               fprintf(f, "%.1f ", data_float);
            }

            if ((result = BUFFER_GetBuffer_SWGate(&l_peak_ad_value, &l_position_sample, NULL, NULL, NULL, j, 0, 0)) < 0) return RLOG(result);
            fprintf(f, ", %2.f", ADDataToValue(l_peak_ad_value));
            fprintf(f, ", %2.f", SamplesToDistance_AScan(l_position_sample));
            fprintf(f, ", %2.f", UT_GetBufferScanEncoderDistance(0,j,0));
            fprintf(f, "\r");
         }
      }
   }
   __finally
   {
      if (f != NULL) fclose(f);
   }
   return EVCH_NONE;
}















