// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "hwdsc_config_v1.h"
#include "hwdsc_config_v0.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_error_code.h"
#include "log.h"
//#include "hwdsc.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

TConfigData_v1 gb_cfg_v1;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

using namespace std;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_HW_SaveConfig_ChannelsReg_v1 (FILE *f)
{
uint8 data;
uint32 data_ulong;
int i, j, n_reg, n_ch, data_int;

	if (f == NULL) return ELOG(charEHW_FILE,EHW_FILE);

	data = HWDSC_v1_CFG_iCAMPO;
	fwrite((char*)&data,1,1,f);

// REGISTROS HARDWARE DE LOS CANALES

   // Número de canales del sistema
	data_ulong = sizeof(int);
	fwrite((uint32*)&data_ulong,sizeof(uint32),1,f);
	data_int = (int)hw_ch.size();
	fwrite((uint32*)&data_int,sizeof(int),1,f);

   // Número de registros locales
	data_ulong = sizeof(int);
	fwrite((uint32*)&data_ulong,sizeof(uint32),1,f);
	data_int = hw_ch[0]->GetRegistersNumber();
	fwrite((uint32*)&data_int,sizeof(int),1,f);

   // Registros locales
	data_ulong = sizeof(int);
	fwrite((uint32*)&data_ulong,sizeof(uint32),1,f);
   n_ch = (int)hw_ch.size();
	for (i=0; i<n_ch; i++)
   {
   	n_reg = hw_ch[i]->GetRegistersNumber();
   	for (j=0; j<n_reg; j++)
      {
   		data_ulong = hw_ch[i]->GetRegister(j);
			fwrite((uint32*)&data_ulong,sizeof(uint32),1,f);
      }
   }

// REGISTROS HARDWARE GLOBALES

   // Número de registros locales
	data_ulong = sizeof(int);
	fwrite((uint32*)&data_ulong,sizeof(uint32),1,f);
	n_reg = hw_gb.GetRegistersNumber();
	fwrite((uint32*)&n_reg,sizeof(int),1,f);

   // Registros locales
   for (j=0; j<n_reg; j++)
   {
      data_ulong = hw_gb.GetRegister(j);
      fwrite((uint32*)&data_ulong,sizeof(uint32),1,f);
   }

// REGISTROS SOFTWARE DE LOS CANALES

	data_ulong = sizeof(int);
	fwrite((uint32*)&data_ulong,sizeof(uint32),1,f);
	for (i=0; i<n_ch; i++)
   {
	   for (j=0; j<DSCHW_v1_N_GATES; j++)
   	{
      	data_int = hw_ch[i]->GetGateEnable(j);
			fwrite((uint32*)&data_int,sizeof(int),1,f);
      	data_int = hw_ch[i]->GetGateType(j);
			fwrite((uint32*)&data_int,sizeof(int),1,f);
   	}
   }

// REGISTROS SOFTWARE GLOBALES

   // High Voltage Code
	data_ulong = sizeof(int);
	fwrite((uint32*)&data_ulong,sizeof(uint32),1,f);
   data_int = hw_gb.GetPulseAmplitudeCode();
   fwrite((int*)&data_int,sizeof(int),1,f);

   data = HWDSC_v1_CFG_fCAMPO;
   fwrite((char*)&data,1,1,f);

   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_HW_LoadConfig_ChannelsReg_v1 (FILE *f)
{
uint8 data;
uint32 data_ulong, r;
int i, j, n_reg, data_int, n_ch;

	if (f == NULL) return ELOG(charEHW_FILE,EHW_FILE);

   if (fread((uint8*)&data,1,1,f) != 1) return EHW_FILE;
   if (data != HWDSC_v1_CFG_iCAMPO) return EHW_FILE;

   for (i=0; i<gb_cfg_v1.hw_ch.size(); i++) gb_cfg_v1.hw_ch[i].clear();
   gb_cfg_v1.hw_ch.clear();
   gb_cfg_v1.hw_gb.clear();

// REGISTROS HARDWARE DE LOS CANALES

   // Numero de canales
	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) return EHW_FILE;
   if (data_ulong != sizeof(int)) return EHW_FILE;
	if (fread((uint32*)&n_ch,sizeof(uint32),1,f) != 1) return EHW_FILE;

   // Numero de registros
	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) return EHW_FILE;
   if (data_ulong != sizeof(int)) return EHW_FILE;
	if (fread((uint32*)&n_reg,sizeof(uint32),1,f) != 1) return EHW_FILE;

   // registros de los canales
	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) return EHW_FILE;
   if (data_ulong != sizeof(uint32)) return EHW_FILE;

   gb_cfg_v1.hw_ch.resize(n_ch);
