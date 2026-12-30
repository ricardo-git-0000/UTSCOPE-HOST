// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <stdio.h>
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "hwdef.h"
#include "hwusc_config_v0.h"
#include "hwreg_v1.h"
#include "hw_v1.h"
#include "errhw.h"
#include "log.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================


// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long HW_LoadConfig_v0 (char *file, char *date, long file_position)
{
FILE *f;
BYTE data;
char d[HWCFG_v0_SIZE_DATE];
char str[3];
TCh thwREG, tChREG[HW_NUM_CHANNEL];
WORD tCH;
int tChangeWRCO, tChangeWMM, tChangeWMC, tChangeWNTR, tChangeWINT0;
int tChangeWINT1, tChangeWTS, tChangeWCAT, tChangeWAX0, tChangeWAX1;
int i, err;
ULONG data_ulong;
long new_file_position;

    if (file == NULL) return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);
    if (!FileExists(AnsiString(file))) return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);
    if ((f = fopen(file,"rb")) == NULL) return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);

    if (file_position >= 0)
    {
      if (fseek(f, file_position, SEEK_SET) != 0) return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);
    }
    else
    {
      if (fseek(f, 0, SEEK_END) != 0) return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);
    }

// Inicio de configuracion
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_iCFG) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((char*)str,HWCFG_v0_SIZE,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (strcmp(str,HWCFG_v0) != 0) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Fecha
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_iCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((char*)&d,HWCFG_v0_SIZE_DATE,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_fCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Numero de Canales
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_iCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HW_NUM_CHANNEL) {fclose(f); return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_fCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Registros HW Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_iCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data_ulong != sizeof(TCh)) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    if (fread((TCh*)&thwREG,data_ulong,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Registros Load Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data_ulong != sizeof(TCh)*HW_NUM_CHANNEL) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    if (fread((TCh*)&tChREG,data_ulong,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Canal activo
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((WORD*)&tCH,sizeof(WORD),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Variables de actualizacón de registros
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWRCO,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWMM,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWMC,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWNTR,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWINT0,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWINT1,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWTS,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWCAT,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWAX0,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_PARAM) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((int*)&tChangeWAX1,sizeof(int),1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_fCAMPO) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

// Fin de configuracion
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (data != HWCFG_v0_fCFG) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (fread((char*)str,HWCFG_v0_SIZE,1,f) != 1) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}
    if (strcmp(str,HWCFG_v0) != 0) {fclose(f); return ELOG("Error al abrir el archivo de configuracion.",EHW_FILE);}

    fgetpos(f,(fpos_t*)&new_file_position);
    fclose(f);

    hwREG = thwREG;
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i] = tChREG[i];
    CH = tCH;

    if (date != NULL) memcpy(date, d, HWCFG_v0_SIZE_DATE);
// VALORES INICIALES FIJOS
    for (i=0; i<HW_NUM_CHANNEL; i++)
        if ((err = HW_LoadWCOW_LIGA(0,i)) < 0) return RLOG(err);
    if ((err = HW_LoadWINT1_NTRZ(0)) < 0) return RLOG(err);
    if ((err = HW_LoadWINT0_MAN(1)) < 0) return RLOG(err);

   if (gb_usc_low_frequency_system == 1)
   {
      if ((err = HW_LoadWINT0_AIR(WINT0_AIR_ON)) < 0) return RLOG(err);
   }
   else
   {
      if ((err = HW_LoadWINT0_AIR(WINT0_AIR_OFF)) < 0) return RLOG(err);
   }

//#ifdef _HW_AIR
//    if ((err = HW_LoadWINT0_AIR(WINT0_AIR_ON)) < 0) return RLOG(err);
//#else
//    if ((err = HW_LoadWINT0_AIR(WINT0_AIR_OFF)) < 0) return RLOG(err);
//#endif

    return new_file_position;
}

