#ifndef cfat_v7H
#define cfat_v7H

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
   #include <vcclr.h>  
#else
   #include <vector.h>
   #include <vcl.h>
#endif
#include <stdio.h>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "cfat_v1.h"
#include "cfat_v2.h"
#include "cfat_v3.h"
#include "cfat_v4.h"
#include "cfat_v5.h"
#include "cfat_v6.h"
#include "c_buffer_ptr.h"
#include "tad.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define FATCFG_v7_iCAMPO          '['
#define FATCFG_v7_fCAMPO          ']'
#define FATCFG_v7_iCFG            '('
#define FATCFG_v7_fCFG            ')'
#define FATCFG_v7_ACQ_SIZE        3
#define FATCFG_v7_ACQ             "ACQ"
#define FATCFG_v7_SIZE            3
#define FATCFG                 "FAT"
#define FATCFG_v7_VERSION         "0000000000000007"
#define FATCFG_v7_VERSION_SIZE    16
#define FATCFG_v7_SIZE_DATE       20

#define FATCFG_v7_VERSION_Version 15

#define FATCFG_v7_TypeSingleBScan   0
#define FATCFG_v7_TypeMultipleBScan 1

#define FAT_v7_MAX_N_HW_GATES       4
#define FAT_v7_MAX_N_SW_GATES      10
#define FAT_v7_MAX_N_ENCODERS       4

#define USER_POSITION_NUMBER_v7      10
#define USER_POSITION_AppConfig_v7   0
#define USER_POSITION_Comment_v7     1
#define USER_POSITION_UTConfig_v7    2

#define FAT_COPY_FILE_BLOCK_v7 1048576

#define FILE_ACQ_SCAN_DATA_v7 "SCAN_DATA.ACQ"
#define FILE_BACKUP_ACQ_SCAN_DATA_v7 "SCAN_DATA_BAK.ACQ"

typedef struct TTAG_v7_FilePosition
{
   int64 end_file_position;           // Posición dentro del archivo .ACQ de
   int64 end_file;
   int64 user_file_position;           // Posición dentro del archivo .ACQ de
   vector<int64> user_file;
} TTAG_v7_FilePosition;

typedef struct TTAG_v7_ScanData
{
   int64 position;           // Posición dentro del archivo .ACQ de
   unsigned long size_data;   // Número de bytes de los datos adquiridos
   unsigned long n_samples;   // Número de muestras adquiridas en cada A-Scan
   unsigned long n_ascan;     // Numero de señales A-Scan (Número de líneas de disparo)
   unsigned long n_bscan;     // 1
   unsigned long n_data;      // Número de datos de cada imagen B-Scan (n_samples * n_ascan)
} TTAG_v7_ScanData;

typedef struct TTAG_v7_ScanHWGate
{
   int64 position_peak_ad_value[FAT_v7_MAX_N_HW_GATES];   // Posición del valor del pico dentro del archivo .ACQ
   int64 position_position_sample[FAT_v7_MAX_N_HW_GATES]; // Posición de la muestra del pico dentro del archivo .ACQ
   int64 position_start_sample[FAT_v7_MAX_N_HW_GATES];    // Posición de la muestra inicial dentro del archivo .ACQ
   int64 position_alarm[FAT_v7_MAX_N_HW_GATES];           // Posición de la alarma dentro del archivo .ACQ
   unsigned long n_gates;                    // Número d puertas hardware
   unsigned long size_data_peak_ad_value;    // Número de bytes del valor del pico
   unsigned long size_data_position_sample;  // Número de bytes del valor de la posición
   unsigned long size_data_start_sample;     // Número de bytes del valor de la muestra inicial
   unsigned long size_data_alarm;            // Número de bytes del valor de la alarma
   unsigned long n_data_peak_ad_value[FAT_v7_MAX_N_HW_GATES];   // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_position_sample[FAT_v7_MAX_N_HW_GATES]; // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_start_sample[FAT_v7_MAX_N_HW_GATES];    // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_alarm[FAT_v7_MAX_N_HW_GATES];           // Numero de datos de la puerta hardware (Número de líneas de disparo)
} TTAG_v7_ScanHWGate;

