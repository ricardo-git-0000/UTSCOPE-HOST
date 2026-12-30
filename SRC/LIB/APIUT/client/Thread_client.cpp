// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"
#include "Thread_client.h"
#include "tad.h"
#include "ut_reg.h"
#include "ut_error_code.h"
#include "log.h"
//#include "tcp_comm.h"
//#include "tcp_error_code.h"
#include "eth_error_code.h"
#include "c_buffer_send_client.h"
#include "c_buffer_receive_client.h"
#include "winsock_api.h"
#include "ut_statistics.h"
#include "fileformat.h"
#include "winsock_api.h"
#include "eth.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

TThread_Client * gb_process_client = NULL;
char gb_msg_progress_client[255] = "";

// _____________________________________________________________________________
// ------ Visual Studio Inferface - TThread_Client class Methods
// _____________________________________________________________________________
// =============================================================================
#if defined(_MSC_VER)
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
DWORD WINAPI TThread_Client_Execute(LPVOID lpParam)
{
DWORD result = 0;

   if (gb_process_client != NULL)
   {
      gb_process_client->ThreadFunction();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
HANDLE TThread_Client_CreateThread (bool CreateSuspended, LPDWORD thread_id)
{
HANDLE result = NULL;
DWORD dwCreationFlags = 0;

   //if (gb_process_client == NULL) return ELOG(charEUT_IdThreadNULL, EUT_IdThreadNULL);

   if (CreateSuspended) dwCreationFlags = CREATE_SUSPENDED;
//SECURITY_ATTRIBUTES security_attributes;
//
//   security_attributes.bInheritHandle = TRUE;
//   security_attributes.nLength = sizeof(security_attributes);
   if ((result = CreateThread (   
            NULL,                      // default security attributes
            0,                         // use default stack size
            TThread_Client_Execute,   // thread function name
            NULL,                      // argument to thread function
            dwCreationFlags,           // use default creation flags
            thread_id)) == NULL)     // returns the thread identifier
   {
      //Microsoft::VisualStudio::ErrorHandler(TEXT("CreateThread"));
      ELOG(charEUT_IdThreadNULL, EUT_IdThreadNULL);
   }
   return result;
}

#endif

// _____________________________________________________________________________
// ------ TThread_Client class Methods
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
TThread_Client::TThread_Client (bool CreateSuspended, AnsiString ip_address, int tcp_port)
{
   client_socket_ = INVALID_SOCKET;
   tcp_port > 1 ? tcp_port_ = tcp_port : tcp_port_ = CLIENT_PORT_DEFAULT;
   ip_address_ = ip_address;
   backlog_ = 1;
   locked_ = false;
   status_ = ST_ThreadClient_Stopped;
   plock_send_log_ = new CCriticalSection("Thread Client Send Log (lock)");
   plock_receive_log_ = new CCriticalSection("Thread Client Receive Log (lock)");
   if ((send_buffer_ = new CBufferSendClient()) == NULL) error_ = -1;
   if ((receive_buffer_ = new CBufferReceiveClient()) == NULL) error_ = -1;

   this->Terminated = false;
   this->error_ = EUT_NONE;
   this->wait_timeout_ = 3000;
   this->Priority = tpNormal;
   this->thread_handle_ = TThread_Client_CreateThread (CreateSuspended, &this->thread_id_);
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
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TThread_Client::~TThread_Client(void)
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
void TThread_Client::ThreadFunction(void)
{
   int result, bytes_recv = 0;
   char str[255];
   AnsiString ansi_str;
   TBufferSendClient* send_data = NULL;

   error_ = 0;
   end_ = false;
   timeout_.tv_sec = 0;
   timeout_.tv_usec = 100000;
   status_ = ST_ThreadClient_Starting;

   sprintf(gb_msg_progress_client, "Connecting Server %s::%d...", &ip_address_[0], tcp_port_);
   if ((result = tcp_connect(&ip_address_[0], tcp_port_, 3, &client_socket_, NULL)) == 0)
   //if ((client_socket_ = tcp_connect(&ip_address_[0], tcp_port_)) != INVALID_SOCKET)
   {
      if (rd_send_log_timeout_ != NULL) rd_send_log_timeout_->Start();
      if (rd_receive_log_timeout_ != NULL) rd_receive_log_timeout_->Start();
      sprintf(gb_msg_progress_client, "Connecting Server %s::%d... OK", &ip_address_[0], tcp_port_);
      WRSendLog(gb_msg_progress_client);
      WRReceiveLog(gb_msg_progress_client);
      buffer_rcv_.resize(CLIENT_RECV_SIZE_BUFFER);

      if (gb_st_client_send_data != NULL) gb_st_client_send_data->Reset();
      if (gb_st_client_recv_data != NULL) gb_st_client_recv_data->Reset();

      n_recv_data_ = 0;
      n_send_data_ = 0;

      status_ = ST_ThreadClient_Connected;
      while (!Terminated && error_ >= 0)
      {
         if (!locked_)
         {
            switch (status_)
            {
            case ST_ThreadClient_Connected:

               if ((result = ws_select_rd(&timeout_, client_socket_)) > 0)
               {
                  if ((bytes_recv = ws_recv((char*)&buffer_rcv_[0], buffer_rcv_.size(), client_socket_)) > 0)
                  {
                     n_recv_data_ += bytes_recv;
                     id_receive_data_++;
                     if (gb_st_client_recv_data != NULL) gb_st_client_recv_data->AddData(bytes_recv);

                     //sprintf(gb_msg_progress_client, "Received Data (%d Bytes)", bytes_recv);
                     //WRLog(gb_msg_progress_client);
                  }
               }

               //if ((result = ws_select_wr(&timeout_, client_socket_)) > 0)
               //{
               //   if ((send_data = send_buffer_->GetBufferSendData()) != NULL)
               //      SendData(send_data);
               //}
               break;
            default:
               break;
            }
         }
      }
      ws_closesocket(client_socket_);
   }
   else
   {
      sprintf(gb_msg_progress_client, "Connecting Client %s::%d... ERROR", &ip_address_[0], tcp_port_);
      WRSendLog(gb_msg_progress_client, ST_ThreadClient_LogError);
      WRReceiveLog(gb_msg_progress_client, ST_ThreadClient_LogError);
      ws_closesocket(client_socket_);
      error_ = ELOG(charEETH_CONNECT, EETH_CONNECT);
   }
   status_ = ST_ThreadClient_Stopped;
   if (gb_st_client_send_data != NULL) gb_st_client_send_data->End();
   if (gb_st_client_recv_data != NULL) gb_st_client_recv_data->End();
   end_ = true;
}
//void TThread_Client::ThreadFunction(void)
//{
//   int result, data_int, buffer_size;
//char str[255];
//AnsiString ansi_str;
//TBufferSendClient* send_data = NULL;
//TBufferReceiveClient* receive_data = NULL;
//
//   error_ = 0;
//   end_ = false;
//   timeout_.tv_sec = 3;
//   timeout_.tv_usec = 0;
//   status_ = ST_ThreadClient_Starting;
//
//   rd_send_log_timeout_->Start();
//   rd_receive_log_timeout_->Start();
//
//   sprintf(gb_msg_progress_client, "Openning Client Port %d...", server_port_);
//   if ((server_socket_ = tcpcom_server(server_port_)) != INVALID_SOCKET)
//   {
//      n_recv_data_ = 0;
//      n_send_data_ = 0;
//      sprintf(gb_msg_progress_client, "Openning Client Port %d... OK", server_port_);
//      WRSendLog(gb_msg_progress_client);
//      WRReceiveLog(gb_msg_progress_client);
//      status_ = ST_ThreadClient_Listen;
//      sprintf(gb_msg_progress_client, "Listen Client Socket...");
//
//      while (!Terminated && error_ >= 0)
//      {
//         if (!locked_)
//         {
//            switch (status_)
//            {
//               case ST_ThreadClient_Listen:
//                  client_socket_ = INVALID_SOCKET;
//                  //Listen to incoming connections
//                  if (listen(server_socket_, backlog_) == 0)
//                  {
//                     sprintf(gb_msg_progress_client, "Listening Client Socket... OK");
//                     WRSendLog(gb_msg_progress_client);
//                     WRReceiveLog(gb_msg_progress_client);
//                     status_ = ST_ThreadClient_Listening;
//                     sprintf(gb_msg_progress_client, "Waiting Client Connection...");
//                     WRSendLog(gb_msg_progress_client);
//                     WRReceiveLog(gb_msg_progress_client);
//                  }
//                  else
//                  {
//                     sprintf(gb_msg_progress_client, "Listening Client Socket... ERROR");
//                     WRSendLog(gb_msg_progress_client, ST_ThreadClient_LogError);
//                     WRReceiveLog(gb_msg_progress_client, ST_ThreadClient_LogError);
//                  }
//                  break;
//               case ST_ThreadClient_Listening:
//                  if ((result = ws_accept(server_socket_, &client_socket_, (struct sockaddr*)&client_addr_)) != WSAEWOULDBLOCK)
//                  {
//                     if (client_socket_ != INVALID_SOCKET)
//                     {
//                        sprintf(gb_msg_progress_client, "Client Connection Accepted %d,%d.%d.%d", client_addr_.sin_addr.S_un.S_un_b.s_b1,
//                           client_addr_.sin_addr.S_un.S_un_b.s_b2,
//                           client_addr_.sin_addr.S_un.S_un_b.s_b3,
//                           client_addr_.sin_addr.S_un.S_un_b.s_b4);
//                        WRSendLog(gb_msg_progress_client);
//                        WRReceiveLog(gb_msg_progress_client);
//                        //Reply to client
//                        ansi_str = "Hello Client , I have received your connection. But I have to go now, bye\n";
//                        send(client_socket_, ansi_str.c_str(), ansi_str.length(), 0);
//
//                        data_int = sizeof(buffer_size);
//                        if ((result = ws_getsockopt(SOL_SOCKET, SO_SNDBUF, (char*)&buffer_size, &data_int, client_socket_)) < 0)
//                        { 
//                           buffer_snd_.clear(); 
//                           RLOG(result); 
//                        }
//                        else if (buffer_size > 0) buffer_snd_.resize(buffer_size);
//
//                        else buffer_snd_.clear();
//                        
//                        if ((result = ws_getsockopt(SOL_SOCKET, SO_RCVBUF, (char*)&buffer_size, &data_int, client_socket_)) < 0)
//                        {
//                           buffer_rcv_.clear();
//                           RLOG(result);
//                        }
//                        else if (buffer_size > 0) buffer_rcv_.resize(buffer_size);
//                        else buffer_rcv_.clear();
//
//                        n_recv_data_ = 0;
//                        n_send_data_ = 0;
//
//                        if (gb_st_server_send_data != NULL) gb_st_server_send_data->Reset();
//                        if (gb_st_server_recv_data != NULL) gb_st_server_recv_data->Reset();
//                        id_send_data_ = 0;
//                        id_send_data_struct_ = 0;
//                        id_send_data_file_ = 0;
//                        id_send_data_frame_ = 0;
//                        id_receive_data_ = 0;
//                        if (rd_send_log_timeout_ != NULL) rd_send_log_timeout_->Start();
//                        if (rd_receive_log_timeout_ != NULL) rd_receive_log_timeout_->Start();
//
//                        status_ = ST_ThreadClient_Connected;
//                     }
//                  }
//                  //else
//                  //{
//                  //   sprintf(gb_msg_progress_client, "Accepting Client Connection... ERROR");
//                  //   WRSendLog(gb_msg_progress_client, ST_ThreadClient_LogError);
//                  //}
//                  break;
//               case ST_ThreadClient_Connected:
//                  // Determine the completion of the connection request
//                  if ((result = ws_select_wr(&timeout_, client_socket_)) > 0)
//                  {
//                     if ((send_data = send_buffer_->GetBufferData()) != NULL)
//                        SendData(send_data);
//                  }
//                  else
//                  {
//                     ws_closesocket(client_socket_);
//                     client_socket_ = INVALID_SOCKET;
//                     status_ = ST_ThreadClient_Listen;
//                  }
//                  if ((result = ws_select_rd(&timeout_, client_socket_)) > 0)
//                  {
//                     if ((receive_data = receive_buffer_->GetBufferData()) != NULL)
//                     {
//                        //ReceiveData(send_data);
//                     }                        
//                  }
//                  else
//                  {
//                     ws_closesocket(client_socket_);
//                     client_socket_ = INVALID_SOCKET;
//                     status_ = ST_ThreadClient_Listen;
//                  }
//                  break;
//               default:
//                  break;
//            }
//         }
//      }
//      ws_closesocket(server_socket_);
//   }
//   else
//   {
//      sprintf(gb_msg_progress_client, "Openning Client Port %d... ERROR", server_port_);
//      WRSendLog(gb_msg_progress_client, ST_ThreadClient_LogError);
//      WRReceiveLog(gb_msg_progress_client, ST_ThreadClient_LogError);
//      ws_closesocket(server_socket_);
//      error_ = ELOG(charETCP_CONNECT, ETCP_CONNECT);
//   }
//   if (gb_st_server_send_data != NULL) gb_st_server_send_data->End();
//   if (gb_st_server_recv_data != NULL) gb_st_server_recv_data->End();
//
//   status_ = ST_ThreadClient_Stopped;
//   end_ = true;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Client::Resume(void)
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
void TThread_Client::Send(CAcqData *acq, int id_vch)
{
   if (client_socket_ != INVALID_SOCKET && !locked_)
      send_buffer_->AddAcquisition(acq, id_vch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Client::Send(char *file)
{
   if (client_socket_ != INVALID_SOCKET && !locked_)
      send_buffer_->AddFile(file);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void TThread_Client::WRSendLog(AnsiString str, int type)
{
   if (!enabled_send_log_) return;
   if (rd_send_log_timeout_->Timeout())
   {
      enabled_send_log_ = false;
      rd_send_log_ = wr_send_log_ = 0;
      send_log_[wr_send_log_].type = ST_ThreadClient_LogWarnning;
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
void TThread_Client::WRReceiveLog(AnsiString str, int type)
{
   if (!enabled_receive_log_) return;
   if (rd_receive_log_timeout_->Timeout())
   {
      enabled_receive_log_ = false;
      rd_receive_log_ = wr_receive_log_ = 0;
      receive_log_[wr_receive_log_].type = ST_ThreadClient_LogWarnning;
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
int TThread_Client::RDSendLog(char *str, int *type)
{
   int result = EUT_NONE;

   if (!enabled_send_log_)
   {
      send_log_[wr_send_log_].type = ST_ThreadClient_LogWarnning;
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
int TThread_Client::RDReceiveLog(char* str, int* type)
{
   int result = EUT_NONE;

   if (!enabled_receive_log_)
   {
      receive_log_[wr_receive_log_].type = ST_ThreadClient_LogWarnning;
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
int TThread_Client::SendBufferLogNumber(void)
{
   if (rd_send_log_ < wr_send_log_) return wr_send_log_ - rd_send_log_;
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Client::ReceiveBufferLogNumber(void)
{
   if (rd_receive_log_ < wr_receive_log_) return wr_receive_log_ - rd_receive_log_;
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int TThread_Client::SendData(TBufferSendClient* data)
{
   int result = EUT_NONE;
   int64 i_buf = 0;
   struct timeval socket_timeout;
   CTimeout *timeout = NULL;
   short int* ptr_short;

   socket_timeout.tv_sec = 3;
   socket_timeout.tv_usec = 0;

   if (client_socket_ != INVALID_SOCKET && data != NULL && buffer_snd_.size() > 0)
   {
      switch (data->type)
      {
      case CLIENT_SEND_FRAME:
         if (buffer_snd_.size() < data->frame.size() + 5) buffer_snd_.resize(data->frame.size() + 10);

         i_buf = 0;
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_[i_buf] = CLIENT_TRM_HEADER;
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

         if (i_buf >= buffer_snd_.size() + data->frame.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
         buffer_snd_.insert(buffer_snd_.begin() + i_buf, data->frame.begin(), data->frame.end());
         i_buf += data->frame.size() / 2;

         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = CLIENT_TRM_FOOTER;
         i_buf++;

         ptr_short = (short int*)&i_buf;
         buffer_snd_[1] = ptr_short[0];
         buffer_snd_[2] = ptr_short[1];

         i_buf *= 2;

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
               status_ = ST_ThreadClient_Listen;
            }
            else n_send_data_ += result;
         }
         if (result > 0)
         {
            id_send_data_++;
            id_send_data_frame_++;
            if (gb_st_server_send_data != NULL) gb_st_server_send_data->AddData(result);
         }
         break;
      case CLIENT_SEND_ACQ_STRUCT:
         // HEADER
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = CLIENT_TRM_HEADER;
         i_buf++;

         // SIZE FRAME (Words)
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency)
            buffer_snd_[i_buf] = id_send_data_;
         i_buf++;

         // FOOTER
         if (i_buf >= buffer_snd_.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
         buffer_snd_[i_buf] = CLIENT_TRM_FOOTER;
         i_buf++;

         buffer_snd_[1] = i_buf;

         i_buf *= 2;
         timeout = new CTimeout(3000, MILISECONDS);
         timeout->Start();
         result = 0;
         while (result >= 0 && !timeout->Timeout())
         {
            if ((result = ws_select_wr(&socket_timeout, client_socket_)) > 0)
            {
               if ((result = ws_send((char*)&buffer_snd_[0], i_buf, client_socket_)) > 0)
                  n_send_data_ += result;
            }
         }
         if (result < 0)
         {
            ws_closesocket(client_socket_);
            sprintf(gb_msg_progress_client, "Error sending data, closing sockect... OK");
            WRSendLog(gb_msg_progress_client, ST_ThreadClient_LogError);
            client_socket_ = INVALID_SOCKET;
            status_ = ST_ThreadClient_Listen;
         }
         else 
         {
            id_send_data_++;
            id_send_data_struct_++;
            if (gb_st_server_send_data != NULL) gb_st_server_send_data->AddData(result);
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
unsigned long TThread_Client::SendBufferDataNumber(void)
{
   unsigned long result = 0;

   if (send_buffer_ != NULL) result = send_buffer_->BufferDataNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long TThread_Client::ReceiveBufferDataNumber(void)
{
   unsigned long result = 0;

   if (receive_buffer_ != NULL) result = receive_buffer_->BufferDataNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long TThread_Client::SentData(unsigned long* n_data_frames, unsigned long* n_data_struct, unsigned long* n_data_files)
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
unsigned long TThread_Client::ReceivedData(void)
{
   return (unsigned long)id_receive_data_;
}


