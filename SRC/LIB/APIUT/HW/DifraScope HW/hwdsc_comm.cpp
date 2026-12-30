// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <winsock2.h>
#include <time.h>
#include <iostream>
#include <string>
#include <fstream>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include "tad.h"
#include "hwdsc_comm.h"
#include "log.h"
#include "eth_error_code.h"
#include "hwdsc_error_code.h"
#include "c_critical_section.h"
#include "hwdsc_reg.h"
#include "winsock_api.h"
#include "ctimer.h"
#include "eth_global.h"
#include "eth.h"
#include <hwdsc_reg_gb.h>

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

static char gb_send_buffer[SEND_BUFFER_SIZE];

#define BOX_BUFFER_SIZE  (8*1024*1024)
static char box_buffer[BOX_BUFFER_SIZE * 2];

#define TX_BUFFER_SIZE  (128*1024*2)
static char tx_buffer[TX_BUFFER_SIZE * 2];

#define RX_BUFFER_SIZE  (128*1024*2)
static char rx_buffer[RX_BUFFER_SIZE * 2];

//static int gb_comm_timeout = 2;

CCriticalSection *gb_plock_tcp = NULL;
CCriticalSection *gb_plock_udp = NULL;
SOCKET dsc_tcp_sd = INVALID_SOCKET;
SOCKET dsc_udp_sd = INVALID_SOCKET;
int gb_timeout_difra_read_ms = 2000;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void ResetGlobalVariables_hwdsc_comm (void)
{
   gb_eth_comm_timeout = 2;
   if (gb_plock_tcp != NULL) ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   gb_plock_tcp = NULL;
   if (gb_plock_udp != NULL) ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   gb_plock_udp = NULL;
   dsc_tcp_sd = INVALID_SOCKET;
   dsc_udp_sd = INVALID_SOCKET;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_send_msg (void *data, int n_data, SOCKET socket_id)
{
int result;
timeval timeout = {gb_eth_comm_timeout, 0};

   if (gb_no_hw == 1) return 0;

   // Checking the socket status
   if ((result = ws_select_wr(&timeout, socket_id)) < 0)
      return RLOG(result);

   // Sending data
   if ((result = ws_send_msg(data, n_data, socket_id)) < 0)
      return RLOG(result);

   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_recv_msg (char *data, int n_data, SOCKET socket_id)
{
int result;
timeval timeout = {gb_eth_comm_timeout, 0};

   if (data == NULL || n_data <= 0) return 0;

//   timeout.tv_sec = gb_eth_timeout_select_sec;
//   timeout.tv_usec = gb_eth_timeout_select_usec;

   // Checking the socket status
   if ((result = ws_select_rd(&timeout, socket_id)) < 0) return RLOG(result);
   if (result == 0) return 0; // TIMEOUT: No hay datos

   // Receiving data
   if ((result = ws_recv(data, n_data, socket_id)) < 0)
      return RLOG(result);

   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_send_run (SOCKET socket_id)
{
int result;
timeval timeout = {gb_eth_comm_timeout, 0};
char tcp_buffer[] = {0x12,0x34,0x00,0x10,0x00,0x00,0x00,0x0C,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x01,0x03,0x0A,0x43,0x21};

//   if (!gb_no_hw)
   {
      // Checking the socket status
      if ((result = ws_select_wr(&timeout, socket_id)) < 0) return RLOG(result);

      // Sending data
      if ((result = ws_send(tcp_buffer, sizeof(tcp_buffer), socket_id)) < 0) return RLOG(result);
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_send_ack (SOCKET socket_id)
{
int result;
timeval timeout = {gb_eth_comm_timeout, 0};
char tcp_buffer[] = {0x12,0x34,0x00,0x08,0x00,0x00,0x00,0x03,0x00,0x00,0x00,0x00,0x43,0x21};

//   if (!gb_no_hw)
   {
      // Checking the socket status
      if ((result = ws_select_wr(&timeout, socket_id)) < 0) return RLOG(result);

      // Sending data
      if ((result = ws_send(tcp_buffer, sizeof(tcp_buffer), socket_id)) < 0) return RLOG(result);
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int tcp_send_file (char *file_name, SOCKET socket_id)
{
ifstream file;
string line;
int i, data_low, data_hi, result;
char c;
bool no_data;
vector<char> tcp_buffer;
timeval timeout = {gb_eth_comm_timeout, 0};

   file.open(file_name);
   while (file.good() && !file.eof())
   {
      getline(file, line);
      tcp_buffer.clear();
      for (i=0; i<line.length(); i++)
      {
         c = toupper(line[i]);
         no_data = false;
         if (c >= 'A' && c <= 'F') data_hi = (c - 'A' + 10);
         else if (c >= '0' && c <= '9') data_hi = (c - '0');
         else no_data = true;
         if (!no_data)
         {
            data_hi = data_hi << 4;
            i++;
            if (i < line.length())
            {
               c = toupper(line[i]);
               if (c >= 'A' && c <= 'F') data_low = (c - 'A' + 10);
               else if (c >= '0' && c <= '9') data_low = (c - '0');
               else no_data = true;
            }

//         data = (c >= 'A') ? (c - 'A' + 10) : (c - '0');
//         data = (c >= 'A') ? (c >= 'a') ? (c - 'a' + 10) : (c - 'A' + 10) : (c - '0');
         }
		 if (!no_data) tcp_buffer.push_back(data_hi | data_low);
      }

      if (!gb_no_hw && tcp_buffer.size() > 0)
      {
         // Checking the socket status
         if ((result = ws_select_wr(&timeout, socket_id)) < 0) return RLOG(result);

         // Sending data
         if ((result = ws_send(&tcp_buffer[0], (int)tcp_buffer.size(), socket_id)) < 0) return RLOG(result);
      }

   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int open_connection (   char *ip_address,
                        int tcp_port,
                        int udp_port,
                        int timeout_sec,
                        SOCKET *tcp_socket,
                        SOCKET *udp_socket)
{
int i, result=0;
struct sockaddr local_addr;
bool flag;

   if (ip_address == NULL) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (tcp_port < 0) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (udp_port < 0) return ELOG(charEHW_RANGO,EHW_RANGO);

   for (flag=false, i=0; !flag && i<gb_connect_retry; i++)
   {
      if ((result = tcp_connect(ip_address, tcp_port, timeout_sec, tcp_socket, &local_addr)) == 0)
         flag = true;
   }
   if (result < 0) return RLOG(result);

   if ((result = udp_connect(local_addr, udp_port, udp_socket)) < 0)
      return ELOG(charEHW_TCP_CONNECT,EHW_TCP_CONNECT);

   //Delay(3000, MILISECONDS);

	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_write_32(SOCKET difra_tcp_sd, uint32 pos, uint32 len, const uint32 *buffer)
{
unsigned int i;
cmd_mem cmd;
usnd_msg *msg;
int bytes;
unsigned int* data;
int result;
struct timeval timer = {10, 0};          // the max wait time for an event

   //if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_WR))
   //   return ELOG(charEHW_Acquire, EHW_Acquire);

try
{
   //int kk = sizeof(cmd);

   cmd.cmd = _endian32(USND_CMD_MEM_SET_32);
   cmd.dir = _endian32(pos);
   cmd.len = _endian32(len);

   msg = (usnd_msg *) tx_buffer;
   msg->header = _endian16(USND_MSG_HEADER);
   msg->data_len = _endian16(sizeof(cmd) + (len * sizeof(unsigned int)));
   memcpy(msg->data, &cmd, sizeof(cmd));
   data=(unsigned int *)&(msg->data[sizeof(cmd)]);

   //if (len == 32)
   //{
   //   for (i = 0; i < len; i++) data[i] = 0xAA00 + i;
   //}
   //else
   //{
      for (i = 0; i < len; i++) 
         data[i] = _endian32(buffer[i]);
   //}

   *((usnd_footer *) &(msg->data[sizeof(cmd) + len * sizeof(unsigned int)])) = _endian16(USND_MSG_FOOTER);
   bytes = sizeof(usnd_header) + sizeof(usnd_length) + sizeof(cmd) + len * sizeof(unsigned int) + sizeof(usnd_footer);

   if (gb_no_hw == 0)
   {
      if ((result = tcp_send(tx_buffer, bytes, difra_tcp_sd)) < 0)
        return RLOG(result);
   }
}
__finally
{
   //if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
}
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_pallet_ack(SOCKET difra_tcp_sd,int true_ack)
{
cmd_scan_ack scan_ack;
int result, reply;
SOCKET usnd_socket = INVALID_SOCKET;

   if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_WR))
      return ELOG(charEHW_Acquire, EHW_Acquire);

try
{
	// saturación de operadores a los dos únicos permitidos.
	reply = (true_ack != 0) ? USND_OK_REPLY : USND_ERR_REPLY;

	// Una vez obtenidos los parámetros mandamos el mensaje al servidor:
	scan_ack.cmd   = _endian32(USND_CMD_SCAN_ACK);
	scan_ack.reply = _endian32(reply);

	if ((result = tcp_send_msg((void *)&scan_ack, sizeof(scan_ack), difra_tcp_sd)) < 0)
	   return RLOG(result);
}
__finally
{
   if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
}

	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_read_32(SOCKET difra_tcp_sd, uint32 pos, uint32 len, uint32 *buffer)
{
int result = 0, i;
cmd_mem cmd;
usnd_header msg_head = USND_MSG_HEADER;
usnd_length msg_len;
usnd_footer msg_foot = USND_MSG_FOOTER;
unsigned short *p;
unsigned int* data;
CTimeout *timeout = NULL;
bool flag;

try
{
   if (buffer == NULL) return result;
	cmd.cmd	= _endian32(USND_CMD_MEM_GET_32);
	cmd.dir	= _endian32(pos);
	cmd.len	= _endian32(len);

   //if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
   //   return ELOG(charEHW_Acquire, EHW_Acquire);

   if (gb_no_hw == 1) return EHW_NONE;

   if ((timeout = new CTimeout(gb_timeout_difra_read_ms, MILISECONDS)) != NULL) timeout->Start();
   flag = false;
   while (!flag)
   {
      if (!flag)
      {
         if ((result = tcp_send_msg((void *)&cmd, sizeof(cmd), difra_tcp_sd)) < 0)
            return RLOG(result);

         if ((result = tcp_recv_msg(rx_buffer, len * sizeof(unsigned int) + 6, difra_tcp_sd)) < 0)
            return RLOG(result);

         if (result > 0)
         {
            p = (unsigned short *)rx_buffer;
            msg_len = _endian16(p[1]);

            if (p[0] != _endian16(USND_MSG_HEADER))
               return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
            if (*((unsigned short*)&rx_buffer[msg_len+4]) != _endian16(USND_MSG_FOOTER)) return -1;

            data = (unsigned int *)&(rx_buffer[4]);

            for(i=0;i<(msg_len/4);i++)
               buffer[i] = ((data[i]&0xff)<<24) | ((data[i]&0xff00)<<8) | ((data[i]&0xff0000)>>8) | ((data[i]>>24)&0xff);
            flag = true;
         }
		 else
         {
            if (timeout != NULL)
            {
               if (timeout->Timeout()) 
                  return ELOG(charEHW_Timeout, EHW_Timeout);
            }
            else flag = true;
         }
      }
   }
}
__finally
{
   if (timeout != NULL) delete timeout;
   //if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_set_HV(SOCKET difra_tcp_sd, char pulses, char save)
{
int result;

	cmd_set_hv cmd;
	cmd.cmd		= _endian32(USND_CMD_SET_HV);
	cmd.pulses	= pulses;
	cmd.save	= save;

try
{
	if ((result = tcp_send_msg((void *)&cmd, sizeof(cmd), difra_tcp_sd)) < 0)
      return RLOG(result);
}
__finally
{
   //if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
}
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_set_encoder_step_table(SOCKET difra_tcp_sd, short *table, unsigned short n_data)
{
    int result;
    cmd_set_encoder_step_table cmd;

    if (n_data == 0) return EHW_NONE;
    if (n_data >= ENCODER_STEP_TABLE_CAPACITY) return ELOG(charEHW_RANGO, EHW_RANGO);
    //int kk = 17 * 16;

    cmd.cmd = _endian32(USND_CMD_SET_ENCODER_STEP_TABLE);
    cmd.n_data = _endian16(n_data);
    for (int i = 0; i < n_data; i++)
        cmd.table[i] = _endian16(table[i]);
    //memcpy(cmd.table, table, n_data * (sizeof(short)));

    if ((result = tcp_send_msg((void*)&cmd, sizeof(cmd), difra_tcp_sd)) < 0)
        return RLOG(result);

    return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int difra_set_encoder_step_table_enabled(SOCKET difra_tcp_sd, unsigned char index_sel, unsigned char encoder_sel, int index_offset, int index_start, int index_end, unsigned long index_interval, unsigned char reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled)
int difra_set_encoder_step_table_enabled(SOCKET difra_tcp_sd, unsigned short index_sel, unsigned short encoder_sel, unsigned long index_offset, unsigned long index_start, unsigned long index_end, unsigned long index_interval, unsigned short reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled)
{
    int result;
    cmd_set_encoder_step_table_enabled cmd;

    //cmd.cmd = _endian32(USND_CMD_SET_ENCODER_STEP_TABLE_ENABLED);
    //cmd.encoder_sel = encoder_sel;
    //cmd.index_sel = index_sel;
    //cmd.index_offset = _endian32(index_offset);
    //cmd.index_start = _endian32(index_start);
    //cmd.index_end = _endian32(index_end);
    //cmd.index_interval = _endian32(index_interval);

    cmd.cmd = _endian32(USND_CMD_SET_ENCODER_STEP_TABLE_ENABLED);
    cmd.encoder_sel = _endian16(encoder_sel);
    cmd.index_sel = _endian16(index_sel);
    cmd.index_offset = _endian32(index_offset);
    cmd.index_start = _endian32(index_start);
    cmd.index_end = _endian32(index_end);
    cmd.index_interval = _endian32(index_interval);
    cmd.reset_encoder_enabled = _endian16(reset_encoder_enabled);
    cmd.filter_encoder_value = _endian32(filter_encoder_value);
    cmd.log_enabled = _endian16(log_enabled);

    if ((result = tcp_send_msg((void*)&cmd, sizeof(cmd), difra_tcp_sd)) < 0)
        return RLOG(result);

    return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_set_encoder_step_table_disabled(SOCKET difra_tcp_sd)
{
    int result;
    usnd_cmd cmd = _endian32(USND_CMD_SET_ENCODER_STEP_TABLE_DISABLED);

    if ((result = tcp_send_msg((void*)&cmd, sizeof(cmd), difra_tcp_sd)) < 0)
        return RLOG(result);

    return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int clear_DDR(SOCKET difra_tcp_sd, short int channel)
{
int result;

	cmd_clear_DDR_t cmd;
	cmd.cmd = _endian32(USND_CMD_CLEAR_DDR);
   cmd.max_wait_cycles = _endian32(MAX_WAIT_CYCLES_DEFAULT);
   cmd.channel = channel;
	if ((result = tcp_send_msg((void *)&cmd, sizeof(cmd), difra_tcp_sd)) < 0)
      return RLOG(result);
	return EHW_NONE;
}

const char *string_state[] = {   "waiting_rearm",
                                 "armed",
                                 "waiting_echo_delay",
                                 "waiting_echo",
                                 "waiting_acq_delay",
                                 "aquiring",
                                 "wait_process",
                                 "wait_t_hold",
                                 "STATE_ERROR"};

//globales por si alguien quiere cambiarlas...
#define TIMEOUT_FIRST_SEC_DEFAULT	0
#define TIMEOUT_FIRST_USEC_DEFAULT	100000//1//500000
static long Timeout_first_sec  = TIMEOUT_FIRST_SEC_DEFAULT;
static long Timeout_first_usec = TIMEOUT_FIRST_USEC_DEFAULT;

#define TIMEOUT_BROKEN_SEC_DEFAULT	0
#define TIMEOUT_BROKEN_USEC_DEFAULT	500000
static long Timeout_packet_broken_sec  = TIMEOUT_BROKEN_SEC_DEFAULT;
static long Timeout_packet_broken_usec = TIMEOUT_BROKEN_USEC_DEFAULT;

#define DISCARD_WO_ACK_DEFAULT	(257/32)	//Número máximo de cajas por palé
static unsigned int Max_discard_wo_ack = DISCARD_WO_ACK_DEFAULT;

int Errores_efectivos=0;
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_udp_flush(SOCKET difra_udp_sd,fd_set* udp_fd_set_p)
{
	struct timeval timeout0;
	int select_retval;

	 timeout0.tv_sec = 0;
    timeout0.tv_usec = 0;

	while(1)
	{
		FD_ZERO(udp_fd_set_p);
		FD_SET(difra_udp_sd, udp_fd_set_p); //Esto hay que hacerlo. Es raro, pero hay que hacerlo en windows.

		select_retval = select((int)difra_udp_sd+1,udp_fd_set_p,NULL,NULL,&timeout0);

		if(select_retval==0)
			break;

		if (select_retval<0)
			ELOG("ERROR vaciando buffer del socket difra_tcp_sd",-1);
			return select_retval;

		if(FD_ISSET(difra_udp_sd,udp_fd_set_p))
			recv(difra_udp_sd, (char *)box_buffer, BOX_BUFFER_SIZE, 0);
		else
			break;
	}
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_pallet_recv_timeout (SOCKET difra_tcp_sd, SOCKET difra_udp_sd, void *buffer, int data_max, bool ack_always)
{
unsigned short* box_temp_p;// , * data16;
int i,bytes_recv;
char* end_buffer;
char* data;
tUDP_Header *p_header;
tUDP_Footer *p_footer;
char packet_error = 0;
static unsigned short id_next=0,id_start;
int data_total=0;
fd_set udp_fd_set;
struct timeval timeout;
 //int select_retval;
unsigned int discarded = 0;
int nack_send = 0,splited=0;
char str_error[250];
int result = 0;
bool headers_on_frame, terminate, flag_error;
T_UDP_Status status;
void* start_buffer = &(((char*)buffer)[0]);

   ack_always = false;
   timeout.tv_sec = TIMEOUT_FIRST_SEC_DEFAULT;
   timeout.tv_usec = TIMEOUT_FIRST_USEC_DEFAULT;

   if (gb_plock_udp != NULL && !gb_plock_udp->Acquire(CS_WR))
	  return ELOG(charEHW_Acquire, EHW_Acquire);

try
{
   status = UDP_FIRST_FRAME;
   terminate = flag_error = false;
   while (!terminate && !flag_error)
   {
	  if ((result = ws_select_rd(&timeout, difra_udp_sd)) < 0) return RLOG(result);
	  if (result == 0) //TIMEOUT
	  {
		 if (status == UDP_FIRST_FRAME) return 0; // No hay datos
		 else
         {
			sprintf(str_error, "ERROR: Tiempo de espera entre cajas sobrepasado, se esperaba %04X", id_next);
            ELOG(str_error, EETH_PALLET_R_PALLET_TIMEOUT);
            //            if (ack_always) difra_pallet_ack(difra_tcp_sd,1);	//ACK a este palé
            //				difra_pallet_ack(difra_tcp_sd,0);//NACK
            return 0;// EETH_PALLET_R_PALLET_TIMEOUT; //SE QUEDÓ EL PALÉ A LA MITAD
		 }
      }
	  if ((bytes_recv = ws_recv((char*)box_buffer, BOX_BUFFER_SIZE, difra_udp_sd)) < 0) return RLOG(result);
      if (bytes_recv == 0) return 0; // No hay datos

      box_temp_p = (unsigned short*)box_buffer;
      end_buffer = box_buffer + bytes_recv;      

      while ((char*)box_temp_p < end_buffer) //bucle analizador de cajas
	  {
         //Búsqueda de HEADER
         for (headers_on_frame = false, i = 0; !headers_on_frame && i < bytes_recv; i++)
            headers_on_frame = (*box_temp_p++ == _endian16(FRAME_HEADER));

		 p_header = (tUDP_Header*)--box_temp_p;
         p_footer = (tUDP_Footer*)(_endian16(p_header->length) + sizeof(tUDP_Header) + (char*)box_temp_p);
         p_header->flags.w = _endian16((unsigned short)p_header->flags.w);

         if (p_footer->footer != _endian16(FRAME_FOOTER))
		 {
            sprintf(str_error, "\r\nError Footer(%X) => Header: Id(%d) - %d [first(%d) - last(%d) - split(%d) - copy(%d) - flush(%d) - mem_error(%d)]",
               p_footer->footer,
			   _endian16(p_header->id),
			   _endian16(p_header->length),
			   p_header->flags.bit.first,
			   p_header->flags.bit.last,
               p_header->flags.bit.split,
               p_header->flags.bit.copy,
               p_header->flags.bit.flush,
               p_header->flags.bit.mem_error);
            if (ack_always) difra_pallet_ack(difra_tcp_sd, 1);	//ACK a este palé
            flag_error = terminate = true;
			return ELOG(str_error, -1);
         }
         if (p_header->flags.bit.flush)
         {
            sprintf(str_error, "\r\nUDP Flush(%X) => Header: Id(%d) - %d [first(%d) - last(%d) - split(%d) - copy(%d) - flush(%d) - mem_error(%d)]",
               p_footer->footer,
               _endian16(p_header->id),
               _endian16(p_header->length),
               p_header->flags.bit.first,
			   p_header->flags.bit.last,
               p_header->flags.bit.split,
               p_header->flags.bit.copy,
               p_header->flags.bit.flush,
               p_header->flags.bit.mem_error);
            ELOG(str_error, -1);
            difra_udp_flush(difra_udp_sd, &udp_fd_set);
            if (ack_always) difra_pallet_ack(difra_tcp_sd, 1);	//ACK a este palé
            return EETH_PALLET_R_FLUSH;
         }

         switch (status)
         {
		 case UDP_FIRST_FRAME:
            if (p_header->flags.bit.first)
			{
			   id_start = _endian16(p_header->id);
               id_next = id_start + 1;
               status = UDP_NEXT_FRAME;
            }
            else
            {
               sprintf(str_error, "\r\nError First Block => Header: Id(%d) - %d [first(%d) - last(%d) - split(%d) - copy(%d) - flush(%d) - mem_error(%d)]",
				  _endian16(p_header->id),
                  _endian16(p_header->length),
                  p_header->flags.bit.first,
                  p_header->flags.bit.last,
                  p_header->flags.bit.split,
                  p_header->flags.bit.copy,
                  p_header->flags.bit.flush,
                  p_header->flags.bit.mem_error);
			   //result = ELOG(str_error, -1);
			   flag_error = terminate = true;
			   if (ack_always) difra_pallet_ack(difra_tcp_sd, 1);	//ACK a este palé
				return ELOG(str_error, -1);
            }
            break;

		 case UDP_NEXT_FRAME:
			if (p_header->flags.bit.first)
			{
			   sprintf(str_error, "\r\nError Next Frame First - Id Block (%d) Start Block (%d) => Header: Id(%d) - %d [first(%d) - last(%d) - split(%d) - copy(%d) - flush(%d) - mem_error(%d)]",
				  id_next,
				  id_start,
				  _endian16(p_header->id),
				  _endian16(p_header->length),
				  p_header->flags.bit.first,
				  p_header->flags.bit.last,
				  p_header->flags.bit.split,
				  p_header->flags.bit.copy,
				  p_header->flags.bit.flush,
				  p_header->flags.bit.mem_error);
			   ELOG(str_error, -1);
			   id_start = _endian16(p_header->id);
			   id_next = id_start + 1;
            buffer = start_buffer;
			   status = UDP_NEXT_FRAME;
			}
            else if (p_header->id == _endian16(id_next)) id_next++;
			else
			{
			   sprintf(str_error, "\r\nError Next Id Block (%d) Start Block (%d) => Header: Id(%d) - %d [first(%d) - last(%d) - split(%d) - copy(%d) - flush(%d) - mem_error(%d)]",
				  id_next,
				  id_start,
				  _endian16(p_header->id),
				  _endian16(p_header->length),
				  p_header->flags.bit.first,
				  p_header->flags.bit.last,
				  p_header->flags.bit.split,
				  p_header->flags.bit.copy,
				  p_header->flags.bit.flush,
				  p_header->flags.bit.mem_error);
			   ELOG(str_error, -1);

			   //p_header->flags.bit.last = 1;
			   //id_next++;

			   if (ack_always) difra_pallet_ack(difra_tcp_sd, 1);	//ACK a este palé
			   flag_error = terminate = true;
			   return ELOG(str_error, -1);
			}
			break;
		 }

		 if (!flag_error)
		 {
			// Copia los datos recibidos en el buffer
			data = (char*)&(p_header[1]); //Los datos están después del header
			data_total += _endian16(p_header->length);
			if (data_total > data_max)
			{
			   ELOG("ERROR: Tamaño insuficiente de buffer.", -1);
			   if (ack_always) difra_pallet_ack(difra_tcp_sd, 1);	//ACK a este palé
			   else difra_pallet_ack(difra_tcp_sd, 0);
			   return EETH_PALLET_R_NO_MEM_IN_BUFFER;
			}
			memcpy(buffer, data, _endian16(p_header->length));	// Se copian los datos

			buffer = &(((char*)buffer)[_endian16(p_header->length)]);		// Se avanza el puntero

			if (p_header->flags.bit.last)
			{
			   //Llegados hasta aquí el paquete es bueno.
			   difra_pallet_ack(difra_tcp_sd, 1);	//ACK a este palé
			   //any_error = 0;
			   result = data_total;					//¡¡Se ha conseguido meter todo el palé en memoria!!
			   terminate = true;
			}

			//Volvemos a empezar
			box_temp_p = (unsigned short*)(((char*)p_footer) + sizeof(tUDP_Footer)); //Todo ha ido bien, seguimos analizando el paquete

			if ((char*)box_temp_p < end_buffer)
			{
			   ELOG("mas de un paquete", -1);
			}
		 }
	  }
	  //Se cambia el tiempo máximo en el que se considera como un envío cortado
	  timeout.tv_sec  = TIMEOUT_BROKEN_SEC_DEFAULT;
	  timeout.tv_usec = TIMEOUT_BROKEN_USEC_DEFAULT;

//#if defined(_MSC_VER)
//			System::Threading::Thread::Sleep(200);
//			  std::this_thread::sleep_for(std::chrono::milliseconds(100));
//#else
//			//wake->WaitFor(1);
//			Sleep(1);
//#endif
   }
}
__finally
{
   if (gb_plock_udp != NULL) gb_plock_udp->Release();
}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int udp_recv (SOCKET difra_tcp_sd, SOCKET difra_udp_sd, vector<unsigned short> &buffer)
{
unsigned short *box_temp_p;
int i,bytes_recv;
char* data;
tUDP_Header *p_header=NULL;
int n_data=0;
struct timeval timeout;
int result;

   timeout.tv_sec = Timeout_first_sec;
   timeout.tv_usec = Timeout_first_usec;

   if ((result = ws_select_rd(&timeout, difra_udp_sd)) < 0) return RLOG(result);
   if (result == 0) return 0; // No hay datos

   if ((bytes_recv = ws_recv((char *)box_buffer, BOX_BUFFER_SIZE, difra_udp_sd)) < 0)
      return RLOG(result);

   if (bytes_recv == 0) return 0; // No hay datos

   box_temp_p = (unsigned short*)box_buffer;

   // Búsqueda de HEADER
   for (i=0; i<bytes_recv; i++)
      if (*box_temp_p++ == _endian16(FRAME_HEADER))
         break;

   p_header = (tUDP_Header*)--box_temp_p;
   p_header->flags.w = _endian16((unsigned short)p_header->flags.w);

   data = (char*)&(p_header[1]); //Los datos están después del header

   n_data = _endian16(p_header->length) / 2;
   if (n_data != buffer.size()) buffer.resize(n_data);
   memcpy(&buffer[0], data, n_data * 2);	// Se copian los datos

   if ((result = tcp_send_ack(difra_tcp_sd)) < 0) return RLOG(result);


//   difra_pallet_ack(difra_tcp_sd,1);	//ACK a este palé

//cmd_scan_ack scan_ack;
//
//	// Una vez obtenidos los parámetros mandamos el mensaje al servidor:
//	scan_ack.cmd   = _endian32(USND_CMD_SCAN_ACK);
//	scan_ack.reply = _endian32(USND_OK_REPLY);
//
//	if ((result = tcp_send_msg((void *)&scan_ack, sizeof(scan_ack), difra_tcp_sd)) < 0)
//	   return RLOG(result);

   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short round16u (float data)
{
int data_int;
short int result;
int max_value = 0xFFFF;//numeric_limits<unsigned short>::max();

	if (data < 0) return 0;
	if (data - (int)data > 0.5)
		data_int = (int)(data + 1);
	else
		data_int = (int)data;
   if (data_int > max_value) data_int = max_value;
   result = (unsigned short)data_int;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int udp_deco (vector<unsigned short> &buffer, T_UDPData *data)
{
int i, n_buffer_data;
uint16 ibuf, trm_f_redu, trm_n_samples, n_samples;
int32 data_low, data_high;

   n_buffer_data = (int)buffer.size();
   if (n_buffer_data == 0) return -1;
   ibuf = 0;

   // 1. HEADER
   if (buffer[ibuf] != (uint16)UDP_DATA_HEADER) return -1;
   ibuf++;

   // 2. Numero de muestras programadas
   if (ibuf >= n_buffer_data) return -1;
   trm_n_samples = buffer[ibuf];
   ibuf++;

   // 3. CTRL
   if (ibuf >= n_buffer_data) return -1;

   // Factor de reduccion
   trm_f_redu = buffer[ibuf] & 0xFF;
   if (trm_f_redu >= 2) n_samples = round16u((float)trm_n_samples / (float)(trm_f_redu+1.) + (float)0.5) * 2;
   else n_samples = trm_n_samples;
   data->control = buffer[ibuf];
   ibuf++;

   // 4. Palabra de error de disparo
   if (ibuf >= n_buffer_data) return -1;
   data->trigger_error = buffer[ibuf];
   ibuf++;

   // 5. A-Scan
   if (ibuf + n_samples >= n_buffer_data) return -1;
   data->ascan.resize(n_samples);
   data->n_samples = n_samples;

   for (i=0; i<n_samples; i++)
      data->ascan[i] = buffer[ibuf+i];
   ibuf += n_samples;

   // 6. Encoders
   for (i=0; i<UDP_DATA_N_ENCODERS; i++)
   {
      if (ibuf >= n_buffer_data) return -1;
      data_low = buffer[ibuf];
      ibuf++;

      if (ibuf >= n_buffer_data) return -1;
      data_high = buffer[ibuf];
      ibuf++;

      data->encoder[i] = (data_high << 16) | data_low;
   }

   // 7. Puertas
   for (i=0; i<UDP_DATA_N_GATES; i++)
   {
      if (ibuf >= n_buffer_data) return -1;
      data->hw_gate_peak[i] = buffer[ibuf];
      ibuf++;

      if (ibuf >= n_buffer_data) return -1;
      data->hw_gate_peak_pos[i] = buffer[ibuf];
      ibuf++;

      if (ibuf >= n_buffer_data) return -1;
      data->hw_gate_start[i] = buffer[ibuf];
      ibuf++;
   }

   // 8. Alarmas
   if (ibuf >= n_buffer_data) return -1;
   data->alarm = 0;
   for (i=0; i<UDP_DATA_N_GATES; i++)
   {
      switch(i)
      {
      case 0:
         data->alarm |= buffer[ibuf] & 0x0001;
         break;
      case 1:
         data->alarm |= buffer[ibuf] & 0x0002;
         break;
      case 2:
         data->alarm |= buffer[ibuf] & 0x0004;
         break;
      }
   }
   ibuf++;

   // 9. Time Stamp
   if (ibuf >= n_buffer_data) return -1;
   data_low = buffer[ibuf];
   ibuf++;

   if (ibuf >= n_buffer_data) return -1;
   data_high = buffer[ibuf];
   ibuf++;

   data->time_stamp = (data_high << 16) | data_low;

   // 10. Temperatura
   if (ibuf >= n_buffer_data) return -1;
   data->temperature = buffer[ibuf];
   ibuf++;

   // 11. Contador de tramas
   if (ibuf >= n_buffer_data) return -1;
   data_low = buffer[ibuf];
   ibuf++;

   if (ibuf >= n_buffer_data) return -1;
   data_high = buffer[ibuf];
   ibuf++;

   data->acq_counter = (data_high << 16) | data_low;

   // 12. Numero total de datos de la trama
   if (ibuf >= n_buffer_data) return -1;
   ibuf++;

   // 11. Contador de eventos de disparo
   if (ibuf >= n_buffer_data) return -1;
   data_low = buffer[ibuf];
   ibuf++;

   if (ibuf >= n_buffer_data) return -1;
   data_high = buffer[ibuf];
   ibuf++;

   data->trg_counter = (data_high << 16) | data_low;

   // Tamaño libre de la memoria: data * 2^16 Bytes (48 MB)
   if (ibuf >= n_buffer_data) return -1;
   data->free_memory = buffer[ibuf];
   ibuf++;

   // FOOTER
   if (ibuf >= n_buffer_data) return -1;
   if (buffer[ibuf] != (uint16)UDP_DATA_FOOTER) return -1;
   ibuf++;

	return ibuf;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_get_net_param(SOCKET difra_tcp_sd, struct network_parameters_s *p_net_params)
{
int n_data_recv, idx_data_recv, n_data, timeout_ms = 3000;
CTimeout *timeout = NULL;
bool flag;
int result;
cmd_mem cmd;
usnd_header msg_head = USND_MSG_HEADER;
usnd_length msg_len;
usnd_footer msg_foot = USND_MSG_FOOTER;
unsigned short *p;

   if (gb_no_hw) return EHW_NONE;
   try
   {
      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_WR)) return ELOG(charEHW_Acquire, EHW_Acquire);

   	cmd.cmd	= _endian32(USND_CMD_GET_NET_PARAM);
	   if ((result = tcp_send_msg((void *)&cmd, sizeof(cmd), difra_tcp_sd)) < 0) return RLOG(result);

      if ((timeout = new CTimeout(timeout_ms, MILISECONDS)) != NULL) timeout->Start();

      n_data = sizeof(struct network_parameters_s) + 8;
      idx_data_recv = 0;
      flag = false;
      while (!flag)
      {
      	if ((n_data_recv = tcp_recv(rx_buffer, n_data, difra_tcp_sd)) < 0) return RLOG(n_data_recv);
         if (n_data_recv == 0 && idx_data_recv > 0) flag = true;
         else
         {
            idx_data_recv += n_data_recv;
            if (timeout != NULL) flag = timeout->Timeout();
            else flag = true;
         }
      }

      if (idx_data_recv == n_data)
      {
         p = (unsigned short *)rx_buffer;
         msg_len = _endian16(p[1]);
         if (p[0] != _endian16(USND_MSG_HEADER)) return -1;
         if (*((unsigned short*)&rx_buffer[msg_len+4]) != _endian16(USND_MSG_FOOTER)) return -2;
         memcpy(p_net_params,&(rx_buffer[4]),sizeof(struct network_parameters_s));
         endian_net_params(p_net_params);
      }
   }
   __finally
   {
      if (timeout != NULL) delete timeout;
      if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
   }
   return idx_data_recv;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void endian_net_params(struct network_parameters_s *p_net_params)
{
	p_net_params->tcp_port				= _endian16(p_net_params->tcp_port);
	p_net_params->remote_udp_port		= _endian16(p_net_params->remote_udp_port);
	p_net_params->trace_threshold		= _endian16(p_net_params->trace_threshold);
	p_net_params->conf_id            = _endian16(p_net_params->conf_id);

	p_net_params->box_size				= _endian32(p_net_params->box_size);
	p_net_params->pallet_size			= _endian32(p_net_params->pallet_size);
	p_net_params->ack_timeout_base	= _endian32(p_net_params->ack_timeout_base);
	p_net_params->ack_timeout_cycles	= _endian32(p_net_params->ack_timeout_cycles);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_set_net_param(SOCKET difra_tcp_sd,struct network_parameters_s *p_net_params)
{
int result;
cmd_set_net_param_t cmd;

   cmd.cmd = _endian32(USND_CMD_SET_NET_PARAM);
   cmd.network_parameters = *p_net_params;
   endian_net_params(&(cmd.network_parameters));

   if ((result = tcp_send_msg((void *)&cmd, sizeof(cmd), difra_tcp_sd)) < 0)
      return RLOG(result);

   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_str_net_param(SOCKET difra_tcp_sd)
{
int result;
cmd_set_net_param cmd;

	cmd.cmd = _endian32(USND_CMD_STR_NET_PARAM);
	if ((result = tcp_send_msg((void *)&cmd, sizeof(cmd), difra_tcp_sd)) < 0)
      return RLOG(result);
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_trigger_state(SOCKET difra_tcp_sd)
{
int result;
usnd_cmd cmd = _endian32(USND_CMD_TRIGGER_STATE);

	if ((result = tcp_send_msg((void *)&cmd, sizeof(cmd), difra_tcp_sd)) < 0)
      return RLOG(result);

	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_flash_user_data_str (  SOCKET difra_tcp_sd,
                                 unsigned int offset8,
                                 unsigned int data_len_word16,
                                 void *ptr)
{
char * datos_flash;
int data_len;
cmd_flash_user_data_str *cmd;
usnd_msg *msg;
int bytes, ret, trial;
usnd_ack ack;

   data_len = data_len_word16 * 2 + sizeof(cmd_flash_user_data_str);

   msg = (usnd_msg *) tx_buffer;
   msg->header = _endian16(USND_MSG_HEADER);
   msg->data_len = _endian16(data_len);

   cmd = (cmd_flash_user_data_str*)&(msg->data);
   cmd->cmd = _endian32(USND_CMD_FLASH_USER_STR);
   cmd->offset8 = _endian32(offset8);
   cmd->data_len_word16 = _endian32(data_len_word16);
   datos_flash = msg->data + sizeof(cmd_flash_user_data_str);
   memcpy(datos_flash, ptr, data_len_word16 * 2);

   *((usnd_footer *) &msg->data[data_len]) = _endian16(USND_MSG_FOOTER);
   bytes = sizeof(usnd_header) + sizeof(usnd_length) + data_len + sizeof(usnd_footer);

   if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_WR))
      return ELOG(charEHW_Acquire, EHW_Acquire);
try
{
   // Espero el ack del servidor:
   trial = 0;
   do
   {
//      if ((result = tcp_send_msg((void *)cmd, sizeof(cmd), difra_tcp_sd)) < 0)
//         return RLOG(result);

      ret = send(difra_tcp_sd, tx_buffer, bytes, 0);
      ack = USND_ACK_OK;
      if (ack < 0)
         return -1;
      else if (ack == RECV_TIMEOUT){
      if (trial++ > 5)
      {
         //printf("ACK timeout error\n");
         return -1;
      }
      }
      else if (ack == USND_ACK_OK)
      {
         ; //printf("   ACK OK\n");
      }
      else if (ack == USND_ACK_ERROR)
      {
         ; //printf("   ACK error\n");
      }
   }
   while (ack != USND_ACK_OK);
}
__finally
{
   if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
}
   return ret;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int difra_flash_user_data_get (  SOCKET difra_tcp_sd,
                                 unsigned int offset8,
                                 unsigned int data_len_word16,
                                 void *ptr)
{
int n_data_recv, idx_data_recv, n_data, timeout_ms = 3000;
CTimeout *timeout = NULL;
bool flag;
int result;
cmd_flash_user_data_get cmd;
usnd_header msg_head = USND_MSG_HEADER;
usnd_length msg_len;
usnd_footer msg_foot = USND_MSG_FOOTER;
unsigned short *p;

   if (gb_no_hw) return EHW_NONE;
   try
   {
      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_WR)) return ELOG(charEHW_Acquire, EHW_Acquire);

   	cmd.cmd	= _endian32(USND_CMD_FLASH_USER_GET);
	   cmd.data_len_word16 =  _endian32(data_len_word16);
   	cmd.offset8 = _endian32(offset8);
	   if ((result = tcp_send_msg((void *)&cmd, sizeof(cmd), difra_tcp_sd)) < 0) return RLOG(result);

      if ((timeout = new CTimeout(timeout_ms, MILISECONDS)) != NULL) timeout->Start();
      n_data = data_len_word16 * 2 + 6;
      idx_data_recv = 0;
      flag = false;
      while (!flag)
      {
      	if ((n_data_recv = tcp_recv(rx_buffer, n_data, difra_tcp_sd)) < 0) return RLOG(n_data_recv);
         if (n_data_recv == 0 && idx_data_recv > 0) flag = true;
         else
         {
            idx_data_recv += n_data_recv;
            if (timeout != NULL) flag = timeout->Timeout();
            else flag = true;
         }
      }

      if (idx_data_recv == n_data)
      {
         p = (unsigned short *)rx_buffer;
         msg_len = _endian16(p[1]);
         if (p[0] != _endian16(USND_MSG_HEADER)) return -1;
         if (*((unsigned short*)&rx_buffer[msg_len+4]) != _endian16(USND_MSG_FOOTER)) return -2;
         memcpy(ptr,&(rx_buffer[4]),data_len_word16*2);
      }
   }
   __finally
   {
      if (timeout != NULL) delete timeout;
      if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
   }
   return idx_data_recv;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ws_send_msg(void *data, int data_len, SOCKET socket_id)
{
usnd_msg *msg;
int result, n_bytes;

   msg = (usnd_msg *) gb_send_buffer;
   msg->header = _endian16(USND_MSG_HEADER);
   msg->data_len = _endian16(data_len);
   memcpy(msg->data, data, data_len);
   *((usnd_footer *) &msg->data[data_len]) = _endian16(USND_MSG_FOOTER);
   n_bytes = sizeof(usnd_header) + sizeof(usnd_length) + data_len + sizeof(usnd_footer);

   if ((result = ws_send(gb_send_buffer, n_bytes, socket_id)) < 0)
      return RLOG(result);
   return result;
}



/* Caller owns the TCP critical section for the complete transaction. */
static unsigned long ddr_be32(const unsigned char *p)
{
    return ((unsigned long)p[0]<<24) | ((unsigned long)p[1]<<16) |
           ((unsigned long)p[2]<<8) | p[3];
}

static int ddr_status(SOCKET sd, DWORD started, DWORD limit, unsigned long *state)
{
    unsigned long command = _endian32(USND_CMD_DDR_CLEAR_STATUS);
    unsigned char reply[22];
    unsigned int offset = 0;
    int result;
    DWORD elapsed, left;
    timeval wait;
    if ((DWORD)(GetTickCount()-started) >= limit)
        return ELOG("DDR_CLEAR: timeout", EHW_Timeout);
    if ((result=tcp_send_msg(&command,4,sd)) < 0) return RLOG(result);
    while (offset < sizeof(reply)) {
        elapsed = (DWORD)(GetTickCount()-started);
        if (elapsed >= limit) return ELOG("DDR_CLEAR: timeout", EHW_Timeout);
        left=limit-elapsed; wait.tv_sec=left/1000; wait.tv_usec=(left%1000)*1000;
        result=ws_select_rd(&wait,sd);
        if (result<0) return RLOG(result);
        if (result==0) return ELOG("DDR_CLEAR: no status reply",EHW_Timeout);
        result=ws_recv((char *)reply+offset,sizeof(reply)-offset,sd);
        if (result<0) return RLOG(result);
        if (result==0) return ELOG("DDR_CLEAR: disconnected",EHW_TCP_CONNECT);
        offset+=(unsigned int)result;
    }
    if (reply[0]!=0x12 || reply[1]!=0x34 || reply[2]!=0 || reply[3]!=16 ||
        reply[20]!=0x43 || reply[21]!=0x21 || ddr_be32(reply+4)!=0x44445231UL)
        return ELOG("DDR_CLEAR: unsupported or invalid status",EHW_DataInconsistency);
    state[0]=ddr_be32(reply+8); state[1]=ddr_be32(reply+12); state[2]=ddr_be32(reply+16);
    if (state[2]>1) return ELOG("DDR_CLEAR: invalid pending flag",EHW_DataInconsistency);
    return EHW_NONE;
}

int clear_DDR_confirmed(SOCKET sd, short int channel)
{
    DWORD started=GetTickCount();
    const DWORD limit=6000;
    unsigned long state[3],target;
    int result;
    if (gb_no_hw==1) return EHW_NONE;
    /* Finish an older asynchronous clear before assigning our next generation. */
    do {
        result=ddr_status(sd,started,limit,state);
        if (result<0) goto failed;
        if (state[0]==state[1] && state[2]==0) break;
        Sleep(10);
    } while (true);
    target=(state[0]+1UL)&0xffffffffUL;
    result=clear_DDR(sd,channel);
    if (result<0) goto failed;
    do {
        result=ddr_status(sd,started,limit,state);
        if (result<0) goto failed;
        if (state[0]!=target) {
            result=ELOG("DDR_CLEAR: request generation mismatch",EHW_DataInconsistency);
            goto failed;
        }
        if (state[1]==target && state[2]==0) return EHW_NONE;
        Sleep(10);
    } while (true);
failed:
    /* Do not let a late status reply become the answer to an unrelated read. */
    shutdown(sd,SD_BOTH);
    return RLOG(result);
}
