// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "cfat_v3.h"
#include "ut_error_code.h"
#include "log.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int FAT_GetFileFormatVersion_v3 (   FILE *f,
                                    char *mark_start_file,
                                    int mark_start_file_size,
                                    int version_size,
                                    char *version,
                                    fpos_t *file_position)
{
//unsigned short data_ushort;
char data;
char str[255];

// _____________________________________________________________________________
// ----- Mark File Start

	if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCFG) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((char*)str,mark_start_file_size+1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (strcmp(str,mark_start_file) != 0) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- File Version

	memset(version, 0, version_size+1);
	if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((char*)version,version_size+1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   fgetpos(f,(fpos_t*)file_position);

	return EUT_NONE;
}

// _____________________________________________________________________________
// ------ C_FAT_v3 class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v3::C_FAT_v3 ( char *file,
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
                     bool acquiring_file)
{
int i, k;//, n_bscan;
unsigned long j;

   this->error_ = 0;
   this->write_end_ = false;
   if (  n_channels <= 0 ||
         n_channels != n_samples.size() ||
         n_channels != sampling_frequency.size() ||
         n_channels != reduction_factor.size() ||
         n_channels != end_range.size())
   {
      error_ = ELOG(charEUT_RANGE, EUT_RANGE);
      throw error_;
   }

   this->file_v1_ = NULL;
   this->file_v2_ = NULL;
   this->type_ = FATCFG_v3_TypeSingleBScan;
   this->handle_ = NULL;
   this->file_ = file;
   this->n_channels_ = n_channels;

   this->n_lines_trg_ = n_lines_trg;
   this->length_trg_ = length_trg;
   this->resolution_trg_ = resolution_trg;

   this->n_lines_aux_ = n_lines_aux;
   this->length_aux_ = length_aux;
   this->resolution_aux_ = resolution_aux;

   this->n_lines_ = this->n_lines_trg_ * this->n_lines_aux_;

   this->start_range_.assign(n_channels, 0);
   this->end_range_.assign(end_range.begin(),end_range.end());

   this->n_samples_.assign(n_samples.begin(),n_samples.end());
   this->sampling_frequency_.assign(sampling_frequency.begin(),sampling_frequency.end());
   this->reduction_factor_.assign(reduction_factor.begin(),reduction_factor.end());

   this->tag_.resize(this->n_channels_);
   for (i=0; i<this->n_channels_; i++)
   {
      this->tag_[i].resize(this->n_lines_aux_);
      for (j=0; j<this->n_lines_aux_; j++)
      {
         this->tag_[i][j].scan_data.position = -1;
         for (k=0; k<FAT_MAX_N_HW_GATES; k++)
         {
            this->tag_[i][j].scan_hw_gate.position_peak_ad_value[k] = -1;
            this->tag_[i][j].scan_hw_gate.position_position_sample[k] = -1;
            this->tag_[i][j].scan_hw_gate.position_start_sample[k] = -1;
            this->tag_[i][j].scan_hw_gate.position_alarm[k] = -1;
         }
         for (k=0; k<FAT_MAX_N_ENCODERS; k++)
            this->tag_[i][j].scan_encoder.position[k] = -1;
      }
   }

   this->acquiring_file_ = acquiring_file;
   this->writable_ = false;
   this->readable_ = false;

   if ((error_ = OpenEmpty()) < 0)
      throw RLOG(error_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v3::C_FAT_v3 (char *file)
{
   this->error_ = 0;
   this->write_end_ = false;
   this->file_v1_ = NULL;
   this->file_v2_ = NULL;
   this->file_ = file;
   this->handle_ = NULL;
   this->acquiring_file_ = false;
   this->writable_ = false;
   this->readable_ = false;
   if ((error_ = OpenRD()) < 0)
      {RLOG(error_);}
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v3::~C_FAT_v3()
{
   if (this->handle_ != NULL)
   {
      fflush(this->handle_);
      fclose(this->handle_);
      this->handle_ = NULL;
   }
   if (this->file_v1_ != NULL) delete file_v1_;
   if (this->file_v2_ != NULL) delete file_v2_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void C_FAT_v3::Close(void)
{
   if (file_v1_ != NULL) file_v1_->Close();
   if (file_v2_ != NULL) file_v2_->Close();
   if (this->handle_ != NULL)
   {
      fflush(this->handle_);
      fclose(this->handle_);
      this->handle_ = NULL;
   }
   this->handle_ = NULL;
   this->n_samples_.clear();
   this->tag_.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::ReadData (fpos_t file_position)
{
unsigned char data;
unsigned long data_size;
//time_t fh;
char str[255];
char d[255];
int k;//, result;
unsigned long i, j;

   if (this->handle_ == NULL)
      return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

   fsetpos(this->handle_, &file_position);

// _____________________________________________________________________________
// ----- DATE, TIME

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((char*)d,data_size,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Data Config

// Acquisition Type
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&this->type_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
   if (this->type_ < 0 || this->type_ > 1) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Channels Number
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&this->n_channels_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
   if (this->n_channels_ <= 0 || this->n_channels_ > 32)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   n_samples_.resize(this->n_channels_);
   sampling_frequency_.resize(this->n_channels_);
   reduction_factor_.resize(this->n_channels_);
   start_range_.resize(this->n_channels_);
   end_range_.resize(this->n_channels_);

// Samples Number
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(unsigned long)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((unsigned long*)&this->n_samples_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Sampling Frequency
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->sampling_frequency_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Reduction Factor
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(unsigned short)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((unsigned short*)&this->reduction_factor_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Start Range
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->start_range_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// End Range
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->end_range_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Trigger Lines Number
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(unsigned long)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((unsigned long*)&this->n_lines_trg_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Trigger Length
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->length_trg_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Trigger Resolution
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->resolution_trg_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Auxiliar Lines Number
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(unsigned long)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((unsigned long*)&this->n_lines_aux_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Auxiliar Length
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->length_aux_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Auxiliar Resolution
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->resolution_aux_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (this->type_ == FATCFG_v3_TypeMultipleBScan)
   {
      x_entry_point_.resize(this->n_channels_);
      y_entry_point_.resize(this->n_channels_);
      z_entry_point_.resize(this->n_channels_);
      angle_entry_point_.resize(this->n_channels_);
// X Entry Point
      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&this->x_entry_point_,data_size,1,this->handle_) != 1)
         return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Y Entry Point
      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&this->y_entry_point_,data_size,1,this->handle_) != 1)
         return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Z Entry Point
      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&this->z_entry_point_,data_size,1,this->handle_) != 1)
         return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Angle Entry Point
      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&this->angle_entry_point_,data_size,1,this->handle_) != 1)
         return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);
   }
// _____________________________________________________________________________
// ----- FAT Data

	if (fread((char*)str,FATCFG_v3_SIZE+1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(TTAG_v3)) return ELOG(charEUT_FILE,EUT_FILE);

   this->tag_.resize(this->n_channels_);
   for (i=0; i<(unsigned long)this->n_channels_; i++)
   {
      this->tag_[i].resize(this->n_lines_aux_);
      for (j=0; j<this->n_lines_aux_; j++)
      {
         this->tag_[i][j].scan_data.position = -1;
         for (k=0; k<FAT_MAX_N_HW_GATES; k++)
         {
            this->tag_[i][j].scan_hw_gate.position_peak_ad_value[k] = -1;
            this->tag_[i][j].scan_hw_gate.position_position_sample[k] = -1;
            this->tag_[i][j].scan_hw_gate.position_start_sample[k] = -1;
            this->tag_[i][j].scan_hw_gate.position_alarm[k] = -1;
         }
         for (k=0; k<FAT_MAX_N_ENCODERS; k++)
            this->tag_[i][j].scan_encoder.position[k] = -1;
      }
   }

   for (i=0; i<this->n_lines_aux_; i++)
   {
      for (j=0; j<(unsigned long)this->n_channels_; j++)
      {
         if (fread((TTAG_v3*)&this->tag_[j][i], data_size, 1, this->handle_) != 1)
            return ELOG(charEUT_FILE,EUT_FILE);
      }
   }

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- End Scan Data File Position

	if (fread((char*)str,FATCFG_v3_SIZE+1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((fpos_t*)&this->tag_end_file_,sizeof(fpos_t),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (this->tag_end_file_ == 0)
      fgetpos(this->handle_, &this->tag_end_file_);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::ReadDataConfig (void)
{
char version[255];
int result;
fpos_t file_position;

   if (this->handle_ == NULL)
      return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

   if ((result = FAT_GetFileFormatVersion_v3 (  this->handle_,
                                                FATCFG_v3_ACQ,
                                                FATCFG_v3_ACQ_SIZE,
                                                FATCFG_v3_VERSION_SIZE,
                                                version,
                                                &file_position)) < 0)
      return RLOG(result);

   switch (version[FATCFG_v3_VERSION_Version])
   {
   case '1':
      Close();
      if ((file_v1_ = new C_FAT_v1(this->file_)) != NULL)
      {
         if ((result = file_v1_->GetError()) < 0)
         {
            delete file_v1_;
            file_v1_ = NULL;
            return RLOG(result);
         }
      }
      else return ELOG(charEUT_FILE,EUT_FILE);
      break;
   case '2':
      Close();
      if ((file_v2_ = new C_FAT_v2(this->file_)) != NULL)
      {
         if ((result = file_v2_->GetError()) < 0)
         {
            delete file_v2_;
            file_v2_ = NULL;
            return RLOG(result);
         }
      }
      else return ELOG(charEUT_FILE,EUT_FILE);
      break;
   default:
      if ((result = ReadData(file_position)) < 0) return RLOG(result);
      break;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::OpenRD (void)
{
int result;

   if (this->handle_ != NULL)
   {
      fclose(this->handle_);
      this->handle_ = NULL;
   }
   if ((this->handle_ = fopen(this->file_,"rb")) == NULL)
      return ELOG(charEUT_FILE, EUT_FILE);
   this->writable_ = false;
   this->readable_ = true;

   if ((result = ReadDataConfig()) < 0)
      return RLOG(result);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::OpenWR (void)
{
int result;

   if (this->handle_ != NULL)
   {
      fclose(this->handle_);
      this->handle_ = NULL;
   }
   if ((this->handle_ = fopen(this->file_,"r+ab")) == NULL)
      return ELOG(charEUT_FILE, EUT_FILE);
   this->writable_ = true;
   this->readable_ = true;

   if ((result = ReadDataConfig()) < 0)
      return RLOG(result);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::OpenEmpty (void)
{
unsigned char data;
unsigned long i, data_size;
time_t fh;
char str[255];
int j;
TTAG_v3 tag;
fpos_t file_position;

   if (this->handle_ != NULL)
   {
      fclose(this->handle_);
      this->handle_ = NULL;
   }
   if ((this->handle_ = fopen(this->file_,"w+b")) == NULL)
      return ELOG(charEUT_FILE, EUT_FILE);
   this->writable_ = true;
   this->readable_ = true;

// _____________________________________________________________________________
// ----- Configuration File Start

	data = FATCFG_v3_iCFG;
	fwrite((char*)&data,1,1,this->handle_);
   fwrite((char*)FATCFG_v3_ACQ,FATCFG_v3_ACQ_SIZE+1,1,this->handle_);

// _____________________________________________________________________________
// ----- Configuration File Version

	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   strcpy(str,(char*)FATCFG_v3_VERSION);
	fwrite((char*)str,FATCFG_v3_VERSION_SIZE+1,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, FATCFG_v3_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = (unsigned long)strlen(str)+1;
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((char*)&str,data_size,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// _____________________________________________________________________________
// ----- Data Config

// Acquisition Type
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(int);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((int*)&this->type_,data_size,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Channels Number
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(int);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((int*)&this->n_channels_,data_size,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Samples Number
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(unsigned long);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((unsigned long*)&this->n_samples_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Sampling Frequency
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((float*)&this->sampling_frequency_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Reduction Factor
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(unsigned short);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((unsigned short*)&this->reduction_factor_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Start Range
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((float*)&this->start_range_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// End Range
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((float*)&this->end_range_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Trigger Lines Number
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(unsigned long);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((unsigned long*)&this->n_lines_trg_,data_size,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Trigger Length
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((float*)&this->length_trg_,data_size,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Trigger Resolution
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((float*)&this->resolution_trg_,data_size,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Auxiliar Lines Number
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(unsigned long);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((unsigned long*)&this->n_lines_aux_,data_size,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Auxiliar Length
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((float*)&this->length_aux_,data_size,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Auxiliar Resolution
	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((float*)&this->resolution_aux_,data_size,1,this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   if (this->type_ == FATCFG_v3_TypeMultipleBScan)
   {
// X Entry Point
      data = FATCFG_v3_iCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

      data_size = sizeof(float);
      fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
      fwrite((float*)&this->x_entry_point_,data_size,1,this->handle_);

      data = FATCFG_v3_fCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

// Y Entry Point
      data = FATCFG_v3_iCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

      data_size = sizeof(float);
      fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
      fwrite((float*)&this->y_entry_point_,data_size,1,this->handle_);

      data = FATCFG_v3_fCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

// Z Entry Point
      data = FATCFG_v3_iCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

      data_size = sizeof(float);
      fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
      fwrite((float*)&this->z_entry_point_,data_size,1,this->handle_);

      data = FATCFG_v3_fCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

// Angle Entry Point
      data = FATCFG_v3_iCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

      data_size = sizeof(float);
      fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
      fwrite((float*)&this->angle_entry_point_,data_size,1,this->handle_);

      data = FATCFG_v3_fCAMPO;
      fwrite((char*)&data,1,1,this->handle_);
   }

// _____________________________________________________________________________
// ----- FAT Data

   fwrite((char*)FATCFG,FATCFG_v3_SIZE+1,1,this->handle_);

	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(TTAG_v3);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);

   tag_position_.resize(this->n_channels_);
   for (i=0; i<(unsigned long)this->n_channels_; i++)
      tag_position_[i].resize(this->n_lines_aux_);

   // Scan data
   tag.scan_data.position = -1;
   tag.scan_data.size_data = 0;
   tag.scan_data.n_samples = 0;
   tag.scan_data.n_ascan = 0;
   tag.scan_data.n_bscan = 0;
   tag.scan_data.n_data = 0;

   // HW Gates
   for (i=0; i<FAT_MAX_N_HW_GATES; i++) tag.scan_hw_gate.position_peak_ad_value[i] = -1;
   for (i=0; i<FAT_MAX_N_HW_GATES; i++) tag.scan_hw_gate.position_position_sample[i] = -1;
   for (i=0; i<FAT_MAX_N_HW_GATES; i++) tag.scan_hw_gate.position_start_sample[i] = -1;
   for (i=0; i<FAT_MAX_N_HW_GATES; i++) tag.scan_hw_gate.position_alarm[i] = -1;
   tag.scan_hw_gate.n_gates = 0;
   tag.scan_hw_gate.size_data_peak_ad_value = 0;
   tag.scan_hw_gate.size_data_position_sample = 0;
   tag.scan_hw_gate.size_data_start_sample = 0;
   tag.scan_hw_gate.size_data_alarm = 0;
   for (i=0; i<FAT_MAX_N_HW_GATES; i++) tag.scan_hw_gate.n_data_peak_ad_value[i] = 0;
   for (i=0; i<FAT_MAX_N_HW_GATES; i++) tag.scan_hw_gate.n_data_position_sample[i] = 0;
   for (i=0; i<FAT_MAX_N_HW_GATES; i++) tag.scan_hw_gate.n_data_start_sample[i] = 0;
   for (i=0; i<FAT_MAX_N_HW_GATES; i++) tag.scan_hw_gate.n_data_alarm[i] = 0;

   // Encoders
   for (i=0; i<FAT_MAX_N_ENCODERS; i++) tag.scan_encoder.position[i] = -1;
   tag.scan_encoder.n_encoders = 0;
   tag.scan_encoder.size_data = 0;
   for (i=0; i<FAT_MAX_N_ENCODERS; i++) tag.scan_encoder.n_data[i] = 0;

   // Counter
   tag.scan_counter.position = -1;
   tag.scan_counter.size_data = 0;
   tag.scan_counter.n_data = 0;

   for (i=0; i<this->n_lines_aux_; i++)
   {
      for (j=0; j<this->n_channels_; j++)
      {
         fgetpos(this->handle_, &this->tag_position_[j][i]);
	      fwrite((TTAG_v3*)&tag, sizeof(TTAG_v3), 1, this->handle_);
      }
   }

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// _____________________________________________________________________________
// ----- End Scan Data File Position

   fwrite((char*)FATCFG,FATCFG_v3_SIZE+1,1,this->handle_);

	data = FATCFG_v3_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   file_position = 0;
   fgetpos(this->handle_, &this->tag_end_file_);
   fwrite((fpos_t*)&file_position, sizeof(fpos_t), 1, this->handle_);

	data = FATCFG_v3_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::Write (   short int *data,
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
                     unsigned long n_bscan)
{
int i, result, n_hw_gates, n_encoders;
fpos_t position;
unsigned long ind, size_data;

   if (this->write_end_) return EUT_NONE;
   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (ch >= this->n_samples_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if ((unsigned long)line >= this->n_lines_aux_) return ELOG(charEUT_RANGE, EUT_RANGE);

   if (this->handle_ != NULL)
   {
      if (!this->writable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

   if (ch < this->tag_.size())
   {
      if (line < this->tag_[ch].size())
      {
// TAG --> (Scan Data)
         this->tag_[ch][line].scan_data.size_data = sizeof(short int);
         if (data != NULL)
         {
            this->tag_[ch][line].scan_data.n_samples = this->n_samples_[ch];
            this->tag_[ch][line].scan_data.n_ascan = n_ascan;
            this->tag_[ch][line].scan_data.n_data = n_data;
            this->tag_[ch][line].scan_data.n_bscan = n_bscan;
         }
         else
         {
            this->tag_[ch][line].scan_data.n_samples = 0;
            this->tag_[ch][line].scan_data.n_ascan = 0;
            this->tag_[ch][line].scan_data.n_data = 0;
            this->tag_[ch][line].scan_data.n_bscan = 0;
         }

// TAG --> (Scan Gate)
         n_hw_gates = (int)hw_gate.size();
         if (n_hw_gates >= FAT_MAX_N_HW_GATES) n_hw_gates = FAT_MAX_N_HW_GATES - 1;
         this->tag_[ch][line].scan_hw_gate.n_gates = n_hw_gates;
         this->tag_[ch][line].scan_hw_gate.size_data_peak_ad_value = sizeof(short int);
         this->tag_[ch][line].scan_hw_gate.size_data_position_sample = sizeof(short int);
         this->tag_[ch][line].scan_hw_gate.size_data_start_sample = sizeof(unsigned short);
         this->tag_[ch][line].scan_hw_gate.size_data_alarm = sizeof(unsigned short);
         for (i=0; i<n_hw_gates && i<FAT_MAX_N_HW_GATES; i++)
         {
            if (hw_gate[i].peak_ad_value != NULL)
               this->tag_[ch][line].scan_hw_gate.n_data_peak_ad_value[i] = n_data_gate;
            else
               this->tag_[ch][line].scan_hw_gate.n_data_peak_ad_value[i] = 0;
            if (hw_gate[i].position_sample != NULL)
               this->tag_[ch][line].scan_hw_gate.n_data_position_sample[i] = n_data_gate;
            else
               this->tag_[ch][line].scan_hw_gate.n_data_position_sample[i] = 0;
            if (hw_gate[i].start_sample != NULL)
               this->tag_[ch][line].scan_hw_gate.n_data_start_sample[i] = n_data_gate;
            else
               this->tag_[ch][line].scan_hw_gate.n_data_start_sample[i] = 0;
            if (hw_gate[i].alarm != NULL)
               this->tag_[ch][line].scan_hw_gate.n_data_alarm[i] = n_data_gate;
            else
               this->tag_[ch][line].scan_hw_gate.n_data_alarm[i] = 0;
         }

// TAG --> (Scan Encoder)
         n_encoders = (int)encoder.size();
         if (n_encoders >= FAT_MAX_N_ENCODERS) n_encoders = FAT_MAX_N_ENCODERS - 1;
         this->tag_[ch][line].scan_encoder.n_encoders = n_encoders;
         this->tag_[ch][line].scan_encoder.size_data = sizeof(unsigned long);
         for (i=0; i<n_encoders; i++)
         {
            if (encoder[i] != NULL)
               this->tag_[ch][line].scan_encoder.n_data[i] = n_data_encoder;
            else
               this->tag_[ch][line].scan_encoder.n_data[i] = 0;
         }

// TAG --> (Scan Counter)
         this->tag_[ch][line].scan_counter.size_data = sizeof(unsigned long);
         if (counter != NULL)
            this->tag_[ch][line].scan_counter.n_data = n_data_counter;
         else
            this->tag_[ch][line].scan_counter.n_data = 0;

// TAG --> (Scan Time Stamp)
         this->tag_[ch][line].scan_time_stamp.size_data = sizeof(unsigned long);
         if (counter != NULL)
            this->tag_[ch][line].scan_time_stamp.n_data = n_data_time_stamp;
         else
            this->tag_[ch][line].scan_time_stamp.n_data = 0;

// TAG --> (Scan Status)
         this->tag_[ch][line].scan_status.size_data = sizeof(unsigned long);
         if (counter != NULL)
            this->tag_[ch][line].scan_status.n_data = n_data_status;
         else
            this->tag_[ch][line].scan_status.n_data = 0;

// TAG --> (Scan Control)
         this->tag_[ch][line].scan_control.size_data = sizeof(unsigned long);
         if (counter != NULL)
            this->tag_[ch][line].scan_control.n_data = n_data_control;
         else
            this->tag_[ch][line].scan_control.n_data = 0;

// DATA -> (Scan Data) Escribe los datos del B-Scan
         size_data = sizeof(short int);
         if (data != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_data.position = position;
            fwrite((short int *)data, size_data, n_data, this->handle_);
         }
         else this->tag_[ch][line].scan_data.position = -1;

// DATA -> (Scan gate) Escribe los datos de las puertas hardware
         if (n_hw_gates > 0)
         {
            ind = line * n_ascan * n_bscan;
            for (i=0; i<n_hw_gates; i++)
            {
               size_data = sizeof(short int);
               if (hw_gate[i].peak_ad_value != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_hw_gate.position_peak_ad_value[i] = position;
                  fwrite((short int *)&hw_gate[i].peak_ad_value[ind], size_data, n_data_gate, this->handle_);
               }
               else this->tag_[ch][line].scan_hw_gate.position_peak_ad_value[i] = -1;

               if (hw_gate[i].position_sample != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_hw_gate.position_position_sample[i] = position;
                  fwrite((short int *)&hw_gate[i].position_sample[ind], size_data, n_data_gate, this->handle_);
               }
               else this->tag_[ch][line].scan_hw_gate.position_position_sample[i] = -1;

               size_data = sizeof(unsigned short);
               if (hw_gate[i].start_sample != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_hw_gate.position_start_sample[i] = position;
                  fwrite((unsigned short *)&hw_gate[i].start_sample[ind], size_data, n_data_gate, this->handle_);
               }
               else this->tag_[ch][line].scan_hw_gate.position_start_sample[i] = -1;

               if (hw_gate[i].alarm != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_hw_gate.position_alarm[i] = position;
                  fwrite((unsigned short *)&hw_gate[i].alarm[ind], size_data, n_data_gate, this->handle_);
               }
               else this->tag_[ch][line].scan_hw_gate.position_alarm[i] = -1;
            }
         }

// DATA -> (Scan Encoder) Escribe los datos de los encoders
         size_data = sizeof(unsigned long);
         if (n_encoders > 0)
         {
            for (i=0; i<n_encoders && FAT_MAX_N_ENCODERS; i++)
            {
               if (encoder[i] != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_encoder.position[i] = position;
                  fwrite((unsigned long *)encoder[i], size_data, n_data_encoder, this->handle_);
               }
               else this->tag_[ch][line].scan_encoder.position[i] = -1;
            }
         }

// DATA -> (Scan Counter) Escribe los datos del contador de tramas
         size_data = sizeof(unsigned short);
         if (counter != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_counter.position = position;
            fwrite((unsigned short *)counter, size_data, n_data_counter, this->handle_);
         }
         else this->tag_[ch][line].scan_counter.position = -1;

// DATA -> (Scan Time Stamp) Escribe los datos del time_stamp
         size_data = sizeof(unsigned long);
         if (counter != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_time_stamp.position = position;
            fwrite((unsigned long *)time_stamp, size_data, n_data_time_stamp, this->handle_);
         }
         else this->tag_[ch][line].scan_time_stamp.position = -1;

// DATA -> (Scan Status) Escribe los datos de la palabra de estado
         size_data = sizeof(unsigned long);
         if (counter != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_status.position = position;
            fwrite((unsigned long *)status, size_data, n_data_status, this->handle_);
         }
         else this->tag_[ch][line].scan_status.position = -1;

// DATA -> (Scan Control) Escribe los datos de la palabra de control
         size_data = sizeof(unsigned short);
         if (counter != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_status.position = position;
            fwrite((unsigned short *)status, size_data, n_data_status, this->handle_);
         }
         else this->tag_[ch][line].scan_status.position = -1;

// TAG -> Escribe los datos de la estructura TTAG_v3

         fgetpos(this->handle_, &position);
         fsetpos(this->handle_, &this->tag_position_[ch][line]);
         fwrite((TTAG_v3 *)&this->tag_[ch][line], sizeof(TTAG_v3), 1, this->handle_);
         fsetpos(this->handle_, &position);

         fgetpos(this->handle_, &position);
         fsetpos(this->handle_, &this->tag_end_file_);
         fwrite((fpos_t *)&position, sizeof(fpos_t), 1, this->handle_);
         fsetpos(this->handle_, &position);
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::Write (   short int *data,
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
                     unsigned long n_bscan)
{
int i, result, n_hw_gates, n_encoders;
fpos_t position;
unsigned long ind, size_data;

   if (this->write_end_) return EUT_NONE;
   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (ch >= this->n_samples_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if ((unsigned long)line >= this->n_lines_aux_) return ELOG(charEUT_RANGE, EUT_RANGE);

   if (this->handle_ != NULL)
   {
      if (!this->writable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

   if (ch < this->tag_.size())
   {
      if (line < this->tag_[ch].size())
      {
// TAG --> (Scan Data)
         this->tag_[ch][line].scan_data.size_data = sizeof(short int);
         if (data != NULL)
         {
            this->tag_[ch][line].scan_data.n_samples = this->n_samples_[ch];
            this->tag_[ch][line].scan_data.n_ascan = n_ascan;
            this->tag_[ch][line].scan_data.n_data = n_data;
            this->tag_[ch][line].scan_data.n_bscan = n_bscan;
         }
         else
         {
            this->tag_[ch][line].scan_data.n_samples = 0;
            this->tag_[ch][line].scan_data.n_ascan = 0;
            this->tag_[ch][line].scan_data.n_data = 0;
            this->tag_[ch][line].scan_data.n_bscan = 0;
         }

// TAG --> (Scan Gate)
         n_hw_gates = (int)hw_gate.size();
         if (n_hw_gates >= FAT_MAX_N_HW_GATES) n_hw_gates = FAT_MAX_N_HW_GATES - 1;
         this->tag_[ch][line].scan_hw_gate.n_gates = n_hw_gates;
         this->tag_[ch][line].scan_hw_gate.size_data_peak_ad_value = sizeof(short int);
         this->tag_[ch][line].scan_hw_gate.size_data_position_sample = sizeof(short int);
         this->tag_[ch][line].scan_hw_gate.size_data_start_sample = sizeof(unsigned short);
         this->tag_[ch][line].scan_hw_gate.size_data_alarm = sizeof(unsigned short);
         for (i=0; i<n_data_gate.size() && i<n_hw_gates && i<FAT_MAX_N_HW_GATES; i++)
         {
            if (hw_gate[i].peak_ad_value != NULL)
               this->tag_[ch][line].scan_hw_gate.n_data_peak_ad_value[i] = n_data_gate[i];
            else
               this->tag_[ch][line].scan_hw_gate.n_data_peak_ad_value[i] = 0;
            if (hw_gate[i].position_sample != NULL)
               this->tag_[ch][line].scan_hw_gate.n_data_position_sample[i] = n_data_gate[i];
            else
               this->tag_[ch][line].scan_hw_gate.n_data_position_sample[i] = 0;
            if (hw_gate[i].start_sample != NULL)
               this->tag_[ch][line].scan_hw_gate.n_data_start_sample[i] = n_data_gate[i];
            else
               this->tag_[ch][line].scan_hw_gate.n_data_start_sample[i] = 0;
            if (hw_gate[i].alarm != NULL)
               this->tag_[ch][line].scan_hw_gate.n_data_alarm[i] = n_data_gate[i];
            else
               this->tag_[ch][line].scan_hw_gate.n_data_alarm[i] = 0;
         }

// TAG --> (Scan Encoder)
         n_encoders = (int)encoder.size();
         if (n_encoders >= FAT_MAX_N_ENCODERS) n_encoders = FAT_MAX_N_ENCODERS - 1;
         this->tag_[ch][line].scan_encoder.n_encoders = n_encoders;
         this->tag_[ch][line].scan_encoder.size_data = sizeof(unsigned long);
         for (i=0; i<n_encoders; i++)
         {
            if (encoder[i] != NULL)
               this->tag_[ch][line].scan_encoder.n_data[i] = n_data_encoder;
            else
               this->tag_[ch][line].scan_encoder.n_data[i] = 0;
         }

// TAG --> (Scan Counter)
         this->tag_[ch][line].scan_counter.size_data = sizeof(unsigned long);
         if (counter != NULL)
            this->tag_[ch][line].scan_counter.n_data = n_data_counter;
         else
            this->tag_[ch][line].scan_counter.n_data = 0;

// TAG --> (Scan Time Stamp)
         this->tag_[ch][line].scan_time_stamp.size_data = sizeof(unsigned long);
         if (counter != NULL)
            this->tag_[ch][line].scan_time_stamp.n_data = n_data_time_stamp;
         else
            this->tag_[ch][line].scan_time_stamp.n_data = 0;

// TAG --> (Scan Status)
         this->tag_[ch][line].scan_status.size_data = sizeof(unsigned long);
         if (counter != NULL)
            this->tag_[ch][line].scan_status.n_data = n_data_status;
         else
            this->tag_[ch][line].scan_status.n_data = 0;

// TAG --> (Scan Control)
         this->tag_[ch][line].scan_control.size_data = sizeof(unsigned long);
         if (counter != NULL)
            this->tag_[ch][line].scan_control.n_data = n_data_control;
         else
            this->tag_[ch][line].scan_control.n_data = 0;

// DATA -> (Scan Data) Escribe los datos del B-Scan
         size_data = sizeof(short int);
         if (data != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_data.position = position;
            fwrite((short int *)data, size_data, n_data, this->handle_);
         }
         else this->tag_[ch][line].scan_data.position = -1;

// DATA -> (Scan gate) Escribe los datos de las puertas hardware
         if (n_hw_gates > 0)
         {
            ind = line * n_ascan * n_bscan;
            for (i=0; i<n_data_gate.size() && i<n_hw_gates; i++)
            {
               size_data = sizeof(short int);
               if (hw_gate[i].peak_ad_value != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_hw_gate.position_peak_ad_value[i] = position;
                  fwrite((short int *)&hw_gate[i].peak_ad_value[ind], size_data, n_data_gate[i], this->handle_);
               }
               else this->tag_[ch][line].scan_hw_gate.position_peak_ad_value[i] = -1;

               if (hw_gate[i].position_sample != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_hw_gate.position_position_sample[i] = position;
                  fwrite((short int *)&hw_gate[i].position_sample[ind], size_data, n_data_gate[i], this->handle_);
               }
               else this->tag_[ch][line].scan_hw_gate.position_position_sample[i] = -1;

               size_data = sizeof(unsigned short);
               if (hw_gate[i].start_sample != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_hw_gate.position_start_sample[i] = position;
                  fwrite((unsigned short *)&hw_gate[i].start_sample[ind], size_data, n_data_gate[i], this->handle_);
               }
               else this->tag_[ch][line].scan_hw_gate.position_start_sample[i] = -1;

               if (hw_gate[i].alarm != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_hw_gate.position_alarm[i] = position;
                  fwrite((unsigned short *)&hw_gate[i].alarm[ind], size_data, n_data_gate[i], this->handle_);
               }
               else this->tag_[ch][line].scan_hw_gate.position_alarm[i] = -1;
            }
         }

// DATA -> (Scan Encoder) Escribe los datos de los encoders
         size_data = sizeof(unsigned long);
         if (n_encoders > 0)
         {
            for (i=0; i<n_encoders && FAT_MAX_N_ENCODERS; i++)
            {
               if (encoder[i] != NULL)
               {
                  fgetpos(this->handle_, &position);
                  this->tag_[ch][line].scan_encoder.position[i] = position;
                  fwrite((unsigned long *)encoder[i], size_data, n_data_encoder, this->handle_);
               }
               else this->tag_[ch][line].scan_encoder.position[i] = -1;
            }
         }

// DATA -> (Scan Counter) Escribe los datos del contador de tramas
         size_data = sizeof(unsigned short);
         if (counter != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_counter.position = position;
            fwrite((unsigned short *)counter, size_data, n_data_counter, this->handle_);
         }
         else this->tag_[ch][line].scan_counter.position = -1;

// DATA -> (Scan Time Stamp) Escribe los datos del time_stamp
         size_data = sizeof(unsigned long);
         if (counter != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_time_stamp.position = position;
            fwrite((unsigned long *)time_stamp, size_data, n_data_time_stamp, this->handle_);
         }
         else this->tag_[ch][line].scan_time_stamp.position = -1;

// DATA -> (Scan Status) Escribe los datos de la palabra de estado
         size_data = sizeof(unsigned long);
         if (counter != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_status.position = position;
            fwrite((unsigned long *)status, size_data, n_data_status, this->handle_);
         }
         else this->tag_[ch][line].scan_status.position = -1;

// DATA -> (Scan Control) Escribe los datos de la palabra de control
         size_data = sizeof(unsigned short);
         if (counter != NULL)
         {
            fgetpos(this->handle_, &position);
            this->tag_[ch][line].scan_status.position = position;
            fwrite((unsigned short *)status, size_data, n_data_status, this->handle_);
         }
         else this->tag_[ch][line].scan_status.position = -1;

// TAG -> Escribe los datos de la estructura TTAG_v3

         fgetpos(this->handle_, &position);
         fsetpos(this->handle_, &this->tag_position_[ch][line]);
         fwrite((TTAG_v3 *)&this->tag_[ch][line], sizeof(TTAG_v3), 1, this->handle_);
         fsetpos(this->handle_, &position);

         fgetpos(this->handle_, &position);
         fsetpos(this->handle_, &this->tag_end_file_);
         fwrite((fpos_t *)&position, sizeof(fpos_t), 1, this->handle_);
         fsetpos(this->handle_, &position);
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::ReadBScan (short int *data, unsigned long n_data, int ch, int line)
{
int result;
fpos_t position;
unsigned long size_data, n_data_out;

   if (file_v1_ != NULL) return file_v1_->ReadBScan(data, n_data, ch, line);
   if (file_v2_ != NULL) return file_v2_->ReadBScan(data, n_data, ch, line);
   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

   if (line < this->tag_[ch].size())
   {
      position = this->tag_[ch][line].scan_data.position;
      size_data = this->tag_[ch][line].scan_data.size_data;
      n_data_out = this->tag_[ch][line].scan_data.n_data;
      if (position < 0)
      {
         memset(data, 0, n_data * sizeof((*data)));
         return EUT_NONE;
      }

      if (n_data_out > n_data)
         return ELOG(charEUT_RANGE, EUT_RANGE);
      if (size_data != sizeof((*data)))
         return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

      fsetpos(this->handle_, &position);
      if (fread((short int*)data, size_data, n_data_out, this->handle_) != n_data_out)
         return ELOG(charEUT_FILE,EUT_FILE);
      return n_data_out;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::ReadEncoder (   long *data,
                           unsigned long n_data,
                           int id_encoder,
                           int ch,
                           int line)
{
int result;
fpos_t position;
unsigned long size_data, n_data_out = 0;

   if (file_v2_ != NULL)
      return file_v2_->ReadEncoder ( data,
                                    n_data,
                                    id_encoder,
                                    ch,
                                    line);

   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

   if (line < this->tag_[ch].size() && id_encoder < FAT_MAX_N_ENCODERS)
   {
      position = this->tag_[ch][line].scan_encoder.position[id_encoder];
      size_data = this->tag_[ch][line].scan_encoder.size_data;
      n_data_out = this->tag_[ch][line].scan_encoder.n_data[id_encoder];
      if (position < 0)
      {
         memset(data, 0, n_data * sizeof((*data)));
         return EUT_NONE;
      }

      if (n_data_out > n_data)
         return ELOG(charEUT_RANGE, EUT_RANGE);
      if (size_data != sizeof((*data)))
         return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

      fsetpos(this->handle_, &position);
      if (fread((long*)data, size_data, n_data_out, this->handle_) != n_data_out)
         return ELOG(charEUT_FILE,EUT_FILE);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::ReadHWGate ( 	short int *peak_ad_value,
                           short int *position_sample,
                           unsigned short *start_sample,
                           unsigned short *alarm,
                           unsigned long n_data,
                           int id_gate,
                           int ch,
                           int line)
{
int result;
fpos_t position;
unsigned long size_data, n_data_out = 0;

   if (file_v2_ != NULL)
      return file_v2_->ReadHWGate ( peak_ad_value,
                                    position_sample,
                                    start_sample,
                                    alarm,
                                    n_data,
                                    id_gate,
                                    ch,
                                    line);

   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

   if (line < this->tag_[ch].size() && id_gate < FAT_MAX_N_HW_GATES)
   {
      if (peak_ad_value != NULL)
      {
         position = this->tag_[ch][line].scan_hw_gate.position_peak_ad_value[id_gate];
         size_data = this->tag_[ch][line].scan_hw_gate.size_data_peak_ad_value;
         n_data_out = this->tag_[ch][line].scan_hw_gate.n_data_peak_ad_value[id_gate];
         if (position < 0)
         {
            memset(peak_ad_value, 0, n_data * sizeof((*peak_ad_value)));
            return EUT_NONE;
         }

         if (n_data_out > n_data)
            return ELOG(charEUT_RANGE, EUT_RANGE);
         if (size_data != sizeof((*peak_ad_value)))
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         fsetpos(this->handle_, &position);
         if (fread((short int *)peak_ad_value, size_data, n_data_out, this->handle_) != n_data_out)
            return ELOG(charEUT_FILE,EUT_FILE);
      }
      if (position_sample != NULL)
      {
         position = this->tag_[ch][line].scan_hw_gate.position_position_sample[id_gate];
         size_data = this->tag_[ch][line].scan_hw_gate.size_data_position_sample;
         n_data_out = this->tag_[ch][line].scan_hw_gate.n_data_position_sample[id_gate];
         if (position < 0)
         {
            memset(position_sample, 0, n_data * sizeof((*position_sample)));
            return EUT_NONE;
         }

         if (n_data_out > n_data)
            return ELOG(charEUT_RANGE, EUT_RANGE);
         if (size_data != sizeof((*position_sample)))
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         fsetpos(this->handle_, &position);
         if (fread((short int *)position_sample, size_data, n_data_out, this->handle_) != n_data_out)
            return ELOG(charEUT_FILE,EUT_FILE);
      }
      if (start_sample != NULL)
      {
         position = this->tag_[ch][line].scan_hw_gate.position_start_sample[id_gate];
         size_data = this->tag_[ch][line].scan_hw_gate.size_data_start_sample;
         n_data_out = this->tag_[ch][line].scan_hw_gate.n_data_start_sample[id_gate];
         if (position < 0)
         {
            memset(start_sample, 0, n_data * sizeof((*start_sample)));
            return EUT_NONE;
         }

         if (n_data_out > n_data)
            return ELOG(charEUT_RANGE, EUT_RANGE);
         if (size_data != sizeof((*start_sample)))
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         fsetpos(this->handle_, &position);
         if (fread((unsigned short*)start_sample, size_data, n_data_out, this->handle_) != n_data_out)
            return ELOG(charEUT_FILE,EUT_FILE);
      }
      if (alarm != NULL)
      {
         position = this->tag_[ch][line].scan_hw_gate.position_alarm[id_gate];
         size_data = this->tag_[ch][line].scan_hw_gate.size_data_alarm;
         n_data_out = this->tag_[ch][line].scan_hw_gate.n_data_alarm[id_gate];
         if (position < 0)
         {
            memset(alarm, 0, n_data * sizeof((*alarm)));
            return EUT_NONE;
         }

			if (n_data_out > n_data)
				return ELOG(charEUT_RANGE, EUT_RANGE);
			if (size_data != sizeof((*alarm)))
				return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

			fsetpos(this->handle_, &position);
			if (fread((unsigned short*)alarm, size_data, n_data_out, this->handle_) != n_data_out)
				return ELOG(charEUT_FILE,EUT_FILE);
		}
	}
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::ReadStatus ( unsigned long *data,
								unsigned long n_data,
								int ch,
								int line_aux)
{
int result;
fpos_t position_data;
unsigned long size_data, n_data_rd;

   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

	if (line_aux < this->tag_[ch].size())
   {
		size_data = this->tag_[ch][line_aux].scan_status.size_data;
		n_data_rd = this->tag_[ch][line_aux].scan_status.n_data;

		if (data != NULL)
		{
			position_data = this->tag_[ch][line_aux].scan_status.position;
			if (position_data < 0 || size_data <= 0)
				memset(data, 0, n_data * sizeof(*data));
			else
			{
				if (size_data != sizeof((*data)))
					return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

				if (n_data_rd != n_data)
					return ELOG(charEUT_RANGE, EUT_RANGE);

				fsetpos(this->handle_, &position_data);
				if (fread((unsigned long*)data, size_data, n_data_rd, this->handle_) != n_data_rd)
					return ELOG(charEUT_FILE,EUT_FILE);
			}
		}
	}
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v3::GetAScan_DataNumber(int ch)
{
   if (file_v1_ != NULL) return file_v1_->GetAScanDataNumber(ch);
   if (file_v2_ != NULL) return file_v2_->GetAScan_DataNumber(ch);
   if (ch < n_samples_.size()) return n_samples_[ch];
   else return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v3::GetBScan_DataNumber (int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   if (file_v1_ != NULL) return file_v1_->GetBScanDataNumber(ch, line);
   if (file_v2_ != NULL) return file_v2_->GetBScan_DataNumber(ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }

   if (line < this->tag_[ch].size())
      n_data_out = this->tag_[ch][line].scan_data.n_data;
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v3::GetHWGatePeakADValue_DataNumber (int id_gate, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   if (file_v2_ != NULL) return file_v2_->GetHWGatePeakADValue_DataNumber(id_gate, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }

   if (line < this->tag_[ch].size() && id_gate < FAT_MAX_N_HW_GATES)
      n_data_out = this->tag_[ch][line].scan_hw_gate.n_data_peak_ad_value[id_gate];
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v3::GetHWGatePositionSample_DataNumber (int id_gate, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   if (file_v2_ != NULL) return file_v2_->GetHWGatePositionSample_DataNumber(id_gate, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }

   if (line < this->tag_[ch].size() && id_gate < FAT_MAX_N_HW_GATES)
      n_data_out = this->tag_[ch][line].scan_hw_gate.n_data_position_sample[id_gate];
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v3::GetHWGateStartSample_DataNumber (int id_gate, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   if (file_v2_ != NULL) return file_v2_->GetHWGateStartSample_DataNumber(id_gate, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }

   if (line < this->tag_[ch].size() && id_gate < FAT_MAX_N_HW_GATES)
      n_data_out = this->tag_[ch][line].scan_hw_gate.n_data_start_sample[id_gate];
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v3::GetHWGateAlarm_DataNumber (int id_gate, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   if (file_v2_ != NULL) return file_v2_->GetHWGateAlarm_DataNumber(id_gate, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }

   if (line < this->tag_[ch].size() && id_gate < FAT_MAX_N_HW_GATES)
      n_data_out = this->tag_[ch][line].scan_hw_gate.n_data_alarm[id_gate];
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v3::GetEncoder_DataNumber (int id_encoder, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   if (file_v2_ != NULL) return file_v2_->GetEncoder_DataNumber(id_encoder, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }

   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         this->handle_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }

   if (line < this->tag_[ch].size() && id_encoder < FAT_MAX_N_ENCODERS)
      n_data_out = this->tag_[ch][line].scan_encoder.n_data[id_encoder];
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
fpos_t C_FAT_v3::GetEndPosition(void)
{
   if (file_v1_ != NULL) return file_v1_->GetEndPosition();
   if (file_v2_ != NULL) return file_v2_->GetEndPosition();
   return tag_end_file_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::GetChannelsNumber(void)
{
   if (file_v1_ != NULL) return file_v1_->GetChannelsNumber();
   if (file_v2_ != NULL) return file_v2_->GetChannelsNumber();
   return n_channels_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v3::GetScanLinesTrigger(void)
{
   if (file_v1_ != NULL) return file_v1_->GetScanLinesTrigger();
   if (file_v2_ != NULL) return file_v2_->GetScanLinesTrigger();
   return n_lines_trg_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::GetTriggerLinesNumber (void)
{
   if (file_v1_ != NULL) return file_v1_->GetTriggerLinesNumber();
   if (file_v2_ != NULL) return file_v2_->GetTriggerLinesNumber();
   return this->n_lines_trg_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v3::GetAuxiliarLinesNumber (void)
{
   if (file_v2_ != NULL) return file_v2_->GetAuxiliarLinesNumber();
   return this->n_lines_aux_;
}