typedef struct TTAG_v7_ScanSWGate
{
   fpos_t position_peak_ad_value[FAT_v7_MAX_N_SW_GATES];        // Posición del valor del pico dentro del archivo
   fpos_t position_position_sample[FAT_v7_MAX_N_SW_GATES];      // Posición de la muestra del pico dentro del archivo
   fpos_t position_start_sample[FAT_v7_MAX_N_SW_GATES];         // Posición de la muestra inicial dentro del archivo
   fpos_t position_alarm[FAT_v7_MAX_N_SW_GATES];                // Posición de la alarma dentro del archivo
   unsigned long n_gates;                                    // Número d puertas hardware
   unsigned long size_data_peak_ad_value;                    // Número de bytes del valor del pico
   unsigned long size_data_position_sample;                  // Número de bytes del valor de la posición
   unsigned long size_data_start_sample;                     // Número de bytes del valor de la muestra inicial
   unsigned long size_data_alarm;                            // Número de bytes del valor de la alarma
   unsigned long n_data_peak_ad_value[FAT_v7_MAX_N_SW_GATES];   // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_position_sample[FAT_v7_MAX_N_SW_GATES]; // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_start_sample[FAT_v7_MAX_N_SW_GATES];    // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_alarm[FAT_v7_MAX_N_SW_GATES];           // Numero de datos de la puerta hardware (Número de líneas de disparo)
} TTAG_v7_ScanSWGate;

typedef struct TTAG_v7_ScanSWGate_32bits
{
   unsigned long position_peak_ad_value[FAT_v7_MAX_N_SW_GATES];        // Posición del valor del pico dentro del archivo
   unsigned long position_position_sample[FAT_v7_MAX_N_SW_GATES];      // Posición de la muestra del pico dentro del archivo
   unsigned long position_start_sample[FAT_v7_MAX_N_SW_GATES];         // Posición de la muestra inicial dentro del archivo
   unsigned long position_alarm[FAT_v7_MAX_N_SW_GATES];                // Posición de la alarma dentro del archivo
   unsigned long n_gates;                                    // Número d puertas hardware
   unsigned long size_data_peak_ad_value;                    // Número de bytes del valor del pico
   unsigned long size_data_position_sample;                  // Número de bytes del valor de la posición
   unsigned long size_data_start_sample;                     // Número de bytes del valor de la muestra inicial
   unsigned long size_data_alarm;                            // Número de bytes del valor de la alarma
   unsigned long n_data_peak_ad_value[FAT_v7_MAX_N_SW_GATES];   // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_position_sample[FAT_v7_MAX_N_SW_GATES]; // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_start_sample[FAT_v7_MAX_N_SW_GATES];    // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_alarm[FAT_v7_MAX_N_SW_GATES];           // Numero de datos de la puerta hardware (Número de líneas de disparo)
} TTAG_v7_ScanSWGate_32bits;

typedef struct TTAG_v7_ScanEncoderValue
{
   int64 position[FAT_MAX_N_ENCODERS];      // Posición dentro del archivo .ACQ
   unsigned long n_encoders;                 // Número de encoders
   unsigned long size_data;                  // Número de bytes de los datos de los encoders
   unsigned long n_data[FAT_MAX_N_ENCODERS]; // Numero de datos de cada encoder
                                             // (Número de líneas de disparo)
} TTAG_v7_ScanEncoderValue;

typedef struct TTAG_v7_ScanEncoderIndex
{
   uint64 position[FAT_MAX_N_ENCODERS];      // Posición dentro del archivo .ACQ
   unsigned long n_encoders;                 // Número de encoders
   unsigned long size_data;                  // Número de bytes de los datos de los encoders
   unsigned long n_data[FAT_MAX_N_ENCODERS]; // Numero de datos de cada encoder
                                             // (Número de líneas de disparo)
} TTAG_v7_ScanEncoderIndex;

typedef struct TTAG_v7_ScanCounter
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos del contador
   unsigned long n_data;      // Numero de datos del contador (Número de líneas de disparo)
} TTAG_v7_ScanCounter;

typedef struct TTAG_v7_ScanTimeStamp
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos del time_stamp
   unsigned long n_data;      // Numero de datos del time_stamp (Marca de tiempo)
} TTAG_v7_ScanTimeStamp;

typedef struct TTAG_v7_ScanStatus
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos de la palabra de estado
   unsigned long n_data;      // Numero de datos de la palabra de estado
} TTAG_v7_ScanStatus;

typedef struct TTAG_v7_ScanControl
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos de la palabra de control
   unsigned long n_data;      // Numero de datos de la palabra de control
} TTAG_v7_ScanControl;

typedef struct TTAG_v7_Global
{
   TTAG_v7_ScanEncoderValue scan_encoder_value;
   TTAG_v7_ScanEncoderIndex scan_encoder_index;
   TTAG_v7_ScanCounter scan_counter;
   TTAG_v7_ScanTimeStamp scan_time_stamp;
   TTAG_v7_ScanStatus scan_status;
   TTAG_v7_ScanControl scan_control;
} TTAG_v7_Global;

// _____________________________________________________________________________
// ------ C_FAT_v7 class
// _____________________________________________________________________________
// =============================================================================
class C_FAT_v7
{
public:

