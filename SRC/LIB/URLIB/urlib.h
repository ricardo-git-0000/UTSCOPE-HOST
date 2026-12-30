#ifndef stfplib2H
#define stfplib2H

// _____________________________________________________________________________
// ------ C O N S T A N T   D E F I N I T I O N
// =============================================================================

#ifdef _WIN32
#ifdef _DLLCode
#define _TYPE __declspec (dllexport)
#else
#define _TYPE __declspec (dllimport)
#endif
#endif

// _____________________________________________________________________________
// ------ F U N C T I O N S   P R O T O T Y P E
// =============================================================================

#ifdef __cplusplus
extern "C"
{
#endif

   int _TYPE UR_SetNoHardware (int data);
   
   int _TYPE UR_GetNoHardware (void);
   
   int _TYPE UR_Connected (void);
   
   int _TYPE UR_ReConnect(void);
      
   int _TYPE UR_OpenSys (char *tcp_ip_address, int tcp_port);

   int _TYPE UR_CloseSys(void);

   void _TYPE UR_InfoLibraryVersion (char *data);
   
   int _TYPE UR_GetError (int error_code, char *str);
   
   int _TYPE UR_GetLastMessage (char *msg);
   
   int _TYPE UR_WaitStopProgram (int timout_ms);

   int _TYPE UR_LoadProgram (char *file_program);
   
   int _TYPE UR_StatusPower (void);
   
   int _TYPE UR_StatusSafety (void);
   
   int _TYPE UR_UnlockProtectiveStop (void);
   
   int _TYPE UR_Play (void);
   
   int _TYPE UR_Stop (int go_home);

#ifdef __cplusplus
}
#endif

#endif
