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

#include "cfat_v4.h"
#include "ut_error_code.h"
#include "log.h"
#include "fileformat.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

//C_FAT_v4 *FAT = NULL;
//AnsiString gb_file_acq_scan_data = AnsiString(FILE_ACQ_SCAN_DATA);

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
#if !defined(_MSC_VER)
int FAT_SaveLastPosition_UTConfig_v4(char *file)
{
C_FAT_v4 *fat = NULL;
int result;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEUT_FILE,EUT_FILE);

try
{
   if ((fat = new C_FAT_v4 (file, true)) != NULL)
   {
      if ((result = fat->GetError()) < 0) return RLOG(result);
   }
   else return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = fat->SaveLastPosition(USER_POSITON_UTConfig_v4)) < 0) return RLOG(result);
}
__finally
{
   if (fat != NULL)
//   {
//      FS_Flush(fs_);
      delete fat;
//   }
   fat = NULL;
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int FAT_SaveLastPosition_Comment_v4(char *file)
{
C_FAT_v4 *fat = NULL;
int result;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEUT_FILE,EUT_FILE);

try
{
   if ((fat = new C_FAT_v4 (file, true)) != NULL)
   {
      if ((result = fat->GetError()) < 0) return RLOG(result);
   }
   else return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = fat->SaveLastPosition(USER_POSITON_Comment_v4)) < 0) return RLOG(result);
}
__finally
{
   if (fat != NULL)
//   {
//      FS_Flush(fs_);
      delete fat;
//   }
   fat = NULL;
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 FAT_GetUserPosition_UTConfig_v4(char *file)
{
C_FAT_v4 *fat = NULL;
int64 result;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEUT_FILE,EUT_FILE);

try
{
   if ((fat = new C_FAT_v4 (file, true)) != NULL)
   {
      if ((result = fat->GetError()) < 0) return (int)RLOG((int)result);
   }
   else return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = fat->GetUserPosition_UTConfig()) < 0) return (int)RLOG((int)result);
}
__finally
{
   if (fat != NULL)
//   {
//      FS_Flush(fs_);
      delete fat;
//   }
   fat = NULL;
}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 FAT_GetUserPosition_Comment_v4(char *file)
{
C_FAT_v4 *fat = NULL;
int64 result;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEUT_FILE,EUT_FILE);

try
{
   if ((fat = new C_FAT_v4 (file, true)) != NULL)
   {
      if ((result = fat->GetError()) < 0) return (int)RLOG((int)result);
   }
   else return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = fat->GetUserPosition_Comment()) < 0) return (int)RLOG((int)result);
}
__finally
{
   if (fat != NULL)
//   {
//      FS_Flush(fs_);
      delete fat;
//   }
   fat = NULL;
}
   return result;
}
#endif


// _____________________________________________________________________________
// ------ C_FAT_v4 class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v4::C_FAT_v4 ( char *file,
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

   this->plock = NULL;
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
   this->file_v3_ = NULL;
   this->type_ = FATCFG_v4_TypeSingleBScan;
   this->fs_ = NULL;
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

#if defined(_MSC_VER)   
   this->plock = new CCriticalSection("CFAT_v4 lock");
#else
   this->plock = new TCriticalSection();
