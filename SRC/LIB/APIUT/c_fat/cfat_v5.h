#ifndef cfat_v5H
#define cfat_v5H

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

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ut_tad.h"
#include "cfat_v1.h"
#include "cfat_v2.h"
#include "cfat_v3.h"
#include "cfat_v4.h"
#include "c_buffer_ptr.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define FATCFG_v5_iCAMPO          '['
#define FATCFG_v5_fCAMPO          ']'
#define FATCFG_v5_iCFG            '('
#define FATCFG_v5_fCFG            ')'
#define FATCFG_v5_ACQ_SIZE        3
#define FATCFG_v5_ACQ             "ACQ"
#define FATCFG_v5_SIZE            3
#define FATCFG_v5                 "FAT"
#define FATCFG_v5_VERSION         "0000000000000005"
#define FATCFG_v5_VERSION_SIZE    16
#define FATCFG_v5_SIZE_DATE       20

#define FATCFG_v5_VERSION_Version 15

#define FATCFG_v5_TypeSingleBScan   0
#define FATCFG_v5_TypeMultipleBScan 1

#define FAT_v5_MAX_N_HW_GATES       4
#define FAT_v5_MAX_N_SW_GATES      10
#define FAT_v5_MAX_N_ENCODERS       4

#define USER_POSITION_NUMBER_v5      10
#define USER_POSITION_AppConfig_v5   0
#define USER_POSITION_Comment_v5     1
#define USER_POSITION_UTConfig_v5    2

//#define FILE_ACQ_SCAN_DATA "SCAN_DATA.ACQ"
//#define FILE_BACKUP_ACQ_SCAN_DATA "SCAN_DATA_BAK.ACQ"

typedef struct TTAG_v5_FilePosition
{
   int64 end_file_position;           // Posición dentro del archivo .ACQ de
   int64 end_file;
   int64 user_file_position;           // Posición dentro del archivo .ACQ de
   vector<int64> user_file;
} TTAG_v5_FilePosition;

typedef struct TTAG_v5_ScanData
{
   int64 position;           // Posición dentro del archivo .ACQ de
   unsigned long size_data;   // Número de bytes de los datos adquiridos
   unsigned long n_samples;   // Número de muestras adquiridas en cada A-Scan
   unsigned long n_ascan;     // Numero de señales A-Scan (Número de líneas de disparo)
   unsigned long n_bscan;     // 1
   unsigned long n_data;      // Número de datos de cada imagen B-Scan (n_samples * n_ascan)
} TTAG_v5_ScanData;

typedef struct TTAG_v5_ScanHWGate
{
   int64 position_peak_ad_value[FAT_v5_MAX_N_HW_GATES];   // Posición del valor del pico dentro del archivo .ACQ
   int64 position_position_sample[FAT_v5_MAX_N_HW_GATES]; // Posición de la muestra del pico dentro del archivo .ACQ
   int64 position_start_sample[FAT_v5_MAX_N_HW_GATES];    // Posición de la muestra inicial dentro del archivo .ACQ
   int64 position_alarm[FAT_v5_MAX_N_HW_GATES];           // Posición de la alarma dentro del archivo .ACQ
   unsigned long n_gates;                    // Número d puertas hardware
   unsigned long size_data_peak_ad_value;    // Número de bytes del valor del pico
   unsigned long size_data_position_sample;  // Número de bytes del valor de la posición
   unsigned long size_data_start_sample;     // Número de bytes del valor de la muestra inicial
   unsigned long size_data_alarm;            // Número de bytes del valor de la alarma
   unsigned long n_data_peak_ad_value[FAT_v5_MAX_N_HW_GATES];   // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_position_sample[FAT_v5_MAX_N_HW_GATES]; // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_start_sample[FAT_v5_MAX_N_HW_GATES];    // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_alarm[FAT_v5_MAX_N_HW_GATES];           // Numero de datos de la puerta hardware (Número de líneas de disparo)
} TTAG_v5_ScanHWGate;

typedef struct TTAG_v5_ScanSWGate
{
   fpos_t position_peak_ad_value[FAT_v5_MAX_N_SW_GATES];        // Posición del valor del pico dentro del archivo
   fpos_t position_position_sample[FAT_v5_MAX_N_SW_GATES];      // Posición de la muestra del pico dentro del archivo
   fpos_t position_start_sample[FAT_v5_MAX_N_SW_GATES];         // Posición de la muestra inicial dentro del archivo
   fpos_t position_alarm[FAT_v5_MAX_N_SW_GATES];                // Posición de la alarma dentro del archivo
   unsigned long n_gates;                                    // Número d puertas hardware
   unsigned long size_data_peak_ad_value;                    // Número de bytes del valor del pico
   unsigned long size_data_position_sample;                  // Número de bytes del valor de la posición
   unsigned long size_data_start_sample;                     // Número de bytes del valor de la muestra inicial
   unsigned long size_data_alarm;                            // Número de bytes del valor de la alarma
   unsigned long n_data_peak_ad_value[FAT_v5_MAX_N_SW_GATES];   // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_position_sample[FAT_v5_MAX_N_SW_GATES]; // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_start_sample[FAT_v5_MAX_N_SW_GATES];    // Numero de datos de la puerta hardware (Número de líneas de disparo)
   unsigned long n_data_alarm[FAT_v5_MAX_N_SW_GATES];           // Numero de datos de la puerta hardware (Número de líneas de disparo)
} TTAG_v5_ScanSWGate;

