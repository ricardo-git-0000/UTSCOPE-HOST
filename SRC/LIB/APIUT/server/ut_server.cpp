// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ============================================================================

#include "apiut.h"
#include "ut_error_code.h"
#include "Thread_server.h"

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ServerOpen(int server_port, char * external_app)
{
   UT_ServerClose();
   if ((gb_process_server = new TThread_Server(true, server_port, AnsiString(external_app))) != NULL)
   {
       gb_process_server->LOG_Enabled(gb_thread_server_log_enabled);
       //gb_process_server->Priority = tpNormal; // set the priority lower than normal
      gb_process_server->Priority = tpHighest; // set the priority lower than normal
   //   gb_process_server->Priority = tpTimeCritical; // set the priority lower than normal
      gb_process_server->Sleep(gb_thread_server_sleep);
      gb_process_server->Resume(); // now start the thread running
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ServerClose(void)
{
CTimeout *timeout = NULL;

   if (gb_process_server != NULL)
   {
      gb_process_server->Locked(true);
      gb_process_server->Terminate();
      gb_process_server->WaitFor();
      timeout = new CTimeout(3000, MILISECONDS);
      timeout->Start();
      while (!gb_process_server->End() || timeout->Timeout());
      delete timeout;
      gb_process_server->LOG_Terminate();
      delete gb_process_server;
      gb_process_server = NULL;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ServerReset(void)
{
int port = -1;
AnsiString ext_app = "";

   if (gb_process_server != NULL) 
   {
      port = gb_process_server->GetPort();
      ext_app = gb_process_server->GetExternalApp();
   }
   UT_ServerOpen(port, (char *)ext_app.c_str());
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ServerSendLog(char *message, int *type)
{
   int result = EUT_NONE;

   if (gb_process_server != NULL) result = gb_process_server->RDSendLog(message, type);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ServerReceiveLog(char* message, int* type)
{
   int result = EUT_NONE;

   if (gb_process_server != NULL) result = gb_process_server->RDReceiveLog(message, type);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetServerPort(void)
{
   int result = EUT_NONE;

   if (gb_process_server != NULL) result = gb_process_server->GetPort();
   else result = SERVER_PORT_DEFAULT;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ServerSendBufferDataNumber(void)
{
   unsigned long result = 0;

   if (gb_process_server != NULL) result = gb_process_server->SendBufferDataNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ServerReceiveBufferDataNumber(void)
{
   unsigned long result = 0;

   if (gb_process_server != NULL) result = gb_process_server->ReceiveBufferDataNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ServerSendBufferLogNumber(void)
{
   unsigned long result = 0;

   if (gb_process_server != NULL) result = gb_process_server->SendBufferLogNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ServerReceiveBufferLogNumber(void)
{
   unsigned long result = 0;

   if (gb_process_server != NULL) result = gb_process_server->ReceiveBufferLogNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ServerSentDataSize(void)
{
   unsigned long result = 0;

   if (gb_process_server != NULL) result = gb_process_server->SentDataSize();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ServerSentData(unsigned long *n_data_frames, unsigned long *n_data_struct, unsigned long *n_data_files)
{
   unsigned long result = 0;

   if (gb_process_server != NULL) result = gb_process_server->SentData(n_data_frames, n_data_struct, n_data_files);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ServerReceivedData(void)
{
   unsigned long result = 0;

   if (gb_process_server != NULL) result = gb_process_server->ReceivedData();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ServerReceivedDataSize(void)
{
   unsigned long result = 0;

   if (gb_process_server != NULL) result = gb_process_server->ReceivedDataSize();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetServerLogEnabled(int data)
{
    gb_thread_server_log_enabled = data == 1;
    if (gb_process_server != NULL) gb_process_server->LOG_Enabled(gb_thread_server_log_enabled);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetServerLogEnabled(void)
{
    return gb_thread_server_log_enabled ? 1 : 0;
}

