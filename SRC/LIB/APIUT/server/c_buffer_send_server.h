//---------------------------------------------------------------------------

#ifndef c_buffer_send_serverH
#define c_buffer_send_serverH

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
#include "c_virtual_channel.h"
#include "ut_reg.h"

#define SERVER_SEND_TRM_SIZE_BSCAN_HEADER 3//5
#define SERVER_SEND_TRM_SIZE_ASCAN_HEADER 0
#define SERVER_SEND_TRM_N_GATES           4
#define SERVER_SEND_TRM_N_ENCODERS        4
#define SERVER_SEND_TRM_MAX_N_SAMPLES     20000
#define SERVER_SEND_TRM_MAX_ACQ_SIZE      5100000 // TRM_MAX_N_SAMPLES * TRM_MAX_N_LINES
#define SERVER_SEND_TRM_MAX_N_LINES       256

#define SERVER_SEND_CONFIG       0x0001
#define SERVER_SEND_IMAGE        0x0002
#define SERVER_SEND_FILE         0x0003
//#define SERVER_SEND_EXIT         0x0004
#define SERVER_SEND_FRAME        0x0005
#define SERVER_SEND_ACQ_STRUCT_v1   0x0006
#define SERVER_SEND_ACQ_STRUCT_v2   0x0007
#define SERVER_SEND_ACQ_STRUCT		0x0008

#define SERVER_SEND_iCAMPO    			'['
#define SERVER_SEND_fCAMPO    			']'

typedef struct TBufferSendServer_Gate
{
   uint16 peak;
   uint16 peak_pos;
   uint16 start;
   uint16 end;
   uint16 alarm;
   float peak_value;
   float peak_distance;
   float peak_time;
} TBufferSendServer_Gate;

typedef struct TBufferSendServer_Encoder
{
   int32 value;
   uint32 index;
} TBufferSendServer_Encoder;

typedef struct TBufferSendServer_Acquisition
{
   int id_vch;
   vector<int16> data;
   uint32 acq_counter;
   uint32 trg_counter;
   uint32 n_samples;
   vector<TBufferSendServer_Gate> hw_gate;
   vector<TBufferSendServer_Gate> sw_gate;
   vector<TBufferSendServer_Encoder> encoder;
   uint32 time_stamp;
   uint16 trigger_error;
   uint16 dma_memory;
   uint16 user_tag;
} TBufferSendServer_Acquisition;

typedef struct TBufferSendServer_Config
{
   int id_vch;
   vector<char> buffer_snd;
} TBufferSendServer_Config;

typedef struct TBufferSendFlags
{
   bool send_data;
   bool send_acq_counter;
   bool send_trg_counter;
   bool send_hw_gate;
   bool send_sw_gate;
   bool send_time_stamp;
   bool send_encoder;
   bool send_trigger_error;
   bool send_dma_memory;
   bool send_user_tag;
} TBufferSendFlags;

typedef struct TBufferSendServer
{
   unsigned short type;
   char name[255];
   vector<short int> frame;
   TBufferSendServer_Config* config;
   TBufferSendServer_Acquisition *acquisition;
   vector<short int> image;
   short int image_n_samples;
   short int image_n_ascan;
   int image_id_trigger;
   TBufferSendFlags flags;
   TBufferSendServer*sig;
} TBufferSendServer;

class CBufferSendServer
{
private:

   unsigned long msgbuf_num_;
   CCriticalSection *plock_;
   TBufferSendServer *wr_img;
   TBufferSendServer*rd_img;
   TBufferSendFlags flags_;

public:

   CBufferSendServer(TBufferSendFlags flags);
   ~CBufferSendServer();
   int Clear(void);
   void DelBufferImg (TBufferSendServer *img);
   int AddConfig(CVirtualChannel* vch);
   int AddAcquisition (CAcqData *img_new, int id_vch);
   int AddFile(char *file);
   int AddFrame(vector<short int>& frame, int n_data);
   int AddImage(vector<short int>& image, int n_ascan, int n_samples, int id_trigger);
   int AddImage(CPtr *image, int n_ascan, int n_samples, int id_trigger, char *name);
   int AddBuffer(short int* buffer, unsigned long n_data);
   TBufferSendServer * GetBufferData(void);
   unsigned long BufferDataNumber (void) {return msgbuf_num_;}
   void Release (void);
   int WriteField(vector<char>& buffer, vector<float>& data);
   int WriteField(vector<char>& buffer, int data);
   int WriteField(vector<char>& buffer, float data);
};

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#endif
