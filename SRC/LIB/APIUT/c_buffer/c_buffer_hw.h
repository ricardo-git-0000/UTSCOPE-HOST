//---------------------------------------------------------------------------

#ifndef c_buffer_hwH
#define c_buffer_hwH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_critical_section.h"

#define TRM_POS_NMU			1

typedef struct TImg
{
	TImg *sig;
    unsigned long size;
    short int *data;
} TImg;

class CBufferHW
{
private:
   vector<int> offset_alignment_;

    unsigned long acqbuf_size_;
    unsigned long wr_;
    unsigned long rd_;
    unsigned long acqbuf_capacity_;
    unsigned long image_size_;
    unsigned long image_size_alignment_;

    unsigned long imgbuf_size_;
    unsigned long imgbuf_num_;
    int SIZE_HEADER;

    short int *buffer;
    CCriticalSection *plock;

    TImg *wr_img;
    TImg *rd_img;
    CCriticalSection *plock_img_;

   bool log_circular_buffer_;
   bool log_acq_counter_;
//   bool log_acq_encoder_;
   bool log_acq_size_;
   bool log_acq_number_;
   FILE *flog_circular_buffer_;
	FILE *flog_acq_counter_;
	FILE *flog_acq_counter_0_;
	FILE *flog_acq_counter_1_;
	FILE *flog_acq_size_;
   FILE *flog_acq_number_;
   AnsiString logname_circular_buffer_;
   AnsiString logname_acq_counter_;
   AnsiString logname_acq_counter_0_;
   AnsiString logname_acq_counter_1_;
   AnsiString logname_acq_size_;
   AnsiString logname_acq_number_;

public:
   vector<int> channel_size_alignment_;

   CBufferHW (unsigned long size);
   ~CBufferHW();
   unsigned long Print(FILE *f);
   int OffsetAlignmentResize (int n_ch);
   int OffsetAlignment (int offset_alignment, int ch);
   int Add (short *trama, unsigned int ndat);
   int Clear_HWBuffer (void);
   int Clear_AcquisitionBuffer (void);
   int Read (vector<short int> &data);
   int ReadSwap (void);
   int ReadSwap_AllBuffer (void);
   unsigned long NumDatos (void);
//   short int SamplesNumber (void);
//   bool ImageComplete (void);
   void ImageSize (unsigned long data);
   unsigned long ImageSize (void);
   void DBG_FileOpen (void);
   void DBG_FileClose (void);
   void DelBufferImg (TImg *img);
   TImg *CreateImg (int channel_size_alignment);
   int AddImg (TImg *img_new);
   TImg *GetImg (void);
   int DecoDataBuffer_new (void);
   int DecoDataBuffer (int *ch=NULL);
   int DecoDataBuffer_v0105 (int *ch);
   int DecoDataBuffer_v0106 (int *ch);
   int DecoDataBuffer_v010B (int *ch);
   int DecoDataBuffer_v0111(int* ch);
   unsigned long AcquisitionDataSize (void) {return imgbuf_size_ * 2;}   // Bytes

   unsigned long AcquisitionBufferSize (void) {return acqbuf_size_ * 2;} // Bytes
   unsigned long ImageBufferNumber (void) {return imgbuf_num_;}
   int GetSizeHeader(void) {return SIZE_HEADER;}

   unsigned long GetMemory_BufferDifraScope(void) {return acqbuf_capacity_;}
   unsigned long GetMemoryUsed_BufferDifraScope(void) {return acqbuf_size_;}
   unsigned long GetMemoryUsed_BufferAcquisitions(void) {return imgbuf_size_;}
   unsigned long GetMemoryUsed_BufferAcquisitionsNumber(void) {return imgbuf_num_;}

   void SelectLogData_HWCircularBuffer (bool data) {log_circular_buffer_ = data;}
   void SelectLogData_AcqBufferCounter (bool data) {log_acq_counter_ = data;}
   void SelectLogData_AcqBufferSize (bool data) {log_acq_size_ = data;}
   void SelectLogData_AcqBufferNumber (bool data) {log_acq_number_ = data;}
   bool SelectLogData_HWCircularBuffer (void) {return log_circular_buffer_;}
   bool SelectLogData_AcqBufferCounter (void) {return log_acq_counter_;}
//   bool SelectLogData_AcqEncoder (void) {return log_acq_encoder_;}
   bool SelectLogData_AcqBufferSize (void) {return log_acq_size_;}
   bool SelectLogData_AcqBufferNumber (void) {return log_acq_number_;}
	bool CheckAcquisitionData(short int* buffer, int buffer_size);
	bool CheckAcquisitionData_v010B(short int *buffer, int buffer_size);
    bool CheckAcquisitionData_v0111(short int* buffer, int buffer_size);
};

#endif
