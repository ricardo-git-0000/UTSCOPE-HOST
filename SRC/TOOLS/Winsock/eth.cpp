// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include <iostream>
#include <string>
#include <fstream>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include "tad.h"
#include "winsock_api.h"
#include "eth.h"
#include "log.h"
#include "ctimer.h"
#include "eth_error_code.h"
#include "eth_global.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

//int gb_eth_connect_timeout = 3;
//int gb_eth_comm_timeout = 2;
//int gb_eth_timeout = 2;
long gb_eth_timeout_select_sec = 0;
long gb_eth_timeout_select_usec = 5000;
//char *gb_eth_buffer_receiver = NULL;
//unsigned long gb_eth_buffer_receiver_size = 0;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_connect ( char* ip_string,
                  unsigned short port,
                  int timeout_sec,
                  SOCKET *tcp_socket,
                  struct sockaddr *local_addr)
{
SOCKET socket_id = INVALID_SOCKET;
unsigned long non_blocking = 1;
int result;

//WSADATA wsaData;
//SOCKET tcpcom_socket = INVALID_SOCKET;
//struct sockaddr_in server_addr;
//unsigned long non_blocking = 1;

int set_buffer_length = 1 * 1024 * 1024;// *100;
int get_buffer_length_size = sizeof(int);

DWORD get_timeout, set_timeout = 3000;
int get_timeout_size = sizeof(get_timeout);

bool get_bool, set_bool;
int get_bool_size = sizeof(get_bool);

   // Initialize Winsock
//   if ((result = ws_WSAStartup(2,2)) < 0)
//      return RLOG(result);

   // Create a SOCKET for connecting to server
	if ((result = ws_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP, &socket_id)) < 0)
   {
      tcp_close(socket_id);
      return RLOG(result);
   }

   //if ((result = setsockopt(socket_id, SOL_SOCKET, SO_SNDBUF, (char*)&set_buffer_length, sizeof(set_buffer_length))) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if ((result = getsockopt(socket_id, SOL_SOCKET, SO_SNDBUF, (char*)&get_buffer_length, &get_buffer_length_size)) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if (get_buffer_length_size != sizeof(set_buffer_length) || set_buffer_length != get_buffer_length)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if ((result = setsockopt(socket_id, SOL_SOCKET, SO_RCVBUF, (char*)&set_buffer_length, sizeof(set_buffer_length))) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if ((result = getsockopt(socket_id, SOL_SOCKET, SO_RCVBUF, (char*)&get_buffer_length, &get_buffer_length_size)) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if (get_buffer_length_size != sizeof(set_buffer_length) || set_buffer_length != get_buffer_length)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if ((result = setsockopt(socket_id, SOL_SOCKET, SO_RCVTIMEO, (char*)&set_timeout, sizeof(set_timeout))) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if ((result = getsockopt(socket_id, SOL_SOCKET, SO_RCVTIMEO, (char*)&get_timeout, &get_timeout_size)) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if (get_timeout_size != sizeof(set_timeout) || set_timeout != get_timeout)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   // Indicates that out-of-bound data should be returned in-line with regular data.
   // This option is only valid for connection-oriented protocols that support out-of-band data
   //set_bool = true;
   //if ((result = setsockopt(socket_id, SOL_SOCKET, SO_OOBINLINE, (char*)&set_bool, sizeof(set_bool))) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if ((result = getsockopt(socket_id, SOL_SOCKET, SO_OOBINLINE, (char*)&get_bool, &get_bool_size)) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if (get_bool_size != sizeof(set_bool) || set_bool != get_bool)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   // Disables the Nagle algorithm for send coalescing.
   // This socket option is included for backward compatibility with Windows Sockets 1.1
   set_bool = true;
   if ((result = setsockopt(socket_id, IPPROTO_TCP, TCP_NODELAY, (char*)&set_bool, sizeof(set_bool))) == SOCKET_ERROR)
   //{
      return ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   if ((result = getsockopt(socket_id, IPPROTO_TCP, TCP_NODELAY, (char*)&get_bool, &get_bool_size)) == SOCKET_ERROR)
      //{
      return ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   if (get_bool_size != sizeof(set_bool) || set_bool != get_bool)
      //{
      return ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

	// Connect to server.
	if ((result = ws_connect(ip_string, port, timeout_sec, socket_id)) < 0)
   {
      tcp_close(socket_id);
      return RLOG(result);
   }

   // Determine the completion of the connection request
