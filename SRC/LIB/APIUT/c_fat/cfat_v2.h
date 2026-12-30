#ifndef cfat_v2H
#define cfat_v2H

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <stdio.h>
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ut_tad.h"
#include "cfat_v1.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define FATCFG_v2_iCAMPO          '['
#define FATCFG_v2_fCAMPO          ']'
#define FATCFG_v2_iCFG            '('
#define FATCFG_v2_fCFG            ')'
#define FATCFG_v2_ACQ_SIZE        3
#define FATCFG_v2_ACQ             "ACQ"
#define FATCFG_v2_SIZE            3
#define FATCFG_v2                 "FAT"
#define FATCFG_v2_VERSION         "0000000000000002"
#define FATCFG_v2_VERSION_SIZE    16
#define FATCFG_v2_SIZE_DATE       20

#define FATCFG_v2_TypeSingleBScan   0
#define FATCFG_v2_TypeMultipleBScan 1

#define FAT_v2_MAX_N_HW_GATES       4
#define FAT_v2_MAX_N_ENCODERS       4

typedef struct TTAG_v2_ScanData
{
   fpos_t position;           // Posición dentro del archivo .ACQ de
   unsigned long size_data;   // Número de bytes de los datos adquiridos
   unsigned long n_samples;   // Número de muestras adquiridas en cada A-Scan
   unsigned long n_ascan;     // Numero de señales A-Scan (Número de líneas de disparo)
   unsigned long n_bscan;     // 1
   unsigned long n_data;      // Número de datos de cada imagen B-Scan (n_samples * n_ascan)
} TTAG_v2_ScanData;

typedef struct TTAG_v2_ScanHWGate
{
   fpos_t position_peak_ad_value[FAT_v2_MAX_N_HW_GATES];   // Posición del valor del pico dentro del archivo .ACQ
   fpos_t position_position_sample[FAT_v2_MAX_N_HW_GATES]; // Posición de la muestra del pico dentro del archivo .ACQ
   fpos_t position_start_sample[FAT_v2_MAX_N_HW_GATES];    // Posición de la muestra inicial dentro del archivo .ACQ
   fpos_t position_alarm[FAT_v2_MAX_N_HW_GATES];           // Posición de la alarma dentro del archivo .ACQ
   unsigned long n_gates;                    // Número d puertas hardware
   unsigned long size_data_peak_ad_value;    // Número de bytes del valor del pico
   unsigned long size_data_position_sample;  // Número de bytes del valor de la posición
   unsigned long size_data_start_sample;     // Número de bytes del valor de la muestra inicial
   unsigned long size_data_alarm;            // Número de bytes del valor de la alarma
   unsigned long n_data_peak_ad_value[FAT_v2_MAX_N_HW_GATES];   // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_position_sample[FAT_v2_MAX_N_HW_GATES]; // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_start_sample[FAT_v2_MAX_N_HW_GATES];    // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_alarm[FAT_v2_MAX_N_HW_GATES];           // Numero de datos de la puerta hardware (Número de líneas de disparo)
} TTAG_v2_ScanHWGate;

typedef struct TTAG_v2_ScanEncoder
{
   fpos_t position[FAT_v2_MAX_N_ENCODERS];      // Posición dentro del archivo .ACQ
   unsigned long n_encoders;                 // Número de encoders
   unsigned long size_data;                  // Número de bytes de los datos de los encoders
   unsigned long n_data[FAT_v2_MAX_N_ENCODERS]; // Numero de datos de cada encoder
                                             // (Número de líneas de disparo)
} TTAG_v2_ScanEncoder;

typedef struct TTAG_v2
{
   TTAG_v2_ScanData scan_data;
   TTAG_v2_ScanHWGate scan_hw_gate;
   TTAG_v2_ScanEncoder scan_encoder;
} TTAG_v2;

// _____________________________________________________________________________
// ------ C_FAT_v2 class
// _____________________________________________________________________________
// =============================================================================
class C_FAT_v2
{
public:

   C_FAT_v2 (  char *file,
               int n_channels,
               vector<unsigned long> &n_samples,
               vector<float> &sampling_frequency,
               vector<unsigned short> &reduction_factor,
               vector<float> &end_range,
               unsigned long n_lines_trg,
               float length_trg,
               float resolution_trg,
               unsigned long n_lines_aux,
               float length_aux,
               float resolution_aux,
               bool acquiring_file = false);

   C_FAT_v2 (char *file);

   ~C_FAT_v2();

   void Close(void);

   int Write ( short int *bscan,
               vector<TScanGate> &hw_gate,
               vector<long *> &encoder,
               unsigned long n_data,
               unsigned long n_data_gate,
               unsigned long n_data_encoder,
               int ch,
               int line,
               unsigned long n_ascan,
               unsigned long n_bscan=1);

   int ReadBScan (   short int *data,
                     unsigned long n_data,
                     int ch,
                     int line);

   int ReadEncoder ( long *data,
                     unsigned long n_data,
                     int id_encoder,
                     int ch,
                     int line);

   int ReadHWGate (  short int *peak_ad_value,
                     short int *position_sample,
                     unsigned short *start_sample,
                     unsigned short *alarm,
                     unsigned long n_data,
                     int id_gate,
                     int ch,
                     int line);

   fpos_t GetEndPosition(void);// {return tag_end_file_;}

   int GetChannelsNumber(void);// {return n_channels_;}

   unsigned long GetScanLinesTrigger(void);// {return n_lines_trg_;}

   unsigned long GetAScan_DataNumber(int ch);

   unsigned long GetBScan_DataNumber (int ch, int line);

   unsigned long GetHWGatePeakADValue_DataNumber (int id_gate, int ch, int line);

   unsigned long GetHWGatePositionSample_DataNumber (int id_gate, int ch, int line);

   unsigned long GetHWGateStartSample_DataNumber (int id_gate, int ch, int line);

   unsigned long GetHWGateAlarm_DataNumber (int id_gate, int ch, int line);

   unsigned long GetEncoder_DataNumber (int id_encoder, int ch, int line);

   int GetTriggerLinesNumber (void);// {return this->n_lines_trg_;}

   int GetAuxiliarLinesNumber (void);// {return this->n_lines_aux_;}

   bool AquiringFile (void) {return this->acquiring_file_;}

   int GetError(void) {return error_;}

private:

   C_FAT_v1 *file_v1_;
   FILE *handle_;
   char *file_;
   int error_;
   int type_;
   bool acquiring_file_;
   int n_channels_;

   vector<unsigned long> n_samples_;
   vector<float> sampling_frequency_;
   vector<unsigned short> reduction_factor_;
   vector<float> start_range_;
   vector<float> end_range_;
   vector<float> x_entry_point_;
   vector<float> y_entry_point_;
   vector<float> z_entry_point_;
   vector<float> angle_entry_point_;

   unsigned long n_lines_trg_;
   float length_trg_;
   float resolution_trg_;

   unsigned long n_lines_aux_;
   float length_aux_;
   float resolution_aux_;

   unsigned long n_lines_;
   unsigned long index_position_wr_;
   vector<vector<fpos_t> > tag_position_;
   fpos_t tag_end_file_;
   vector<vector<TTAG_v2> > tag_;
   bool writable_;
   bool readable_;

   int ReadDataConfig (void);

   int OpenEmpty (void);

   int OpenRD (void);

   int OpenWR (void);
};

#endif

