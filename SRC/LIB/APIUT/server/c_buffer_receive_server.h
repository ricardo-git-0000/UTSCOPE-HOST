//---------------------------------------------------------------------------

#ifndef c_buffer_receive_serverH
#define c_buffer_receive_serverH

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

#define SERVER_RECEIVE_TRM_SIZE_BSCAN_HEADER 3//5
#define SERVER_RECEIVE_TRM_SIZE_ASCAN_HEADER 0
#define SERVER_RECEIVE_TRM_N_GATES           4
#define SERVER_RECEIVE_TRM_N_ENCODERS        4
#define SERVER_RECEIVE_TRM_MAX_N_SAMPLES     20000
#define SERVER_RECEIVE_TRM_MAX_ACQ_SIZE      5100000 // TRM_MAX_N_SAMPLES * TRM_MAX_N_LINES
#define SERVER_RECEIVE_TRM_MAX_N_LINES       256

#define SERVER_RECEIVE_ACQ_STRUCT     0x0001
#define SERVER_RECEIVE_FRAME      0x0002
#define SERVER_RECEIVE_FILE       0x0003

#define CMD_STR_PAUSE		"pause\n"
#define CMD_STR_CONTINUE	"continue\n"

#define CMD_PAUSE		1
#define CMD_CONTINUE	2

typedef struct TBufferReceiveServer_Data
{
	int32 command;
	vector<int32> parameters;
} TBufferReceiveServer_Data;

typedef struct TBufferReceiveServer
{
	TBufferReceiveServer_Data *data;
	TBufferReceiveServer *sig;
} TBufferReceiveServer;

class CBufferReceiveServer
{
private:

   unsigned long msgbuf_num_;
   CCriticalSection *plock_;
   TBufferReceiveServer *wr_img;
   TBufferReceiveServer *rd_img;

public:

   CBufferReceiveServer();
   ~CBufferReceiveServer();
   int Clear(void);
   void DelBufferImg (TBufferReceiveServer *img);
   int AddCommand(char * command, int size);
   TBufferReceiveServer * GetBufferData(void);
   unsigned long BufferDataNumber (void) {return msgbuf_num_;}
   void Release (void);
};

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#endif
