// -----------------------------------------------------------------------------
/**
@file protocol.c

@brief Este archivo contiene la implementación de las funciones de la clase \c FL_Aperture.<br>

Esta clase tienen la funcionalidad necesaria para definir las aperturas que componen
un barrido.

@author (rg) Ricardo González

<pre>
MODIFICATION HISTORY:

Ver   Who  Date       Changes
----- ---- ---------- -----------------------------------------------------------
1.00a (rg) 16/01/2017 First release
</pre>
*/

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

//#include "ur_reg.h"
#include "ur_protocol.h"
#include "ur_error_code.h"
#include "log.h"
//#include "ur_api_tcp.h"
#include "ctimer.h"
#include "utils.h"
#include "winsock_api.h"
#include "urlib.h"
#include "tad.h"
#include "eth.h"
#include "ur_global.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

AnsiString gb_ur_file_log_protocol = "";
int gb_ur_log_protocol_enabled = 0;
bool gb_ur_load_config_enabled = true;
int gb_ur_timeout_ms = 5000; //ms
int gb_ur_connect_timeout = 3;
vector<T_URobot_Answer> gb_ur_answer;
SOCKET gb_ur_socket = INVALID_SOCKET;
char *gb_ur_buffer_receiver = NULL;
unsigned long gb_ur_buffer_receiver_size = 0;
int gb_ur_delay_play_ms = 500;

//bool gb_ur_ethernet_connected = false;
//int gb_ur_tcp_port = 29999;
//char gb_ur_tcp_ip[255] = "XXX.XXX.XXX.XXX";

// _____________________________________________________________________________
// ------ I M P L E M E N T A C I O N   D E   L A S   F U N C I O N E S
// =============================================================================

