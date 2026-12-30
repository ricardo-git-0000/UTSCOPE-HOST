// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "log.h"
#include "utils.h"
#include "ut_error_code.h"
#include "c_buffer_scan.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CBufferScan class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferScan::CBufferScan(unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned long block_size, unsigned long data_size, bool lshift, int* error, AnsiString name)
    : CBufferPtr(lshift, name, n_lines_trg, n_lines_aux)
{
    int result;

    error_code_ = 0;
    if ((result = CBufferPtr::Resize(n_lines_trg * n_lines_aux, block_size, data_size, lshift)) < 0) { RLOG(result); }
    if (error != NULL) *error = result;
    name_ = name;
    swap_ = false;
    Clear();
    Release();
}

//CBufferScan::CBufferScan ( unsigned long n_lines_trg,
//                           unsigned long n_lines_aux,
//                           unsigned long block_size,
//                           unsigned long data_size,
//                           bool lshift,
//                           AnsiString name)
//   : CBufferPtr(lshift, name)
//{
//   error_code_ = CBufferPtr::Resize(n_lines_trg * n_lines_aux, block_size, data_size, lshift);
//	Clear();
//   n_lines_trg_ = n_lines_trg;
//   n_lines_aux_ = n_lines_aux;
//   name_ = name;
//   swap_ = false;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 CBufferScan::Print(FILE *f)
{
   if (size_ > 0 && f != NULL)
   {
      fprintf(f,"\n\n---> '%s' ",name_.c_str());
      if (size_ > 1048576)
         fprintf(f,"\n   Size:           %.2f MBytes", (float)size_/1048576.);
      else if (size_ > 1024)
         fprintf(f,"\n   Size:           %.2f KBytes", (float)size_/1024.);
      else
         fprintf(f,"\n   Size:           %llu Bytes", size_);
      fprintf(f,"\n   Capacity:       %llu Data (%lu Bytes/Data)", buffer_capacity_, buffer_data_size_);
      fprintf(f,"\n   Data Blocks:    %lu Blocks (%lu Data/Block)", buffer_n_blocks_capacity_, buffer_block_size_);
      fprintf(f,"\n   Trigger Lines:  %lu", n_lines_trg_);
      fprintf(f,"\n   Auxiliar Lines: %lu", n_lines_aux_);
   }
   return size_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferScan::~CBufferScan (void)
{
	Clear(false);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::Clear (bool clear_mem)
{
   trigger_index_last_ = 0;
   auxiliar_index_last_ = 0;
   n_data_last_ = 0;
   CBufferPtr::Clear(clear_mem);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::ClearBufferValue(int value)
{
    CBufferPtr::ClearBufferValue(value);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::Resize (unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned long block_size, unsigned long data_size, bool lshift)
{
    error_code_ = 0;
    if ((error_code_ = CBufferPtr::Resize(n_lines_trg * n_lines_aux, block_size, data_size, lshift)) < 0) MemoryFree();
    n_lines_trg_ = n_lines_trg;
    n_lines_aux_ = n_lines_aux;
    //Clear();
    return error_code_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::Write (void *data, unsigned long n_data, unsigned long index_trg, unsigned long index_aux, unsigned long index_block)
{
int result;
unsigned long index, i_trg = 0, i_aux = 0, i_block = 0;

    if (data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
	if (n_data > 0)
	{
        if (n_lines_aux_ <= 1) i_aux = 0;
        else if (index_aux >= n_lines_aux_) i_aux = n_lines_aux_ - 1;
        else i_aux = index_aux;

        if (n_lines_trg_ <= 1) i_trg = 0;
        else if (index_trg >= n_lines_trg_) i_trg = n_lines_trg_ - 1;
        else i_trg = index_trg;

        if ((result = CBufferPtr::Write ((unsigned char *)data, n_data, i_trg, i_aux)) < 0) return RLOG(result);
        trigger_index_last_ = i_trg;
        auxiliar_index_last_ = i_aux;
        n_data_last_ = n_data;
	}
    else return ELOG(charEUT_RANGE, EUT_RANGE);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::Write_ShortToFloat (short int *data, unsigned long n_data, unsigned long index_trg, unsigned long index_aux, unsigned long index_block, unsigned int *progress)
{
int result;
unsigned long index, i_trg = 0, i_aux = 0, i_block = 0;

    if (data == NULL) return EUT_NONE;
	if (n_data > 0)
	{
        if (n_lines_aux_ <= 1) i_aux = 0;
        else if (index_aux >= n_lines_aux_) i_aux = n_lines_aux_ - 1;
        else i_aux = index_aux;

        if (n_lines_trg_ <= 1) i_trg = 0;
        else if (index_trg >= n_lines_trg_) i_trg = n_lines_trg_ - 1;
        else i_trg = index_trg;

        index = i_aux * n_lines_trg_ + i_trg * buffer_block_size_ + i_block;
        if ((result = CBufferPtr::Write_ShortToFloat (data, n_data, index_trg, index_aux, progress)) < 0) return RLOG(result);
        trigger_index_last_ = i_trg;
        auxiliar_index_last_ = i_aux;
        n_data_last_ = n_data;
	}
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::Write (CPtr *ptr_buffer, unsigned long index_trg, unsigned long index_aux, unsigned long index_block)
{
int result;
unsigned long i_trg = 0, i_aux = 0, i_block = 0;

    if (ptr_buffer == NULL) return EUT_NONE;
	if (ptr_buffer->n_data > 0)
	{
        if (n_lines_aux_ <= 1) i_aux = 0;
        else if (index_aux >= n_lines_aux_) i_aux = n_lines_aux_ - 1;
        else i_aux = index_aux;

        if (n_lines_trg_ <= 1) i_trg = 0;
        else if (index_trg >= n_lines_trg_) i_trg = n_lines_trg_ - 1;
        else i_trg = index_trg;

        if ((result = CBufferPtr::Write ((unsigned char *)ptr_buffer->data, ptr_buffer->n_data, i_trg, i_aux)) < 0) return RLOG(result);
        trigger_index_last_ = i_trg;
        auxiliar_index_last_ = i_aux;
        n_data_last_ = ptr_buffer->n_data;
	}
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *CBufferScan::GetPtrBufferData (unsigned long index_aux, unsigned long index_trg, bool safe_access)
{
    return CBufferPtr::GetPtr(index_trg, index_aux, safe_access);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::GetBufferData (void *data, unsigned long n_data, unsigned long *n_data_read, unsigned long index_trigger, unsigned long index_auxiliar)
{
int result = EUT_NONE;

    if (n_data_read != NULL) *n_data_read = 0;
    if ((result = CBufferPtr::GetData((unsigned char *)data, n_data, index_trigger, index_auxiliar)) < 0) return RLOG(result);
    if (n_data_read != NULL) *n_data_read = result;
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::GetBufferLastAuxiliarLineData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_auxiliar, unsigned long n_blocks)
{
int result = EUT_NONE;
unsigned long size_data_read, i_aux = 0;

   if (n_lines_aux_ <= 1) i_aux = 0;
   else if (auxiliar_index_last_ >= n_lines_aux_) i_aux = n_lines_aux_ - 1;
   else i_aux = auxiliar_index_last_;

   if (n_blocks > 0)
   {
      if (n_blocks > n_lines_trg_) n_blocks = n_lines_trg_;
      if (n_blocks > n_lines_trg_) n_blocks = n_lines_trg_;
      size_data_read = n_blocks * buffer_block_size_;
   }
   else size_data_read = size_data;

   if (size_data_read > size_data) size_data_read = size_data;
   if (size_data_read < size_)
   {
      if ((result = CBufferPtr::GetData((unsigned char *)data, size_data_read, 0, i_aux)) < 0) return RLOG(result);
   }
   else
   {
      if ((result = CBufferPtr::GetData((unsigned char *)data, size_, 0, i_aux)) < 0) return RLOG(result);
   }
   if (n_data != NULL) *n_data = result;
   if (index_auxiliar != NULL) *index_auxiliar = i_aux;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::GetBufferLastData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_trg, unsigned long *index_aux)
{
int result = EUT_NONE;

   if (data == NULL) return result;
   if (size_data < n_data_last_) return ELOG(charEUT_RANGE, EUT_RANGE);

   if ((result = CBufferPtr::GetData ((unsigned char *)data, n_data_last_, trigger_index_last_, auxiliar_index_last_)) < 0)
      return RLOG(result);

   if (n_data != NULL) *n_data = n_data_last_;
   if (index_trg != NULL) *index_trg = trigger_index_last_;
   if (index_aux != NULL) *index_aux = auxiliar_index_last_;
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::GetBufferLastIndex(unsigned long* index_trg, unsigned long* index_aux)
{
   if (index_trg != NULL) *index_trg = trigger_index_last_;
   if (index_aux != NULL) *index_aux = auxiliar_index_last_;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::GetBufferAuxiliarLineLastData (void *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_aux)
{
int result = EUT_NONE;
unsigned long size_auxiliar_line = n_lines_trg_ * buffer_block_size_;

   if (data == NULL) return result;
   if (size_data < n_data_last_) return ELOG(charEUT_RANGE, EUT_RANGE);

   if ((result = CBufferPtr::GetData ((unsigned char *)data, size_auxiliar_line, 0, auxiliar_index_last_)) < 0)
      return RLOG(result);

   if (n_data != NULL) *n_data = size_auxiliar_line;
   if (index_aux != NULL) *index_aux = auxiliar_index_last_;
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::Release (void)
{
   if (ptr_ != NULL) ptr_->Release();
	return EUT_NONE;
}

// _____________________________________________________________________________
// ------ 'CBufferScan' Access Functions
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferScan* CBufferScan_Resize(CBufferScan* buffer_scan, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned long block_size, unsigned long data_size, bool lshift, int* error, AnsiString name)
{
    int result;

    if (buffer_scan == NULL)
        buffer_scan = new CBufferScan(n_lines_trg, n_lines_aux, block_size, data_size, lshift, error, name);
    else
    {
        if ((result = buffer_scan->Resize(n_lines_trg, n_lines_aux, block_size, data_size, lshift)) < 0) { RLOG(result); }
        if (error != NULL) *error = result;
    }
    return buffer_scan;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CBufferScan::SetBufferData(unsigned char* data,
//    unsigned long size_data,
//    unsigned long* n_data,
//    unsigned long index_trigger,
//    unsigned long index_auxiliar)
//{
//    int result = EUT_NONE;
//    unsigned long index, i_trg = 0, i_aux = 0;
//
//    if (n_lines_aux_ <= 1) i_aux = 0;
//    else if (index_auxiliar >= n_lines_aux_) i_aux = n_lines_aux_ - 1;
//    else i_aux = index_auxiliar;
//
//    if (n_lines_trg_ <= 1) i_trg = 0;
//    else if (index_trigger >= n_lines_trg_) i_trg = n_lines_trg_ - 1;
//    else i_trg = index_trigger;
//
//    index = i_aux * n_lines_trg_ + i_trg;
//    if (size_data < size_)
//    {
//        if ((result = CBufferPtr::SetData(data, size_data, index)) < 0)
//            return RLOG(result);
//    }
//    else
//    {
//        if ((result = CBufferPtr::SetData(data, size_, index)) < 0)
//            return RLOG(result);
//    }
//    if (n_data != NULL) *n_data = result;
//    return EUT_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferScan::LoadData(unsigned char *data, unsigned long n_data, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned long block_size, unsigned long data_size)
{
   int result = EUT_NONE;

   if (n_lines_trg_ != n_lines_trg || n_lines_aux_ != n_lines_aux || buffer_block_size_ != block_size || buffer_data_size_ != data_size)
   {
      if ((result = Resize(n_lines_trg, n_lines_aux, block_size, data_size, GetLeftShift())) < 0) return RLOG(result);
   }     
   if ((result = CBufferPtr::Write(data, n_data, 0, 0)) < 0) return RLOG(result);
   return result;
}

