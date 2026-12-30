// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L  C O M P I L A D O R
// =============================================================================

//#include <winbase.h>
#include <time.h>
#include <io.h>
#include <fcntl.h>
#include <math.h>
#include <windows.h>

#if defined(_MSC_VER)
   #include <vector>
   #include <vcclr.h>  
#else
   #include <vector.h>
   #include <IniFiles.hpp>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "CFG_HW.h"
#include "log.h"
#include "cfg_hwerr.h"
#include "hwdsc_info.h"
#include "ut_error_code.h"
#include "utils.h"
#include "hwdsc_config.h"
#include "hwdsc_usrflash.h"
#include "eth_global.h"
#include "fileformat.h"
#include "apiut.h"
#include "c_xml_dsc_hw.h"

#if !defined(_MSC_VER)
   #include "usc.h"
#endif

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

int gb_hw_type = 0;  // Tipo de hardware conectado:
                     // (0) --> Difrascope
                     // (1) --> Ultrascope
CCFG_HW *cfg_hw = NULL;
float HWCFG_ALOG_DYNAMIC_RANGE = -96;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void ResetGlobalVariables_cfg_hw (void)
{
   if (cfg_hw != NULL) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   cfg_hw = NULL;
   HWCFG_ALOG_DYNAMIC_RANGE = -96;
}

// -----------------------------------------------------------------------------
// CSITAU_HW
// ==========
// Descripcion:
//    Constructor de la clase CSITAU_HW.
// -----------------------------------------------------------------------------
CCFG_HW::CCFG_HW (char *path)
   : CXML_DSC_HW()
{
#if defined(_DBG)
char str[255];

   sprintf(str, "CCFG_HW");
   ELOG(str, -1);
#endif
   data_.tofd_ = 1;
   data_.tgc_ = 1;
   data_.external_trigger_ = 1;
   data_.encoder_trigger_ = 1;
   data_.prf_trigger_ = 1;
   data_.c_scan_ = 1;
   data_.b_scan_ = 1;
   data_.pdf_report_ = 1;
   data_.n_virtual_channels_ = 32;
   data_.emi_filter_ = 1;
   data_.fir_filter_ = 1;
   data_.average_ = 1;
   data_.compression_factor_ = 1;
   data_.trigger_level_ = 1;
   data_.pulse_burst_ = 1;
   data_.sampling_frequency_ = 1;

   XMLHW_ResetData(&xml_);
   enabled_ = true;
   ReadSystemConfigXMLFile(path);
   ALOG_UpdateConfig();
}

