#ifndef logH
#define logH

//#pragma once

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

//#include <exception>
//#include <string>
//
//using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

//#include "tad.h"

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

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

//extern int gb_last_error_code;
//extern string gb_last_error_msg;
//extern string gb_log_file_path;
////extern char gb_exception_msg[255];
//extern int gb_log_enabled;
//extern string FILE_LOG;
//extern string gb_log_thread_file_path;

// ____________________________________________________________________________
// ------ M A C R O S
// ============================================================================

   #define ELOG(msg_err,code) log_err(msg_err,code,(unsigned long)__LINE__, __FILE__, __FUNCTION__);
   #define RLOG(code) log_err(NULL,code,(unsigned long)__LINE__,__FILE__,__FUNCTION__);

float log	(	char *msg_err,
					float code,
               //bool exception_type=false,
               //exception* e = NULL,
               //int iteration=-1,
               unsigned long line,
               char *file,
               char *func);

float log_err	(	char *msg_err,
						float code_parameter,
                  //bool exception_type=false,
                  //exception* e = NULL,
                  //int iteration=-1,
	               unsigned long line,
	               char *file,
	               char *func);

int log_err	(	char *msg_err,
						int code,
                  //bool exception_type=false,
                  //exception* e=NULL,
         	      //int iteration=-1,
            	   unsigned long line,
               	char *file,
				   char *func);

long log_err	(  char *msg_err,
					long code,
			   //bool exception_type=false,
            //exception* e = NULL,
            //int iteration=-1,
				unsigned long line,
			   char *file,
				char *func);


void LOG_Open(void);
void LOG_Close(void);
int LOG_GetEnabledFile(void);
void LOG_SetEnabledFile(int data);
int LOG_GetEnabledLastError(void);
void LOG_SetEnabledLastError(int data);

#endif