int URProtocol_ReConnect(void)
{
int result;
struct sockaddr local_addr;

   if (!gb_ur_no_hw)
   {
      if ((result = tcp_connect(gb_ur_tcp_ip, gb_ur_tcp_port, gb_ur_connect_timeout, &gb_ur_socket, &local_addr)) < 0)
         return RLOG(result);
   }
   gb_ur_ethernet_connected = true;
   return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int URProtocol_Open(char *tcp_ip, int tcp_port)
{
T_URobot_Answer ans;

int result;
AnsiString str;
struct sockaddr local_addr;

   if (tcp_ip == NULL) return ELOG(charEUR_Parameter, EUR_Parameter);
   if (tcp_port < 0) return ELOG(charEUR_Parameter, EUR_Parameter);

   sprintf(gb_ur_msg_progress_open_sys, "Connecting UCI '%s:%d...", tcp_ip, tcp_port);
   if (!gb_ur_no_hw)
   {
      if ((result = tcp_connect(tcp_ip, tcp_port, gb_ur_connect_timeout, &gb_ur_socket, &local_addr)) < 0)
         return RLOG(result);
   }
   gb_ur_ethernet_connected = true;
   gb_ur_progress_open_sys++;

   strcpy(gb_ur_tcp_ip, tcp_ip);
   gb_ur_tcp_port = tcp_port;

   if (gb_ur_buffer_receiver != NULL) free(gb_ur_buffer_receiver);

   if ((gb_ur_buffer_receiver = (char *)malloc(UR_SIZE_BUFFER)) == NULL)
      return ELOG(charEUR_NoMemory, EUR_NoMemory);
   gb_ur_buffer_receiver_size = UR_SIZE_BUFFER;

//   if (gb_ur_buffer_receiver_size > 0)
//   {
//   	if (gb_ur_buffer_receiver == NULL)
//      {
//   	   if ((gb_ur_buffer_receiver = (char *)malloc(gb_ur_buffer_receiver_size)) == NULL)
//   		   {ELOG(charEUR_NoMemory, EUR_NoMemory);}
//         gb_ur_buffer_receiver_size = UR_SIZE_BUFFER;
//      }
//   }
//   else
//   {
//	   if (gb_ur_buffer_receiver != NULL) free(gb_ur_buffer_receiver);
//      gb_ur_buffer_receiver = NULL;
//      gb_ur_buffer_receiver_size = 0;
//   }

   gb_ur_answer.clear();
   
   // CMD_WR_LOAD
   //ans.str = ToUpper("Loading program: ");
//   ans.str = ToUpper("Loading program: play");
//   ans.id = URobot_LOAD;
//   gb_ur_answer.push_back(ans);

   // CMD_WR_PLAY
   ans.str = ToUpper("Starting program\n");
   ans.id = URobot_PLAY_OK;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Failed to execute: play\n");
   ans.id = URobot_PLAY_FAIL;
   gb_ur_answer.push_back(ans);

   // CMD_WR_STOP
   ans.str = ToUpper("Stopped\n");
   ans.id = URobot_STOP_OK;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Failed to execute: stop\n");
   ans.id = URobot_STOP_FAIL;
   gb_ur_answer.push_back(ans);

   // CMD_WR_PAUSE
   ans.str = ToUpper("Pausing program\n");
   ans.id = URobot_PAUSE_OK;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Failed to execute: pause\n");
   ans.id = URobot_PAUSE_FAIL;
   gb_ur_answer.push_back(ans);

   // CMD_WR_QUIT
   ans.str = ToUpper("Disconnected\n");
   ans.id = URobot_QUIT;
   gb_ur_answer.push_back(ans);

   // CMD_WR_SHUTDOWN
   ans.str = ToUpper("Shutting down\n");
   ans.id = URobot_SHUTDOWN;
   gb_ur_answer.push_back(ans);

   // CMD_RD_RUNNING
   ans.str = ToUpper("Program running: True\n");
   ans.id = URobot_RUNNING_TRUE;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Program running: False\n");
   ans.id = URobot_RUNNING_FALSE;
   gb_ur_answer.push_back(ans);

   // CMD_RD_ROBOTMODE
   ans.str = ToUpper("Robotmode: NO CONTROLLER\n");
   ans.id = URobot_ROBOTMODE_NO_CONTROLLER;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Robotmode: DISCONNECTED\n");
   ans.id = URobot_ROBOTMODE_DISCONNECTED;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Robotmode: CONFIRM_SAFETY\n");
   ans.id = URobot_ROBOTMODE_CONFIRM_SAFETY;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Robotmode: BOOTING\n");
   ans.id = URobot_ROBOTMODE_BOOTING;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Robotmode: POWER_OFF\n");
   ans.id = URobot_ROBOTMODE_POWER_OFF;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Robotmode: POWER_ON\n");
   ans.id = URobot_ROBOTMODE_POWER_ON;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Robotmode: IDLE\n");
   ans.id = URobot_ROBOTMODE_IDLE;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Robotmode: BACKDRIVE\n");
   ans.id = URobot_ROBOTMODE_BACKDRIVE;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Robotmode: RUNNING\n");
   ans.id = URobot_ROBOTMODE_RUNNING;
   gb_ur_answer.push_back(ans);

   // CMD_RD_PROGRAMSTATE
   ans.str = ToUpper("STOPPED\n");
   ans.id = URobot_PROGRAMSTATE_STOPPED;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("PLAYING\n");
   ans.id = URobot_PROGRAMSTATE_PLAYING;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("PAUSED\n");
   ans.id = URobot_PROGRAMSTATE_PAUSED;
   gb_ur_answer.push_back(ans);

   // CMD_WR_POWER_ON
   ans.str = ToUpper("Powering on\n");
   ans.id = URobot_POWER_ON;
   gb_ur_answer.push_back(ans);

   // CMD_WR_POWER_OFF
   ans.str = ToUpper("Powering off\n");
   ans.id = URobot_POWER_OFF;
   gb_ur_answer.push_back(ans);

   // CMD_WR_BRAKE_RELEASE
   ans.str = ToUpper("Brake releasing\n");
   ans.id = URobot_BRAKE_RELEASE;
   gb_ur_answer.push_back(ans);

   // CMD_RD_SAFETYMODE
   ans.str = ToUpper("Safetymode: NORMAL\n");
   ans.id = URobot_SAFETYMODE_NORMAL;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Safetymode: REDUCED\n");
   ans.id = URobot_SAFETYMODE_REDUCED;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Safetymode: PROTECTIVE_STOP\n");
   ans.id = URobot_SAFETYMODE_PROTECTIVE_STOP;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Safetymode: RECOVERY\n");
   ans.id = URobot_SAFETYMODE_RECOVERY;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Safetymode: SAFEGUARD_STOP\n");
   ans.id = URobot_SAFETYMODE_SAFEGUARD_STOP;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Safetymode: SYSTEM_EMERGENCY_STOP\n");
   ans.id = URobot_SAFETYMODE_SYSTEM_EMERGENCY_STOP;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Safetymode: ROBOT_EMERGENCY_STOP\n");
   ans.id = URobot_SAFETYMODE_ROBOT_EMERGENCY_STOP;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Safetymode: VIOLATION\n");
   ans.id = URobot_SAFETYMODE_VIOLATION;
   gb_ur_answer.push_back(ans);

   ans.str = ToUpper("Safetymode: FAULT\n");
   ans.id = URobot_SAFETYMODE_FAULT;
   gb_ur_answer.push_back(ans);

   // CMD_WR_UNLOCK_PROTECTIVE_STOP
   ans.str = ToUpper("Protective stop releasing\n");
   ans.id = URobot_UNLOCK_PROTECTIVE_STOP;
   gb_ur_answer.push_back(ans);

   // CMD_WR_CLOSE_SAFETY_POPUP
   ans.str = ToUpper("closing safety popup\n");
   ans.id = URobot_CLOSE_SAFETY_POPUP;
   gb_ur_answer.push_back(ans);
   return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void URProtocol_Close(void)
{
	if (gb_ur_buffer_receiver != NULL) free(gb_ur_buffer_receiver);
   gb_ur_buffer_receiver = NULL;
   gb_ur_buffer_receiver_size = 0;
   if (gb_ur_socket != INVALID_SOCKET) tcp_close(gb_ur_socket);
   gb_ur_socket = INVALID_SOCKET;
//   WSACleanup();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void URProtocol_Clear(void)
{
   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int URProtocol_DecodeAnswer(T_URobot_Answer *data)
{
int result = -1, i, idx_ans = -1;
bool flag;

   gb_ur_last_answer = ToUpper(AnsiString(gb_ur_buffer_receiver));
   for (flag=false, i=0; !flag && i<gb_ur_answer.size(); i++)
   {
      if (gb_ur_last_answer == gb_ur_answer[i].str)
      {
         result = gb_ur_answer[i].id;
         idx_ans = i;
         flag = true;
      }
   }
   if (data != NULL && flag && idx_ans >= 0) data = &gb_ur_answer[idx_ans];
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int URProtocol_Receive (int timeout_ms)
{
int n_data_recv, idx_data_recv;
CTimeout *timeout = NULL;
bool flag;

   if (gb_ur_no_hw) return EUR_NONE;
   if (gb_ur_buffer_receiver == NULL || gb_ur_buffer_receiver_size == 0)
      return ELOG(charEUR_DataInconsistency, EUR_DataInconsistency);

   if ((timeout = new CTimeout(timeout_ms, MILISECONDS)) != NULL)
      timeout->Start();
   try
   {
      idx_data_recv = 0;
      flag = false;
      while (!flag)
      {
         if ((n_data_recv = tcp_recv (gb_ur_buffer_receiver, gb_ur_buffer_receiver_size, gb_ur_socket)) < 0)
            return RLOG(n_data_recv);
         if (n_data_recv == 0 && idx_data_recv > 0) flag = true;
         else
         {
            idx_data_recv += n_data_recv;
            if (timeout != NULL) flag = timeout->Timeout();
            else flag = true;
         }
      }
   }
   __finally
   {
      if (timeout != NULL) delete timeout;
   }
   return idx_data_recv;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int URProtocol_SendCommand (char *data, int n_data)
{
int result;

   if (gb_ur_no_hw) return EUR_NONE;

   if ((result = ws_send (data, n_data, gb_ur_socket)) < 0)
      return RLOG(result);
   return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int URProtocol_WR (AnsiString command)
{
int result;

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return EUR_NONE;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_WR... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_WR Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR Reading... OK");

   return EUR_NONE;//URProtocol_DecodeAnswer(ToUpper(AnsiString(buffer_receiver)));
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
void LOGProtocol(char *msg)
{
FILE *fd = NULL;
char mode[5];
int print_time = 0;
time_t t;

   if (!gb_ur_log_protocol_enabled) return;
   if (msg != NULL)
   {
      if (gb_ur_file_log_protocol == "")
      {
         if (gb_log_file_path == "") gb_ur_file_log_protocol = "log_protocol.txt";
         else gb_ur_file_log_protocol = gb_log_file_path + "\\log_protocol.txt";
         strcpy(mode,"wt");
         print_time = 1;
      }
      else strcpy(mode,"at");
      if ((fd = fopen (gb_ur_file_log_protocol.c_str(), mode)) != NULL)
      {
			if (print_time)
         {
            time(&t);
            fprintf (fd, "\r\n%s", ctime(&t));
         }
         fprintf(fd,msg);
      }
      fclose(fd);
   }
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int URProtocol_RD_RUNNING (void)
{
int result;
AnsiString command = AnsiString(CMD_RD_RUNNING);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_RUNNING_TRUE;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_RD_RUNNING... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_RUNNING... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_RD_RUNNING Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_RUNNING Reading... OK");

   return URProtocol_DecodeAnswer();//ToUpper(AnsiString(gb_ur_buffer_receiver)));
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int URProtocol_RD_ROBOT_MODE (void)
{
int result;
AnsiString command = AnsiString(CMD_RD_ROBOT_MODE);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_ROBOTMODE_RUNNING;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_RD_ROBOT_MODE... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_ROBOT_MODE... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_RD_ROBOT_MODE Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_ROBOT_MODE Reading... OK");

   return URProtocol_DecodeAnswer();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int URProtocol_RD_SAFETY_MODE (void)
{
int result;
AnsiString command = AnsiString(CMD_RD_SAFETY_MODE);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_SAFETYMODE_NORMAL;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_RD_SAFETY_MODE... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_SAFETY_MODE... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_RD_SAFETY_MODE Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_SAFETY_MODE Reading... OK");

   return URProtocol_DecodeAnswer();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int URProtocol_RD_PROGRAM_STATE (void)
{
int result;
AnsiString answer = "", command = AnsiString(CMD_RD_PROGRAM_STATE);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_SAFETYMODE_NORMAL;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_RD_PROGRAM_STATE... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_PROGRAM_STATE... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_RD_PROGRAM_STATE Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_PROGRAM_STATE Reading... OK");

   answer = ToUpper(AnsiString(gb_ur_buffer_receiver));
   if (StrContains(answer, ToUpper(AnsiString(CMD_ANS_PROGRAM_STATE_PLAYING))) == 1) result = URobot_PROGRAMSTATE_PLAYING;
   else if (StrContains(answer, ToUpper(AnsiString(CMD_ANS_PROGRAM_STATE_STOPPED))) == 1) result = URobot_PROGRAMSTATE_STOPPED;
   else if (StrContains(answer, ToUpper(AnsiString(CMD_ANS_PROGRAM_STATE_PAUSED))) == 1) result = URobot_PROGRAMSTATE_PAUSED;
   else result = URobot_UNKWOWN;
   return result;
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int URProtocol_WR_POWER_ON (void)
{
int result;
AnsiString answer, command = AnsiString(CMD_WR_POWER_ON);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_POWER_ON;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_WR_POWER_ON... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_POWER_ON... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_WR_POWER_ON Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_POWER_ON Reading... OK");

   return URProtocol_DecodeAnswer();
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int URProtocol_WR_BRAKE_RELEASE (void)
{
int result;
AnsiString command = AnsiString(CMD_WR_BRAKE_RELEASE);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_BRAKE_RELEASE;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_WR_BRAKE_RELEASE... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_BRAKE_RELEASE... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_WR_BRAKE_RELEASE Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_BRAKE_RELEASE Reading... OK");

   return URProtocol_DecodeAnswer();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int URProtocol_WR_CMD_WR_UNLOCK_PROTECTIVE_STOP (void)
{
int result;
AnsiString answer, command = AnsiString(CMD_WR_UNLOCK_PROTECTIVE_STOP);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_POWER_ON;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_WR_UNLOCK_PROTECTIVE_STOP... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_UNLOCK_PROTECTIVE_STOP... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_WR_UNLOCK_PROTECTIVE_STOP Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_UNLOCK_PROTECTIVE_STOP Reading... OK");

   return URProtocol_DecodeAnswer();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int URProtocol_WR_CMD_WR_CLOSE_SAFETY_POPUP (void)
{
int result;
AnsiString answer, command = AnsiString(CMD_WR_CLOSE_SAFETY_POPUP);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_POWER_ON;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_WR_CLOSE_SAFETY_POPUP... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_CLOSE_SAFETY_POPUP... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_WR_CLOSE_SAFETY_POPUP Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_CLOSE_SAFETY_POPUP Reading... OK");

   return URProtocol_DecodeAnswer();
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int URProtocol_WR_PLAY (void)
{
int result;
AnsiString command = AnsiString(CMD_WR_PLAY);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_PLAY_OK;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_WR_PLAY... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_PLAY... OK");

   Delay(gb_ur_delay_play_ms, MILISECONDS);

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_WR_PLAY Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_PLAY Reading... OK");

   return URProtocol_DecodeAnswer();
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int URProtocol_WR_STOP (void)
{
int result;
AnsiString command = AnsiString(CMD_WR_STOP);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_STOP_OK;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_WR_STOP... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_STOP... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_WR_STOP Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_STOP Reading... OK");

   return URProtocol_DecodeAnswer();
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int URProtocol_WR_LOAD (AnsiString file)
{
int result;
AnsiString answer, command = AnsiString(CMD_WR_LOAD) + " \"" + file + "\"\n";

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return URobot_LOAD_OK;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_WR_LOAD... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_LOAD... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_WR_LOAD Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_WR_LOAD Reading... OK");

   answer = ToUpper(AnsiString(gb_ur_buffer_receiver));
   if (StrContains(answer, ToUpper(AnsiString(CMD_ANS_LOAD_OK))) == 1) result = URobot_LOAD_OK;
   else if (StrContains(answer, ToUpper(AnsiString(CMD_ANS_LOAD_NOT_FILE))) == 1) result = URobot_LOAD_NOT_FILE;
   else if (StrContains(answer, ToUpper(AnsiString(CMD_ANS_LOAD_FAIL))) == 1) result = URobot_LOAD_FAIL;
   else result = URobot_UNKWOWN;
   return result;
}
// -----------------------------------------------------------------------------
/**
Envía el mensaje de configuración de los registros de una BASE.

@return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int URProtocol_RD_GET_LOADED_PROGRAM (AnsiString file)
{
int i, result;
AnsiString file_loaded = "", answer, command = AnsiString(CMD_RD_GET_LOADED_PROGRAM);

   if (!gb_ur_ethernet_connected) return ELOG(charEUR_NoConnected, EUR_NoConnected);
   if (gb_ur_no_hw) return 0;

   tcp_clear_receive(gb_ur_socket, gb_ur_buffer_receiver, gb_ur_buffer_receiver_size);

   if ((result = URProtocol_SendCommand ((char *)command.c_str(), StrLength(command))) < 0)
   {
      LOGProtocol("\r\nCMD_RD_GET_LOADED_PROGRAM... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_GET_LOADED_PROGRAM... OK");

   if ((result = URProtocol_Receive(gb_ur_timeout_ms)) <= 0)
   {
      LOGProtocol("\r\nCMD_RD_GET_LOADED_PROGRAM Reading... ERROR");
      return RLOG(result);
   }
   LOGProtocol("\r\nCMD_RD_GET_LOADED_PROGRAM Reading... OK");

   answer = ToUpper(AnsiString(gb_ur_buffer_receiver));
   if (StrContains(answer, ToUpper(AnsiString(CMD_ANS_GET_LOADED_PROGRAM))) == 1)
   {
      for (i=StrLength(answer)-1; i>0 && answer[i] != '/'; i--) file_loaded.Insert(answer[i], 0);
      if (ToUpper(file) == file_loaded) return 1;
   }
   else if (StrContains(answer, ToUpper(AnsiString(CMD_ANS_GET_NO_PROGRAM_LOADED))) == 1)
      return 0;
   else return ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
   return result;
}



