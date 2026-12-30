// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <stdio.h>
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "hwdef.h"
#include "hwusc_config.h"
#include "hwusc_config_v0.h"
#include "hwreg_v1.h"
#include "hw_v1.h"
#include "errhw.h"
#include "log.h"
#include "fileformat.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

THWUSC_ConfigData gb_hwusc_cfg;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 HW_SaveConfig (TFileStream *f, int64 file_position)
{
int64 n_bytes, new_file_position;
uint8 data;
uint32 data_size;
int i, j, result, data_int;
float data_float;
unsigned short aux_us;
int aux_i, n_encoder;
time_t fh;
char str[255], api_version[255];

	if (f == NULL) return ELOG(charEHW_FILE,EHW_FILE);

   if (file_position > 0)
   {
      if (f->Seek(file_position, soBeginning) != file_position)
         return ELOG(charEHW_FILE,EHW_FILE);
   }
   else
   {
      if (f->Seek((int64)0, soEnd) != f->Size) return ELOG(charEHW_FILE,EHW_FILE);
   }

// _____________________________________________________________________________
// ----- Mark File Start

   data = HWUSC_CFG_iCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);

   n_bytes = HWUSC_CFG_SIZE + 1;
	if (FS_Write(f,(char*)HWUSC_CFG, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   strcpy(str,(char*)HWUSC_CFG_VERSION);
   if ((result = WriteField (f, str, (unsigned long)strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, HWUSC_CFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

   if ((result = WriteField (f, str, (unsigned long)strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Config Data

// Numero de Canales
   if ((result = WriteField (f, (int)HW_NUM_CHANNEL)) < 0) return RLOG(result);

// Registros HW Ultrascope
   if ((result = WriteField (f, (char *)&hwREG, sizeof(TCh))) < 0) return RLOG(result);

// Registros Load Ultrascope
   if ((result = WriteField (f, (char *)&ChREG, sizeof(TCh) * HW_NUM_CHANNEL)) < 0) return RLOG(result);

// Canal activo
   if ((result = WriteField (f, CH)) < 0) return RLOG(result);

// Low Frequency System
   if ((result = WriteField (f, gb_usc_low_frequency_system)) < 0) return RLOG(result);

// Variables de actualizacón de registros
   if ((result = WriteField (f, ChangeWRCO)) < 0) return RLOG(result);
   if ((result = WriteField (f, ChangeWMM)) < 0) return RLOG(result);
   if ((result = WriteField (f, ChangeWMC)) < 0) return RLOG(result);
   if ((result = WriteField (f, ChangeWNTR)) < 0) return RLOG(result);
   if ((result = WriteField (f, ChangeWINT0)) < 0) return RLOG(result);
   if ((result = WriteField (f, ChangeWINT1)) < 0) return RLOG(result);
   if ((result = WriteField (f, ChangeWTS)) < 0) return RLOG(result);
   if ((result = WriteField (f, ChangeWCAT)) < 0) return RLOG(result);
   if ((result = WriteField (f, ChangeWAX0)) < 0) return RLOG(result);
   if ((result = WriteField (f, ChangeWAX1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = HWUSC_CFG_SIZE + 1;
	if (FS_Write(f,(char*)HWUSC_CFG, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);

	data = HWUSC_CFG_fCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);

	return f->Position;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 HW_LoadConfigData (TFileStream *f)
{
uint8 data;
float fdata;
uint32 data_size, n_ch;
int result, data_int, i, j, n_encoder, hw_type;
char str[255];
int64 n_bytes;

	if (f == NULL) return ELOG(charEHW_FILE,EHW_FILE);

// _____________________________________________________________________________
// ----- DATE, TIME

   if ((result = ReadField (f, str, 255)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Config Data

// Numero de Canales
   if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);
   if (data_int != HW_NUM_CHANNEL) return ELOG(charEHW_FILE,EHW_FILE);

// Registros HW Ultrascope
   if ((result = ReadField (f, (char *)&gb_hwusc_cfg.hwREG, sizeof(TCh))) < 0) return RLOG(result);
   if (result != sizeof(TCh)) return ELOG(charEHW_FILE,EHW_FILE);

//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_iCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((ULONG*)&data_size,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data_size != sizeof(TCh)) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
//    if (fread((TCh*)&gb_hwusc_cfg.hwREG,data_size,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Registros Load Ultrascope
   if ((result = ReadField (f, (char *)&gb_hwusc_cfg.ChREG, sizeof(TCh)*HW_NUM_CHANNEL)) < 0) return RLOG(result);
   if (result != sizeof(TCh)*HW_NUM_CHANNEL) return ELOG(charEHW_FILE,EHW_FILE);

//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((ULONG*)&data_size,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data_size != sizeof(TCh)*HW_NUM_CHANNEL) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
//    if (fread((TCh*)&gb_hwusc_cfg.ChREG,data_size,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Canal activo
   if ((result = ReadField (f, &gb_hwusc_cfg.CH)) < 0) return RLOG(result);

//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((WORD*)&gb_hwusc_cfg.CH,sizeof(WORD),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Low Frequency System
   if ((result = ReadField (f, &gb_hwusc_cfg.low_frequency_system)) < 0) return RLOG(result);

//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.low_frequency_system,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Variables de actualizacón de registros
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWRCO)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWMM)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWMC)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWNTR)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWINT0)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWINT1)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWTS)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWCAT)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWAX0)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_hwusc_cfg.ChangeWAX1)) < 0) return RLOG(result);

//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWRCO,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWMM,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWMC,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWNTR,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWINT0,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWINT1,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWTS,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWCAT,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWAX0,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((int*)&gb_hwusc_cfg.ChangeWAX1,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
//    if (data != HWUSC_CFG_fCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = HWUSC_CFG_SIZE + 1;
   memset(str, 0, n_bytes);
   if (f->Read((char*)str, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);
   if (strcmp(str,HWUSC_CFG) != 0) return ELOG(charEHW_FILE,EHW_FILE);

   n_bytes = sizeof(data);
   if (f->Read((char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);
   if (data != HWUSC_CFG_fCFG) return ELOG(charEHW_FILE,EHW_FILE);

   return f->Position;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 HW_LoadConfig (char *file, int64 file_position)
{
int64 new_file_position;
int id_version = -1, result;
char data;
char str[255];
int64 n_bytes;
TFileStream *f = NULL;

	if (file == NULL) return ELOG(charEHW_FILE,EHW_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEHW_FILE,EHW_FILE);

   if ((f = OpenFileStream(file, FS_OpenRead)) == NULL) return ELOG(charEHW_FILE, EHW_FILE);

try
{
//   if ((f = new TFileStream(file, FS_OpenRead)) == NULL) return ELOG(charEHW_FILE, EHW_FILE);

	if (file_position >= 0)
   {
      if (f->Seek(file_position, soBeginning) != file_position) return ELOG(charEHW_FILE,EHW_FILE);
   }
   else
   {
      if (f->Seek((int64)0, soEnd) != f->Size) return ELOG(charEHW_FILE,EHW_FILE);
   }

// _____________________________________________________________________________
// ----- Mark File Start

   n_bytes = sizeof(data);
	if (f->Read((char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWUSC_CFG_iCFG) return ELOG(charEHW_FILE,EHW_FILE);

   n_bytes = HWUSC_CFG_SIZE + 1;
	memset(str, 0, n_bytes);
	if (f->Read((char*)str, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);
	if (strcmp(str,HWUSC_CFG) != 0) return ELOG(charEHW_FILE,EHW_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   if ((result = ReadField (f, str, 255)) < 0)
   {
      if (f != NULL)
      {
         FlushFileBuffers((HANDLE)f);
         delete f;
      }
      f = NULL;
	   if ((new_file_position = HW_LoadConfig_v0(file, NULL, file_position)) < 0)
         return RLOG((int)new_file_position);
      return new_file_position;
   }

// ----- Format File

   if (str[15] == '2')
   {
	   if ((new_file_position = HW_LoadConfigData(f)) < 0)
         return RLOG((int)new_file_position);
   }
   else
   {
      if (f != NULL)
      {
         FlushFileBuffers((HANDLE)f);
         delete f;
      }
      f = NULL;
	   if ((new_file_position = HW_LoadConfig_v0(file, NULL, file_position)) < 0)
         return RLOG((int)new_file_position);
   }

//   if ((result = HWUSC_SetConfig()) < 0)
//      return RLOG(result);
}
__finally
{
   if (f != NULL)
   {
      FlushFileBuffers((HANDLE)f);
      delete f;
   }
   f = NULL;
}
   return new_file_position;
}


