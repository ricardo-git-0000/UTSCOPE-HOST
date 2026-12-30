// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <winsock2.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"
#include "Thread_server.h"
#include "tad.h"
#include "ut_reg.h"
#include "ut_error_code.h"
#include "log.h"
#include "winsock_api.h"
#include "eth_error_code.h"
#include "ut_error_code.h"
#include "c_buffer_send_server.h"
#include "c_buffer_receive_server.h"
#include "winsock_api.h"
#include "ut_statistics.h"
#include "fileformat.h"
#include "c_virtual_channel.h"
#include "eth.h"
#include "apiut.h"
#include <thread>

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

TThread_Server * gb_process_server = NULL;
char gb_msg_progress_server[255] = "";
int gb_thread_server_sleep = 0;

// _____________________________________________________________________________
// ------ Visual Studio Inferface - TThread_Server class Methods
// _____________________________________________________________________________
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
DWORD WINAPI TThread_Server_Execute(LPVOID lpParam)
{
DWORD result = 0;

   if (gb_process_server != NULL)
   {
      gb_process_server->ThreadFunction();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
HANDLE TThread_Server_CreateThread (bool CreateSuspended, LPDWORD thread_id)
{
HANDLE result = NULL;
DWORD dwCreationFlags = 0;

   if (CreateSuspended) dwCreationFlags = CREATE_SUSPENDED;
//SECURITY_ATTRIBUTES security_attributes;
//
//   security_attributes.bInheritHandle = TRUE;
//   security_attributes.nLength = sizeof(security_attributes);
   if ((result = CreateThread (   
            NULL,                      // default security attributes
            0,                         // use default stack size
            TThread_Server_Execute,   // thread function name
            NULL,                      // argument to thread function
            dwCreationFlags,           // use default creation flags
            thread_id)) == NULL)     // returns the thread identifier
   {
      //Microsoft::VisualStudio::ErrorHandler(TEXT("CreateThread"));
      ELOG(charEUT_IdThreadNULL, EUT_IdThreadNULL);
   }
   return result;
}


// _____________________________________________________________________________
// ------ TThread_Server class Methods
// _____________________________________________________________________________
// =============================================================================

//---------------------------------------------------------------------------

//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
//
//      Synchronize(&UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall TThread_AdqImg::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TThread_Server::TThread_Server (bool CreateSuspended, int server_port, AnsiString external_app)
{
    log_terminate_ = false;
    log_send_enabled_ = false;
    log_send_writing_ = false;
    log_send_signal_disabled_ = false;
    log_send_file_ = "";
    log_send_handle_ = NULL;

    flags_.send_data = true;
   flags_.send_acq_counter = true;
   flags_.send_trg_counter = false;
   flags_.send_hw_gate = true;
   flags_.send_sw_gate = true;
   flags_.send_time_stamp = true;
   flags_.send_encoder = true;
   flags_.send_trigger_error = true;
   flags_.send_dma_memory = false;
   flags_.send_user_tag = false;

   external_app_ = external_app;
   server_socket_ = INVALID_SOCKET;
   client_socket_ = INVALID_SOCKET;
   server_port > 1 ? server_port_ = server_port : server_port_ = SERVER_PORT_DEFAULT;
   backlog_ = 1;
   locked_ = false;
   paused_ = false;
   status_ = ST_ThreadServer_Stopped;
   plock_send_log_ = new CCriticalSection("Thread Server Send Log (lock)");
   plock_receive_log_ = new CCriticalSection("Thread Server Receive Log (lock)");
   if ((send_buffer_ = new CBufferSendServer(flags_)) == NULL) error_ = -1;
   if ((receive_buffer_ = new CBufferReceiveServer()) == NULL) error_ = -1;

   this->Terminated = false;
   this->error_ = EUT_NONE;
   this->wait_timeout_ = 3000;
   this->Priority = tpNormal;
   this->thread_handle_ = TThread_Server_CreateThread (CreateSuspended, &this->thread_id_);
   if (thread_handle_ == NULL) error_ = ELOG(charEUT_IdThreadNULL, EUT_IdThreadNULL);
   end_ = true;
   rd_send_log_timeout_ = new CTimeout(3000, MILISECONDS);
   enabled_send_log_ = true;
   rd_send_log_ = wr_send_log_ = 0;
   rd_receive_log_timeout_ = new CTimeout(3000, MILISECONDS);
   enabled_receive_log_ = true;
   rd_receive_log_ = wr_receive_log_ = 0;
   id_send_data_ = 0;
   id_send_data_struct_ = 0;
   id_send_data_file_ = 0;
   id_send_data_frame_ = 0;
   id_receive_data_ = 0;
   sleep_ms_ = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TThread_Server::~TThread_Server(void)
{
   if (plock_send_log_ != NULL)
   {
      delete plock_send_log_;
      plock_send_log_ = NULL;
   }
   if (plock_receive_log_ != NULL)
   {
      delete plock_receive_log_;
      plock_receive_log_ = NULL;
   }
   if (send_buffer_ != NULL)
   {
      delete send_buffer_;
      send_buffer_ = NULL;
   }
   if (receive_buffer_ != NULL)
   {
      delete receive_buffer_;
      receive_buffer_ = NULL;
   }
   if (rd_send_log_timeout_ != NULL)
   {
      delete rd_send_log_timeout_;
      rd_send_log_timeout_ = NULL;
   }
   if (rd_receive_log_timeout_ != NULL)
   {
      delete rd_receive_log_timeout_;
      rd_receive_log_timeout_ = NULL;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::ThreadFunction(void)
{
int i, result, data_int, buffer_size, bytes_recv;
char str[255];
AnsiString ansi_str;
TBufferSendServer* send_data = NULL;
TBufferReceiveServer* receive_data = NULL;
bool flag;

    error_ = 0;
    end_ = false;
    timeout_.tv_sec = 0;
    timeout_.tv_usec = 500;
    status_ = ST_ThreadServer_Starting;

    rd_send_log_timeout_->Start();
    rd_receive_log_timeout_->Start();

    sprintf(gb_msg_progress_server, "Openning Server Port %d...", server_port_);
    if ((server_socket_ = tcpcom_server(server_port_)) != INVALID_SOCKET)
    {
        n_recv_data_ = 0;
        n_send_data_ = 0;
        sprintf(gb_msg_progress_server, "Openning Server Port %d... OK", server_port_);
        WRSendLog(gb_msg_progress_server);
        WRReceiveLog(gb_msg_progress_server);
        status_ = ST_ThreadServer_Listen;
        sprintf(gb_msg_progress_server, "Listen Server Socket...");

        while (!Terminated && error_ >= 0)
        {
            if (!locked_)
            {
                switch (status_)
                {
                    case ST_ThreadServer_Listen:
                        client_socket_ = INVALID_SOCKET;
                        //Listen to incoming connections
                        if (listen(server_socket_, backlog_) == 0)
                        {
                            sprintf(gb_msg_progress_server, "Listening Server Socket... OK");
                            WRSendLog(gb_msg_progress_server);
                            WRReceiveLog(gb_msg_progress_server);
                            status_ = ST_ThreadServer_Listening;
                            sprintf(gb_msg_progress_server, "Waiting Client Connection...");
                            WRSendLog(gb_msg_progress_server);
                            WRReceiveLog(gb_msg_progress_server);
                        }
                        else
                        {
                            sprintf(gb_msg_progress_server, "Listening Server Socket... ERROR");
                            WRSendLog(gb_msg_progress_server, ST_ThreadServer_LogError);
                            WRReceiveLog(gb_msg_progress_server, ST_ThreadServer_LogError);
                        }
                        break;
                    case ST_ThreadServer_Listening:
                        if ((result = ws_accept(server_socket_, &client_socket_, (struct sockaddr*)&client_addr_)) != WSAEWOULDBLOCK)
                        {
                            if (client_socket_ != INVALID_SOCKET)
                            {
                            sprintf(gb_msg_progress_server, "Client Connection Accepted %d,%d.%d.%d", client_addr_.sin_addr.S_un.S_un_b.s_b1,
                                client_addr_.sin_addr.S_un.S_un_b.s_b2,
                                client_addr_.sin_addr.S_un.S_un_b.s_b3,
                                client_addr_.sin_addr.S_un.S_un_b.s_b4);
                            WRSendLog(gb_msg_progress_server);
                            WRReceiveLog(gb_msg_progress_server);

                            data_int = sizeof(buffer_size);
                            if ((result = ws_getsockopt(SOL_SOCKET, SO_SNDBUF, (char*)&buffer_size, &data_int, client_socket_)) < 0)
                            { 
                                buffer_snd_.clear(); 
                                RLOG(result); 
                            }
                            else if (buffer_size > 0) buffer_snd_.resize(buffer_size);

                            else buffer_snd_.clear();
                        
                            if ((result = ws_getsockopt(SOL_SOCKET, SO_RCVBUF, (char*)&buffer_size, &data_int, client_socket_)) < 0)
                            {
                                buffer_rcv_.clear();
                                RLOG(result);
                            }
                            else if (buffer_size > 0) buffer_rcv_.resize(buffer_size);
                            else buffer_rcv_.clear();

                            n_recv_data_ = 0;
                            n_send_data_ = 0;

                            if (gb_st_server_send_data != NULL) gb_st_server_send_data->Reset();
                            if (gb_st_server_recv_data != NULL) gb_st_server_recv_data->Reset();
                            id_send_data_ = 0;
                            id_send_data_struct_ = 0;
                            id_send_data_file_ = 0;
                            id_send_data_frame_ = 0;
                            id_receive_data_ = 0;
                            if (rd_send_log_timeout_ != NULL) rd_send_log_timeout_->Start();
                            if (rd_receive_log_timeout_ != NULL) rd_receive_log_timeout_->Start();

                            //Reply to client
                            for (i = 0; i < gb_virtual_channel.size(); i++)
                                Send(gb_virtual_channel[i]);

                            if ((result = ws_select_wr(&timeout_, client_socket_)) > 0)
                            {
                                if ((send_data = send_buffer_->GetBufferData()) != NULL)
                                {
                                    SendData(send_data);
                                    delete send_data;
                                    send_data = NULL;
                                }
                            }

                            status_ = ST_ThreadServer_Connected;
                            }
                        }
                        break;
                    case ST_ThreadServer_Connected:

                        // RECEIVE
                        timeout_.tv_usec = 200;
                        if ((result = ws_select_rd(&timeout_, client_socket_)) >= 0 && result > 0)
                        {
                            if ((bytes_recv = ws_recv((char*)&buffer_rcv_[0], buffer_rcv_.size(), client_socket_)) < 0)
                            {
                                flag = false;
                                if (strcmp(&buffer_rcv_[0], CMD_STR_CONTINUE) == 0)
                                {
                                    paused_ = false;
                                    flag = true;
                                }
                                else if (!flag && strcmp(&buffer_rcv_[0], CMD_STR_CONTINUE) == 0)
                                {
                                    paused_ = true;
                                }
                            }
                        }
                   
                        // SEND
                        timeout_.tv_usec = 500;
                        if ((result = ws_select_wr(&timeout_, client_socket_)) > 0)
                        {
                            if ((send_data = send_buffer_->GetBufferData()) != NULL)
                            {
                                SendData(send_data);
                                delete send_data;
                                send_data = NULL;
                            }
                            else if (log_terminate_)
                            {
                                LOG_Close();
                                log_terminate_ = false;
                            }
                        }
                        else if (result < 0)
                        {
                            ws_closesocket(client_socket_);
                            client_socket_ = INVALID_SOCKET;
                            status_ = ST_ThreadServer_Listen;
                        }
                        break;
                    default:
                        break;
                }
            }
            if (sleep_ms_ > 0) std::this_thread::sleep_for(std::chrono::milliseconds(sleep_ms_));
        }
        ws_closesocket(server_socket_);
        LOG_Close();
    }
    else
    {
        sprintf(gb_msg_progress_server, "Openning Server Port %d... ERROR", server_port_);
        WRSendLog(gb_msg_progress_server, ST_ThreadServer_LogError);
        WRReceiveLog(gb_msg_progress_server, ST_ThreadServer_LogError);
        ws_closesocket(server_socket_);
        error_ = ELOG(charEETH_CONNECT, EETH_CONNECT);
    }
    if (gb_st_server_send_data != NULL) gb_st_server_send_data->End();
    if (gb_st_server_recv_data != NULL) gb_st_server_recv_data->End();

    status_ = ST_ThreadServer_Stopped;
    end_ = true;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Server::Resume(void)
{
DWORD dword_value;
int priority;
   
   switch(Priority)
   {
   case tpIdle: priority = THREAD_PRIORITY_IDLE; break;
   case tpLowest: priority = THREAD_PRIORITY_LOWEST; break;
   case tpLower: priority = THREAD_PRIORITY_BELOW_NORMAL; break;
   case tpNormal: priority = THREAD_PRIORITY_NORMAL; break;
   case tpHigher: priority = THREAD_PRIORITY_ABOVE_NORMAL; break;
   case tpHighest: priority = THREAD_PRIORITY_HIGHEST; break;
   case tpTimeCritical: priority = THREAD_PRIORITY_TIME_CRITICAL; break;
   default: return ELOG(charEUT_RANGE, EUT_RANGE); break;
   }

   if (SetThreadPriority(thread_handle_, priority) == 0) 
      return ELOG(charEUT_ThreadResume, EUT_ThreadResume);

   if ((dword_value = ResumeThread(thread_handle_)) == (DWORD)-1)
      return ELOG(charEUT_ThreadResume, EUT_ThreadResume);
   
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::Send(CVirtualChannel *vch)
{
   if (client_socket_ != INVALID_SOCKET && !locked_ && !paused_)
      send_buffer_->AddConfig(vch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::Send(CAcqData *acq, int id_vch)
{
   if (client_socket_ != INVALID_SOCKET && !locked_ && !paused_)
      send_buffer_->AddAcquisition(acq, id_vch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::Send(char *file)
{
   if (client_socket_ != INVALID_SOCKET && !locked_ && !paused_)
      send_buffer_->AddFile(file);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::Send(vector<short int> &frame, int n_data)
{
   if (client_socket_ != INVALID_SOCKET && !locked_ && !paused_)
      send_buffer_->AddFrame(frame, n_data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::Send(vector<short int>& image, int n_ascan, int n_samples, int id_trigger)
{
   if (client_socket_ != INVALID_SOCKET && !locked_ && !paused_)
      send_buffer_->AddImage(image, n_ascan, n_samples, id_trigger);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::Send(CPtr *image, int n_ascan, int n_samples, int id_trigger, char *name)
{
   if (client_socket_ != INVALID_SOCKET && !locked_ && !paused_)
      send_buffer_->AddImage(image, n_ascan, n_samples, id_trigger, name);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::Send(short int *buffer, unsigned long n_data)
{
   if (client_socket_ != INVALID_SOCKET && !locked_ && !paused_)
      send_buffer_->AddBuffer(buffer, n_data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::WRSendLog(AnsiString str, int type)
{
   if (!enabled_send_log_) return;
   if (rd_send_log_timeout_->Timeout())
   {
      enabled_send_log_ = false;
      rd_send_log_ = wr_send_log_ = 0;
      send_log_[wr_send_log_].type = ST_ThreadServer_LogWarnning;
      send_log_[wr_send_log_].str = "Read Log Timeout. Log Disabled\r";
      wr_send_log_++;
   }
   else
   {
      if (plock_send_log_ != NULL && !plock_send_log_->Acquire(CS_WR)) { ELOG(charEUT_Acquire, EUT_Acquire); }
      if (wr_send_log_ >= N_MAX_LOG) wr_send_log_ = 0;
      send_log_[wr_send_log_].type = type;
      send_log_[wr_send_log_].str = str + "\r";
      wr_send_log_++;
      if (wr_send_log_ == N_MAX_LOG) wr_send_log_ = 0;
      if (plock_send_log_ != NULL) plock_send_log_->Release();
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::WRReceiveLog(AnsiString str, int type)
{
   if (!enabled_receive_log_) return;
   if (rd_receive_log_timeout_->Timeout())
   {
      enabled_receive_log_ = false;
      rd_receive_log_ = wr_receive_log_ = 0;
      receive_log_[wr_receive_log_].type = ST_ThreadServer_LogWarnning;
      receive_log_[wr_receive_log_].str = "Read Log Timeout. Log Disabled\r";
      wr_receive_log_++;
   }
   else
   {
      if (plock_receive_log_ != NULL && !plock_receive_log_->Acquire(CS_WR)) { ELOG(charEUT_Acquire, EUT_Acquire); }
      if (wr_receive_log_ >= N_MAX_LOG) wr_receive_log_ = 0;
      receive_log_[wr_receive_log_].type = type;
      receive_log_[wr_receive_log_].str = str + "\r";
      wr_receive_log_++;
      if (wr_receive_log_ == N_MAX_LOG) wr_receive_log_ = 0;
      if (plock_receive_log_ != NULL) plock_receive_log_->Release();
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Server::RDSendLog(char *str, int *type)
{
   int result = EUT_NONE;

   if (!enabled_send_log_)
   {
      send_log_[wr_send_log_].type = ST_ThreadServer_LogWarnning;
      send_log_[wr_send_log_].str = "Starting Read Log... Log Enabled\r";
      wr_send_log_++;
   }
   if (rd_send_log_ < wr_send_log_)
   {
      if (plock_send_log_ != NULL && !plock_send_log_->Acquire(CS_RD, true))
         return ELOG(charEUT_Acquire, EUT_Acquire);
      if (type != NULL) *type = send_log_[rd_send_log_].type;
      if (str != NULL) memcpy(str, &send_log_[rd_send_log_].str[0], send_log_[rd_send_log_].str.length()+1);
      result = rd_send_log_ + 1;
      rd_send_log_++;
      if (rd_send_log_ == wr_send_log_) rd_send_log_ = wr_send_log_ = 0;
      else if (rd_send_log_ == N_MAX_LOG) rd_send_log_ = 0;
      if (plock_send_log_ != NULL) plock_send_log_->Release();
   }
   rd_send_log_timeout_->Start();
   enabled_send_log_ = true;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Server::RDReceiveLog(char* str, int* type)
{
   int result = EUT_NONE;

   if (!enabled_receive_log_)
   {
      receive_log_[wr_receive_log_].type = ST_ThreadServer_LogWarnning;
      receive_log_[wr_receive_log_].str = "Starting Read Log... Log Enabled\r";
      wr_receive_log_++;
   }
   if (rd_receive_log_ < wr_receive_log_)
   {
      if (plock_receive_log_ != NULL && !plock_receive_log_->Acquire(CS_RD, true)) return ELOG(charEUT_Acquire, EUT_Acquire);
      if (type != NULL) *type = receive_log_[rd_receive_log_].type;
      if (str != NULL) memcpy(str, &receive_log_[rd_receive_log_].str[0], receive_log_[rd_receive_log_].str.length() + 1);
      result = rd_receive_log_ + 1;
      rd_receive_log_++;
      if (rd_receive_log_ == wr_receive_log_) rd_receive_log_ = wr_receive_log_ = 0;
      else if (rd_receive_log_ == N_MAX_LOG) rd_receive_log_ = 0;
      if (plock_receive_log_ != NULL) plock_receive_log_->Release();
   }
   rd_receive_log_timeout_->Start();
   enabled_receive_log_ = true;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Server::SendBufferLogNumber(void)
{
   if (rd_send_log_ < wr_send_log_) return wr_send_log_ - rd_send_log_;
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Server::ReceiveBufferLogNumber(void)
{
   if (rd_receive_log_ < wr_receive_log_) return wr_receive_log_ - rd_receive_log_;
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 TThread_Server::SendData_SERVER_SEND_ACQ_STRUCT_v2(TBufferSendServer* data)
{
    int i, result = EUT_NONE;
    int64 file_size, i_buf = 0, n_bytes;
    short int* ptr_short;
    char* ptr_buffer = NULL;
    unsigned short data_ushort;

    if (data == NULL || data->acquisition == NULL) return EUT_NONE;
    i_buf = 0;

    memset(&buffer_snd_[0], 0, 65500);

    // HEADER
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = SERVER_TRM_HEADER;
    i_buf++;

    // N. DATA OF THE FRAME
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = 0;
    i_buf++;

    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = 0;
    i_buf++;

    // FRAME COUNTER
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = id_send_data_;
    i_buf++;

    // FRAME TYPE
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = data->type;
    i_buf++;

    data_ushort = 0;
    if (flags_.send_data) data_ushort = data_ushort | 1;
    if (flags_.send_hw_gate) data_ushort = data_ushort | 1 << 1;
    if (flags_.send_sw_gate) data_ushort = data_ushort | 1 << 2;
    if (flags_.send_encoder) data_ushort = data_ushort | 1 << 3;
    if (flags_.send_time_stamp) data_ushort = data_ushort | 1 << 4;
    if (flags_.send_acq_counter) data_ushort = data_ushort | 1 << 5;
    if (flags_.send_trg_counter) data_ushort = data_ushort | 1 << 6;
    if (flags_.send_trigger_error) data_ushort = data_ushort | 1 << 7;
    if (flags_.send_dma_memory) data_ushort = data_ushort | 1 << 8;    
    if (flags_.send_user_tag) data_ushort = data_ushort | 1 << 9;

    // FLAGS
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
    buffer_snd_[i_buf] = data_ushort;
    i_buf++;

    if (flags_.send_data)
    {
        // N. SAMPLES
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->n_samples;
        i_buf++;

        // DATA
        if (i_buf >= buffer_snd_.size() + data->acquisition->data.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            memcpy(&buffer_snd_[i_buf], &data->acquisition->data[0], data->acquisition->data.size() * 2);
        i_buf += data->acquisition->data.size();
    }

    if (flags_.send_hw_gate)
    {
        // N. HW GATES
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->hw_gate.size();
        i_buf++;

        for (i = 0; i < data->acquisition->hw_gate.size(); i++)
        {
            // ID. GATE
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = i;
            i_buf++;

            if (UT_GetHWGateEnable(i, data->acquisition->id_vch) == 1)
            {
                // GATE ENABLED
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = 1;
                i_buf++;

                // PEAK
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->hw_gate[i].peak;
                i_buf++;

                // PEAK POSITION
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->hw_gate[i].peak_pos;
                i_buf++;

                // ALARM
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->hw_gate[i].alarm;
                i_buf++;

                // GATE START
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->hw_gate[i].start;
                i_buf++;
            }
            else
            {
                // GATE ENABLED
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = 0;
                i_buf++;
            }
        }
    }

    if (flags_.send_sw_gate)
    {
        // N. SW GATES
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->sw_gate.size();
        i_buf++;

        for (i = 0; i < data->acquisition->sw_gate.size(); i++)
        {
            // ID. GATE
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = i;
            i_buf++;

            if (UT_GetSWGateEnable(i, data->acquisition->id_vch) == 1)
            {
                // GATE ENABLED
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = 1;
                i_buf++;

                // PEAK
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->sw_gate[i].peak;
                i_buf++;

                // PEAK POSITION
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->sw_gate[i].peak_pos;
                i_buf++;

                // ALARM
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->sw_gate[i].alarm;
                i_buf++;

                // GATE START
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->sw_gate[i].start;
                i_buf++;
            }
            else
            {
                // GATE ENABLED
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = 0;
                i_buf++;
            }
        }
    }

    if (flags_.send_encoder)
    {
        // N. ENCODERS
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->encoder.size();
        i_buf++;

        for (i = 0; i < data->acquisition->encoder.size(); i++)
        {
            // ID. ENCODERS
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = i;
            i_buf++;

            // VALUE
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->encoder[i].value & 0xFFFF;;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = (data->acquisition->encoder[i].value >> 16) & 0xFFFF;
            i_buf++;

            // INDEX
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->encoder[i].index & 0xFFFF;;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = (data->acquisition->encoder[i].index >> 16) & 0xFFFF;
            i_buf++;
        }
    }

    if (data->flags.send_time_stamp)
    {
        //unsigned long kk = data->acquisition->time_stamp - last_time_stamp;
        //last_time_stamp = data->acquisition->time_stamp;
        // TIME STAMP
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->time_stamp & 0xFFFF;;
        i_buf++;

        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = (data->acquisition->time_stamp >> 16) & 0xFFFF;
        i_buf++;
    }

    if (data->flags.send_acq_counter)
    {
        // ACQ. COUNTER
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->acq_counter & 0xFFFF;;
        i_buf++;

        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = (data->acquisition->acq_counter >> 16) & 0xFFFF;
        i_buf++;
    }

    if (data->flags.send_trg_counter)
    {
        // TRG. COUNTER
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->trg_counter & 0xFFFF;;
        i_buf++;

        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = (data->acquisition->trg_counter >> 16) & 0xFFFF;
        i_buf++;
    }

    if (data->flags.send_trigger_error)
    {
        // TRIGGER ERROR
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->trigger_error;
        i_buf++;
    }

    if (data->flags.send_dma_memory)
    {
        // DMA MEMORY
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->dma_memory;
        i_buf++;
    }

    if (data->flags.send_user_tag)
    {
        // USER TAG
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->user_tag;
        i_buf++;
    }

    // FOOTER
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = SERVER_TRM_FOOTER;
    i_buf++;

    ptr_short = (short int*)&i_buf;
    buffer_snd_[1] = ptr_short[0];
    buffer_snd_[2] = ptr_short[1];

    return i_buf;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 TThread_Server::SendData_SERVER_SEND_ACQ_STRUCT(TBufferSendServer* data)
{
    int i, result = EUT_NONE;
    int64 file_size, i_buf = 0, n_bytes;
    short int* ptr_short;
    char* ptr_buffer = NULL;
    unsigned short data_ushort;
    uint16* ptr_uint16;

    if (data == NULL || data->acquisition == NULL) return EUT_NONE;
    i_buf = 0;

    memset(&buffer_snd_[0], 0, 65500);

    // HEADER
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = SERVER_TRM_HEADER;
    i_buf++;

    // N. DATA OF THE FRAME
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = 0;
    i_buf++;

    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = 0;
    i_buf++;

    // FRAME COUNTER
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = id_send_data_;
    i_buf++;

    // FRAME TYPE
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = data->type;
    i_buf++;

    data_ushort = 0;
    if (flags_.send_data) data_ushort = data_ushort | 1;
    if (flags_.send_hw_gate) data_ushort = data_ushort | 1 << 1;
    if (flags_.send_sw_gate) data_ushort = data_ushort | 1 << 2;
    if (flags_.send_encoder) data_ushort = data_ushort | 1 << 3;
    if (flags_.send_time_stamp) data_ushort = data_ushort | 1 << 4;
    if (flags_.send_acq_counter) data_ushort = data_ushort | 1 << 5;
    if (flags_.send_trg_counter) data_ushort = data_ushort | 1 << 6;
    if (flags_.send_trigger_error) data_ushort = data_ushort | 1 << 7;
    if (flags_.send_dma_memory) data_ushort = data_ushort | 1 << 8;
    if (flags_.send_user_tag) data_ushort = data_ushort | 1 << 9;

    // FLAGS
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = data_ushort;
    i_buf++;

    if (flags_.send_data)
    {
        // N. SAMPLES
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->n_samples;
        i_buf++;

        // DATA
        if (i_buf >= buffer_snd_.size() + data->acquisition->data.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            memcpy(&buffer_snd_[i_buf], &data->acquisition->data[0], data->acquisition->data.size() * 2);
        i_buf += data->acquisition->data.size();
    }

    if (flags_.send_hw_gate)
    {
        // N. HW GATES
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->hw_gate.size();
        i_buf++;

        for (i = 0; i < data->acquisition->hw_gate.size(); i++)
        {
            // ID. GATE
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = i;
            i_buf++;

            if (UT_GetHWGateEnable(i, data->acquisition->id_vch) == 1)
            {
                // GATE ENABLED
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = 1;
                i_buf++;

                // PEAK
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->hw_gate[i].peak;
                i_buf++;

                // PEAK POSITION
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->hw_gate[i].peak_pos;
                i_buf++;

                // ALARM
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->hw_gate[i].alarm;
                i_buf++;

                // GATE START
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->hw_gate[i].start;
                i_buf++;

                // GATE PEAK VALUE
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                ptr_uint16 = (uint16*)&data->acquisition->sw_gate[i].peak_value;
                buffer_snd_[i_buf] = ptr_uint16[0];
                i_buf++;
                buffer_snd_[i_buf] = ptr_uint16[1];
                i_buf++;

                // GATE PEAK TIME
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                ptr_uint16 = (uint16*)&data->acquisition->sw_gate[i].peak_time;
                buffer_snd_[i_buf] = ptr_uint16[0];
                i_buf++;
                buffer_snd_[i_buf] = ptr_uint16[1];
                i_buf++;

                // GATE PEAK DISTANCE
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                ptr_uint16 = (uint16*)&data->acquisition->sw_gate[i].peak_distance;
                buffer_snd_[i_buf] = ptr_uint16[0];
                i_buf++;
                buffer_snd_[i_buf] = ptr_uint16[1];
                i_buf++;
            }
            else
            {
                // GATE ENABLED
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = 0;
                i_buf++;
            }
        }
    }

    if (flags_.send_sw_gate)
    {
        // N. SW GATES
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->sw_gate.size();
        i_buf++;

        for (i = 0; i < data->acquisition->sw_gate.size(); i++)
        {
            // ID. GATE
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = i;
            i_buf++;

            if (UT_GetSWGateEnable(i, data->acquisition->id_vch) == 1)
            {
                // GATE ENABLED
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = 1;
                i_buf++;

                // PEAK
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->sw_gate[i].peak;
                i_buf++;

                // PEAK POSITION
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->sw_gate[i].peak_pos;
                i_buf++;

                // ALARM
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->sw_gate[i].alarm;
                i_buf++;

                // GATE START
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = data->acquisition->sw_gate[i].start;
                i_buf++;

                // GATE PEAK VALUE
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                ptr_uint16 = (uint16*)&data->acquisition->sw_gate[i].peak_value;
                buffer_snd_[i_buf] = ptr_uint16[0];
                i_buf++;
                buffer_snd_[i_buf] = ptr_uint16[1];
                i_buf++;

                // GATE PEAK TIME
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                ptr_uint16 = (uint16*)&data->acquisition->sw_gate[i].peak_time;
                buffer_snd_[i_buf] = ptr_uint16[0];
                i_buf++;
                buffer_snd_[i_buf] = ptr_uint16[1];
                i_buf++;

                // GATE PEAK DISTANCE
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                ptr_uint16 = (uint16*)&data->acquisition->sw_gate[i].peak_distance;
                buffer_snd_[i_buf] = ptr_uint16[0];
                i_buf++;
                buffer_snd_[i_buf] = ptr_uint16[1];
                i_buf++;
            }
            else
            {
                // GATE ENABLED
                if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                buffer_snd_[i_buf] = 0;
                i_buf++;
            }
        }
    }

    if (flags_.send_encoder)
    {
        // N. ENCODERS
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->encoder.size();
        i_buf++;

        for (i = 0; i < data->acquisition->encoder.size(); i++)
        {
            // ID. ENCODERS
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = i;
            i_buf++;

            // VALUE
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->encoder[i].value & 0xFFFF;;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = (data->acquisition->encoder[i].value >> 16) & 0xFFFF;
            i_buf++;

            // INDEX
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->encoder[i].index & 0xFFFF;;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = (data->acquisition->encoder[i].index >> 16) & 0xFFFF;
            i_buf++;
        }
    }

    if (data->flags.send_time_stamp)
    {
        //unsigned long kk = data->acquisition->time_stamp - last_time_stamp;
        //last_time_stamp = data->acquisition->time_stamp;
        // TIME STAMP
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->time_stamp & 0xFFFF;;
        i_buf++;

        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = (data->acquisition->time_stamp >> 16) & 0xFFFF;
        i_buf++;
    }

    if (data->flags.send_acq_counter)
    {
        // ACQ. COUNTER
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->acq_counter & 0xFFFF;;
        i_buf++;

        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = (data->acquisition->acq_counter >> 16) & 0xFFFF;
        i_buf++;
    }

    if (data->flags.send_trg_counter)
    {
        // TRG. COUNTER
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->trg_counter & 0xFFFF;;
        i_buf++;

        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = (data->acquisition->trg_counter >> 16) & 0xFFFF;
        i_buf++;
    }

    if (data->flags.send_trigger_error)
    {
        // TRIGGER ERROR
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->trigger_error;
        i_buf++;
    }

    if (data->flags.send_dma_memory)
    {
        // DMA MEMORY
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->dma_memory;
        i_buf++;
    }

    if (data->flags.send_user_tag)
    {
        // USER TAG
        if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
        buffer_snd_[i_buf] = data->acquisition->user_tag;
        i_buf++;
    }

    // FOOTER
    if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
        buffer_snd_[i_buf] = SERVER_TRM_FOOTER;
    i_buf++;

    ptr_short = (short int*)&i_buf;
    buffer_snd_[1] = ptr_short[0];
    buffer_snd_[2] = ptr_short[1];

    return i_buf;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Server::SendData(TBufferSendServer* data)
{
   int i, result = EUT_NONE;
   int64 file_size, i_buf = 0, n_bytes;
   TFileStream^ fs;
   struct timeval socket_timeout;
   CTimeout *timeout = NULL;
   short int* ptr_short;
   char* ptr_buffer = NULL;

   if (data == NULL) return EUT_NONE;

   socket_timeout.tv_sec = 3;
   socket_timeout.tv_usec = 0;

   if (client_socket_ != INVALID_SOCKET && data != NULL && buffer_snd_.size() > 0)
   {
      switch (data->type)
      {
      case SERVER_SEND_FRAME:
         if (buffer_snd_.size() < data->frame.size() + 5) buffer_snd_.resize(data->frame.size() + 10);

         i_buf = 0;
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = SERVER_TRM_HEADER;
         i_buf++;

         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = 0;
         i_buf++;

         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = 0;
         i_buf++;

         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = id_send_data_;
         i_buf++;

         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = data->type;
         i_buf++;

         if (i_buf >= buffer_snd_.size() + data->frame.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         memcpy(&buffer_snd_[i_buf], &data->frame[0], data->frame.size() * 2);
         i_buf += data->frame.size();

         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = SERVER_TRM_FOOTER;
         i_buf++;

         ptr_short = (short int*)&i_buf;
         buffer_snd_[1] = ptr_short[0];
         buffer_snd_[2] = ptr_short[1];

         i_buf *= 2;

         if ((result = ws_send((char*)&buffer_snd_[0], i_buf, client_socket_)) < 0)
         {
            ws_closesocket(client_socket_);
            client_socket_ = INVALID_SOCKET;
            status_ = ST_ThreadServer_Listen;
         }
         else  n_send_data_ += result;
         if (result > 0)
         {
            id_send_data_++;
            id_send_data_frame_++;
            if (gb_st_server_send_data != NULL) gb_st_server_send_data->AddData(result);
            LOG_Write((char*)&buffer_snd_[0], i_buf);
         }
         break;
      case SERVER_SEND_FILE:
         if ((fs = OpenFileStream(data->name, FS_OpenRead)) != nullptr)
         {
            AnsiString str = FS_GetPathFileName(data->name);
            file_size = FS_Size(fs);              
            if (buffer_snd_.size() < file_size + 12) buffer_snd_.resize(file_size + 100);

            i_buf = 0;
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = SERVER_TRM_HEADER;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = 0;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = 0;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = id_send_data_;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = data->type;
            i_buf++;

            // Name File Length
            n_bytes = str.length();
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            if (n_bytes % 2 != 0) buffer_snd_[i_buf] = n_bytes + 1;
            buffer_snd_[i_buf] = n_bytes;
            i_buf++;

            // Name File
            if (n_bytes > 0)
            {
               if (i_buf + n_bytes / 2 >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
                  memcpy(&buffer_snd_[i_buf], &str[0], n_bytes);
               if (n_bytes % 2 != 0)
               {
                  *((char*)&buffer_snd_[i_buf] + n_bytes) = 0;
                  n_bytes++;
               }
               i_buf += (n_bytes / 2);
            }

            // File
            n_bytes = FS_Read(fs, (char*)&buffer_snd_[i_buf], file_size);

            i_buf += n_bytes / 2;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = SERVER_TRM_FOOTER;
            i_buf++;

            ptr_short = (short int*)&i_buf;
            buffer_snd_[1] = ptr_short[0];
            buffer_snd_[2] = ptr_short[1];

            i_buf *= 2;
            if (i_buf < 1000) sprintf(gb_msg_progress_server, "Sending File Data...(%d Bytes)", (int)i_buf);
            else if (i_buf < 1000000) sprintf(gb_msg_progress_server, "Sending File Data...(%.2f KB)", (float)i_buf / 1000.);
            else sprintf(gb_msg_progress_server, "Sending File Data...(%.2f MB)", (float)i_buf / 1000000.);
            WRSendLog(gb_msg_progress_server);

            timeout = new CTimeout(10000, MILISECONDS);
            timeout->Start();
            result = 0;
            while (result <= 0 && !timeout->Timeout())
            {
               //result = ws_select_wr(&socket_timeout, client_socket_);
               if ((result = ws_send((char*)&buffer_snd_[0], i_buf, client_socket_)) < 0)
               {
                  ws_closesocket(client_socket_);
                  client_socket_ = INVALID_SOCKET;
                  status_ = ST_ThreadServer_Listen;
               }
               else n_send_data_ += result;
            }
            if (result > 0)
            {
               id_send_data_++;
               id_send_data_file_++;
               if (gb_st_server_send_data != NULL) gb_st_server_send_data->AddData(result);
               LOG_Write((char*)&buffer_snd_[0], i_buf);
            }

         }
         break;
      case SERVER_SEND_ACQ_STRUCT_v1:
         if (data->acquisition == NULL) return EUT_NONE;
         i_buf = 0;

         memset(&buffer_snd_[0], 0, 65500);

         // HEADER
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = SERVER_TRM_HEADER;
         i_buf++;
         
         // N. DATA OF THE FRAME
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = 0;
         i_buf++;

         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = 0;
         i_buf++;

         // FRAME COUNTER
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = id_send_data_;
         i_buf++;

         // FRAME TYPE
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = data->type;
         i_buf++;

         if (flags_.send_data)
         {
            // N. SAMPLES
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->n_samples;
            i_buf++;

            // DATA
            if (i_buf >= buffer_snd_.size() + data->acquisition->data.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
               memcpy(&buffer_snd_[i_buf], &data->acquisition->data[0], data->acquisition->data.size() * 2);
            i_buf += data->acquisition->data.size();
         }

         if (flags_.send_hw_gate)
         {
            // N. HW GATES
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->hw_gate.size();
            i_buf++;

            for (i = 0; i < data->acquisition->hw_gate.size(); i++)
            {
               // ID. GATE
               if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
               buffer_snd_[i_buf] = i;
               i_buf++;

               if (UT_GetHWGateEnable(i, data->acquisition->id_vch) == 1)
               {
                  // GATE ENABLED
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = 1;
                  i_buf++;

                  // PEAK
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = data->acquisition->hw_gate[i].peak;
                  i_buf++;

                  // PEAK POSITION
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = data->acquisition->hw_gate[i].peak_pos;
                  i_buf++;

                  // ALARM
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = data->acquisition->hw_gate[i].alarm;
                  i_buf++;

                  // GATE START
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = data->acquisition->hw_gate[i].start;
                  i_buf++;
               }
               else
               {
                  // GATE ENABLED
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = 0;
                  i_buf++;
               }
            }
         }

         if (flags_.send_sw_gate)
         {
            // N. SW GATES
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->sw_gate.size();
            i_buf++;

            for (i = 0; i < data->acquisition->sw_gate.size(); i++)
            {
               // ID. GATE
               if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
               buffer_snd_[i_buf] = i;
               i_buf++;

               if (UT_GetSWGateEnable(i, data->acquisition->id_vch) == 1)
               {
                  // GATE ENABLED
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = 1;
                  i_buf++;

                  // PEAK
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = data->acquisition->sw_gate[i].peak;
                  i_buf++;

                  // PEAK POSITION
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = data->acquisition->sw_gate[i].peak_pos;
                  i_buf++;

                  // ALARM
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = data->acquisition->sw_gate[i].alarm;
                  i_buf++;

                  // GATE START
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = data->acquisition->sw_gate[i].start;
                  i_buf++;
               }
               else
               {
                  // GATE ENABLED
                  if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                  buffer_snd_[i_buf] = 0;
                  i_buf++;
               }
            }
         }

         if (flags_.send_encoder)
         {
            // N. ENCODERS
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->encoder.size();
            i_buf++;

            for (i = 0; i < data->acquisition->encoder.size(); i++)
            {
               // ID. ENCODERS
               if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
               buffer_snd_[i_buf] = i;
               i_buf++;

               // VALUE
               if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
               buffer_snd_[i_buf] = data->acquisition->encoder[i].value & 0xFFFF;;
               i_buf++;

               if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
               buffer_snd_[i_buf] = (data->acquisition->encoder[i].value >> 16) & 0xFFFF;
               i_buf++;

               // INDEX
               if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
               buffer_snd_[i_buf] = data->acquisition->encoder[i].index & 0xFFFF;;
               i_buf++;

               if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
               buffer_snd_[i_buf] = (data->acquisition->encoder[i].index >> 16) & 0xFFFF;
               i_buf++;
            }
         }

         if (data->flags.send_time_stamp)
         {
             //unsigned long kk = data->acquisition->time_stamp - last_time_stamp;
             //last_time_stamp = data->acquisition->time_stamp;
            // TIME STAMP
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->time_stamp & 0xFFFF;;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = (data->acquisition->time_stamp >> 16) & 0xFFFF;
            i_buf++;
         }

         if (data->flags.send_acq_counter)
         {
            // ACQ. COUNTER
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->acq_counter & 0xFFFF;;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = (data->acquisition->acq_counter >> 16) & 0xFFFF;
            i_buf++;
         }

         if (data->flags.send_trg_counter)
         {
            // TRG. COUNTER
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->trg_counter & 0xFFFF;;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = (data->acquisition->trg_counter >> 16) & 0xFFFF;
            i_buf++;
         }

         if (data->flags.send_trigger_error)
         {
            // TRIGGER ERROR
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->trigger_error;
            i_buf++;
         }

         if (data->flags.send_dma_memory)
         {
            // DMA MEMORY
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->acquisition->dma_memory;
            i_buf++;
         }

         if (data->flags.send_user_tag)
         {
             // USER TAG
             if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
             buffer_snd_[i_buf] = data->acquisition->user_tag;
             i_buf++;
         }

         // FOOTER
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = SERVER_TRM_FOOTER;
         i_buf++;

         ptr_short = (short int*)&i_buf;
         buffer_snd_[1] = ptr_short[0];
         buffer_snd_[2] = ptr_short[1];

         i_buf *= 2;

         result = 0;
         if ((result = ws_send((char*)&buffer_snd_[0], i_buf, client_socket_)) < 0)
         {
            ws_closesocket(client_socket_);
            client_socket_ = INVALID_SOCKET;
            status_ = ST_ThreadServer_Listen;
         }
         else n_send_data_ += result;
         if (result > 0)
         {
            id_send_data_++;
            id_send_data_struct_++;
            if (gb_st_server_send_data != NULL) gb_st_server_send_data->AddData(result);
            LOG_Write((char*)&buffer_snd_[0], i_buf);
         }
         break;
      case SERVER_SEND_ACQ_STRUCT_v2:

          if ((i_buf = SendData_SERVER_SEND_ACQ_STRUCT_v2(data)) < 0) return RLOG((int)i_buf);
          if (i_buf > 0)
          {
              i_buf *= 2;
              result = 0;
              if ((result = ws_send((char*)&buffer_snd_[0], i_buf, client_socket_)) < 0)
              {
                  ws_closesocket(client_socket_);
                  client_socket_ = INVALID_SOCKET;
                  status_ = ST_ThreadServer_Listen;
              }
              else n_send_data_ += result;
              if (result > 0)
              {
                  id_send_data_++;
                  id_send_data_struct_++;
                  if (gb_st_server_send_data != NULL) gb_st_server_send_data->AddData(result);
                  LOG_Write((char*)&buffer_snd_[0], i_buf);
              }
          }
          break;

      case SERVER_SEND_ACQ_STRUCT:

          if ((i_buf = SendData_SERVER_SEND_ACQ_STRUCT(data)) < 0) return RLOG((int)i_buf);
          if (i_buf > 0)
          {
              i_buf *= 2;
              result = 0;
              if ((result = ws_send((char*)&buffer_snd_[0], i_buf, client_socket_)) < 0)
              {
                  ws_closesocket(client_socket_);
                  client_socket_ = INVALID_SOCKET;
                  status_ = ST_ThreadServer_Listen;
              }
              else n_send_data_ += result;
              if (result > 0)
              {
                  id_send_data_++;
                  id_send_data_struct_++;
                  if (gb_st_server_send_data != NULL) gb_st_server_send_data->AddData(result);
                  LOG_Write((char*)&buffer_snd_[0], i_buf);
              }
          }
          break;

      case SERVER_SEND_IMAGE:
         if (data->image.size() > 0)
         {
            if (buffer_snd_.size() < data->image.size() + 9 + strlen(data->name) + 2) buffer_snd_.resize(data->image.size() + 20);

            // HEADER
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
               buffer_snd_[i_buf] = SERVER_TRM_HEADER;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
               buffer_snd_[i_buf] = 0;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
               buffer_snd_[i_buf] = 0;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
               buffer_snd_[i_buf] = id_send_data_;
            i_buf++;

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
               buffer_snd_[i_buf] = data->type;
            i_buf++;

            // N. LINES
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->image_n_ascan;
            i_buf++;

            // N. SAMPLES
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->image_n_samples;
            i_buf++;

            // ID TRIGGER LINE
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
            buffer_snd_[i_buf] = data->image_id_trigger;
            i_buf++;

            // Acquisition Name Length
            n_bytes = strlen(data->name);
            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            if (n_bytes % 2 != 0) buffer_snd_[i_buf] = n_bytes + 1;
            buffer_snd_[i_buf] = n_bytes;
            i_buf++;

            // Acquisition Name 
            if (n_bytes > 0)
            {
                if (i_buf + n_bytes / 2 >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
                    memcpy(&buffer_snd_[i_buf], &data->name[0], n_bytes);
                if (n_bytes % 2 != 0)
                {
                    *((char*)&buffer_snd_[i_buf] + n_bytes) = 0;
                    n_bytes++;
                }
                i_buf += (n_bytes / 2);
            }
            //if (n_bytes > 0)
            //{
            //    if (i_buf + n_bytes / 2 >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            //    memcpy(&buffer_snd_[i_buf], &data->name[0], n_bytes);
            //    //*((char*)&buffer_snd_[i_buf] + n_bytes + 1) = 0;
            //    //if (n_bytes % 2 == 0)
            //    //{
            //    //    n_bytes++;
            //    //    *((char*)&buffer_snd_[i_buf] + n_bytes + 1) = 0;
            //    //    i_buf + n_bytes / 2;
            //    //}
            //    //else i_buf + n_bytes / 2;
            //}

            // IMAGE
            if (i_buf >= buffer_snd_.size() + data->image.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
               memcpy(&buffer_snd_[i_buf], &data->image[0], data->image.size() * 2);
            i_buf += data->image.size();

            if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
               buffer_snd_[i_buf] = SERVER_TRM_FOOTER;
            i_buf++;

            ptr_short = (short int*)&i_buf;
            buffer_snd_[1] = ptr_short[0];
            buffer_snd_[2] = ptr_short[1];

            i_buf *= 2;

            result = 0;
            if ((result = ws_send((char*)&buffer_snd_[0], i_buf, client_socket_)) < 0)
            {
               ws_closesocket(client_socket_);
               client_socket_ = INVALID_SOCKET;
               status_ = ST_ThreadServer_Listen;
            }
            else n_send_data_ += result;
            if (result > 0)
            {
               id_send_data_++;
               id_send_data_struct_++;
               if (gb_st_server_send_data != NULL) gb_st_server_send_data->AddData(result);
               LOG_Write((char*)&buffer_snd_[0], i_buf);
            }
         }
         break;
      case SERVER_SEND_CONFIG:
         if (buffer_snd_.size() < data->config->buffer_snd.size() + 8) buffer_snd_.resize(data->config->buffer_snd.size() + 20);

         // HEADER
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = SERVER_TRM_HEADER;
         i_buf++;

         // N. DATA OF THE FRAME
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = 0;
         i_buf++;

         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = 0;
         i_buf++;

         // FRAME COUNTER
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = id_send_data_;
         i_buf++;

         // FRAME TYPE
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = data->type;
         i_buf++;

         // CONFIG FRAME
         if (i_buf >= buffer_snd_.size() + data->image.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            memcpy((char *)&buffer_snd_[i_buf], &data->config->buffer_snd[0], data->config->buffer_snd.size());
         i_buf += (data->config->buffer_snd.size() / 2);

         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = SERVER_TRM_FOOTER;
         i_buf++;

         ptr_short = (short int*)&i_buf;
         buffer_snd_[1] = ptr_short[0];
         buffer_snd_[2] = ptr_short[1];

         i_buf *= 2;

         result = 0;
         if ((result = ws_send((char*)&buffer_snd_[0], i_buf, client_socket_)) < 0)
         {
            ws_closesocket(client_socket_);
            client_socket_ = INVALID_SOCKET;
            status_ = ST_ThreadServer_Listen;
         }
         else n_send_data_ += result;
         if (result > 0)
         {
            id_send_data_++;
            id_send_data_struct_++;
            if (gb_st_server_send_data != NULL) gb_st_server_send_data->AddData(result);
            LOG_Write((char*)&buffer_snd_[0], i_buf);
         }
         break;
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long TThread_Server::SendBufferDataNumber(void)
{
   unsigned long result = 0;

   if (send_buffer_ != NULL) result = send_buffer_->BufferDataNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long TThread_Server::ReceiveBufferDataNumber(void)
{
   unsigned long result = 0;

   if (receive_buffer_ != NULL) result = receive_buffer_->BufferDataNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long TThread_Server::SentData(unsigned long* n_data_frames, unsigned long* n_data_struct, unsigned long* n_data_files)
{
   if (n_data_frames != NULL) *n_data_frames = id_send_data_frame_;
   if (n_data_struct != NULL) *n_data_struct = id_send_data_struct_;
   if (n_data_files != NULL) *n_data_files = id_send_data_file_;
   return (unsigned long)id_send_data_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long TThread_Server::ReceivedData(void)
{
   return (unsigned long)id_receive_data_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
PROCESS_INFORMATION TThread_Server::LaunchProcess(std::string app, std::string arg)
{
   bool result;
   // Prepare handles.
   STARTUPINFOW si;
   PROCESS_INFORMATION pi; // The function returns this
   wchar_t* arg_concat = NULL;

   ZeroMemory(&si, sizeof(si));
   si.cb = sizeof(si);
   ZeroMemory(&pi, sizeof(pi));

   //Prepare CreateProcess args
   std::wstring app_w(app.length(), L' '); // Make room for characters
   std::copy(app.begin(), app.end(), app_w.begin()); // Copy string to wstring.

   if (arg != "")
   {
      std::wstring arg_w(arg.length(), L' '); // Make room for characters
      std::copy(arg.begin(), arg.end(), arg_w.begin()); // Copy string to wstring.
      std::wstring input = app_w + L" " + arg_w;
      arg_concat = const_cast<wchar_t*>(input.c_str());
   }

   const wchar_t* app_const = app_w.c_str();

   // Start the child process.
   if (!CreateProcessW(
      app_const,      // app path
      arg_concat,     // Command line (needs to include app path as first argument. args seperated by whitepace)
      NULL,           // Process handle not inheritable
      NULL,           // Thread handle not inheritable
      FALSE,          // Set handle inheritance to FALSE
      0,              // No creation flags
      NULL,           // Use parent's environment block
      NULL,           // Use parent's starting directory
      &si,            // Pointer to STARTUPINFO structure
      &pi)           // Pointer to PROCESS_INFORMATION structure
      )
   {
      result = false;
   }
   else
      result = true;

   // Return process handle
   return pi;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool TThread_Server::IsProcessActive(PROCESS_INFORMATION pi)
{
   DWORD lpExitCode = 0;

   // Check if handle is closed
   if (pi.hProcess == NULL) return false;

   // If handle open, check if process is active
   if (GetExitCodeProcess(pi.hProcess, &lpExitCode) == 0) return false;
   else
   {
      if (lpExitCode == STILL_ACTIVE) return true;
      else return false;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool TThread_Server::StopProcess(PROCESS_INFORMATION& pi)
{
   // Check if handle is invalid or has allready been closed
   if (pi.hProcess == NULL) return false;

   // Terminate Process
   if (!TerminateProcess(pi.hProcess, 1)) return false;

   // Wait until child process exits.
   if (WaitForSingleObject(pi.hProcess, INFINITE) == WAIT_FAILED) return false;

   // Close process and thread handles.
   if (!CloseHandle(pi.hProcess)) return false;
   else pi.hProcess = NULL;

   if (!CloseHandle(pi.hThread)) return false;
   else pi.hProcess = NULL;
   return true;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::LOG_Open(void)
{
    char str_char[255];
    time_t t;

    if (log_send_handle_ != NULL) fclose(log_send_handle_);
    log_send_handle_ = NULL;
    if (!log_send_enabled_) return;

    GetCurrentDirectory(255, str_char);
    gb_log_file_path = AnsiString(str_char) + "\\";

    if (log_send_file_ == "")
    {
        if (gb_log_file_path == "") log_send_file_ = "\\" + AnsiString(LOG_SEND_FILE_NAME);
        else log_send_file_ = gb_log_file_path + AnsiString(LOG_SEND_FILE_NAME);
    }
    if (log_send_file_ != "")
    {
        if ((log_send_handle_ = fopen(log_send_file_.c_str(), "wt")) != NULL)
        {
            t = time(NULL);
            strftime(str_char, 255, "%d/%m/%Y %H:%M:%S", localtime(&t));
            fprintf(log_send_handle_, "OPEN SERVER LOG FILE - %s", str_char);
            fprintf(log_send_handle_, "\n-----------------------------------------------------------------\n");
            fflush(log_send_handle_);
        }
    }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::LOG_Close(void)
{
    time_t t;
    char str_char[255];

    if (log_send_handle_ != NULL)
    {
        if (log_send_enabled_)
        {
            t = time(NULL);
            strftime(str_char, 255, "%d/%m/%Y %H:%M:%S", localtime(&t));
            fprintf(log_send_handle_, "\r\n-----------------------------------------------------------------");
            fprintf(log_send_handle_, "\nCLOSE SERVER LOG FILE - %s", str_char);
        }
        fclose(log_send_handle_);
        log_send_handle_ = NULL;
    }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::LOG_Write(char* data, int n_data)
{
    time_t t;
    int i;
    char str[255];

    if (!log_send_enabled_) return;
    log_send_writing_ = true;
    if (log_send_handle_ == NULL) LOG_Open();
    if (log_send_handle_ != NULL)
    {
        time(&t);
        strftime(str, 255, "%H:%M:%S", localtime(&t));
        fprintf(log_send_handle_, "\r[%s] ", str);
        for (i = 0; i < n_data; i++)
            fprintf(log_send_handle_, " %02X", (unsigned char)data[i]);
    }
    log_send_writing_ = false;
    if (log_send_signal_disabled_) LOG_Enabled(false);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::LOG_Enabled(bool data)
{
    if (log_send_enabled_ == data) return;
    if (log_send_writing_) log_send_signal_disabled_ = true;
    else
    {
        if (!data) LOG_Terminate();
        log_send_enabled_ = data;
    }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Server::LOG_Terminate(void)
{
    if (status_ == ST_ThreadServer_Connected) log_terminate_ = true;
    else LOG_Close();
}



