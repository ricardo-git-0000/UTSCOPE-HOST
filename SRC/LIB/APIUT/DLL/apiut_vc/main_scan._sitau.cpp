// -----------------------------------------------------------------------------
/**
 @file main.cpp

 @brief Librería \c stlib.dll.<br>
 
 Este código es una demostración del uso de algunas funciones de la
 librería \c stlib.dll.
 
 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date       Changes
 ----- ---- ---------- ---------------------------------------------------------
 1.00a (rg) 17/09/2017 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#include <conio.h>
#include <vector>

using namespace std;

typedef struct T_ChannelData
{
   int n_samples;
   vector<short int> raw;
   vector<double> fsh_double;
   vector<char> fsh_int8;
   vector<char> db_int8;

   vector<double> samples_position_time_double;
   vector<float> samples_position_time_float;
   vector<double> samples_position_distance_double;
   vector<float> samples_position_distance_float;
} T_ChannelData;

typedef struct T_VirtualChannel
{
   vector<T_ChannelData> data;
   int n_ascan;
   //vector<int> n_samples;
} T_VirtualChannel;

int gb_n_vch;                            // Número de canales virtuales
vector<T_VirtualChannel> gb_vch;
//vector<unsigned long> gb_n_samples;      // Número de muestras de cada canal virtual
//vector<unsigned long> gb_n_ascan;        // Número de señales AScan de cada canal virtual
//vector<unsigned long> gb_image_size;     // Tamaño (en muestras) de la imagen de cada canal virtual
//vector<unsigned long> gb_scan_data_size; // Número de datos para cada línea del barrido (cubo de datos) de cada canal virtual
unsigned long gb_n_trigger_lines;        // Número de líneas de barrido

//vector<vector<short int> > gb_image;     // Imagen BScan (valor del conversor) de cada canal virtual (en formato int16)
//vector<vector<double> > gb_image_fsh;    // Imagen BScan (%) de cada canal virtual (en formato double)
//vector<vector<char> > gb_image_fsh_int8; // Imagen BScan (%) de cada canal virtual (en formato byte)
//
//vector<vector<short int> > gb_scan_data;     // Cubo de datos de cada canal virtual (en formato int16)
//vector<vector<double> > gb_scan_data_fsh;    // Cubo de datos de cada canal virtual (en formato double)
//vector<vector<char> > gb_scan_data_fsh_int8; // Cubo de datos de cada canal virtual (en formato byte)
//vector<vector<char> > gb_scan_data_db_int8;  // Cubo de datos de cada canal virtual (en formato byte)

//vector<vector<unsigned char> > gb_available_images; // Número de imagenes disponibles
//
//vector<vector<double> > gb_ascan_samples_position_time_double;
//vector<vector<float> > gb_ascan_samples_position_time_float;
//vector<vector<double> > gb_ascan_samples_position_distance_double; // Posición (mm) de cada una de las muestras de las señales AScan que forman la imagen BScan, de cada canal virtual
//vector<vector<float> > gb_ascan_samples_position_distance_float;

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
// ======================================================================
#include "stdafx.h"
#include "stfplib.h"
//#include "D:/DATOS/WORK/SITAU_GEthernet/HOST/trunk/SRC/LIB/FP/HW/UCI/fp_protocol_uci.h"
//#include "D:/DATOS/WORK/SITAU_GEthernet/HOST/trunk/SRC/LIB/HW/IO/GEthernet/protocol_uci.h"

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int OpenSys (char* path, char *ip_address, int tcp_port_cfg, int tcp_port_acq)
{
int result;
char str[255];
char firmware_ethernet[255], firmware_boot[255], firmware_uci_hw[255], firmware_uci_sw[255], firmware_base[255], firmware_module[255];

   ST_SetTemporaryFilesPath(path);
	ST_InfoLibraryVersion(str);
	printf("\r\nSTFPLIB.DLL Version %s", str);

// -----------------------------------------------------------------------------
// ABRE LA COMUNICACION CON EL EQUIPO

   printf("\r\n Opening the system... ");
   if ((result = ST_OpenSys ( path, ip_address, tcp_port_cfg, tcp_port_acq)) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");
   //ST_EnabledLogFile(1);

   if ((result = ST_InfoFirmwareVersion ( firmware_boot,
                                          firmware_ethernet,
                                          firmware_uci_sw,
                                          firmware_uci_hw,
                                          firmware_base,
                                          firmware_module)) < 0)
      printf("\r\nERROR Getting Firmware Version");
   ST_InfoLibraryVersion(str);
	printf("\r\n SITAU Boot Firmware Version:     %s", firmware_boot);
	printf("\r\n SITAU Ethernet Firmware Version: %s", firmware_ethernet);
	printf("\r\n SITAU UCI SW Firmware Version:   %s", firmware_uci_sw);
	printf("\r\n SITAU UCI HW Firmware Version:   %s", firmware_uci_hw);
	printf("\r\n SITAU BASE Firmware Version:     %s", firmware_base);
	printf("\r\n SITAU MODULE Firmware Version:   %s", firmware_module);
   return 0;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MemoryResize(void)
{
int i, id_vch, result;
char msg_error[255];

   // Lee el número de líneas del barrido.
	gb_n_trigger_lines = ST_GetScanLinesTrigger();

   // Lee el número de canales virtuales.
	gb_n_vch = ST_GetVirtualChannelsNumber();
   if (gb_vch.size() != gb_n_vch) gb_vch.resize(gb_n_vch);

   printf("\r\n --> NUMERO DE CANALES VIRTUALES:      %d", gb_n_vch);
   printf("\r\n --> NUMERO DE LINEAS DE BARRIDO:      %d", gb_n_trigger_lines);

   for (id_vch=0; id_vch<gb_n_vch; id_vch++)
   {
      // Lee el número de señales A-Scan de la imagen B-Scan.
	   gb_vch[id_vch].n_ascan = ST_GetAScanNumber();

	   // Lee el número de muestras de cada señal A-Scan.
      if (gb_vch[id_vch].data.size() != gb_vch[id_vch].n_ascan) 
         gb_vch[id_vch].data.resize(gb_vch[id_vch].n_ascan);
      for (i=0; i<gb_vch[id_vch].n_ascan; i++)
      {
	      if ((result = ST_GetAScanDataNumber(i)) < 0)
         {
            if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetAScanDataNumber() - %s", msg_error);
            else printf("\r\n Error Code (%d) - ST_GetAScanDataNumber() ", result);
            return result;
         }
         gb_vch[id_vch].data[i].n_samples = result;
         gb_vch[id_vch].data[i].raw.resize(gb_vch[id_vch].data[i].n_samples);
         gb_vch[id_vch].data[i].fsh_double.resize(gb_vch[id_vch].data[i].n_samples);
         gb_vch[id_vch].data[i].fsh_int8.resize(gb_vch[id_vch].data[i].n_samples);
         gb_vch[id_vch].data[i].db_int8.resize(gb_vch[id_vch].data[i].n_samples);

         gb_vch[id_vch].data[i].samples_position_time_double.resize(gb_vch[id_vch].data[i].n_samples);
         gb_vch[id_vch].data[i].samples_position_time_float.resize(gb_vch[id_vch].data[i].n_samples);
         gb_vch[id_vch].data[i].samples_position_distance_double.resize(gb_vch[id_vch].data[i].n_samples);
         gb_vch[id_vch].data[i].samples_position_distance_float.resize(gb_vch[id_vch].data[i].n_samples);
      }

      printf("\r\n _____________________________________________");
      printf("\r\n --> Virtual Channel %d", id_vch);
      //printf("\r\n --> Start Acquisition Distance:       %.2f mm", ST_GetAcqStartDistance(id_vch));
      //printf("\r\n --> End Acquisition Distance:         %.2f mm", ST_GetAcqEndDistance(id_vch));
      //printf("\r\n --> Start Acquisition Time:           %.2f us", ST_GetAcqStartTime(id_vch));
      //printf("\r\n --> End Acquisition Time:             %.2f us", ST_GetAcqEndTime(id_vch));
      printf("\r\n --> NUMERO DE ASCAN:                  %d", gb_vch[id_vch].n_ascan);
	   printf("\r\n --> NUMERO DE MUESTRAS POR ASCAN:     ");
      for (i=0; i<gb_vch[id_vch].n_ascan; i++)
      {
         if (i == 16 || i == 32 || i == 48 || i == 64 || i == 80 || i == 96 || i == 112) 
            printf("\r\n                                    ");
	      printf(" Ch_%03d", i, gb_vch[id_vch].data[i].n_samples);
      }
	   //printf("\r\n --> TAMAÑO DE LA IMAGEN PHASED ARRAY: %d", gb_image_size[id_vch]);
	   //printf("\r\n --> TAMAÑO DEL BARRIDO (DATOS):       %d", gb_scan_data_size[id_vch]);

   // -----------------------------------------------------------------------------
   // RESERVA DE MEMORIA PARA LEER LOS DATOS

	   // Reserva memoria para almacenar los valores que indican si se ha adquirido 
      // imagen ó no en cada una d ela líneas del barrido.
      //gb_available_images[id_vch].resize(gb_n_trigger_lines);
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int Acquire (int id_vch)
{
int i, result;
char msg_error[255];

   if (gb_vch.size() == 0) return -1;
   if (id_vch < 0) id_vch = ST_GetSelectedVirtualChannel();
   else if (id_vch >= gb_vch.size())
   {
      printf("\r\n Error Channel Number Id.");
      return -1;
   }

   // -----------------------------------------------------------------------------
   // LECTURA DE LA ULTIMA ADQUISICION
   for (i=0; i<gb_vch[id_vch].data.size(); i++)
   {
      if (gb_vch[id_vch].data[i].raw.size() > 0)
      {
         if ((result = ST_GetBufferLastAScan (i, &gb_vch[id_vch].data[i].raw[0], gb_vch[id_vch].data[i].raw.size())) < 0)
         {
            if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetBufferLastAScan() - %s", msg_error);
            else printf("\r\n Error Code (%d) - ST_GetBufferLastAScan() ", result);
         }
      }

      if (gb_vch[id_vch].data[i].fsh_double.size() > 0)
      {
         if ((result = ST_GetBufferLastAScan_FSH_double (i, &gb_vch[id_vch].data[i].fsh_double[0], gb_vch[id_vch].data[i].fsh_double.size())) < 0)
         {
            if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetBufferLastAScan_FSH_double() - %s", msg_error);
            else printf("\r\n Error Code (%d) - ST_GetBufferLastAScan_FSH_double() ", result);
         }
      }

      if (gb_vch[id_vch].data[i].fsh_int8.size() > 0)
      {
         if ((result = ST_GetBufferLastAScan_FSH_int8 (i, &gb_vch[id_vch].data[i].fsh_int8[0], gb_vch[id_vch].data[i].fsh_int8.size())) < 0)
         {
            if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetBufferLastImage_FSH_int8() - %s", msg_error);
            else printf("\r\n Error Code (%d) - ST_GetBufferLastImage_FSH_int8() ", result);
         }
      }

      if (gb_vch[id_vch].data[i].db_int8.size() > 0)
      {
         if ((result = ST_GetBufferLastAScan_dB_int8 (i, &gb_vch[id_vch].data[i].db_int8[0], gb_vch[id_vch].data[i].db_int8.size())) < 0)
         {
            if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetBufferLastImage_dB_int8() - %s", msg_error);
            else printf("\r\n Error Code (%d) - ST_GetBufferLastImage_dB_int8() ", result);
         }
      }

      // -----------------------------------------------------------------------------
      // LECTURA DE LOS DATOS ADQUIRIDOS DURANTE EL BARRIDO

      //if ((result = ST_GetBufferTriggerLine (i, &gb_scan_data[id_vch][0], gb_scan_data[id_vch].size())) < 0)
      //{
      //   if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetBufferTriggerLine() - %s", msg_error);
      //   else printf("\r\n Error Code (%d) - ST_GetBufferTriggerLine() ", result);
      //}
      //else printf("\r\n\r\n return - ST_GetBufferTriggerLine():                                      %d            ", result);

      //if ((result = ST_GetBufferTriggerLine_FSH (i, &gb_scan_data_fsh[id_vch][0], gb_scan_data_fsh[id_vch].size())) < 0)
      //{
      //   if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetBufferTriggerLine_FSH() - %s", msg_error);
      //   else printf("\r\n Error Code (%d) - ST_GetBufferTriggerLine_FSH() ", result);
      //}
      //else printf("\r\n return - ST_GetBufferTriggerLine_FSH():                                  %d            ", result);
      //
      //if ((result = ST_GetBufferTriggerLine_FSH_int8 (i, &gb_scan_data_fsh_int8[id_vch][0], gb_scan_data_fsh_int8[id_vch].size())) < 0)
      //{
      //   if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetBufferTriggerLine_FSH_int8() - %s", msg_error);
      //   else printf("\r\n Error Code (%d) - ST_GetBufferTriggerLine_FSH_int8() ", result);
      //}
      //else printf("\r\n return - ST_GetBufferTriggerLine_FSH_int8():                             %d            ", result);

      //if ((result = ST_GetBufferTriggerLine_dB_int8 (i, &gb_scan_data_db_int8[id_vch][0], gb_scan_data_db_int8[id_vch].size())) < 0)
      //{
      //   if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetBufferTriggerLine_dB_int8() - %s", msg_error);
      //   else printf("\r\n Error Code (%d) - ST_GetBufferTriggerLine_dB_int8() ", result);
      //}
      //else printf("\r\n return - ST_GetBufferTriggerLine_dB_int8():                              %d            ", result);
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int main()
{
int i, j, img_view = 0;
int result;
bool fin;
int trigger_source, start_trigger_line, end_trigger_line;
unsigned long prf_time;
int id_encoder_1, id_encoder_2, id_virtual_channel, id_vch, encoder_calibration;
float scan_length, scan_resolution;
char chr, file_config[255];
char msg_error[255];
//T_CMD_TerminalLog data;

// -----------------------------------------------------------------------------
// ABRE LA COMUNICACION CON EL EQUIPO

   ST_EnabledLogFile(1);
   if ((result = ST_SetNoHardware(0)) < 0) return result;
   ST_EnabledLoadUCIFirmware(1);
   if ((result = ST_SITAUHardwareEnabled(1)) < 0) return result;

   if ((result = OpenSys(  "D:\\DATOS\\WORK\\SITAU_GEthernet\\HOST\\trunk\\SRC\\LIB\\DLL\\VS\\stfplib_vc\\BIN\\", 
                           "192.168.2.10", 
                           6002,
                           6008)) < 0) 
      return result;	

   //strcpy(file_config, "C:\\ScanViewFase2\\ficheroCrudo.ACQ");
   //printf("\r\n Loading Acquisition Data'%s'... ", file_config);
   //if ((result = ST_LoadAcquisition(file_config)) < 0)
   //{
   //   printf("ERROR");
   //   return result;
   //}
   //printf("OK");

   //start_trigger_line = 2000;
   //end_trigger_line = 2000;
   //strcpy(file_config, "C:\\ScanViewFase2\\ficheroCrudo_red.ACQ");
   //printf("\r\n saving acquisition data [%d(%d)] '%s'... ", start_trigger_line, end_trigger_line, file_config);
   //if ((result = ST_SaveAcquisitionPart(file_config, start_trigger_line, end_trigger_line)) < 0)
   //{
   //   printf("ERROR");
   //   return result;
   //}
   //return 0;

// -----------------------------------------------------------------------------
// CARGA LA CONFIGURACION

   ////strcpy(file_config, "C:\\ScanViewFase2\\0607_13_OMEGA3.PAC");
   ////strcpy(file_config, "C:\\ScanViewFase2\\ficheroCrudo.PAC");
   //strcpy(file_config, "C:\\ScanViewFase2\\PAT_2_D5412115600601_F.PAC");
   ////strcpy(file_config, "C:\\ScanViewFase2\\0307_4.PAC");
   ////strcpy(file_config, "D:\\DATOS\\WORK\\SITAU_GEthernet\\HOST\\trunk\\SCANVIEW_PCI.PAC");
   //printf("\r\n Loading File Config '%s'... ", file_config);
   //if ((result = ST_LoadFileConfig(file_config)) < 0)
   //{
   //   printf("ERROR");
   //   return result;
   //}
   //printf("OK");

   //ST_PrintFileConfig("config_1.txt");
   //
   //printf("\r\n Loading File Config '%s'... ", file_config);
   //if ((result = ST_LoadFileConfig(file_config)) < 0)
   //{
   //   printf("ERROR");
   //   return result;
   //}
   //printf("OK");

   //ST_PrintFileConfig("config_2.txt");

   //ST_SetLostLinesRecoveryEnable(1); // Habilita el "efecto pons"

// -----------------------------------------------------------------------------
// CONFIGURA EL BARRIDO
   trigger_source       = 0;     // 0: User Trigger
                                 // 1: Encoder trigger
                                 // 2: SW PRF Trigger
                                 // 3: External Signal Trigger
                                 // 4: HW PRF Trigger
   prf_time             = 1000;    // ms
   id_encoder_1         = 2;
   id_encoder_2         = 3;
   encoder_calibration  = 9;     // steps/mm
   scan_length          = 3707;  // mm
   scan_resolution      = 1;     // mm

   printf("\r\n Selecting Encoder Trigger (Encoder %d)... ", id_encoder_1);
   if ((result = ST_SetEncoderTrigger (id_encoder_1)) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");

   printf("\r\n Setting encoder calibration (Encoder %d - %d steps/mm)... ", id_encoder_1, encoder_calibration);
   if ((result = ST_SetEncoderCalibration (encoder_calibration, id_encoder_1)) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");
   printf("\r\n Setting encoder calibration (Encoder %d - %d steps/mm)... ", id_encoder_2, encoder_calibration);
   if ((result = ST_SetEncoderCalibration (encoder_calibration, id_encoder_2)) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");
   printf("\r\n Setting encoder sign (Encoder %d)... ", id_encoder_2);
   if ((result = ST_SetEncoderSign (id_encoder_2)) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");
   printf("\r\n Encoder %d sign: %d", id_encoder_1, ST_GetEncoderSign(id_encoder_1));
   printf("\r\n Encoder %d sign: %d", id_encoder_2, ST_GetEncoderSign(id_encoder_2));

   printf("\r\n Setting Scan length (%.2f mm)... ", scan_length);
   if ((result = ST_SetScanLengthTrigger (scan_length)) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");

   printf("\r\n Setting Scan Resolution (%.2f mm)... ", scan_resolution);
   if ((result = ST_SetScanResolutionTrigger (scan_resolution)) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");

// -----------------------------------------------------------------------------
// RESERVA MEMORIA

   ST_SetDataEnabled_TriggerLine_FSH_double(1);
   ST_SetDataEnabled_TriggerLine_FSH_int8(1);
   ST_SetDataEnabled_TriggerLine_dB_int8(1);

   if ((result = MemoryResize()) < 0) return result;
   
// -----------------------------------------------------------------------------
// INICIA LA ADQUISICION

   ST_ConfigTerminalLog(true, true, false, false, false, false, false);

   switch (trigger_source)
   {
   case 0: // User Trigger
      break;
   case 1: // Encoder trigger
      printf("\r\n Starting Encoder Scan (Encoder %d)... ", id_encoder_1);
      if ((result = ST_StartEncoderScan (id_encoder_1)) < 0) 
      {
         printf("ERROR");
         return result;
      }
      printf("OK");
      break;
   case 3: // External Signal Trigger
      break;
   case 4: // HW PRF Trigger
      printf("\r\n Starting HW PRF Scan (PRF Time %d ms)... ", prf_time);
      if ((result = ST_StartPRFScan (prf_time)) < 0) 
      {
         printf("ERROR");
         return result;
      }
      printf("OK");
      break;
   }

// -----------------------------------------------------------------------------
// SELECCIONA EL CANAL VIRTUAL Y LA PUERTA HARDWARE PARA LEER LOS DATOS
   id_virtual_channel = 0;
   id_vch = 0;

   printf("\r\n Selecting Virtual Channel (%d)... ", id_virtual_channel);
   if ((result = ST_SetSelectedVirtualChannel(id_virtual_channel)) < 0)
   {
      printf("ERROR");
      return result;
   }
   printf("OK");

// -----------------------------------------------------------------------------
// BUCLE DE ADQUISICION

   printf("\r\n 1. ADQUIRIENDO... (PULSE UNA TECLA PARA FINALIZAR)");
	
   fin = false;
   while (!fin)
	{
      if (trigger_source == 0)
      {
         if ((result = ST_Trigger()) < 0) 
         {
            if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_Trigger() - %s", msg_error);
            else printf("\r\n Error Code (%d) - ST_Trigger() ", result);
            return result;
         }

         for (i=0; i<gb_vch.size(); i++)
         {
            for (j=0; j<gb_vch[i].data.size(); j++)
            {
               if (gb_vch[i].data[j].raw.size() > 0)
               {
                  if ((result = ST_GetTriggerAScan (j, &gb_vch[i].data[i].raw[0], gb_vch[i].data[j].raw.size())) < 0)
                  {
                     if (ST_GetError (result, msg_error) == 1) printf("\r\n ST_GetTriggerAScan() - %s", msg_error);
                     else printf("\r\n Error Code (%d) - ST_GetTriggerAScan() ", result);
                  }
               }
            }
         }
      }

      for (i=0; i<gb_n_vch; i++)
      {
         if ((result = Acquire(i)) < 0) fin = true;
         printf("\r\n\r\n Pending Trigger Acquisitions: Pending: %d - Acquired: %d               ", ST_GetPendingTriggerAcquisitions(), ST_GetAcquiredTriggerAcquisitions());
      }

      //if (result == 0) fin = true;
      if (_kbhit())
      {
         chr = getch();
         if (chr == 'c' || chr == 'C')
         {
            if ((result = ST_ChangeEncoderTriggerSource (id_encoder_2)) < 0)
               printf("\r\n Error Code (%d) - ST_ChangeEncoderTriggerSource(%d) ", result, id_encoder_2);
         }
         else fin = true;
      }
   }

   printf("\r\n Stoping... ");
   if ((result = ST_Stop()) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");

  
// -----------------------------------------------------------------------------  
   printf("\r\n Closing System... ");
   if ((result = ST_CloseSys()) < 0) 
      return result;
   printf("OK");
   return 0;
}

