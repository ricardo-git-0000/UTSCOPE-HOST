#ifndef cfat_v4H
#define cfat_v4H

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
   #include <vcclr.h>  
#else
   #include <vector.h>
   #include <stdio.h>
   #include <vcl.h>
#endif

//using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"
#include "ut_tad.h"
#include "cfat_v1.h"
#include "cfat_v2.h"
#include "cfat_v3.h"
#include "c_critical_section.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define FATCFG_v4_iCAMPO          '['
#define FATCFG_v4_fCAMPO          ']'
#define FATCFG_v4_iCFG            '('
#define FATCFG_v4_fCFG            ')'
#define FATCFG_v4_ACQ_SIZE        3
#define FATCFG_v4_ACQ             "ACQ"
#define FATCFG_v4_SIZE            3
#define FATCFG_v4                 "FAT"
#define FATCFG_v4_VERSION         "0000000000000004"
#define FATCFG_v4_VERSION_SIZE    16
#define FATCFG_v4_SIZE_DATE       20

#define FATCFG_v4_VERSION_Version 15

#define FATCFG_v4_TypeSingleBScan   0
#define FATCFG_v4_TypeMultipleBScan 1

#define FAT_v4_MAX_N_HW_GATES       4
#define FAT_v4_MAX_N_ENCODERS       4

#define USER_POSITON_NUMBER_v4      10
#define USER_POSITON_UTConfig_v4    0
#define USER_POSITON_Comment_v4     1

typedef struct TTAG_v4_FilePosition
{
   int64 end_file_position;           // Posición dentro del archivo .ACQ de
   int64 end_file;
   int64 user_file_position;           // Posición dentro del archivo .ACQ de
   vector<int64> user_file;
} TTAG_v4_FilePosition;

typedef struct TTAG_v4_ScanData
{
   int64 position;           // Posición dentro del archivo .ACQ de
   unsigned long size_data;   // Número de bytes de los datos adquiridos
   unsigned long n_samples;   // Número de muestras adquiridas en cada A-Scan
   unsigned long n_ascan;     // Numero de señales A-Scan (Número de líneas de disparo)
   unsigned long n_bscan;     // 1
   unsigned long n_data;      // Número de datos de cada imagen B-Scan (n_samples * n_ascan)
} TTAG_v4_ScanData;

typedef struct TTAG_v4_ScanHWGate
{
   int64 position_peak_ad_value[FAT_MAX_N_HW_GATES];   // Posición del valor del pico dentro del archivo .ACQ
   int64 position_position_sample[FAT_MAX_N_HW_GATES]; // Posición de la muestra del pico dentro del archivo .ACQ
   int64 position_start_sample[FAT_MAX_N_HW_GATES];    // Posición de la muestra inicial dentro del archivo .ACQ
   int64 position_alarm[FAT_MAX_N_HW_GATES];           // Posición de la alarma dentro del archivo .ACQ
   unsigned long n_gates;                    // Número d puertas hardware
   unsigned long size_data_peak_ad_value;    // Número de bytes del valor del pico
   unsigned long size_data_position_sample;  // Número de bytes del valor de la posición
   unsigned long size_data_start_sample;     // Número de bytes del valor de la muestra inicial
   unsigned long size_data_alarm;            // Número de bytes del valor de la alarma
   unsigned long n_data_peak_ad_value[FAT_MAX_N_HW_GATES];   // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_position_sample[FAT_MAX_N_HW_GATES]; // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_start_sample[FAT_MAX_N_HW_GATES];    // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_alarm[FAT_MAX_N_HW_GATES];           // Numero de datos de la puerta hardware (Número de líneas de disparo)
} TTAG_v4_ScanHWGate;

typedef struct TTAG_v4_ScanEncoder
{
   int64 position[FAT_MAX_N_ENCODERS];      // Posición dentro del archivo .ACQ
   unsigned long n_encoders;                 // Número de encoders
   unsigned long size_data;                  // Número de bytes de los datos de los encoders
   unsigned long n_data[FAT_MAX_N_ENCODERS]; // Numero de datos de cada encoder
                                             // (Número de líneas de disparo)
} TTAG_v4_ScanEncoder;

typedef struct TTAG_v4_ScanCounter
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos del contador
   unsigned long n_data;      // Numero de datos del contador (Número de líneas de disparo)
} TTAG_v4_ScanCounter;

typedef struct TTAG_v4_ScanTimeStamp
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos del time_stamp
   unsigned long n_data;      // Numero de datos del time_stamp (Marca de tiempo)
} TTAG_v4_ScanTimeStamp;

typedef struct TTAG_v4_ScanStatus
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos de la palabra de estado
   unsigned long n_data;      // Numero de datos de la palabra de estado
} TTAG_v4_ScanStatus;

typedef struct TTAG_v4_ScanControl
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos de la palabra de control
   unsigned long n_data;      // Numero de datos de la palabra de control
} TTAG_v4_ScanControl;

typedef struct TTAG_v4
{
   TTAG_v4_ScanData scan_data;
   TTAG_v4_ScanHWGate scan_hw_gate;
   TTAG_v4_ScanEncoder scan_encoder;
   TTAG_v4_ScanCounter scan_counter;
   TTAG_v4_ScanCounter scan_time_stamp;
   TTAG_v4_ScanCounter scan_status;
   TTAG_v4_ScanCounter scan_control;
} TTAG_v4;

// _____________________________________________________________________________
// ------ C_FAT class
// _____________________________________________________________________________
// =============================================================================
class C_FAT_v4
{
public:

   C_FAT_v4 (  char *file,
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

   C_FAT_v4 (char *file, bool wr=false);

   ~C_FAT_v4();

   void Close(void);

   int SaveLastPosition(int index);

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

	int64 GetEndPosition(void);// {return tag_end_file_;}

   int64 GetUserPosition(int index);

   int64 GetUserPosition_Comment(void);

   int64 GetUserPosition_UTConfig(void);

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

#if defined(_MSC_VER)   
   CCriticalSection *plock;
   gcroot<TFileStream ^> fs_;
#else
   TCriticalSection *plock;
   TFileStream *fs_;
#endif   
   C_FAT_v1 *file_v1_;
   C_FAT_v2 *file_v2_;
   C_FAT_v3 *file_v3_;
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
   TTAG_v4_FilePosition file_position_;
   vector<vector<int64> > tag_position_;
	vector<vector<TTAG_v4> > tag_;
	bool writable_;
   bool readable_;

   int ReadDataConfig (void);

   int OpenEmpty (void);

   int OpenRD (void);

   int OpenWR (void);

   int GetFileFormatVersion ( char *version,
                              int64 *file_position);

   int ReadData (int64 file_position);
};

//extern AnsiString gb_file_acq_scan_data;

#if defined(_MSC_VER)
int FAT_SaveLastPosition_UTConfig_v4(char *file);

int FAT_SaveLastPosition_Comment_v4(char *file);

int64 FAT_GetUserPosition_UTConfig_v4(char *file);

int64 FAT_GetUserPosition_Comment_v4(char *file);
#endif

#endif