//   n_reg = hw_ch[0]->GetRegistersNumber();
	for (i=0; i<n_ch; i++)
   {
		for (j=0; j<n_reg; j++)
   	{
   		if (fread((uint32*)&r,sizeof(uint32),1,f) != 1) return EHW_FILE;
	      gb_cfg_v1.hw_ch[i].push_back(r);
      }
   }

// REGISTROS HARDWARE GLOBALES

   // Numero de registros
	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) return EHW_FILE;
   if (data_ulong != sizeof(int)) return EHW_FILE;
	if (fread((uint32*)&n_reg,sizeof(uint32),1,f) != 1) return EHW_FILE;

   // registros globales
//   n_reg = hw_gb.GetRegistersNumber();
   for (j=0; j<n_reg; j++)
   {
      if (fread((uint32*)&r,sizeof(uint32),1,f) != 1) return EHW_FILE;
		gb_cfg_v1.hw_gb.push_back(r);
   }

// REGISTROS SOFTWARE DE LOS CANALES
	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) return EHW_FILE;
   if (data_ulong != sizeof(int)) return EHW_FILE;
   gb_cfg_v1.gate_enable.resize(n_ch);
   gb_cfg_v1.gate_type.resize(n_ch);
	for (i=0; i<n_ch; i++)
	{
      gb_cfg_v1.gate_enable[i].clear();
      gb_cfg_v1.gate_type[i].clear();
      for (j=0; j<DSCHW_v1_N_GATES; j++)
      {
         if (fread((int*)&data_int,sizeof(int),1,f) != 1) return EHW_FILE;
         gb_cfg_v1.gate_enable[i].push_back(data_int);
         if (fread((int*)&data_int,sizeof(int),1,f) != 1) return EHW_FILE;
         gb_cfg_v1.gate_type[i].push_back(data_int);
      }
   }

// REGISTROS SOFTWARE GLOBALES

   // High Voltage Code
	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) return EHW_FILE;
   if (data_ulong != sizeof(int)) return EHW_FILE;
   if (fread((int*)&gb_cfg_v1.config_high_voltage_code,sizeof(int),1,f) != 1) return EHW_FILE;

   if (fread((uint8*)&data,1,1,f) != 1) return EHW_FILE;
	if (data != HWDSC_v1_CFG_fCAMPO) return EHW_FILE;

	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**
   MOD_SaveConfig
   ==============
Descripcion:
   Salva la configuracion actual en una archivo.

Parametros:
   (*file): Nombre del archivo
   (filepos): Posición dentro del archivo 'file'.

Devuelve: (Ver codigos de error en 'moderr.h')

