// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <io.h>
#include <cstring>
#include <fstream>
#include <iostream>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "log.h"
#include "buffer_error_code.h"
#include "ut_error_code.h"
#include "c_buffer_ptr.h"
#include "ctimer.h"
#include "utils.h"
#include "fileformat.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CPtr class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CPtr::CPtr (AnsiString name)
{
   this->data = NULL;
   this->n_data = 0;
   this->locked_ = false;
   this->name_ = name;
   this->plock_data_ = new CCriticalSection(name_);
   this->plock_access_ = new CCriticalSection(name_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr::~CPtr()
{
   if (this->plock_access_ != NULL && !this->plock_access_->Acquire(CS_NONE))
      {ELOG(charEUT_Acquire, EUT_Acquire);}
   if (this->plock_data_ != NULL) delete this->plock_data_;
   this->plock_data_ = NULL;
   if (this->plock_access_ != NULL)
   {
      plock_access_->Release();
      delete this->plock_access_;
   }
   this->plock_access_ = NULL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
BOOL CPtr::Acquire (int type, bool safe_access, bool *non_blocking)
{
BOOL result = false;

   if (this->plock_access_ != NULL && !this->plock_access_->Acquire(CS_TRY, true, non_blocking))
   {
      if (this->plock_access_ != NULL) plock_access_->Release();
      if (non_blocking != NULL && !(*non_blocking))
         {ELOG(charEUT_Acquire, EUT_Acquire);}
      return false;
   }
   if (this->plock_data_ != NULL)
      result = this->plock_data_->Acquire(type, safe_access, non_blocking);
   if (this->plock_access_ != NULL) plock_access_->Release();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CPtr::Release (void)
{
   if (this->plock_data_ != NULL)
      this->plock_data_->Release();
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
BOOL CPtr::WaitFor (void)
{
BOOL result = false;
int i, dead_count = 5;

   for (i=0; !result && i<dead_count; i++)
      result = plock_data_->Acquire(CS_WR);
   return result;
}

// _____________________________________________________________________________
// ------ CBufferPtr class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CBufferPtr::CBufferPtr (bool lshift, AnsiString name, unsigned long n_lines_trg, unsigned long n_lines_aux)
{
    this->n_lines_trg_ = n_lines_trg;
    this->n_lines_aux_ = n_lines_aux;
    this->size_ = 0;
    this->buffer_ = NULL;
    this->idx_last_line_trg_ = -1;
    this->idx_next_line_trg_ = 0;
    //this->buffer_lshift_select_ = false;
    //this->buffer_lshift_start_ = false;
    this->buffer_lshift_flag_ = false;
    this->lshift_ = lshift;
    this->name_ = name;
    this->ptr_ = new CPtr(name_);
    this->clear_buffer_value_ = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferPtr::~CBufferPtr()
{
   if (!ptr_->WaitFor()) {ELOG(charEUT_DeleteAcquire, EUT_DeleteAcquire);}
   if (this->ptr_ != NULL) delete this->ptr_;
   this->ptr_ = NULL;
   MemoryFree();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferPtr::MemoryFree(void)
{
   if (this->buffer_ != NULL) free(this->buffer_);
   this->buffer_ = NULL;
   this->size_ = 0;
   this->buffer_block_size_ = 0;
   this->buffer_n_blocks_capacity_ = 0;
   this->buffer_data_size_ = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
BOOL CBufferPtr::Acquire (int type, bool safe_access)
{
BOOL result = true;

   if (this->ptr_ != NULL) result = this->ptr_->Acquire(type, safe_access);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferPtr::Release (void)
{
   if (this->ptr_ != NULL) this->ptr_->Release();
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void CBufferPtr::Clear (bool clear_mem)
{
    if (this->buffer_ != NULL && clear_mem) memset(this->buffer_, clear_buffer_value_, this->size_);
    //this->buffer_lshift_select_ = false;
    //this->buffer_lshift_start_ = false;
    this->buffer_lshift_flag_ = false;
    this->idx_last_line_trg_ = -1;
    this->idx_next_line_trg_ = 0;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void CBufferPtr::ClearBufferValue(int value)
{
    if (this->buffer_ != NULL) memset(this->buffer_, value, this->size_);
    clear_buffer_value_ = value;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CBufferPtr::Resize (unsigned long n_blocks, unsigned long block_size, unsigned long data_size, bool lshift)
{
   int result = EUT_NONE;
   uint64 size;

    if (block_size > 0) buffer_block_size_ = block_size;
    else buffer_block_size_ = 1;
   
    if (n_blocks > 0) buffer_n_blocks_capacity_ = n_blocks;
    else buffer_n_blocks_capacity_ = 1;

    if (data_size > 0) buffer_data_size_ = data_size;
    else buffer_data_size_ = 1;
   
    buffer_capacity_ = buffer_n_blocks_capacity_ * buffer_block_size_;
    lshift_ = lshift;
    size = buffer_capacity_ * buffer_data_size_;
    if (!Acquire(CS_TRY)) { ELOG(charEUT_Acquire, EUT_Acquire); }
    if (size_ != size || buffer_ == NULL)
    {
        if ((buffer_ = (unsigned char*)Realloc(this->buffer_, (size_t)size)) == NULL)
        {
            Release();
            return ELOG(charEUT_NO_MEM, EUT_NO_MEM);
        }
        size_ = size;
    }
    else memset(this->buffer_, 0, this->size_);
    Release();
    return result;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CPtr *CBufferPtr::GetPtr (unsigned long index_trg, unsigned long index_aux, bool safe_access)
{
unsigned long buffer_index, offset;

    if (!Acquire(CS_WR)) 
    { 
        ELOG(charEUT_Acquire, EUT_Acquire); return NULL;
    }
    if (buffer_ == NULL || size_ == 0 || ptr_ == NULL) return NULL;

    if (n_lines_trg_ <= 1) index_trg = 0;
    else if (index_trg >= n_lines_trg_) index_trg = n_lines_trg_ - 1;

    if (n_lines_aux_ <= 1) index_aux = 0;
    else if (index_aux >= n_lines_aux_) index_aux = n_lines_aux_ - 1;

    if (lshift_ && n_lines_aux_ == 1 && buffer_lshift_flag_ && idx_last_line_trg_ >= 0)
    {
        if (idx_last_line_trg_ < n_lines_trg_ - 1) index_trg += (idx_last_line_trg_ + 1);
        if (index_trg >= n_lines_trg_) index_trg = index_trg - n_lines_trg_;
        offset = index_trg * buffer_block_size_;
        buffer_index = offset * buffer_data_size_;
    }
    else
    {
        offset = index_trg * buffer_block_size_ + index_aux * n_lines_trg_ * buffer_block_size_;
        buffer_index = offset * buffer_data_size_;
    }

    if (buffer_index > size_)
    {
        ELOG(charEBUF_Overflow, EBUF_Overflow);
        return NULL;
    }
    this->ptr_->data = &buffer_[buffer_index];
    this->ptr_->n_data = buffer_capacity_ - offset;
    this->ptr_->data_size = buffer_data_size_;
    return this->ptr_;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CBufferPtr::WriteFile(TFileStream^ f)
{
    unsigned long buffer_index, offset_aux = 0, offset_trg = 0, index = 0, offset_line = 0, offset = 0;
    int result = EBUF_NONE;
    char data_char;
    unsigned long data_size, n_data;
    unsigned long long n_bytes;

    if (f == nullptr) return ELOG(charEBUF_Parameter, EBUF_Parameter);

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (buffer_ != NULL)
    {
        data_size = 2;
        n_bytes = sizeof(data_size);
        if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

        n_bytes = sizeof((unsigned long)buffer_capacity_);
        if (FS_Write(f, (char*)&buffer_capacity_, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

        if (lshift_ && buffer_lshift_flag_ && idx_last_line_trg_ >= 0)
        {
            if (idx_last_line_trg_ < n_lines_trg_ - 1) index = (idx_last_line_trg_ + 1);
            else index = 0;
            buffer_index = index * buffer_block_size_ * buffer_data_size_;

            if (buffer_index > 0)
            {
                if (FS_Write(f, (char*)&buffer_[buffer_index], size_ - buffer_index) != size_ - buffer_index) return ELOG(charECOM_PathFile, ECOM_PathFile);
                if (FS_Write(f, (char*)&buffer_[0], buffer_index) != buffer_index) return ELOG(charECOM_PathFile, ECOM_PathFile);
            }
            else            
            {
                if (FS_Write(f, (char*)&buffer_[0], size_) != size_) return ELOG(charECOM_PathFile, ECOM_PathFile);
            }
        }
        else
        {
            if (FS_Write(f, (char*)&buffer_[0], size_) != size_) return ELOG(charECOM_PathFile, ECOM_PathFile);
        }
    }
    else
    {
        data_size = 2;
        n_bytes = sizeof(data_size);
        if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

        n_data = 0;
        n_bytes = sizeof((unsigned long)n_data);
        if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    return result;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CBufferPtr::GetData (unsigned char *data, uint64 n_data, unsigned long index_trg, unsigned long index_aux)
{
    uint64 n_buffer_data, buffer_index, offset_aux = 0, offset_trg = 0, offset_line = 0, offset = 0;;
    int result = EBUF_NONE;

    if (data != NULL && n_data > 0 && buffer_ != NULL)
    {
        if ((n_buffer_data = n_data * buffer_data_size_) > size_) n_buffer_data = size_;

        if (n_lines_aux_ <= 1) index_aux = 0;
        else if (index_aux >= n_lines_aux_) index_aux = n_lines_aux_ - 1;

        if (n_lines_trg_ <= 1) index_trg = 0;
        else if (index_trg >= n_lines_trg_) index_trg = n_lines_trg_ - 1;

        if (lshift_ && n_lines_aux_ == 1 && buffer_lshift_flag_ && idx_last_line_trg_ >= 0)
        {
            if (idx_last_line_trg_ < n_lines_trg_ - 1) index_trg += (idx_last_line_trg_ + 1);
            if (index_trg >= n_lines_trg_) index_trg = index_trg - n_lines_trg_;
            offset = index_trg * buffer_block_size_;
            buffer_index = offset * buffer_data_size_;
            if (buffer_index + n_buffer_data > size_)
            {
                memcpy(data, &buffer_[buffer_index], size_ - buffer_index);
                memcpy(data + size_ - buffer_index, &buffer_[0], buffer_index);
            }
            else memcpy(data, &buffer_[buffer_index], n_buffer_data);
            result = n_buffer_data / buffer_data_size_;
        }
        else
        {
            offset = index_trg * buffer_block_size_ + index_aux * n_lines_trg_ * buffer_block_size_;
            buffer_index = offset * buffer_data_size_;
            if (buffer_index + n_buffer_data > size_) 
                return ELOG(charEBUF_Parameter, EBUF_Parameter);
            memcpy(data, buffer_ + buffer_index, n_buffer_data);
            result = n_buffer_data / buffer_data_size_;
        }
    }
    return result;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CBufferPtr::SetFileData(fstream &f, __int64 position, int data_size)
{
    int result = EBUF_NONE;

    f.seekg(position);
    if (data_size == sizeof(char))
    {
        if ((result = ReadField(f, (char*)buffer_, buffer_capacity_)) < 0) return RLOG(result);
    }
    else if (data_size == sizeof(short int))
    {
        if ((result = ReadField(f, (short int*)buffer_, buffer_capacity_)) < 0) return RLOG(result);
    }
    else if (data_size == sizeof(long))
    {
        if ((result = ReadField(f, (long*)buffer_, buffer_capacity_)) < 0) return RLOG(result);
    }
    else if (data_size == sizeof(double))
    {
        if ((result = ReadField(f, (double*)buffer_, buffer_capacity_)) < 0) return RLOG(result);
    }
    else return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);
    return result;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CBufferPtr::Write (unsigned char *data, uint64 n_data, unsigned long index_trg, unsigned long index_aux)
{
int result = EUT_NONE;
bool non_blocking;

   //if (ptr_ != NULL && !ptr_->Acquire(CS_WR, true, &non_blocking))
   //{
   //    if (!non_blocking) ELOG(charEUT_Acquire, EUT_Acquire);
   //   return NULL;
   //}
try
{
   //if (lshift_)
   //{
   //   if ((result = MemLeftShift(data, n_data, index)) < 0)
   //      return RLOG(result);
   //}
   //else
   //{
      if ((result = MemCpy(data, n_data, index_trg, index_aux)) < 0)
         return RLOG(result);
   //}
}
__finally
{
   //if (ptr_ != NULL) ptr_->Release();
}
   return result;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CBufferPtr::Write_ShortToFloat (short int *data, unsigned long n_data, unsigned long index_trg, unsigned long index_aux, unsigned int *progress)
{
int result = EUT_NONE;
bool non_blocking;

   if (ptr_ != NULL && !ptr_->Acquire(CS_WR, true, &non_blocking))
   {
      if (!non_blocking) {ELOG(charEUT_Acquire, EUT_Acquire);}
      return NULL;
   }
try
{
   //if (lshift_)
   //{
   //   if ((result = MemLeftShift_ShortToFloat (data, n_data, index)) < 0)
   //      return RLOG(result);
   //}
   //else
   //{
      if ((result = MemCpy_ShortToFloat (data, n_data, index_trg, index_aux, progress)) < 0)
         return RLOG(result);
   //}
}
__finally
{
   if (ptr_ != NULL) ptr_->Release();
}
   return result;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CBufferPtr::MemCpy(unsigned char* data, uint64 n_data, unsigned long index_trg, unsigned long index_aux)
{
    uint64 buffer_n_data, buffer_index, offset = 0;

    if (buffer_ == NULL || data == NULL) return ELOG(charEBUF_Parameter, EBUF_Parameter);

    if (lshift_ && index_trg >= n_lines_trg_ - 1 && index_aux == 0)
    {
        if (!buffer_lshift_flag_)
        {
            index_trg = n_lines_trg_ - 1;
            idx_next_line_trg_ = 0;
            buffer_lshift_flag_ = true;
        }
        else
        {
            index_trg = idx_next_line_trg_;
            idx_next_line_trg_++;
            if (idx_next_line_trg_ >= n_lines_trg_) idx_next_line_trg_ = 0;
        }
    }
    index_aux = index_aux <= 0 ? 0 : index_aux;
    index_aux = index_aux >= n_lines_aux_ ? n_lines_aux_ - 1 : index_aux;
    index_trg = index_trg <= 0 ? 0 : index_trg;
    index_trg = index_trg >= n_lines_trg_ ? n_lines_trg_ - 1 : index_trg;

    buffer_n_data = buffer_data_size_ * n_data;
    offset = index_aux * n_lines_trg_ * buffer_block_size_ + index_trg * buffer_block_size_;
    buffer_index = offset * buffer_data_size_;
    if (buffer_index + n_data > size_) 
        return ELOG(charEBUF_Parameter, EBUF_Parameter);
    memcpy(buffer_ + buffer_index, data, buffer_n_data);

    idx_last_line_trg_ = index_trg;
    return EBUF_NONE;
}
//int CBufferPtr::MemCpy (unsigned char *data, unsigned long long n_data, unsigned long long index)
//{
//unsigned long buffer_n_data, buffer_index;
//
//   buffer_n_data = buffer_data_size_ * n_data;
//   buffer_index = index * buffer_data_size_;
//
//   if (buffer_index + n_data > size_) return ELOG(charEUT_RANGE, EUT_RANGE);
//   if (buffer_n_data > 1) memcpy (buffer_ + buffer_index, data, buffer_n_data);
//   else buffer_[buffer_index] = *(data);
//   return EUT_NONE;
//}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CBufferPtr::MemCpy_ShortToFloat (short int *data, uint64 n_data, unsigned long index_trg, unsigned long index_aux, unsigned int *progress)
{
    uint64 i, buffer_index;

    if (buffer_data_size_ != sizeof(float)) return ELOG(charEBUF_DataInconsistency, EBUF_DataInconsistency);

    if (n_lines_aux_ <= 1) index_aux = 0;
    else if (index_aux >= n_lines_aux_) index_aux = n_lines_aux_ - 1;

    if (n_lines_trg_ <= 1) index_trg = 0;
    else if (index_trg >= n_lines_trg_) index_trg = n_lines_trg_ - 1;

    buffer_index = index_aux * n_lines_trg_ + index_trg * buffer_block_size_;
    if (progress != NULL) (*progress) = 0;
    for (i = 0; i < n_data && buffer_index < buffer_capacity_; i++, buffer_index++)
    {
        *(((float*)buffer_) + buffer_index) = (float)data[i];
        if (progress != NULL) (*progress)++;
    }
    if (progress != NULL) (*progress) = n_data;
    return EBUF_NONE;
    
    
   // unsigned long long i, buffer_index;

   //if (buffer_data_size_ != sizeof(float))
   //   return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   //if (buffer_lshift && buffer_lshift_ != NULL)
   //{
   //   if (progress != NULL) (*progress) = 0;
   //   for ( buffer_index = index,
   //         i = 0;
   //            i < n_data &&
   //            buffer_index < buffer_capacity_;
   //               i++,
   //               buffer_index++)
   //   {
   //      *(((float *)buffer_lshift_) + buffer_index) = (float)data[i];
   //      if (progress != NULL) (*progress)++;
   //   }
   //   if (progress != NULL) (*progress) = n_data;
   //}
   //else
   //{
   //   if (progress != NULL) (*progress) = 0;
   //   for ( buffer_index = index,
   //         i = 0;
   //            i < n_data &&
   //            buffer_index < buffer_capacity_;
   //               i++,
   //               buffer_index++)
   //   {
   //      *(((float *)buffer_) + buffer_index) = (float)data[i];
   //      if (progress != NULL) (*progress)++;
   //   }
   //   if (progress != NULL) (*progress) = n_data;
   //}
   //return EUT_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
//int CBufferPtr::MemLeftShift (unsigned char *data, unsigned long long n_data, unsigned long long index)
//{
//int result = EUT_NONE;
//unsigned long buffer_n_data, buffer_index, index_trg;
//
//   index_trg = index / buffer_block_size_;
//   if (index_trg < buffer_n_blocks_capacity_ - 1)
//   {
//      if ((result = MemCpy (data, n_data, index)) < 0)
//         return RLOG(result);
//   }
//   else if (!buffer_lshift_start_)
//   {
//      if ((result = MemCpy (data, n_data, index)) < 0)
//         return RLOG(result);
//      buffer_lshift_start_ = true;
//   }
//   else
//   {
//      if ((result = LeftShift(index_trg)) < 0) return RLOG(result);
//      buffer_n_data = buffer_data_size_ * n_data;
//      buffer_index = index_trg * buffer_block_size_ * buffer_data_size_;
//      if (buffer_index + n_data > size_) return ELOG(charEUT_RANGE, EUT_RANGE);
//      if (buffer_lshift_select_ && buffer_lshift_ != NULL) memcpy(buffer_lshift_ + buffer_index, data, buffer_n_data);         
//      else memcpy(buffer_ + buffer_index, data, buffer_n_data);         
//   }
//   return result;
//}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
//int CBufferPtr::LeftShift(unsigned long index_trg)
//{
//   if (lshift_ && buffer_lshift_ != NULL)
//   {
//      if (index_trg < buffer_n_blocks_capacity_ - 1) return EUT_NONE;
//      else if (!buffer_lshift_start_) buffer_lshift_start_ = true;
//      else
//      {
//         if (buffer_block_size_ * buffer_data_size_ > size_) return ELOG(charEUT_RANGE, EUT_RANGE);
//         if (buffer_lshift_select_)
//         {
//            memcpy (buffer_, buffer_lshift_ + (buffer_block_size_ * buffer_data_size_), size_ - (buffer_block_size_ * buffer_data_size_));
//            buffer_lshift_select_ = false;
//         }
//         else
//         {
//            memcpy (buffer_lshift_, buffer_ + (buffer_block_size_ * buffer_data_size_), size_ - (buffer_block_size_ * buffer_data_size_));
//            buffer_lshift_select_ = true;
//         }
//      }
//   }
//   return EUT_NONE;
//}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
//int CBufferPtr::MemLeftShift_ShortToFloat (short int *data, unsigned long long n_data, unsigned long long index)
//{
//int result = EUT_NONE;
//unsigned long long buffer_n_data, buffer_index, index_trg;
//
//   if (buffer_data_size_ != sizeof(float)) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
//   if (buffer_lshift_ != NULL)
//   {
//       index_trg = index / buffer_block_size_;
//       if (index_trg < buffer_n_blocks_capacity_ - 1)
//       {
//           if ((result = MemCpy_ShortToFloat(data, n_data, index)) < 0)
//               return RLOG(result);
//       }
//       else if (!buffer_lshift_start_)
//       {
//           if ((result = MemCpy_ShortToFloat(data, n_data, index)) < 0)
//               return RLOG(result);
//           buffer_lshift_start_ = true;
//       }
//       else
//       {
//           buffer_n_data = buffer_data_size_ * n_data;
//           buffer_index = index_trg * buffer_block_size_ * buffer_data_size_;
//           if (buffer_block_size_ * buffer_data_size_ > size_) return ELOG(charEUT_RANGE, EUT_RANGE);
//           if (buffer_index + n_data > size_) return ELOG(charEUT_RANGE, EUT_RANGE);
//           if (buffer_lshift_select_)
//           {
//               memcpy(buffer_, buffer_lshift_ + (buffer_block_size_ * buffer_data_size_), size_ - buffer_n_data);
//               if ((result = MemCpy_ShortToFloat(data, n_data, index)) < 0)
//                   return RLOG(result);
//               buffer_lshift_select_ = false;
//           }
//           else
//           {
//               memcpy(buffer_lshift_, buffer_ + (buffer_block_size_ * buffer_data_size_), size_ - buffer_n_data);
//               if ((result = MemCpy_ShortToFloat(data, n_data, index, true)) < 0)
//                   return RLOG(result);
//               buffer_lshift_select_ = true;
//           }
//       }
//   }
//   return result;
//}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
bool CBufferPtr::MemSize (unsigned long buffer_n_blocks_capacity, unsigned long buffer_block_size, unsigned long buffer_data_size, bool lshift)
{
bool result;

   if (lshift != this->lshift_) result = false;
   else result = (   buffer_data_size_ == buffer_data_size &&
                     buffer_block_size_ == buffer_block_size &&
                     buffer_n_blocks_capacity_ == buffer_n_blocks_capacity);

   if (result) result = size_ >= (unsigned long long)SIZE_MAX ? false : result;
   return result;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CBufferPtr::SetLeftShift(bool data)
{
    lshift_ = data;
   //if (lshift_)
   //{
   //   if ((this->buffer_lshift_ = (unsigned char *)Realloc(this->buffer_lshift_, size_)) == NULL)
	  // 	return ELOG(charEUT_NO_MEM,EUT_NO_MEM);
   //}
   //else if (this->buffer_lshift_ != NULL)
   //{
   //   free(this->buffer_lshift_);
   //   this->buffer_lshift_ = NULL;
   //}
   return EUT_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
//int CBufferPtr::SetData(unsigned char* data, uint64 n_data, long index)
//{
//    uint64 n_buffer_data, buffer_index;
//    int result = EUT_NONE;
//
//    if (data != NULL && n_data > 0)
//    {
//        if ((n_buffer_data = n_data * buffer_data_size_) > size_)
//            n_buffer_data = size_;
//
//        if (index < 0) index = 0;
//        buffer_index = index * buffer_block_size_ * buffer_data_size_;
//        if (buffer_ != NULL)
//        {
//            if (buffer_index + n_buffer_data > size_)
//                return ELOG(charEBUF_Overflow, EBUF_Overflow);
//            memcpy(&buffer_[buffer_index], data, n_buffer_data);
//            result = n_buffer_data / buffer_data_size_;
//        }
//    }
//    return result;
//}



