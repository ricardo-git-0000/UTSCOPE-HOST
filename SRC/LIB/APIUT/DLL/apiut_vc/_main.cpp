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
Reserva la memoria necesaria para la adquisición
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
int result, g, i;

printf("\r\n\r\nUT CONFIG.-");

   for (i=0; i<UT_GetVirtualChannelsNumber(); i++)
   {
      for (g=0; g<UT_RangeHWGatesNumber(); g++)
      {
         if ((result = UT_SetHWGateEnable(g, 1, i)) < 0)
            printf("\r\n Error Code (%d) - UT_SetHWGateEnabled() ", result);
      }
   }

   //if ((result = UT_SetSignalTest(1)) < 0)
   //   printf("\r\n Error Code (%d) - UT_SetSignalTest() ", result);

   //if ((result = UT_SetHWRFFilterEnable(1, 0)) < 0)
   //   printf("\r\n Error Code (%d) - UT_SetHWRFFilterEnable() ", result);
   
   //if ((result = UT_SetHWRFFilter(10, 20, 0)) < 0)
   //   printf("\r\n Error Code (%d) - UT_SetHWRFFilter() ", result);

//   if ((result = UT_SetPulser(1, 100)) < 0)
//   {
//      if (UT_GetError (result, msg_error) == 1) printf("\r\n UT_SetPulser() - %s", msg_error);
//      else printf("\r\n Error Code (%d) - UT_SetPulser() ", result);
//   }
//   if ((result = UT_SetPulserEnable(1)) < 0)
//   {
//      if (UT_GetError (result, msg_error) == 1) printf("\r\n UT_SetPulserEnable() - %s", msg_error);
//      else printf("\r\n Error Code (%d) - UT_SetPulserEnable() ", result);
//   }
//   printf("\r\n Pulser Config:        %.0f ns, %d pulses", UT_GetPulseWidth(), UT_GetPulsesNumber());
//   if (UT_GetPulserEnable() == 1) printf(" - ENABLED");
//   else printf(" - DISABLED");
//
//   if ((result = UT_SetGain(25)) < 0)
//   {
//      if (UT_GetError (result, msg_error) == 1) printf("\r\n UT_SetGain() - %s", msg_error);
//      else printf("\r\n Error Code (%d) - UT_SetGain() ", result);
//   }
//   printf("\r\n Gain:                 %.2f dB", UT_GetGain());
//
//   if ((result = UT_SetSignalTest(0)) < 0)
//   {
//      if (UT_GetError (result, msg_error) == 1) printf("\r\n UT_SetSignalTest() - %s", msg_error);
//      else printf("\r\n Error Code (%d) - UT_SetSignalTest() ", result);
//   }
//   if (UT_GetSignalTest() == 1) printf("\r\n Signal Test:          ENABLED");
//   else printf("\r\n Signal Test:          DISABLED");
//
//   if ((result = UT_SetSamplingFrequency(0)) < 0)
//   {
//      if (UT_GetError (result, msg_error) == 1) printf("\r\n UT_SetSamplingFrequency() - %s", msg_error);
//      else printf("\r\n Error Code (%d) - UT_SetSamplingFrequency() ", result);
//   }
//   printf("\r\n Sampling Frequency:   %.2f MHz", UT_GetSamplingFrequency());
//
//   if ((result = UT_SetMaterialVelocity(1500)) < 0)
//   {
//      if (UT_GetError (result, msg_error) == 1) printf("\r\n UT_SetMaterialVelocity() - %s", msg_error);
//      else printf("\r\n Error Code (%d) - UT_SetMaterialVelocity() ", result);
//   }
//   printf("\r\n Material Velocity:    %.0f m/s", UT_GetMaterialVelocity());
//
//   if ((result = UT_SetAcqDistance(10)) < 0)
//   {
//      if (UT_GetError (result, msg_error) == 1) printf("\r\n UT_SetAcqDistance() - %s", msg_error);
//      else printf("\r\n Error Code (%d) - UT_SetAcqDistance() ", result);
//   }
//   printf("\r\n Acquisition Distance: %.2f mm", UT_GetAcqDistance());
//   printf("\r\n Acquisition Time:     %.2f us", UT_GetAcqTime());
//   printf("\r\n Acquisition Samples:  %d samples", UT_GetAScanDataNumber());
//
//   if ((result = UT_SetPAConfig(32, 0.3, 5)) < 0)
//   {
//      if (UT_GetError (result, msg_error) == 1) printf("\r\n UT_SetAcqDistance() - %s", msg_error);
//      else printf("\r\n Error Code (%d) - UT_SetAcqDistance() ", result);
//   }
//   printf("\r\n Acquisition Distance: %.2f mm", UT_GetAcqDistance());
//   printf("\r\n Acquisition Time:     %.2f us", UT_GetAcqTime());
//   printf("\r\n Acquisition Samples:  %d samples", UT_GetAScanDataNumber());

   UT_PrintFileConfig("CONFIG.TXT");
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int Demo_PRFTrigger(void)
{
int i, g, acq_counter, n_ch, last_acq_counter, result;
bool end_app, end_acquisition;
char chr, msg_error[255];
unsigned long n_data, index_trigger, index_auxiliar;
unsigned long prf_time = 5;

// -----------------------------------------------------------------------------
// BUCLE DE ADQUISICION

   printf("\r\n\r\n   'p'/'P' Key: PRF TRIGGER ACQUIRE");
   printf("\r\n   Other key:   EXIT");
    
   end_app = false;
   while (!end_app)
	{
      if (_kbhit()) 
      {
         chr = _getch();
         if (chr == 'P' || chr == 'p')
         {
            // Inicia la adquisicón por prf
            printf("\r\n\r\n   STARTING PRF TRIGGER...");
            //if ((result = UT_StartPRFScan()) < 0)
            if ((result = UT_StartEncoderScan(0)) < 0)
            {
               if (UT_GetError (result, msg_error) == 1) printf("\r\n UT_StartPRFScan() - %s", msg_error);
               else printf("\r\n Error Code (%d) - UT_StartPRFScan() ", result);
               end_app = true;
            }
            else printf("OK");

            printf("\r\n\r\n   's'/'S' Key: STOP TRIGGER ACQUIRE");
            printf("\r\n   Other key:   EXIT");

            end_acquisition = false;
            last_acq_counter = 0;
            acq_counter = 0;
            while (!end_acquisition && !end_app)
            {
               if (_kbhit()) 
               {
                  chr = _getch();
                  if (chr == 's' || chr == 'S') 
                  {
                     // Detiene el proceso de adquisición.
                     UT_Stop();
                     end_acquisition = true;

                     printf("\r\n\r\n   'p'/'P' Key: PRF TRIGGER ACQUIRE");
                     printf("\r\n   Other key:   EXIT");
                  }
                  else end_app = true;
               }
               else if ((result = UT_Acquiring()) != 1)
               {
                  // Detiene el proceso de adquisición.
                  end_acquisition = true;

                  if (result < 0) printf("\r\n\r\n   ACQUIRE ERROR");
                  else printf("\r\n\r\n   ACQUIRE END");

                  printf("\r\n\r\n   'p'/'P' Key: PRF TRIGGER ACQUIRE");
                  printf("\r\n   Other key:   EXIT");
               }
               else
               {
                  // Lectura de datos
                  n_ch = UT_GetVirtualChannelsNumber();
                  for (i=0; i<n_ch; i++)
                  {
                     // Lee los datos de la señal A-Scan del canal 'i' (vector de tamaño 'UT_GetAScanDatNumber()')
                     if (  gb_ascan.size() > 0 &&
                           (result = UT_GetBufferAScanLastData(&gb_ascan[0], (int)gb_ascan.size(), &n_data, &index_trigger, &index_auxiliar, i)) < 0)
                        printf("\r\n Error Code (%d) - UT_GetBufferAScanLastData() ", result);

                     // Lee los datos de la imagen B-Scan canal 'i' (vector de tamaño 'UT_GetBScanDatNumber()')
                     if (  gb_bscan.size() > 0 &&
                           (result = UT_GetBufferBScanData(&gb_bscan[0], (int)gb_bscan.size(), &n_data, index_auxiliar, i)) < 0)
                        printf("\r\n Error Code (%d) - UT_GetBufferBScanData() ", result);

                     // Lee los datos de las puertas del canal 'i'
                     for (g=0; g<UT_RangeHWGatesNumber(); g++)
                     {
                        if (  gb_cscan_peak.size() > 0 &&
                              (result = UT_GetBufferCScanHWGate_PeakADValue(&gb_cscan_peak[0], (int)gb_cscan_peak.size(), &n_data, g, i)) < 0)
                           printf("\r\n Error Code (%d) - UT_GetBufferCScanHWGate_PeakADValue() ", result);

                        if (  gb_cscan_position.size() > 0 &&
                              (result = UT_GetBufferCScanHWGate_PositionSample(&gb_cscan_position[0], (int)gb_cscan_peak.size(), &n_data, g, i)) < 0)
                           printf("\r\n Error Code (%d) - UT_GetBufferCScanHWGate_PositionSample() ", result);

                        if (  gb_cscan_position.size() > 0 &&
                              (result = UT_GetBufferCScanHWGate_Alarm(&gb_cscan_position[0], (int)gb_cscan_alarm.size(), &n_data, g, i)) < 0)
                           printf("\r\n Error Code (%d) - UT_GetBufferCScanHWGate_Alarm() ", result);
                     }
                  }
               }
            }
         }
         else end_app = true;
      }
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int Demo_SWTrigger(void)
{
int i, g, n_ch, result;
bool end_app;
char chr;
short int peak_ad_value, position_sample;
unsigned short start_sample, alarm;
float peak_percent, position_time;

// -----------------------------------------------------------------------------
// BUCLE DE ADQUISICION

   printf("\r\n\r\n   'a'/'A' Key: ACQUIRE");
   printf("\r\n   Other key:   EXIT");
    
   end_app = false;
   while (!end_app)
	{
      if (_kbhit()) 
      {
         chr = _getch();
         if (chr == 'a' || chr == 'A')
         {
            // Realiza el disparo y la adquisición UT
            printf("\r\n   SOFTWARE TRIGGERING...");
            if ((result = UT_Trigger()) < 0) 
            {
               printf("\r\n Error Code (%d) - UT_Trigger() ", result);
               end_app = true;
            }
            printf("OK");

            // Lectura de datos
            n_ch = UT_GetVirtualChannelsNumber();
            for (i=0; i<n_ch; i++)
            {
               // Lee los datos de la señal A-Scan del canal 'i' (vector de tamaño 'n_samples')
               if (  gb_ascan.size() > 0 &&
                     (result = UT_GetTriggerAScanData(&gb_ascan[0], (int)gb_ascan.size(), i)) < 0)
                  printf("\r\n Error Code (%d) - UT_GetBufferAScanLastData() ", result);
               else printf(" (%d samples)", result);

               // Lee los datos de las puertas del canal 'i'
               for (g=0; g<UT_RangeHWGatesNumber(); g++)
               {
                  if ((result = UT_GetTriggerHWGate ( &peak_ad_value,
                                                      &position_sample,
                                                      &start_sample,
                                                      &peak_percent,
                                                      &position_time,
                                                      &alarm,
                                                      g, 
                                                      i)) < 0)
                     printf("\r\n Error Code (%d) - UT_GetTriggerHWGate() ", result);
               }
            }

            printf("\r\n\r\n   'a'/'A' Key: ACQUIRE");
            printf("\r\n   Other key:   EXIT");
         }
         else end_app = true;
      }
   } 
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int main()
{
int result;

// -----------------------------------------------------------------------------
// ABRE LA COMUNICACION CON EL EQUIPO

   if ((result = UT_SetNoHardware(1)) < 0) return result;
   if ((result = OpenSys("192.168.2.10", 5001, 6008)) < 0) 
      return result;	

// -----------------------------------------------------------------------------
// CONFIGURA LA ADQUISICION

   UTConfig();

// -----------------------------------------------------------------------------
// RESERVA MEMORIA

   if ((result = MemoryResize()) < 0) return result;

// -----------------------------------------------------------------------------
// CONFIGURA LA ADQUISICION

   Demo_SWTrigger();
   //Demo_PRFTrigger();

// -----------------------------------------------------------------------------  
// CIERRA LA COMUNICACION CON EL EQUIPO 

   printf("\r\nClosing System... ");
   if ((result = UT_CloseSys()) < 0) 
      return result;
   printf("OK");
   return 0;
}