*/
// -----------------------------------------------------------------------------
long DSC_SaveConfig_v1 (char *file, long filepos)
{
FILE *f = NULL;
uint8 data;
//uint32 data_ulong;
int result;
long pos;
char str[255];
time_t fh;
uint32 data_size;

	if (file == NULL) return ELOG(charEHW_FILE,EHW_FILE);

	if (filepos == 0)
   {
   	if ((f = fopen(file,"wb")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);
   }
   else
	{
   	if ((f = fopen(file,"ab")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);
      if (filepos > 0)
      {
         if (fseek(f, filepos, SEEK_SET) != 0) return ELOG(charEHW_FILE,EHW_FILE);
      }
   }

//   if (filepos == 0)
//   {
//   	if ((f = fopen(file,"wb")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);
//   }
//   else
//	{
//   	if ((f = fopen(file,"ab")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);
//   }
//
//	if (filepos >= 0)
//   {
//      if (fseek(f, filepos, SEEK_SET) != 0) return ELOG(charEHW_FILE,EHW_FILE);
//   }
//	else
//   {
////      if (fseek(f, filepos, SEEK_END) != 0) return ELOG(charEHW_FILE,EHW_FILE);
//      if (fseek(f, 0, SEEK_END) != 0) return ELOG(charEHW_FILE,EHW_FILE);
//   }

// _____________________________________________________________________________
// ----- Configuration File Start

	data = HWDSC_v1_CFG_iCFG;
	fwrite((char*)&data,1,1,f);
   fwrite((char*)HWDSC_v1_CFG,HWDSC_v1_CFG_SIZE+1,1,f);

// _____________________________________________________________________________
// ----- Configuration File Version

	data = HWDSC_v1_CFG_iCAMPO;
	fwrite((char*)&data,1,1,f);

   strcpy(str,(char*)HWDSC_v1_CFG_VERSION);
	fwrite((char*)str,HWDSC_v1_CFG_VERSION_SIZE+1,1,f);

	data = HWDSC_v1_CFG_fCAMPO;
	fwrite((char*)&data,1,1,f);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, HWDSC_v1_CFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

	data = HWDSC_v1_CFG_iCAMPO;
	fwrite((char*)&data,1,1,f);

   data_size = (unsigned long)strlen(str)+1;
	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((char*)&str,data_size,1,f);

	data = HWDSC_v1_CFG_fCAMPO;
	fwrite((char*)&data,1,1,f);

//Estructura con la representación de los regstros de los canales en memoria, en está es en la
// que se van cambiando los valores a actualizar
	if ((result = DSC_HW_SaveConfig_ChannelsReg_v1(f)) < 0) return RLOG(result);

// Fin de configuracion
	data = HWDSC_v1_CFG_fCFG;
	fwrite((char*)&data,1,1,f);
   fwrite((char*)HWDSC_v1_CFG,HWDSC_v1_CFG_SIZE+1,1,f);

   fgetpos(f,(fpos_t*)&pos);
   fclose(f);

	return pos;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadConfigData_v1 (FILE *f, char *date)
{
uint8 data;
//char d[HWDSC_v1_CFG_SIZE_DATE];
char str[HWDSC_v1_CFG_SIZE+1];
//uint32 data_ulong;
long result;
long pos;

	if ((result = DSC_HW_LoadConfig_ChannelsReg_v1(f)) < 0)
      return (int)RLOG((int)result);

// Fin de configuracion
	if (fread((uint8*)&data,1,1,f) != 1) return EHW_FILE;
	if (data != HWDSC_v1_CFG_fCFG) return EHW_FILE;
	if (fread((char*)str,HWDSC_v1_CFG_SIZE+1,1,f) != 1) return EHW_FILE;
	if (strcmp(str,HWDSC_v1_CFG) != 0) return EHW_FILE;

	fgetpos(f,(fpos_t*)&pos);
//	fclose(f);

//	if (date != NULL) memcpy(date, d, HWDSC_v1_CFG_SIZE_DATE);

	return pos;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadConfig_v1 (char *file, int *id_version, long filepos)
{
long file_pos;
//int result;
char data;
FILE *f = NULL;
char version[255];
char d[255];
char str[255];
uint32 data_size;

   if (id_version != NULL) *id_version = -1;
	memset(str, 0, HWDSC_v1_CFG_SIZE+1);

	if (file == NULL) return ELOG(charEHW_FILE,EHW_FILE);

	if ((f = fopen(file,"rb")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);

try
{
	if (filepos >= 0)
   {
      if (fseek(f, filepos, SEEK_SET) != 0) return ELOG(charEHW_FILE,EHW_FILE);
   }
	else
   {
      if (fseek(f, 0, SEEK_END) != 0) return ELOG(charEHW_FILE,EHW_FILE);
   }

// _____________________________________________________________________________
// ----- Configuration File Start

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWDSC_v1_CFG_iCFG) return ELOG(charEHW_FILE,EHW_FILE);
	if (fread((char*)str,HWDSC_v1_CFG_SIZE+1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
   if (strcmp(str,HWDSC_v1_CFG) != 0)
   {
      fclose(f);
      f = NULL;
	   if ((file_pos = DSC_LoadConfig_v0(file, NULL, filepos)) < 0)
         return RLOG((int)file_pos);
      return file_pos;
   }

// _____________________________________________________________________________
// ----- Configuration File Version

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWDSC_v1_CFG_iCAMPO) return ELOG(charEHW_FILE,EHW_FILE);

	if (fread((char*)version,HWDSC_v1_CFG_VERSION_SIZE+1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWDSC_v1_CFG_fCAMPO) return ELOG(charEHW_FILE,EHW_FILE);

// _____________________________________________________________________________
// ----- DATE, TIME

   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWDSC_v1_CFG_iCAMPO) return ELOG(charEHW_FILE,EHW_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (fread((char*)d,data_size,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);

	if (fread((int*)&data,1,1,f) != 1) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWDSC_v1_CFG_fCAMPO) return ELOG(charEHW_FILE,EHW_FILE);

// ----- Format File

   if (version[15] == '1')
   {
	   if ((file_pos = DSC_LoadConfigData_v1(f, NULL)) < 0)
         return RLOG((int)file_pos);
      if (id_version != NULL) *id_version = 1;
   }
   else
   {
      fclose(f);
      f = NULL;
	   if ((file_pos = DSC_LoadConfig_v0(file, NULL, filepos)) < 0)
         return RLOG((int)file_pos);
      if (id_version != NULL) *id_version = 0;
   }
}
__finally
{
   if (f != NULL) fclose(f);
}
   return file_pos;
}
