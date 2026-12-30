//#if defined(_MSC_VER)
//   #define _USE_MATH_DEFINES
//   #define WIN32_LEAN_AND_MEAN
//   #define NOMINMAX
//#endif

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <fcntl.h>
#include <io.h>
#include <process.h>
#include <limits>
#include <time.h>

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ============================================================================

#include "tad.h"
#include "ur_error_code.h"
#include "ur_protocol.h"
//#include "ur_api_tcp.h"
#include "ur_lib.h"
#include "urlib.h"
#include "log.h"
#include "utils.h"
//#include "ur_tcp_error_code.h"
#include "eth.h"
#include "ur_global.h"
#include "ctimer.h"

//using namespace std;

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

int gb_ur_answer_timout_ms = 3000;
int gb_ur_delay_command_ms = 100;
AnsiString gb_ur_program_loaded = "";

// ______________________________________________________________________
// ------ I M L E M E N T A C I Ó N   D E   F U N C I O N E S
// ======================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_SetNoHardware (int data)
{
   gb_ur_no_hw = data == 0 ? false : true;
   return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_GetNoHardware (void)
{
int result = gb_ur_no_hw ? 1 : 0;

   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_Connected (void)
{
int result = gb_ur_ethernet_connected ? 1 : 0;

   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UR_EnabledLogFile(int data)
{
   if (data == 0) gb_log_enabled = 0;
   else gb_log_enabled = 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_ReConnect(void)
{
int result;

   URProtocol_Close();
   if ((result = URProtocol_ReConnect()) < 0) return RLOG(result);
   return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**
 Abre la comunicación con el equipo Phased Array SITAU.

 @param[in]    path
               Ruta del directorio donde se encuentran los archivos del sistema:
               - base_vXrX.bit
               - foc8_vXrX.bit
               - boot_cpu1.bin
               - sitau.sc

 @param[in]    ip_address
               Dirección IP del equipo Phased Array SITAU.\n
               El valor por defecto es '192.168.2.10'

 @param[in]    tcp_port_cfg
               Puerto de comunicaciones asociado al canal de control.\n
               El valor por defecto es '6002'.

 @param[in]    tcp_port_cfg
               Puerto de comunicaciones asociado al canal de envío de los datos
               de adquisición.\n
               El valor por defecto es '6008'.

 @return Ver códigos de error
*/
// -----------------------------------------------------------------------------
// 192.168.2.10 - 6002 - 6008
int UR_OpenSys (char *tcp_ip, int tcp_port)
{
int result;

   URProtocol_Close();
   URProtocol_Open(tcp_ip, tcp_port);
//   if ((result = URProtocol_Open(tcp_ip, tcp_port)) < 0) return RLOG(result);

   if (gb_ur_ethernet_connected == 0)
   {
      URProtocol_Close();
      if ((result = URProtocol_Open(tcp_ip, tcp_port)) < 0) return RLOG(result);
   }
   return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**
 Cierra la comunicación con el equipo Phased Array SITAU.\n
 Esta función debe ser siempre ejecuta antes de finalizar la aplicación.

 @return Ver códigos de error
*/
// -----------------------------------------------------------------------------
int UR_CloseSys(void)
{
int result = EUR_NONE;

   URProtocol_Close();
   gb_ur_tcp_port = 0;
   strcpy(gb_ur_tcp_ip, "XXX.XXX.XXX.XXX");
   gb_ur_ethernet_connected = 0;
   //DeleteMsgLog();
   //log_close();
    return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la versión de la librería \c stlib

 @param[out]   data
               Puntero a una cadena de caracteres donde se devuelve la versión.\n
               La memoria que es necesario reservar para este puntero es de 255 caracteres.
*/
// -----------------------------------------------------------------------------
void UR_InfoLibraryVersion (char *data)
{
	strcpy(data,_UR_VERSION_DLL_MAJOR);
	strcat(data,".");
	strcat(data,_UR_VERSION_DLL_MINOR);
	strcat(data,".");
	strcat(data,_UR_VERSION_DLL_RELEASE);
	strcat(data,".");
	strcat(data,_UR_VERSION_DLL_BUILD);
	strcat(data," ");
	strcat(data,_UR_VERSION_DLL_DATE);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_LoadProgram (char *file_program)
{
int loaded, result = EUR_NONE;
CTimeout *timeout = NULL;
bool flag;

try
{
   if (gb_ur_no_hw) return EUR_NONE;
   if ((loaded = URProtocol_RD_GET_LOADED_PROGRAM(AnsiString(file_program))) < 0) return RLOG(loaded);
   if (loaded == 1) return result;

//   if ((result = URProtocol_WR_STOP()) < 0) return RLOG(result);
//   if (result != URobot_STOP_OK) return ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);

   if ((timeout = new CTimeout(10000, MILISECONDS)) != NULL) timeout->Start();
   flag = false;
   while (!flag)
   {
      if ((result = URProtocol_WR_LOAD(AnsiString(file_program))) < 0) return RLOG(result);
      switch(result)
      {
      case URobot_LOAD_OK:
         result = EUR_NONE;
         flag = true;
         break;
      case URobot_LOAD_NOT_FILE:
         result = ELOG(charEUROBOT_LOAD_NOT_FILE, EUROBOT_LOAD_NOT_FILE);
         flag = true;
         break;
      case URobot_LOAD_FAIL:
         result = ELOG(charEUROBOT_LOAD_FAIL, EUROBOT_LOAD_FAIL);
         break;
      default:
         result = ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
         break;
      }
      if (!flag)
      {
         if ((loaded = URProtocol_RD_GET_LOADED_PROGRAM(AnsiString(file_program))) < 0) return RLOG(loaded);
         if (loaded == 1) flag = true;
         else
         {
            if (timeout != NULL)
            {
               if (timeout->Timeout()) return ELOG(charEUR_Timeout, EUR_Timeout);
            }
            else flag = true;
         }
      }
   }
}
__finally
{
   if (timeout != NULL) delete timeout;
   if (  result == EUR_NONE &&
         file_program != AnsiString(UR_PROGRAM_STOP) &&
         file_program != AnsiString(UR_PROGRAM_STOP_HOME))
      gb_ur_program_loaded = file_program;
}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_WaitStopProgram (int timout_ms)
{
int result = EUR_NONE;
CTimeout *timeout = NULL;
bool flag;

try
{
   if (gb_ur_no_hw) return EUR_NONE;

   if ((result = UR_StatusSafety()) < 0) return RLOG(result);
   if ((result = UR_StatusPower()) < 0) return RLOG(result);

   if ((timeout = new CTimeout(timout_ms, MILISECONDS)) != NULL) timeout->Start();
   flag = false;
   while (!flag)
   {
      URProtocol_Clear();

      if ((result = URProtocol_RD_PROGRAM_STATE()) < 0) return RLOG(result);
      switch(result)
      {
      case URobot_PROGRAMSTATE_STOPPED:
      case URobot_PROGRAMSTATE_PAUSED:
         result = EUR_NONE;
         flag = true;
         break;
//      case URobot_PROGRAMSTATE_PLAYING:
//      default:
//         break;
      }
      if (timeout != NULL)
      {
         if (timeout->Timeout()) return ELOG(charEUR_Timeout, EUR_Timeout);
      }
      else flag = true;
   }
}
__finally
{
   if (timeout != NULL) delete timeout;
}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_WaitStartProgram (int timout_ms)
{
int result = EUR_NONE;
CTimeout *timeout = NULL;
bool flag;

try
{
   if ((result = UR_StatusSafety()) < 0) return RLOG(result);
   if ((result = UR_StatusPower()) < 0) return RLOG(result);

   if ((timeout = new CTimeout(timout_ms, MILISECONDS)) != NULL) timeout->Start();
   flag = false;
   while (!flag)
   {
      URProtocol_Clear();

      if ((result = URProtocol_RD_PROGRAM_STATE()) < 0) return RLOG(result);
      switch(result)
      {
      case URobot_PROGRAMSTATE_STOPPED:
      case URobot_PROGRAMSTATE_PAUSED:
         if ((result = URProtocol_WR_PLAY()) < 0) return RLOG(result);
         if (result != URobot_PLAY_OK) return ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
         break;
      case URobot_PROGRAMSTATE_PLAYING:
         result = EUR_NONE;
         flag = true;
         break;
      default:
         return ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
         break;
      }
      if (timeout != NULL)
      {
         if (timeout->Timeout()) return ELOG(charEUR_Timeout, EUR_Timeout);
      }
      else flag = true;
   }
}
__finally
{
   if (timeout != NULL) delete timeout;
}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_Play (void)
{
int result = EUR_NONE;

   if ((result = UR_StatusSafety()) < 0) return RLOG(result);
   if ((result = UR_StatusPower()) < 0) return RLOG(result);
   if ((result = URProtocol_WR_STOP()) < 0) return RLOG(result);
   Delay(gb_ur_delay_command_ms, MILISECONDS);

   if ((result = UR_LoadProgram(gb_ur_program_loaded.c_str())) < 0) return RLOG(result);
   Delay(gb_ur_delay_command_ms, MILISECONDS);

   if ((result = URProtocol_WR_PLAY()) < 0) return RLOG(result);
   if (result != URobot_PLAY_OK) return ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
   Delay(gb_ur_delay_command_ms, MILISECONDS);

   if ((result = UR_WaitStartProgram(3000)) < 0) return RLOG(result);
   return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_Stop (int go_home)
{
int result = EUR_NONE;

   if ((result = UR_StatusSafety()) < 0) return RLOG(result);
   if ((result = UR_StatusPower()) < 0) return RLOG(result);
   if ((result = URProtocol_WR_STOP()) < 0) return RLOG(result);
   if (result != URobot_STOP_OK) {ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);}
   Delay(gb_ur_delay_command_ms, MILISECONDS);
   if (go_home == 0)
   {
      if ((result = UR_LoadProgram(UR_PROGRAM_STOP)) < 0) return RLOG(result);
   }
   else
   {
      if ((result = UR_LoadProgram(UR_PROGRAM_STOP_HOME)) < 0) return RLOG(result);
   }
   if ((result = URProtocol_WR_PLAY()) < 0) return RLOG(result);
   if (result != URobot_PLAY_OK) return ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
   Delay(gb_ur_delay_command_ms, MILISECONDS);

   if ((result = UR_WaitStopProgram(20000)) < 0) return RLOG(result);

   return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_UnlockProtectiveStop (void)
{
int result = EUR_NONE;

   if ((result = URProtocol_WR_CMD_WR_UNLOCK_PROTECTIVE_STOP()) < 0) return RLOG(result);
   if (result != URobot_UNLOCK_PROTECTIVE_STOP) return ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
   if ((result = URProtocol_WR_CMD_WR_CLOSE_SAFETY_POPUP()) < 0) return RLOG(result);
   if (result != URobot_CLOSE_SAFETY_POPUP) return ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
   return EUR_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_StatusPower (void)
{
int result = EUR_NONE, status, last_status = -1;
CTimeout *timeout = NULL;
bool flag;

   if (gb_ur_no_hw) return EUR_NONE;
   if ((status = URProtocol_RD_SAFETY_MODE()) < 0) return RLOG(status);
   switch(status)
   {
   case URobot_SAFETYMODE_NORMAL:
   case URobot_SAFETYMODE_REDUCED: break;
   default:
      return EUROBOT_STATUS_SAFETY_EMERGENCY_STOP;//ELOG(charEUROBOT_STATUS_SAFETY_EMERGENCY_STOP, EUROBOT_STATUS_SAFETY_EMERGENCY_STOP);
      break;
   }

   timeout = new CTimeout(gb_ur_answer_timout_ms, MILISECONDS);
   try
   {
      flag = false;
      while (!flag)
      {
         if ((status = URProtocol_RD_ROBOT_MODE()) < 0) return RLOG(status);
         switch(status)
         {
         case URobot_ROBOTMODE_RUNNING:
            result = EUR_NONE;
            flag = true;
            break;
         case URobot_ROBOTMODE_POWER_OFF:
            if ((result = URProtocol_WR_POWER_ON()) < 0) return RLOG(result);
            if (result != URobot_POWER_ON)
            {
               result = ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
               flag = true;
            }
            break;
         case URobot_ROBOTMODE_IDLE:
            if ((result = URProtocol_WR_BRAKE_RELEASE()) < 0) return RLOG(result);
            if (result != URobot_BRAKE_RELEASE)
            {
               result = ELOG(charEUROBOT_UNKNOWN, EUROBOT_UNKNOWN);
               flag = true;
            }
            break;
         default:
//         case URobot_ROBOTMODE_BOOTING:
   //      case URobot_ROBOTMODE_BACKDRIVE:
   //      case URobot_ROBOTMODE_NO_CONTROLLER:
   //      case URobot_ROBOTMODE_DISCONNECTED:
   //      case URobot_ROBOTMODE_CONFIRM_SAFETY:
   //      case URobot_ROBOTMODE_POWER_ON:
   //      case URobot_ROBOTMODE_RUNNING:
            if (last_status != status)
            {
               if (timeout != NULL) timeout->Start();
            }
            else
            {
               if (timeout != NULL)
               {
                   if (timeout->Timeout()) return ELOG(charEUR_Timeout, EUR_Timeout);
               }
               else
               {
                  result = ELOG(AnsiString(AnsiString(charEUROBOT_STATUS_POWER_OFF) + "(" + gb_ur_last_answer + ")").c_str(), EUROBOT_STATUS_POWER_OFF);
                  flag = true;
               }
            }
            break;
         }
         if (last_status < 0) last_status = status;
      }
   }
   __finally
   {
      if (timeout != NULL) delete timeout;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_StatusSafety (void)
{
int result = EUR_NONE, status, last_status = -1;
CTimeout *timeout = NULL;
bool flag;

//#define EUROBOT_STATUS_SAFETY_PROTECTIVE_STOP                 (ur_error_code_start - 23)
//#define charEUROBOT_STATUS_SAFETY_PROTECTIVE_STOP 	          "URobot Status: Safety Protective Stop"
//
//#define EUROBOT_STATUS_SAFETY_PROTECTIVE_STOP                 (ur_error_code_start - 24)
//#define charEUROBOT_STATUS_SAFETY_PROTECTIVE_STOP 	          "URobot Status: Safety Emergency Stop"

   if (gb_ur_no_hw) return EUR_NONE;
   timeout = new CTimeout(gb_ur_answer_timout_ms, MILISECONDS);
   try
   {
      flag = false;
      while (!flag)
      {
         if ((status = URProtocol_RD_SAFETY_MODE()) < 0) return RLOG(status);
         switch(status)
         {
         case URobot_SAFETYMODE_NORMAL:
         case URobot_SAFETYMODE_REDUCED:
            result = EUR_NONE;
            flag = true;
            break;
         case URobot_SAFETYMODE_PROTECTIVE_STOP:
            result = ELOG(charEUROBOT_STATUS_SAFETY_PROTECTIVE_STOP, EUROBOT_STATUS_SAFETY_PROTECTIVE_STOP);
            flag = true;
            break;
         case URobot_SAFETYMODE_ROBOT_EMERGENCY_STOP:
            result = ELOG(charEUROBOT_STATUS_SAFETY_EMERGENCY_STOP, EUROBOT_STATUS_SAFETY_EMERGENCY_STOP);
            flag = true;
            break;
         default:
//         case URobot_SAFETYMODE_RECOVERY:
//         case URobot_SAFETYMODE_SAFEGUARD_STOP:
//         case URobot_SAFETYMODE_SYSTEM_EMERGENCY_STOP:
//         case URobot_SAFETYMODE_VIOLATION:
//         case URobot_SAFETYMODE_FAULT:
            if (last_status != status)
            {
               if (timeout != NULL) timeout->Start();
            }
            else
            {
               if (timeout != NULL)
               {
                  if (timeout->Timeout()) return ELOG(charEUR_Timeout, EUR_Timeout);
               }
               else
               {
                  result = ELOG(AnsiString(AnsiString(charEUROBOT_STATUS_SAFETY_UNKNOWN) + "(" + gb_ur_last_answer + ")").c_str(), EUROBOT_STATUS_SAFETY_UNKNOWN);
                  flag = true;
               }
            }
            break;
         }
         if (last_status < 0) last_status = status;
      }
   }
   __finally
   {
      if (timeout != NULL) delete timeout;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_GetLastMessage (char *msg)
{
int size_msg = StrLength(gb_ur_last_answer);

   if (size_msg > 0)
   {
      size_msg = size_msg > 255 ? 255 : size_msg;
      strcpy(msg, gb_ur_last_answer.c_str());
   }
   return size_msg;
}
