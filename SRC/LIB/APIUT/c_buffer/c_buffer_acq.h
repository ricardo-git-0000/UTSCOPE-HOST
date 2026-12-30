//---------------------------------------------------------------------------

#ifndef c_buffer_acqH
#define c_buffer_acqH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"
#include "ut_tad.h"
#include "c_acq_data.h"

#define CBufferAcq_TRG_SW					0
#define CBufferAcq_TRG_SCAN_PRF	      2
#define CBufferAcq_TRG_SCAN_ENCODER	   3
#define CBufferAcq_TRG_SCAN_SW			4

using namespace std;

typedef struct T_BufferAcq_Scan
{
   bool end_auxiliar_line;
} T_BufferAcq_Scan;

class CBufferAcq
{
private:

   bool auxiliar_encoder_start_;
   bool auxiliar_encoder_wait_first_half_;
   vector<bool> end_auxiliar_line_;
   bool end_scan_;
   bool app_end_scan_;
   bool log_buffer_counter_;
   FILE *flog_buffer_counter_;
   AnsiString logname_buffer_counter_;
   int encoder_aux_type_;

   // Config Parameters
   int hardware_type_, n_encoders_, n_ch_;
   vector<int> n_samples_;
   vector<int> acq_mode_;

   int trigger_source_;
   int encoder_trg_, encoder_aux_;
   bool auxiliary_encoder_enabled_;
   bool auxiliary_axis_enabled_;
   vector<int> encoder_trg_inc_;
   vector<vector<int32> > encoder_last_position_;
   vector<vector<int32> > encoder_last_index_;
   vector<vector<int32> > encoder_last_index_encoder_value_;
   vector<vector<int32> > encoder_index_error_;
   int encoder_trg_resolution_steps_, encoder_aux_resolution_steps_;
   unsigned long n_lines_trg_, n_lines_aux_, encoder_index_resolution_;
   vector<int> encoder_sign_;
   int n_steps_trg_max_;

   vector<int> n_lines_trg_lost_;
   vector<unsigned long> index_trg_change_direction_, offset_trg_one_direction_;
   unsigned long min_index_trg_to_change_direction_;
   vector<long> index_trg_, index_aux_, n_acq_aux_, n_acq_trg_;
   vector<int> index_trg_last_, index_aux_last_;
   vector<int> index_sw_inc_;
   vector<bool> encoder_trg_change_direction_;

   unsigned long last_acq_counter_[32];

   bool carriage_return_;
   bool start_left_;
   bool start_up_;

   int out_of_end_line_;
   int out_of_start_line_;

protected:

public:

   CBufferAcq();

   ~CBufferAcq();

   void DBG_FileOpen (void);

   void DBG_FileClose (void);

   int UpdateConfig (void);

   int GetNoEncoder_AcqIndex (CAcqData *acq_data, int ch, unsigned long *index_trigger, unsigned long *index_auxiliar);

   int GetEncoder_AcqIndex (CAcqData *acq_data, int ch, unsigned long *index_trigger, unsigned long *index_auxiliar);

   int GetAcqIndex(CAcqData* acq_data, int ch, unsigned long* index_trigger, unsigned long* index_auxiliar);

   int GetChannelsNumber(void) {return n_ch_;}

   int GetEncodersNumber(void) {return n_encoders_;}

   int GetScanLinesTrigger(void) {return n_lines_trg_;}

   int GetScanLinesAuxiliar(void) {return n_lines_aux_;}

   int GetTriggerSource(void) {return trigger_source_;}

   int GetSamplesNumber (int ch);

   bool GetEndAuxiliarLine(int ch);

   int GetOutOfEndLine(void) {return out_of_end_line_;}

   int GetOutOfStartLine(void) {return out_of_start_line_;}

   bool GetEndScan(void) {return end_scan_;}

   bool GetAppEndScan(void) {return app_end_scan_;}

   void ResetEndAuxiliarLine(int ch);

   void ResetEndScan(void) {end_scan_ = false;}

   void ResetAppEndScan(void) {app_end_scan_ = false;}

   int GetAuxiliarScanLineSelected(int ch);

   void SetAuxiliarEncoderEnabled(bool data) {auxiliary_encoder_enabled_ = data;}

   bool GetAuxiliarEncoderEnabled(void) {return auxiliary_encoder_enabled_;}

   void SetAuxiliarAxisEnabled(bool data) { auxiliary_axis_enabled_ = data; }

   bool GetAuxiliarAxisEnabled(void) { return auxiliary_axis_enabled_; }

   void ResetLastAcqCounter(void);

   unsigned short GetLastAcqCounter(int ch);

   void SelectLogData_GetBufferCounter (bool data) {log_buffer_counter_ = data;}

   bool SelectLogData_GetBufferCounter (void) {return log_buffer_counter_;}

   void SetScanCarriageReturn(bool data) {carriage_return_ = data;}

   bool GetScanCarriageReturn(void) {return carriage_return_;}

   void SetScanStartLeft(bool data) {start_left_ = data;}

   bool GetScanStartLeft(void) {return start_left_;}

   void SetScanStartUp(bool data) {start_up_ = data;}

   bool GetScanStartUp(void) {return start_up_;}

   void SetMinLinesToChangeDirection(unsigned long data) {min_index_trg_to_change_direction_ = data;}

   void SetStartAuxiliaryIndex(int data);
};

#endif