   C_FAT_v7 (  char *file,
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

   C_FAT_v7 (char *file, bool wr=false);

   ~C_FAT_v7();

   void Close(void);

   int SaveLastPosition(int index);

   void SetWriteEnd (void) {write_end_ = true;}

   bool GetWriteEnd (void) {return write_end_;}

   int Write_ScanData ( CPtr *ptrbuffer,
                        int ch,
                        int line,
                        unsigned long n_ascan,
                        unsigned long n_bscan=1);

   int Write_SWGate (   vector<TPtrBufferGate> &ptrbuffer,
                        int ch);

   int Write_HWGate (   vector<TPtrBufferGate> &ptrbuffer,
                        int ch);

   int Write_EncoderValue(vector<CPtr *> &ptrbuffer);

   int Write_EncoderIndex(vector<CPtr *> &ptrbuffer);

   int Write_Counter(CPtr *ptrbuffer);

   int Write_TimeStamp(CPtr *ptrbuffer);

   int Write_Status(CPtr *ptrbuffer);

   int Write_Control(CPtr *ptrbuffer);

   int ReadBScan (   short int *data,
                     unsigned long n_data,
                     int ch,
                     int line);

   int ReadBScan (CPtr *ptr_data, int ch, int line);

   int ReadEncoderValue (long *data, unsigned long n_data, int id_encoder);

   int ReadEncoderIndex (unsigned long *data, unsigned long n_data, int id_encoder);

   int ReadHWGate (  TPtrBufferGate *ptr_hw_gate,
                     int id_gate,
                     int ch);

   int ReadSWGate (  TPtrBufferGate *ptr_sw_gate,
                     int id_gate,
                     int ch);

	int ReadStatus (	unsigned long *data,
							unsigned long n_data);

	int64 GetEndPosition(void);

   int64 GetUserPosition(int index);

   int64 GetUserPosition_Comment(void);

   int64 GetUserPosition_AppConfig(void);

   int64 GetUserPosition_UTConfig(void);

   int GetChannelsNumber(void);

   unsigned long GetScanLinesTrigger(void);

   unsigned long GetAScan_DataNumber(int ch);

   unsigned long GetBScan_DataNumber (int ch, int line);

   unsigned long GetHWGatePeakADValue_DataNumber (int id_gate, int ch);

   unsigned long GetHWGatePositionSample_DataNumber (int id_gate, int ch);

   unsigned long GetHWGateStartSample_DataNumber (int id_gate, int ch);

   unsigned long GetHWGateAlarm_DataNumber (int id_gate, int ch);

   unsigned long GetEncoderValue_DataNumber (int id_encoder);

   unsigned long GetEncoderIndex_DataNumber (int id_encoder);

   int GetTriggerLinesNumber (void);

   int GetAuxiliarLinesNumber (void);

   bool AquiringFile (void) {return this->acquiring_file_;}

   void AquiringFile (bool data) {this->acquiring_file_ = data;}

   int GetError(void) {return error_;}

private:

#if defined(_MSC_VER)
   CCriticalSection *plock;
   gcroot<TFileStream ^> fs_;
#else
   CCriticalSection *plock;
//   TCriticalSection *plock;
   TFileStream *fs_;
#endif
   C_FAT_v1 *file_v1_;
   C_FAT_v2 *file_v2_;
   C_FAT_v3 *file_v3_;
   C_FAT_v4 *file_v4_;
   C_FAT_v5 *file_v5_;
   C_FAT_v6 *file_v6_;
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
   TTAG_v7_FilePosition file_position_;

   vector<vector<int64> > tag_ch_data_position_;
	vector<vector<TTAG_v7_ScanData> > tag_ch_data_;

   vector<int64> tag_ch_hw_gate_position_;
	vector<TTAG_v7_ScanHWGate> tag_ch_hw_gate_;

   vector<int64> tag_ch_sw_gate_position_;
	vector<TTAG_v7_ScanSWGate> tag_ch_sw_gate_;

   int64 tag_gb_position_;
	TTAG_v7_Global tag_gb_;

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

//extern int gb_progress_bar_steps;
//
//extern AnsiString gb_file_acq_scan_data;
//
//extern AnsiString gb_file_backup_scan_data;
//
//extern C_FAT_v7 *gb_file_scan_data;

int FAT_FileCopy_v7 (   char *src,
                     char *dest,
                     unsigned int *progress_sec=NULL,
                     int *signal_end=NULL);

int FAT_SaveACQData_ProgressMax_v7(unsigned int *progress_max_sec);

int FAT_SaveLastPosition_AppConfig_v7(char *file);

int FAT_SaveLastPosition_Comment_v7(char *file);

int64 FAT_GetUserPosition_AppConfig_v7(char *file);

int64 FAT_GetUserPosition_UTConfig_v7(char *file);

int64 FAT_GetUserPosition_Comment_v7(char *file);

int FAT_SaveACQData_v7(   char *file,
                        unsigned int *progress_sec=NULL,
                        char *progress_status_sec=NULL,
                        int *signal_end=NULL);

void ResetGlobalVariables_cfat_v7(void);

#endif

