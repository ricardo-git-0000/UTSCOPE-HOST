//---------------------------------------------------------------------------

#ifndef c_buffer_receive_clientH
#define c_buffer_receive_clientH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <vector>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_critical_section.h"
#include "c_acq_data.h"

#define CLIENT_RECEIVE_TRM_SIZE_BSCAN_HEADER 3//5
#define CLIENT_RECEIVE_TRM_SIZE_ASCAN_HEADER 0
#define CLIENT_RECEIVE_TRM_N_GATES           4
#define CLIENT_RECEIVE_TRM_N_ENCODERS        4
#define CLIENT_RECEIVE_TRM_MAX_N_SAMPLES     20000
#define CLIENT_RECEIVE_TRM_MAX_ACQ_SIZE      5100000 // TRM_MAX_N_SAMPLES * TRM_MAX_N_LINES
#define CLIENT_RECEIVE_TRM_MAX_N_LINES       256

#define CLIENT_RECEIVE_ACQ_STRUCT     0x0001
#define CLIENT_RECEIVE_FRAME      0x0002
#define CLIENT_RECEIVE_FILE       0x0003

typedef struct TBufferReceiveClient_Acquisition
{
   bool send_bscan;
   bool send_acq_counter;
   bool send_hw_gate;
   bool send_hw_gate_peak;
   bool send_hw_gate_peak_pos;
   bool send_hw_gate_start;
   bool send_hw_gate_alarm;
   bool send_time_stamp;
   bool send_encoder;
   bool send_encoder_offset;
   bool send_trigger_error;
   bool send_dma_memory;
   bool send_user_tag;

   int id_vch;
   vector<int16> data;
   uint32 acq_counter;
   uint32 n_samples;
   uint16 n_ascan;
   vector<uint16> hw_gate_peak;
   vector<uint16> hw_gate_peak_pos;
   vector<uint16> hw_gate_start;
   vector<uint16> hw_gate_alarm;
   uint32 time_stamp;
   vector<int32> encoder_value;
   vector<uint32> encoder_index;
   int32 encoder_offset;
   uint16 trigger_error;
   uint32 dma_memory;
   uint32 user_tag;
} TBufferReceiveClient_Acquisition;

typedef struct TBufferReceiveClient
{
   unsigned short type;
   char file[255];
   vector<short int> frame;
   TBufferReceiveClient_Acquisition *acquisition;
   TBufferReceiveClient *sig;
} TBufferReceiveClient;

class CBufferReceiveClient
{
private:

   unsigned long msgbuf_num_;
   CCriticalSection *plock_;
   TBufferReceiveClient*wr_img;
   TBufferReceiveClient*rd_img;

public:

   CBufferReceiveClient();
   ~CBufferReceiveClient();
   int Clear(void);
   void DelBufferImg (TBufferReceiveClient *img);
   int AddAcquisition (CAcqData *img_new, int id_vch);
   int AddFile(char *file);
   int AddFrame(vector<short int>& frame, int n_data);
   TBufferReceiveClient * GetBufferData(void);
   unsigned long BufferDataNumber (void) {return msgbuf_num_;}
   void Release (void);
};

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#endif