typedef struct TTAG_v5_ScanEncoder
{
   int64 position[FAT_v5_MAX_N_ENCODERS];      // Posición dentro del archivo .ACQ
   unsigned long n_encoders;                 // Número de encoders
   unsigned long size_data;                  // Número de bytes de los datos de los encoders
   unsigned long n_data[FAT_v5_MAX_N_ENCODERS]; // Numero de datos de cada encoder
                                             // (Número de líneas de disparo)
} TTAG_v5_ScanEncoder;

typedef struct TTAG_v5_ScanCounter
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos del contador
   unsigned long n_data;      // Numero de datos del contador (Número de líneas de disparo)
} TTAG_v5_ScanCounter;

typedef struct TTAG_v5_ScanTimeStamp
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos del time_stamp
   unsigned long n_data;      // Numero de datos del time_stamp (Marca de tiempo)
} TTAG_v5_ScanTimeStamp;

typedef struct TTAG_v5_ScanStatus
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos de la palabra de estado
   unsigned long n_data;      // Numero de datos de la palabra de estado
} TTAG_v5_ScanStatus;

typedef struct TTAG_v5_ScanControl
{
   int64 position;           // Posición dentro del archivo .ACQ
   unsigned long size_data;   // Número de bytes de los datos de la palabra de control
   unsigned long n_data;      // Numero de datos de la palabra de control
} TTAG_v5_ScanControl;

typedef struct TTAG_v5_Channel
{
   TTAG_v5_ScanData scan_data;
   TTAG_v5_ScanHWGate scan_hw_gate;
   TTAG_v5_ScanSWGate scan_sw_gate;
} TTAG_v5_Channel;

typedef struct TTAG_v5_Global
{
   TTAG_v5_ScanEncoder scan_encoder;
   TTAG_v5_ScanCounter scan_counter;
   TTAG_v5_ScanTimeStamp scan_time_stamp;
   TTAG_v5_ScanStatus scan_status;
   TTAG_v5_ScanControl scan_control;
} TTAG_v5_Global;

// _____________________________________________________________________________
// ------ C_FAT class
// _____________________________________________________________________________
// =============================================================================
class C_FAT_v5
{
public:

   C_FAT_v5 (  char *file,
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

   C_FAT_v5 (char *file, bool wr=false);

   ~C_FAT_v5();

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
                        int ch,
                        int line);

   int Write_HWGate (   vector<TPtrBufferGate> &ptrbuffer,
                        int ch,
                        int line);

   int Write_Encoder(vector<CPtr *> &ptrbuffer, int line);

   int Write_Counter(CPtr *ptrbuffer, int line);

   int Write_TimeStamp(CPtr *ptrbuffer, int line);

   int Write_Status(CPtr *ptrbuffer, int line);

   int Write_Control(CPtr *ptrbuffer, int line);

   int ReadBScan (   short int *data,
                     unsigned long n_data,
                     int ch,
                     int line);

   int ReadBScan (CPtr *ptr_data, int ch, int line);

   int ReadEncoder ( long *data,
                     unsigned long n_data,
                     int id_encoder,
                     int ch,
                     int line);

//   int ReadHWGate (  short int *peak_ad_value,
//                     short int *position_sample,
//                     unsigned short *start_sample,
//                     unsigned short *alarm,
//                     unsigned long n_data,
//                     int id_gate,
//                     int ch,
//							int line);

   int ReadHWGate (  TPtrBufferGate *ptr_hw_gate,
//                     unsigned long index,
                     int id_gate,
                     int ch,
                     int line);

   int ReadSWGate (  TPtrBufferGate *ptr_sw_gate,
//                     unsigned long index,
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

   int64 GetUserPosition_AppConfig(void);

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
   C_FAT_v4 *file_v4_;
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
   TTAG_v5_FilePosition file_position_;
   vector<vector<int64> > tag_ch_position_;
	vector<vector<TTAG_v5_Channel> > tag_ch_;
   vector<int64> tag_gb_position_;
	vector<TTAG_v5_Global> tag_gb_;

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
//
//extern AnsiString gb_file_backup_scan_data;
//
//extern C_FAT_v5 *gb_file_scan_data;

int FAT_SaveLastPosition_AppConfig_v5(char *file);

int FAT_SaveLastPosition_Comment_v5(char *file);

int64 FAT_GetUserPosition_AppConfig_v5(char *file);

int64 FAT_GetUserPosition_UTConfig_v5(char *file);

int64 FAT_GetUserPosition_Comment_v5(char *file);

//int OpenFAT_v5 (void);

//int CloseFAT_v5 (void);

#endif