// -----------------------------------------------------------------------------
// ~CCFG_HW
// ==========
// Descripcion:
//    Destructor de la clase CCFG_HW.
// -----------------------------------------------------------------------------
CCFG_HW::~CCFG_HW ()
{
//   if (xml_hw_ != NULL) delete xml_hw_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::SetConnectorsNumber (int data)
{
int i;

   if (data < 1 || data > HW_MaxChannelsNumber())
      return ELOG(charECFGHW_Range, ECFGHW_Range);
   xml_.hw.connector.resize(data);
   for (i=0; i<xml_.hw.connector.size(); i++)
   {
      xml_.hw.connector[i].type.Set(HWCFG_ChannelType_EMITTER_RECEIVER);
      xml_.hw.connector[i].amplifier_type.Set(HWCFG_AmplifierType_LINEAR);
      xml_.hw.connector[i].selected_amplifier_type.Set(HWCFG_AmplifierType_LINEAR);
      xml_.hw.connector[i].id_log_receiver.Set(-1);
#if defined(_MSC_VER)
      xml_.hw.connector[i].name.Set(to_string(i+1));
#else
      xml_.hw.connector[i].name.Set(IntToStr(i+1));
#endif
      xml_.hw.connector[i].id_emitter.Set(i);
      xml_.hw.connector[i].id_lin_receiver.Set(i);
   }

   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_SetEnabled (int data, int id_connector)
{
   int amplifier_type;

   if (id_connector < 0 || id_connector >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);

   amplifier_type = xml_.hw.connector[id_connector].amplifier_type.Value();
   switch (amplifier_type)
   {
   case HWCFG_AmplifierType_LOGARITHMIC: xml_.hw.connector[id_connector].selected_amplifier_type.Set(HWCFG_AmplifierType_LOGARITHMIC); break;
   case HWCFG_AmplifierType_LINEAR: xml_.hw.connector[id_connector].selected_amplifier_type.Set(HWCFG_AmplifierType_LINEAR); break;
   case HWCFG_AmplifierType_LINEAR_LOGARITHMIC: 
      if (data == HWCFG_AmplifierType_LOGARITHMIC) xml_.hw.connector[id_connector].selected_amplifier_type.Set(HWCFG_AmplifierType_LOGARITHMIC);
      else xml_.hw.connector[id_connector].selected_amplifier_type.Set(HWCFG_AmplifierType_LINEAR);
      break;
   default: 
      xml_.hw.connector[id_connector].amplifier_type.Set(HWCFG_AmplifierType_LINEAR_LOGARITHMIC);
      if (data == HWCFG_AmplifierType_LOGARITHMIC) xml_.hw.connector[id_connector].selected_amplifier_type.Set(HWCFG_AmplifierType_LOGARITHMIC);
      else xml_.hw.connector[id_connector].selected_amplifier_type.Set(HWCFG_AmplifierType_LINEAR);
      break;
   }

   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::SetConnectorAmplifierType (int id_connector, int data)
{
   if (id_connector < 0 || id_connector >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
   if (data < HWCFG_AmplifierType_MIN || data > HWCFG_AmplifierType_MAX)
      return ELOG(charECFGHW_Range, ECFGHW_Range);
	xml_.hw.connector[id_connector].amplifier_type.Set(data);

   if (data == HWCFG_AmplifierType_LINEAR_LOGARITHMIC)
      xml_.hw.connector[id_connector].selected_amplifier_type.Set(HWCFG_AmplifierType_LOGARITHMIC);
   else xml_.hw.connector[id_connector].selected_amplifier_type.Set(data);

   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_GetEnabled (int id_connector)
{
   if (id_connector < 0 || id_connector >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
	return xml_.hw.connector[id_connector].selected_amplifier_type.Value() == HWCFG_AmplifierType_LOGARITHMIC ? 1 : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetAmplifierType (int id_connector)
{
   if (id_connector < 0 || id_connector >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
	return xml_.hw.connector[id_connector].amplifier_type.Value();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::SetConnectorEmitterMultiplexerSelect (int channel, int data)
{
   if (channel < 0 || channel >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
   if (data < HWCFG_MULTIPLEXER_SEL_MIN || data > HWCFG_MULTIPLEXER_SEL_MAX)
      return ELOG(charECFGHW_Range, ECFGHW_Range);
	xml_.hw.connector[channel].id_emitter.Set(data);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetConnectorEmitterMultiplexerSelect (int channel)
{
    if (ChannelIsEmitter(channel) != 1) { ELOG(charECFGHW_ChannelType, ECFGHW_ChannelType); }
	return xml_.hw.connector[channel].id_emitter.Value();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::SetLOGChannelReceiverMultiplexerSelect (int channel, int data)
{
   if (channel < 0 || channel >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
   if (data < HWCFG_MULTIPLEXER_SEL_MIN || data > HWCFG_MULTIPLEXER_SEL_MAX)
      return ELOG(charECFGHW_Range, ECFGHW_Range);
	xml_.hw.connector[channel].id_log_receiver.Set(data);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::SetConnectorLOGReceiverMultiplexerSelect (int channel, int data)
{
   if (channel < 0 || channel >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
   if (data < HWCFG_MULTIPLEXER_SEL_MIN || data > HWCFG_MULTIPLEXER_SEL_MAX)
      return ELOG(charECFGHW_Range, ECFGHW_Range);
	xml_.hw.connector[channel].id_log_receiver.Set(data);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::SetLINChannelReceiverMultiplexerSelect (int channel, int data)
{
   if (channel < 0 || channel >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
   if (data < HWCFG_MULTIPLEXER_SEL_MIN || data > HWCFG_MULTIPLEXER_SEL_MAX)
      return ELOG(charECFGHW_Range, ECFGHW_Range);
	xml_.hw.connector[channel].id_lin_receiver.Set(data);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::SetConnectorLINReceiverMultiplexerSelect (int channel, int data)
{
   if (channel < 0 || channel >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
   if (data < HWCFG_MULTIPLEXER_SEL_MIN || data > HWCFG_MULTIPLEXER_SEL_MAX)
      return ELOG(charECFGHW_Range, ECFGHW_Range);
	xml_.hw.connector[channel].id_lin_receiver.Set(data);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetConnetorReceiverMultiplexerSelect (int channel, int type)
{
   if (ChannelIsReceiver(channel) != 1) return ELOG(charECFGHW_ChannelType, ECFGHW_ChannelType);
   if (xml_.hw.connector[channel].amplifier_type.Value() == HWCFG_AmplifierType_LINEAR_LOGARITHMIC)
   {
      if (type == HWCFG_AmplifierType_LOGARITHMIC) return xml_.hw.connector[channel].id_log_receiver.Value();
      else if (type == HWCFG_AmplifierType_LINEAR) return xml_.hw.connector[channel].id_lin_receiver.Value();
      else
      {
         if (xml_.hw.connector[channel].selected_amplifier_type.Value() == HWCFG_AmplifierType_LOGARITHMIC)
            return xml_.hw.connector[channel].id_log_receiver.Value();
         else
            return xml_.hw.connector[channel].id_lin_receiver.Value();
      }
   }
   else if (xml_.hw.connector[channel].amplifier_type.Value() == HWCFG_AmplifierType_LOGARITHMIC)
	   return xml_.hw.connector[channel].id_log_receiver.Value();
	else
      return xml_.hw.connector[channel].id_lin_receiver.Value();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetChannelName (AnsiString &data, int channel)
{
   if (channel < 0 || channel >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
   data = xml_.hw.connector[channel].name.Value();
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ChannelIsEmitter (int channel)
{
int result;

   if (channel < 0 || channel >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
   switch (xml_.hw.connector[channel].type.Value())
   {
   case HWCFG_ChannelType_EMITTER_RECEIVER:
   case HWCFG_ChannelType_EMITTER: result = 1; break;
   default: result = 0; break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ChannelIsReceiver (int channel)
{
int result;

   if (channel < 0 || channel >= xml_.hw.connector.size())
      return ELOG(charECFGHW_NoChannel, ECFGHW_NoChannel);
   switch (xml_.hw.connector[channel].type.Value())
   {
   case HWCFG_ChannelType_EMITTER_RECEIVER:
   case HWCFG_ChannelType_RECEIVER: result = 1; break;
   default: result = 0; break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::SetSystemConfig (void)
{
   data_ = tmp_;
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
// SystemConfigFileText
// ====================
// Descripcion:
//    Escribe en el fichero de texto "SITAU.TXT" todos los parámetros y
//	  características del sistema configurados mediante la aplicación
//	  SITAUConfig.
//
// Devuelve: Ver códigos de error en "sterr.h".
// -----------------------------------------------------------------------------
int CCFG_HW::SystemConfigFileText (char *file)
{
AnsiString strAux;
int i, j, k, idx;
FILE *f = NULL;
char str[255];
time_t t;
TXML_HW_LogCalibration *alog = NULL;
vector<float> v_float_1, v_float_2;
FILE *f_conversion_table = NULL;
AnsiString file_name;

    if (gb_log_enabled == 0) return ECFGHW_NONE;
    if (file == NULL)
    {
        if (gb_log_file_path == "")
        {
            GetCurrentDirectory(255, str);
            gb_log_file_path = AnsiString(str) + "\\";
        }
        file_name = gb_log_file_path + HWCFG_FILENAME_TXT;
	    if ((f = fopen (file_name.c_str(),"wt")) == NULL) return ELOG(charECFGHW_FILE,ECFGHW_FILE);
    }
    else
    {
		if ((f = fopen (file,"wt")) == NULL) return ELOG(charECFGHW_FILE,ECFGHW_FILE);
    }
    time(&t);
    fprintf (f, "HARDWARE CONFIGURATION - %s\r", ctime(&t));
    UT_InfoLibraryVersion (str, 255);
    if (str != NULL) fprintf (f, "APIUT Library Version: %s", str);
    fprintf (f, "\n-----------------------------------------------------------------");

	// Equipment Information
	fprintf (f, "\n\n=================================================================");
	fprintf (f, "\nSerial Number:    %s", xml_.equipment_information.serial_number.Value().c_str());
	fprintf (f, "\nModel:            %s", xml_.equipment_information.model.Value().c_str());
	fprintf (f, "\nManufacture Date: %s", xml_.equipment_information.manufacture_date.Value().c_str());
	fprintf (f, "\nCalibration Date: %s", xml_.equipment_information.calibration_date.Value().c_str());

	// Hardware
	fprintf (f, "\n\n=================================================================");
    switch(xml_.hw.bandwidth.Value())
    {
    case 0: fprintf (f, "\nBandwidth:                 Standard Frequency"); break;
    case 1: fprintf (f, "\nBandwidth:                 Low Frequency"); break;
    case 2: fprintf (f, "\nBandwidth:                 Mixed, Standard and Low Frequency"); break;
    default: fprintf (f, "\nBandwidth:                 Unknown"); break;
    }
    fprintf (f, "\nHigh Voltage Maximum:      %d V", xml_.hw.high_voltage_max.Value());

    // Encoders
	fprintf (f, "\n\nNumber of encoders: %d", (int)xml_.hw.encoder.size());
	for (i=0; i<xml_.hw.encoder.size(); i++)
	{
		fprintf (f, "\n\n   %d. ENCODER ('%s') - (Id. %d)",
         i,
         xml_.hw.encoder[i].name.Value().c_str(),
         xml_.hw.encoder[i].id.Value());
    }

	// Connectors
	fprintf (f, "\n\nChannels Number: %d", (int)xml_.hw.connector.size());
	for (i=0; i<xml_.hw.connector.size(); i++)
	{
		fprintf (f, "\n\n   %d. CONNECTOR ('%s')", i, xml_.hw.connector[i].name.Value().c_str());
        switch(xml_.hw.connector[i].type.Value())
        {
        case HWCFG_ChannelType_EMITTER_RECEIVER:
            fprintf (f, " - (Emitter-Receiver)");
            switch(xml_.hw.connector[i].amplifier_type.Value())
            {
            case HWCFG_AmplifierType_LINEAR:
                fprintf (f, "\n      Amplifier Type:      Linear");
                fprintf (f, "\n      Id. Emitter:         %d",xml_.hw.connector[i].id_emitter.Value());
                fprintf (f, "\n      Id. Linear Receiver: %d",xml_.hw.connector[i].id_lin_receiver.Value());
                break;
            case HWCFG_AmplifierType_LOGARITHMIC:
                fprintf (f, "\n      Amplifier Type:           Logarithmic");
                fprintf (f, "\n      Id. Emitter:              %d",xml_.hw.connector[i].id_emitter.Value());
                fprintf (f, "\n      Id. Logarithmic Receiver: %d",xml_.hw.connector[i].id_log_receiver.Value());
                break;
            case HWCFG_AmplifierType_LINEAR_LOGARITHMIC:
                fprintf (f, "\n      Amplifier Type:           Linear-Logarithmic");
                fprintf (f, "\n      Id. Emitter:              %d",xml_.hw.connector[i].id_emitter.Value());
                fprintf (f, "\n      Id. Linear Receiver:      %d",xml_.hw.connector[i].id_lin_receiver.Value());
                fprintf (f, "\n      Id. Logarithmic Receiver: %d",xml_.hw.connector[i].id_log_receiver.Value());
                break;
            default:
                fprintf (f, "\n      Amplifier Type:           Unknown");
                fprintf (f, "\n      Id. Emitter:              %d",xml_.hw.connector[i].id_emitter.Value());
                fprintf (f, "\n      Id. Linear Receiver:      %d",xml_.hw.connector[i].id_lin_receiver.Value());
                fprintf (f, "\n      Id. Logarithmic Receiver: %d",xml_.hw.connector[i].id_log_receiver.Value());
                break;
            }
            break;
        case HWCFG_ChannelType_EMITTER:
            fprintf (f, " - (Emitter)");
            fprintf(f, "\n      Id. Emitter:         %d", xml_.hw.connector[i].id_emitter.Value());
            //fprintf (f, " - (Id. %d)",xml_.hw.connector[i].id_emitter.Value());
            break;
        case HWCFG_ChannelType_RECEIVER:
            fprintf (f, " - (Receiver)");
            switch(xml_.hw.connector[i].amplifier_type.Value())
            {
            case HWCFG_AmplifierType_LINEAR:
                //fprintf (f, " - (Id. %d)",xml_.hw.connector[i].id_lin_receiver.Value());
                fprintf (f, "\n      Amplifier Type: Linear");
                fprintf(f, "\n      Id. Linear Receiver: %d", xml_.hw.connector[i].id_lin_receiver.Value());
                break;
            case HWCFG_AmplifierType_LOGARITHMIC:
                //fprintf (f, " - (Id. %d)",xml_.hw.connector[i].id_log_receiver.Value());
                fprintf (f, "\n      Amplifier Type: Logarithmic");
                fprintf(f, "\n      Id. Logarithmic Receiver: %d", xml_.hw.connector[i].id_log_receiver.Value());
                break;
            case HWCFG_AmplifierType_LINEAR_LOGARITHMIC:
                fprintf (f, "\n      Amplifier Type:           Linear-Logarithmic");
                fprintf (f, "\n      Id. Linear Receiver:      %d",xml_.hw.connector[i].id_lin_receiver.Value());
                fprintf (f, "\n      Id. Logarithmic Receiver: %d",xml_.hw.connector[i].id_log_receiver.Value());
                break;
            default:
                fprintf (f, "\n      Amplifier Type:           Unknown");
                fprintf (f, "\n      Id. Linear Receiver:      %d",xml_.hw.connector[i].id_lin_receiver.Value());
                fprintf (f, "\n      Id. Logarithmic Receiver: %d",xml_.hw.connector[i].id_log_receiver.Value());
                break;
            }
            break;
        default: fprintf (f, "\n      Type: Unknown"); break;
        }

        if (xml_.hw.connector[i].amplifier_type.Value() != HWCFG_AmplifierType_LINEAR)
        {
            for (j=0; j<xml_.hw.connector[i].alog.size(); j++)
            {
                alog = &xml_.hw.connector[i].alog[j];
                fprintf (f, "\r      ...........................................................");
                fprintf (f, "\r      ALOG Config Name: %s\r", alog->name.Value().c_str());

                fprintf (f, "\r      Decimate Factor: %d", alog->decimate_factor.Value());
                if (alog->fir_enabled.Value())
                    fprintf (f, "\r      FIR Filter: ENABLED [%f KHz.. %f KHz]", alog->fir_low_frequency.Value(), alog->fir_high_frequency.Value());
                else fprintf (f, "\r      FIR Filter: DISABLED [%f KHz.. %f KHz]", alog->fir_low_frequency.Value(), alog->fir_high_frequency.Value());

                v_float_1 = alog->db_calibration.Value();
                fprintf (f, "\r      db Points (%d): ", (int)v_float_1.size());
                for (k=0; k<v_float_1.size(); k++) fprintf (f, "%.1f ", v_float_1[k]);

                v_float_2 = alog->ad_calibration.Value();
                fprintf (f, "\r      AD Value Points (%d): ", (int)v_float_2.size());
                for (k=0; k<v_float_2.size(); k++) fprintf (f, "%.1f ", v_float_2[k]);

                fprintf (f, "\r      Error: ");
                for (k=0; k<v_float_1.size() && k<v_float_2.size(); k++)
                {
                    idx = v_float_2[k] + 32768;
                    if (idx >= 0 && idx < alog->conversion.size()) fprintf (f, "(%.1f dB)%.2f ", v_float_1[k], (float)alog->conversion[idx] / (float)10);
                }

                v_float_1 = alog->coefficients.Value();
                fprintf (f, "\r      Coefficients (degree %d): ", alog->degree.Value());
                for (k=0; k<v_float_1.size(); k++) fprintf (f, "%f ", v_float_1[k]);

                if (v_float_2.size() > 0) fprintf (f, "\r      Max. Signal:           %d (0 dB)", Round32(v_float_2[0]));
                fprintf (f, "\r      Dynamic Range:         %.1f dB", alog->dynamic_range.Value());
                fprintf (f, "\r      Conversion Table Size: %d [%d..%d]", (int)alog->conversion.size(), alog->conversion_start, alog->conversion_end);
            }
        }
    }

	// Software
	fprintf (f, "\n\n=================================================================");
	fprintf (f, "\nVirtual Channels Number:   %d", data_.n_virtual_channels_);
	fprintf (f, "\nTOFD Software:             %d", data_.tofd_);
	fprintf (f, "\nTGC Curve:                 %d", data_.tgc_);
	fprintf (f, "\nExternal Trigger:          %d", data_.external_trigger_);
	fprintf (f, "\nEncoder Trigger:           %d", data_.encoder_trigger_);
	fprintf (f, "\nPRF Trigger:               %d", data_.prf_trigger_);
	fprintf (f, "\nB-Scan Image:              %d", data_.b_scan_);
	fprintf (f, "\nC-Scan Image:              %d", data_.c_scan_);

	fprintf (f, "\n\n=================================================================");
   fprintf (f, "\nWINSOCK DLL Version:     %d.%d",gb_winsock_major_version,gb_winsock_minor_version);
   fprintf (f, "\nWINSOCK DLL Description: %s",gb_winsock_description.c_str());
   fprintf (f, "\nWINSOCK DLL Status:      %s",gb_winsock_status.c_str());

	fclose(f);

	return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
AnsiString CCFG_HW::GetEncoderConnector (int encoder)
{
   if (encoder >= (int)xml_.hw.encoder.size())
   {
      ELOG(charECFGHW_NoEncoder, ECFGHW_NoEncoder);
      return "";
   }
   return xml_.hw.encoder[encoder].name.Value();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::IsEncoderEnabled (int id)
{
int i, result = 0;

   for (i=0; i<xml_.hw.encoder.size(); i++)
   {
      if (xml_.hw.encoder[i].id.Value() == id) result = 1;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_TGCCurve(void)
{
#if !defined(_MSC_VER)
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoCAT();
   else
#endif
      return data_.tgc_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_ExternalTrigger(void)
{
#if !defined(_MSC_VER)
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoExternalTrigger();
   else
#endif
      return data_.external_trigger_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_EncoderTrigger(void)
{
#if !defined(_MSC_VER)
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoEncoderTrigger();
   else
#endif
      return data_.encoder_trigger_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_PRFTrigger(void)
{
#if !defined(_MSC_VER)
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoPRFTrigger();
   else
#endif
      return data_.prf_trigger_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_CScan(void)
{
#if !defined(_MSC_VER)
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_RDCFGcscan();
   else
#endif
      return data_.c_scan_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_BScan(void)
{
#if !defined(_MSC_VER)
int result;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
   {
      if ((result = USC_RDCFGbscan()) < 0)
         return 1;
      return result;
   }
   else
#endif
      return data_.b_scan_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_PulseBurst(void)
{
#if !defined(_MSC_VER)   
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoPulseBurst();
   else
#endif
      return data_.pulse_burst_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_EMIFilter(void)
{
#if !defined(_MSC_VER)   
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoEMIFilter();
   else
#endif
      return data_.emi_filter_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_FIRFilter(void)
{
#if !defined(_MSC_VER)   
int result;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
   {
      if ((result = USC_RDCFGrf()) < 0)
         return 1;
      return result;
   }
   else
#endif
      return data_.fir_filter_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_Average(void)
{
#if !defined(_MSC_VER)
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoAverage();
   else
#endif
      return data_.average_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_CompressionFactor(void)
{
#if !defined(_MSC_VER)   
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoCompressionFactor();
   else
#endif
      return data_.compression_factor_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_TriggerLevel(void)
{
#if !defined(_MSC_VER)
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoTriggerLevel();
   else
#endif
      return data_.trigger_level_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_SamplingFrequency(void)
{
#if !defined(_MSC_VER)   
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) // ULTARSCOPE
      return USC_GetInfoSamplingFrequency();
   else
#endif
      return data_.sampling_frequency_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::GetSW_TOFDSoftware(void)
{
#if defined(_TOFD)
   return data_.tofd_;
#else
   return 0;
#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CCFG_HW::ALOG_UpdateConfig(TXML_HW_LogCalibration *alog, int id_alog)
{
int result, i, linear_range, max_signal, xml_max_signal, degree, n_points;
float db, data_float;
bool flg, flg_up, error;
vector<float> ad_value, db_value, coefficients, coefficients_linear;

   if (alog != NULL)
   {
      ad_value = alog->ad_calibration.Value();
      if (ad_value.size() == 0) return;

      db_value = alog->db_calibration.Value();
      if (db_value.size() == 0) return;

      if ((n_points = (int)ad_value.size()) == 0 || n_points != (int)db_value.size()) return;

      degree = alog->degree.Value();
      coefficients.resize(degree + 1);
      if ((result = polyfitval_n_grado (
                           &db_value[0],
                           &ad_value[0],
                           &coefficients[0],
                           NULL,
                           NULL,
                           NULL,
                           NULL,
                           -1,
                           n_points,
                           degree)) < 0)
         return;
      if (coefficients.size() == 0) return;
      alog->coefficients.Set(coefficients);

      xml_max_signal = (int)ad_value[0];
      linear_range = Round32((float)pow(2,16));
      for (i=xml_max_signal, flg=false, flg_up=true, error=false; !error && !flg && i<32000 && i>-32000;)
      {
         data_float = polyval_y(coefficients, i);
         if (fabs(data_float) < 0.01) flg = true;
         else if (data_float < 0)
         {
            if (flg_up) i++;
            else error = true;
         }
         else
         {
            flg_up = false;
            i--;
         }
      }
      max_signal = i + 32768;

      alog->conversion.resize(linear_range);
      for (i=linear_range-1; i>0 && i>max_signal; i--) alog->conversion[i] = 0;
      alog->conversion_start = 0;
      alog->conversion_end = i;
      for (flg=false; !flg && i > 0; i--)
      {
         db = polyval_y(coefficients, i - 32768);
         if (db < alog->dynamic_range.Value())
         {
            alog->conversion[i] = Round16(alog->dynamic_range.Value() * 10);
            alog->conversion_start = i;
            flg = true;
         }
         else alog->conversion[i] = Round16(db * 10);
//         if (db < HWCFG_ALOG_DYNAMIC_RANGE) flg = true;
      }

//      alog->hw_dynamic_range = db;
//      alog->min_db_signal = Round16(db * 10);
      for (; i > 0; i--) alog->conversion[i] = Round16(db * 10);

      // Table de converión lineal
      coefficients_linear.resize(2);
      if ((result = polyfitval_n_grado (
                           &db_value[0],
                           &ad_value[0],
                           &coefficients_linear[0],
                           NULL,
                           NULL,
                           NULL,
                           NULL,
                           -1,
                           n_points,
                           1)) < 0)
         return;
      if (coefficients_linear.size() == 0) return;
      alog->coefficients_linear.Set(coefficients_linear);

      alog->conversion_linear.resize(linear_range);
      for (i=linear_range-1; i>0 && i>max_signal; i--) 
          alog->conversion_linear[i] = 0;
      alog->conversion_linear_start = 0;
      alog->conversion_linear_end = i;
      for (flg=false; !flg && i > 0; i--)
      {
         db = polyval_y(coefficients_linear, i - 32768);
         if (db < alog->dynamic_range.Value())
         {
            alog->conversion_linear[i] = Round16(alog->dynamic_range.Value() * 10);
            alog->conversion_linear_start = i;
            flg = true;
         }
         else alog->conversion_linear[i] = Round16(db * 10);
      }
      for (; i > 0; i--) alog->conversion_linear[i] = Round16(db * 10);

      alog->error_linear_max = -32700;
      alog->error_linear.resize(linear_range);
      for (i=0; i<alog->error_linear.size() && i<alog->conversion.size() && i<alog->conversion_linear.size(); i++)
      {
         alog->error_linear[i] = abs(alog->conversion_linear[i] - alog->conversion[i]);
         if (alog->error_linear_max < alog->error_linear[i]) alog->error_linear_max = alog->error_linear[i];
      }

      //Print("DSC_HW.TXT");
      SystemConfigFileText();
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CCFG_HW::ALOG_UpdateConfig(void)
{
int i, j;
#if defined(_DBG)
char str[255];

   sprintf(str, "ALOG_UpdateConfig");
   ELOG(str, -1);
#endif
   for (i=0; i<xml_.hw.connector.size(); i++)
   {
      for (j=0; j<xml_.hw.connector[i].alog.size(); j++)
         ALOG_UpdateConfig(&xml_.hw.connector[i].alog[j], j);
   }
   SystemConfigFileText();
   //Print(FILENAME_CONFIG_SYS_TXT);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_SetSmoothing(int data, int id_connector)
{
   if (id_connector >= 0 && id_connector < xml_.hw.connector.size())
      xml_.hw.connector[id_connector].id_smoothing = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_GetSmoothing(int id_connector)
{
   if (id_connector >= 0 && id_connector < xml_.hw.connector.size())
      return xml_.hw.connector[id_connector].id_smoothing;
   else return ELOG(charECFGHW_Range, ECFGHW_Range);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_GetDSP ( int *decimate_factor,
                           float *low_frequency,
                           float *high_frequency,
                           bool *fir_enabled,
                           float *dynamic_range,
                           int *degree,
                           int id_smoothing,
                           int id_connector)
{
   if (fir_enabled != NULL) *fir_enabled = 0;
   if (low_frequency != NULL) *low_frequency = 0;
   if (high_frequency != NULL) *high_frequency = 0;
   if (decimate_factor != NULL) *decimate_factor = 0;
   if (dynamic_range != NULL) *dynamic_range = 0;
   if (degree != NULL) *degree = 0;
   if (  id_connector >= 0 &&
         id_connector < xml_.hw.connector.size() &&
         id_smoothing >= 0 &&
         id_smoothing < xml_.hw.connector[id_connector].alog.size())
   {
      if (fir_enabled != NULL) *fir_enabled = xml_.hw.connector[id_connector].alog[id_smoothing].fir_enabled.Value();
      if (low_frequency != NULL) *low_frequency = xml_.hw.connector[id_connector].alog[id_smoothing].fir_low_frequency.Value();
      if (high_frequency != NULL) *high_frequency = xml_.hw.connector[id_connector].alog[id_smoothing].fir_high_frequency.Value();
      if (decimate_factor != NULL) *decimate_factor = xml_.hw.connector[id_connector].alog[id_smoothing].decimate_factor.Value();
      if (dynamic_range != NULL) *dynamic_range = xml_.hw.connector[id_connector].alog[id_smoothing].dynamic_range.Value();
      if (degree != NULL) *degree = xml_.hw.connector[id_connector].alog[id_smoothing].degree.Value();
      return EUT_NONE;
   }
   else return ELOG(charECFGHW_Range, ECFGHW_Range);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
AnsiString CCFG_HW::ALOG_GetSmoothingName(int id_alog, int id_connector)
{
AnsiString result;

   if (id_connector >= 0 && id_connector < xml_.hw.connector.size())
   {
      if (id_alog >= 0 && id_alog<xml_.hw.connector[id_connector].alog.size())
         result = xml_.hw.connector[id_connector].alog[id_alog].name.Value();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_GetSmoothingNumber (int id_connector)
{
int result = 0;

   if (id_connector >= 0 && id_connector < xml_.hw.connector.size())
      result = (int)xml_.hw.connector[id_connector].alog.size();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int CCFG_HW::ALOG_dB(short int data, int id_connector)
{
int idx;
TXML_HW_LogCalibration *alog = NULL;

   if (id_connector >= 0 && id_connector < xml_.hw.connector.size())
   {
      idx = xml_.hw.connector[id_connector].id_smoothing;
      if (idx >= 0 && idx <= xml_.hw.connector[id_connector].alog.size())
      {
         alog = &xml_.hw.connector[id_connector].alog[idx];
         idx = data + 32768;
         if (idx < alog->conversion.size()) return alog->conversion[idx];
         else return data;
      }
      else return data;
   }
   else return data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int CCFG_HW::ALOG_MindBSignal(int ch)
{
short int result;

   if (ch < alog_.size())
      result = alog_[ch].min_db_signal;
   else if (ch == 1) result = HWCFG_ALOG_CH2_MIN_SIGNAL_NO_FIR;
   else result = HWCFG_ALOG_CH1_MIN_SIGNAL_NO_FIR;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CCFG_HW::ALOG_SetDynamicRange(float data, int id_connector)
{
int id_alog;

   if (id_connector >= 0 && id_connector<xml_.hw.connector.size())
   {
      if (  (id_alog = xml_.hw.connector[id_connector].id_smoothing) >= 0 &&
            id_alog<xml_.hw.connector[id_connector].alog.size())
      {
         xml_.hw.connector[id_connector].alog[id_alog].dynamic_range.Set(data);
         ALOG_UpdateConfig(&xml_.hw.connector[id_connector].alog[id_alog], id_alog);
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CCFG_HW::ALOG_GetDynamicRange(int id_connector)
{
float id_alog, result = 0;

   if (id_connector >= 0 && id_connector<xml_.hw.connector.size())
   {
      if (  (id_alog = xml_.hw.connector[id_connector].id_smoothing) >= 0 &&
            id_alog<xml_.hw.connector[id_connector].alog.size())
         result = xml_.hw.connector[id_connector].alog[id_alog].dynamic_range.Value();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CCFG_HW::ALOG_GetHWDynamicRange(int ch)
{
   return ALOG_GetDynamicRange(ch);
//float result;
//
//   if (ch < alog_.size())
//      result = alog_[ch].hw_dynamic_range;
//   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_SetEnvelopeSmoothingEnable(int ch, int data)
{
int min_signal = 32700;

   if (ch >= alog_.size()) return ELOG(charEUT_CH, EUT_CH);

   if (data)
   {
      alog_[ch].conversion_table.assign ( alog_[ch].env.conversion_table.begin(),
                                          alog_[ch].env.conversion_table.end());
      alog_[ch].max_signal = alog_[ch].env.max_signal;
      alog_[ch].min_signal = alog_[ch].env.min_signal;
      alog_[ch].min_db_signal = alog_[ch].env.min_db_signal;
//      alog_[ch].dynamic_range = alog_[ch].env.dynamic_range;
//      alog_[ch].hw_dynamic_range = alog_[ch].env.hw_dynamic_range;
   }
   else
   {
      alog_[ch].conversion_table.assign ( alog_[ch].no_env.conversion_table.begin(),
                                          alog_[ch].no_env.conversion_table.end());
      alog_[ch].max_signal = alog_[ch].no_env.max_signal;
      alog_[ch].min_signal = alog_[ch].no_env.min_signal;
      alog_[ch].min_db_signal = alog_[ch].no_env.min_db_signal;
//      alog_[ch].dynamic_range = alog_[ch].no_env.dynamic_range;
//      alog_[ch].hw_dynamic_range = alog_[ch].no_env.hw_dynamic_range;
   }
   alog_[ch].envelope_smoothing = data;
   return EUT_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
//int CCFG_HW::Print(char *file, bool print_alog_table)
//{
//int i, j, k, idx;
//FILE *f = NULL, *f_conversion_table = NULL;
//time_t t;
//char file_name[255];
//AnsiString str;
//TXML_HW_LogCalibration *alog;
//vector<float> v_float_1, v_float_2;
//#if defined(_DBG)
//char s[255];
//
//   sprintf(s, "Print");
//   ELOG(s, -1);
//#endif
//
//   if ((f = fopen(file,"wb")) == NULL) return ELOG(charEUT_FILE, EUT_FILE);
//   time(&t);
//   fprintf (f, "\r\nHW Information - %s", ctime(&t));
//   fprintf (f, "===========================================================");
//
//   fprintf (f, "\r\n    Serial Number:    %s", xml_.equipment_information.serial_number.Value().c_str());
//   fprintf (f, "\r\n    Model:            %s", xml_.equipment_information.model.Value().c_str());
//   fprintf (f, "\r\n    Manufacture Date: %s", xml_.equipment_information.manufacture_date.Value().c_str());
//   fprintf (f, "\r\n    Calibration Date: %s", xml_.equipment_information.calibration_date.Value().c_str());
//
//   fprintf (f, "\r\nHW Configuration");
//   fprintf (f, "===========================================================");
//   if (xml_.hw.bandwidth.Value() == 1) fprintf (f, "\r\n    Bandwidth: LOW FREQUENCY");
//   else if (xml_.hw.bandwidth.Value() == 2) fprintf (f, "\r\n    Bandwidth: STANDARD");
//   else fprintf(f, "\r\n    Bandwidth: WIDE");
//   fprintf (f, "\r\n    Hig Voltage Maximum: %d", xml_.hw.high_voltage_max.Value());
//   fprintf (f, "\r\n    Channels Number: %d", (int)xml_.hw.connector.size());
//
//   for (i=0; i<xml_.hw.connector.size(); i++)
//   {
//      fprintf (f, "\r\n___________________________________________________________");
//      fprintf (f, "\r\n--> Rx Connector %d (%s)\r\n", i, xml_.hw.connector[i].name.Value().c_str());
//
//      switch (xml_.hw.connector[i].amplifier_type.Value())
//      {
//         case 0: fprintf (f, "\r\n    Amplifier Type: LINEAR"); break;
//         case 1: fprintf (f, "\r\n    Amplifier Type: LOGARITHMIC"); break;
//         case 2: fprintf (f, "\r\n    Amplifier Type: DUAL"); break;
//         default: fprintf (f, "\r\n    Amplifier Type: UNKNOWN"); break;
//      }
//      fprintf (f, "\r\n    Id. Emitter:      %d", xml_.hw.connector[i].id_emitter.Value());
//      fprintf (f, "\r\n    Id. LIN Receiver: %d", xml_.hw.connector[i].id_lin_receiver.Value());
//      fprintf (f, "\r\n    Id. LOG Receiver: %d", xml_.hw.connector[i].id_log_receiver.Value());
//
//      for (j=0; j<xml_.hw.connector[i].alog.size(); j++)
//      {
//         alog = &xml_.hw.connector[i].alog[j];
//
//         fprintf (f, "\r\n    ...........................................................");
//         fprintf (f, "\r\n    ALOG Config Name: %s\r\n", alog->name.Value().c_str());
//
//         fprintf (f, "\r\n    Decimate Factor: %d", alog->decimate_factor.Value());
//         if (alog->fir_enabled.Value())
//            fprintf (f, "\r\n    FIR Filter: ENABLED [%f KHz.. %f KHz]", alog->fir_low_frequency.Value(), alog->fir_high_frequency.Value());
//         else
//            fprintf (f, "\r\n    FIR Filter: DISABLED [%f KHz.. %f KHz]", alog->fir_low_frequency.Value(), alog->fir_high_frequency.Value());
//
//         v_float_1 = alog->db_calibration.Value();
//         fprintf (f, "\r\n    db Points (%d): ", (int)v_float_1.size());
//         for (k=0; k<v_float_1.size(); k++) fprintf (f, "%.1f ", v_float_1[k]);
//
//         v_float_2 = alog->ad_calibration.Value();
//         fprintf (f, "\r\n    AD Value Points (%d): ", (int)v_float_2.size());
//         for (k=0; k<v_float_2.size(); k++) fprintf (f, "%.1f ", v_float_2[k]);
//
//         fprintf (f, "\r\n    Error: ");
//         for (k=0; k<v_float_1.size() && k<v_float_2.size(); k++)
//         {
//            idx = (int)v_float_2[k] + 32768;
//            if (idx >= 0 && idx < alog->conversion.size())
//               fprintf (f, "(%.1f dB)%.2f ", v_float_1[k], (float)alog->conversion[idx] / (float)10);
//         }
//
//         v_float_1 = alog->coefficients.Value();
//         fprintf (f, "\r\n    Coefficients (Degree %d): ", alog->degree.Value());
//         for (k=0; k<v_float_1.size(); k++) fprintf (f, "%f ", v_float_1[k]);
//
//         if (v_float_2.size() > 0)
//            fprintf (f, "\r\n    Max. Signal:           %d (0 dB)", Round32(v_float_2[0]));
//         fprintf (f, "\r\n    Dynamic Range:         %.1f dB", alog->dynamic_range.Value());
//         fprintf (f, "\r\n    Conversion Table Size: %d [%d..%d]\r\n",
//            (int)alog->conversion.size(),
//            alog->conversion_start,
//            alog->conversion_end);
//
//         if (print_alog_table)
//         {
//            sprintf(file_name, "alog_table_%d.TXT", i);
//            if ((f_conversion_table = fopen(file_name,"wb")) != NULL)
//            {
//               for (k=0; k<alog->conversion.size(); k++)
//                  fprintf (f_conversion_table, "%d ", alog->conversion[k]);
//            }
//            fclose(f_conversion_table);
//
//            sprintf(file_name, "alog_table_db_%d_%d.TXT", i, j);
//            if ((f_conversion_table = fopen(file_name,"wb")) != NULL)
//            {
////               fprintf (f_conversion_table, "dB");
//               for (k=alog->conversion_start; k<alog->conversion_end && k<alog->conversion.size(); k++)
//                  fprintf (f_conversion_table, "%.1f ", (float)alog->conversion[k] / (float)10);
//            }
//            fclose(f_conversion_table);
//
//            sprintf(file_name, "alog_table_ad_%d_%d.TXT", i, j);
//            if ((f_conversion_table = fopen(file_name,"wb")) != NULL)
//            {
////               fprintf (f_conversion_table, "AD Value");
//               for (k=alog->conversion_start; k<alog->conversion_end && k<alog->conversion.size(); k++)
//                  fprintf (f_conversion_table, "%d ", k - 32768);
//            }
//            fclose(f_conversion_table);
//
//            sprintf(file_name, "alog_db_%d_%d.TXT", i, j);
//            v_float_1 = alog->db_calibration.Value();
//            if ((f_conversion_table = fopen(file_name,"wb")) != NULL)
//            {
//               for (k=0; k<v_float_1.size(); k++)
//                  fprintf (f_conversion_table, "%.1f ", (float)v_float_1[k]);
//            }
//            fclose(f_conversion_table);
//
//            sprintf(file_name, "alog_ad_%d_%d.TXT", i, j);
//            v_float_1 = alog->ad_calibration.Value();
//            if ((f_conversion_table = fopen(file_name,"wb")) != NULL)
//            {
//               for (k=0; k<v_float_1.size(); k++)
//                  fprintf (f_conversion_table, "%.1f ", (float)v_float_1[k]);
//            }
//            fclose(f_conversion_table);
//         }
//      }
//   }
//   fclose(f);
//#if defined(_DBG)
//   sprintf(s, "Print - end");
//   ELOG(s, -1);
//#endif
//   return EUT_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ReadSystemConfigXMLFile (char *path, char *file)
{
int enabled = 0;
vector<BYTE> options;
vector<int> esp_fields;
vector<unsigned short> pinout, id_bases;
AnsiString str;
char str_error[255];
//TXML_Data *xml_data = NULL;
CXML_DSC_HW *xml_file = NULL;
#if defined(_MSC_VER)
System::String ^file_string = nullptr;
#endif

#if defined(_DBG)
char s[255];

   sprintf(s, "ReadSystemConfigXMLFile");
   ELOG(s, -1);
#endif
   if (path == NULL) path = ".\\";
   if (file == NULL) str = AnsiString(path) + AnsiString(FILENAME_CONFIG_SYS_XML);
	else str = AnsiString(path) + AnsiString(file);

#if defined(_MSC_VER)
   file_string = gcnew System::String(str.c_str());
   if (!System::IO::File::Exists(file_string))
#else
   if (!FileExists(str.c_str()))
#endif
   {
      sprintf(str_error, "Error, '%s' doesn't exist", str.c_str());
      return ELOG(str_error, EUT_FILE);
   }

   try
   {
      if ((xml_file = new CXML_DSC_HW(str)) != NULL)
      {
         if (!xml_file->GetError())
         {
            CXML_DSC_HW::Copy(xml_file->GetConfigData());
            ALOG_UpdateConfig();
         }
      }
//   if (xml_file == NULL) return ELOG(charEUT_PtrAccess_NULL, EUT_PtrAccess_NULL);
//   if ((xml_data = xml_file->GetData()) == NULL) return ELOG(charEUT_PtrAccess_NULL, EUT_PtrAccess_NULL);
//   if ((result = LoadXMLData(xml_data)) < 0) return RLOG(result);
   }
   __finally
   {
#if defined(_DBG)
      sprintf(s, "delete xml_file");
      ELOG(s, -1);
#endif
      if (xml_file != NULL) delete xml_file;
      xml_file = NULL;
#if defined(_DBG)
      sprintf(s, "delete xml_file - end");
      ELOG(s, -1);
#endif
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::AddLogarithmicAmplifierCalibrate ( char *name,
                  float *db,
                  float *ad_value,
                  int n_points,
                  int degree,
                  //short int min_signal,
                  float dynamic_range,
                  bool fir_enabled,
                  float fir_low_frequency,
                  float fir_high_frequency,
                  int decimate_factor,
                  int id_connector)
{
int i, result;
vector<float> coefficients;
TXML_HW_LogCalibration item;
vector<float> v_float;

   if (n_points > 0 && db != NULL && ad_value != NULL && id_connector >= 0 && id_connector < xml_.hw.connector.size())
   {
      coefficients.resize(degree + 1);
      if ((result = polyfitval_n_grado (
                           db,
                           ad_value,
                           &coefficients[0],
                           NULL,
                           NULL,
                           NULL,
                           NULL,
                           -1,
                           n_points,
                           degree)) < 0)
         return RLOG(result);

      item.name.Set(AnsiString(name));
      item.dynamic_range.Set(dynamic_range);
      item.fir_enabled.Set(fir_enabled);
      item.fir_low_frequency.Set(fir_low_frequency);
      item.fir_high_frequency.Set(fir_high_frequency);
      item.decimate_factor.Set(decimate_factor);
      item.degree.Set(degree);
      item.coefficients.Set(coefficients);

      v_float.clear();
      for (i=0; i<n_points; i++) v_float.push_back(db[i]);
      item.db_calibration.Set(v_float);

      v_float.clear();
      for (i=0; i<n_points; i++) v_float.push_back(ad_value[i]);
      item.ad_calibration.Set(v_float);

      ALOG_UpdateConfig(&item, (int)xml_.hw.connector[id_connector].alog.size());

      xml_.hw.connector[id_connector].alog.push_back(item);

      //Print(FILENAME_CONFIG_SYS_TXT);
      SystemConfigFileText();
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ChangeLogarithmicAmplifierCalibrate ( char *name,
                  vector<float> &db,
                  vector<float> &ad_value,
                  int degree,
                  float dynamic_range,
                  bool fir_enabled,
                  float fir_low_frequency,
                  float fir_high_frequency,
                  int decimate_factor,
                  int id_smoothing,
                  int id_connector)
{
int i, result, n_points;
vector<float> coefficients;
vector<float> v_float;
TXML_HW_LogCalibration *alog = NULL;

   if ((n_points = (int)db.size()) > 0 && n_points == (int)ad_value.size())
   {
      if (n_points > 0 && id_connector >= 0 && id_connector < xml_.hw.connector.size())
      {
         if (id_smoothing < xml_.hw.connector[id_connector].alog.size())
         {
            alog = &xml_.hw.connector[id_connector].alog[id_smoothing];
            coefficients.resize(degree + 1);
            if ((result = polyfitval_n_grado (
                                 &db[0],
                                 &ad_value[0],
                                 &coefficients[0],
                                 NULL,
                                 NULL,
                                 NULL,
                                 NULL,
                                 -1,
                                 n_points,
                                 degree)) < 0)
               return RLOG(result);

            alog->name.Set(AnsiString(name));
            alog->dynamic_range.Set(dynamic_range);
            alog->fir_enabled.Set(fir_enabled);
            alog->fir_low_frequency.Set(fir_low_frequency);
            alog->fir_high_frequency.Set(fir_high_frequency);
            alog->decimate_factor.Set(decimate_factor);
            alog->degree.Set(degree);
            alog->coefficients.Set(coefficients);

            v_float.clear();
            for (i=0; i<n_points; i++) v_float.push_back(db[i]);
            alog->db_calibration.Set(v_float);

            v_float.clear();
            for (i=0; i<n_points; i++) v_float.push_back(ad_value[i]);
            alog->ad_calibration.Set(v_float);

            ALOG_UpdateConfig(alog, (int)xml_.hw.connector[id_connector].alog.size());

            //Print(FILENAME_CONFIG_SYS_TXT);
            SystemConfigFileText();
         }
         else return ELOG(charECFGHW_IdSmoothing, ECFGHW_IdSmoothing);
      }
   }
   else return ELOG(charECFGHW_Range, ECFGHW_Range);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ClearLogarithmicAmplifierCalibrate (int id_connector)
{
   if (id_connector >= 0 && id_connector<xml_.hw.connector.size())
      xml_.hw.connector[id_connector].alog.clear();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::SaveXMLFileConfig (char *file)
{
int result;

   if ((result = CreateXMLFile(AnsiString(file))) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_GetErrordB (vector<float> &db, vector<float> &error, float *max_error, int id_smoothing, int id_connector)
{
int i, idx;
vector<float> ad_value;
float error_db;

   error.clear();
   if (id_connector >= 0 && id_connector<xml_.hw.connector.size() && id_smoothing >= 0 && id_smoothing<xml_.hw.connector[id_connector].alog.size())
   {
      db = xml_.hw.connector[id_connector].alog[id_smoothing].db_calibration.Value();
      ad_value = xml_.hw.connector[id_connector].alog[id_smoothing].ad_calibration.Value();

      if (max_error != NULL) *max_error = 0;
      for (i=0; i<db.size() && i<ad_value.size(); i++)
      {
         idx = (int)ad_value[i] + 32768;
         if (idx >= 0 && idx < xml_.hw.connector[id_connector].alog[id_smoothing].conversion.size())
         {
            error_db = fabs(db[i] - (float)xml_.hw.connector[id_connector].alog[id_smoothing].conversion[idx] / (float)10);
            error.push_back(error_db);
            if (max_error != NULL)
            {
               if (*max_error < error_db) *max_error = error_db;
            }
         }
      }
   }
   else return ELOG(charECFGHW_Range, ECFGHW_Range);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_GetErrorLinear (vector<float> &conversion, vector<float> &linear, vector<float> &error, float *max_error, int id_smoothing, int id_connector)
{
int i, step=10;

   error.clear();
   conversion.clear();
   linear.clear();
   if (id_connector >= 0 && id_connector<xml_.hw.connector.size() && id_smoothing >= 0 && id_smoothing<xml_.hw.connector[id_connector].alog.size())
   {
      for (i=0; i<xml_.hw.connector[id_connector].alog[id_smoothing].conversion.size(); i+=step)
         conversion.push_back(xml_.hw.connector[id_connector].alog[id_smoothing].conversion[i] / (float)10);
      for (i=0; i<xml_.hw.connector[id_connector].alog[id_smoothing].conversion_linear.size(); i+=step)
         linear.push_back(xml_.hw.connector[id_connector].alog[id_smoothing].conversion_linear[i] / (float)10);
      for (i=0; i<xml_.hw.connector[id_connector].alog[id_smoothing].error_linear.size(); i+=step)
         error.push_back(xml_.hw.connector[id_connector].alog[id_smoothing].error_linear[i] / (float)10);
      if (max_error != NULL) *max_error = xml_.hw.connector[id_connector].alog[id_smoothing].error_linear_max / (float)10;
   }
   else return ELOG(charECFGHW_Range, ECFGHW_Range);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_GetErrorLinearMax (float *max_error, int id_smoothing, int id_connector)
{
   if (id_connector >= 0 && id_connector<xml_.hw.connector.size() && id_smoothing >= 0 && id_smoothing<xml_.hw.connector[id_connector].alog.size())
   {
      if (max_error != NULL) *max_error = xml_.hw.connector[id_connector].alog[id_smoothing].error_linear_max / (float)10;
   }
   else return ELOG(charECFGHW_Range, ECFGHW_Range);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_GetRangeSignal (int *min_signal, int *max_signal, int id_smoothing, int id_connector)
{
int i, data_min, data_max;
vector<float> ad_value;

   if (id_connector >= 0 && id_connector<xml_.hw.connector.size() && id_smoothing >= 0 && id_smoothing<xml_.hw.connector[id_connector].alog.size())
   {
      ad_value = xml_.hw.connector[id_connector].alog[id_smoothing].ad_calibration.Value();
      data_min = 32700;
      data_max = -32700;
      for (i=0; i<ad_value.size(); i++)
      {
         if (data_min > ad_value[i]) data_min = ad_value[i];
         if (data_max < ad_value[i]) data_max = ad_value[i];
      }
      if (min_signal != NULL) *min_signal = data_min;
      if (max_signal != NULL) *max_signal = data_max;
   }
   else return ELOG(charECFGHW_Range, ECFGHW_Range);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_CalibrationSourceData (vector<float> &db, vector<float> &ad_value, int id_smoothing, int id_connector)
{
vector<float> v_float;

   db.clear();
   ad_value.clear();
   if (id_connector >= 0 && id_connector<xml_.hw.connector.size() && id_smoothing >= 0 && id_smoothing<xml_.hw.connector[id_connector].alog.size())
   {
      v_float = xml_.hw.connector[id_connector].alog[id_smoothing].db_calibration.Value();
      if (v_float.size() > 0) db.assign (v_float.begin(), v_float.end());
      v_float = xml_.hw.connector[id_connector].alog[id_smoothing].ad_calibration.Value();
      if (v_float.size() > 0) ad_value.assign (v_float.begin(), v_float.end());
   }
   else return ELOG(charECFGHW_Range, ECFGHW_Range);
   return ECFGHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CCFG_HW::ALOG_SaveBINData (char *file)
{
unsigned short data_ushort;
//char str[255];
int i, j, result;
//int64 file_position = 0;
//int64 next_file_position = 0, next_auxiliar_line_file_position = 0, next_gate_file_position = 0;
int64 n_bytes;
//int sw_branch, sw_major, sw_minor, hw_branch, hw_major, hw_minor;
//AnsiString ansi_str;
#if defined(_MSC_VER)
gcroot<TFileStream ^> f;
#else
TFileStream *f = NULL;
#endif
TXML_HW_LogCalibration *alog;
vector<float> v_float;

	if (file == NULL) return ELOG(charECFGHW_FILE,ECFGHW_FILE);

#if defined(_MSC_VER)
   f = OpenFileStream(file, FS_Create);
   if (f.operator ->() == nullptr) return ELOG(charECFGHW_FILE,ECFGHW_FILE);
#else
   if ((f = OpenFileStream(file, FS_Create)) == NULL) return ELOG(charECFGHW_FILE,ECFGHW_FILE);
#endif

try
{
// _____________________________________________________________________________
// ----- Mascara Big-Little Endian

	data_ushort = 0x1234;
   n_bytes = sizeof(data_ushort);
   if (FS_Write(f,(char *)&data_ushort, n_bytes) != n_bytes) return ELOG(charECFGHW_FILE,ECFGHW_FILE)

// _____________________________________________________________________________
// ----- Total Connectors

	if ((result = WriteField (f, xml_.hw.connector.size())) < 0) return RLOG(result);

   for (i=0; i<xml_.hw.connector.size(); i++)
   {
      // Id. receiver
      if ((result = WriteField (f, xml_.hw.connector[i].id_log_receiver.Value())) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Total ALOG Configurations

   	if ((result = WriteField (f, xml_.hw.connector[i].alog.size())) < 0) return RLOG(result);

      for (j=0; j<xml_.hw.connector[i].alog.size(); j++)
      {
// _____________________________________________________________________________
// ----- ALOG Configuration

         if ((alog = &xml_.hw.connector[i].alog[j]) != NULL)
         {
            // Name
         	if ((result = WriteField (f, alog->name.Value())) < 0) return RLOG(result);

            // FIR Filter Enabled
         	if ((result = WriteField (f, alog->fir_enabled.Value())) < 0) return RLOG(result);

            // FIR Filter Low Frequency
         	if ((result = WriteField (f, alog->fir_low_frequency.Value())) < 0) return RLOG(result);

            // FIR Filter High Frequency
         	if ((result = WriteField (f, alog->fir_high_frequency.Value())) < 0) return RLOG(result);

            // Sampling Frequency
         	if ((result = WriteField (f, (float)(100 / alog->decimate_factor.Value()))) < 0) return RLOG(result);

            // Dynamic Range
         	if ((result = WriteField (f, alog->dynamic_range.Value())) < 0) return RLOG(result);

            // Degree
         	if ((result = WriteField (f, alog->degree.Value())) < 0) return RLOG(result);

            // dB Values Calibration
            v_float = alog->db_calibration.Value();
         	if ((result = WriteField (f, v_float)) < 0) return RLOG(result);

            // AD Values Calibration
            v_float = alog->ad_calibration.Value();
         	if ((result = WriteField (f, v_float)) < 0) return RLOG(result);

            // Coefficients
            v_float = alog->coefficients.Value();
         	if ((result = WriteField (f, v_float)) < 0) return RLOG(result);

            // Conversion Table
         	if ((result = WriteField (f, alog->conversion)) < 0) return RLOG(result);

            // Conversion Table Start
         	if ((result = WriteField (f, alog->conversion_start)) < 0) return RLOG(result);

            // Conversion Table Start
         	if ((result = WriteField (f, alog->conversion_end)) < 0) return RLOG(result);

            // Coefficients Linear
            v_float = alog->coefficients_linear.Value();
         	if ((result = WriteField (f, v_float)) < 0) return RLOG(result);

            // Conversion Table Linear
         	if ((result = WriteField (f, alog->conversion_linear)) < 0) return RLOG(result);

            // Conversion Table Start Linear
         	if ((result = WriteField (f, alog->conversion_linear_start)) < 0) return RLOG(result);

            // Conversion Table End Linear
         	if ((result = WriteField (f, alog->conversion_linear_end)) < 0) return RLOG(result);

            // Error Linear
         	if ((result = WriteField (f, alog->error_linear)) < 0) return RLOG(result);

            // Error Linear Maximum
         	if ((result = WriteField (f, alog->error_linear_max)) < 0) return RLOG(result);
         }
      }
   }
}
__finally
{
#if defined(_MSC_VER)
   if (f.operator ->() != nullptr)
   {
      FS_Flush(f);
      FS_Close(f);
      //FlushFileBuffers((HANDLE)f);
      delete f;
   }
   f = nullptr;
#else
   if (f != NULL)
   {
      FS_Flush(f);
      FS_Close(f);
      //FlushFileBuffers((HANDLE)f);
      delete f;
   }
   f = NULL;
#endif
}
   return ECFGHW_NONE;
}

















