#ifndef logH
#define logH

#pragma once

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <exception>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define LOG_TRACE_SIZE 1024
#define LOG_ERROR_MSG_SIZE    255
#define LOG_ERROR_FILE_SIZE   100
#define LOG_ERROR_STACK_SIZE  10
#define LOG_ERROR_SIZE        5

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef struct T_MsgLog {
   int code;
   char date[255];
   char msg[255];
   char file[255];
   int line;
   char function[255];
   char win_last_error[255];
   T_MsgLog *ant;
   T_MsgLog *sig;
} T_MsgLog;

typedef struct T_Log {
   T_MsgLog trace;
   T_MsgLog *e_log;
} T_Log;

typedef struct T_LOG_Error
{
   int code;
   char file[LOG_ERROR_FILE_SIZE];
   int line;
} T_LOG_Error;

typedef struct T_LOG_ErrorStack
{
   char msg[LOG_ERROR_MSG_SIZE];
   int  s_idx;
   T_LOG_Error s[LOG_ERROR_STACK_SIZE];
} T_LOG_ErrorStack;

typedef struct T_LOG_ErrorRegister
{
   int e_idx;
   T_LOG_ErrorStack e[LOG_ERROR_SIZE];
} T_LOG_ErrorRegister;

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

extern int gb_last_error_code;
extern AnsiString gb_last_error_msg;
extern AnsiString gb_log_file_path;
extern char gb_exception_msg[255];
extern int gb_log_enabled;
extern AnsiString FILE_LOG;
extern AnsiString gb_log_thread_file_path;

// ____________________________________________________________________________
// ------ M A C R O S
// ============================================================================

#if defined(_MSC_VER)

#if defined(__FUNC__)
   // Crea un nuevo registro de error de aplicación y lo propaga
   #define ELOG(msg_err,code) log_err(msg_err,code,false,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción del tipo VCL
   //#define EELOG(E) log_err(NULL,0,true,E,NULL,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
   //// Crea un nuevo registro de excepción del tipo estandar C++
   //#define EeLOG(e) log_err(NULL,0,true,nullptr,e,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción no identificada
   #define NEELOG() log_err(NULL,0,true,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de error de aplicación en un bucle, y lo propaga
   #define ELOGIT(msg_err,code,iteration) log_err(msg_err,code,false,iteration,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción del tipo VCL en un bucle
   //#define EELOGIT(E,iteration) log_err(NULL,0,true,E,NULL,iteration,(unsigned long)__LINE__,__FILE__,__FUNC__);
   //// Crea un nuevo registro de excepción del tipo estandar C++ en un bucle
   //#define EeLOGIT(e,iteration) log_err(NULL,0,true,nullptr,e,iteration,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción no identificada en un bucle
   #define NEELOGIT(iteration) log_err(NULL,0,true,iteration,(unsigned long)__LINE__,__FILE__,__FUNC__);
#else
   // Crea un nuevo registro de error de aplicación y lo propaga
   #define ELOG(msg_err,code) log_err(msg_err,code,false,NULL,-1,(unsigned long)__LINE__, __FILE__, NULL);
   // Crea un nuevo registro de excepción del tipo VCL
   //#define EELOG(E) log_err(NULL,0,true,E,NULL,-1,(unsigned long)__LINE__,__FILE__);
   // Crea un nuevo registro de excepción del tipo estandar C++
   #define EeLOG(e) log_err(NULL,0,true,e,-1,(unsigned long)__LINE__, __FILE__, NULL);
   // Crea un nuevo registro de excepción no identificada
   #define NEELOG() log_err(NULL,0,true,NULL,-1,(unsigned long)__LINE__, __FILE__, NULL);
   // Crea un nuevo registro de error de aplicación en un bucle, y lo propaga
   #define ELOGIT(msg_err,code,iteration) log_err(msg_err,code,false,NULL,-1,(unsigned long)__LINE__, __FILE__, NULL);
   // Crea un nuevo registro de excepción del tipo VCL en un bucle
   //#define EELOGIT(E,iteration) log_err(NULL,0,true,E,NULL,iteration,(unsigned long)__LINE__,__FILE__);
   //// Crea un nuevo registro de excepción del tipo estandar C++ en un bucle
   //#define EeLOGIT(E,iteration) log_err(NULL,0,true,nullptr,e,iteration,(unsigned long)__LINE__,__FILE__);
   // Crea un nuevo registro de excepción no identificada en un bucle
   #define NEELOGIT(iteration) log_err(NULL,-1,true,NULL,iteration,(unsigned long)__LINE__, __FILE__, NULL);
#endif

#if defined(__FUNC__)
   // Registra el error de aplicación y lo propaga
	#define RLOG(code) log_err(NULL,code,false,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
#else
   // Registra el error de aplicación y lo propaga
   #define RLOG(code) log_err(NULL,code,false,NULL,-1,(unsigned long)__LINE__,__FILE__);
#endif

float log	(	char *msg_err=NULL,
					float code=0,
               bool exception_type=false,
               exception* e = NULL,
               int iteration=-1,
               unsigned long line=0,
               char *file=NULL,
               char *func=NULL);

float log_err	(	char *msg_err=NULL,
						float code_parameter=0,
                  bool exception_type=false,
                  exception* e = NULL,
                  int iteration=-1,
	               unsigned long line=0,
	               char *file=NULL,
	               char *func=NULL);

