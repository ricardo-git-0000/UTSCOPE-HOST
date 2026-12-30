// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ============================================================================

#include "apiut.h"
#include "ut_error_code.h"
#include "Thread_client.h"

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ClientOpen(char* ip_address, int tcp_port)
{
   UT_ClientClose();
   if ((gb_process_client = new TThread_Client(true, ip_address, tcp_port)) != NULL)
   {
      //gb_process_client->Priority = tpNormal; // set the priority lower than normal
      gb_process_client->Priority = tpHighest; // set the priority lower than normal
   //   gb_process_client->Priority = tpTimeCritical; // set the priority lower than normal
      gb_process_client->Resume(); // now start the thread running
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ClientClose(void)
{
CTimeout *timeout = NULL;

   if (gb_process_client != NULL)
   {
      gb_process_client->Locked(true);
      gb_process_client->Terminate();
      gb_process_client->WaitFor();
      timeout = new CTimeout(3000, MILISECONDS);
      timeout->Start();
      while (!gb_process_client->End() || timeout->Timeout());
      delete timeout;
      delete gb_process_client;
      gb_process_client = NULL;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ClientReset(void)
{
   int port = -1;
   AnsiString ip_address;

   if (gb_process_client != NULL)
   {
      port = gb_process_client->GetPort();
      ip_address = gb_process_client->GetIPAddress();;
   }
   UT_ClientClose();
   UT_ClientOpen(&ip_address[0], port);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ClientSendLog(char *message, int *type)
{
   int result = EUT_NONE;

   if (gb_process_client != NULL) result = gb_process_client->RDSendLog(message, type);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ClientReceiveLog(char* message, int* type)
{
   int result = EUT_NONE;

   if (gb_process_client != NULL) result = gb_process_client->RDReceiveLog(message, type);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetClientInfo(char* ip_address, int* tcp_port)
{
   int result = EUT_NONE;
   AnsiString str;

   if (gb_process_client != NULL)
   {
      if (tcp_port != NULL) *tcp_port = gb_process_client->GetPort();
      if (ip_address != NULL)
      {
         if ((str = gb_process_client->GetPort()) != "")
            strcpy(ip_address, str.c_str());
      }
   }
   else result = CLIENT_PORT_DEFAULT;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ClientSendBufferDataNumber(void)
{
   unsigned long result = 0;

   if (gb_process_client != NULL) result = gb_process_client->SendBufferDataNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ClientReceiveBufferDataNumber(void)
{
   unsigned long result = 0;

   if (gb_process_client != NULL) result = gb_process_client->ReceiveBufferDataNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ClientSendBufferLogNumber(void)
{
   unsigned long result = 0;

   if (gb_process_client != NULL) result = gb_process_client->SendBufferLogNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ClientReceiveBufferLogNumber(void)
{
   unsigned long result = 0;

   if (gb_process_client != NULL) result = gb_process_client->ReceiveBufferLogNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ClientSentDataSize(void)
{
   unsigned long result = 0;

   if (gb_process_client != NULL) result = gb_process_client->SentDataSize();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ClientSentData(unsigned long *n_data_frames, unsigned long *n_data_struct, unsigned long *n_data_files)
{
   unsigned long result = 0;

   if (gb_process_client != NULL) result = gb_process_client->SentData(n_data_frames, n_data_struct, n_data_files);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ClientReceivedData(void)
{
   unsigned long result = 0;

   if (gb_process_client != NULL) result = gb_process_client->ReceivedData();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ClientReceivedDataSize(void)
{
   unsigned long result = 0;

   if (gb_process_client != NULL) result = gb_process_client->ReceivedDataSize();
   return result;
}

