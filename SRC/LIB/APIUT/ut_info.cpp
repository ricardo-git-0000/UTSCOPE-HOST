//---------------------------------------------------------------------------
#include "ut_info.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "hwdsc_reg.h"
#if !defined(_MSC_VER)
   #include "uscreg.h"
   #include "usc.h"
   #include "define.h"
#endif
#include "hwdsc_config.h"
#include "hwdsc.h"
#include "cfg_hw.h"
#include "log.h"
#include "ut_error_code.h"
#include "ut_reg.h"
//#include "api_math.h"
#include "c_buffer_scan_hw_ut.h"
#include "mathlib.h"
#include <string.h>

// -----------------------------------------------------------------------------
/**
 Devuelve la versión de la librería.

 @param[out] data    Puntero a la zona de memoria donde se devuelve la cadena de caracteres
                     que contiene la versión de la librería.
                     El tamaño mínimo de la memoria necesaria para devolver los datos de la versión es de 20 Bytes.

 @param[in] mem_size Tamaño de la memoria disponible en el puntero 'data'.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_InfoLibraryVersion (char *data, int mem_size)
{
   if (mem_size < _UT_VERSION_SIZE) return ELOG(charEUT_RANGE, EUT_RANGE);
   strcpy(data,_UT_VERSION_MAJOR);
   strcat(data,".");
	strcat(data,_UT_VERSION_MINOR);
   strcat(data,".");
   strcat(data,_UT_VERSION_RELEASE);
   strcat(data,".");
   strcat(data,_UT_VERSION_BUILD);
   strcat(data," ");
	strcat(data,_UT_VERSION_DATE);
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoAPIMathVersion (char *data, int mem_size)
{
#if defined(_API_MATH)   
   return A_APIMathVersion(data, mem_size);
#else
   strcpy(data,"NONE");
   return 0;
#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoMathLibraryVersion (char *data, int mem_size)
{
#if defined(_API_MATH)
   return A_MathLibraryVersion(data, mem_size);
#else
   strcpy(data,"NONE");
   return 0;
#endif
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número de canales de ultrasonido (conectores) que tiene el equipo.

 @return Número máximo de canales de ultrasonido del equipo.
*/
// -----------------------------------------------------------------------------
int UT_InfoUTChannelsNumber (void)
{
int result;

	if (gb_hw_type == HW_TYPE_ULTRASCOPE) {return 1;}
	else
   {
      if (cfg_hw != NULL)
      {
         result = cfg_hw->GetChannelsNumber();
         if (result <= 0 || result > DSCHW_UT_N_CHANNEL)
            return DSCHW_UT_N_CHANNEL;
         else return result;
      }
      else return DSCHW_UT_N_CHANNEL;
   }
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número de canales de ultrasonido (conectores) que tiene el equipo.

 @return Número máximo de canales de ultrasonido del equipo.
*/
// -----------------------------------------------------------------------------
int UT_InfoUTConnectorsNumber (void)
{
   if (cfg_hw != NULL) return cfg_hw->GetConnectorsNumber();
   else return DSCHW_UT_N_CHANNEL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoUTChannelName (char *data, int size_mem, int ch)
{
int result, i, length;
AnsiString name = "";

   if (cfg_hw != NULL)
   {
      if ((result = cfg_hw->GetChannelName(name, ch)) < 0) return RLOG(result);
#if defined(_MSC_VER)
      if ((length = (int)name.length()) > 0)
      {
         for (i=0; i<length && i<size_mem-1; i++)
            data[i] = name[i];
         data[i] = 0;
      }
#else
      if ((length = name.Length()) > 0)
      {
         for (i=0; i<length && i<size_mem-1; i++)
            data[i] = name[i+1];
         data[i] = 0;
      }
#endif
      return EUT_NONE;
   }
   else return DSCHW_UT_N_CHANNEL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoUTChannelIsEmitter (int ch)
{
int result;

   if (cfg_hw != NULL)
   {
      if ((result = cfg_hw->ChannelIsEmitter(ch)) < 0) return RLOG(result);
      return result;
   }
   else return DSCHW_UT_N_CHANNEL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoUTChannelIsReceiver (int ch)
{
int result;

   if (cfg_hw != NULL)
   {
      if ((result = cfg_hw->ChannelIsReceiver(ch)) < 0) return RLOG(result);
      return result;
   }
   else return DSCHW_UT_N_CHANNEL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoUTChannelEmitter (int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL && id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = cfg_hw->GetConnectorEmitterMultiplexerSelect(gb_virtual_channel[id_vch]->cfg_.rx)) < 0) return RLOG(result);
      return result;
   }
   else return DSCHW_UT_N_CHANNEL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoUTChannelReceiver (int id_vch)
{
int result;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (cfg_hw != NULL && id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = cfg_hw->GetConnetorReceiverMultiplexerSelect(gb_virtual_channel[id_vch]->cfg_.rx, gb_virtual_channel[id_vch]->cfg_.alog_enabled ? HWCFG_AmplifierType_LOGARITHMIC : HWCFG_AmplifierType_LINEAR)) < 0)
         return RLOG(result);
      return result;
   }
   else return DSCHW_UT_N_CHANNEL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoEncoders (vector<int> &encoder_id, vector<AnsiString> &encoder_identification)
{
int i, n_encoders;

   if (cfg_hw == NULL) return 0;
   n_encoders = cfg_hw->GetEncodersNumber();
   encoder_id.resize(n_encoders);
   encoder_identification.resize(n_encoders);
   for (i=0; i<n_encoders; i++)
   {
      encoder_id[i] = i;
      encoder_identification[i] = cfg_hw->GetEncoderConnector(i);
   }
   return n_encoders;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número máximo de encoders que tiene el equipo.

 @return Número máximo de encoders del equipo.
*/
// -----------------------------------------------------------------------------
int UT_InfoMaxEncodersNumber (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_NUM_ENCODERS;
#endif
   }
   else return DSCHW_N_ENCODERS;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoBandwidthSystem(void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_InfoLowFrequencySystem();
#endif
   }
   else return DSC_InfoBandwidthSystem();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_InfoGateLinked (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_GetInfoGateLinked();
#endif
   }
   else return 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgExternalTrigger (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_ExternalTrigger();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgEncoderTrigger (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_EncoderTrigger();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgPRFTrigger (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_PRFTrigger();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgTOFDSoftware (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_TOFDSoftware();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgTGCCurve (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_TGCCurve();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgBScan (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_BScan();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgCScan (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_CScan();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgReport (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_Report();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgEncoder (int id_encoder)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->IsEncoderEnabled(id_encoder);
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgPulseBurst (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_PulseBurst();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgEMIFilter (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_EMIFilter();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgFIRFilter (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_FIRFilter();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgAverage (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_Average();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgCompressionFactor (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_CompressionFactor();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgTriggerLevel (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_TriggerLevel();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CfgSamplingFrequency (void)
{
int result = 1;

	if (cfg_hw != NULL) result = cfg_hw->GetSW_SamplingFrequency();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_BufferPrint(FILE *f)
{
unsigned long total_size_mem = 0, size_mem = 0;

   if (!LOG_GetEnabledFile()) f = NULL;
   if (f != NULL)
   {
      fprintf (f, "\nAPIUT Library v%s.%s.%s.%s (%s) - Buffer Data Information", _UT_VERSION_MAJOR, _UT_VERSION_MINOR, _UT_VERSION_RELEASE, _UT_VERSION_BUILD, _UT_VERSION_DATE);
      fprintf (f, "\n________________________________________________________________________");
      fprintf (f, "\n______ APIUT Library Memory Size _______________________________________");
      fprintf (f, "\n========================================================================");
      fprintf (f, "\n\n------ HW Acquisition Buffer -------------------------------------------");
   }

   if (gb_buffer_hw != NULL) size_mem += gb_buffer_hw->Print(f);

   if (f != NULL)
   {
      fprintf (f, "\n........................................................................");
      if (size_mem > 1000000)
         fprintf (f, "\nTotal Memory Size (HW Acquisition Buffer): %.2f MBytes\n", (float)size_mem/1000000.);
      else if (size_mem > 1000)
         fprintf (f, "\nTotal Memory Size (HW Acquisition Buffer): %.2f KBytes\n", (float)size_mem/1000.);
      else
         fprintf (f, "\nTotal Memory Size (HW Acquisition Buffer): %lu Bytes\n", size_mem);
   }
   total_size_mem += size_mem;
   size_mem = 0;

   if (f != NULL) fprintf (f, "\n------ HW Channel Data -------------------------------------------------");

   size_mem = BufHWUT_Print(f);

   if (f != NULL)
   {
      fprintf (f, "\n........................................................................");
      if (size_mem > 1000000)
         fprintf (f, "\nTotal Memory Size (Channel Data): %.2f MBytes\n", (float)size_mem/1000000.);
      else if (size_mem > 1000)
         fprintf (f, "\nTotal Memory Size (Channel Data): %.2f KBytes\n", (float)size_mem/1000.);
      else
         fprintf (f, "\nTotal Memory Size (Channel Data): %lu Bytes\n", size_mem);
   }
   total_size_mem += size_mem;
   size_mem = 0;

   if (f != NULL)
   {
       fprintf(f, "\n------ DSP Channel Data ------------------------------------------------");
      fprintf (f, "\n........................................................................");
      if (size_mem > 1000000)
         fprintf (f, "\nTotal Memory Size (DSP Channel Data): %.2f MBytes\n", (float)size_mem/1000000.);
      else if (size_mem > 1000)
         fprintf (f, "\nTotal Memory Size (DSP Channel Data): %.2f KBytes\n", (float)size_mem/1000.);
      else
         fprintf (f, "\nTotal Memory Size (DSP Channel Data): %lu Bytes\n", size_mem);
   }
   total_size_mem += size_mem;

   if (f != NULL)
   {
      fprintf (f, "\n====== APIUT Library Total Memory Size =================================");
      if (total_size_mem > 1000000)
         fprintf (f, "\nTotal Memory Size: %.2f MBytes\n", (float)total_size_mem/1000000.);
      else if (total_size_mem > 1000)
         fprintf (f, "\nTotal Memory Size: %.2f KBytes\n", (float)total_size_mem/1000.);
      else
         fprintf (f, "\nTotal Memory Size: %lu Bytes\n", total_size_mem);
   }
   return total_size_mem;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_BufferPrint(void)
{
FILE *f = NULL;
time_t t;
unsigned long size_mem = 0;
AnsiString file_name;
char file_path[255];

   if (LOG_GetEnabledFile())
   {
       if (gb_log_file_path == "")
       {
           GetCurrentDirectory(255, file_path);
           gb_log_file_path = AnsiString(file_path) + "\\";
       }

       file_name = gb_log_file_path + "mem_buffer.txt";
      if ((f = fopen (file_name.c_str(),"wt")) != NULL)
      {
         time(&t);
         fprintf (f, "\nDate: %s", ctime(&t));
      }
   }
   size_mem = UT_BufferPrint(f);
   if (f != NULL) fclose(f);
   return size_mem;
}






