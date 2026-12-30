#ifndef cfat_v1H
#define cfat_v1H

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <stdio.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define FATCFG_v1_iCAMPO          '['
#define FATCFG_v1_fCAMPO          ']'
#define FATCFG_v1_iCFG            '('
#define FATCFG_v1_fCFG            ')'
#define FATCFG_v1_ACQ_SIZE        3
#define FATCFG_v1_ACQ             "ACQ"
#define FATCFG_v1_SIZE            3
#define FATCFG_v1                 "FAT"
#define FATCFG_v1_VERSION         "0000000000000001"
#define FATCFG_v1_VERSION_SIZE    16
#define FATCFG_v1_SIZE_DATE       20

#define FATCFG_v1_TypeSingleBScan   0
#define FATCFG_v1_TypeMultipleBScan 1

typedef struct TTAG_v1
{
   fpos_t position;
   unsigned long size_sample;
   unsigned long n_samples;
   unsigned long n_ascan;
   unsigned long n_bscan;
   unsigned long n_data;
} TTAG_v1;

// _____________________________________________________________________________
// ------ C_FAT class
// _____________________________________________________________________________
// =============================================================================
class C_FAT_v1
{
public:

   C_FAT_v1 (  char *file,
            int n_channels,
            vector<unsigned long> &n_samples,
            vector<float> &sampling_frequency,
            vector<unsigned short> &reduction_factor,
            vector<float> &start_range,
            vector<float> &end_range,
            vector<float> &x_entry_point,
            vector<float> &y_entry_point,
            vector<float> &z_entry_point,
            vector<float> &angle_entry_point,
            unsigned long n_lines_trg,
            float length_trg,
            float resolution_trg,
            unsigned long n_lines_aux,
            float length_aux,
            float resolution_aux);

   C_FAT_v1 (  char *file,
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
            float resolution_aux);

   C_FAT_v1 (char *file);

   ~C_FAT_v1();

   void Close(void);

   //int WriteBScan (  short int *bscan,
   //                  unsigned long size_bscan,
   //                  int ch,
   //                  int line,
   //                  unsigned long n_ascan,
   //                  unsigned long n_bscan=1);

   int ReadBScan (   short int *data,
                     unsigned long n_data,
                     int ch,
                     int line);

   fpos_t GetEndPosition(void) {return tag_end_file_;}

   int GetChannelsNumber(void) {return n_channels_;}

   unsigned long GetScanLinesTrigger(void) {return n_lines_trg_;}

   unsigned long GetAScanDataNumber(int ch);

   unsigned long GetBScanDataNumber (int ch, int line);

   int GetTriggerLinesNumber (void) {return this->n_lines_trg_;}

   int GetAuxiliarLinesNumber (void) {return this->n_lines_aux_;}

   int GetError(void) {return error_;}

private:

   FILE *handle_;
   char *file_;
   int error_;
   int type_;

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
//   unsigned long index_position_wr_;
   vector<vector<fpos_t> > tag_position_;
   fpos_t tag_end_file_;
   vector<vector<TTAG_v1> > tag_;
   bool writable_;
   bool readable_;

   int ReadDataConfig (void);

   int OpenEmpty (void);

   int OpenRD (void);

   int OpenWR (void);
};

#endif

