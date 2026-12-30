// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "uscconfig_v1.h"
#include "uscconfig_v0.h"
#include "hwusc_config_v1.h"
#include "usccalgain.h"

#include "errusc.h"
#include "usc.h"
#include "uscreg.h"
#include "log.h"
#include "hw_v1.h"
#include "hwreg_v1.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

TUSC_ConfigData_v1 gb_usc_cfg_v1;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

int USC_SetConfig_v1 (void);

/* ----------------------------------------------------------------------
   USC_SaveConfig
   ==============
Descripcion:
   Salva la configuracion actual en una archivo.

Parametros:
   (*file): Nombre del archivo

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
long USC_SaveConfig_v1 (char *file, long file_position)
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
char str[255];

	if (file == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);

	if (file_position == 0)
   {
   	if ((f = fopen(file,"wb")) == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);
   }
   else
	{
   	if ((f = fopen(file,"ab")) == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);
      if (file_position > 0)
      {
         if (fseek(f, file_position, SEEK_SET) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);
      }
   }

// _____________________________________________________________________________
// ----- Configuration File Start

	data = USCCFG_v1_iCFG;
	fwrite((char*)&data,1,1,f);
   fwrite((char*)USCCFG_v1,USCCFG_v1_SIZE+1,1,f);

// _____________________________________________________________________________
// ----- Configuration File Version

	data = USCCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,f);

   strcpy(str,(char*)USCCFG_v1_VERSION);
	fwrite((char*)str,USCCFG_v1_VERSION_SIZE+1,1,f);

	data = USCCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,f);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, USCCFG_v1_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

	data = USCCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,f);

   data_size = strlen(str)+1;
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((char*)&str,data_size,1,f);

	data = USCCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,f);

// _____________________________________________________________________________
// ----- USC library Version

	data = USCCFG_v1_iCAMPO;
	fwrite((char*)&data,1,1,f);

   strcpy(str,"USC v");
   strcat(str, _USC_VERSION_DLL);
   data_size = strlen(str)+1;
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((char*)str,data_size,1,f);

	data = USCCFG_v1_fCAMPO;
	fwrite((char*)&data,1,1,f);

// Datos de informacion Ultrascope
    data = USCCFG_v1_iCAMPO;
    fwrite((char*)&data,1,1,f);

    data_size = sizeof(TUSCInfo);
    fwrite((ULONG*)&data_size,sizeof(ULONG),1,f);
    fwrite((TUSCInfo*)&USCInfo,data_size,1,f);

    data = USCCFG_v1_fCAMPO;
    fwrite((char*)&data,1,1,f);

// Registros HW Ultrascope
    data = USCCFG_v1_iCAMPO;
    fwrite((char*)&data,1,1,f);

    data_size = sizeof(TChannel);
    fwrite((ULONG*)&data_size,sizeof(ULONG),1,f);
    fwrite((TChannel*)&USC,data_size,1,f);

    data = USCCFG_v1_fCAMPO;
    fwrite((char*)&data,1,1,f);

// Registros Load Ultrascope
    data = USCCFG_v1_iCAMPO;
    fwrite((char*)&data,1,1,f);

    data_size = sizeof(TChannel)*USC_NUM_CHANNEL;
    fwrite((ULONG*)&data_size,sizeof(ULONG),1,f);
    fwrite((TChannel*)&Ch,data_size,1,f);

    data = USCCFG_v1_fCAMPO;
    fwrite((char*)&data,1,1,f);

// Registros Load Ultrascope comunes a los canales
    data = USCCFG_v1_iCAMPO;
    fwrite((char*)&data,1,1,f);

    data_size = sizeof(TCommon);
    fwrite((ULONG*)&data_size,sizeof(ULONG),1,f);
    fwrite((TCommon*)&COM,data_size,1,f);

    data = USCCFG_v1_fCAMPO;
    fwrite((char*)&data,1,1,f);

// Curva de ganancia
    data = USCCFG_v1_iCAMPO;
    fwrite((char*)&data,1,1,f);

    data_size = sizeof(TCalGain)*USC_NUM_CHANNEL;
    fwrite((ULONG*)&data_size,sizeof(ULONG),1,f);
    fwrite((TCalGain*)&CalGain,data_size,1,f);

    data = USCCFG_v1_fCAMPO;
    fwrite((char*)&data,1,1,f);

// _____________________________________________________________________________
// ----- Configuration File End

   fwrite((char*)USCCFG_v1,USCCFG_v1_SIZE+1,1,f);
	data = USCCFG_v1_fCFG;
	fwrite((char*)&data,1,1,f);

// EEPROM ______________________________________________________________________
// ----- Configuration File Start

	data = USCCFG_v1_iCFG;
	fwrite((char*)&data,1,1,f);
   fwrite((char*)USCCFG_v1_EEP,USCCFG_v1_EEP_SIZE+1,1,f);

   // Memoria EEPROM
   data = USCCFG_v1_iCAMPO;
   fwrite((char*)&data,1,1,f);

//   if (gb_usc_eeprom.ok && gb_usc_eeprom.n_data > 0)
   if (gb_usc_eeprom.n_data > 0)
   {
      data_size = gb_usc_eeprom.n_data;
      fwrite((ULONG*)&data_size,sizeof(ULONG),1,f);
      fwrite((char *)&gb_usc_eeprom.data[0],data_size,1,f);
   }
   else
   {
      data_size = 0;
      fwrite((ULONG*)&data_size,sizeof(ULONG),1,f);
   }

   data = USCCFG_v1_fCAMPO;
   fwrite((char*)&data,1,1,f);

// EEPROM ______________________________________________________________________
// ----- Configuration File End

   fwrite((char*)USCCFG_v1_EEP,USCCFG_v1_EEP_SIZE+1,1,f);
	data = USCCFG_v1_fCFG;
	fwrite((char*)&data,1,1,f);

   fgetpos(f,(fpos_t*)&new_file_position);
	fclose(f);

// ===> PARAMETROS HARDWARE

   if ((new_file_position = HW_SaveConfig_v1(file, new_file_position)) < 0)
      return (int)RLOG((int)new_file_position)

	return new_file_position;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long USC_LoadConfigMem_v1 (char *file, char *date, long file_position)
{
FILE *f;
long new_file_position;
BYTE data;
ULONG data_ulong;
char d[255], str[50];
int i, j;
unsigned long data_size;

	if (file == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEUSC_FILE,EUSC_FILE);
	if ((f = fopen(file,"rb")) == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);

try
{
	if (file_position >= 0)
   {
      if (fseek(f, file_position, SEEK_SET) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);
   }
	else
   {
      if (fseek(f, 0, SEEK_END) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);
   }

// _____________________________________________________________________________
// ----- DATE, TIME

   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_iCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (fread((char*)d,data_size,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);

	if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_fCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

// _____________________________________________________________________________
// ----- USC library Version

   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_iCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (fread((char*)str,data_size,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);

	if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_fCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

// Datos de informacion Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_iCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data_ulong != sizeof(TUSCInfo)) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (fread((TUSCInfo*)&gb_usc_cfg_v1.USCInfo,data_ulong,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_fCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

// Registros HW Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_iCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data_ulong != sizeof(TChannel)) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (fread((TChannel*)&gb_usc_cfg_v1.USC,data_ulong,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_fCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

// Registros Load Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_iCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data_ulong != sizeof(TChannel)*USC_NUM_CHANNEL) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (fread((TChannel*)&gb_usc_cfg_v1.Ch,data_ulong,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_fCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

// Registros Load Ultrascope comunes a los canales
    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_iCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data_ulong != sizeof(TCommon)) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (fread((TCommon*)&gb_usc_cfg_v1.COM,data_ulong,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_fCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

// Curva de ganancia
    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_iCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data_ulong != sizeof(TCalGain)*USC_NUM_CHANNEL) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (fread((TCalGain*)&gb_usc_cfg_v1.CalGain,data_ulong,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);

    if (fread((BYTE*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
    if (data != USCCFG_v1_fCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

// _____________________________________________________________________________
// ----- Configuration File End

	if (fread((char*)str,USCCFG_v1_SIZE+1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (strcmp(str,USCCFG_v1) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_fCFG) return ELOG(charEUSC_FILE,EUSC_FILE);

// EEPROM ______________________________________________________________________
// ----- Configuration File Start

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_iCFG) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (fread((char*)str,USCCFG_v1_EEP_SIZE+1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (strcmp(str,USCCFG_v1_EEP) != 0)
   {
      fgetpos(f,(fpos_t*)&new_file_position);
      fclose(f);
      f = NULL;

      if ((new_file_position = HW_LoadConfig_v1(file, date, new_file_position)) < 0)
         return (int)RLOG((int)new_file_position);

      if (date != NULL) memcpy(date, d, USCCFG_v1_SIZE_DATE);
      return new_file_position;
   }

   // Memoria EEPROM
   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_iCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

   if (fread((unsigned long *)&data_size,sizeof(unsigned long),1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (data_size > 0)
   {
      if (data_size > _EEP_SIZE) return ELOG(charEUSC_FILE,EUSC_FILE);
      gb_usc_cfg_v1.eeprom.data.resize(data_size);
	   if (fread((char*)&gb_usc_cfg_v1.eeprom.data[0],data_size,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
      gb_usc_cfg_v1.eeprom.ok = true;
      gb_usc_cfg_v1.eeprom.n_data = data_size;
   }

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_fCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

// EEPROM ______________________________________________________________________
// ----- Configuration File End

	if (fread((char*)str,USCCFG_v1_EEP_SIZE+1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (strcmp(str,USCCFG_v1_EEP) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_fCFG) return ELOG(charEUSC_FILE,EUSC_FILE);

	fgetpos(f,(fpos_t*)&new_file_position);
	fclose(f);
   f = NULL;

   if ((new_file_position = HW_LoadConfig_v1(file, date, new_file_position)) < 0)
      return (int)RLOG((int)new_file_position);

	if (date != NULL) memcpy(date, d, USCCFG_v1_SIZE_DATE);
}
__finally
{
   if (f != NULL) fclose(f);
}
   return new_file_position;
}
/* ----------------------------------------------------------------------
   USC_LoadConfig
   ==============
Descripcion:
   Carga la configuracion desde un archivo. El archivo debe haber sido creado
   previamente con la funcion 'USC_SaveConfig'.

Parametros:
   (*file): Nombre del archivo.
   (*date): Devuelve la fecha y hora en la que la configuracion fue salvada.
            El formato es una cadena de caracteres (dd/mm/YYYY HH:MM:SS).
            El tamaño de esta cadena debe ser de 20 caracteres.

Devuelve:
   - La última posición leida en el archivo.
   - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
long USC_LoadConfig_v1 (char *file, int *id_version, long file_position)
{
long new_file_position;
int result;
char data;
FILE *f = NULL;
char version[255];
char str[255];

	memset(str, 0, USCCFG_v1_SIZE+1);

	if (file == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEUSC_FILE,EUSC_FILE);
	if ((f = fopen(file,"rb")) == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);

try
{
	if (file_position >= 0)
   {
      if (fseek(f, file_position, SEEK_SET) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);
   }
	else
   {
      if (fseek(f, 0, SEEK_END) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);
   }

// _____________________________________________________________________________
// ----- Configuration File Start

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_iCFG) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (fread((char*)str,USCCFG_v1_SIZE+1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (strcmp(str,USCCFG_v1) != 0)
   {
      fclose(f);
      f = NULL;
      if ((new_file_position = USC_LoadConfig_v0(file, NULL, file_position)) < 0)
         return RLOG((int)new_file_position);
      return new_file_position;
   }

// _____________________________________________________________________________
// ----- Configuration File Version

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_iCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

	if (fread((char*)version,USCCFG_v1_VERSION_SIZE+1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_v1_fCAMPO) return ELOG(charEUSC_FILE,EUSC_FILE);

   fgetpos(f,&new_file_position);
   fclose(f);
   f = NULL;

// ----- Format File

   if (version[15] == '1')
   {
	   if ((new_file_position = USC_LoadConfigMem_v1(file, NULL, new_file_position)) < 0)
         return RLOG((int)new_file_position);
   }
   else
   {
	   if ((new_file_position = USC_LoadConfig_v0(file, NULL, file_position)) < 0)
         return RLOG((int)new_file_position);
   }

//   if ((result = USC_SetConfig_v1()) < 0) return RLOG(result);
}
__finally
{
   if (f != NULL) fclose(f);
}
   return new_file_position;
}

