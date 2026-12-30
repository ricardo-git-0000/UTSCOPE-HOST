//---------------------------------------------------------------------------

#ifndef Thread_serverH
#define Thread_serverH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <vector>
//#include <winsock2.h>   //prueba

#include <windows.h>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "thread_vsapi.h"
#include "c_buffer_send_server.h"
#include "c_buffer_receive_server.h"
#include "ut_reg.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define N_MAX_LOG 100

#define SERVER_PORT_DEFAULT   0xC0C0
#define SERVER_TRM_HEADER            0x1234
#define SERVER_TRM_FOOTER            0x4321

#define ST_ThreadServer_LogMessage     0
#define ST_ThreadServer_LogWarnning    1
#define ST_ThreadServer_LogError       2

#define LOG_SEND_FILE_NAME   "LOG_SERVER_SEND.TXT"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef enum TThread_Server_Status
{
	ST_ThreadServer_Stopped            = 0,
	ST_ThreadServer_Starting           = 1,
   ST_ThreadServer_Listen             = 2,
   ST_ThreadServer_Listening          = 3,
	ST_ThreadServer_Connected          = 4,
	ST_ThreadServer_Stopping           = 5,
   ST_ThreadServer_StoppingThreadAcq  = 6,
} TThread_Server_Status;

typedef struct TThread_Server_Log
{
   int type;
   AnsiString str;
} TThread_Server_Log;

// _____________________________________________________________________________
// ------ TThread_Server class
// _____________________________________________________________________________
// =============================================================================

class TThread_Server
{
private:

	bool log_terminate_;
	bool log_send_enabled_;
	bool log_send_writing_;
	bool log_send_signal_disabled_;
	AnsiString log_send_file_ = "";
	FILE* log_send_handle_ = NULL;

	SOCKET server_socket_;
   SOCKET client_socket_;
   struct sockaddr_in client_addr_;
   int server_port_;
   int backlog_;
   CBufferSendServer *send_buffer_;
   CBufferReceiveServer* receive_buffer_;
   timeval timeout_;

   AnsiString external_app_;
   unsigned short id_send_data_;
   unsigned short id_send_data_struct_;
   unsigned short id_send_data_file_;
   unsigned short id_send_data_frame_;
   unsigned long n_send_data_;
   
   unsigned short id_receive_data_; 
   unsigned long n_recv_data_;   

   bool locked_;
   bool paused_;
   bool end_;
   TThread_Server_Status status_;
   int error_;

   TThread_Server_Log send_log_[N_MAX_LOG];
   TThread_Server_Log receive_log_[N_MAX_LOG];
   int wr_send_log_;
   int rd_send_log_;
   int wr_receive_log_;
   int rd_receive_log_;
   CCriticalSection *plock_send_log_;
   CCriticalSection* plock_receive_log_;

   std::vector<short int> buffer_snd_;
   std::vector<char> buffer_rcv_;

   CTimeout* rd_send_log_timeout_;
   CTimeout* rd_receive_log_timeout_;
   bool enabled_send_log_;
   bool enabled_receive_log_;
   int sleep_ms_;

   TBufferSendFlags flags_;

   void WRSendLog(AnsiString str, int type = ST_ThreadServer_LogMessage);
   void WRReceiveLog(AnsiString str, int type = ST_ThreadServer_LogMessage);
   int SendData(TBufferSendServer* data);
   PROCESS_INFORMATION LaunchProcess(std::string app, std::string arg = "");
   bool IsProcessActive(PROCESS_INFORMATION pi);
   bool StopProcess(PROCESS_INFORMATION& pi);
   void LOG_Open(void);
   void LOG_Close(void);
   void LOG_Write(char* data, int n_data);
   int Receive(void);

protected:

public:

   HANDLE thread_handle_;
   DWORD thread_id_;
   bool Terminated;
   DWORD wait_timeout_;
   TThreadPriority Priority;

   TThread_Server (bool CreateSuspended, int server_port, AnsiString external_app="");
   ~TThread_Server();
   void ThreadFunction(void);
   void Terminate(void) {Terminated = true;}
   void WaitFor(void) {WaitForSingleObject(thread_handle_, wait_timeout_);}
   int Resume(void);

   int GetError(void) {return error_;}
   int GetPort(void) { return server_port_; }
   AnsiString GetExternalApp(void) { return external_app_; }
   bool End(void) {return end_;}
   TThread_Server_Status GetStatus(void) {return status_;}
   void Locked(bool data) {locked_ = data;}
   bool Locked(void) {return locked_;}
   void Send(CVirtualChannel* vch);
   void Send(CAcqData* acq, int id_vch);
   void Send(char *file);
   void Send(vector<short int>& frame, int n_data);
   void Send(vector<short int>& image, int n_ascan, int n_samples, int id_trigger);
   void Send(CPtr* ptr_buffer, int n_ascan, int n_samples, int id_trigger, char* name=NULL);
   void Send(short int* buffer, unsigned long n_data);
   int RDSendLog(char* str, int* type);
   int RDReceiveLog(char* str, int* type);
   int SendBufferLogNumber(void);
   int ReceiveBufferLogNumber(void);
   unsigned long SentDataSize(void) { return n_send_data_; }
   unsigned long ReceivedDataSize(void) { return n_recv_data_; }   
   unsigned long SendBufferDataNumber(void);
   unsigned long ReceiveBufferDataNumber(void);
   int64 SendData_SERVER_SEND_ACQ_STRUCT_v2(TBufferSendServer* data);
   int64 SendData_SERVER_SEND_ACQ_STRUCT(TBufferSendServer* data);
   unsigned long SentData(unsigned long* n_data_frames, unsigned long* n_data_struct, unsigned long* n_data_files);
   unsigned long ReceivedData(void);
   bool Connected(void) { return client_socket_ != INVALID_SOCKET && !locked_ && status_ == ST_ThreadServer_Connected; }
   void Sleep(int data) { sleep_ms_ = data; }
   void SetLogSendEnabled(bool data) { log_send_enabled_ = data; }
   void LOG_Enabled(bool data);
   void LOG_Terminate(void);

};

DWORD Execute(void);

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

extern TThread_Server *gb_process_server;
extern char gb_msg_progress_server[255];
extern int gb_thread_server_sleep;

#endif
