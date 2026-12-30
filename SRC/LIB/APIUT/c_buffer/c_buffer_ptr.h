#ifndef c_buffer_ptrH
#define c_buffer_ptrH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_critical_section.h"

// _____________________________________________________________________________
// ------ CPtr class
// _____________________________________________________________________________
// =============================================================================
class CPtr
{
public:

    unsigned char *data;
    unsigned long long n_data;
    unsigned long data_size;

    CPtr::CPtr(AnsiString name);
    CPtr::~CPtr();
    BOOL WaitFor (void);
    void Release (void);
    BOOL Acquire (int type, bool safe_access=true, bool *non_blocking=NULL);

protected:

private:

    bool locked_;
    CCriticalSection *plock_data_;
    CCriticalSection *plock_access_;
    AnsiString name_;
};

// _____________________________________________________________________________
// ------ CBufferPtr class
// _____________________________________________________________________________
// =============================================================================
class CBufferPtr
{
public:

    CPtr *ptr_;

    CBufferPtr::CBufferPtr (bool lshift, AnsiString name, unsigned long n_lines_trg, unsigned long n_lines_aux);
    CBufferPtr::~CBufferPtr();
    bool IsEmpty(void) { return buffer_capacity_ == 0; }
    void MemoryFree(void);
    void Release (void);
    BOOL Acquire (int type, bool safe_access=true);
    unsigned long GetTriggerLinesNumber(void) { return n_lines_trg_; }
    unsigned long GetAuxiliarLinesNumber(void) { return n_lines_aux_; }
    uint64 GetSize(void) {return size_;}
    unsigned long GetDataSize(void) {return buffer_data_size_;}
    unsigned long GetBlockCapacity(void) {return buffer_n_blocks_capacity_;}
    bool MemSize (unsigned long buffer_n_blocks_capacity, unsigned long buffer_block_size, unsigned long buffer_data_size, bool lshift);
    unsigned long GetBufferBlockSize(void) {return buffer_block_size_;}
    int SetLeftShift(bool data);
    bool GetLeftShift(void) { return lshift_; }
    int SetFileData(fstream &f, __int64 position, int data_size);
    int WriteFile(TFileStream^ f);

protected:

    uint64 size_;
    uint64 buffer_capacity_;
    unsigned long buffer_data_size_;
    unsigned long buffer_block_size_;
    unsigned long buffer_n_blocks_capacity_;
    long n_lines_trg_;
    long n_lines_aux_;
    long idx_last_line_trg_;
    long idx_next_line_trg_;

    void Clear (bool clear_mem);
    void ClearBufferValue(int value);
    int Resize (unsigned long n_blocks, unsigned long block_size, unsigned long data_size, bool lshift);
    int Write (unsigned char* data, uint64 n_data, unsigned long index_trg, unsigned long index_aux);
    int Write_ShortToFloat (short int* data, unsigned long n_data, unsigned long index_trg, unsigned long index_aux, unsigned int* progress=NULL);
    int MemCpy (unsigned char* data, uint64 n_data, unsigned long index_trg, unsigned long index_aux);
    int MemCpy_ShortToFloat (short int *data, uint64 n_data, unsigned long index_trg, unsigned long index_aux, unsigned int *progress=NULL);
    CPtr *GetPtr (unsigned long index_trg, unsigned long index_aux, bool safe_access=true);
    int GetData (unsigned char *data, uint64 n_data, unsigned long index_trg, unsigned long index_aux);
    uint64 GetBufferCapacity(void) {return buffer_capacity_;}

private:

    unsigned char *buffer_;
    //bool buffer_lshift_select_;
    //bool buffer_lshift_start_;
    bool buffer_lshift_flag_;
    bool lshift_;
    int clear_buffer_value_;
    AnsiString name_;
};

// _____________________________________________________________________________
// ------ D A T A   T Y P E S
// =============================================================================

typedef struct TPtrBufferGate
{
	CPtr *peak_ad_value;
    CPtr *position_sample;
    CPtr *start_sample;
    CPtr* end_sample;
    CPtr *alarm;
} TPtrBufferGate;

#endif
