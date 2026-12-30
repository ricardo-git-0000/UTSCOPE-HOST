#ifndef hwdsc_commH
#define hwdsc_commH

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

#include "c_critical_section.h"
#include "hwdsc_reg_gb.h"

#pragma comment(lib, "Ws2_32.lib")

//#define PALLET_R_NO_DATA			(0)
//#define PALLET_R_FLUSH				(-2)
//#define PALLET_R_SELECT_ERROR		(-3)
//#define PALLET_R_PALLET_TIMEDOUT	(-4)
//#define PALLET_R_ANOTHER_FD_IS_SET	(-5)
//#define PALLET_R_NO_MEM_IN_BUFFER	(-6)

#define _endian16(data)       (unsigned short)((((unsigned short)data >> 8) & 0xff) | (((unsigned short)data << 8) & 0xff00))
#define _endian32(data)       (unsigned long)((((unsigned long)data & 0xff) << 24) | (((unsigned long)data & 0xff00) << 8) | (((unsigned long)data & 0xff0000) >> 8) | (((unsigned long)data >> 24) & 0xff))
#define _endian64(data) (unsigned long long)((((unsigned long long)data & 0xff) << 56) | (((unsigned long long)data & 0xff00) << 40) | (((unsigned long long)data & 0xff0000) << 24) | (((unsigned long long)data & 0xff000000) << 8) | (((unsigned long long)data & 0xff00000000) >> 8) | (((unsigned long long)data & 0xff0000000000) >> 24) | (((unsigned long long)data & 0xff000000000000) >> 40) | (((unsigned long long)data & 0xff00000000000000) >> 56))

#define DEADLINE_TIME_S			2
#define USND_ACK_OK				(0xAA)
#define USND_ACK_ERROR			(0x55)
#define RECV_TIMEOUT			(0)

#define USND_OK_REPLY			(0)
#define USND_ERR_REPLY			(-1)
//#define USND_MSG_HEADER			(0x1234)
//#define USND_MSG_FOOTER			(0x4321)

#define FRAME_HEADER 0x1234
#define FRAME_FOOTER 0x4321

#define USND_MSG_HEADER			(0x1234)
#define USND_MSG_FOOTER			(0x4321)

//#define SCAN_HEADER 0xC51C
//#define SCAN_FOOTER 0xDECA

#if defined(__GNUC__)
  #define PACKED_STRUCT __attribute__((packed))
#elif defined(_WIN32)
  #pragma pack(push, id1, 1)
  #define PACKED_STRUCT
#else
  #error Compilador no soportado
#endif

#define UDP_DATA_HEADER       0xC51C
#define UDP_DATA_FOOTER       0xDECA
#define UDP_DATA_N_ENCODERS   2
#define UDP_DATA_N_GATES      3

////////////////////////TIPOS////////////////////
typedef enum T_UDP_Status
{
   UDP_FIRST_FRAME = 0,
   UDP_NEXT_FRAME = 1,
} T_UDP_Status;

typedef struct T_UDPData
{
   vector<int16> ascan;
   uint16 trigger_error;
   uint32 acq_counter;
   uint32 trg_counter;
   uint32 n_samples;
   uint16 hw_gate_peak[UDP_DATA_N_GATES];
   uint16 hw_gate_peak_pos[UDP_DATA_N_GATES];
   uint16 hw_gate_start[UDP_DATA_N_GATES];
   uint16 alarm;
   uint32 time_stamp;
   uint16 temperature;
   int32 encoder[UDP_DATA_N_ENCODERS];
//   uint32 status;
   uint16 control;
   uint16 free_memory;
   uint32 user_tag;
} T_UDPData;

typedef enum
{
 	USND_CMD_NOP = 0,
 	USND_CMD_SET_TRIGGER = 1,
 	USND_CMD_SW_TRIGGER = 2,
 	USND_CMD_SCAN_ACK = 3,
 	USND_CMD_SCAN_CFG = 4,
 	USND_CMD_GATE_CFG = 5,
 	USND_CMD_COMP_CFG = 6,
 	USND_CMD_PULSER_CFG = 7,
 	USND_CMD_DATA_SEL = 8,
 	USND_CMD_SET_THRESHOLD = 9,
 	USND_CMD_MEM_SET_8 = 10,
 	USND_CMD_MEM_GET_8 = 11,
 	USND_CMD_MEM_SET_32 = 12,
 	USND_CMD_MEM_GET_32 = 13,
 	USND_CMD_SET_HV = 14,
    USND_CMD_TRIGGER_STATE = 15,
    USND_CMD_CLEAR_DDR = 16,
	USND_CMD_SW_RESET = 17,
	USND_CMD_GET_NET_PARAM = 18,
	USND_CMD_SET_NET_PARAM = 19,
	USND_CMD_STR_NET_PARAM = 20,
	USND_CMD_FLASH_USER_STR = 21,
	USND_CMD_FLASH_USER_GET = 22,
	USND_CMD_SET_ENCODER_STEP_TABLE = 23,
	USND_CMD_SET_ENCODER_STEP_TABLE_ENABLED = 24,
	USND_CMD_SET_ENCODER_STEP_TABLE_DISABLED = 25,
    USND_CMD_DDR_CLEAR_STATUS = 26,
} tusnd_cmd;

