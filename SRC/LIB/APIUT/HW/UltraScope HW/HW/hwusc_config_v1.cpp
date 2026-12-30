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
#include "hwusc_config_v1.h"
#include "hwusc_config_v0.h"
#include "hwreg_v1.h"
#include "hw_v1.h"
#include "errhw.h"
#include "log.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

//THWUSC_ConfigData gb_hwusc_cfg;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

int HWUSC_SetConfig(void);

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_SaveConfig_v1 (char *file, long file_position)
{
FILE *f = NULL;
long new_file_position;
uint8 data;
uint32 data_size;
int i, j, result, data_int;
float data_float;
unsigned short aux_us;
int aux_i, n_encoder;
time_t fh;
char str[255], api_version[255];

	if (file == NULL) return ELOG(charEHW_FILE,EHW_FILE);

	if (file_position == 0)
   {
   	if ((f = fopen(file,"wb")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);
   }
   else
	{
   	if ((f = fopen(file,"ab")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);
      if (file_position > 0)
      {
         if (fseek(f, file_position, SEEK_SET) != 0) return ELOG(charEHW_FILE,EHW_FILE);
      }
   }

// _____________________________________________________________________________
// ----- Configuration File Start

	data = HWUSC_CFG_iCFG;
	fwrite((char*)&data,1,1,f);
   fwrite((char*)HWUSC_CFG,HWUSC_CFG_SIZE+1,1,f);

// _____________________________________________________________________________
// ----- Configuration File Version

	data = HWUSC_CFG_iCAMPO;
	fwrite((char*)&data,1,1,f);

   strcpy(str,(char*)HWUSC_CFG_VERSION);
	fwrite((char*)str,HWUSC_CFG_VERSION_SIZE+1,1,f);

	data = HWUSC_CFG_fCAMPO;
	fwrite((char*)&data,1,1,f);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, HWUSC_CFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

	data = HWUSC_CFG_iCAMPO;
	fwrite((char*)&data,1,1,f);

   data_size = (unsigned long)strlen(str)+1;
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((char*)&str,data_size,1,f);

	data = HWUSC_CFG_fCAMPO;
	fwrite((char*)&data,1,1,f);

// Numero de Canales
    data = HWUSC_CFG_iCAMPO;
    fwrite((char*)&data,1,1,f);
    data = HW_NUM_CHANNEL;
    fwrite((char*)&data,1,1,f);
    data = HWUSC_CFG_fCAMPO;
    fwrite((char*)&data,1,1,f);

// Registros HW Ultrascope
    data = HWUSC_CFG_iCAMPO;
    fwrite((char*)&data,1,1,f);
    data_size = sizeof(TCh);
    fwrite((ULONG*)&data_size,sizeof(ULONG),1,f);
    fwrite((TCh*)&hwREG,data_size,1,f);

// Registros Load Ultrascope
    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    data_size = sizeof(TCh)*HW_NUM_CHANNEL;
    fwrite((ULONG*)&data_size,sizeof(ULONG),1,f);
    fwrite((TCh*)&ChREG,data_size,1,f);

// Canal activo
    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((WORD*)&CH,sizeof(WORD),1,f);

// Low Frequency System
    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&gb_usc_low_frequency_system,sizeof(int),1,f);

// Variables de actualizacón de registros
    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWRCO,sizeof(int),1,f);

    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWMM,sizeof(int),1,f);

    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWMC,sizeof(int),1,f);

    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWNTR,sizeof(int),1,f);

    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWINT0,sizeof(int),1,f);

    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWINT1,sizeof(int),1,f);

    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWTS,sizeof(int),1,f);

    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWCAT,sizeof(int),1,f);

    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWAX0,sizeof(int),1,f);

    data = HWUSC_CFG_PARAM;
    fwrite((char*)&data,1,1,f);
    fwrite((int*)&ChangeWAX1,sizeof(int),1,f);
    data = HWUSC_CFG_fCAMPO;
    fwrite((char*)&data,1,1,f);

