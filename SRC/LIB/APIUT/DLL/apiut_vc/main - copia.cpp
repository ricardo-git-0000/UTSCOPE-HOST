// -----------------------------------------------------------------------------
/**
 @file main.cpp

 @brief Library \c apiut.dll.<br>
 
 this code is a demo to use the Airscope library \c apiut.dll.
 
 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date       Changes
 ----- ---- ---------- ---------------------------------------------------------
 1.00a (rg) 10/10/2020 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// ______________________________________________________________________
// ------ C O M P I L E R   L I B R A R I E S
// ======================================================================

#include <conio.h>
#include <vector>
#include <windows.h>
#include <time.h>

using namespace std;

// ______________________________________________________________________
// ------ P R O J E C T   L I B R A R I E S
// ======================================================================

#include "stdafx.h"
#include "apiut.h"

// ______________________________________________________________________
// ------ D A T A   T Y P E S
// ======================================================================

// ______________________________________________________________________
// ------ G L O B A L   V A R I A B L E S
// ======================================================================

vector<short> gb_bscan_int16;
vector<short> gb_ascan_int16;
vector<short> gb_cscan_peak_int16;
vector<short> gb_cscan_position_int16;

// -----------------------------------------------------------------------------
/**
 Open the AirScope communication

 @param[in] ip_address  Is the AirScope IP address (default is 192.168.2.10)

 @param[in] tcp_port  Is the config port (default is 5001)

 @param[in] tcp_port  Is the acquisition data port (default is 6008)

 @return If the returned value is negative, an error has occurred.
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
// OPEN AIRSCOPE COMMUNICATION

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
 Demo to start acquisition with Hardware PRF Trigger

 @return If the returned value is negative, an error has occurred.
*/
// -----------------------------------------------------------------------------
int MemoryResize(void)
{
int result, n_vch, n_hw_gates, n_sw_gates, ascan_size_max=0, g, i;
unsigned long data_ulong, bscan_size_max = 0, cscan_size_max = 0;

   // Get the hardware gates number
   n_hw_gates = UT_RangeHWGatesNumber();

   // Get the software gates number
   n_sw_gates = UT_RangeSWGatesNumber();

   // Get the virtual channels number
   n_vch = UT_GetVirtualChannelsNumber();
   for (ascan_size_max = i = 0; i < n_vch; i++)
   {
      if ((result = UT_GetAScanDataNumber(i)) > ascan_size_max)
         ascan_size_max = result;
   }

   // Get B-Scan image size for each virtual channel
   for (bscan_size_max = i = 0; i<n_vch; i++)
   {
      // B-Scan size = UT_GetAScanDataNumber(i) x UT_GetScanLinesTrigger()
      if ((data_ulong = UT_GetBScanDataNumber(i)) > bscan_size_max)
         bscan_size_max = data_ulong;
   }

   for (cscan_size_max = g=0; g<n_hw_gates; g++)
   {
      for (i=0; i<n_vch; i++)
      {
         // C-Scan size = UT_GetScanLinesTrigger() x UT_GetScanLinesAuxiliar()
         if ((data_ulong = UT_GetCScanHWGatePeakADValue_DataNumber(g, i)) > cscan_size_max)
            cscan_size_max = data_ulong;
         if ((data_ulong = UT_GetCScanHWGatePositionSample_DataNumber(g, i)) > cscan_size_max)
            cscan_size_max = data_ulong;
      }
   }
   for (g = 0; g < n_sw_gates; g++)
   {
      for (i = 0; i < n_vch; i++)
      {
         // C-Scan size = UT_GetScanLinesTrigger() x UT_GetScanLinesAuxiliar()
         if ((data_ulong = UT_GetCScanSWGatePeakADValue_DataNumber(g, i)) > cscan_size_max)
            cscan_size_max = data_ulong;
         if ((data_ulong = UT_GetCScanSWGatePositionSample_DataNumber(g, i)) > cscan_size_max)
            cscan_size_max = data_ulong;
      }
   }

   if (ascan_size_max > 0)
   {
      // Alloc memory to the A-Scan signal
      gb_ascan_int16.resize(ascan_size_max);
   }
   if (bscan_size_max > 0)
   {
      // Alloc memory to the B-Scan image
      gb_bscan_int16.resize(bscan_size_max);
   }
   if (cscan_size_max > 0)
   {
      // Alloc memory to C-Scan image of peak amplitude
      gb_cscan_peak_int16.resize(cscan_size_max);
      // Alloc memory to C-Scan image of peak sample position
      gb_cscan_position_int16.resize(cscan_size_max);
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**
 Acquire UT Data until any key is pressed.

 @return If the returned value is negative, an error has occurred.
*/
// -----------------------------------------------------------------------------
int Acquire(void)
{
   int i, g, result, n_vch, n_hw_gates, n_sw_gates;
   bool end_app, acq_read;
   short int peak_ad_value, position_sample;
   unsigned short start_sample, alarm;
   float peak_value, position_time, position_distance;
   int n_samples = 0;
   unsigned long n_data = 0, index_trigger = 0, index_auxiliar = 0;
   int id_vch = 0;

   // Get the hardware gates number
   n_hw_gates = UT_RangeHWGatesNumber();

   // Get the software gates number
   n_sw_gates = UT_RangeSWGatesNumber();

   // Get the virtual channels number
   n_vch = UT_GetVirtualChannelsNumber();

   // -----------------------------------------------------------------------------
   // ACQUISITION LOOP

   printf("\r\n   Other key:   EXIT");

   end_app = false;
   while (!end_app)
   {
      // For each virtual channel, read acquisition data.
      for (i = 0; i < n_vch; i++)
      {
         printf("\r\n");
         acq_read = false;
         // Read last acquired A-Scan signal in the virtual channel 'i'
         if (gb_ascan_int16.size() > 0)
         {
            if ((result = UT_GetBufferAScanLastData(&gb_ascan_int16[0], (int)gb_ascan_int16.size(), &n_data, &index_trigger, &index_auxiliar, i)) < 0)
               return result;
            printf("[TrgLine(%d) AuxLine(%d)] ", index_trigger, index_auxiliar);
         }

         // Read B-Scan image - result: B-Scan size [UT_GetAScanDataNumber(i) x UT_GetScanLinesTrigger()]
         if (acq_read && gb_bscan_int16.size() > 0)
         {
            if ((result = UT_GetBufferBScanData(&gb_bscan_int16[0], (int)gb_bscan_int16.size(), &n_data, index_auxiliar, i)) < 0)
               return result;
         }

         // For each hardware gate, read acquisition gate data
         for (g = 0; g < n_hw_gates; g++)
         {
            // Read all gate detected values in the acquisition of the previous A-Scan read (index_trigger, index_auxiliar)
            if ((result = UT_GetBufferHWGate(&peak_ad_value, &position_sample, &start_sample, &peak_value, &position_time, &position_distance, &alarm, index_trigger, index_auxiliar, g, i)) < 0)
               printf("\r\n Error UT_GetBufferHWGate()");
            if (result == 1)
               printf("Gate(%d) (%d - %d - %d - %d - Value: %.1f, Time: %.1f us, Distance: %.1f mm) ", g, peak_ad_value, position_sample, start_sample, alarm, peak_value, position_time, position_distance);

            // Read C-Scan image of peak amplitude
            if (gb_cscan_peak_int16.size() > 0)
            {
               if ((result = UT_GetBufferCScanHWGate_PeakADValue(&gb_cscan_peak_int16[0], (unsigned long)gb_cscan_peak_int16.size(), &n_data, g, i)) < 0)
                  printf("\r\n Error UT_GetBufferCScanHWGate_PeakADValue()");
            }

            // Read C-Scan image of peak sample position
            if (gb_cscan_position_int16.size() > 0)
            {
               if ((result = UT_GetBufferCScanHWGate_PositionSample(&gb_cscan_position_int16[0], (unsigned long)gb_cscan_position_int16.size(), &n_data, g, i)) < 0)
                  printf("\r\n Error UT_GetBufferCScanHWGate_PositionSample()");
            }
         }

         // For each software gate, read acquisition gate data
         for (g = 0; g < n_sw_gates; g++)
         {
            // Read all gate detected values in the acquisition of the previous A-Scan read (index_trigger, index_auxiliar)
            if ((result = UT_GetBufferSWGate(&peak_ad_value, &position_sample, &start_sample, &peak_value, &position_time, &position_distance, &alarm, index_trigger, index_auxiliar, g, i)) < 0)
               printf("\r\n Error UT_GetBufferHWGate()");
            if (result == 1)
               printf("Gate(%d) (%d - %d - %d - %d - Value: %.1f, Time: %.1f us, Distance: %.1f mm) ", g, peak_ad_value, position_sample, start_sample, alarm, peak_value, position_time, position_distance);

            // Read C-Scan image of peak amplitude
            if (gb_cscan_peak_int16.size() > 0)
            {
               if ((result = UT_GetBufferCScanSWGate_PeakADValue(&gb_cscan_peak_int16[0], (unsigned long)gb_cscan_peak_int16.size(), &n_data, g, i)) < 0)
                  printf("\r\n Error UT_GetBufferCScanSWGate_PeakADValue()");
            }

            // Read C-Scan image of peak sample position
            if (gb_cscan_position_int16.size() > 0)
            {
               if ((result = UT_GetBufferCScanSWGate_PositionSample(&gb_cscan_position_int16[0], (unsigned long)gb_cscan_position_int16.size(), &n_data, g, i)) < 0)
                  printf("\r\n Error UT_GetBufferCScanSWGate_PositionSample()");
            }
         }
      }
      if (_kbhit()) end_app = true;
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**
 Demo to start acquisition with User Trigger

 @param[in] tprf_ms  Is the time of prf (ms)

 @return If the returned value is negative, an error has occurred.
*/
// -----------------------------------------------------------------------------
int Demo_UserTrigger(int tprf_ms)
{
   int i, g, result, n_vch, n_hw_gates, n_sw_gates;
   bool end_app, acq_read;
   short int peak_ad_value, position_sample;
   unsigned short start_sample, alarm;
   float peak_value, position_time, position_distance;
   int n_samples = 0;
   unsigned long n_data = 0, index_trigger = 0, index_auxiliar = 0;
   int id_vch = 0;
   clock_t start_clk, end_clk;
   double result_clk;
   bool timeout;
   LARGE_INTEGER frequency, t_end, t_start;

   // Get the hardware gates number
   n_hw_gates = UT_RangeHWGatesNumber();

   // Get the software gates number
   n_sw_gates = UT_RangeSWGatesNumber();

   // Get the virtual channels number
   n_vch = UT_GetVirtualChannelsNumber();

   // -----------------------------------------------------------------------------
   // ACQUISITION LOOP

   printf("\r\n   Other key:   EXIT");

   start_clk = clock(); 
   end_app = false;
   while (!end_app)
   {
      end_clk = clock();
      if (!QueryPerformanceFrequency(&frequency)) timeout = true;
      result_clk = (double)(end_clk - start_clk) * (double)1000. / (double)CLK_TCK;
      timeout = result_clk > tprf_ms;

      if (timeout)
      {
         if ((result = UT_Trigger()) < 0) return result;
         start_clk = clock();

         // For each virtual channel, read acquisition data.
         for (i = 0; i < n_vch; i++)
         {
            printf("\r\n");
            acq_read = false;
            // Read last acquired A-Scan signal in the virtual channel 'i'
            if (gb_ascan_int16.size() > 0)
            {
               if ((result = UT_GetBufferAScanLastData(&gb_ascan_int16[0], (int)gb_ascan_int16.size(), &n_data, &index_trigger, &index_auxiliar, i)) < 0)
                  return result;
               printf("[TrgLine(%d) AuxLine(%d)] ", index_trigger, index_auxiliar);
            }

            // Read B-Scan image - result: B-Scan size [UT_GetAScanDataNumber(i) x UT_GetScanLinesTrigger()]
            if (acq_read && gb_bscan_int16.size() > 0)
            {
               if ((result = UT_GetBufferBScanData(&gb_bscan_int16[0], (int)gb_bscan_int16.size(), &n_data, index_auxiliar, i)) < 0)
                  return result;
            }

            // For each hardware gate, read acquisition gate data
            for (g = 0; g < n_hw_gates; g++)
            {
               // Read all gate detected values in the acquisition of the previous A-Scan read (index_trigger, index_auxiliar)
               if ((result = UT_GetBufferHWGate(&peak_ad_value, &position_sample, &start_sample, &peak_value, &position_time, &position_distance, &alarm, index_trigger, index_auxiliar, g, i)) < 0)
                  printf("\r\n Error UT_GetBufferHWGate()");
               if (result == 1)
                  printf("Gate(%d) (%d - %d - %d - %d - Value: %.1f, Time: %.1f us, Distance: %.1f mm) ", g, peak_ad_value, position_sample, start_sample, alarm, peak_value, position_time, position_distance);

               // Read C-Scan image of peak amplitude
               if (gb_cscan_peak_int16.size() > 0)
               {
                  if ((result = UT_GetBufferCScanHWGate_PeakADValue(&gb_cscan_peak_int16[0], (unsigned long)gb_cscan_peak_int16.size(), &n_data, g, i)) < 0)
                     printf("\r\n Error UT_GetBufferCScanHWGate_PeakADValue()");
               }

               // Read C-Scan image of peak sample position
               if (gb_cscan_position_int16.size() > 0)
               {
                  if ((result = UT_GetBufferCScanHWGate_PositionSample(&gb_cscan_position_int16[0], (unsigned long)gb_cscan_position_int16.size(), &n_data, g, i)) < 0)
                     printf("\r\n Error UT_GetBufferCScanHWGate_PositionSample()");
               }
            }

            // For each software gate, read acquisition gate data
            for (g = 0; g < n_sw_gates; g++)
            {
               // Read all gate detected values in the acquisition of the previous A-Scan read (index_trigger, index_auxiliar)
               if ((result = UT_GetBufferSWGate(&peak_ad_value, &position_sample, &start_sample, &peak_value, &position_time, &position_distance, &alarm, index_trigger, index_auxiliar, g, i)) < 0)
                  printf("\r\n Error UT_GetBufferHWGate()");
               if (result == 1)
                  printf("Gate(%d) (%d - %d - %d - %d - Value: %.1f, Time: %.1f us, Distance: %.1f mm) ", g, peak_ad_value, position_sample, start_sample, alarm, peak_value, position_time, position_distance);

               // Read C-Scan image of peak amplitude
               if (gb_cscan_peak_int16.size() > 0)
               {
                  if ((result = UT_GetBufferCScanSWGate_PeakADValue(&gb_cscan_peak_int16[0], (unsigned long)gb_cscan_peak_int16.size(), &n_data, g, i)) < 0)
                     printf("\r\n Error UT_GetBufferCScanSWGate_PeakADValue()");
               }

               // Read C-Scan image of peak sample position
               if (gb_cscan_position_int16.size() > 0)
               {
                  if ((result = UT_GetBufferCScanSWGate_PositionSample(&gb_cscan_position_int16[0], (unsigned long)gb_cscan_position_int16.size(), &n_data, g, i)) < 0)
                     printf("\r\n Error UT_GetBufferCScanSWGate_PositionSample()");
               }
            }
         }
      }

      if (_kbhit()) end_app = true;
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**
 Demo to start acquisition with Software PRF Trigger

 @param[in] prf_hz  Is the prf frequency (Hz)

 @return If the returned value is negative, an error has occurred.
*/
// -----------------------------------------------------------------------------
int Demo_SWPRFScan(int prf_hz)
{
int result;
int n_samples=0;
int id_vch = 0;

// -----------------------------------------------------------------------------
// START SW PRF ACQUISITION IN THE AIRSCOPE EQUIPMENT

   printf("\r\n Starting SW PRF Scan... (%d Hz)", prf_hz);
   if ((result = UT_StartSwPRFScan(prf_hz)) < 0) 
   {
      printf("ERROR");
      return result;
   }
   printf("OK");

// -----------------------------------------------------------------------------
// ACQUISITION LOOP

   if ((result = Acquire()) < 0) return result;

   return 0;
}
// -----------------------------------------------------------------------------
/**
 Demo to start acquisition with Hardware PRF Trigger

 @param[in] prf_hz  Is the prf frequency (Hz)

 @return If the returned value is negative, an error has occurred.
*/
// -----------------------------------------------------------------------------
int Demo_HWPRFScan(float prf_hz)
{
   int result;
   vector<short int> data_ascan_int16, data_bscan_int16, data_cscan_int16;
   vector<__int8> data_ascan_int8, data_bscan_int8, data_cscan_int8;
   int n_samples = 0;
   int id_vch = 0;

   // -----------------------------------------------------------------------------
   // START HW PRF ACQUISITION IN THE AIRSCOPE EQUIPMENT

   if ((result = UT_SetPRF(prf_hz)) < 0) return result;
   printf("\r\n Starting HW PRF Scan... ");
   if ((result = UT_StartPRFScan()) < 0)
   {
      printf("ERROR");
      return result;
   }
   printf("OK");

   // -----------------------------------------------------------------------------
   // ACQUISITION BUCLE

   if ((result = Acquire()) < 0) return result;

   return 0;
}
// -----------------------------------------------------------------------------
/**
 Demo to start acquisition with Encoder Trigger

 @param[in] prf_hz  Is the trigger encoder id

 @return If the returned value is negative, an error has occurred.
*/
// -----------------------------------------------------------------------------
int Demo_EncoderScan(int id_encoder_trigger)
{
   int result;
   int n_samples = 0;
   int id_vch = 0;

   // -----------------------------------------------------------------------------
   // START ENCODER ACQUISITION IN THE AIRSCOPE EQUIPMENT

   printf("\r\n Starting Encoder Scan (Encoder %d)... ", id_encoder_trigger);
   if ((result = UT_StartEncoderScan(id_encoder_trigger)) < 0)
   {
      printf("ERROR");
      return result;
   }
   printf("OK");

   // -----------------------------------------------------------------------------
   // ACQUISITION BUCLE

   if ((result = Acquire()) < 0) return result;

   return 0;
}
// -----------------------------------------------------------------------------
/**
 Main Function

 @return If the returned value is negative, an error has occurred.
*/
// -----------------------------------------------------------------------------
int main()
{
int result;

// -----------------------------------------------------------------------------
// OPEN DIFRASCOPE/AIRSCOPE

   // Enables/disables hardware: (1) DifraScope/AirScope Hardware is not necessary, the library generates a synthetic signal
   //                            (0) DifraScope/AirScope Hardware is necessary
   if ((result = UT_SetNoHardware(1)) < 0) return result;

   // Open communication with AirScope
   if ((result = OpenSys("192.168.2.10", 5001, 6008)) < 0) return result;	

   try
   {
   // -----------------------------------------------------------------------------
   // ACQUISITION SETUP: To configure the acquisition parameters, you can use the UT_SetXXX() functions or if you have 
   // any file config (.UTC), you can use the setup functions UT_LoadFileConfig() function to load the acquisition parameters.

      // __________________________________________________________________________
      // UT PARAMETERS

      // Config Virtual Channel 0: Emitter connector 2 - Receiver connector 0 - Transmission
      if ((result = UT_SetTXRXVirtualChannel(2, 0, 1, 0)) < 0) return result;
      // Config Sampling Frequency: 20 MHz
      if ((result = UT_SetSamplingFrequency(5, 0)) < 0) return result;
      // Config Material Velocity: 300 m/s
      if ((result = UT_SetMaterialVelocity(300, 0)) < 0) return result;
      // Config Delay: 100 mm
      if ((result = UT_SetAcqDelayDistance(0, 0)) < 0) return result;
      // Config Acquisition Distance: 50 mm
      if ((result = UT_SetAcqDistance(500, 0)) < 0) return result;
      // Config Gain: 40 dB
      if ((result = UT_SetGain(40, 0)) < 0) return result;
      // Config Pulse Width: 2000 ns
      if ((result = UT_SetPulseWidth(2000, 0)) < 0) return result;
      // Config Pulses Number: 5
      if ((result = UT_SetPulsesNumber(5, 0)) < 0) return result;


      float kkk;
      int kk;

      kk = UT_GetPulseWidth(0);
      kkk = UT_GetSamplingFrequency(0);
      if ((result = UT_SetTransducerFrequency(0.4, 0)) < 0) return result;
      kk = UT_GetPulseWidth(0);
      kkk = UT_GetSamplingFrequency(0);

      if ((result = UT_SetPulseWidth(200, 0)) < 0) return result;
      kk = UT_GetPulseWidth(0);
      if ((result = UT_SetSamplingFrequency(4096, 0)) < 0) return result;
      kkk = UT_GetSamplingFrequency(0);

      //if ((result = UT_SetSamplingFrequency(3, 0)) < 0) return result;
      
      //float kkk = UT_GetSamplingFrequency(0);
      //if ((result = UT_SetAcqTime(1000, 0)) < 0) return result;
      //if ((result = UT_GetAScanDataNumber(0)) < 0) return result;

      if ((result = UT_SetAcqMode(1, 0)) < 0) return result;
      kk = UT_GetAcqMode(0);

      kkk = UT_RangeMinPulseWidth();
      kkk = UT_RangeMaxPulseWidth();
      kkk = UT_RangeMinTransducerFrequency();
      kkk = UT_RangeMaxTransducerFrequency();
      kkk = UT_RangeMinSamplingFrequency();
      kkk = UT_RangeMaxSamplingFrequency();
      kk = UT_RangeMinDecimationFactor();
      kk = UT_RangeMaxDecimationFactor();

      // __________________________________________________________________________
      // GATE PARAMETERS

      // Config SW Gate 0: ENABLED - Start(0 mm) - Width(50 mm) - Threshold(0%)
      if ((result = UT_SetSWGateEnable(0, 1, 0)) < 0) return result;
      if ((result = UT_SetSWGateStartDistance(0, 0, 0)) < 0) return result;
      if ((result = UT_SetSWGateWidthDistance(0, 50, 0)) < 0) return result;
      if ((result = UT_SetSWGateThresholdValue(0, 0, 0)) < 0) return result;

      // __________________________________________________________________________
      // SCAN PARAMETERS
      // 
      // ____ 200 mm / Step 2 mm (100 Lines) _____
      // ----------------------------------------> |
      // <---------------------------------------- |
      // ----------------------------------------> |
      // <---------------------------------------- | 100 mm / Step 2 mm (50 Lines)
      // ----------------------------------------> |
      // <---------------------------------------- |
      // ----------------------------------------> |
      // <---------------------------------------- |

      // Config Trigger Axis: Length: 200 mm - Distance between acquisitions: 2 mm
      if ((result = UT_SetScanResolutionTrigger(2)) < 0) return result;
      if ((result = UT_SetScanLengthTrigger(200)) < 0) return result;

      // Config Auxiliar Axis: ENABLED - Length: 100 mm - Distance between Trigger Lines: 2 mm
      if ((result = UT_SetScanAuxiliarEnabled(1)) < 0) return result;
      if ((result = UT_SetScanResolutionAuxiliar(2)) < 0) return result;
      if ((result = UT_SetScanLengthAuxiliar(100)) < 0) return result;

      // Print loadede configuration in the file 'CONFIG.TXT'
      UT_PrintFileConfig("CONFIG.TXT");

   // -----------------------------------------------------------------------------
   // ALLOC MEMORY TO SAVE DATA

      if ((result = MemoryResize()) < 0) return result;

   // -----------------------------------------------------------------------------
   // ACQUISITION DEMO

      Demo_SWPRFScan(20);  
   }
   finally
   {
// -----------------------------------------------------------------------------  
// CLOSE DIFRACOPE/AIRSCOPE

      printf("\r\nClosing System... ");
      if ((result = UT_CloseSys()) < 0) printf("ERROR");
      printf("OK");
   }
   return 0;
}

