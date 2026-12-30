// -----------------------------------------------------------------------------
/**
 @file main.cpp

 @brief Librería \c apiut.dll.<br>
 
 Este código es una demostración del uso de algunas funciones de la
 librería \c apiut.dll.
 
 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date       Changes
 ----- ---- ---------- ---------------------------------------------------------
 1.00a (rg) 10/10/2019 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#include <conio.h>
#include <vector>
#include <time.h>

using namespace std;

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

#include "stdafx.h"
#include "apiut.h"

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

vector<short> gb_bscan;
vector<short> gb_ascan;
vector<short> gb_cscan_peak;
vector<short> gb_cscan_position;
vector<short> gb_cscan_alarm;
vector<int> gb_n_samples;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int OpenSys (char *ip_address, int tcp_port, int udp_port)
{
int result;
char str[255];
int hw_version_branch, hw_version_major, hw_version_minor, sw_version_branch, sw_version_major, sw_version_minor;

	UT_InfoLibraryVersion(str, 255);
	printf("\r\nAPIUT.DLL Version %s", str);

// -----------------------------------------------------------------------------
// ABRE LA COMUNICACION CON EL EQUIPO

   printf("\r\n Opening the system... ");
   if ((result = UT_OpenSys (ip_address, tcp_port, udp_port)) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");

   if ((result = UT_GetDSC_HWVersion (&hw_version_branch, &hw_version_major, &hw_version_minor)) < 0)
      printf("\r\nERROR Getting Firmware Version");
   if ((result = UT_GetDSC_SWVersion (&sw_version_branch, &sw_version_major, &sw_version_minor)) < 0)
      printf("\r\nERROR Getting Firmware Version");

	printf("\r\n DSC HW Firmware Version: %d.%d.%d", hw_version_branch, hw_version_major, hw_version_minor);
	printf("\r\n DSC SW Firmware Version: %d.%d.%d", sw_version_branch, sw_version_major, sw_version_minor);
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int MemoryResize(void)
{
int n_ch, n_gates, n_trigger_lines, bscan_size_max, bscan_size, cscan_size, ascan_size_max, cscan_size_max, g, i;

   // Número de canales virtuales 
   n_ch = UT_GetVirtualChannelsNumber();

   // Número de puertas
   n_gates = UT_RangeHWGatesNumber();

   // Número de lineas de disparo (Número de señales A-Scan)
   n_trigger_lines = UT_GetScanLinesTrigger();

   // Calcula el tamaño más grande de la imagen del B-Scan de cada uno de los canales
   for (bscan_size_max=i=0; i<n_ch; i++)
   {
      if ((bscan_size = UT_GetBScanDataNumber(i)) > bscan_size_max)
         bscan_size_max = bscan_size;
   }

   if (bscan_size_max > 0)
   {
      // Reserva memoria para la lectura del B-Scan con el tamaño correspondiente al B-Scan más grande (de todos los canales)
      gb_bscan.resize(bscan_size_max);

      // Reserva memoria para guardar el número de muestras de cada canal
      gb_n_samples.resize(n_ch); 
      
      // Guarda el número de muestras de cada canal y calcula el núermo másximo de muestras de los canales para reservar 
      // memoria para leer el las señales A-Scan
      for (ascan_size_max=i=0; i<n_ch; i++)
      {
         gb_n_samples[i] = UT_GetAScanDataNumber(i);     
         if (gb_n_samples[i] > ascan_size_max) ascan_size_max = gb_n_samples[i];
      }

      // Reserva memoria para la lectura de la señal A-Scan con el tamaño correspondiente a la señal más grande (de todos los canales)
      gb_ascan.resize(ascan_size_max);
   }

   for (g=0; g<n_gates; g++)
   {
      for (cscan_size_max=i=0; i<n_ch; i++)
      {
         if ((cscan_size = UT_GetCScanHWGatePeakADValue_DataNumber(g, i)) > cscan_size_max)
            cscan_size_max = cscan_size;
         if ((cscan_size = UT_GetCScanHWGatePositionSample_DataNumber(g, i)) > cscan_size_max)
            cscan_size_max = cscan_size;
         if ((cscan_size = UT_GetCScanHWGateAlarm_DataNumber(g, i)) > cscan_size_max)
            cscan_size_max = cscan_size;
      }
   }
   if (cscan_size_max > 0)
   {
      // Reserva memoria para la lectura del C-Scan con el tamaño correspondiente al C-Scan más grande (de todos los canales)
      gb_cscan_peak.resize(cscan_size_max);
      gb_cscan_position.resize(cscan_size_max);
      gb_cscan_alarm.resize(cscan_size_max);     
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UTConfig(void)
{
   // ...
   // Incluir las funciones de configuración del tipo UT_SetXXX() ó 
   // la carga de un archivo de configuración con la función UT_LoadConfig()
   // ...

   UT_PrintFileConfig("CONFIG.TXT");
}
// -----------------------------------------------------------------------------
/**
trigger_source = 0 --> 'User Trigger' se dispara con la función UT_Trigger
*/
// -----------------------------------------------------------------------------
int Demo_Scan(int trigger_source, int id_encoder_trigger)
{
int i, g, n_ch, result, n_vch;
bool end_app;
char chr;
short int peak_ad_value, position_sample;
unsigned short start_sample, alarm;
float peak_percent, position_time;
vector<short int> data_ascan, data_bscan;
int n_samples=0, n_lines_trigger;
unsigned long n_data;
unsigned long index_trigger;
unsigned long index_auxiliar;
int id_vch = 0;

   n_vch = UT_GetVirtualChannelsNumber();
   for (i=0; i<n_vch; i++)
   {
      if ((result = UT_GetAScanDataNumber(i)) <= 0) 
      {
         printf("\r\n ERROR Samples Number ");
         return -1;
      }
      if (n_samples < result) n_samples = result;
   }
   if ((n_lines_trigger = UT_GetScanLinesTrigger()) <= 0) 
   {
      printf("\r\n ERROR Trigger Lines Number ");
      return -1;
   }
   data_ascan.resize(n_samples);
   data_bscan.resize(n_samples * n_lines_trigger);

// -----------------------------------------------------------------------------
// INICIA LA ADQUISICION

   switch (trigger_source)
   {
   case 0: // User Trigger
      break;
   case 1: // Encoder trigger
      printf("\r\n Starting Encoder Scan (Encoder %d)... ", id_encoder_trigger);
      if ((result = UT_StartEncoderScan(id_encoder_trigger)) < 0) 
      {
         printf("ERROR");
         return result;
      }
      printf("OK");
      break;
   case 3: // External Signal Trigger
      break;
   case 2: // HW PRF Trigger
      printf("\r\n Starting HW PRF Scan... ");
      if ((result = UT_StartPRFScan()) < 0) 
      {
         printf("ERROR");
         return result;
      }
      printf("OK");
      break;
   }


// -----------------------------------------------------------------------------
// BUCLE DE ADQUISICION

   printf("\r\n   Other key:   EXIT");
    
   end_app = false;
   while (!end_app)
	{      
      for (i=0; i<n_vch; i++)
      {      
         if ((result = UT_GetBufferAScanLastData (&data_ascan[0], (unsigned long)data_ascan.size(), &n_data, &index_trigger, &index_auxiliar, i)) < 0)
         {
            printf("\r\n Error UT_GetBufferAScanLastData()");
            end_app = true;
         }
         if (n_data > 0)
         {
            //UT_MemoryClear();
            printf("%d ", index_trigger);
         }

         if ((result = UT_GetBufferBScanData (&data_bscan[0], (unsigned long)data_bscan.size(), &n_data, i)) < 0)
         {
            printf("\r\n Error UT_GetBufferBScanData()");
            end_app = true;
         }
      }
      if (_kbhit()) end_app = true;
   } 
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int main()
{
int result, i, n_vch;

// -----------------------------------------------------------------------------
// ABRE LA COMUNICACION CON EL EQUIPO

   if ((result = UT_SetNoHardware(1)) < 0) return result;
   if ((result = OpenSys("192.168.2.10", 5001, 6008)) < 0) 
      return result;	

   try
   {
// -----------------------------------------------------------------------------
// CONFIGURA LA ADQUISICION

   if ((result = UT_LoadFileConfig("prueba.utc")) < 0)
      return result;

   n_vch = UT_GetVirtualChannelsNumber();
   for (i=0; i<n_vch; i++)
   {
      if ((result = UT_ALOG_SetEnabled(1, i)) < 0) 
         return result;	
   }

// -----------------------------------------------------------------------------
// RESERVA MEMORIA

   if ((result = MemoryResize()) < 0) return result;

// -----------------------------------------------------------------------------
// CONFIGURA LA ADQUISICION

   Demo_Scan(2, 0);
   
// -----------------------------------------------------------------------------  
// CIERRA LA COMUNICACION CON EL EQUIPO 
   }
   finally
   {
      printf("\r\nClosing System... ");
      if ((result = UT_CloseSys()) < 0) printf("ERROR");
      printf("OK");
   }
   return 0;
}