// _____________________________________________________________________________
// ----- Configuration File End

   fwrite((char*)HWUSC_CFG,HWUSC_CFG_SIZE+1,1,f);
	data = HWUSC_CFG_fCFG;
	fwrite((char*)&data,1,1,f);

	fgetpos(f,(fpos_t*)&new_file_position);
	fclose(f);

	return new_file_position;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long HW_LoadConfigMem_v1 (char *file, char *date, long file_position)
{
FILE *f = NULL;
long new_file_position;
uint8 data;
float fdata;
uint32 data_size, n_ch;
int data_int;
char str[255];
char d[255];
int result;
int i, j, n_encoder;
int hw_type;

	if (file == NULL) return ELOG(charEHW_FILE,EHW_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEHW_FILE,EHW_FILE);
	if ((f = fopen(file,"rb")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);

__try
{
	if (file_position >= 0)
   {
      if (fseek(f, file_position, SEEK_SET) != 0) return ELOG(charEHW_FILE,EHW_FILE);
   }
	else
   {
      if (fseek(f, 0, SEEK_END) != 0) return ELOG(charEHW_FILE,EHW_FILE);
   }

// _____________________________________________________________________________
// ----- DATE, TIME

   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWUSC_CFG_iCAMPO) return ELOG(charEHW_FILE,EHW_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (fread((char*)d,data_size,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);

	if (fread((int*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWUSC_CFG_fCAMPO) return ELOG(charEHW_FILE,EHW_FILE);

// Numero de Canales
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_iCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HW_NUM_CHANNEL) {fclose(f); return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_fCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Registros HW Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_iCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((ULONG*)&data_size,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data_size != sizeof(TCh)) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    if (fread((TCh*)&gb_hwusc_cfg.hwREG,data_size,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Registros Load Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((ULONG*)&data_size,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data_size != sizeof(TCh)*HW_NUM_CHANNEL) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    if (fread((TCh*)&gb_hwusc_cfg.ChREG,data_size,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Canal activo
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((WORD*)&gb_hwusc_cfg.CH,sizeof(WORD),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Low Frequency System
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.low_frequency_system,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Variables de actualizacón de registros
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWRCO,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWMM,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWMC,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWNTR,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWINT0,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWINT1,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWTS,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWCAT,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWAX0,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&gb_hwusc_cfg.ChangeWAX1,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWUSC_CFG_fCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// _____________________________________________________________________________
// ----- Configuration File End

	if (fread((char*)str,HWUSC_CFG_SIZE+1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
   if (strcmp(str,HWUSC_CFG) != 0) return ELOG(charEHW_FILE,EHW_FILE);
   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWUSC_CFG_fCFG) return ELOG(charEHW_FILE,EHW_FILE);

	fgetpos(f,(fpos_t*)&new_file_position);
	fclose(f);
   f = NULL;

	if (date != NULL) memcpy(date, d, HWUSC_CFG_SIZE_DATE);
}
__finally
{
   if (f != NULL) fclose(f);
}
   return new_file_position;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long HW_LoadConfig_v1 (char *file, char *date, long file_position)
{
long new_file_position;
int result;
char data;
FILE *f = NULL;
char version[255];
char str[255];

	memset(str, 0, HWUSC_CFG_SIZE+1);

	if (file == NULL) return ELOG(charEHW_FILE,EHW_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEHW_FILE,EHW_FILE);
	if ((f = fopen(file,"rb")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);

try
{
	if (file_position >= 0)
   {
      if (fseek(f, file_position, SEEK_SET) != 0) return ELOG(charEHW_FILE,EHW_FILE);
   }
	else
   {
      if (fseek(f, 0, SEEK_END) != 0) return ELOG(charEHW_FILE,EHW_FILE);
   }

// _____________________________________________________________________________
// ----- Configuration File Start

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWUSC_CFG_iCFG) return ELOG(charEHW_FILE,EHW_FILE);
	if (fread((char*)str,HWUSC_CFG_SIZE+1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
   if (strcmp(str,HWUSC_CFG) != 0) return ELOG(charEHW_FILE,EHW_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWUSC_CFG_iCAMPO) return ELOG(charEHW_FILE,EHW_FILE);

	if (fread((char*)version,HWUSC_CFG_VERSION_SIZE+1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWUSC_CFG_fCAMPO)
   {
      fclose(f);
      f = NULL;
	   if ((new_file_position = HW_LoadConfig_v0(file, date, file_position)) < 0)
         return RLOG((int)new_file_position);
      return new_file_position;
   }

   fgetpos(f,&new_file_position);
   fclose(f);
   f = NULL;

// ----- Format File

   if (version[15] == '1')
   {
	   if ((new_file_position = HW_LoadConfigMem_v1(file, date, new_file_position)) < 0)
         return RLOG((int)new_file_position);
   }
   else
   {
	   if ((new_file_position = HW_LoadConfig_v0(file, date, file_position)) < 0)
         return RLOG((int)new_file_position);
   }

   if ((result = HWUSC_SetConfig()) < 0)
      return RLOG(result);
}
__finally
{
   if (f != NULL) fclose(f);
}
   return new_file_position;
}


