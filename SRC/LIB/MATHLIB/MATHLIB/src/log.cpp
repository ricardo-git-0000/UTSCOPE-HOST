//#define NOMINMAX

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <windows.h>
#include <string>
//#include <dos.h>
#include <time.h>
//
using namespace std;

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ============================================================================

#include "log.h"
#include "mathlib.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define LOG_FILE_NAME   "LOG_MATHLIB.TXT"

// ____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ============================================================================


//string gb_log_file;
//string FILE_INFO = "";
//string gb_log_thread_file_path = string("ThreadStatus.txt");
string gb_log_file_path = "";
string gb_log_file = "";
//string gb_last_error_msg = "";
int gb_last_error_code = 0;
int gb_log_enabled = 1;
bool gb_log_last_error_enabled = true;


/* ----------------------------------------------------------------------------
   LOG_Open
   =======
Descripcion:
   En el caso de que se mantengan en disco más de 1 archivo (_NIFILES_LOG),
   esta función borra el más antiguo, y renombra el resto.
   ------------------------------------------------------------------------- */
void LOG_Open(void)
{
char str_char[255], math_version[255];
FILE *f = NULL;
time_t t;

   if (gb_log_enabled != 1) return;

   MATH_LibraryVersion(math_version);
   GetCurrentDirectory(255, str_char);
   //sprintf(gb_log_file_path,"%s\\", str_char);
   gb_log_file_path = "\\" + string(str_char);

   if (gb_log_file == "")
   {
      //if (strcmp(gb_log_file_path, "") == 0) sprintf(gb_log_file, "\\%s", LOG_FILE_NAME);
      //else sprintf(gb_log_file, "%s%s", gb_log_file_path, LOG_FILE_NAME);
      if (gb_log_file_path == "") gb_log_file =  "\\" + string(LOG_FILE_NAME);
      else gb_log_file =  gb_log_file_path + string(LOG_FILE_NAME);
       if ((f = fopen(gb_log_file.c_str(), "wt")) != NULL)
      {
         t = time(NULL);
         strftime(str_char, 255, "%d/%m/%Y %H:%M:%S", localtime(&t));
         fprintf(f, "OPEN ERROR LOG FILE - %s\n", str_char);
         fprintf(f, "STLIB Library Version: v%s", math_version);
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

   if (gb_log_file != "")
   {
      if ((f = fopen (gb_log_file.c_str(), "at")) != NULL)
      {
         t = time(NULL);
         strftime(str_char, 255, "%d/%m/%Y %H:%M:%S", localtime(&t));
         fprintf (f, "\r\n-----------------------------------------------------------------");
         fprintf (f, "\nCLOSE ERROR LOG FILE - %s", str_char);
         fclose(f);
      }
   }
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
               //bool exception_type,
               //exception* e,
               //int iteration,
               unsigned long line,
               char *file,
               char *func)
{  
FILE *fd = NULL;
char mode[5];
time_t t;
int code = (int)code_parameter;

   if (gb_log_enabled != 1) return code_parameter;
   if (code < 0)
   {
      if (gb_log_file == "") LOG_Open();
      strcpy(mode, "at");

      if (gb_log_enabled == 1)
      {
          fd = fopen(gb_log_file.c_str(), mode);
      }

      time(&t);
      if (fd != NULL) fseek(fd, 0, SEEK_END);

      if (fd != NULL) fprintf(fd, "\r\n%s", ctime(&t));

      if (code)
      {
         if (fd != NULL) fprintf(fd, "(App Error Code:  %d) ", code);
      }
      if (msg_err != NULL)
      {
         if (fd != NULL) fprintf(fd, msg_err);
      }
      if (file != NULL)
      {
         if (fd != NULL) fprintf(fd, "                    FILE:     %s ", file);
      }
      if (line != 0)
      {
         if (fd != NULL) fprintf(fd, "\r\n                    LINE:     %d ", line);
      }
      if (func != NULL)
      {
         if (fd != NULL) fprintf(fd, "\r\n                    FUNCTION: %s ", func);
      }
      if (fd != NULL)
      {
         fprintf(fd, "\r\n");
         fflush(fd);
         fclose(fd);
      }
   }
   return code_parameter;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float log_err	(	char *msg_err,
						float code,
                  //bool exception_type,
                  //exception* e,
                  //int iteration,
            	   unsigned long line,
               	char *file,
	               char *func)
{
   return log (   msg_err,
						code,
         	      //exception_type,
                  //e,
                  //iteration,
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
   //bool exception_type,
   //exception* e,
   //int iteration,
   unsigned long line,
   char* file,
   char* func)
{
   return (int)log(msg_err,
      (float)code,
      //exception_type,
      //e,
      //iteration,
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
   //bool exception_type,
   //exception* e,
   //int iteration,
   unsigned long line,
   char* file,
   char* func)
{
   return (long)log(msg_err,
      (float)code,
      //exception_type,
      //e,
      //iteration,
      line,
      file,
      func);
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