typedef unsigned int usnd_cmd;
typedef unsigned int usnd_reply;

typedef unsigned short usnd_header;
typedef unsigned short usnd_length;
typedef unsigned short usnd_footer;
typedef short usnd_ack;

typedef unsigned short tu16_flags;


typedef struct{
   unsigned short first		: 1;
   unsigned short last		: 1;
   unsigned short split		: 1;
   unsigned short copy		: 1;
   unsigned short flush		: 1;
   unsigned short mem_error	: 1;
   unsigned short reserved	: 10;
} PACKED_STRUCT tbit_flags;

typedef union uflags
{
	tbit_flags bit;
	tu16_flags w;
} PACKED_STRUCT tflags;

typedef struct tUDP_Header_s
{
	usnd_header		header;
	unsigned short	id;
	tflags			flags;
	usnd_length		length;
} PACKED_STRUCT tUDP_Header;

typedef struct
{
	usnd_footer footer;
} PACKED_STRUCT tUDP_Footer;

typedef struct cmd_scan_ack_t
{
  usnd_cmd		cmd;
  usnd_reply	reply;
} PACKED_STRUCT cmd_scan_ack;

typedef struct usnd_msg_t
{
  usnd_header   header;
  usnd_length   data_len;
#if defined(_MSC_VER)
  char          data[255];
#else
  char          data[];
#endif
} PACKED_STRUCT usnd_msg;

typedef struct cmd_mem
{
	usnd_cmd		cmd;		/**< \<Unkonw field\>. */
	unsigned int	dir;		/**< \<Unkonw field\>. */
	unsigned int	len;		/**< \<Unkonw field\>. */
} PACKED_STRUCT cmd_mem;

typedef struct cmd_set_hv_t
{
	usnd_cmd	cmd;
	char		pulses;
	char		save;
} PACKED_STRUCT cmd_set_hv;

typedef struct cmd_set_encoder_step_table_t
{
	usnd_cmd	cmd;
	unsigned short n_data;
	short table[ENCODER_STEP_TABLE_CAPACITY];
} PACKED_STRUCT cmd_set_encoder_step_table;

typedef struct cmd_set_encoder_step_table_enabled_t
{
	usnd_cmd cmd;
	unsigned short index_sel;
	unsigned short encoder_sel;
	unsigned long index_offset;
	unsigned long index_start;
	unsigned long index_end;
	unsigned long index_interval;
	unsigned short reset_encoder_enabled;
	unsigned long filter_encoder_value;
	unsigned short log_enabled;
} PACKED_STRUCT cmd_set_encoder_step_table_enabled;

//typedef struct cmd_set_encoder_step_table_enabled_t
//{
//	usnd_cmd cmd;
//	unsigned char index_sel;
//	unsigned char encoder_sel;
//	int index_offset;
//	int index_start;
//	int index_end;
//	unsigned long index_interval;
//} PACKED_STRUCT cmd_set_encoder_step_table_enabled;

struct network_parameters_s
{
	//IP_PARAMETERS
	unsigned char difrascope_IP[4];
	unsigned char gateway[4];
	unsigned char mask[4];
	// TCP_PARAMETERS
	unsigned short tcp_port;
	// UDP_PARAMETERS
	unsigned short remote_udp_port;

	unsigned int box_size;
	unsigned int pallet_size;

	unsigned int ack_timeout_base;
	unsigned int ack_timeout_cycles;

	unsigned short trace_threshold;
	unsigned short conf_id;

   // MAC_PARAMETERS
	unsigned char mac_addr[6];
}PACKED_STRUCT;

typedef struct cmd_get_net_param_t
{
	usnd_cmd	cmd;		/**< \<Unkonw field\>. */
} PACKED_STRUCT cmd_get_net_param;

typedef struct cmd_set_net_param_t
{
	usnd_cmd	cmd;									/**< \<Unkonw field\>. */
	struct network_parameters_s network_parameters;		/**< \<Unkonw field\>. */
} PACKED_STRUCT cmd_set_net_param;

