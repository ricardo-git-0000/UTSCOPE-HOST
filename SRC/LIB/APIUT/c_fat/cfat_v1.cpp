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

#include "cfat_v1.h"
#include "ut_error_code.h"
#include "log.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ C_FAT class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v1::C_FAT_v1 ( char *file,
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
                     float resolution_aux)
{
int i, n_bscan;
unsigned long j;

   this->error_ = 0;
   if (  n_channels <= 0 ||
         n_channels != n_samples.size() ||
         n_channels != sampling_frequency.size() ||
         n_channels != reduction_factor.size() ||
         n_channels != start_range.size() ||
         n_channels != end_range.size())
   {
      error_ = ELOG(charEUT_RANGE, EUT_RANGE);
      throw error_;
   }

   n_bscan = (int)x_entry_point.size();
   if (  n_bscan == 0 ||
         n_bscan != y_entry_point.size() ||
         n_bscan != z_entry_point.size() ||
         n_bscan != angle_entry_point.size())
   {
      error_ = ELOG(charEUT_RANGE, EUT_RANGE);
      throw error_;
   }

   this->type_ = FATCFG_v1_TypeMultipleBScan;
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

   this->start_range_.assign(start_range.begin(),start_range.end());
   this->end_range_.assign(end_range.begin(),end_range.end());

   this->x_entry_point_.assign(x_entry_point.begin(),x_entry_point.end());
   this->y_entry_point_.assign(y_entry_point.begin(),y_entry_point.end());
   this->z_entry_point_.assign(z_entry_point.begin(),z_entry_point.end());
   this->angle_entry_point_.assign(angle_entry_point.begin(),angle_entry_point.end());

   this->n_samples_.assign(n_samples.begin(),n_samples.end());

   this->sampling_frequency_.assign(sampling_frequency.begin(),sampling_frequency.end());

   this->reduction_factor_.assign(reduction_factor.begin(),reduction_factor.end());

   this->tag_.resize(this->n_channels_);
   for (i=0; i<this->n_channels_; i++)
   {
      this->tag_[i].resize(this->n_lines_aux_);
      for (j=0; j<this->n_lines_aux_; j++)
         this->tag_[i][j].position = -1;
   }

   this->writable_ = false;
   this->readable_ = false;

   if ((error_ = OpenEmpty()) < 0)
      throw RLOG(error_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v1::C_FAT_v1 ( char *file,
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
               float resolution_aux)
{
int i;//, j;//, n_bscan;
unsigned long j;

   this->error_ = 0;
   if (  n_channels <= 0 ||
         n_channels != n_samples.size() ||
         n_channels != sampling_frequency.size() ||
         n_channels != reduction_factor.size() ||
         n_channels != end_range.size())
      throw ELOG(charEUT_RANGE, EUT_RANGE);

   this->type_ = FATCFG_v1_TypeSingleBScan;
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
         this->tag_[i][j].position = -1;
   }

//   this->index_position_wr_ = 0;
   this->writable_ = false;
   this->readable_ = false;

   if ((error_ = OpenEmpty()) < 0)
      throw RLOG(error_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v1::C_FAT_v1 (char *file)
{
   this->error_ = 0;
   this->file_ = file;
   this->handle_ = NULL;
   this->writable_ = false;
   this->readable_ = false;
   if ((error_ = OpenRD()) < 0)
      {RLOG(error_);}
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v1::~C_FAT_v1()
{
   if (this->handle_ != NULL)
   {
      fflush(this->handle_);
      fclose(this->handle_);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void C_FAT_v1::Close(void)
{
   if (this->handle_ != NULL)
   {
      fflush(this->handle_);
      fclose(this->handle_);
   }
   this->handle_ = NULL;
   this->n_samples_.clear();
   this->tag_.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v1::ReadDataConfig (void)
{
unsigned char data;
unsigned long data_size;
//time_t fh;
char str[255];
char d[255];
unsigned long i, j;

   if (this->handle_ == NULL)
      return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

// _____________________________________________________________________________
// ----- Configuration File Start

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCFG) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((char*)str,FATCFG_v1_ACQ_SIZE+1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG_v1_ACQ) != 0) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((char*)str,FATCFG_v1_VERSION_SIZE+1,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- DATE, TIME

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((char*)d,data_size,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Data Config

// Acquisition Type
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&this->type_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
   if (this->type_ < 0 || this->type_ > 1) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Channels Number
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&this->n_channels_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
   if (this->n_channels_ <= 0 || this->n_channels_ > 32)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   n_samples_.resize(this->n_channels_);
   sampling_frequency_.resize(this->n_channels_);
   reduction_factor_.resize(this->n_channels_);
   start_range_.resize(this->n_channels_);
   end_range_.resize(this->n_channels_);

// Samples Number
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(unsigned long)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((unsigned long*)&this->n_samples_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Sampling Frequency
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->sampling_frequency_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Reduction Factor
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(unsigned short)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((unsigned short*)&this->reduction_factor_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Start Range
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->start_range_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// End Range
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   this->n_samples_.resize(this->n_channels_);
	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->end_range_[0], data_size, this->n_channels_, this->handle_) != this->n_channels_)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Trigger Lines Number
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(unsigned long)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((unsigned long*)&this->n_lines_trg_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Trigger Length
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->length_trg_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Trigger Resolution
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->resolution_trg_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Auxiliar Lines Number
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(unsigned long)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((unsigned long*)&this->n_lines_aux_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Auxiliar Length
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->length_aux_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Auxiliar Resolution
   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&this->resolution_aux_,data_size,1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (this->type_ == FATCFG_v1_TypeMultipleBScan)
   {
      x_entry_point_.resize(this->n_channels_);
      y_entry_point_.resize(this->n_channels_);
      z_entry_point_.resize(this->n_channels_);
      angle_entry_point_.resize(this->n_channels_);
// X Entry Point
      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&this->x_entry_point_,data_size,1,this->handle_) != 1)
         return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Y Entry Point
      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&this->y_entry_point_,data_size,1,this->handle_) != 1)
         return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Z Entry Point
      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&this->z_entry_point_,data_size,1,this->handle_) != 1)
         return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Angle Entry Point
      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&this->angle_entry_point_,data_size,1,this->handle_) != 1)
         return ELOG(charEUT_FILE,EUT_FILE);

      if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);
   }
// _____________________________________________________________________________
// ----- FAT Data

	if (fread((char*)str,FATCFG_v1_SIZE+1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG_v1) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(TTAG_v1)) return ELOG(charEUT_FILE,EUT_FILE);

   this->tag_.resize(this->n_channels_);
   for (i=0; i<(unsigned long)this->n_channels_; i++)
   {
      this->tag_[i].resize(this->n_lines_aux_);
      for (j=0; j<this->n_lines_aux_; j++)
         this->tag_[i][j].position = -1;
   }

   for (i=0; i<this->n_lines_aux_; i++)
   {
      for (j=0; j<(unsigned long)this->n_channels_; j++)
      {
         if (fread((TTAG_v1*)&this->tag_[j][i], data_size, 1, this->handle_) != 1)
            return ELOG(charEUT_FILE,EUT_FILE);
      }
   }

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- End Scan Data File Position

	if (fread((char*)str,FATCFG_v1_SIZE+1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG_v1) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((fpos_t*)&this->tag_end_file_,sizeof(fpos_t),1,this->handle_) != 1)
      return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((int*)&data,1,1,this->handle_) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (this->tag_end_file_ == 0)
      fgetpos(this->handle_, &this->tag_end_file_);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v1::OpenRD (void)
{
int result;

   if (this->handle_ != NULL)
      fclose(this->handle_);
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
int C_FAT_v1::OpenWR (void)
{
int result;

   if (this->handle_ != NULL)
      fclose(this->handle_);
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
int C_FAT_v1::OpenEmpty (void)
{
unsigned char data;
unsigned long data_size;
time_t fh;
char str[255];
unsigned long i, j;
TTAG_v1 tag;
fpos_t file_position;

   if (this->handle_ != NULL)
      fclose(this->handle_);
   if ((this->handle_ = fopen(this->file_,"w+b")) == NULL)
      return ELOG(charEUT_FILE, EUT_FILE);
   this->writable_ = true;
   this->readable_ = true;

// _____________________________________________________________________________
// ----- Configuration File Start

	data = FATCFG_v1_iCFG;
	fwrite((char*)&data,1,1,this->handle_);
   fwrite((char*)FATCFG_v1_ACQ,FATCFG_v1_ACQ_SIZE+1,1,this->handle_);

// _____________________________________________________________________________
// ----- Configuration File Version

	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   strcpy(str,(char*)FATCFG_v1_VERSION);
	fwrite((char*)str,FATCFG_v1_VERSION_SIZE+1,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, FATCFG_v1_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = (unsigned long)strlen(str)+1;
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((char*)&str,data_size,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// _____________________________________________________________________________
// ----- Data Config

// Acquisition Type
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(int);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((int*)&this->type_,data_size,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Channels Number
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(int);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((int*)&this->n_channels_,data_size,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Samples Number
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(unsigned long);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((unsigned long*)&this->n_samples_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Sampling Frequency
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((float*)&this->sampling_frequency_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Reduction Factor
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(unsigned short);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((unsigned short*)&this->reduction_factor_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Start Range
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((float*)&this->start_range_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// End Range
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
   fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
   fwrite((float*)&this->end_range_[0],data_size,this->n_channels_,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Trigger Lines Number
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(unsigned long);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((unsigned long*)&this->n_lines_trg_,data_size,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Trigger Length
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((float*)&this->length_trg_,data_size,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Trigger Resolution
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((float*)&this->resolution_trg_,data_size,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Auxiliar Lines Number
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(unsigned long);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((unsigned long*)&this->n_lines_aux_,data_size,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Auxiliar Length
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((float*)&this->length_aux_,data_size,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// Auxiliar Resolution
	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(float);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
	fwrite((float*)&this->resolution_aux_,data_size,1,this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   if (this->type_ == FATCFG_v1_TypeMultipleBScan)
   {
// X Entry Point
      data = FATCFG_v1_iCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

      data_size = sizeof(float);
      fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
      fwrite((float*)&this->x_entry_point_,data_size,1,this->handle_);

      data = FATCFG_v1_fCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

// Y Entry Point
      data = FATCFG_v1_iCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

      data_size = sizeof(float);
      fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
      fwrite((float*)&this->y_entry_point_,data_size,1,this->handle_);

      data = FATCFG_v1_fCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

// Z Entry Point
      data = FATCFG_v1_iCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

      data_size = sizeof(float);
      fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
      fwrite((float*)&this->z_entry_point_,data_size,1,this->handle_);

      data = FATCFG_v1_fCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

// Angle Entry Point
      data = FATCFG_v1_iCAMPO;
      fwrite((char*)&data,1,1,this->handle_);

      data_size = sizeof(float);
      fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);
      fwrite((float*)&this->angle_entry_point_,data_size,1,this->handle_);

      data = FATCFG_v1_fCAMPO;
      fwrite((char*)&data,1,1,this->handle_);
   }

// _____________________________________________________________________________
// ----- FAT Data

   fwrite((char*)FATCFG_v1,FATCFG_v1_SIZE+1,1,this->handle_);

	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   data_size = sizeof(TTAG_v1);
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,this->handle_);

   tag_position_.resize(this->n_channels_);
   for (i=0; i<(unsigned long)this->n_channels_; i++)
      tag_position_[i].resize(this->n_lines_aux_);

   tag.position = -1;
   tag.size_sample = 0;
   tag.n_samples = 0;
   tag.n_ascan = 0;
   tag.n_bscan = 0;
   tag.n_data = 0;
   for (i=0; i<this->n_lines_aux_; i++)
   {
      for (j=0; j<(unsigned long)this->n_channels_; j++)
      {
         fgetpos(this->handle_, &this->tag_position_[j][i]);
	      fwrite((TTAG_v1*)&tag, sizeof(TTAG_v1), 1, this->handle_);
      }
   }

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

// _____________________________________________________________________________
// ----- End Scan Data File Position

   fwrite((char*)FATCFG_v1,FATCFG_v1_SIZE+1,1,this->handle_);

	data = FATCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   file_position = 0;
   fgetpos(this->handle_, &this->tag_end_file_);
   fwrite((fpos_t*)&file_position, sizeof(fpos_t), 1, this->handle_);

	data = FATCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,this->handle_);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int C_FAT_v1::WriteBScan ( short int *data,
//                           unsigned long n_data,
//                           int ch,
//                           int line,
//                           unsigned long n_ascan,
//                           unsigned long n_bscan)
//{
//int result;
//fpos_t position;
//unsigned long size_sample;
//
//   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
//   if (ch >= this->n_samples_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
//   if ((unsigned long)line >= this->n_lines_aux_) return ELOG(charEUT_RANGE, EUT_RANGE);
//
//   if (this->handle_ != NULL)
//   {
//      if (!this->writable_)
//      {
//         fclose(this->handle_);
//         if ((result = OpenWR()) < 0) return RLOG(result);
//      }
//   }
//   else
//   {
//      if ((result = OpenWR()) < 0) return RLOG(result);
//   }
//
//   if (ch < this->tag_.size())
//   {
////      if (index_position_wr_ < this->tag_[ch].size())
//      if (line < this->tag_[ch].size())
//      {
//         if (this->tag_[ch][line].position >= 0)
//            fsetpos(this->handle_, &this->tag_[ch][line].position);
//         else
//            fgetpos(this->handle_, &this->tag_[ch][line].position);
//         size_sample = sizeof(short int);
//         this->tag_[ch][line].size_sample = size_sample;
//         this->tag_[ch][line].n_samples = this->n_samples_[ch];
//         this->tag_[ch][line].n_ascan = n_ascan;
//         this->tag_[ch][line].n_bscan = n_bscan;
//         this->tag_[ch][line].n_data = n_data;
//
//         fwrite((short int *)data, size_sample, n_data, this->handle_);
//         fgetpos(this->handle_, &position);
//
//         fsetpos(this->handle_, &this->tag_position_[ch][line]);
//         fwrite((TTAG_v1 *)&this->tag_[ch][line], sizeof(TTAG_v1), 1, this->handle_);
//         fsetpos(this->handle_, &position);
//
////         this->index_position_wr_++;
//
//         fgetpos(this->handle_, &position);
//         fsetpos(this->handle_, &this->tag_end_file_);
//         fwrite((fpos_t *)&position, sizeof(fpos_t), 1, this->handle_);
//         fsetpos(this->handle_, &position);
//      }
//   }
//   return EUT_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v1::ReadBScan (short int *data, unsigned long n_data, int ch, int line)
{
int result;
fpos_t position;
unsigned long size_sample, n_data_out;

   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (ch >= this->n_samples_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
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
      position = this->tag_[ch][line].position;
      size_sample = this->tag_[ch][line].size_sample;
      n_data_out = this->tag_[ch][line].n_data;
      if (position < 0)
      {
         memset(data, 0, n_data * sizeof(short int));
         return EUT_NONE;
      }

      if (n_data_out > n_data)
         return ELOG(charEUT_RANGE, EUT_RANGE);
      if (size_sample != sizeof(short int))
         return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

      fsetpos(this->handle_, &position);
      if (fread((short int*)data, size_sample, n_data_out, this->handle_) != n_data_out)
         return ELOG(charEUT_FILE,EUT_FILE);
   }

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v1::GetAScanDataNumber(int ch)
{
   if (ch < n_samples_.size()) return n_samples_[ch];
   else return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v1::GetBScanDataNumber (int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (ch >= this->n_samples_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

   if (this->handle_ != NULL)
   {
      if (!this->readable_)
      {
         fclose(this->handle_);
         if ((result = OpenRD()) < 0)
            {RLOG(result);}
      }
   }
   else
   {
      if ((result = OpenRD()) < 0)
         {RLOG(result);}
   }

   if (line < this->tag_[ch].size())
      n_data_out = this->tag_[ch][line].n_data;

   return n_data_out;
}


