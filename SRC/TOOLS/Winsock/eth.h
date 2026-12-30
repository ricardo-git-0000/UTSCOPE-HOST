#ifndef ethH
#define ethH

#pragma comment(lib, "Ws2_32.lib")

#if defined(__GNUC__)
  #define PACKED_STRUCT __attribute__((packed))
#elif defined(_WIN32)
  #pragma pack(push, id1, 1)
  #define PACKED_STRUCT
#else
  #error Compilador no soportado
#endif

//int tcp_memory_resize(unsigned long buffer_size);

//int tcp_memory_free(void);

int tcp_connect ( char* ip_string,
                  unsigned short port,
                  int timeout_sec,
                  SOCKET *tcp_socket,
                  struct sockaddr *local_addr);

int tcp_close(SOCKET difra_tcp_sd);

int tcp_send (char *data, int n_data, SOCKET socket_id);

int tcp_recv (char *data, int n_data, SOCKET socket_id);

int udp_connect ( struct sockaddr local_addr,
                  unsigned short port,
                  SOCKET *udp_socket);

int udp_close(SOCKET difra_udp_sd);

int tcp_clear_receive (SOCKET socked_id, char *buffer, unsigned long buffer_size);

int winsock_start (void);

int winsock_cleanup (void);

SOCKET tcpcom_server(unsigned short port);

#if defined(__GNUC__)
  #define PACKED_STRUCT __attribute__((packed))
#elif defined(_WIN32)
  #pragma pack(pop)
#else
  #error Compilador no soportado
#endif

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

//extern int gb_eth_connect_timeout;
//extern int gb_eth_comm_timeout;

#endif