//   timeout.tv_sec = timeout_sec;
//   timeout.tv_usec = 0;
//   if ((result = ws_select_rdwr(&timeout, socket_id)) < 0)
//   {
//      tcp_close(socket_id);
////      if (result != EHW_TCP_CONNECT_TIMEOUT)
//      return RLOG(result);
//   }

   // Checking if the sockect is connected.
   //if ((result = ws_connect(ip_string, port, timeout_sec, socket_id)) < 0)
   //{
   //   tcp_close(socket_id);
   //   return RLOG(result);
   //}

   if (local_addr != NULL)
   {
      if ((result = ws_getsockname(local_addr, socket_id)) < 0)
      {
         tcp_close(socket_id);
         return RLOG(result);
      }
   }

   *tcp_socket = socket_id;
	return EETH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_close(SOCKET difra_tcp_sd)
{
	if (difra_tcp_sd != INVALID_SOCKET)
      ws_closesocket(difra_tcp_sd);
	return EETH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_send (char *data, int n_data, SOCKET socket_id)
{
int result;//, i, data_int;
timeval timeout = {gb_eth_comm_timeout, 0};

//   if (!gb_no_hw)
//   {
   // Checking the socket status
   //if ((result = ws_select_wr(&timeout, socket_id)) < 0) return RLOG(result);

   // Sending data
   if ((result = ws_send(data, n_data, socket_id)) < 0) return RLOG(result);
//   }
   return EETH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_recv (char *data, int n_data, SOCKET socket_id)
{
int result;
timeval timeout;// = {gb_eth_comm_timeout, 0};

   if (data == NULL || n_data <= 0) return 0;

   timeout.tv_sec = gb_eth_timeout_select_sec;
   timeout.tv_usec = gb_eth_timeout_select_usec;

   // Checking the socket status
   if ((result = ws_select_rd(&timeout, socket_id)) < 0) return RLOG(result);
   if (result == 0) return 0; // TIMEOUT: No hay datos

   // Receiving data
   if ((result = ws_recv(data, n_data, socket_id)) < 0) return RLOG(result);

   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int udp_connect ( struct sockaddr local_addr,
                  unsigned short port,
                  SOCKET *udp_socket)
{
SOCKET socket_id = INVALID_SOCKET;	/* The socket descriptor */
struct sockaddr_in client;				/* Information about the client */
int result;
int optval, optlen;

	/* Open windows connection */
//	if (WSAStartup(0x0101, &w) != 0)
//		return ELOG( "Could not open Windows connection.", EETH_TCP_CONNECT);

	if ((result = ws_socket(AF_INET, SOCK_DGRAM, 0, &socket_id)) < 0)
   {
	   if (socket_id != INVALID_SOCKET) closesocket(socket_id);
      return RLOG(result);
   }

	/* Clear out client struct */
	memset((void *)&client, '\0', sizeof(struct sockaddr_in));
	/* Set family and port */
	client.sin_family = AF_INET;
	client.sin_port = htons(port);

	client.sin_addr.S_un.S_un_b.s_b1 = local_addr.sa_data[2];
	client.sin_addr.S_un.S_un_b.s_b2 = local_addr.sa_data[3];
	client.sin_addr.S_un.S_un_b.s_b3 = local_addr.sa_data[4];
	client.sin_addr.S_un.S_un_b.s_b4 = local_addr.sa_data[5];

	optval = 1;
   optlen = sizeof(optval);
	if ((result = ws_setsockopt(SOL_SOCKET, SO_REUSEADDR, (char *)&optval, optlen, socket_id)) < 0)
   {
	   if (socket_id != INVALID_SOCKET) closesocket(socket_id);
      return RLOG(result);
   }

	// Associates a local address with a socket.
	if ((result = ws_bind(&client, sizeof(struct sockaddr_in), socket_id)) < 0)
   {
	   if (socket_id != INVALID_SOCKET) closesocket(socket_id);
      return RLOG(result);
   }

	optval = 0;
   optlen = sizeof(optval);
	if ((result = ws_getsockopt(SOL_SOCKET, SO_RCVBUF, (char *)&optval, &optlen, socket_id)) < 0)
   {
	   if (socket_id != INVALID_SOCKET) closesocket(socket_id);
      return RLOG(result);
   }

	optval = 1 * 1024 * 1024;
   optlen = sizeof(optval);
	if ((result = ws_setsockopt(SOL_SOCKET, SO_RCVBUF, (char *)&optval, optlen, socket_id)) < 0)
   {
	   if (socket_id != INVALID_SOCKET) closesocket(socket_id);
      return RLOG(result);
   }

	optval = 0;
   optlen = sizeof(optval);
	if ((result = ws_getsockopt(SOL_SOCKET, SO_RCVBUF, (char *)&optval, &optlen, socket_id)) < 0)
   {
	   if (socket_id != INVALID_SOCKET) closesocket(socket_id);
      return RLOG(result);
   }

   *udp_socket = socket_id;
	return EETH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int udp_close(SOCKET difra_udp_sd)
{
	if (difra_udp_sd != INVALID_SOCKET)
      closesocket(difra_udp_sd);
	return EETH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_clear_receive (SOCKET socket_id, char *buffer, unsigned long buffer_size)
{
int result, n_bytes_recv = 0, bytes_recv = 0;
struct timeval timeout;
CTimeout *timer = NULL;
bool fin;

   timeout.tv_sec = gb_eth_timeout_select_sec;
   timeout.tv_usec = gb_eth_timeout_select_usec;

//   if (!gb_no_hw && buffer_size > 0 && buffer != NULL)
   if (buffer_size > 0 && buffer != NULL)
   {
      if ((timer = new CTimeout(gb_eth_comm_timeout * 1000, MILISECONDS)) != NULL)
         timer->Start();
      n_bytes_recv = 0;
      fin = false;
      while (!fin)
      {
         if ((result = ws_select_rd(&timeout, socket_id)) < 0) 
         {
            if (timer != NULL) delete timer;
            return RLOG(result);
         }
         if (result == 0) fin = true;
         else
         {
            if ((bytes_recv = ws_recv((char *)&buffer[0], buffer_size, socket_id)) < 0)
            {
               if (timer != NULL) delete timer;
               return RLOG(bytes_recv);
            }
            n_bytes_recv += bytes_recv;
            if (timer != NULL && timer->Timeout()) fin = true;
         }
      }
      memset(buffer, 0, buffer_size);
      if (timer != NULL) delete timer;
      return bytes_recv;
   }
   else return 0;
	return bytes_recv;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int winsock_start (void)
{
int result;

   if ((result = ws_WSAStartup(2,2)) < 0)
      return RLOG(result);
   return EETH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int winsock_cleanup (void)
{
   WSACleanup();
   return EETH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
SOCKET tcpcom_server(unsigned short port)
{
   //WSADATA wsaData;
   SOCKET tcpcom_socket = INVALID_SOCKET;
   struct sockaddr_in server_addr;
   unsigned long non_blocking = 1;
   int result;

   int get_buffer_length, set_buffer_length = 1 * 1024 * 1024;
   int get_buffer_length_size = sizeof(int);

   DWORD get_timeout, set_timeout = 3000;
   int get_timeout_size = sizeof(get_timeout);

   bool get_bool, set_bool;
   int get_bool_size = sizeof(get_bool);

   // Initialize Winsock
   //if ((result = WSAStartup(MAKEWORD(2, 2), &wsaData)) != 0) return tcpcom_socket;
   if ((result = ws_WSAStartup(2, 2)) < 0) return tcpcom_socket;

   // Create a SOCKET for connecting to server
   //if ((tcpcom_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) == INVALID_SOCKET)
   if ((result = ws_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP, &tcpcom_socket)) < 0)
   {
      //WSACleanup();
      return tcpcom_socket;
   }

   //if ((result = setsockopt(tcpcom_socket, SOL_SOCKET, SO_SNDBUF, (char*)&set_buffer_length, sizeof(set_buffer_length))) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if ((result = getsockopt(tcpcom_socket, SOL_SOCKET, SO_SNDBUF, (char*)&get_buffer_length, &get_buffer_length_size)) == SOCKET_ERROR)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   //if (get_buffer_length_size != sizeof(set_buffer_length) || set_buffer_length != get_buffer_length)
   //{
   //   ELOG(charEETH_SOCKET, EETH_SOCKET);
   //   return INVALID_SOCKET;
   //}

   if (false)
   {
      // Specifies the total per-socket buffer space reserved for sends.
      if ((result = setsockopt(tcpcom_socket, SOL_SOCKET, SO_SNDBUF, (char*)&set_buffer_length, sizeof(set_buffer_length))) == SOCKET_ERROR)
      {
         ELOG(charEETH_SOCKET, EETH_SOCKET);
         return INVALID_SOCKET;
      }

      if ((result = getsockopt(tcpcom_socket, SOL_SOCKET, SO_SNDBUF, (char*)&get_buffer_length, &get_buffer_length_size)) == SOCKET_ERROR)
      {
         ELOG(charEETH_SOCKET, EETH_SOCKET);
         return INVALID_SOCKET;
      }

      if (get_buffer_length_size != sizeof(set_buffer_length) || set_buffer_length != get_buffer_length)
      {
         ELOG(charEETH_SOCKET, EETH_SOCKET);
         return INVALID_SOCKET;
      }

      // Specifies the total per-socket buffer space reserved for receives.
      if ((result = setsockopt(tcpcom_socket, SOL_SOCKET, SO_RCVBUF, (char*)&set_buffer_length, sizeof(set_buffer_length))) == SOCKET_ERROR)
      {
         ELOG(charEETH_SOCKET, EETH_SOCKET);
         return INVALID_SOCKET;
      }

      if ((result = getsockopt(tcpcom_socket, SOL_SOCKET, SO_RCVBUF, (char*)&get_buffer_length, &get_buffer_length_size)) == SOCKET_ERROR)
      {
         ELOG(charEETH_SOCKET, EETH_SOCKET);
         return INVALID_SOCKET;
      }

      if (get_buffer_length_size != sizeof(set_buffer_length) || set_buffer_length != get_buffer_length)
      {
         ELOG(charEETH_SOCKET, EETH_SOCKET);
         return INVALID_SOCKET;
      }
   }

   // Sets the timeout, in milliseconds, for blocking receive calls.
   if ((result = setsockopt(tcpcom_socket, SOL_SOCKET, SO_RCVTIMEO, (char*)&set_timeout, sizeof(set_timeout))) == SOCKET_ERROR)
   {
      ELOG(charEETH_SOCKET, EETH_SOCKET);
      return INVALID_SOCKET;
   }

   if ((result = getsockopt(tcpcom_socket, SOL_SOCKET, SO_RCVTIMEO, (char*)&get_timeout, &get_timeout_size)) == SOCKET_ERROR)
   {
      ELOG(charEETH_SOCKET, EETH_SOCKET);
      return INVALID_SOCKET;
   }

   if (get_timeout_size != sizeof(set_timeout) || set_timeout != get_timeout)
   {
      ELOG(charEETH_SOCKET, EETH_SOCKET);
      return INVALID_SOCKET;
   }

   // Indicates that out-of-bound data should be returned in-line with regular data.
   // This option is only valid for connection-oriented protocols that support out-of-band data
   set_bool = true;
   if ((result = setsockopt(tcpcom_socket, SOL_SOCKET, SO_OOBINLINE, (char*)&set_bool, sizeof(set_bool))) == SOCKET_ERROR)
   {
      ELOG(charEETH_SOCKET, EETH_SOCKET);
      return INVALID_SOCKET;
   }

   if ((result = getsockopt(tcpcom_socket, SOL_SOCKET, SO_OOBINLINE, (char*)&get_bool, &get_bool_size)) == SOCKET_ERROR)
   {
      ELOG(charEETH_SOCKET, EETH_SOCKET);
      return INVALID_SOCKET;
   }

   if (get_bool_size != sizeof(set_bool) || set_bool != get_bool)
   {
      ELOG(charEETH_SOCKET, EETH_SOCKET);
      return INVALID_SOCKET;
   }

   // Disables the Nagle algorithm for send coalescing.
   // This socket option is included for backward compatibility with Windows Sockets 1.1
   set_bool = true;
   if ((result = setsockopt(tcpcom_socket, IPPROTO_TCP, TCP_NODELAY, (char*)&set_bool, sizeof(set_bool))) == SOCKET_ERROR)
   {
      ELOG(charEETH_SOCKET, EETH_SOCKET);
      return INVALID_SOCKET;
   }

   if ((result = getsockopt(tcpcom_socket, IPPROTO_TCP, TCP_NODELAY, (char*)&get_bool, &get_bool_size)) == SOCKET_ERROR)
   {
      ELOG(charEETH_SOCKET, EETH_SOCKET);
      return INVALID_SOCKET;
   }

   if (get_bool_size != sizeof(set_bool) || set_bool != get_bool)
   {
      ELOG(charEETH_SOCKET, EETH_SOCKET);
      return INVALID_SOCKET;
   }

   // Put socket in non-blocking state
   if ((result = ws_ioctlsocket(FIONBIO, &non_blocking, tcpcom_socket)) < 0)
   {
      ws_closesocket(tcpcom_socket);
      return RLOG(result);
   }

   //Prepare the sockaddr_in structure
   server_addr.sin_family = AF_INET;
   server_addr.sin_addr.s_addr = INADDR_ANY;
   server_addr.sin_port = htons(port);

   //Bind
   if (bind(tcpcom_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR)
   {
      closesocket(tcpcom_socket);
      //WSACleanup();
      return INVALID_SOCKET;
   }
   return tcpcom_socket;
}




