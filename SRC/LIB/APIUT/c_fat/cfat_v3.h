#ifndef cfat_v3H
#define cfat_v3H

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <stdio.h>
   #include <vcl.h>
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ut_tad.h"
#include "cfat_v1.h"
#include "cfat_v2.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define FATCFG_v3_iCAMPO          '['
#define FATCFG_v3_fCAMPO          ']'
#define FATCFG_v3_iCFG            '('
#define FATCFG_v3_fCFG            ')'
#define FATCFG_v3_ACQ_SIZE        3
#define FATCFG_v3_ACQ             "ACQ"
#define FATCFG_v3_SIZE            3
#define FATCFG                    "FAT"
#define FATCFG_v3_VERSION         "0000000000000003"
#define FATCFG_v3_VERSION_SIZE    16
#define FATCFG_v3_SIZE_DATE       20

#define FATCFG_v3_VERSION_Version 15

#define FATCFG_v3_TypeSingleBScan   0
#define FATCFG_v3_TypeMultipleBScan 1

#define FAT_MAX_N_HW_GATES       4
#define FAT_MAX_N_ENCODERS       4

//#define FILE_ACQ_SCAN_DATA "SCAN_DATA.ACQ"

typedef struct TTAG_v3_ScanData
{
   fpos_t position;           // Posición dentro del archivo .ACQ de
   unsigned long size_data;   // Número de bytes de los datos adquiridos
   unsigned long n_samples;   // Número de muestras adquiridas en cada A-Scan
   unsigned long n_ascan;     // Numero de señales A-Scan (Número de líneas de disparo)
   unsigned long n_bscan;     // 1
   unsigned long n_data;      // Número de datos de cada imagen B-Scan (n_samples * n_ascan)
} TTAG_v3_ScanData;

typedef struct TTAG_v3_ScanHWGate
{
   fpos_t position_peak_ad_value[FAT_MAX_N_HW_GATES];   // Posición del valor del pico dentro del archivo .ACQ
   fpos_t position_position_sample[FAT_MAX_N_HW_GATES]; // Posición de la muestra del pico dentro del archivo .ACQ
   fpos_t position_start_sample[FAT_MAX_N_HW_GATES];    // Posición de la muestra inicial dentro del archivo .ACQ
   fpos_t position_alarm[FAT_MAX_N_HW_GATES];           // Posición de la alarma dentro del archivo .ACQ
   unsigned long n_gates;                    // Número d puertas hardware
   unsigned long size_data_peak_ad_value;    // Número de bytes del valor del pico
   unsigned long size_data_position_sample;  // Número de bytes del valor de la posición
   unsigned long size_data_start_sample;     // Número de bytes del valor de la muestra inicial
   unsigned long size_data_alarm;            // Número de bytes del valor de la alarma
   unsigned long n_data_peak_ad_value[FAT_MAX_N_HW_GATES];   // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_position_sample[FAT_MAX_N_HW_GATES]; // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_start_sample[FAT_MAX_N_HW_GATES];    // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_alarm[FAT_MAX_N_HW_GATES];           // Numero de datos de la puerta hardware (Número de líneas de disparo)
} TTAG_v3_ScanHWGate;

typedef struct TTAG_v3_ScanEncoder
{
   fpos_t position[FAT_MAX_N_ENCODERS];      // Posición dentro del archivo .ACQ
   unsigned long n_encoders;                 // Número de encoders
   unsigned long size_data;                  // Número de bytes de los datos de los encoders
   unsigned long n_data[FAT_MAX_N_ENCODERS]; // Numero de datos de cada encoder
                                             // (Número de líneas de disparo)
} TTAG_v3_ScanEncoder;

typedef struct TTAG_v3_ScanCounter
{
   fpos_t position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos del contador
   unsigned long n_data;      // Numero de datos del contador (Número de líneas de disparo)
} TTAG_v3_ScanCounter;

typedef struct TTAG_v3_ScanTimeStamp
{
   fpos_t position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos del time_stamp
   unsigned long n_data;      // Numero de datos del time_stamp (Marca de tiempo)
} TTAG_v3_ScanTimeStamp;

typedef struct TTAG_v3_ScanStatus
{
   fpos_t position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos de la palabra de estado
   unsigned long n_data;      // Numero de datos de la palabra de estado
} TTAG_v3_ScanStatus;

typedef struct TTAG_v3_ScanControl
{
   fpos_t position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos de la palabra de control
   unsigned long n_data;      // Numero de datos de la palabra de control
} TTAG_v3_ScanControl;

typedef struct TTAG_v3
{
   TTAG_v3_ScanData scan_data;
   TTAG_v3_ScanHWGate scan_hw_gate;
   TTAG_v3_ScanEncoder scan_encoder;
   TTAG_v3_ScanCounter scan_counter;
   TTAG_v3_ScanCounter scan_time_stamp;
   TTAG_v3_ScanCounter scan_status;
   TTAG_v3_ScanCounter scan_control;
} TTAG_v3;

// _____________________________________________________________________________
// ------ C_FAT class
// _____________________________________________________________________________
// =============================================================================
class C_FAT_v3
{
public:

   C_FAT_v3 (  char *file,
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

   C_FAT_v3 (char *file);

   ~C_FAT_v3();

   void Close(void);

   void WriteEnd (void) {write_end_ = true;}

   int Write ( short int *bscan,
               vector<TScanGate> &hw_gate,
               vector<long *> &encoder,
               unsigned short *counter,
               unsigned long *time_stamp,
               unsigned long *status,
               unsigned short *control,
               unsigned long n_data,
               unsigned long n_data_gate,
               unsigned long n_data_encoder,
               unsigned long n_data_counter,
               unsigned long n_data_time_stamp,
               unsigned long n_data_status,
               unsigned long n_data_control,
               int ch,
               int line,
               unsigned long n_ascan,
               unsigned long n_bscan=1);

   int Write ( short int *data,
               vector<TScanGate> &hw_gate,
               vector<long *> &encoder,
               unsigned short *counter,
               unsigned long *time_stamp,
               unsigned long *status,
               unsigned short *control,
               unsigned long n_data,
               vector<unsigned long> n_data_gate,
               unsigned long n_data_encoder,
               unsigned long n_data_counter,
               unsigned long n_data_time_stamp,
               unsigned long n_data_status,
               unsigned long n_data_control,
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

	int ReadStatus (	unsigned long *data,
							unsigned long n_data,
							int ch,
							int line_aux);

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

   void AquiringFile (bool data) {this->acquiring_file_ = data;}

   int GetError(void) {return error_;}

private:

   C_FAT_v1 *file_v1_;
   C_FAT_v2 *file_v2_;
   FILE *handle_;
   char *file_;
   int error_;
   int type_;
   bool acquiring_file_;
   int n_channels_;
   bool write_end_;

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
	vector<vector<TTAG_v3> > tag_;
	bool writable_;
   bool readable_;

   int ReadDataConfig (void);

   int OpenEmpty (void);

   int OpenRD (void);

   int OpenWR (void);

   int ReadData (fpos_t file_position);
};

#endif

