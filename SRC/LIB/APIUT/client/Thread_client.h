//---------------------------------------------------------------------------

#ifndef Thread_clientH
#define Thread_clientH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <vector>
#include <winsock2.h>   //prueba

#include <windows.h>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "thread_vsapi.h"
#include "c_buffer_send_client.h"
#include "c_buffer_receive_client.h"
#include "c_acq_data.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define CLIENT_RECV_SIZE_BUFFER             67108864
#define N_MAX_LOG 100

#define CLIENT_PORT_DEFAULT   0xC0C0
#define CLIENT_TRM_HEADER            0x1234
#define CLIENT_TRM_FOOTER            0x4321

#define ST_ThreadClient_LogMessage     0
#define ST_ThreadClient_LogWarnning    1
#define ST_ThreadClient_LogError       2

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef enum TThread_Client_Status
{
	ST_ThreadClient_Stopped            = 0,
	ST_ThreadClient_Starting           = 1,
   ST_ThreadClient_Listen             = 2,
   ST_ThreadClient_Listening          = 3,
	ST_ThreadClient_Connected          = 4,
	ST_ThreadClient_Stopping           = 5,
   ST_ThreadClient_StoppingThreadAcq  = 6,
} TThread_Client_Status;

typedef struct TThread_Client_Log
{
   int type;
   AnsiString str;
} TThread_Client_Log;

// _____________________________________________________________________________
// ------ TThread_Client class
// _____________________________________________________________________________
// =============================================================================

class TThread_Client
{
private:

   int tcp_port_;
   AnsiString ip_address_;
   SOCKET client_socket_;
   int backlog_;
   CBufferSendClient *send_buffer_;
   CBufferReceiveClient* receive_buffer_;
   timeval timeout_;

   //unsigned short id_send_frame_;
   unsigned short id_send_data_;
   unsigned short id_send_data_struct_;
   unsigned short id_send_data_file_;
   unsigned short id_send_data_frame_;
   unsigned long n_send_data_;
   
   unsigned short id_receive_data_; 
   unsigned long n_recv_data_;   

   bool locked_;
   bool end_;
   TThread_Client_Status status_;
   int error_;

   TThread_Client_Log send_log_[N_MAX_LOG];
   TThread_Client_Log receive_log_[N_MAX_LOG];
   int wr_send_log_;
   int rd_send_log_;
   int wr_receive_log_;
   int rd_receive_log_;
   CCriticalSection *plock_send_log_;
   CCriticalSection* plock_receive_log_;

   vector<short int> buffer_snd_;
   vector<short int> buffer_rcv_;

   CTimeout* rd_send_log_timeout_;
   CTimeout* rd_receive_log_timeout_;
   bool enabled_send_log_;
   bool enabled_receive_log_;

   void WRSendLog(AnsiString str, int type = ST_ThreadClient_LogMessage);
   void WRReceiveLog(AnsiString str, int type = ST_ThreadClient_LogMessage);
   int SendData(TBufferSendClient* data);

protected:

public:

   HANDLE thread_handle_;
   DWORD thread_id_;
   bool Terminated;
   DWORD wait_timeout_;
   TThreadPriority Priority;

   TThread_Client (bool CreateSuspended, AnsiString ip_address, int tcp_port);
   ~TThread_Client();
   void ThreadFunction(void);
   void Terminate(void) {Terminated = true;}
   void WaitFor(void) {WaitForSingleObject(thread_handle_, wait_timeout_);}
   int Resume(void);

   int GetError(void) {return error_;}
   int GetPort(void) { return tcp_port_; }
   AnsiString GetIPAddress(void) { return ip_address_; }
   bool End(void) {return end_;}
   TThread_Client_Status GetStatus(void) {return status_;}
   void Locked(bool data) {locked_ = data;}
   bool Locked(void) {return locked_;}
   void Send(CAcqData* acq, int id_vch);
   void Send(char *file);
   void Send(vector<short int>& frame, int n_data);
   int RDSendLog(char* str, int* type);
   int RDReceiveLog(char* str, int* type);
   int SendBufferLogNumber(void);
   int ReceiveBufferLogNumber(void);
   unsigned long SentDataSize(void) { return n_send_data_; }
   unsigned long ReceivedDataSize(void) { return n_recv_data_; }   
   unsigned long SendBufferDataNumber(void);
   unsigned long ReceiveBufferDataNumber(void);
   unsigned long SentData(unsigned long* n_data_frames, unsigned long* n_data_struct, unsigned long* n_data_files);
   unsigned long ReceivedData(void);
};

DWORD Execute(void);

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

extern TThread_Client *gb_process_client;

#endif
