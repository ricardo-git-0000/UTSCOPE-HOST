// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

#include "apiut.h"
#include "apiut_dev.h"
#include "ut_reg.h"
#include "ut_get.h"
#include "ut_load.h"
#include "ut_config.h"
#include "ut_acq_file.h"
#include "ut_error_code.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#if !defined(_MSC_VER)
   #include "usc.h"
#endif
#include "hwdsc_load.h"
#include "log.h"
#include "utils.h"
#include "ut_calc.h"
#include "ut_config.h"
#include "cfg_hw.h"
#include "hwdsc_config.h"
#include "c_buffer_scan_hw_ut.h"
//#include "c_buffer_scan_dsp.h"
#include "fileformat.h"
#include "ut_acq_file.h"

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadUTVirtualChannels(void)
{
CVirtualChannel *aux;
int i, ch, ind_ch, ch_sw;
bool fin = false;
int n_ch_max = DSCHW_UT_N_CHANNEL;
int n_virtual_ch_max = DSCHW_N_CHANNEL;

    if (gb_ut_cfg.virtual_channel.size() == 0) return 0;
    if (cfg_hw != NULL)
    {
        n_ch_max = cfg_hw->GetChannelsNumber();
        n_virtual_ch_max = cfg_hw->GetVirtualChannelsNumber();
    }

	if (gb_virtual_channel.size() != gb_ut_cfg.virtual_channel.size())
    {
        while (gb_virtual_channel.size() > 0)
        {
            delete gb_virtual_channel[0];
            gb_virtual_channel.erase(gb_virtual_channel.begin());
        }
        gb_virtual_channel.clear();

        for (ch_sw = 0; ch_sw < gb_ut_cfg.virtual_channel.size(); ch_sw++)
        {
            if (gb_ut_cfg.virtual_channel[ch_sw] != NULL)
            {
                aux = new CVirtualChannel(ch_sw);
                gb_virtual_channel.push_back(aux);
                ch = (int)gb_virtual_channel.size() - 1;
                gb_virtual_channel[ch]->cfg_.id = ch;
            }
        }
    }

	ind_ch = hw_gb.TRIG_STAT->CURRENT_PROG__SET_PROG();

    for (ch_sw=0; ch_sw < n_virtual_ch_max && ch_sw < gb_ut_cfg.virtual_channel.size() && ch_sw < gb_virtual_channel.size() && !fin; ch_sw++)
    {
        if (gb_ut_cfg.virtual_channel[ch_sw] != NULL && gb_virtual_channel[ch_sw] != NULL)
        {
            gb_virtual_channel[ch_sw]->CONFIG_Copy(gb_ut_cfg.virtual_channel[ch_sw], true);
            //if (gb_virtual_channel[ch_sw]->buffer_hwut_ != NULL && gb_virtual_channel[ch_sw]->buffer_hwut_->dsp_buffer_ != NULL && (result = gb_virtual_channel[ch_sw]->buffer_hwut_->dsp_buffer_->UpdateConfig()) < 0)
            //    return RLOG(result);

            if (ch_sw < gb_ut_cfg.log_dynamic_range_enabled.size())
                gb_virtual_channel[ch_sw]->SET_LogarithmicRepresentation(gb_ut_cfg.log_dynamic_range_enabled[ch_sw]);
            
            if (hw_ch[ind_ch]->MISC_CHANNEL->CONT() == 0) fin = true;
            else
            {
                if (hw_ch[ind_ch]->MISC_CHANNEL->NXT_PROG() == ind_ch) return ELOG(charEUT_PRG_NO_FIN,EUT_PRG_NO_FIN);
                ind_ch = hw_ch[ind_ch]->MISC_CHANNEL->NXT_PROG();
            }
        }
    }
    for (i=0; i<gb_ut_cfg.log_dynamic_range.size(); i++)
    {      
        UT_ALOG_SetDynamicRange(gb_ut_cfg.log_dynamic_range[i], i);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadHWVirtualChannels(void)
{
int result, mux_sel=0, i, n_ch = (int)gb_virtual_channel.size();

   if (UT_GetHardwareType() == HW_TYPE_ULTRASCOPE) return EUT_NONE;

   hw_gb.TRIG_STAT->CURRENT_PROG__SET_PROG(0);

	for (i=0; i<n_ch; i++)
   {
      try
      {
         if (cfg_hw != NULL)
         {
            if ((mux_sel = cfg_hw->GetConnectorEmitterMultiplexerSelect(gb_virtual_channel[i]->cfg_.tx)) < 0) return RLOG(mux_sel);
         }
         else mux_sel = gb_virtual_channel[i]->cfg_.tx;
      }
      catch (exception& e)
      {
         EeLOG(&e);
         throw exception(e.what());
      }
      catch (...)
      {
         NEELOG();
         throw;
      }

   	if ((result = hw_ch[i]->MISC_CHANNEL->EMIT_CH(mux_sel)) < 0) return RLOG(mux_sel);

      if (cfg_hw != NULL)
      {
         if ((mux_sel = cfg_hw->GetConnetorReceiverMultiplexerSelect(gb_virtual_channel[i]->cfg_.rx, gb_virtual_channel[i]->cfg_.alog_enabled ? HWCFG_AmplifierType_LOGARITHMIC : HWCFG_AmplifierType_LINEAR)) < 0)
            return RLOG(result);
      }
      else mux_sel = gb_virtual_channel[i]->cfg_.rx;

      if ((result = hw_ch[i]->MISC_CHANNEL->RECV_CH(mux_sel)) < 0) return RLOG(result);
      if (i+1 < n_ch)
      {
   		if ((result = hw_ch[i]->MISC_CHANNEL->NXT_PROG(i+1)) < 0) return RLOG(result);
   		if ((result = hw_ch[i]->MISC_CHANNEL->CONT(1)) < 0) return RLOG(result);
      }
      else
      {
   		if ((result = hw_ch[i]->MISC_CHANNEL->NXT_PROG(0)) < 0) return RLOG(result);
   		if ((result = hw_ch[i]->MISC_CHANNEL->CONT(0)) < 0) return RLOG(result);
      }
   }
#if defined(_UTBasic)
   if ((result = UT_SetAutoRFFilter (gb_auto_rf_filter)) < 0) return RLOG(result);
#endif
   if ((result = UT_SetPRF (gb_prf)) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateScanData2 (int ch, unsigned int *progress_auxiliar, unsigned int *progress_trigger, char *progress_status, int *signal_end)
{
int result;
C_FAT *fat = NULL;

   if (gb_memory_data_cube)
   {
      if ((result = UT_UpdateScanData(ch)) < 0) return RLOG(result);
   }
   else
   {
      //if (gb_buffer_scan_dsp.size() == 0) return EUT_NONE;
   #if defined(_MSC_VER)
      if (!FS_FileAccess(&gb_file_acq_scan_data[0])) return ELOG(charEUT_FILE, EUT_FILE);
      if ((fat = new C_FAT (&gb_file_acq_scan_data[0])) != NULL)
   #else
      if (!FS_FileAccess(gb_file_acq_scan_data.c_str())) return ELOG(charEUT_FILE, EUT_FILE);
      if ((fat = new C_FAT (gb_file_acq_scan_data.c_str())) != NULL)
   #endif
      {
         if ((result = fat->GetError()) < 0)
         {
            delete fat;
            fat = NULL;
            return RLOG(result);
         }

         //if (ch < 0)
         //{
         //   for (i=0; i<gb_buffer_scan_dsp.size(); i++)
         //   {
         //      if (gb_buffer_scan_dsp[i] != NULL)
         //         gb_buffer_scan_dsp[i]->UpdateScanData (fat, progress_auxiliar, progress_trigger, progress_status, signal_end);
         //   }
         //}
         //else if (ch < gb_buffer_scan_dsp.size())
         //{
         //   if (gb_buffer_scan_dsp[ch] != NULL)
         //      gb_buffer_scan_dsp[ch]->UpdateScanData (fat, progress_auxiliar, progress_trigger, progress_status, signal_end);
         //}
         delete fat;
         fat = NULL;
         //BufDSP_MemoryFree_Swap();
      }
      else return ELOG(charEUT_FILE, EUT_FILE);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateScanData(int id_vch)
{
CPtr *ptr_buffer = NULL;
int i, result;

   if (id_vch < -1)
   {
       for (i = 0; i < gb_virtual_channel.size(); i++)
       {
           if ((result = gb_virtual_channel[i]->buffer_hwut_->DSP_UpdateScanData(&gb_progress_auxiliar_update_scan_data, &gb_progress_trigger_update_scan_data, gb_msg_progress_update_scan_data)) < 0) 
               return RLOG(result);
       }
   }
   else
   {
       if (id_vch == -1) id_vch = gb_selected_virtual_channel;
       if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL || gb_virtual_channel[id_vch]->buffer_hwut_ == NULL)
           return ELOG(charEUT_RANGE, EUT_RANGE);
       if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->DSP_UpdateScanData(&gb_progress_auxiliar_update_scan_data, &gb_progress_trigger_update_scan_data, gb_msg_progress_update_scan_data)) < 0) 
           return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateScanData_SWGate(int id_vch)
{
    CPtr* ptr_buffer = NULL;
    int i, result;

    if (id_vch < -1)
    {
        for (i = 0; i < gb_virtual_channel.size(); i++)
        {
            if ((result = gb_virtual_channel[i]->buffer_hwut_->DSP_UpdateScanData_SWGate(&gb_progress_auxiliar_update_scan_data, &gb_progress_trigger_update_scan_data, gb_msg_progress_update_scan_data)) < 0)
                return RLOG(result);
        }
    }
    else
    {
        if (id_vch == -1) id_vch = gb_selected_virtual_channel;
        if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL || gb_virtual_channel[id_vch]->buffer_hwut_ == NULL)
            return ELOG(charEUT_RANGE, EUT_RANGE);
        if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->DSP_UpdateScanData_SWGate(&gb_progress_auxiliar_update_scan_data, &gb_progress_trigger_update_scan_data, gb_msg_progress_update_scan_data)) < 0)
            return RLOG(result);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadAcquisition (char *file_name, bool load_config)
{
int result;
int64 ut_config_position;
C_FAT *fat = NULL;

   gb_progress_file_acquisition = 0;
   sprintf(gb_msg_progress_file_acquisition, "Loading Config...");

   if (load_config && (ut_config_position = FAT_GetUserPosition_UTConfig(file_name)) >= 0)
   {
      if ((result = UT_LoadConfig(file_name, ut_config_position, true)) < 0)
         return RLOG(result);
   }
   gb_auxiliar_scan_enabled = UT_GetScanLinesAuxiliar() > 0 ? true : false;

try
{
   if ((fat = new C_FAT (file_name)) != NULL)
   {
      if ((result = fat->GetError()) < 0)
      {
         delete fat;
         fat = NULL;
         return RLOG(result);
      }
   }
   else return ELOG(charEUT_FILE, EUT_FILE);

   //UT_MemoryClear();
   UT_MemoryResize();
   BufHWUT_LoadAcquisition(fat);
   gb_file_acq_scan_data = AnsiString(file_name);
}
__finally
{
   if (fat != NULL) delete fat;
   fat = NULL;   
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_Load_ScanData (long index_aux, int ch)
{
CPtr *result = NULL;
int error;
C_FAT *fat = NULL;

#if defined(_MSC_VER)
   if (!FS_FileAccess(&gb_file_acq_scan_data[0]))
#else
   if (!FS_FileAccess(gb_file_acq_scan_data.c_str()))
#endif
   {
      ELOG(charEUT_FILE, EUT_FILE);
      return NULL;
   }
   //if (ch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[ch] != NULL)
   {
      try
      {
#if defined(_MSC_VER)
         if ((fat = new C_FAT (&gb_file_acq_scan_data[0])) != NULL)
#else
         if ((fat = new C_FAT (gb_file_acq_scan_data.c_str())) != NULL)
#endif
         {
            if ((error = fat->GetError()) < 0)
            {
               RLOG(error);
               return NULL;
            }
         }
      }
      __finally
      {
         if (fat != NULL) delete fat;
         fat = NULL;
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadTXRXVirtualChannel (int tx, int rx, int pe_tr, int ch)
{
int result, n_gates = UT_RangeHWGatesNumber();
vector<float> gate_start, gate_width;

   if (ch < 0) ch = gb_selected_virtual_channel;
   if (ch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (tx < 0 || tx > UT_InfoUTChannelsNumber()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if (rx < 0 || rx > 1) return ELOG(charEUT_RANGE, EUT_RANGE);
#endif
   }
   else
   {
      if (rx < 0 || rx > UT_InfoUTChannelsNumber()) return ELOG(charEUT_RANGE, EUT_RANGE);
   }
   //gate_start.resize(n_gates);
   //gate_width.resize(n_gates);
   //for (i=0; i<n_gates; i++)
   //{
   //   gate_start[i] = UT_GetHWGateStartDistance(i, ch);
   //   gate_width[i] = UT_GetHWGateWidthDistance(i, ch);
   //}

   gb_virtual_channel[ch]->cfg_.tx = tx;//-1;
   gb_virtual_channel[ch]->cfg_.rx = rx;//-1;
   if (gb_virtual_channel[ch]->cfg_.pe_tr != pe_tr)
   {
      gb_virtual_channel[ch]->cfg_.pe_tr = pe_tr;
      if ((result = gb_virtual_channel[ch]->UPDATE_AcqDistance()) < 0) return RLOG(result);
   }

   UT_ALOG_SetEnabled(gb_virtual_channel[ch]->cfg_.alog_enabled, ch);
   if (gb_virtual_channel[ch]->cfg_.alog_enabled) UT_LoadGain(0, ch);

   //for (i=0; i< n_gates; i++)
   //{
   //   UT_SetHWGateStartDistance (i, gate_start[i], ch);
   //   UT_SetHWGateWidthDistance (i, gate_width[i], ch);
   //}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la ganancia del canal 'ch'.

 @param[in] data  (dB) Ganancia.
                  - Equipo Ethernet DifraScope:
                    Rango -> [0 dB .. 100 dB] en pasos de 0.2 dB
                  - Equipo USB UltraScope:
                    Rango -> [0 dB .. 80 dB] en pasos de 0.2 dB

 @param[in] ch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_LoadGain (float data, int ch)
{
int result;
float max_gain = UT_RangeMaxGain();
float min_gain = UT_RangeMinGain();

    if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
    if (ch < 0) ch = gb_selected_virtual_channel;
    if (ch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
	if (data < min_gain || data > max_gain) return ELOG(charEUT_RANGE,EUT_RANGE);
    if (gb_virtual_channel[ch]->cfg_.alog_enabled) data = 0;
    if ((result = DSC_LoadGain(data, ch)) < 0) return RLOG(result);
    gb_virtual_channel[ch]->cfg_.gain_db = data;
    return EUT_NONE;
}