#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v4::C_FAT_v4 (char *file, bool wr)
{
   this->plock = NULL;
   this->error_ = 0;
   this->write_end_ = false;
   this->file_v1_ = NULL;
   this->file_v2_ = NULL;
   this->file_v3_ = NULL;
   this->file_ = file;
   this->fs_ = NULL;
   this->acquiring_file_ = false;
   this->writable_ = false;
   this->readable_ = false;
   if (wr)
   {
      if ((error_ = OpenWR()) < 0)
      {
         RLOG(error_);
         Close();
      }
   }
   else
   {
      if ((error_ = OpenRD()) < 0)
      {
         RLOG(error_);
         Close();
      }
   }
#if defined(_MSC_VER)   
   this->plock = new CCriticalSection("CFAT_v4 lock");
#else
   this->plock = new TCriticalSection();
#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT_v4::~C_FAT_v4()
{
   Close();
   if (this->file_v1_ != NULL) delete file_v1_;
   if (this->file_v2_ != NULL) delete file_v2_;
   if (this->file_v3_ != NULL) delete file_v3_;
   if (this->plock != NULL) delete this->plock;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void C_FAT_v4::Close(void)
{
   if (file_v1_ != NULL) file_v1_->Close();
   if (file_v2_ != NULL) file_v2_->Close();
   if (file_v3_ != NULL) file_v3_->Close();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      FS_Flush(fs_);
      FS_Close(fs_);
      delete this->fs_;
   }
   this->fs_ = nullptr;
#else
   if (this->fs_ != NULL)
   {
      FS_Flush(fs_);
      FS_Close(fs_);
      delete this->fs_;
   }
   this->fs_ = NULL;
#endif
   this->n_samples_.clear();
   this->tag_.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::SaveLastPosition(int index)
{
int result;

	if (index < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (file_position_.user_file.size() < index) return ELOG(charEUT_RANGE,EUT_RANGE);

   file_position_.user_file[index] = FS_Size(fs_);

   if (FS_Seek(fs_, file_position_.user_file_position, FS_SeekBegin) != file_position_.user_file_position)
      return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = WriteField (fs_, file_position_.user_file)) < 0) return RLOG(result);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::GetFileFormatVersion (   char *version,
                                    int64 *file_position)
{
int result;
char data;
char str[255];
unsigned long n_bytes;

// _____________________________________________________________________________
// ----- Mark File Start

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v4_iCFG) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = FATCFG_v4_ACQ_SIZE + 1;
	if (FS_Read(fs_, (char*)str, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (strcmp(str,FATCFG_v4_ACQ) != 0) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- File Version

	memset(version, 0, FATCFG_v4_VERSION_SIZE + 1);
   n_bytes = FATCFG_v4_VERSION_SIZE + 1;
   if ((result = ReadField (fs_, version, n_bytes)) < 0) return RLOG(result);

   if (file_position != NULL) *file_position = fs_->Position;

	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::ReadData (int64 file_position)
{
unsigned char data;
unsigned long data_size;
//time_t fh;
char str[255];
char d[255];
int k, result;
unsigned long i, j, n_bytes;

#if defined(_MSC_VER)
   if (fs_.operator ->() == nullptr)
#else
   if (fs_ == NULL)
#endif
      return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

   if (FS_Seek(fs_, file_position, FS_SeekBegin) != file_position)
      return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- DATE, TIME

   if ((result = ReadField (fs_, d, 255)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- User Position

   file_position_.end_file_position = fs_->Position;
   if ((result = ReadField (fs_, &file_position_.end_file)) < 0) return RLOG(result);
   file_position_.user_file_position = fs_->Position;
   if ((result = ReadField (fs_, file_position_.user_file)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Data Config

// Acquisition Type
   if ((result = ReadField (fs_, &type_)) < 0) return RLOG(result);
   if (type_ < 0 || type_ > 1) return ELOG(charEUT_FILE,EUT_FILE);

// Channels Number
   if ((result = ReadField (fs_, &n_channels_)) < 0) return RLOG(result);
   if (n_channels_ <= 0 || n_channels_ > 32) return ELOG(charEUT_FILE,EUT_FILE);

   n_samples_.resize(n_channels_);
   sampling_frequency_.resize(n_channels_);
   reduction_factor_.resize(n_channels_);
   start_range_.resize(n_channels_);
   end_range_.resize(n_channels_);

// Samples Number
   if ((result = ReadField (fs_, &n_samples_[0], (unsigned long)n_channels_)) < 0) return RLOG(result);

// Sampling Frequency
   if ((result = ReadField (fs_, &sampling_frequency_[0], (unsigned long)n_channels_)) < 0)
      return RLOG(result);

// Reduction Factor
   if ((result = ReadField (fs_, &reduction_factor_[0], (unsigned long)n_channels_)) < 0)
      return RLOG(result);

// Start Range
   if ((result = ReadField (fs_, &start_range_[0], (unsigned long)n_channels_)) < 0)
      return RLOG(result);

// End Range
   if ((result = ReadField (fs_, &end_range_[0], (unsigned long)n_channels_)) < 0)
      return RLOG(result);

// Trigger Lines Number
   if ((result = ReadField (fs_, &n_lines_trg_)) < 0) return RLOG(result);

// Trigger Length
   if ((result = ReadField (fs_, &length_trg_)) < 0) return RLOG(result);

// Trigger Resolution
   if ((result = ReadField (fs_, &resolution_trg_)) < 0) return RLOG(result);

// Auxiliar Lines Number
   if ((result = ReadField (fs_, &n_lines_aux_)) < 0) return RLOG(result);

// Auxiliar Length
   if ((result = ReadField (fs_, &length_aux_)) < 0) return RLOG(result);

// Auxiliar Resolution
   if ((result = ReadField (fs_, &resolution_aux_)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- FAT Data

   n_bytes = FATCFG_v4_SIZE + 1;
	if (FS_Read(fs_, (char*)str,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v4_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data_size);
	if (FS_Read(fs_, (char*)&data_size,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(TTAG_v4)) return ELOG(charEUT_FILE,EUT_FILE);

   tag_.resize(n_channels_);
   for (i=0; i<(unsigned long)n_channels_; i++)
   {
      tag_[i].resize(n_lines_aux_);
      for (j=0; j<n_lines_aux_; j++)
      {
         tag_[i][j].scan_data.position = -1;
         for (k=0; k<FAT_MAX_N_HW_GATES; k++)
         {
            tag_[i][j].scan_hw_gate.position_peak_ad_value[k] = -1;
            tag_[i][j].scan_hw_gate.position_position_sample[k] = -1;
            tag_[i][j].scan_hw_gate.position_start_sample[k] = -1;
            tag_[i][j].scan_hw_gate.position_alarm[k] = -1;
         }
         for (k=0; k<FAT_MAX_N_ENCODERS; k++)
            tag_[i][j].scan_encoder.position[k] = -1;
      }
   }

   for (i=0; i<n_lines_aux_; i++)
   {
      for (j=0; j<(unsigned long)n_channels_; j++)
      {
         n_bytes = sizeof(tag_[j][i]);
	      if (FS_Read(fs_, (char*)&tag_[j][i],n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
      }
   }

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v4_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = FATCFG_v4_SIZE + 1;
	memset(str, 0, n_bytes);
	if (FS_Read(fs_, (char*)str,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_v4_fCFG) return ELOG(charEUT_FILE,EUT_FILE);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::ReadDataConfig (void)
{
char version[255];
int result;
int64 file_position;

#if defined(_MSC_VER)
   if (fs_.operator ->() == nullptr)
#else
   if (fs_ == NULL)
#endif
      return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

   if ((result = GetFileFormatVersion (   version,
                                          &file_position)) < 0)
   {
      Close();
      if ((file_v3_ = new C_FAT_v3(this->file_)) != NULL)
      {
         if ((result = file_v3_->GetError()) < 0)
         {
            delete file_v3_;
            file_v3_ = NULL;
            return RLOG(result);
         }
      }
      else return ELOG(charEUT_FILE,EUT_FILE);
      return EUT_NONE;
   }

   switch (version[FATCFG_v4_VERSION_Version])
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
   case '3':
      Close();
      if ((file_v3_ = new C_FAT_v3(this->file_)) != NULL)
      {
         if ((result = file_v3_->GetError()) < 0)
         {
            delete file_v3_;
            file_v3_ = NULL;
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
int C_FAT_v4::OpenRD (void)
{
int result;

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      delete (this->fs_);
      this->fs_ = nullptr;
   }
   this->fs_ = OpenFileStream(this->file_, FS_OpenRead);
   if (this->fs_.operator ->() == nullptr) return ELOG(charEUT_FILE, EUT_FILE);
#else
   if (this->fs_ != NULL)
   {
      delete (this->fs_);
      this->fs_ = NULL;
   }
   if ((this->fs_ = OpenFileStream(this->file_, FS_OpenRead)) == NULL) return ELOG(charEUT_FILE, EUT_FILE);
#endif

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
int C_FAT_v4::OpenWR (void)
{
int result;

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      delete (this->fs_);
      this->fs_ = nullptr;
   }
   this->fs_ = OpenFileStream(this->file_, FS_OpenReadWrite);
   if (this->fs_.operator ->() == nullptr) return ELOG(charEUT_FILE, EUT_FILE);
#else
   if (this->fs_ != NULL)
   {
      delete this->fs_;
      this->fs_ = NULL;
   }
   if ((this->fs_ = OpenFileStream(this->file_, FS_OpenReadWrite)) == NULL) return ELOG(charEUT_FILE, EUT_FILE);
#endif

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
int C_FAT_v4::OpenEmpty (void)
{
unsigned char data;
unsigned long i, j, n_bytes, data_size;
time_t fh;
char str[255];
int result;
TTAG_v4 tag;
//int64 file_position;

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      delete (this->fs_);
      this->fs_ = nullptr;
   }
   this->fs_ = OpenFileStream(this->file_, FS_Create);
   if (this->fs_.operator ->() == nullptr) return ELOG(charEUT_FILE, EUT_FILE);
#else
   if (this->fs_ != NULL)
   {
      delete this->fs_;
      this->fs_ = NULL;
   }
   if ((this->fs_ = OpenFileStream(this->file_, FS_Create)) == NULL) return ELOG(charEUT_FILE, EUT_FILE);
#endif

   this->writable_ = true;
   this->readable_ = true;

// _____________________________________________________________________________
// ----- Configuration File Start

	data = FATCFG_v4_iCFG;
   n_bytes = sizeof(data);
   if (FS_Write(fs_, (char *)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   n_bytes = FATCFG_v4_ACQ_SIZE + 1;
   if (FS_Write(fs_, (char *)FATCFG_v4_ACQ, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   if ((result = WriteField (fs_, (char*)FATCFG_v4_VERSION, FATCFG_v4_VERSION_SIZE+1)) < 0)
      return RLOG(result);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, FATCFG_v4_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

   if ((result = WriteField (fs_, str, (unsigned long)strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- User Position

   file_position_.end_file_position = fs_->Position;
   file_position_.end_file = -1;
   if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

   file_position_.user_file_position = fs_->Position;
   file_position_.user_file.resize(USER_POSITON_NUMBER_v4, -1);
   if ((result = WriteField (fs_, file_position_.user_file)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Data Config

// Acquisition Type
   if ((result = WriteField (fs_, this->type_)) < 0) return RLOG(result);

// Channels Number
   if ((result = WriteField (fs_, this->n_channels_)) < 0) return RLOG(result);

// Samples Number
   if ((result = WriteField (fs_, &this->n_samples_[0], (unsigned long)this->n_channels_)) < 0)
      return RLOG(result);

// Sampling Frequency
   if ((result = WriteField (fs_, &this->sampling_frequency_[0], (unsigned long)this->n_channels_)) < 0)
      return RLOG(result);

// Reduction Factor
   if ((result = WriteField (fs_, &this->reduction_factor_[0], (unsigned long)this->n_channels_)) < 0)
      return RLOG(result);

// Start Range
   if ((result = WriteField (fs_, &this->start_range_[0], (unsigned long)this->n_channels_)) < 0)
      return RLOG(result);

// End Range
   if ((result = WriteField (fs_, &this->end_range_[0], (unsigned long)this->n_channels_)) < 0)
      return RLOG(result);

// Trigger Lines Number
   if ((result = WriteField (fs_, this->n_lines_trg_)) < 0) return RLOG(result);

// Trigger Length
   if ((result = WriteField (fs_, this->length_trg_)) < 0) return RLOG(result);

// Trigger Resolution
   if ((result = WriteField (fs_, this->resolution_trg_)) < 0) return RLOG(result);

// Auxiliar Lines Number
   if ((result = WriteField (fs_, this->n_lines_aux_)) < 0) return RLOG(result);

// Auxiliar Length
   if ((result = WriteField (fs_, this->length_aux_)) < 0) return RLOG(result);

// Auxiliar Resolution
   if ((result = WriteField (fs_, this->resolution_aux_)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- FAT Data

   n_bytes = FATCFG_v4_SIZE + 1;
   if (FS_Write(fs_, (char*)FATCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

	data = FATCFG_v4_iCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   data_size = sizeof(TTAG_v4);
   n_bytes = sizeof(data_size);
   if (FS_Write(fs_, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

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
      for (j=0; j<(unsigned long)this->n_channels_; j++)
      {
         this->tag_position_[j][i] = fs_->Position;

         n_bytes = sizeof(tag);
         if (FS_Write(fs_, (char*)&tag, n_bytes) != n_bytes)
            return ELOG(charEUT_FILE, EUT_FILE);
      }
   }

	data = FATCFG_v4_fCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = FATCFG_v4_SIZE + 1;
   if (FS_Write(fs_, (char*)FATCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

	data = FATCFG_v4_fCFG;
   n_bytes = sizeof(data);
	if (FS_Write(fs_, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- End Scan Data File Position

   this->file_position_.end_file = fs_->Position;

   if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
      return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

   if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
      return ELOG(charEUT_FILE,EUT_FILE);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::Write (   short int *data,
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
int64 position;
unsigned long n_bytes, ind, size_data;

   if (this->write_end_) return EUT_NONE;
try
{
   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (ch >= this->n_samples_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if ((unsigned long)line >= this->n_lines_aux_) return ELOG(charEUT_RANGE, EUT_RANGE);

   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->writable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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
            this->tag_[ch][line].scan_data.position = fs_->Position;
            n_bytes = sizeof((*data)) * n_data;
            if (FS_Write(fs_, (char*)data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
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
                  this->tag_[ch][line].scan_hw_gate.position_peak_ad_value[i] = fs_->Position;
                  n_bytes = sizeof(hw_gate[i].peak_ad_value[ind]) * n_data_gate;
                  if (FS_Write(fs_, (char*)&hw_gate[i].peak_ad_value[ind], n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
               }
               else this->tag_[ch][line].scan_hw_gate.position_peak_ad_value[i] = -1;

               if (hw_gate[i].position_sample != NULL)
               {
                  this->tag_[ch][line].scan_hw_gate.position_position_sample[i] = fs_->Position;
                  n_bytes = sizeof(hw_gate[i].position_sample[ind]) * n_data_gate;
                  if (FS_Write(fs_, (char*)&hw_gate[i].position_sample[ind], n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
               }
               else this->tag_[ch][line].scan_hw_gate.position_position_sample[i] = -1;

               size_data = sizeof(unsigned short);
               if (hw_gate[i].start_sample != NULL)
               {
                  this->tag_[ch][line].scan_hw_gate.position_start_sample[i] = fs_->Position;
                  n_bytes = sizeof(hw_gate[i].start_sample[ind]) * n_data_gate;
                  if (FS_Write(fs_, (char*)&hw_gate[i].start_sample[ind], n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
               }
               else this->tag_[ch][line].scan_hw_gate.position_start_sample[i] = -1;

               if (hw_gate[i].alarm != NULL)
               {
                  this->tag_[ch][line].scan_hw_gate.position_alarm[i] = fs_->Position;
                  n_bytes = sizeof(hw_gate[i].alarm[ind]) * n_data_gate;
                  if (FS_Write(fs_, (char*)&hw_gate[i].alarm[ind], n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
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
                  this->tag_[ch][line].scan_encoder.position[i] = fs_->Position;
                  n_bytes = sizeof(encoder[i]) * n_data_encoder;
                  if (FS_Write(fs_, (char*)&encoder[i], n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
               }
               else this->tag_[ch][line].scan_encoder.position[i] = -1;
            }
         }

// DATA -> (Scan Counter) Escribe los datos del contador de tramas
         size_data = sizeof(unsigned short);
         if (counter != NULL)
         {
            this->tag_[ch][line].scan_counter.position = fs_->Position;
            n_bytes = sizeof((*counter)) * n_data_counter;
            if (FS_Write(fs_, (char*)counter, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
         }
         else this->tag_[ch][line].scan_counter.position = -1;

// DATA -> (Scan Time Stamp) Escribe los datos del time_stamp
         size_data = sizeof(unsigned long);
         if (counter != NULL)
         {
            this->tag_[ch][line].scan_time_stamp.position = fs_->Position;
            n_bytes = sizeof((*time_stamp)) * n_data_time_stamp;
            if (FS_Write(fs_, (char*)time_stamp, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
         }
         else this->tag_[ch][line].scan_time_stamp.position = -1;

// DATA -> (Scan Status) Escribe los datos de la palabra de estado
         size_data = sizeof(unsigned long);
         if (status != NULL)
         {
            this->tag_[ch][line].scan_status.position = fs_->Position;
            n_bytes = sizeof((*status)) * n_data_status;
            if (FS_Write(fs_, (char*)status, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
         }
         else this->tag_[ch][line].scan_status.position = -1;

// DATA -> (Scan Control) Escribe los datos de la palabra de control
         size_data = sizeof(unsigned short);
         if (control != NULL)
         {
            this->tag_[ch][line].scan_control.position = fs_->Position;
            n_bytes = sizeof((*control)) * n_data_control;
            if (FS_Write(fs_, (char*)control, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);
         }
         else this->tag_[ch][line].scan_status.position = -1;

// TAG -> Escribe los datos de la estructura TTAG

         position = fs_->Position;

         if (FS_Seek(fs_, this->tag_position_[ch][line], FS_SeekBegin) != this->tag_position_[ch][line])
            return ELOG(charEUT_FILE, EUT_FILE);

         n_bytes = sizeof(this->tag_[ch][line]);
         if (FS_Write(fs_, (char*)&this->tag_[ch][line], n_bytes) != n_bytes)
            return ELOG(charEUT_FILE, EUT_FILE);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE, EUT_FILE);

// FAT File End Position

         this->file_position_.end_file = fs_->Position;

         if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
            return ELOG(charEUT_FILE,EUT_FILE);

         if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

         if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
            return ELOG(charEUT_FILE,EUT_FILE);
      }
   }
   FS_Flush(fs_);
}
__finally
{
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::ReadBScan (short int *data, unsigned long n_data, int ch, int line)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data_out;

   this->plock->Acquire();
try
{
   if (file_v1_ != NULL) return file_v1_->ReadBScan(data, n_data, ch, line);
   if (file_v2_ != NULL) return file_v2_->ReadBScan(data, n_data, ch, line);
   if (file_v3_ != NULL) return file_v3_->ReadBScan(data, n_data, ch, line);
   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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

      if (FS_Seek(fs_, position, FS_SeekBegin) != position) return ELOG(charEUT_FILE,EUT_FILE);
      n_bytes = sizeof((*data)) * n_data_out;
   	if (FS_Read(fs_, (char*)data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
      return n_data_out;
   }
}
__finally
{
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::ReadEncoder (   long *data,
                           unsigned long n_data,
                           int id_encoder,
                           int ch,
                           int line)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL)
      return file_v2_->ReadEncoder (   data,
                                       n_data,
                                       id_encoder,
                                       ch,
                                       line);

   if (file_v3_ != NULL)
      return file_v3_->ReadEncoder (   data,
                                       n_data,
                                       id_encoder,
                                       ch,
                                       line);

   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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

      if (FS_Seek(fs_, position, FS_SeekBegin) != position)
         return ELOG(charEUT_FILE,EUT_FILE);

      n_bytes = sizeof(data) * n_data_out;
      if (FS_Read(fs_, (char*)data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   }
}
__finally
{
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::ReadHWGate ( 	short int *peak_ad_value,
                           short int *position_sample,
                           unsigned short *start_sample,
                           unsigned short *alarm,
                           unsigned long n_data,
                           int id_gate,
                           int ch,
                           int line)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL)
      return file_v2_->ReadHWGate ( peak_ad_value,
                                    position_sample,
                                    start_sample,
                                    alarm,
                                    n_data,
                                    id_gate,
                                    ch,
                                    line);

   if (file_v3_ != NULL)
      return file_v3_->ReadHWGate ( peak_ad_value,
                                    position_sample,
                                    start_sample,
                                    alarm,
                                    n_data,
                                    id_gate,
                                    ch,
                                    line);

   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = sizeof((*peak_ad_value)) * n_data_out;
         if (FS_Read(fs_, (char*)peak_ad_value, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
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

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = sizeof((*position_sample)) * n_data_out;
         if (FS_Read(fs_, (char*)position_sample, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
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

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = sizeof((*start_sample)) * n_data_out;
         if (FS_Read(fs_, (char*)start_sample, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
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

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = sizeof((*alarm)) * n_data_out;
         if (FS_Read(fs_, (char*)alarm, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
		}
	}
}
__finally
{
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::ReadStatus ( unsigned long *data,
								unsigned long n_data,
								int ch,
								int line_aux)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data_rd;

   if (ch >= this->tag_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

   this->plock->Acquire();
try
{
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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
			position = this->tag_[ch][line_aux].scan_status.position;
			if (position < 0 || size_data <= 0)
				memset(data, 0, n_data * sizeof(*data));
			else
			{
				if (size_data != sizeof((*data)))
					return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

				if (n_data_rd != n_data)
					return ELOG(charEUT_RANGE, EUT_RANGE);

            if (FS_Seek(fs_, position, FS_SeekBegin) != position)
               return ELOG(charEUT_FILE,EUT_FILE);

            n_bytes = sizeof((*data)) * n_data_rd;
            if (FS_Read(fs_, (char*)data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
			}
		}
	}
}
__finally
{
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v4::GetAScan_DataNumber(int ch)
{
   this->plock->Acquire();
try
{   if (file_v1_ != NULL) return file_v1_->GetAScanDataNumber(ch);
   if (file_v2_ != NULL) return file_v2_->GetAScan_DataNumber(ch);
   if (file_v3_ != NULL) return file_v3_->GetAScan_DataNumber(ch);
   if (ch < n_samples_.size()) return n_samples_[ch];
   else return 0;
}
__finally
{
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v4::GetBScan_DataNumber (int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v1_ != NULL) return file_v1_->GetBScanDataNumber(ch, line);
   if (file_v2_ != NULL) return file_v2_->GetBScan_DataNumber(ch, line);
   if (file_v3_ != NULL) return file_v3_->GetBScan_DataNumber(ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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
//   return n_data_out;
}
__finally
{
   this->plock->Release();
}
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v4::GetHWGatePeakADValue_DataNumber (int id_gate, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetHWGatePeakADValue_DataNumber(id_gate, ch, line);
   if (file_v3_ != NULL) return file_v3_->GetHWGatePeakADValue_DataNumber(id_gate, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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
//   return n_data_out;
}
__finally
{
   this->plock->Release();
}
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v4::GetHWGatePositionSample_DataNumber (int id_gate, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetHWGatePositionSample_DataNumber(id_gate, ch, line);
   if (file_v3_ != NULL) return file_v3_->GetHWGatePositionSample_DataNumber(id_gate, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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
//   return n_data_out;
}
__finally
{
   this->plock->Release();
}
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v4::GetHWGateStartSample_DataNumber (int id_gate, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetHWGateStartSample_DataNumber(id_gate, ch, line);
   if (file_v3_ != NULL) return file_v3_->GetHWGateStartSample_DataNumber(id_gate, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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
//   return n_data_out;
}
__finally
{
   this->plock->Release();
}
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v4::GetHWGateAlarm_DataNumber (int id_gate, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetHWGateAlarm_DataNumber(id_gate, ch, line);
   if (file_v3_ != NULL) return file_v3_->GetHWGateAlarm_DataNumber(id_gate, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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
//   return n_data_out;
}
__finally
{
   this->plock->Release();
}
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v4::GetEncoder_DataNumber (int id_encoder, int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetEncoder_DataNumber(id_encoder, ch, line);
   if (file_v3_ != NULL) return file_v3_->GetEncoder_DataNumber(id_encoder, ch, line);
   if (ch >= this->tag_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
      if (!this->readable_)
      {
         delete this->fs_;
#if defined(_MSC_VER)
         if (this->fs_.operator ->() != nullptr)
#else
         if (this->fs_ != NULL)
#endif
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
//   return n_data_out;
}
__finally
{
   this->plock->Release();
}
   return n_data_out;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 C_FAT_v4::GetUserPosition(int index)
{
   if (file_v1_ != NULL) return (int64)file_v2_->GetEndPosition();
   if (file_v2_ != NULL) return (int64)file_v2_->GetEndPosition();
   if (file_v3_ != NULL) return (int64)file_v3_->GetEndPosition();
   if (index < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (file_position_.user_file.size() < index) return ELOG(charEUT_RANGE,EUT_RANGE);
   return file_position_.user_file[index];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 C_FAT_v4::GetUserPosition_Comment(void)
{
   if (file_v1_ != NULL) return (int64)0;
   if (file_v2_ != NULL) return (int64)0;
   if (file_v3_ != NULL) return (int64)0;
   return GetUserPosition(USER_POSITON_Comment_v4);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 C_FAT_v4::GetUserPosition_UTConfig(void)
{
   return GetUserPosition(USER_POSITON_UTConfig_v4);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 C_FAT_v4::GetEndPosition(void)
{
   if (file_v1_ != NULL) return file_v1_->GetEndPosition();
   if (file_v2_ != NULL) return file_v2_->GetEndPosition();
   if (file_v3_ != NULL) return file_v3_->GetEndPosition();
   return file_position_.end_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::GetChannelsNumber(void)
{
   if (file_v1_ != NULL) return file_v1_->GetChannelsNumber();
   if (file_v2_ != NULL) return file_v2_->GetChannelsNumber();
   if (file_v3_ != NULL) return file_v3_->GetChannelsNumber();
   return n_channels_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT_v4::GetScanLinesTrigger(void)
{
   if (file_v1_ != NULL) return file_v1_->GetScanLinesTrigger();
   if (file_v2_ != NULL) return file_v2_->GetScanLinesTrigger();
   if (file_v3_ != NULL) return file_v3_->GetScanLinesTrigger();
   return n_lines_trg_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::GetTriggerLinesNumber (void)
{
   if (file_v1_ != NULL) return file_v1_->GetTriggerLinesNumber();
   if (file_v2_ != NULL) return file_v2_->GetTriggerLinesNumber();
   if (file_v3_ != NULL) return file_v3_->GetTriggerLinesNumber();
   return this->n_lines_trg_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT_v4::GetAuxiliarLinesNumber (void)
{
   if (file_v2_ != NULL) return file_v2_->GetAuxiliarLinesNumber();
   if (file_v3_ != NULL) return file_v3_->GetAuxiliarLinesNumber();
   return this->n_lines_aux_;
}