typedef struct cmd_str_net_param_t
{
	usnd_cmd	cmd;									/**< \<Unkonw field\>. */
} PACKED_STRUCT cmd_str_net_param;

typedef struct cmd_flash_user_data_str_t
{
	usnd_cmd		cmd;
	unsigned int	offset8;
	unsigned int	data_len_word16;
} PACKED_STRUCT cmd_flash_user_data_str;

typedef struct cmd_flash_user_data_get_t
{
	usnd_cmd		cmd;
	unsigned int	offset8;
	unsigned int	data_len_word16;
} PACKED_STRUCT cmd_flash_user_data_get;

#define  MAX_WAIT_CYCLES_DEFAULT    50000
typedef struct cmd_clear_DDR_t
{
	usnd_cmd	cmd;		               /**< \<Unkonw field\>. */
	unsigned int max_wait_cycles;		/**< \<Unkonw field\>. */
	unsigned short channel;		      /**< \<Unkonw field\>. */
} PACKED_STRUCT cmd_clear_DDR;

int open_connection (   char *ip_address,
                        int tcp_port,
                        int udp_port,
                        int timeout_sec,
                        SOCKET *tcp_socket,
                        SOCKET *udp_socket);

//int tcp_connect ( char* ip_string,
//                  unsigned short port,
//                  int timeout_sec,
//                  SOCKET *tcp_socket,
//                  struct sockaddr *local_addr);

//int tcp_close(SOCKET difra_tcp_sd);

//int udp_close(SOCKET difra_udp_sd);

////////////////////FUNCIONES COMUNICACIÓN////////////////////
int difra_pallet_ack(SOCKET difra_tcp_sd,int true_ack);
int difra_set_thr(SOCKET difra_tcp_sd);

////////////////////COMANDOS DIFRASCOPE////////////////////
int difra_pallet_recv_timeout (  SOCKET difra_tcp_sd,
                                 SOCKET difra_udp_sd,
                                 void *buffer,
                                 int data_max,
                                 bool ack_always=false);
//int difra_udp_flush(SOCKET difra_tcp_sd,fd_set* udp_fd_set_p);
int difra_read_32(SOCKET difra_tcp_sd, uint32 pos, uint32 len, uint32 *buffer);
int difra_write_32(SOCKET difra_tcp_sd, uint32 pos, uint32 len, const uint32 *buffer);
int difra_set_HV(SOCKET difra_tcp_sd, char pulses, char save);
int difra_set_encoder_step_table(SOCKET difra_tcp_sd, short* table, unsigned short n_data);
int difra_set_encoder_step_table_enabled(SOCKET difra_tcp_sd, unsigned short index_sel, unsigned short encoder_sel, unsigned long index_offset, unsigned long index_start, unsigned long index_end, unsigned long index_interval, unsigned short reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled);
int difra_set_encoder_step_table_disabled(SOCKET difra_tcp_sd);
int difra_trigger_state(SOCKET difra_tcp_sd);
int clear_DDR(SOCKET difra_tcp_sd, short int channel);
int clear_DDR_confirmed(SOCKET sd, short int channel);
int difra_get_net_param(SOCKET difra_tcp_sd,struct network_parameters_s* p_net_param);
void endian_net_params(struct network_parameters_s *p_net_params);
int difra_set_net_param(SOCKET difra_tcp_sd,struct network_parameters_s *p_net_params);
int difra_str_net_param(SOCKET difra_tcp_sd);

int difra_flash_user_data_str (  SOCKET difra_tcp_sd,
                                 unsigned int offset8,
                                 unsigned int data_len_word16,
                                 void *ptr);

int difra_flash_user_data_get (  SOCKET difra_tcp_sd,
                                 unsigned int offset8,
                                 unsigned int data_len_word16,
                                 void *ptr);

int tcp_send_run (SOCKET socket_id);

int tcp_send_ack (SOCKET socket_id);

int tcp_send_file (char *file_name, SOCKET socket_id);

int udp_recv (SOCKET difra_tcp_sd, SOCKET difra_udp_sd, vector<unsigned short> &buffer);

int udp_deco (vector<unsigned short> &buffer, T_UDPData *data);

#if defined(__GNUC__)
  #define PACKED_STRUCT __attribute__((packed))
#elif defined(_WIN32)
  #pragma pack(pop)
#else
  #error Compilador no soportado
#endif

void ResetGlobalVariables_hwdsc_comm (void);

int ws_send_msg(void *data, int data_len, SOCKET socket_id);

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

//extern int gb_comm_timeout;
extern CCriticalSection *gb_plock_tcp;
extern CCriticalSection *gb_plock_udp;
extern SOCKET dsc_tcp_sd;
extern SOCKET dsc_udp_sd;

#endif