int log_err	(	char *msg_err=NULL,
						int code=0,
                  bool exception_type=false,
                  exception* e=NULL,
         	      int iteration=-1,
            	   unsigned long line=0,
               	char *file=NULL,
				   char *func=NULL);

long log_err	(  char *msg_err=NULL,
					long code=0,
			   bool exception_type=false,
            exception* e = NULL,
            int iteration=-1,
				unsigned long line=0,
			   char *file=NULL,
				char *func=NULL);

int LOG_Exception(unsigned int error_code);

#else

#if defined(__FUNC__)
   // Crea un nuevo registro de error de aplicación y lo propaga
   #define ELOG(msg_err,code) log_err(msg_err,code,false,NULL,NULL,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción del tipo VCL
   #define EELOG(E) log_err(NULL,0,true,E,NULL,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción del tipo estandar C++
   #define EeLOG(e) log_err(NULL,0,true,NULL,e,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción no identificada
   #define NEELOG() log_err(NULL,0,true,NULL,NULL,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de error de aplicación en un bucle, y lo propaga
   #define ELOGIT(msg_err,code,iteration) log_err(msg_err,code,false,NULL,NULL,iteration,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción del tipo VCL en un bucle
   #define EELOGIT(E,iteration) log_err(NULL,0,true,E,NULL,iteration,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción del tipo estandar C++ en un bucle
   #define EeLOGIT(e,iteration) log_err(NULL,0,true,NULL,e,iteration,(unsigned long)__LINE__,__FILE__,__FUNC__);
   // Crea un nuevo registro de excepción no identificada en un bucle
   #define NEELOGIT(iteration) log_err(NULL,0,true,NULL,NULL,iteration,(unsigned long)__LINE__,__FILE__,__FUNC__);
#else
   // Crea un nuevo registro de error de aplicación y lo propaga
   #define ELOG(msg_err,code) log_err(msg_err,code,false,NULL,NULL,-1,(unsigned long)__LINE__,__FILE__);
   // Crea un nuevo registro de excepción del tipo VCL
   #define EELOG(E) log_err(NULL,0,true,E,NULL,-1,(unsigned long)__LINE__,__FILE__);
   // Crea un nuevo registro de excepción del tipo estandar C++
   #define EeLOG(e) log_err(NULL,0,true,NULL,e,-1,(unsigned long)__LINE__,__FILE__);
   // Crea un nuevo registro de excepción no identificada
   #define NEELOG() log_err(NULL,0,true,NULL,NULL,-1,(unsigned long)__LINE__,__FILE__);
   // Crea un nuevo registro de error de aplicación en un bucle, y lo propaga
   #define ELOGIT(msg_err,code,iteration) log_err(msg_err,code,false,NULL,NULL,-1,(unsigned long)__LINE__,__FILE__);
   // Crea un nuevo registro de excepción del tipo VCL en un bucle
   #define EELOGIT(E,iteration) log_err(NULL,0,true,E,NULL,iteration,(unsigned long)__LINE__,__FILE__);
   // Crea un nuevo registro de excepción del tipo estandar C++ en un bucle
   #define EeLOGIT(E,iteration) log_err(NULL,0,true,NULL,e,iteration,(unsigned long)__LINE__,__FILE__);
   // Crea un nuevo registro de excepción no identificada en un bucle
   #define NEELOGIT(iteration) log_err(NULL,0,true,NULL,NULL,iteration,(unsigned long)__LINE__,__FILE__);
#endif

#if defined(__FUNC__)
   // Registra el error de aplicación y lo propaga
	#define RLOG(code) log_err(NULL,code,false,NULL,NULL,-1,(unsigned long)__LINE__,__FILE__,__FUNC__);
#else
   // Registra el error de aplicación y lo propaga
   #define RLOG(code) log_err(NULL,code,false,NULL,NULL,-1,(unsigned long)__LINE__,__FILE__);
#endif

float log	(	char *msg_err=NULL,
					float code=0,
			   bool exception_type=false,
			   Exception *E=NULL,
			   exception *e=NULL,
               int iteration=-1,
               unsigned long line=0,
               char *file=NULL,
               char *func=NULL);

float log_err	(	char *msg_err=NULL,
						float code_parameter=0,
	               bool exception_type=false,
				  Exception *E=NULL,
				   exception *e=NULL,
	               int iteration=-1,
	               unsigned long line=0,
	               char *file=NULL,
	               char *func=NULL);

int log_err	(	char *msg_err=NULL,
						int code_parameter=0,
	               bool exception_type=false,
                  Exception *E=NULL,
	               exception *e=NULL,
	               int iteration=-1,
	               unsigned long line=0,
	               char *file=NULL,
				   char *func=NULL);

long log_err	(	char *msg_err=NULL,
						long code_parameter=0,
	               bool exception_type=false,
                  Exception *E=NULL,
	               exception *e=NULL,
	               int iteration=-1,
	               unsigned long line=0,
	               char *file=NULL,
				   char *func=NULL);

#endif

void log_msg (char *msg_err);
void LOG_Open(char *str);
void LOG_Close(void);
int LOG_PrintMessageError(char* file);
int LOG_DeleteMsg(void);
int LOG_GetEnabledFile(void);
void LOG_SetEnabledFile(int data);
int LOG_GetEnabledLastError(void);
void LOG_SetEnabledLastError(int data);
void LOG_SaveFile(T_LOG_ErrorRegister* st_log);

#endif

