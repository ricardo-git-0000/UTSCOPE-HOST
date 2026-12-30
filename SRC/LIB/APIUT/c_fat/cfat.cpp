// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <io.h>
#include <fcntl.h>
#include <limits>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "cfat.h"
#include "ut_error_code.h"
#include "log.h"
#include "fileformat.h"
#include "c_buffer_ptr.h"
#include "ut_config.h"
#include "utils.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

C_FAT *FAT = NULL;
AnsiString gb_file_acq_scan_data = AnsiString(FILE_ACQ_SCAN_DATA);
AnsiString gb_file_backup_scan_data = AnsiString(FILE_BACKUP_ACQ_SCAN_DATA);
extern C_FAT *gb_file_scan_data = NULL;
int gb_progress_bar_steps = 1;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void ResetGlobalVariables_cfat (void)
{
   if (FAT != NULL) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   FAT = NULL;
   gb_file_acq_scan_data = AnsiString(FILE_ACQ_SCAN_DATA);
   gb_file_backup_scan_data = AnsiString(FILE_BACKUP_ACQ_SCAN_DATA);
   if (gb_file_scan_data != NULL) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_file_scan_data = NULL;
   gb_progress_bar_steps = 1;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int FAT_FileCopy (char *src, char *dest, unsigned int *progress_sec, int *signal_end)
{
FILE *fe = NULL;
FILE *fs = NULL;
unsigned char *buffer = NULL;
int *ptr_signal_end, j, default_signal_end = 0;
unsigned long n_bytes;

   if (signal_end != NULL) ptr_signal_end = signal_end;
   else ptr_signal_end = &default_signal_end;

   // Abrir el fichero de entrada en lectura y binario
   if (src == NULL) return ELOG(charEUT_FILE, EUT_FILE);
   if (!FS_FileAccess(src)) return ELOG(charEUT_FILE, EUT_FILE);

try
{
   if ((fe = fopen(src, "rb")) == NULL) return ELOG(charEUT_FILE, EUT_FILE);

   // Crear o sobreescribir el fichero de salida en binario
   if ((fs = fopen(dest, "wb")) == NULL) return ELOG(charEUT_FILE, EUT_FILE);

   if ((buffer = (unsigned char *)Malloc(FAT_COPY_FILE_BLOCK)) == NULL)
      return ELOG(charEUT_NO_MEM, EUT_NO_MEM);

   // Bucle de copia:
   j = 0;
   while (!(*ptr_signal_end) && (n_bytes = (unsigned long)fread(buffer, 1, FAT_COPY_FILE_BLOCK, fe)) > 0)
   {
      fwrite(buffer, 1, n_bytes, fs);
      if (progress_sec != NULL)
      {
         if  (j > gb_progress_bar_steps)
         {
            (*progress_sec)++;
            j = 0;
         }
         else j++;
      }
   }
}
__finally
{
   if (buffer != NULL) free(buffer);

   // Cerrar ficheros:
   fclose(fe);
   fclose(fs);
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int FAT_SaveACQData_ProgressMax (unsigned int *progress_max_sec)
{
int handle;
unsigned long size_file;
int max;

   if (progress_max_sec != NULL)
   {
      if ((handle = _open(gb_file_acq_scan_data.c_str(), O_RDONLY | O_BINARY)) < 0)
         return ELOG(charEUT_FILE, EUT_FILE)
#if defined(_MSC_VER)
      size_file = _filelength(handle);
#else
      size_file = filelength(handle);
#endif
      size_file /= FAT_COPY_FILE_BLOCK;
      max = numeric_limits<int>::max();
      if (size_file > (unsigned long)max) gb_progress_bar_steps = size_file / max + 1;
      else gb_progress_bar_steps = 1;
      size_file /= gb_progress_bar_steps;
      (*progress_max_sec) = size_file;
      _close(handle);
   }
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int FAT_SaveLastPosition_AppConfig(char *file)
{
C_FAT *fat = NULL;
int result;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEUT_FILE,EUT_FILE);

try
{
   if ((fat = new C_FAT (file, true)) != NULL)
   {
      if ((result = fat->GetError()) < 0) return RLOG(result);
   }
   else return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = fat->SaveLastPosition(USER_POSITION_AppConfig)) < 0) return RLOG(result);
}
__finally
{
   if (fat != NULL)
   {
      //FS_Flush(fat);
      delete fat;
   }
   fat = NULL;
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int FAT_SaveLastPosition_Comment(char *file)
{
C_FAT *fat = NULL;
int result;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEUT_FILE,EUT_FILE);

try
{
   if ((fat = new C_FAT (file, true)) != NULL)
   {
      if ((result = fat->GetError()) < 0) return RLOG(result);
   }
   else return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = fat->SaveLastPosition(USER_POSITION_Comment)) < 0) return RLOG(result);
}
__finally
{
   if (fat != NULL)
   {
      //FS_Flush(fs_);
      delete fat;
   }
   fat = NULL;
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 FAT_GetUserPosition_AppConfig(char *file)
{
C_FAT *fat = NULL;
int64 result;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEUT_FILE,EUT_FILE);

try
{
   if ((fat = new C_FAT (file)) != NULL)
   {
      if ((result = fat->GetError()) < 0) return (int)RLOG((int)result);
   }
   else return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = fat->GetUserPosition_AppConfig()) < -1) return (int)RLOG((int)result);
}
__finally
{
   if (fat != NULL)
   {
      //FS_Flush(fs_);
      delete fat;
   }
   fat = NULL;
}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 FAT_GetUserPosition_UTConfig(char *file)
{
C_FAT *fat = NULL;
int64 result;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEUT_FILE,EUT_FILE);

try
{
   if ((fat = new C_FAT (file)) != NULL)
   {
      if ((result = fat->GetError()) < 0) return (int)RLOG((int)result);
   }
   else return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = fat->GetUserPosition_UTConfig()) < -1) return (int)RLOG((int)result);
}
__finally
{
   if (fat != NULL)
   {
      //FS_Flush(fs_);
      delete fat;
   }
   fat = NULL;
}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 FAT_GetUserPosition_Comment(char *file)
{
C_FAT *fat = NULL;
int64 result;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEUT_FILE,EUT_FILE);

