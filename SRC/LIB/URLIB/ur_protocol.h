#ifndef ur_protocolH
#define ur_protocolH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if !defined(_MSC_VER)
   #include <System.hpp>
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include "tad.h"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef enum T_URobot_AnswerId
{
   URobot_NONE                               = 0,
   URobot_LOAD_OK                            = 1,
   URobot_LOAD_NOT_FILE                      = 2,
   URobot_LOAD_FAIL                          = 3,
   URobot_PLAY_OK                            = 4,
   URobot_PLAY_FAIL                          = 5,
   URobot_STOP_OK                            = 6,
   URobot_STOP_FAIL                          = 7,
   URobot_PAUSE_OK                           = 8,
   URobot_PAUSE_FAIL                         = 9,
   URobot_QUIT                               = 10,
   URobot_SHUTDOWN                           = 11,
   URobot_RUNNING_TRUE                       = 12,
   URobot_RUNNING_FALSE                      = 13,
   URobot_ROBOTMODE_NO_CONTROLLER            = 14,
   URobot_ROBOTMODE_DISCONNECTED             = 15,
   URobot_ROBOTMODE_CONFIRM_SAFETY           = 16,
   URobot_ROBOTMODE_BOOTING                  = 17,
   URobot_ROBOTMODE_POWER_OFF                = 18,
   URobot_ROBOTMODE_POWER_ON                 = 19,
   URobot_ROBOTMODE_IDLE                     = 20,
   URobot_ROBOTMODE_BACKDRIVE                = 21,
   URobot_ROBOTMODE_RUNNING                  = 22,
   URobot_PROGRAMSTATE_STOPPED               = 23,
   URobot_PROGRAMSTATE_PLAYING               = 24,
   URobot_PROGRAMSTATE_PAUSED                = 25,
   URobot_POWER_ON                           = 26,
   URobot_POWER_OFF                          = 27,
   URobot_BRAKE_RELEASE                      = 28,
   URobot_SAFETYMODE_NORMAL                  = 29,
   URobot_SAFETYMODE_REDUCED                 = 30,
   URobot_SAFETYMODE_PROTECTIVE_STOP         = 31,
   URobot_SAFETYMODE_RECOVERY                = 32,
   URobot_SAFETYMODE_SAFEGUARD_STOP          = 33,
   URobot_SAFETYMODE_SYSTEM_EMERGENCY_STOP   = 34,
   URobot_SAFETYMODE_ROBOT_EMERGENCY_STOP    = 35,
   URobot_SAFETYMODE_VIOLATION               = 36,
   URobot_SAFETYMODE_FAULT                   = 37,
   URobot_UNLOCK_PROTECTIVE_STOP             = 38,
   URobot_CLOSE_SAFETY_POPUP                 = 39,
   URobot_UNKWOWN                            = 40
} T_URobot_AnswerId;

typedef struct T_URobot_Answer {
   AnsiString str;
   T_URobot_AnswerId id;
} T_URobot_Answer;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define UR_SIZE_BUFFER  1048576 //1024 * 1024;

// WRITE COMMAND

#define CMD_WR_LOAD                     "load"
#define CMD_WR_PLAY                     "play\n"
#define CMD_WR_STOP                     "stop\n"
#define CMD_WR_PAUSE                    "pause\n"
#define CMD_WR_QUIT                     "quit\n"
#define CMD_WR_SHUTDOWN                 "shutdown\n"
#define CMD_WR_POWER_ON                 "power on\n"
#define CMD_WR_POWER_OFF                "power off\n"
#define CMD_WR_BRAKE_RELEASE            "brake release\n"
#define CMD_RD_SAFETY_MODE              "safetymode\n"
#define CMD_WR_UNLOCK_PROTECTIVE_STOP   "unlock protective stop\n"
#define CMD_WR_CLOSE_SAFETY_POPUP       "close safety popup\n"

// READ COMMAND

#define CMD_RD_RUNNING                  "running\n"
#define CMD_RD_ROBOT_MODE               "robotmode\n"
#define CMD_RD_PROGRAM_STATE            "programState\n"
#define CMD_RD_GET_LOADED_PROGRAM       "get loaded program\n"

// HGET CMD_RD_GET_LOADED_PROGRAM
#define CMD_ANS_GET_LOADED_PROGRAM      "Loaded program:"
#define CMD_ANS_GET_NO_PROGRAM_LOADED   "No program loaded"

// CMD_WR_LOAD ANSWER
#define CMD_ANS_LOAD_OK                  "Loading program:"
#define CMD_ANS_LOAD_NOT_FILE            "File Not found:"
#define CMD_ANS_LOAD_FAIL                "Error while loading:"

// CMD_WR_PROGRAM_STATE ANSWER
#define CMD_ANS_PROGRAM_STATE_PLAYING    "PLAYING"
#define CMD_ANS_PROGRAM_STATE_STOPPED    "STOPPED"
#define CMD_ANS_PROGRAM_STATE_PAUSED     "PAUSED"

#define UR_ANS_START  "Connected: Universal Robots Dashboard Server"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// ____________________________________________________________________________
// ------ D E C L A R A C I O N   D E   L A S   F U N C I O N E S
// ============================================================================

int URProtocol_ReConnect(void);

int URProtocol_Open(char *tcp_ip, int tcp_port);

void URProtocol_Close(void);

void URProtocol_Clear(void);

void LOGProtocol(char *msg);

int URProtocol_DecodeAnswer(T_URobot_Answer *data=NULL);

int URProtocol_WR (AnsiString command);

int URProtocol_RD_ROBOT_MODE (void);

int URProtocol_RD_SAFETY_MODE (void);

int URProtocol_RD_PROGRAM_STATE (void);

int URProtocol_WR_POWER_ON (void);

int URProtocol_WR_BRAKE_RELEASE (void);

int URProtocol_WR_CMD_WR_UNLOCK_PROTECTIVE_STOP (void);

int URProtocol_WR_CMD_WR_CLOSE_SAFETY_POPUP (void);

int URProtocol_WR_PLAY (void);

int URProtocol_WR_STOP (void);

int URProtocol_WR_LOAD (AnsiString file);

int URProtocol_RD_GET_LOADED_PROGRAM (AnsiString file);

#endif

