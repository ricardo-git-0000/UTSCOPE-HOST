#define NOMINMAX

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <winsock2.h>
#include <windows.h>
#include <stdlib.h>
#include <dos.h>
#include <time.h>
#include <vector>

using namespace std;

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ============================================================================

#include "log.h"
#include "utils.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define LOG_FILE_NAME         "LOG_INTERPLIB.TXT"

// ____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ============================================================================

AnsiString FILE_LOG = "";
AnsiString gb_log_file_path = "";
char gb_exception_msg[255];
AnsiString gb_last_error_msg = "";
int gb_last_error_code = 0;
int gb_log_enabled = 1;
vector<T_MsgLog*> gb_log;
bool gb_log_last_error_enabled = true;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void LOG_SaveFile(T_LOG_ErrorRegister *st_log)
{
int i, j, k;
FILE *f = NULL;
time_t t;
AnsiString file;

   if (st_log == NULL) return;

   if (gb_log_file_path == "") file = "\\" + AnsiString(LOG_FILE_NAME);
   else file = gb_log_file_path + AnsiString(LOG_FILE_NAME);
   time(&t);

   if ((f = fopen (file.c_str(), "wt")) != NULL)
   {
      fprintf (f, "ERROR LOG FILE - %s", ctime(&t));
      fprintf (f, "\n-----------------------------------------------------------------\r\n");

      for (i=0; i<st_log->e_idx && i<LOG_ERROR_SIZE; i++)
      {
         fprintf (f, "\n----> ");
         for (k=0; st_log->e[i].msg[k] != 0 && i<LOG_ERROR_MSG_SIZE; k++)
            fprintf (f, "%c", st_log->e[i].msg[k]);
         for (j=0; j<st_log->e[i].s_idx && j<LOG_ERROR_STACK_SIZE; j++)
         {
            fprintf (f, "\n   Error code: %d", st_log->e[i].s[j].code);
            fprintf (f, "\n   File:       ");
            for (k=0; st_log->e[i].s[j].file[k] != 0 && i<LOG_ERROR_FILE_SIZE; k++)
               fprintf (f, "%c", st_log->e[i].s[j].file[k]);
            fprintf (f, "\n   Line:       %d\n", st_log->e[i].s[j].line);
         }
      }

      fclose(f);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int LOG_Exception(unsigned int error_code)
{
   FILE* fd = NULL;
   char mode[5];
   time_t t;

   if (FILE_LOG == "")
   {
      if (gb_log_file_path == "") FILE_LOG = "\\" + AnsiString(LOG_FILE_NAME);
      else FILE_LOG = gb_log_file_path + AnsiString(LOG_FILE_NAME);
      strcpy(mode, "wt");
   }
   else strcpy(mode, "at");

   fd = fopen(FILE_LOG.c_str(), mode);

   if (fd != NULL)
   {
      time(&t);
      fseek(fd, 0, SEEK_END);
      fprintf(fd, "\n%s", ctime(&t));
      fprintf(fd, " -> %s\n", gb_exception_msg);
      switch (error_code)
      {
      case EXCEPTION_ACCESS_VIOLATION:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread tried to read from or write to a virtual address for which it does not have the appropriate access.", error_code);
         break;
      case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread tried to access an array element that is out of boundsand the underlying hardware supports bounds checking.", error_code);
         break;
      case EXCEPTION_BREAKPOINT:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> A breakpoint was encountered.", error_code);
         break;
      case EXCEPTION_DATATYPE_MISALIGNMENT:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread tried to read or write data that is misaligned on hardware that does not provide alignment.", error_code);
         break;
      case EXCEPTION_FLT_DENORMAL_OPERAND:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> One of the operands in a floating - point operation is denormal. A denormal value is one that is too small to represent as a standard floating - point value.", error_code);
         break;
      case EXCEPTION_FLT_DIVIDE_BY_ZERO:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread tried to divide a floating - point value by a floating - point divisor of zero.", error_code);
         break;
      case EXCEPTION_FLT_INEXACT_RESULT:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The result of a floating - point operation cannot be represented exactly as a decimal fraction.", error_code);
         break;
      case EXCEPTION_FLT_INVALID_OPERATION:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> This exception represents any floating - point exception not included in this list.", error_code);
         break;
      case EXCEPTION_FLT_OVERFLOW:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The exponent of a floating - point operation is greater than the magnitude allowed by the corresponding type.", error_code);
         break;
      case EXCEPTION_FLT_STACK_CHECK:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The stack overflowed or underflowed as the result of a floating - point operation.", error_code);
         break;
      case EXCEPTION_FLT_UNDERFLOW:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The exponent of a floating - point operation is less than the magnitude allowed by the corresponding type.", error_code);
         break;
      case EXCEPTION_ILLEGAL_INSTRUCTION:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread tried to execute an invalid instruction.", error_code);
         break;
      case EXCEPTION_IN_PAGE_ERROR:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread tried to access a page that was not present, and the system was unable to load the page.", error_code);
         break;
      case EXCEPTION_INT_DIVIDE_BY_ZERO:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread tried to divide an integer value by an integer divisor of zero.", error_code);
         break;
      case EXCEPTION_INT_OVERFLOW:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The result of an integer operation caused a carry out of the most significant bit of the result.", error_code);
         break;
      case EXCEPTION_INVALID_DISPOSITION:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> An exception handler returned an invalid disposition to the exception dispatcher.", error_code);
         break;
      case EXCEPTION_NONCONTINUABLE_EXCEPTION:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread tried to continue execution after a noncontinuable exception occurred.", error_code);
         break;
      case EXCEPTION_PRIV_INSTRUCTION:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread tried to execute an instruction whose operation is not allowed in the current machine mode.", error_code);
         break;
      case EXCEPTION_SINGLE_STEP:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> A trace trap or other single - instruction mechanism signaled that one instruction has been executed.", error_code);
         break;
      case EXCEPTION_STACK_OVERFLOW:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> The thread used up its stack.", error_code);
         break;
      default:
         fprintf(fd, " -> Exception Code: 0x%08X\n -> Unknown exception", error_code);
         break;
      }
      fprintf(fd, "\n");
      fflush(fd);
      fclose(fd);
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void LOG_Exception(unsigned int error_code, char *msg)
{
   switch (error_code)
   {
   case EXCEPTION_ACCESS_VIOLATION:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread tried to read from or write to a virtual address for which it does not have the appropriate access.", error_code);
      break;
   case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread tried to access an array element that is out of boundsand the underlying hardware supports bounds checking.", error_code);
      break;
   case EXCEPTION_BREAKPOINT:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> A breakpoint was encountered.", error_code);
      break;
   case EXCEPTION_DATATYPE_MISALIGNMENT:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread tried to read or write data that is misaligned on hardware that does not provide alignment.", error_code);
      break;
   case EXCEPTION_FLT_DENORMAL_OPERAND:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> One of the operands in a floating - point operation is denormal. A denormal value is one that is too small to represent as a standard floating - point value.", error_code);
      break;
   case EXCEPTION_FLT_DIVIDE_BY_ZERO:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread tried to divide a floating - point value by a floating - point divisor of zero.", error_code);
      break;
   case EXCEPTION_FLT_INEXACT_RESULT:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The result of a floating - point operation cannot be represented exactly as a decimal fraction.", error_code);
      break;
   case EXCEPTION_FLT_INVALID_OPERATION:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> This exception represents any floating - point exception not included in this list.", error_code);
      break;
   case EXCEPTION_FLT_OVERFLOW:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The exponent of a floating - point operation is greater than the magnitude allowed by the corresponding type.", error_code);
      break;
   case EXCEPTION_FLT_STACK_CHECK:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The stack overflowed or underflowed as the result of a floating - point operation.", error_code);
      break;
   case EXCEPTION_FLT_UNDERFLOW:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The exponent of a floating - point operation is less than the magnitude allowed by the corresponding type.", error_code);
      break;
   case EXCEPTION_ILLEGAL_INSTRUCTION:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread tried to execute an invalid instruction.", error_code);
      break;
   case EXCEPTION_IN_PAGE_ERROR:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread tried to access a page that was not present, and the system was unable to load the page.", error_code);
      break;
   case EXCEPTION_INT_DIVIDE_BY_ZERO:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread tried to divide an integer value by an integer divisor of zero.", error_code);
      break;
   case EXCEPTION_INT_OVERFLOW:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The result of an integer operation caused a carry out of the most significant bit of the result.", error_code);
      break;
   case EXCEPTION_INVALID_DISPOSITION:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> An exception handler returned an invalid disposition to the exception dispatcher.", error_code);
      break;
   case EXCEPTION_NONCONTINUABLE_EXCEPTION:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread tried to continue execution after a noncontinuable exception occurred.", error_code);
      break;
   case EXCEPTION_PRIV_INSTRUCTION:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread tried to execute an instruction whose operation is not allowed in the current machine mode.", error_code);
      break;
   case EXCEPTION_SINGLE_STEP:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> A trace trap or other single - instruction mechanism signaled that one instruction has been executed.", error_code);
      break;
   case EXCEPTION_STACK_OVERFLOW:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> The thread used up its stack.", error_code);
      break;
   default:
      sprintf(msg, " -> Exception Code: 0x%08X\n -> Unknown exception", error_code);
      break;
   }
}
/* ----------------------------------------------------------------------------
   LOG_Open
   =======
Descripcion:
   En el caso de que se mantengan en disco más de 1 archivo (_NIFILES_LOG),
   esta función borra el más antiguo, y renombra el resto.
   ------------------------------------------------------------------------- */
void LOG_Open(char *str)
{
char str_char[255];
FILE *f = NULL;
time_t t;

   if (gb_log_enabled != 1) return;
   GetCurrentDirectory(255, str_char);
   gb_log_file_path = AnsiString(str_char) + "\\";

   if (FILE_LOG == "")
   {
      if (gb_log_file_path == "") FILE_LOG = "\\" + AnsiString(LOG_FILE_NAME);
      else FILE_LOG = gb_log_file_path + AnsiString(LOG_FILE_NAME);

      if ((f = fopen(FILE_LOG.c_str(), "wt")) != NULL)
      {
         t = time(NULL);
         strftime(str_char, 255, "%d/%m/%Y %H:%M:%S", localtime(&t));
         fprintf(f, "OPEN ERROR LOG FILE - %s\n", str_char);
         if (str != NULL) fprintf(f, "INTERPLIB Library Version: v%s", str);
         fprintf(f, "\n-----------------------------------------------------------------\n");
         fflush(f);
         fclose(f);
      }
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void LOG_Close(void)
{
FILE *f = NULL;
time_t t;
char str_char[255];

   if (gb_log_enabled != 1) return;

   if (FILE_LOG != "")
   {
      if ((f = fopen (FILE_LOG.c_str(), "at")) != NULL)
      {
         t = time(NULL);
         strftime(str_char, 255, "%d/%m/%Y %H:%M:%S", localtime(&t));
         fprintf (f, "\r\n-----------------------------------------------------------------");
         fprintf (f, "\nCLOSE LIBRARY ERROR LOG FILE - %s", str_char);
         fclose(f);
      }
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
T_MsgLog *LOG_CreateMsg (void)
{
T_MsgLog *result = NULL;

	if ((result = (T_MsgLog *)malloc(sizeof(T_MsgLog))) == NULL)
		return NULL;
	result->sig = NULL;
	result->ant = NULL;
   result->code = 0;
   result->date[0] = 0;
   result->msg[0] = 0;
   result->file[0] = 0;
   result->line = 0;
   result->function[0] = 0;
   result->win_last_error[0] = 0;
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int LOG_AddMsg (T_MsgLog *msg_log)
{
int i;
T_MsgLog *ptr = NULL, *ptr_root = NULL;

   return 0;
   if (msg_log == NULL) return 0;
   if (gb_log.size() == 0) gb_log.push_back(msg_log);
	else
	{
      if ((ptr_root = gb_log.back()) != NULL)
      {
         for ( i = 0,
               ptr = ptr_root;
                  ptr->sig != NULL &&
                  i < LOG_TRACE_SIZE;
                     i++,
                     ptr = ptr->sig);
         if (ptr->sig == NULL)
         {
            ptr->sig = msg_log;
            msg_log->ant = ptr;
         }
      }
	}
	return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int LOG_DeleteMsg(T_MsgLog *msg_log)
{
int i;
T_MsgLog *ptr = NULL, *ptr_del = NULL;

   return 0;
   if (msg_log == NULL) return 0;
   else
   {
      for (i = 0,
         ptr = msg_log;
         ptr != NULL &&
         i < LOG_TRACE_SIZE;
         i++)
      {
         ptr_del = ptr;
         ptr = ptr->sig;
         free(ptr_del);
      }
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int LOG_DeleteMsg(int code, int line)
{
   int i;

   return 0;
   for (i = 0; i < gb_log.size(); i++)
   {
      if (gb_log[i] == NULL) gb_log.erase(gb_log.begin() + i);
      else
      {
         if (gb_log[i]->code == code && gb_log[i]->line == line)
         {
            LOG_DeleteMsg(gb_log[i]);
            gb_log.erase(gb_log.begin() + i);
         }
      }
   }
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int LOG_DeleteMsg(void)
{
   int i;
   T_MsgLog* msg_free = NULL, * msg = NULL;

   return 0;
   for (i = 0; i < gb_log.size(); i++)
   {
      for (msg = gb_log[i]; msg != NULL;)
      {
         msg_free = msg;
         msg = msg->sig;
         free(msg_free);
      }
   }
   gb_log.clear();
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool LOG_MsgExists(int code, int line)
{
   int i;
   bool result = false;

   return false;
   for (i = 0; !result && i < gb_log.size(); i++)
   {
      if (gb_log[i] != NULL)
      {
         if (gb_log[i]->code == code && gb_log[i]->line == line)
            result = true;
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int LOG_PrintMessageError(char* file)
{
   int i;
   FILE* f = NULL;

   return 0;
   if ((f = fopen(file, "wt")) == NULL) return ECOM_PathFile;

   for (i = 0; i < gb_log.size(); i++)
   {
      if (gb_log[i] != NULL)
      {
         fprintf(f, "\r\n%s", gb_log[i]->date);
         fprintf(f, "(App Error Code:  %d) ", gb_log[i]->code);
         fprintf(f, gb_log[i]->msg);
         if (gb_log[i]->win_last_error[0] != 0)
            fprintf(f, "\r\n      %s", gb_log[i]->win_last_error);
         else fprintf(f, "\r\n");
         fprintf(f, "      FILE:     %s ", gb_log[i]->file);
         fprintf(f, "\r\n      LINE:     %d ", gb_log[i]->line);
         fprintf(f, "\r\n      FUNCTION: %s ", gb_log[i]->function);
         fprintf(f, "\r\n");
         fflush(f);
      }
   }
   fclose(f);
   return 0;
}
/* ---------------------------------------------------------------------------
   log_err
   =======
Descripcion:
   Escribe en el archivo .log, la información del error generado.
   El formato de la información que se incluye en el archivo .log es:

09-07-2008 12:30:01 (App Error Code:   "code") "msg"
                    (Win32 Error Code: x) Texto de error Win32.
                    FILE:     "file"
                    LINE:     "line"
                    FUNCTION: "func"

Parametros:
   msg:
   	Mensaje de error.
   code:
   	Código de error.
   exception:
   	0 --> No se ha producido una exepción
   	1 --> Se ha producido una exepción
   exception_vcl:
   	Puntero a la excepción VCL
   exception_cpp:
   	Puntero a la excepción estandar C++
   iteration:
   	indice de la iteración del bucle ne la que se encuentra
   line:
   	línea de código fuente.
   file:
   	Nombre del archivo del código fuente
   func:
   	Nombre de la función.

Devuelve: El código pasado como parámetro 'code'.
   ------------------------------------------------------------------------- */
float log	(	char *msg_err,
               float code_parameter,
               bool exception_type,
               exception* e,
               int iteration,
               unsigned long line,
               char *file,
               char *func)
{  
LPVOID lpMsgBuf;
LPVOID lpDisplayBuf;
DWORD error;
FILE *fd = NULL;
char mode[5];
time_t t;
T_MsgLog *msg_log = NULL;
int code = Round32(code_parameter);

   if (gb_log_enabled != 1) return code_parameter;
   if (code < 0)
   {
      error = GetLastError();
      if (error != 0)
      {
         FormatMessage(
            FORMAT_MESSAGE_ALLOCATE_BUFFER |
            FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
            NULL,
            error,
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            (LPTSTR) &lpMsgBuf,
            0, NULL );

         lpDisplayBuf = (LPVOID)LocalAlloc (LMEM_ZEROINIT, lstrlen((LPCTSTR)lpMsgBuf) * sizeof(TCHAR));
      }

      if (FILE_LOG == "")
      {
         if (gb_log_file_path == "") FILE_LOG = "\\" + AnsiString(LOG_FILE_NAME);
         else FILE_LOG = gb_log_file_path + AnsiString(LOG_FILE_NAME);
         strcpy(mode, "wt");
      }
      else strcpy(mode, "at");

      if (gb_log_enabled == 1) fd = fopen(FILE_LOG.c_str(), mode);

      time(&t);
      if (fd != NULL) fseek(fd, 0, SEEK_END);

      if (fd != NULL) fprintf(fd, "\r\n%s", ctime(&t));
      if (msg_log != NULL) sprintf(msg_log->date, "%s", ctime(&t));

      if (code)
      {
         if (fd != NULL) fprintf(fd, "(App Error Code:  %d) ", code);
         if (msg_log != NULL) msg_log->code = code;
      }
      if (msg_err != NULL)
      {
         if (gb_log_last_error_enabled)
         {
            gb_last_error_code = code;
            gb_last_error_msg = AnsiString(msg_err);
         }
         if (fd != NULL) fprintf(fd, msg_err);
         if (msg_log != NULL) strcpy(msg_log->msg, msg_err);
      }
      if (iteration >= 0)
      {
         if (fd != NULL) fprintf(fd, " --> Iteration: %d ", iteration);
      }
      if (exception_type)
      {
         if (e != NULL)
         {
            if (fd != NULL) fprintf(fd, "(EXCEPTION): %s", e->what());
         }
         else
         {
            if (fd != NULL) fprintf(fd, "(EXCEPTION: NO CATCHING)");
         }
      }
      if (error != 0)
      {
         if (fd != NULL) fprintf(fd, "\r\n                    (Win32 Error Code: %d) %s\r\n", error, (char*)lpDisplayBuf);
         if (msg_log != NULL) sprintf(msg_log->win_last_error, "(Win32 Error Code: %d) %s\r\n", error, (char*)lpDisplayBuf);
      }
      else if (fd != NULL) fprintf(fd, "\r\n");
      if (file != NULL)
      {
         if (fd != NULL) fprintf(fd, "                    FILE:     %s ", file);
         if (msg_log != NULL) sprintf(msg_log->file, "%s", file);
      }
      if (line != 0)
      {
         if (fd != NULL) fprintf(fd, "\r\n                    LINE:     %d ", line);
         if (msg_log != NULL) msg_log->line = line;
      }
      if (func != NULL)
      {
         if (fd != NULL) fprintf(fd, "\r\n                    FUNCTION: %s ", func);
         if (msg_log != NULL) sprintf(msg_log->function, "%s", func);
      }
      if (fd != NULL)
      {
         fprintf(fd, "\r\n");
         fflush(fd);
         fclose(fd);
      }
      if (error != 0)
      {
         LocalFree(lpMsgBuf);
         LocalFree(lpDisplayBuf);
      }
      SetLastError(0);
   }
   return code_parameter;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float log_err	(	char *msg_err,
						float code,
                  bool exception_type,
                  exception* e,
                  int iteration,
            	   unsigned long line,
               	char *file,
	               char *func)
{
   return log (   msg_err,
						code,
         	      exception_type,
                  e,
                  iteration,
            	   line,
               	file,
	               func);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int log_err(char* msg_err,
   int code,
   bool exception_type,
   exception* e,
   int iteration,
   unsigned long line,
   char* file,
   char* func)
{
   return (int)log(msg_err,
      (float)code,
      exception_type,
      e,
      iteration,
      line,
      file,
      func);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long log_err(char* msg_err,
   long code,
   bool exception_type,
   exception* e,
   int iteration,
   unsigned long line,
   char* file,
   char* func)
{
   return (long)log(msg_err,
      (float)code,
      exception_type,
      e,
      iteration,
      line,
      file,
      func);
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void log_msg (char *msg_err)
{
   if (gb_log_enabled == 0) return;
	log (msg_err);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int LOG_GetEnabledFile(void)
{
   return gb_log_enabled;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void LOG_SetEnabledFile(int data)
{
   gb_log_enabled = data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int LOG_GetEnabledLastError(void)
{
   return gb_log_enabled ? 1 : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void LOG_SetEnabledLastError(int data)
{
   gb_log_last_error_enabled = data == 1;
}