try
{
   if ((fat = new C_FAT (file)) != NULL)
   {
      if ((result = fat->GetError()) < 0) return (int)RLOG((int)result);
   }
   else return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = fat->GetUserPosition_Comment()) < -1) return (int)RLOG((int)result);
}
__finally
{
   if (fat != NULL)
   {
      //FS_Flush(fs_);
      delete fat;
   }
   fat = NULL;
}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int FAT_SaveACQData (   char *file,
                        unsigned int *progress_sec,
                        char *progress_status_sec,
                        int *signal_end)
{
int result;

   if (FS_FileAccess(file)) remove(file);
   if (gb_file_scan_data != NULL) delete gb_file_scan_data;
   gb_file_scan_data = NULL;

   if (progress_status_sec != NULL)
      sprintf(progress_status_sec, "Copying File Data SCAN_DATA.ACQ to %s...",file);

#if defined(_MSC_VER)
   if ((result = FAT_FileCopy (  &gb_file_acq_scan_data[0],
#else
   if ((result = FAT_FileCopy (  gb_file_acq_scan_data.c_str(),
#endif
                                 file,
                                 progress_sec,
                                 signal_end)) != 0)
      return ELOG(charEUT_FILE, EUT_FILE);
	return EUT_NONE;
}


// _____________________________________________________________________________
// ------ C_FAT class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT::C_FAT ( char *file,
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
int i, j, k;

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
   this->file_v4_ = NULL;
   this->file_v5_ = NULL;
   this->file_v6_ = NULL;
   this->file_v7_ = NULL;
   this->type_ = FATCFG_TypeSingleBScan;
#if defined(_MSC_VER)
   this->fs_ = nullptr;
#else
   this->fs_ = NULL;
#endif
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

   this->tag_ch_data_.resize(this->n_channels_);
   for (i=0; i<(int)this->tag_ch_data_.size(); i++)
   {
      this->tag_ch_data_[i].resize(this->n_lines_aux_);
      for (j=0; j<(int)this->tag_ch_data_[i].size(); j++)
      this->tag_ch_data_[i][j].position = -1;
   }

   this->tag_ch_sw_gate_.resize(this->n_channels_);
   for (i=0; i<(int)this->tag_ch_sw_gate_.size(); i++)
   {
      for (k=0; k<FAT_MAX_N_SW_GATES; k++)
      {
         this->tag_ch_sw_gate_[i].position_peak_ad_value[k] = -1;
         this->tag_ch_sw_gate_[i].position_position_sample[k] = -1;
         this->tag_ch_sw_gate_[i].position_start_sample[k] = -1;
         this->tag_ch_sw_gate_[i].position_alarm[k] = -1;
      }
   }

   this->tag_ch_hw_gate_.resize(this->n_channels_);
   for (i=0; i<(int)this->tag_ch_hw_gate_.size(); i++)
   {
      for (k=0; k<FAT_MAX_N_HW_GATES; k++)
      {
         this->tag_ch_hw_gate_[i].position_peak_ad_value[k] = -1;
         this->tag_ch_hw_gate_[i].position_position_sample[k] = -1;
         this->tag_ch_hw_gate_[i].position_start_sample[k] = -1;
         this->tag_ch_hw_gate_[i].position_alarm[k] = -1;
      }
   }

   for (j=0; j<FAT_MAX_N_ENCODERS; j++)
      this->tag_gb_.scan_encoder_value.position[j] = -1;
   for (j=0; j<FAT_MAX_N_ENCODERS; j++)
      this->tag_gb_.scan_encoder_index.position[j] = -1;
   tag_gb_.scan_counter.position = -1;
   tag_gb_.scan_time_stamp.position = -1;
   tag_gb_.scan_status.position = -1;
   tag_gb_.scan_control.position = -1;

   this->acquiring_file_ = acquiring_file;
   this->writable_ = false;
   this->readable_ = false;

   if ((error_ = OpenEmpty()) < 0)
      throw RLOG(error_);

   this->plock = new CCriticalSection("CFAT lock");
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT::C_FAT (char *file, bool wr)
{
   this->plock = NULL;
   this->error_ = 0;
   this->write_end_ = false;
   this->file_v1_ = NULL;
   this->file_v2_ = NULL;
   this->file_v3_ = NULL;
   this->file_v4_ = NULL;
   this->file_v5_ = NULL;
   this->file_v6_ = NULL;
   this->file_v7_ = NULL;
   this->file_ = file;
#if defined(_MSC_VER)
   this->fs_ = nullptr;
#else
   this->fs_ = NULL;
#endif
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
   this->plock = new CCriticalSection("CFAT lock");
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
C_FAT::~C_FAT()
{
   Close();
   if (this->file_v1_ != NULL) delete file_v1_;
   if (this->file_v2_ != NULL) delete file_v2_;
   if (this->file_v3_ != NULL) delete file_v3_;
   if (this->file_v4_ != NULL) delete file_v4_;
   if (this->file_v5_ != NULL) delete file_v5_;
   if (this->file_v6_ != NULL) delete file_v6_;
   if (this->file_v7_ != NULL) delete file_v7_;
   if (this->plock != NULL) delete this->plock;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void C_FAT::Close(void)
{
   if (file_v1_ != NULL) file_v1_->Close();
   if (file_v2_ != NULL) file_v2_->Close();
   if (file_v3_ != NULL) file_v3_->Close();
   if (file_v4_ != NULL) file_v4_->Close();
   if (file_v5_ != NULL) file_v5_->Close();
   if (file_v6_ != NULL) file_v6_->Close();
   if (file_v7_ != NULL) file_v7_->Close();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
#else
   if (this->fs_ != NULL)
#endif
   {
	  FS_Flush(fs_);
	  FS_Close(fs_);
	  delete this->fs_;
   }
#if defined(_MSC_VER)
   this->fs_ = nullptr;
#else
   this->fs_ = NULL;
#endif
   this->n_samples_.clear();
   this->tag_ch_data_.clear();
   this->tag_ch_hw_gate_.clear();
   this->tag_ch_sw_gate_.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::SaveLastPosition(int index)
{
int result;

	if (index < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if ((int)file_position_.user_file.size() < index) return ELOG(charEUT_RANGE,EUT_RANGE);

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
int C_FAT::GetFileFormatVersion (char *version, int64 *file_position)
{
int result;
char data;
char str[255];
unsigned long n_bytes;

// _____________________________________________________________________________
// ----- Mark File Start

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_iCFG) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = FATCFG_ACQ_SIZE + 1;
	if (FS_Read(fs_, (char*)str, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (strcmp(str,FATCFG_ACQ) != 0) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- File Version

	memset(version, 0, FATCFG_VERSION_SIZE + 1);
   n_bytes = FATCFG_VERSION_SIZE + 1;
   if ((result = ReadField (fs_, version, n_bytes)) < 0) return RLOG(result);

   if (file_position != NULL) *file_position = fs_->Position;

	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::ReadData (int64 file_position)
{
unsigned char data;
unsigned long i, data_size, n_bytes;
char str[255];
char d[255];
int j, k, result;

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
// ----- FAT Channel Data

   tag_ch_data_.resize(n_channels_);
   for (i=0; i<tag_ch_data_.size(); i++)
   {
      tag_ch_data_[i].resize(n_lines_aux_);
      for (j=0; j<(int)tag_ch_data_[i].size(); j++)
         tag_ch_data_[i][j].position = -1;
   }

   n_bytes = FATCFG_SIZE + 1;
	if (FS_Read(fs_, (char*)str,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data_size);
	if (FS_Read(fs_, (char*)&data_size,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(TTAG_ScanData)) return ELOG(charEUT_FILE,EUT_FILE);

   // Read 'TTAG_ScanData' Blocks
   for (i=0; i<n_lines_aux_; i++)
   {
      for (j=0; j<n_channels_; j++)
      {
         n_bytes = sizeof(tag_ch_data_[j][i]);
	      if (FS_Read(fs_, (char*)&tag_ch_data_[j][i],n_bytes) != n_bytes)
            return ELOG(charEUT_FILE,EUT_FILE);
      }
   }

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- FAT Channel HW Gate

   tag_ch_hw_gate_.resize(n_channels_);
   for (i=0; i<tag_ch_hw_gate_.size(); i++)
   {
      for (k=0; k<FAT_MAX_N_HW_GATES; k++)
      {
         tag_ch_hw_gate_[i].position_peak_ad_value[k] = -1;
         tag_ch_hw_gate_[i].position_position_sample[k] = -1;
         tag_ch_hw_gate_[i].position_start_sample[k] = -1;
         tag_ch_hw_gate_[i].position_alarm[k] = -1;
      }
   }

   n_bytes = FATCFG_SIZE + 1;
	if (FS_Read(fs_, (char*)str,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data_size);
	if (FS_Read(fs_, (char*)&data_size,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(TTAG_ScanHWGate)) return ELOG(charEUT_FILE,EUT_FILE);

   // Read 'TTAG_ScanHWGate' Blocks
   for (j=0; j<n_channels_; j++)
   {
      n_bytes = sizeof(tag_ch_hw_gate_[j]);
      if (FS_Read(fs_, (char*)&tag_ch_hw_gate_[j],n_bytes) != n_bytes)
         return ELOG(charEUT_FILE,EUT_FILE);
   }

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- FAT Channel SW Gate

   tag_ch_sw_gate_.resize(n_channels_);
   for (i=0; i<(int)tag_ch_sw_gate_.size(); i++)
   {
      for (k=0; k<FAT_MAX_N_SW_GATES; k++)
      {
         tag_ch_sw_gate_[i].position_peak_ad_value[k] = -1;
         tag_ch_sw_gate_[i].position_position_sample[k] = -1;
         tag_ch_sw_gate_[i].position_start_sample[k] = -1;
         tag_ch_sw_gate_[i].position_alarm[k] = -1;
      }
   }

   n_bytes = FATCFG_SIZE + 1;
	if (FS_Read(fs_, (char*)str,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data_size);
	if (FS_Read(fs_, (char*)&data_size,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(TTAG_ScanSWGate)) 
   {
	   if (data_size != sizeof(TTAG_ScanSWGate_32bits)) return ELOG(charEUT_FILE,EUT_FILE);
      TTAG_ScanSWGate_32bits scan_sw_date;
      // Read 'TTAG_ScanSWGate' Blocks
      for (j=0; j<n_channels_; j++)
      {
         n_bytes = sizeof(scan_sw_date);
         if (FS_Read(fs_, (char*)&scan_sw_date,n_bytes) != n_bytes)
            return ELOG(charEUT_FILE,EUT_FILE);

         tag_ch_sw_gate_[j].n_gates = scan_sw_date.n_gates;
         tag_ch_sw_gate_[j].size_data_peak_ad_value = scan_sw_date.size_data_peak_ad_value;
         tag_ch_sw_gate_[j].size_data_position_sample = scan_sw_date.size_data_position_sample;
         tag_ch_sw_gate_[j].size_data_start_sample = scan_sw_date.size_data_start_sample;
         tag_ch_sw_gate_[j].size_data_alarm = scan_sw_date.size_data_alarm;
         for (i=0; i<FAT_MAX_N_SW_GATES; i++)
         {
            tag_ch_sw_gate_[j].position_peak_ad_value[i] = scan_sw_date.position_peak_ad_value[i];
            tag_ch_sw_gate_[j].position_position_sample[i] = scan_sw_date.position_position_sample[i];
            tag_ch_sw_gate_[j].position_start_sample[i] = scan_sw_date.position_start_sample[i];
            tag_ch_sw_gate_[j].position_alarm[i] = scan_sw_date.position_alarm[i];
            tag_ch_sw_gate_[j].n_data_peak_ad_value[i] = scan_sw_date.n_data_peak_ad_value[i];
            tag_ch_sw_gate_[j].n_data_position_sample[i] = scan_sw_date.n_data_position_sample[i];
            tag_ch_sw_gate_[j].n_data_start_sample[i] = scan_sw_date.n_data_start_sample[i];
            tag_ch_sw_gate_[j].n_data_alarm[i] = scan_sw_date.n_data_alarm[i];
         }
      }
   }   
   else
   {
      // Read 'TTAG_ScanSWGate' Blocks
      for (j=0; j<n_channels_; j++)
      {
         n_bytes = sizeof(tag_ch_sw_gate_[j]);
         if (FS_Read(fs_, (char*)&tag_ch_sw_gate_[j],n_bytes) != n_bytes)
            return ELOG(charEUT_FILE,EUT_FILE);
      }
   }

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- FAT Global Data

   n_bytes = FATCFG_SIZE + 1;
	if (FS_Read(fs_, (char*)str,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data_size);
	if (FS_Read(fs_, (char*)&data_size,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(TTAG_Global)) return ELOG(charEUT_FILE,EUT_FILE);

   for (j=0; j<FAT_MAX_N_ENCODERS; j++)
      tag_gb_.scan_encoder_value.position[j] = -1;
   for (j=0; j<FAT_MAX_N_ENCODERS; j++)
      tag_gb_.scan_encoder_index.position[j] = -1;
   tag_gb_.scan_counter.position = -1;
   tag_gb_.scan_time_stamp.position = -1;
   tag_gb_.scan_status.position = -1;
   tag_gb_.scan_control.position = -1;

   n_bytes = sizeof(tag_gb_);
   if (FS_Read(fs_, (char*)&tag_gb_,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = FATCFG_SIZE + 1;
	memset(str, 0, n_bytes);
	if (FS_Read(fs_, (char*)str,n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,FATCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data);
	if (FS_Read(fs_, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != FATCFG_fCFG) return ELOG(charEUT_FILE,EUT_FILE);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::ReadDataConfig (void)
{
char version[255];
int result;
int64 file_position;

#if defined(_MSC_VER)
   if (this->fs_.operator ->() == nullptr)
#else
   if (this->fs_ == NULL)
#endif
      return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

   if ((result = GetFileFormatVersion (version, &file_position)) < 0)
   {
      Close();
      if ((file_v5_ = new C_FAT_v5(this->file_)) != NULL)
      {
         if ((result = file_v5_->GetError()) < 0)
         {
            delete file_v5_;
            file_v5_ = NULL;
            if ((file_v6_ = new C_FAT_v6(this->file_)) != NULL)
            {
               if ((result = file_v6_->GetError()) < 0)
               {
                  delete file_v6_;
                  file_v6_ = NULL;
                  return RLOG(result);
               }
            }
            else return RLOG(result);
         }
      }
      else if ((file_v6_ = new C_FAT_v6(this->file_)) != NULL)
      {
         if ((result = file_v6_->GetError()) < 0)
         {
            delete file_v6_;
            file_v6_ = NULL;
            return RLOG(result);
         }
      }
      else return ELOG(charEUT_FILE,EUT_FILE);
      return EUT_NONE;
   }

   switch (version[FATCFG_VERSION_Version])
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
   case '4':
      Close();
      if ((file_v4_ = new C_FAT_v4(this->file_)) != NULL)
      {
         if ((result = file_v4_->GetError()) < 0)
         {
            delete file_v4_;
            file_v4_ = NULL;
            return RLOG(result);
         }
      }
      else return ELOG(charEUT_FILE,EUT_FILE);
      break;
   case '5':
      Close();
      if ((file_v5_ = new C_FAT_v5(this->file_)) != NULL)
      {
         if ((result = file_v5_->GetError()) < 0)
         {
            delete file_v5_;
            file_v5_ = NULL;
            return RLOG(result);
         }
      }
      else return ELOG(charEUT_FILE,EUT_FILE);
      break;
   case '6':
      Close();
      if ((file_v6_ = new C_FAT_v6(this->file_)) != NULL)
      {
         if ((result = file_v6_->GetError()) < 0)
         {
            delete file_v6_;
            file_v6_ = NULL;
            return RLOG(result);
         }
      }
      else return ELOG(charEUT_FILE,EUT_FILE);
      break;
   case '7':
      Close();
      if ((file_v7_ = new C_FAT_v7(this->file_)) != NULL)
      {
         if ((result = file_v7_->GetError()) < 0)
         {
            delete file_v7_;
            file_v7_ = NULL;
            return RLOG(result);
         }
      }
      else return ELOG(charEUT_FILE, EUT_FILE);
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
int C_FAT::OpenRD (void)
{
int result;

#if defined(_MSC_VER)
   if (this->fs_.operator ->() == nullptr)
   //if (static_cast<TFileStream ^>(fs_) == nullptr)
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
   if ((fs_= OpenFileStream(this->file_, FS_OpenRead)) == NULL) return ELOG(charEUT_FILE, EUT_FILE);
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
int C_FAT::OpenWR (void)
{
int result;

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      delete this->fs_;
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
int C_FAT::OpenEmpty (void)
{
unsigned char data;
unsigned long i, data_size, n_bytes;
time_t fh;
char str[255];
int j, result;
TTAG_ScanData tag_ch_data;
TTAG_ScanHWGate tag_ch_hw_gate;
TTAG_ScanSWGate tag_ch_sw_gate;
TTAG_Global tag_gb;
int64 file_position;

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      delete this->fs_;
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

	data = FATCFG_iCFG;
   n_bytes = sizeof(data);
   if (FS_Write(fs_,(char *)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   n_bytes = FATCFG_ACQ_SIZE + 1;
   if (FS_Write(fs_,(char *)FATCFG_ACQ, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   if ((result = WriteField (fs_, (char*)FATCFG_VERSION, FATCFG_VERSION_SIZE+1)) < 0)
      return RLOG(result);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, FATCFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

   if ((result = WriteField (fs_, str, (unsigned long)strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- User Position

   file_position_.end_file_position = fs_->Position;
   file_position_.end_file = -1;
   if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

   file_position_.user_file_position = fs_->Position;
   file_position_.user_file.resize(USER_POSITION_NUMBER, -1);
   if ((result = WriteField (fs_, file_position_.user_file)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Data Config

// Acquisition Type
   if ((result = WriteField (fs_, this->type_)) < 0) return RLOG(result);

// Channels Number
   if ((result = WriteField (fs_, this->n_channels_)) < 0) return RLOG(result);

// Samples Number
   if ((result = WriteField (fs_, &this->n_samples_[0], this->n_channels_)) < 0)
      return RLOG(result);

// Sampling Frequency
   if ((result = WriteField (fs_, &this->sampling_frequency_[0], (unsigned long)this->n_channels_)) < 0)
      return RLOG(result);

// Reduction Factor
   if ((result = WriteField (fs_, &this->reduction_factor_[0], (unsigned long)this->n_channels_)) < 0)
      return RLOG(result);

// Start Range
   if ((result = WriteField (fs_, &this->start_range_[0], this->n_channels_)) < 0)
      return RLOG(result);

// End Range
   if ((result = WriteField (fs_, &this->end_range_[0], this->n_channels_)) < 0)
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
// ----- FAT Channel Data

   tag_ch_data_position_.resize(this->n_channels_);
   for (i=0; i<(unsigned long)this->n_channels_; i++)
      tag_ch_data_position_[i].resize(this->n_lines_aux_);

   // Scan data
   tag_ch_data.position = -1;
   tag_ch_data.size_data = 0;
   tag_ch_data.n_samples = 0;
   tag_ch_data.n_ascan = 0;
   tag_ch_data.n_bscan = 0;
   tag_ch_data.n_data = 0;

   n_bytes = FATCFG_SIZE + 1;
   if (FS_Write(fs_,(char*)FATCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

	data = FATCFG_iCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   data_size = sizeof(TTAG_ScanData);
   n_bytes = sizeof(data_size);
   if (FS_Write(fs_,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   // Write 'TTAG_ScanData' Blocks
   for (i=0; i<this->n_lines_aux_; i++)
   {
      for (j=0; j<this->n_channels_; j++)
      {
         this->tag_ch_data_position_[j][i] = fs_->Position;

         n_bytes = sizeof(tag_ch_data);
         if (FS_Write(fs_,(char*)&tag_ch_data, n_bytes) != n_bytes)
            return ELOG(charEUT_FILE, EUT_FILE);
      }
   }

	data = FATCFG_fCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

// _____________________________________________________________________________
// ----- FAT Channel HW Gate

   tag_ch_hw_gate_position_.resize(this->n_channels_);

   // HW Gates
   for (i=0; i<FAT_MAX_N_HW_GATES; i++)
   {
      tag_ch_hw_gate.position_peak_ad_value[i] = -1;
      tag_ch_hw_gate.position_position_sample[i] = -1;
      tag_ch_hw_gate.position_start_sample[i] = -1;
      tag_ch_hw_gate.position_alarm[i] = -1;
      tag_ch_hw_gate.n_data_peak_ad_value[i] = 0;
      tag_ch_hw_gate.n_data_position_sample[i] = 0;
      tag_ch_hw_gate.n_data_start_sample[i] = 0;
      tag_ch_hw_gate.n_data_alarm[i] = 0;
   }
   tag_ch_hw_gate.n_gates = 0;
   tag_ch_hw_gate.size_data_peak_ad_value = 0;
   tag_ch_hw_gate.size_data_position_sample = 0;
   tag_ch_hw_gate.size_data_start_sample = 0;
   tag_ch_hw_gate.size_data_alarm = 0;

   n_bytes = FATCFG_SIZE + 1;
   if (FS_Write(fs_,(char*)FATCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

	data = FATCFG_iCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   data_size = sizeof(TTAG_ScanHWGate);
   n_bytes = sizeof(data_size);
   if (FS_Write(fs_,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   // Write 'TTAG_ScanHWGate' Blocks
   for (j=0; j<this->n_channels_; j++)
   {
      this->tag_ch_hw_gate_position_[j] = fs_->Position;

      n_bytes = sizeof(tag_ch_hw_gate);
      if (FS_Write(fs_,(char*)&tag_ch_hw_gate, n_bytes) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);
   }

	data = FATCFG_fCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

// _____________________________________________________________________________
// ----- FAT Channel SW Gate

   tag_ch_sw_gate_position_.resize(this->n_channels_);

   // SW Gates
   for (i=0; i<FAT_MAX_N_SW_GATES; i++)
   {
      tag_ch_sw_gate.position_peak_ad_value[i] = -1;
      tag_ch_sw_gate.position_position_sample[i] = -1;
      tag_ch_sw_gate.position_start_sample[i] = -1;
      tag_ch_sw_gate.position_alarm[i] = -1;
      tag_ch_sw_gate.n_data_peak_ad_value[i] = 0;
      tag_ch_sw_gate.n_data_position_sample[i] = 0;
      tag_ch_sw_gate.n_data_start_sample[i] = 0;
      tag_ch_sw_gate.n_data_alarm[i] = 0;
   }
   tag_ch_sw_gate.n_gates = 0;
   tag_ch_sw_gate.size_data_peak_ad_value = 0;
   tag_ch_sw_gate.size_data_position_sample = 0;
   tag_ch_sw_gate.size_data_start_sample = 0;
   tag_ch_sw_gate.size_data_alarm = 0;

   n_bytes = FATCFG_SIZE + 1;
   if (FS_Write(fs_,(char*)FATCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

	data = FATCFG_iCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   data_size = sizeof(TTAG_ScanSWGate);
   n_bytes = sizeof(data_size);
   if (FS_Write(fs_,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   // Write 'TTAG_ScanSWGate' Blocks
   for (j=0; j<this->n_channels_; j++)
   {
      this->tag_ch_sw_gate_position_[j] = fs_->Position;

      n_bytes = sizeof(tag_ch_sw_gate);
      if (FS_Write(fs_,(char*)&tag_ch_sw_gate, n_bytes) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);
   }

	data = FATCFG_fCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

// _____________________________________________________________________________
// ----- FAT Global Data

   n_bytes = FATCFG_SIZE + 1;
   if (FS_Write(fs_,(char*)FATCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

	data = FATCFG_iCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   data_size = sizeof(TTAG_Global);
   n_bytes = sizeof(data_size);
   if (FS_Write(fs_,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

   // Encoders
   for (i=0; i<FAT_MAX_N_ENCODERS; i++)
   {
      tag_gb.scan_encoder_value.position[i] = -1;
      tag_gb.scan_encoder_value.n_data[i] = 0;
   }
   tag_gb.scan_encoder_value.n_encoders = 0;
   tag_gb.scan_encoder_value.size_data = 0;

   for (i=0; i<FAT_MAX_N_ENCODERS; i++)
   {
      tag_gb.scan_encoder_index.position[i] = -1;
      tag_gb.scan_encoder_index.n_data[i] = 0;
   }
   tag_gb.scan_encoder_index.n_encoders = 0;
   tag_gb.scan_encoder_index.size_data = 0;

   // Counter
   tag_gb.scan_counter.position = -1;
   tag_gb.scan_counter.size_data = 0;
   tag_gb.scan_counter.n_data = 0;

   // Time Stamp
   tag_gb.scan_time_stamp.position = -1;
   tag_gb.scan_time_stamp.size_data = 0;
   tag_gb.scan_time_stamp.n_data = 0;

   // Status
   tag_gb.scan_status.position = -1;
   tag_gb.scan_status.size_data = 0;
   tag_gb.scan_status.n_data = 0;

   // Control
   tag_gb.scan_control.position = -1;
   tag_gb.scan_control.size_data = 0;
   tag_gb.scan_control.n_data = 0;

   this->tag_gb_position_ = fs_->Position;

   n_bytes = sizeof(tag_gb);
   if (FS_Write(fs_,(char*)&tag_gb, n_bytes) != n_bytes)
      return ELOG(charEUT_FILE, EUT_FILE);

	data = FATCFG_fCAMPO;
   n_bytes = sizeof(data);
   if (FS_Write(fs_,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = FATCFG_SIZE + 1;
   if (FS_Write(fs_,(char*)FATCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

	data = FATCFG_fCFG;
   n_bytes = sizeof(data);
	if (FS_Write(fs_,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- End Scan Data File Position

   this->file_position_.end_file = fs_->Position;

   if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
      return ELOG(charEUT_FILE,EUT_FILE);

   if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

   if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
      return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- UT Config

   if ((result = SaveLastPosition(USER_POSITION_UTConfig)) < 0) {RLOG(result);}
   else if ((file_position = UT_SaveConfig(fs_)) < 0) {RLOG((int)file_position);}

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::Write_TriggerLineScanData (   CPtr *ptrbuffer,
                              int ch,
                              int line,
                              unsigned long n_ascan,
                              unsigned long n_bscan)
{
int result;
int64 n_written_bytes, position, position_tag;
unsigned long n_bytes, data_size, n_data;
char *ptr_data = NULL;

   if (ptrbuffer == NULL) return EUT_NONE;
   if (this->write_end_) return EUT_NONE;
try
{
   if (ch >= this->tag_ch_data_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (ch >= this->n_samples_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   if ((unsigned long)line >= this->n_lines_aux_)
      return ELOG(charEUT_RANGE, EUT_RANGE);

   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

   if (line < this->tag_ch_data_[ch].size())
   {
// _____________________________________________________________________________
// TAG Channel Data

// TAG --> (Scan Data)
      this->tag_ch_data_[ch][line].size_data = sizeof(short int);
      this->tag_ch_data_[ch][line].n_samples = this->n_samples_[ch];
      this->tag_ch_data_[ch][line].n_ascan = n_ascan;
      this->tag_ch_data_[ch][line].n_bscan = n_bscan;

// DATA -> (Scan Data) Escribe los datos del B-Scan
      position_tag = tag_ch_data_[ch][line].position;
      n_data = n_samples_[ch] * n_ascan * n_bscan;
      n_data = n_data > ptrbuffer->n_data ? ptrbuffer->n_data : n_data;
      data_size = ptrbuffer->data_size;
      ptr_data = (char *)ptrbuffer->data;
      if (position_tag < 0 || this->tag_ch_data_[ch][line].n_data > n_data)
      {
         tag_ch_data_[ch][line].position = fs_->Position;

         n_bytes = data_size * n_data;
         if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
            return ELOG(charEUT_FILE, EUT_FILE);

         // FAT File End Position
         this->file_position_.end_file = fs_->Position;

         if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
            {ELOG(charEUT_FILE, EUT_FILE);}

         if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

         if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
            return ELOG(charEUT_FILE,EUT_FILE);
      }
      else
      {
         position = fs_->Position;

         if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
            return ELOG(charEUT_FILE, EUT_FILE);

         n_bytes = data_size * n_data;//sizeof(short int) * n_data;
         if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
            return ELOG(charEUT_FILE, EUT_FILE);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE, EUT_FILE);
      }
      tag_ch_data_[ch][line].n_data = n_data;

// TAG -> Escribe los datos de la estructura 'TTAG_Channel'
      position = fs_->Position;
      if (FS_Seek(fs_, this->tag_ch_data_position_[ch][line], FS_SeekBegin) != this->tag_ch_data_position_[ch][line])
         {ELOG(charEUT_FILE, EUT_FILE);}

      n_bytes = sizeof(this->tag_ch_data_[ch][line]);
      if ((n_written_bytes = FS_Write(fs_,(char*)&this->tag_ch_data_[ch][line], n_bytes)) != n_bytes)
         {ELOG(charEUT_FILE, EUT_FILE);}

      if (FS_Seek(fs_, position, FS_SeekBegin) != position)
         {ELOG(charEUT_FILE, EUT_FILE);}
   }
}
__finally
{
   //if (fs_ != NULL) FlushFileBuffers((HANDLE)fs_->Handle);
   FS_Flush(fs_);
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::Write_SWGate (vector<TPtrBufferGate> &ptrbuffer, int ch)
{
int i, result, n_sw_gates;
int64 n_written_bytes, position, position_tag;
unsigned long n_bytes, data_size, n_data;
char *ptr_data = NULL;

   if (this->write_end_) return EUT_NONE;
try
{
   if (ch >= this->tag_ch_sw_gate_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// TAG Channel SW Gate

// TAG --> (Scan SW Gate)
   if ((n_sw_gates = (int)ptrbuffer.size()) > 0)
   {
      if (n_sw_gates >= FAT_MAX_N_SW_GATES) n_sw_gates = FAT_MAX_N_SW_GATES - 1;

      this->tag_ch_sw_gate_[ch].n_gates = n_sw_gates;
      this->tag_ch_sw_gate_[ch].size_data_peak_ad_value = sizeof(short int);
      this->tag_ch_sw_gate_[ch].size_data_position_sample = sizeof(short int);
      this->tag_ch_sw_gate_[ch].size_data_start_sample = sizeof(unsigned short);
      this->tag_ch_sw_gate_[ch].size_data_alarm = sizeof(unsigned short);

// DATA -> (Scan SW gate) Escribe los datos de las puertas software
      for (i=0; i<n_sw_gates; i++)
      {
         if (ptrbuffer[i].peak_ad_value != NULL)
         {
            position_tag = tag_ch_sw_gate_[ch].position_peak_ad_value[i];
            n_data = ptrbuffer[i].peak_ad_value->n_data;
            data_size = ptrbuffer[i].peak_ad_value->data_size;
            ptr_data = (char *)ptrbuffer[i].peak_ad_value->data;
            if (  position_tag < 0 ||
                  tag_ch_sw_gate_[ch].n_data_peak_ad_value[i] <  n_data)
            {
               tag_ch_sw_gate_[ch].position_peak_ad_value[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_ch_sw_gate_[ch].n_data_peak_ad_value[i] = n_data;
         }

         if (ptrbuffer[i].position_sample != NULL)
         {
            position_tag = tag_ch_sw_gate_[ch].position_position_sample[i];
            n_data = ptrbuffer[i].position_sample->n_data;
            data_size = ptrbuffer[i].position_sample->data_size;
            ptr_data = (char *)ptrbuffer[i].position_sample->data;
            if (  position_tag < 0 ||
                  tag_ch_sw_gate_[ch].n_data_position_sample[i] <  n_data)
            {
               tag_ch_sw_gate_[ch].position_position_sample[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_ch_sw_gate_[ch].n_data_position_sample[i] = n_data;
         }

         if (ptrbuffer[i].start_sample != NULL)
         {
            position_tag = tag_ch_sw_gate_[ch].position_start_sample[i];
            n_data = ptrbuffer[i].start_sample->n_data;
            data_size = ptrbuffer[i].start_sample->data_size;
            ptr_data = (char *)ptrbuffer[i].start_sample->data;
            if (  position_tag < 0 ||
                  tag_ch_sw_gate_[ch].n_data_start_sample[i] <  n_data)
            {
               tag_ch_sw_gate_[ch].position_start_sample[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_ch_sw_gate_[ch].n_data_start_sample[i] = n_data;
         }

         if (ptrbuffer[i].alarm != NULL)
         {
            position_tag = tag_ch_sw_gate_[ch].position_alarm[i];
            n_data = ptrbuffer[i].alarm->n_data;
            data_size = ptrbuffer[i].alarm->data_size;
            ptr_data = (char *)ptrbuffer[i].alarm->data;
            if (  position_tag < 0 ||
                  tag_ch_sw_gate_[ch].n_data_alarm[i] <  n_data)
            {
               tag_ch_sw_gate_[ch].position_alarm[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_ch_sw_gate_[ch].n_data_alarm[i] = n_data;
         }
      }
   }

// TAG -> Escribe los datos de la estructura 'TTAG_Channel'
   position = fs_->Position;
   if (FS_Seek(fs_, this->tag_ch_sw_gate_position_[ch], FS_SeekBegin) != this->tag_ch_sw_gate_position_[ch])
      {ELOG(charEUT_FILE, EUT_FILE);}

   n_bytes = sizeof(this->tag_ch_sw_gate_[ch]);
   if ((n_written_bytes = FS_Write(fs_,(char*)&this->tag_ch_sw_gate_[ch], n_bytes)) != n_bytes)
      {ELOG(charEUT_FILE, EUT_FILE);}

   if (FS_Seek(fs_, position, FS_SeekBegin) != position)
      {ELOG(charEUT_FILE, EUT_FILE);}
}
__finally
{
   for (i=0; i<ptrbuffer.size(); i++)
   {
      if (ptrbuffer[i].peak_ad_value != NULL) ptrbuffer[i].peak_ad_value->Release();
      if (ptrbuffer[i].position_sample != NULL) ptrbuffer[i].position_sample->Release();
      if (ptrbuffer[i].start_sample != NULL) ptrbuffer[i].start_sample->Release();
      if (ptrbuffer[i].end_sample != NULL) ptrbuffer[i].end_sample->Release();
      if (ptrbuffer[i].alarm != NULL) ptrbuffer[i].alarm->Release();
   }
   FS_Flush(fs_);
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::Write_HWGate (vector<TPtrBufferGate> &ptrbuffer, int ch)
{
int i, result, n_hw_gates;
int64 n_written_bytes, position, position_tag;
unsigned long n_bytes, data_size, n_data;
char *ptr_data = NULL;

   if (this->write_end_) return EUT_NONE;
try
{
   if (ch >= this->tag_ch_hw_gate_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// TAG Channel HW Gate

// TAG --> (Scan HW Gate)
   if ((n_hw_gates = (int)ptrbuffer.size()) > 0)
   {
      if (n_hw_gates >= FAT_MAX_N_HW_GATES) n_hw_gates = FAT_MAX_N_HW_GATES - 1;

      this->tag_ch_hw_gate_[ch].n_gates = n_hw_gates;
      this->tag_ch_hw_gate_[ch].size_data_peak_ad_value = sizeof(short int);
      this->tag_ch_hw_gate_[ch].size_data_position_sample = sizeof(short int);
      this->tag_ch_hw_gate_[ch].size_data_start_sample = sizeof(unsigned short);
      this->tag_ch_hw_gate_[ch].size_data_alarm = sizeof(unsigned short);

// DATA -> (Scan HW gate) Escribe los datos de las puertas software
      for (i=0; i<n_hw_gates; i++)
      {
         if (ptrbuffer[i].peak_ad_value != NULL)
         {
            position_tag = tag_ch_hw_gate_[ch].position_peak_ad_value[i];
            n_data = ptrbuffer[i].peak_ad_value->n_data;
            data_size = ptrbuffer[i].peak_ad_value->data_size;
            ptr_data = (char *)ptrbuffer[i].peak_ad_value->data;
            if (  position_tag < 0 ||
                  tag_ch_hw_gate_[ch].n_data_peak_ad_value[i] <  n_data)
            {
               tag_ch_hw_gate_[ch].position_peak_ad_value[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_ch_hw_gate_[ch].n_data_peak_ad_value[i] = n_data;
         }

         if (ptrbuffer[i].position_sample != NULL)
         {
            position_tag = tag_ch_hw_gate_[ch].position_position_sample[i];
            n_data = ptrbuffer[i].position_sample->n_data;
            data_size = ptrbuffer[i].position_sample->data_size;
            ptr_data = (char *)ptrbuffer[i].position_sample->data;
            if (  position_tag < 0 ||
                  tag_ch_hw_gate_[ch].n_data_position_sample[i] <  n_data)
            {
               tag_ch_hw_gate_[ch].position_position_sample[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_ch_hw_gate_[ch].n_data_position_sample[i] = n_data;
         }

         if (ptrbuffer[i].start_sample != NULL)
         {
            position_tag = tag_ch_hw_gate_[ch].position_start_sample[i];
            n_data = ptrbuffer[i].start_sample->n_data;
            data_size = ptrbuffer[i].start_sample->data_size;
            ptr_data = (char *)ptrbuffer[i].start_sample->data;
            if (  position_tag < 0 ||
                  tag_ch_hw_gate_[ch].n_data_start_sample[i] <  n_data)
            {
               tag_ch_hw_gate_[ch].position_start_sample[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_ch_hw_gate_[ch].n_data_start_sample[i] = n_data;
         }

         if (ptrbuffer[i].alarm != NULL)
         {
            position_tag = tag_ch_hw_gate_[ch].position_alarm[i];
            n_data = ptrbuffer[i].alarm->n_data;
            data_size = ptrbuffer[i].alarm->data_size;
            ptr_data = (char *)ptrbuffer[i].alarm->data;
            if (  position_tag < 0 ||
                  tag_ch_hw_gate_[ch].n_data_alarm[i] <  n_data)
            {
               tag_ch_hw_gate_[ch].position_alarm[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_,ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_ch_hw_gate_[ch].n_data_alarm[i] = n_data;
         }
      }
   }

// TAG -> Escribe los datos de la estructura 'TTAG_Channel'
   position = fs_->Position;
   if (FS_Seek(fs_, this->tag_ch_hw_gate_position_[ch], FS_SeekBegin) != this->tag_ch_hw_gate_position_[ch])
      {ELOG(charEUT_FILE, EUT_FILE);}

   n_bytes = sizeof(this->tag_ch_hw_gate_[ch]);
   if ((n_written_bytes = FS_Write(fs_,(char*)&this->tag_ch_hw_gate_[ch], n_bytes)) != n_bytes)
      {ELOG(charEUT_FILE, EUT_FILE);}

   if (FS_Seek(fs_, position, FS_SeekBegin) != position)
      {ELOG(charEUT_FILE, EUT_FILE);}
}
__finally
{
   for (i=0; i<ptrbuffer.size(); i++)
   {
      if (ptrbuffer[i].peak_ad_value != NULL) ptrbuffer[i].peak_ad_value->Release();
      if (ptrbuffer[i].position_sample != NULL) ptrbuffer[i].position_sample->Release();
      if (ptrbuffer[i].start_sample != NULL) ptrbuffer[i].start_sample->Release();
      if (ptrbuffer[i].end_sample != NULL) ptrbuffer[i].end_sample->Release();
      if (ptrbuffer[i].alarm != NULL) ptrbuffer[i].alarm->Release();
   }
   FS_Flush(fs_);
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::Write_EncoderValue(vector<CPtr *> &ptrbuffer)
{
int i, result, n_encoders;
int64 n_written_bytes, position, position_tag;
unsigned long n_bytes, data_size, n_data;
unsigned char *ptr_data = NULL;

   if (this->write_end_) return EUT_NONE;
try
{
   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// TAG Global Data

// TAG --> (Scan Encoder)
   if ((n_encoders = (int)ptrbuffer.size()) > 0)
   {
      if (n_encoders >= FAT_MAX_N_ENCODERS) n_encoders = FAT_MAX_N_ENCODERS - 1;
      this->tag_gb_.scan_encoder_value.n_encoders = n_encoders;
      this->tag_gb_.scan_encoder_value.size_data = sizeof(long);

// DATA -> (Scan Encoder Value) Escribe los datos de los encoders
      for (i=0; i<n_encoders && FAT_MAX_N_ENCODERS; i++)
      {
         if (ptrbuffer[i] != NULL)
         {
            position_tag = tag_gb_.scan_encoder_value.position[i];
            n_data = ptrbuffer[i]->n_data;
            data_size = ptrbuffer[i]->data_size;
            ptr_data = ptrbuffer[i]->data;
            if (  position_tag < 0 ||
                  tag_gb_.scan_encoder_value.n_data[i] <  n_data)
            {
               tag_gb_.scan_encoder_value.position[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_gb_.scan_encoder_value.n_data[i] =  n_data;
         }
      }
   }

// TAG -> Escribe los datos de la estructura 'TTAG_Global'
   position = fs_->Position;

   if (FS_Seek(fs_, this->tag_gb_position_, FS_SeekBegin) != this->tag_gb_position_)
      {ELOG(charEUT_FILE, EUT_FILE);}

   n_bytes = sizeof(this->tag_gb_);
   if ((n_written_bytes = FS_Write(fs_,(char*)&this->tag_gb_, n_bytes)) != n_bytes)
      {ELOG(charEUT_FILE, EUT_FILE);}

   if (FS_Seek(fs_, position, FS_SeekBegin) != position)
      {ELOG(charEUT_FILE, EUT_FILE);}
}
__finally
{
   for (i=0; i<ptrbuffer.size(); i++)
   {
      if (ptrbuffer[i] != NULL) ptrbuffer[i]->Release();
   }
   FS_Flush(fs_);
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::Write_EncoderIndex(vector<CPtr *> &ptrbuffer)
{
int i, result, n_encoders;
int64 n_written_bytes, position, position_tag;
unsigned long n_bytes, data_size, n_data;
unsigned char *ptr_data = NULL;

   if (this->write_end_) return EUT_NONE;
try
{
   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// TAG Global Data

// TAG --> (Scan Encoder)
   if ((n_encoders = (int)ptrbuffer.size()) > 0)
   {
      if (n_encoders >= FAT_MAX_N_ENCODERS) n_encoders = FAT_MAX_N_ENCODERS - 1;
      this->tag_gb_.scan_encoder_index.n_encoders = n_encoders;
      this->tag_gb_.scan_encoder_index.size_data = sizeof(unsigned long);

// DATA -> (Scan Encoder Index) Escribe los datos de los encoders
      for (i=0; i<n_encoders && FAT_MAX_N_ENCODERS; i++)
      {
         if (ptrbuffer[i] != NULL)
         {
            position_tag = tag_gb_.scan_encoder_index.position[i];
            n_data = ptrbuffer[i]->n_data;
            data_size = ptrbuffer[i]->data_size;
            ptr_data = ptrbuffer[i]->data;
            if (  position_tag < 0 ||
                  tag_gb_.scan_encoder_index.n_data[i] <  n_data)
            {
               tag_gb_.scan_encoder_index.position[i] = fs_->Position;

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               // FAT File End Position
               this->file_position_.end_file = fs_->Position;

               if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
                  {ELOG(charEUT_FILE, EUT_FILE);}

               if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

               if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
                  return ELOG(charEUT_FILE,EUT_FILE);
            }
            else
            {
               position = fs_->Position;

               if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
                  return ELOG(charEUT_FILE, EUT_FILE);

               n_bytes = data_size * n_data;
               if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
                  return ELOG(charEUT_FILE, EUT_FILE);

               if (FS_Seek(fs_, position, FS_SeekBegin) != position)
                  return ELOG(charEUT_FILE, EUT_FILE);
            }
            tag_gb_.scan_encoder_index.n_data[i] =  n_data;
         }
      }
   }

// TAG -> Escribe los datos de la estructura 'TTAG_Global'
   position = fs_->Position;

   if (FS_Seek(fs_, this->tag_gb_position_, FS_SeekBegin) != this->tag_gb_position_)
      {ELOG(charEUT_FILE, EUT_FILE);}

   n_bytes = sizeof(this->tag_gb_);
   if ((n_written_bytes = FS_Write(fs_,(char*)&this->tag_gb_, n_bytes)) != n_bytes)
      {ELOG(charEUT_FILE, EUT_FILE);}

   if (FS_Seek(fs_, position, FS_SeekBegin) != position)
      {ELOG(charEUT_FILE, EUT_FILE);}
}
__finally
{
   for (i=0; i<ptrbuffer.size(); i++)
   {
      if (ptrbuffer[i] != NULL) ptrbuffer[i]->Release();
   }
   FS_Flush(fs_);
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::Write_Counter(CPtr *ptrbuffer)
{
int result;
int64 n_written_bytes, position, position_tag;
unsigned long n_bytes, data_size, n_data;
unsigned char *ptr_data = NULL;

   if (ptrbuffer == NULL) return EUT_NONE;
   if (this->write_end_) return EUT_NONE;
try
{
   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// TAG Global Data

// TAG --> (Scan Counter)
   this->tag_gb_.scan_counter.size_data = sizeof(unsigned long);

// DATA -> (Scan Counter) Escribe los datos del contador de tramas
   position_tag = tag_gb_.scan_counter.position;
   n_data = ptrbuffer->n_data;
   data_size = ptrbuffer->data_size;
   ptr_data = ptrbuffer->data;
   if (  position_tag < 0 ||
         tag_gb_.scan_counter.n_data <  n_data)
   {
      tag_gb_.scan_counter.position = fs_->Position;

      n_bytes = data_size * n_data;
      if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);

      // FAT File End Position
      this->file_position_.end_file = fs_->Position;

      if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
         {ELOG(charEUT_FILE, EUT_FILE);}

      if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

      if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
         return ELOG(charEUT_FILE,EUT_FILE);
   }
   else
   {
      position = fs_->Position;

      if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
         return ELOG(charEUT_FILE, EUT_FILE);

      n_bytes = data_size * n_data;
      if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);

      if (FS_Seek(fs_, position, FS_SeekBegin) != position)
         return ELOG(charEUT_FILE, EUT_FILE);
   }
   tag_gb_.scan_counter.n_data =  n_data;

// TAG -> Escribe los datos de la estructura 'TTAG_Global'
   position = fs_->Position;

   if (FS_Seek(fs_, this->tag_gb_position_, FS_SeekBegin) != this->tag_gb_position_)
      {ELOG(charEUT_FILE, EUT_FILE);}

   n_bytes = sizeof(this->tag_gb_);
   if ((n_written_bytes = FS_Write(fs_,(char*)&this->tag_gb_, n_bytes)) != n_bytes)
      {ELOG(charEUT_FILE, EUT_FILE);}

   if (FS_Seek(fs_, position, FS_SeekBegin) != position)
      {ELOG(charEUT_FILE, EUT_FILE);}
}
__finally
{
   if (ptrbuffer != NULL) ptrbuffer->Release();
   FS_Flush(fs_);
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::Write_TimeStamp(CPtr *ptrbuffer)
{
int result;
int64 n_written_bytes, position, position_tag;
unsigned long n_bytes, data_size, n_data;
unsigned char *ptr_data = NULL;

   if (ptrbuffer == NULL) return EUT_NONE;
   if (this->write_end_) return EUT_NONE;
try
{
   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// TAG Global Data

// TAG --> (Scan Time Stamp)
   this->tag_gb_.scan_time_stamp.size_data = sizeof(unsigned long);

// DATA -> (Scan Time Stamp) Escribe los datos del time_stamp
   position_tag = tag_gb_.scan_time_stamp.position;
   n_data = ptrbuffer->n_data;
   data_size = ptrbuffer->data_size;
   ptr_data = ptrbuffer->data;
   if (  position_tag < 0 ||
         tag_gb_.scan_time_stamp.n_data <  n_data)
   {
      tag_gb_.scan_time_stamp.position = fs_->Position;

      n_bytes = data_size * n_data;
      if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);

      // FAT File End Position
      this->file_position_.end_file = fs_->Position;

      if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
         {ELOG(charEUT_FILE, EUT_FILE);}

      if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

      if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
         return ELOG(charEUT_FILE,EUT_FILE);
   }
   else
   {
      position = fs_->Position;

      if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
         return ELOG(charEUT_FILE, EUT_FILE);

      n_bytes = data_size * n_data;
      if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);

      if (FS_Seek(fs_, position, FS_SeekBegin) != position)
         return ELOG(charEUT_FILE, EUT_FILE);
   }
   tag_gb_.scan_time_stamp.n_data =  n_data;

// TAG -> Escribe los datos de la estructura 'TTAG_Global'
   position = fs_->Position;

   if (FS_Seek(fs_, this->tag_gb_position_, FS_SeekBegin) != this->tag_gb_position_)
      {ELOG(charEUT_FILE, EUT_FILE);}

   n_bytes = sizeof(this->tag_gb_);
   if ((n_written_bytes = FS_Write(fs_,(char*)&this->tag_gb_, n_bytes)) != n_bytes)
      {ELOG(charEUT_FILE, EUT_FILE);}

   if (FS_Seek(fs_, position, FS_SeekBegin) != position)
      {ELOG(charEUT_FILE, EUT_FILE);}
}
__finally
{
   if (ptrbuffer != NULL) ptrbuffer->Release();
   FS_Flush(fs_);
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::Write_Status(CPtr *ptrbuffer)
{
int result;
int64 n_written_bytes, position, position_tag;
unsigned long n_bytes, data_size, n_data;
unsigned char *ptr_data = NULL;

   if (ptrbuffer == NULL) return EUT_NONE;
   if (this->write_end_) return EUT_NONE;
try
{
   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// TAG Global Data

// TAG --> (Scan Status)
   this->tag_gb_.scan_status.size_data = sizeof(unsigned long);

// DATA -> (Scan Time Stamp) Escribe los datos del time_stamp
   position_tag = tag_gb_.scan_status.position;
   n_data = ptrbuffer->n_data;
   data_size = ptrbuffer->data_size;
   ptr_data = ptrbuffer->data;
   if (  position_tag < 0 ||
         tag_gb_.scan_status.n_data <  n_data)
   {
      tag_gb_.scan_status.position = fs_->Position;

      n_bytes = data_size * n_data;
      if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);

      // FAT File End Position
      this->file_position_.end_file = fs_->Position;

      if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
         {ELOG(charEUT_FILE, EUT_FILE);}

      if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

      if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
         return ELOG(charEUT_FILE,EUT_FILE);
   }
   else
   {
      position = fs_->Position;

      if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
         return ELOG(charEUT_FILE, EUT_FILE);

      n_bytes = data_size * n_data;
      if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);

      if (FS_Seek(fs_, position, FS_SeekBegin) != position)
         return ELOG(charEUT_FILE, EUT_FILE);
   }
   tag_gb_.scan_status.n_data =  n_data;

// TAG -> Escribe los datos de la estructura 'TTAG_Global'
   position = fs_->Position;

   if (FS_Seek(fs_, this->tag_gb_position_, FS_SeekBegin) != this->tag_gb_position_)
      {ELOG(charEUT_FILE, EUT_FILE);}

   n_bytes = sizeof(this->tag_gb_);
   if ((n_written_bytes = FS_Write(fs_,(char*)&this->tag_gb_, n_bytes)) != n_bytes)
      {ELOG(charEUT_FILE, EUT_FILE);}

   if (FS_Seek(fs_, position, FS_SeekBegin) != position)
      {ELOG(charEUT_FILE, EUT_FILE);}
}
__finally
{
   if (ptrbuffer != NULL) ptrbuffer->Release();
   FS_Flush(fs_);
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::Write_Control(CPtr *ptrbuffer)
{
int result;
int64 n_written_bytes, position, position_tag;
unsigned long n_bytes, data_size, n_data;
unsigned char *ptr_data = NULL;

   if (ptrbuffer == NULL) return EUT_NONE;
   if (this->write_end_) return EUT_NONE;
try
{
   this->plock->Acquire();
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->writable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenWR()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenWR()) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// TAG Global Data

// TAG --> (Scan Control)
   this->tag_gb_.scan_control.size_data = sizeof(unsigned long);

// DATA -> (Scan Time Stamp) Escribe los datos del time_stamp
   position_tag = tag_gb_.scan_control.position;
   n_data = ptrbuffer->n_data;
   data_size = ptrbuffer->data_size;
   ptr_data = ptrbuffer->data;
   if (  position_tag < 0 ||
         tag_gb_.scan_control.n_data <  n_data)
   {
      tag_gb_.scan_control.position = fs_->Position;

      n_bytes = data_size * n_data;
      if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);

      // FAT File End Position
      this->file_position_.end_file = fs_->Position;

      if (FS_Seek(fs_, file_position_.end_file_position, FS_SeekBegin) != file_position_.end_file_position)
         {ELOG(charEUT_FILE, EUT_FILE);}

      if ((result = WriteField (fs_, file_position_.end_file)) < 0) return RLOG(result);

      if (FS_Seek(fs_, file_position_.end_file, FS_SeekBegin) != file_position_.end_file)
         return ELOG(charEUT_FILE,EUT_FILE);
   }
   else
   {
      position = fs_->Position;

      if (FS_Seek(fs_, position_tag, FS_SeekBegin) != position_tag)
         return ELOG(charEUT_FILE, EUT_FILE);

      n_bytes = data_size * n_data;
      if ((n_written_bytes = FS_Write(fs_, (char *)ptr_data, n_bytes)) != n_bytes)
         return ELOG(charEUT_FILE, EUT_FILE);

      if (FS_Seek(fs_, position, FS_SeekBegin) != position)
         return ELOG(charEUT_FILE, EUT_FILE);
   }
   tag_gb_.scan_control.n_data =  n_data;

// TAG -> Escribe los datos de la estructura 'TTAG_Global'
   position = fs_->Position;

   if (FS_Seek(fs_, this->tag_gb_position_, FS_SeekBegin) != this->tag_gb_position_)
      {ELOG(charEUT_FILE, EUT_FILE);}

   n_bytes = sizeof(this->tag_gb_);
   if ((n_written_bytes = FS_Write(fs_,(char*)&this->tag_gb_, n_bytes)) != n_bytes)
      {ELOG(charEUT_FILE, EUT_FILE);}

   if (FS_Seek(fs_, position, FS_SeekBegin) != position)
      {ELOG(charEUT_FILE, EUT_FILE);}
}
__finally
{
   if (ptrbuffer != NULL) ptrbuffer->Release();
   FS_Flush(fs_);
   this->plock->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::ReadBScan (short int *data, unsigned long n_data, int ch, int line)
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
   if (file_v4_ != NULL) return file_v4_->ReadBScan(data, n_data, ch, line);
   if (file_v5_ != NULL) return file_v5_->ReadBScan(data, n_data, ch, line);
   if (file_v6_ != NULL) return file_v6_->ReadBScan(data, n_data, ch, line);
   if (file_v7_ != NULL) return file_v7_->ReadBScan(data, n_data, ch, line);
   if (ch >= this->tag_ch_data_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

   if (line < this->tag_ch_data_[ch].size())
   {
      position = this->tag_ch_data_[ch][line].position;
      size_data = this->tag_ch_data_[ch][line].size_data;
      n_data_out = this->tag_ch_data_[ch][line].n_data;
      if (position < 0)
      {
         //memset(data, 0, n_data * sizeof((*data)));
         return EUT_NONE;
      }

      if (n_data_out > n_data)
         n_data_out = n_data;
//         return ELOG(charEUT_RANGE, EUT_RANGE);
      if (size_data != sizeof((*data)))
         return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

      if (FS_Seek(fs_, position, FS_SeekBegin) != position) return ELOG(charEUT_FILE,EUT_FILE);
      n_bytes = size_data * n_data_out;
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
int C_FAT::ReadBScan (CPtr *ptr_data, int ch, int line)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data_out;
short int *data = NULL;
unsigned long n_data;

   if (ptr_data == NULL) return EUT_NONE;
   data = (short int *)ptr_data->data;
   n_data = ptr_data->n_data;

   this->plock->Acquire();
try
{
   if (file_v1_ != NULL) return file_v1_->ReadBScan(data, n_data, ch, line);
   if (file_v2_ != NULL) return file_v2_->ReadBScan(data, n_data, ch, line);
   if (file_v3_ != NULL) return file_v3_->ReadBScan(data, n_data, ch, line);
   if (file_v4_ != NULL) return file_v4_->ReadBScan(data, n_data, ch, line);
   if (file_v5_ != NULL) return file_v5_->ReadBScan(data, n_data, ch, line);
   if (file_v6_ != NULL) return file_v6_->ReadBScan(data, n_data, ch, line);
   if (file_v7_ != NULL) return file_v7_->ReadBScan(data, n_data, ch, line);
   if (ch >= this->tag_ch_data_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0) return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0) return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0) return RLOG(result);
   }

   if (line < this->tag_ch_data_[ch].size())
   {
      position = this->tag_ch_data_[ch][line].position;
      size_data = this->tag_ch_data_[ch][line].size_data;
      n_data_out = this->tag_ch_data_[ch][line].n_data;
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
      n_bytes = size_data * n_data_out;
   	if (FS_Read(fs_, (char*)data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
      return n_data_out;
   }
}
__finally
{
   this->plock->Release();
   if (ptr_data != NULL) ptr_data->Release();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::ReadEncoderValue (long *data, unsigned long n_data, int id_encoder)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->ReadEncoder (data, n_data, id_encoder, 0, n_lines_aux_ - 1);
   if (file_v3_ != NULL) return file_v3_->ReadEncoder (data, n_data, id_encoder, 0, n_lines_aux_ - 1);
   if (file_v4_ != NULL) return file_v4_->ReadEncoder (data, n_data, id_encoder, 0, n_lines_aux_ - 1);
   if (file_v5_ != NULL) return file_v5_->ReadEncoder (data, n_data, id_encoder, 0, n_lines_aux_ - 1);
   if (file_v6_ != NULL) return file_v6_->ReadEncoder (data, n_data, id_encoder);
   if (file_v7_ != NULL) return file_v7_->ReadEncoderValue(data, n_data, id_encoder);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

   if (id_encoder < FAT_MAX_N_ENCODERS)
   {
      position = this->tag_gb_.scan_encoder_value.position[id_encoder];
      size_data = this->tag_gb_.scan_encoder_value.size_data;
      n_data_out = this->tag_gb_.scan_encoder_value.n_data[id_encoder];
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

      n_bytes = size_data * n_data_out;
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
int C_FAT::ReadEncoderIndex (unsigned long *data, unsigned long n_data, int id_encoder)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v7_ != NULL) return file_v7_->ReadEncoderIndex(data, n_data, id_encoder);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

   if (id_encoder < FAT_MAX_N_ENCODERS)
   {
      position = this->tag_gb_.scan_encoder_index.position[id_encoder];
      size_data = this->tag_gb_.scan_encoder_index.size_data;
      n_data_out = this->tag_gb_.scan_encoder_index.n_data[id_encoder];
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

      n_bytes = size_data * n_data_out;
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
int C_FAT::ReadHWGate (TPtrBufferGate *ptr_hw_gate, int id_gate, int ch)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data = 0, n_data_out = 0;
short int *ptr_short = NULL, *peak_ad_value = NULL, *position_sample = NULL;
unsigned short *ptr_ushort = NULL, *start_sample = NULL, *alarm = NULL;

   if (file_v5_ != NULL) return file_v5_->ReadHWGate (ptr_hw_gate, id_gate, ch, n_lines_aux_ - 1);
   if (file_v6_ != NULL) return file_v6_->ReadHWGate (ptr_hw_gate, id_gate, ch);
   if (file_v7_ != NULL) return file_v7_->ReadHWGate(ptr_hw_gate, id_gate, ch);
   if (ptr_hw_gate == NULL) return EUT_NONE;
   this->plock->Acquire();
try
{
   if (file_v2_ != NULL)
   {
      if (ptr_hw_gate->peak_ad_value != NULL)
      {
         peak_ad_value = (short int *)ptr_hw_gate->peak_ad_value->data;
         n_data = ptr_hw_gate->peak_ad_value->n_data;
      }
      if (ptr_hw_gate->position_sample != NULL)
      {
         position_sample = (short int *)ptr_hw_gate->position_sample->data;
         n_data = ptr_hw_gate->position_sample->n_data;
      }
      if (ptr_hw_gate->start_sample != NULL)
      {
         start_sample = (unsigned short *)ptr_hw_gate->start_sample->data;
         n_data = ptr_hw_gate->start_sample->n_data;
      }
      if (ptr_hw_gate->alarm != NULL)
      {
         alarm = (unsigned short *)ptr_hw_gate->alarm->data;
         n_data = ptr_hw_gate->alarm->n_data;
      }
      return file_v2_->ReadHWGate ( peak_ad_value,
                                    position_sample,
                                    start_sample,
                                    alarm,
                                    n_data,
                                    id_gate,
                                    ch,
                                    n_lines_aux_ - 1);
   }

   if (file_v3_ != NULL)
   {
      if (ptr_hw_gate->peak_ad_value != NULL)
      {
         peak_ad_value = (short int *)ptr_hw_gate->peak_ad_value->data;
         n_data = ptr_hw_gate->peak_ad_value->n_data;
      }
      if (ptr_hw_gate->position_sample != NULL)
      {
         position_sample = (short int *)ptr_hw_gate->position_sample->data;
         n_data = ptr_hw_gate->position_sample->n_data;
      }
      if (ptr_hw_gate->start_sample != NULL)
      {
         start_sample = (unsigned short *)ptr_hw_gate->start_sample->data;
         n_data = ptr_hw_gate->start_sample->n_data;
      }
      if (ptr_hw_gate->alarm != NULL)
      {
         alarm = (unsigned short *)ptr_hw_gate->alarm->data;
         n_data = ptr_hw_gate->alarm->n_data;
      }
      return file_v3_->ReadHWGate ( peak_ad_value,
                                    position_sample,
                                    start_sample,
                                    alarm,
                                    n_data,
                                    id_gate,
                                    ch,
                                    n_lines_aux_ - 1);
   }
   if (file_v4_ != NULL)
   {
      if (ptr_hw_gate->peak_ad_value != NULL)
      {
         peak_ad_value = (short int *)ptr_hw_gate->peak_ad_value->data;
         n_data = ptr_hw_gate->peak_ad_value->n_data;
      }
      if (ptr_hw_gate->position_sample != NULL)
      {
         position_sample = (short int *)ptr_hw_gate->position_sample->data;
         n_data = ptr_hw_gate->position_sample->n_data;
      }
      if (ptr_hw_gate->start_sample != NULL)
      {
         start_sample = (unsigned short *)ptr_hw_gate->start_sample->data;
         n_data = ptr_hw_gate->start_sample->n_data;
      }
      if (ptr_hw_gate->alarm != NULL)
      {
         alarm = (unsigned short *)ptr_hw_gate->alarm->data;
         n_data = ptr_hw_gate->alarm->n_data;
      }
      return file_v4_->ReadHWGate ( peak_ad_value,
                                    position_sample,
                                    start_sample,
                                    alarm,
                                    n_data,
                                    id_gate,
                                    ch,
                                    n_lines_aux_ - 1);
   }

   if (ch >= this->tag_ch_hw_gate_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

   if (id_gate < FAT_MAX_N_HW_GATES)
   {
      if (ptr_hw_gate->peak_ad_value != NULL)
      {
         n_data = ptr_hw_gate->peak_ad_value->n_data;
         ptr_short = (short int *)ptr_hw_gate->peak_ad_value->data;
         position = this->tag_ch_hw_gate_[ch].position_peak_ad_value[id_gate];
         size_data = this->tag_ch_hw_gate_[ch].size_data_peak_ad_value;
         n_data_out = this->tag_ch_hw_gate_[ch].n_data_peak_ad_value[id_gate];
         if (position < 0)
         {
            memset(ptr_short, 0, ptr_hw_gate->peak_ad_value->n_data * sizeof(short int));
            return EUT_NONE;
         }

         if (n_data_out > ptr_hw_gate->peak_ad_value->n_data)
            return ELOG(charEUT_RANGE, EUT_RANGE);
         if (size_data != sizeof(short int))
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = size_data * n_data_out;
         if (FS_Read(fs_, (char*)ptr_short, n_bytes) != n_bytes)
            return ELOG(charEUT_FILE,EUT_FILE);
      }

      if (ptr_hw_gate->position_sample != NULL)
      {
         n_data = ptr_hw_gate->position_sample->n_data;
         ptr_short = (short int *)ptr_hw_gate->position_sample->data;
         position = this->tag_ch_hw_gate_[ch].position_position_sample[id_gate];
         size_data = this->tag_ch_hw_gate_[ch].size_data_position_sample;
         n_data_out = this->tag_ch_hw_gate_[ch].n_data_position_sample[id_gate];
         if (position < 0)
         {
            memset(ptr_short, 0, n_data * sizeof(short int));
            return EUT_NONE;
         }

         if (n_data_out > n_data)
            return ELOG(charEUT_RANGE, EUT_RANGE);
         if (size_data != sizeof(short int))
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = size_data * n_data_out;
         if (FS_Read(fs_, (char*)ptr_short, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
      }

      if (ptr_hw_gate->start_sample != NULL)
      {
         n_data = ptr_hw_gate->start_sample->n_data;
         ptr_ushort = (unsigned short *)ptr_hw_gate->start_sample->data;
         position = this->tag_ch_hw_gate_[ch].position_start_sample[id_gate];
         size_data = this->tag_ch_hw_gate_[ch].size_data_start_sample;
         n_data_out = this->tag_ch_hw_gate_[ch].n_data_start_sample[id_gate];
         if (position < 0)
         {
            memset(ptr_ushort, 0, n_data * sizeof(unsigned short));
            return EUT_NONE;
         }

         if (n_data_out > n_data)
            return ELOG(charEUT_RANGE, EUT_RANGE);
         if (size_data != sizeof(unsigned short))
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = size_data * n_data_out;
         if (FS_Read(fs_, (char*)ptr_ushort, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
      }

      if (ptr_hw_gate->alarm != NULL)
      {
         n_data = ptr_hw_gate->alarm->n_data;
         ptr_ushort = (unsigned short *)ptr_hw_gate->alarm->data;
         position = this->tag_ch_hw_gate_[ch].position_alarm[id_gate];
         size_data = this->tag_ch_hw_gate_[ch].size_data_alarm;
         n_data_out = this->tag_ch_hw_gate_[ch].n_data_alarm[id_gate];
         if (position < 0)
         {
            memset(ptr_ushort, 0, n_data * sizeof(unsigned short));
            return EUT_NONE;
         }

			if (n_data_out > n_data)
				return ELOG(charEUT_RANGE, EUT_RANGE);
			if (size_data != sizeof(unsigned short))
				return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = size_data * n_data_out;
         if (FS_Read(fs_, (char*)ptr_ushort, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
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
int C_FAT::ReadSWGate (TPtrBufferGate *ptr_sw_gate, int id_gate, int ch)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data_out = 0;
short int *ptr_short = NULL;
unsigned short *ptr_ushort = NULL;
unsigned long n_data = 0;

   if (file_v5_ != NULL) return file_v5_->ReadSWGate (ptr_sw_gate, id_gate, ch, n_lines_aux_ - 1);
   if (file_v6_ != NULL) return file_v6_->ReadSWGate (ptr_sw_gate, id_gate, ch);
   if (file_v7_ != NULL) return file_v7_->ReadSWGate(ptr_sw_gate, id_gate, ch);
   if (ptr_sw_gate == NULL) return EUT_NONE;
   this->plock->Acquire();
try
{
   if (ch >= this->tag_ch_sw_gate_.size()) return ELOG(charEUT_RANGE, EUT_RANGE);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

   if (id_gate < FAT_MAX_N_SW_GATES)
   {
      if (ptr_sw_gate->peak_ad_value != NULL)
      {
         n_data = ptr_sw_gate->peak_ad_value->n_data;
         ptr_short = (short int *)ptr_sw_gate->peak_ad_value->data;//[index];
         position = this->tag_ch_sw_gate_[ch].position_peak_ad_value[id_gate];
         size_data = this->tag_ch_sw_gate_[ch].size_data_peak_ad_value;
         n_data_out = this->tag_ch_sw_gate_[ch].n_data_peak_ad_value[id_gate];
         if (position < 0)
         {
            memset ( ptr_short, 0, n_data * sizeof(short int));
            return EUT_NONE;
         }

         if (n_data_out > n_data)
            return ELOG(charEUT_RANGE, EUT_RANGE);
         if (size_data != sizeof(short int))
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = size_data * n_data_out;
         if (FS_Read(fs_, (char*)ptr_short, n_bytes) != n_bytes)
            return ELOG(charEUT_FILE,EUT_FILE);
      }

      if (ptr_sw_gate->position_sample != NULL)
      {
         n_data = ptr_sw_gate->position_sample->n_data;
         ptr_short = (short int *)ptr_sw_gate->position_sample->data;
         position = this->tag_ch_sw_gate_[ch].position_position_sample[id_gate];
         size_data = this->tag_ch_sw_gate_[ch].size_data_position_sample;
         n_data_out = this->tag_ch_sw_gate_[ch].n_data_position_sample[id_gate];
         if (position < 0)
         {
            memset(ptr_short, 0, n_data * sizeof(short int));
            return EUT_NONE;
         }

         if (n_data_out > n_data)
            return ELOG(charEUT_RANGE, EUT_RANGE);
         if (size_data != sizeof(short int))
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = size_data * n_data_out;
         if (FS_Read(fs_, (char*)ptr_short, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
      }

      if (ptr_sw_gate->start_sample != NULL)
      {
         n_data = ptr_sw_gate->start_sample->n_data;
         ptr_ushort = (unsigned short *)ptr_sw_gate->start_sample->data;
         position = this->tag_ch_sw_gate_[ch].position_start_sample[id_gate];
         size_data = this->tag_ch_sw_gate_[ch].size_data_start_sample;
         n_data_out = this->tag_ch_sw_gate_[ch].n_data_start_sample[id_gate];
         if (position < 0)
         {
            memset(ptr_ushort, 0, n_data * sizeof(unsigned short));
            return EUT_NONE;
         }

         if (n_data_out > n_data)
            return ELOG(charEUT_RANGE, EUT_RANGE);
         if (size_data != sizeof(unsigned short))
            return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = size_data * n_data_out;
         if (FS_Read(fs_, (char*)ptr_ushort, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
      }

      if (ptr_sw_gate->alarm != NULL)
      {
         n_data = ptr_sw_gate->alarm->n_data;
         ptr_ushort = (unsigned short *)ptr_sw_gate->alarm->data;
         position = this->tag_ch_sw_gate_[ch].position_alarm[id_gate];
         size_data = this->tag_ch_sw_gate_[ch].size_data_alarm;
         n_data_out = this->tag_ch_sw_gate_[ch].n_data_alarm[id_gate];
         if (position < 0)
         {
            memset(ptr_ushort, 0, n_data * sizeof(unsigned short));
            return EUT_NONE;
         }

			if (n_data_out > n_data)
				return ELOG(charEUT_RANGE, EUT_RANGE);
			if (size_data != sizeof(unsigned short))
				return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

         if (FS_Seek(fs_, position, FS_SeekBegin) != position)
            return ELOG(charEUT_FILE,EUT_FILE);

         n_bytes = size_data * n_data_out;
         if (FS_Read(fs_, (char*)ptr_ushort, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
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
int C_FAT::ReadStatus (unsigned long *data, unsigned long n_data)
{
int result;
int64 position;
unsigned long n_bytes, size_data, n_data_rd;

   if (file_v6_ != NULL) return (int64)file_v6_->ReadStatus (data, n_data);
   if (file_v7_ != NULL) return (int64)file_v7_->ReadStatus(data, n_data);
   this->plock->Acquire();
try
{
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
            return RLOG(result);
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
         return RLOG(result);
   }

   size_data = this->tag_gb_.scan_status.size_data;
   n_data_rd = this->tag_gb_.scan_status.n_data;

   if (data != NULL)
   {
      position = this->tag_gb_.scan_status.position;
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

         n_bytes = size_data * n_data_rd;
         if (FS_Read(fs_, (char*)data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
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
unsigned long C_FAT::GetAScan_DataNumber(int ch)
{
unsigned long result = 0;

   this->plock->Acquire();
try
{
   if (file_v1_ != NULL) result = file_v1_->GetAScanDataNumber(ch);
   else if (file_v2_ != NULL) result = file_v2_->GetAScan_DataNumber(ch);
   else if (file_v3_ != NULL) result = file_v3_->GetAScan_DataNumber(ch);
   else if (file_v4_ != NULL) result = file_v4_->GetAScan_DataNumber(ch);
   else if (file_v5_ != NULL) result = file_v5_->GetAScan_DataNumber(ch);
   else if (file_v6_ != NULL) result = file_v6_->GetAScan_DataNumber(ch);
   else if (file_v7_ != NULL) result = file_v7_->GetAScan_DataNumber(ch);
   else if (ch < n_samples_.size()) result = n_samples_[ch];
   else result = 0;
}
__finally
{
   this->plock->Release();
}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT::GetBScan_DataNumber (int ch, int line)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v1_ != NULL) return file_v1_->GetBScanDataNumber(ch, line);
   if (file_v2_ != NULL) return file_v2_->GetBScan_DataNumber(ch, line);
   if (file_v3_ != NULL) return file_v3_->GetBScan_DataNumber(ch, line);
   if (file_v4_ != NULL) return file_v4_->GetBScan_DataNumber(ch, line);
   if (file_v5_ != NULL) return file_v5_->GetBScan_DataNumber(ch, line);
   if (file_v6_ != NULL) return file_v6_->GetBScan_DataNumber(ch, line);
   if (file_v7_ != NULL) return file_v7_->GetBScan_DataNumber(ch, line);
   if (ch >= this->tag_ch_data_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }

   if (line < this->tag_ch_data_[ch].size())
      n_data_out = this->tag_ch_data_[ch][line].n_data;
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
unsigned long C_FAT::GetHWGatePeakADValue_DataNumber (int id_gate, int ch)
{
int result;
unsigned long n_data_out = 0;

   if (file_v6_ != NULL) return (int64)file_v6_->GetHWGatePeakADValue_DataNumber(id_gate, ch);
   if (file_v7_ != NULL) return (int64)file_v7_->GetHWGatePeakADValue_DataNumber(id_gate, ch);
   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetHWGatePeakADValue_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v3_ != NULL) return file_v3_->GetHWGatePeakADValue_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v4_ != NULL) return file_v4_->GetHWGatePeakADValue_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v5_ != NULL) return file_v5_->GetHWGatePeakADValue_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (ch >= this->tag_ch_hw_gate_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }
   n_data_out = this->tag_ch_hw_gate_[ch].n_data_peak_ad_value[id_gate];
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
unsigned long C_FAT::GetHWGatePositionSample_DataNumber (int id_gate, int ch)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetHWGatePositionSample_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v3_ != NULL) return file_v3_->GetHWGatePositionSample_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v4_ != NULL) return file_v4_->GetHWGatePositionSample_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v5_ != NULL) return file_v5_->GetHWGatePositionSample_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v6_ != NULL) return file_v6_->GetHWGatePositionSample_DataNumber(id_gate, ch);
   if (file_v7_ != NULL) return file_v7_->GetHWGatePositionSample_DataNumber(id_gate, ch);
   if (ch >= this->tag_ch_hw_gate_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }
   n_data_out = this->tag_ch_hw_gate_[ch].n_data_position_sample[id_gate];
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
unsigned long C_FAT::GetHWGateStartSample_DataNumber (int id_gate, int ch)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetHWGateStartSample_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v3_ != NULL) return file_v3_->GetHWGateStartSample_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v4_ != NULL) return file_v4_->GetHWGateStartSample_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v5_ != NULL) return file_v5_->GetHWGateStartSample_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v6_ != NULL) return file_v6_->GetHWGateStartSample_DataNumber(id_gate, ch);
   if (file_v7_ != NULL) return file_v7_->GetHWGateStartSample_DataNumber(id_gate, ch);
   if (ch >= this->tag_ch_hw_gate_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }
   n_data_out = this->tag_ch_hw_gate_[ch].n_data_start_sample[id_gate];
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
unsigned long C_FAT::GetHWGateAlarm_DataNumber (int id_gate, int ch)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetHWGateAlarm_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v3_ != NULL) return file_v3_->GetHWGateAlarm_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v4_ != NULL) return file_v4_->GetHWGateAlarm_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v5_ != NULL) return file_v5_->GetHWGateAlarm_DataNumber(id_gate, ch, n_lines_aux_ - 1);
   if (file_v6_ != NULL) return file_v6_->GetHWGateAlarm_DataNumber(id_gate, ch);
   if (file_v7_ != NULL) return file_v7_->GetHWGateAlarm_DataNumber(id_gate, ch);
   if (ch >= this->tag_ch_hw_gate_.size())
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      return 0;
   }
#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }
   n_data_out = this->tag_ch_hw_gate_[ch].n_data_alarm[id_gate];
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
unsigned long C_FAT::GetEncoderValue_DataNumber (int id_encoder)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v2_ != NULL) return file_v2_->GetEncoder_DataNumber(id_encoder, 0, n_lines_aux_ - 1);
   if (file_v3_ != NULL) return file_v3_->GetEncoder_DataNumber(id_encoder, 0, n_lines_aux_ - 1);
   if (file_v4_ != NULL) return file_v4_->GetEncoder_DataNumber(id_encoder, 0, n_lines_aux_ - 1);
   if (file_v5_ != NULL) return file_v5_->GetEncoder_DataNumber(id_encoder, 0, n_lines_aux_ - 1);
   if (file_v6_ != NULL) return file_v6_->GetEncoder_DataNumber(id_encoder);
   if (file_v7_ != NULL) return file_v7_->GetEncoderValue_DataNumber(id_encoder);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }
   n_data_out = this->tag_gb_.scan_encoder_value.n_data[id_encoder];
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
unsigned long C_FAT::GetEncoderIndex_DataNumber (int id_encoder)
{
int result;
unsigned long n_data_out = 0;

   this->plock->Acquire();
try
{
   if (file_v7_ != NULL) return file_v7_->GetEncoderIndex_DataNumber(id_encoder);

#if defined(_MSC_VER)
   if (this->fs_.operator ->() != nullptr)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = nullptr;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#else
   if (this->fs_ != NULL)
   {
      if (!this->readable_)
      {
         delete this->fs_;
         this->fs_ = NULL;
         if ((result = OpenRD()) < 0)
         {
            RLOG(result);
            return 0;
         }
      }
   }
#endif
   else
   {
      if ((result = OpenRD()) < 0)
      {
         RLOG(result);
         return 0;
      }
   }
   n_data_out = this->tag_gb_.scan_encoder_index.n_data[id_encoder];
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
int64 C_FAT::GetUserPosition(int index)
{
   if (file_v1_ != NULL) return (int64)file_v2_->GetEndPosition();
   if (file_v2_ != NULL) return (int64)file_v2_->GetEndPosition();
   if (file_v3_ != NULL) return (int64)file_v3_->GetEndPosition();
   if (file_v4_ != NULL) return (int64)file_v4_->GetUserPosition(index);
   if (file_v5_ != NULL) return (int64)file_v5_->GetUserPosition(index);
   if (file_v6_ != NULL) return (int64)file_v6_->GetUserPosition(index);
   if (file_v7_ != NULL) return (int64)file_v7_->GetUserPosition(index);
   if (index < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (file_position_.user_file.size() < index) return ELOG(charEUT_RANGE,EUT_RANGE);
   return file_position_.user_file[index];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 C_FAT::GetUserPosition_Comment(void)
{
   if (file_v1_ != NULL) return (int64)0;
   if (file_v2_ != NULL) return (int64)0;
   if (file_v3_ != NULL) return (int64)0;
   if (file_v4_ != NULL) return file_v4_->GetUserPosition_Comment();
   if (file_v5_ != NULL) return file_v5_->GetUserPosition_Comment();
   if (file_v6_ != NULL) return file_v6_->GetUserPosition_Comment();
   if (file_v7_ != NULL) return file_v7_->GetUserPosition_Comment();
   return GetUserPosition(USER_POSITION_Comment);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 C_FAT::GetUserPosition_AppConfig(void)
{
   if (file_v4_ != NULL) return file_v4_->GetUserPosition_UTConfig();
   if (file_v5_ != NULL) return file_v5_->GetUserPosition(USER_POSITION_AppConfig);
   if (file_v6_ != NULL) return file_v6_->GetUserPosition(USER_POSITION_AppConfig);
   if (file_v7_ != NULL) return file_v7_->GetUserPosition(USER_POSITION_AppConfig);
   return GetUserPosition(USER_POSITION_AppConfig);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 C_FAT::GetUserPosition_UTConfig(void)
{
   if (file_v4_ != NULL) return (int64)-1;
   if (file_v5_ != NULL) return file_v5_->GetUserPosition_UTConfig();
   if (file_v6_ != NULL) return file_v6_->GetUserPosition_UTConfig();
   if (file_v7_ != NULL) return file_v7_->GetUserPosition_UTConfig();
   return GetUserPosition(USER_POSITION_UTConfig);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 C_FAT::GetEndPosition(void)
{
   if (file_v1_ != NULL) return file_v1_->GetEndPosition();
   if (file_v2_ != NULL) return file_v2_->GetEndPosition();
   if (file_v3_ != NULL) return file_v3_->GetEndPosition();
   if (file_v4_ != NULL) return file_v4_->GetEndPosition();
   if (file_v5_ != NULL) return file_v5_->GetEndPosition();
   if (file_v6_ != NULL) return file_v6_->GetEndPosition();
   if (file_v7_ != NULL) return file_v7_->GetEndPosition();
   return file_position_.end_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::GetChannelsNumber(void)
{
   if (file_v1_ != NULL) return file_v1_->GetChannelsNumber();
   if (file_v2_ != NULL) return file_v2_->GetChannelsNumber();
   if (file_v3_ != NULL) return file_v3_->GetChannelsNumber();
   if (file_v4_ != NULL) return file_v4_->GetChannelsNumber();
   if (file_v5_ != NULL) return file_v5_->GetChannelsNumber();
   if (file_v6_ != NULL) return file_v6_->GetChannelsNumber();
   if (file_v7_ != NULL) return file_v7_->GetChannelsNumber();
   return n_channels_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long C_FAT::GetScanLinesTrigger(void)
{
   if (file_v1_ != NULL) return file_v1_->GetScanLinesTrigger();
   if (file_v2_ != NULL) return file_v2_->GetScanLinesTrigger();
   if (file_v3_ != NULL) return file_v3_->GetScanLinesTrigger();
   if (file_v4_ != NULL) return file_v4_->GetScanLinesTrigger();
   if (file_v5_ != NULL) return file_v5_->GetScanLinesTrigger();
   if (file_v6_ != NULL) return file_v6_->GetScanLinesTrigger();
   if (file_v7_ != NULL) return file_v7_->GetScanLinesTrigger();
   return n_lines_trg_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::GetTriggerLinesNumber (void)
{
   if (file_v1_ != NULL) return file_v1_->GetTriggerLinesNumber();
   if (file_v2_ != NULL) return file_v2_->GetTriggerLinesNumber();
   if (file_v3_ != NULL) return file_v3_->GetTriggerLinesNumber();
   if (file_v4_ != NULL) return file_v4_->GetTriggerLinesNumber();
   if (file_v5_ != NULL) return file_v5_->GetTriggerLinesNumber();
   if (file_v6_ != NULL) return file_v6_->GetTriggerLinesNumber();
   if (file_v7_ != NULL) return file_v7_->GetTriggerLinesNumber();
   return this->n_lines_trg_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int C_FAT::GetAuxiliarLinesNumber (void)
{
   if (file_v2_ != NULL) return file_v2_->GetAuxiliarLinesNumber();
   if (file_v3_ != NULL) return file_v3_->GetAuxiliarLinesNumber();
   if (file_v4_ != NULL) return file_v4_->GetAuxiliarLinesNumber();
   if (file_v5_ != NULL) return file_v5_->GetAuxiliarLinesNumber();
   if (file_v6_ != NULL) return file_v6_->GetAuxiliarLinesNumber();
   if (file_v7_ != NULL) return file_v7_->GetAuxiliarLinesNumber();
   return this->n_lines_aux_;
}


