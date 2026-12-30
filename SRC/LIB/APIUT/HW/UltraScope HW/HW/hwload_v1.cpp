#include "hwdef.h"
/*********************************************************
		 FICHEROS A INCLUIR
*********************************************************/
#include "hw_v1.h"
#include "hwreg_v1.h"
#include "errhw.h"
#include "log.h"

/*******************************************************************************
*******************************************************************************/

/********** (0) W R C O ---> Funciones de acceso a Bits. **********************/

int HW_LoadWRCO_SCH (WORD data)
{
WORD reg = hwREG.WRCO.WORD;
int i;

    if (data > HW_MAX_WRCO_SCH) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.SCH = data;
    if (reg != ChREG[CH].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_TR (WORD data, int ch)
{
WORD reg = hwREG.WRCO.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WRCO_TR) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WRCO.BIT.TR = data;
    if (reg != ChREG[ch].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_HPUL (WORD data)
{
WORD reg = hwREG.WRCO.WORD;
int i;

    if (data > HW_MAX_WRCO_HPUL) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.HPUL = data;
    if (reg != ChREG[CH].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_HIGAN (WORD data, int ch)
{
WORD reg = hwREG.WRCO.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WRCO_HIGAN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WRCO.BIT.HIGAN = data;
    if (reg != ChREG[ch].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_RONDA (WORD data)
{
WORD reg = hwREG.WRCO.WORD;
int i;

    if (data > HW_MAX_WRCO_RONDA) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.RONDA = data;
    if (reg != ChREG[CH].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_EMI (WORD data, int ch)
{
WORD reg = hwREG.WRCO.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WRCO_EMI) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WRCO.BIT.EMI = data;
    if (reg != ChREG[ch].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_EMI2 (WORD data, int ch)
{
WORD reg = hwREG.WRCO.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WRCO_EMI2) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WRCO.BIT.EMI2 = data;
    if (reg != ChREG[ch].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_NIVEL (WORD data)
{
WORD reg = hwREG.WRCO.WORD;
int i;

    if (data > HW_MAX_WRCO_NIVEL) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.NIVEL = data;
    if (reg != ChREG[CH].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_MODO (WORD data, int ch)
{
WORD reg = hwREG.WRCO.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WRCO_MODO) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WRCO.BIT.MODO = data;
    if (reg != ChREG[ch].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_DISP (WORD data)
{
WORD reg = hwREG.WRCO.WORD;
int i;

    if (data > HW_MAX_WRCO_DISP) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++)
    {
        ChREG[i].WRCO.BIT.DISP = data;
//        ChREG[i].WINT0.BIT.MAN = 1; // Visualizacion segura en PRF
        if (data != WRCO_DISP_SOFT) ChREG[i].WRCO.BIT.RUN = 1;
        else ChREG[i].WRCO.BIT.RUN = 0;
    }
    if (reg != ChREG[CH].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

int HW_LoadWRCO_ASCAN (WORD data)
{
WORD reg = hwREG.WRCO.WORD;
int i;

    if (data > HW_MAX_WRCO_ASCAN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.ASCAN = data;
    if (reg != ChREG[CH].WRCO.WORD) ChangeWRCO = 1;
    return EHW_NONE;
}

/********** (1) W M M ---> Memoria de Programacion Diferida. ******************/

/********** (1.00) W G A N ---> Funciones de acceso a Bits. *******************/

int HW_LoadWGAN_ATEN (WORD data, int ch)
{
WORD reg = hwREG.WMM.REG.WGAN.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WGAN_ATEN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WMM.REG.WGAN.BIT.ATEN = data;
    if (reg != ChREG[ch].WMM.REG.WGAN.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWGAN_GAIN (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WGAN_GAIN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WGAN.WORD;
    ChREG[ch].WMM.REG.WGAN.BIT.GAIN = data;
    if (reg != ChREG[ch].WMM.REG.WGAN.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWGAN_NPUL (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WGAN_NPUL) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WGAN.WORD;
    ChREG[ch].WMM.REG.WGAN.BIT.NPUL = WORD(data);
    if (reg != ChREG[ch].WMM.REG.WGAN.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.01) W T A D Q ---> Funciones de acceso a Bits. *****************/

int HW_LoadWTADQ (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    reg = hwREG.WMM.REG.WTADQ;
    ChREG[ch].WMM.REG.WTADQ = data;
    if (reg != ChREG[ch].WMM.REG.WTADQ) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.02) W H O L D ---> Funciones de acceso a Bits. *****************/

int HW_LoadWHOLD (WORD data)
{
WORD reg = hwREG.WMM.REG.WHOLD;
int i;

    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WMM.REG.WHOLD = data;
    if (reg != ChREG[CH].WMM.REG.WHOLD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.03) W N C A T ---> Funciones de acceso a Bits. *****************/

int HW_LoadWNCAT_ICAT (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WNCAT_ICAT) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WNCAT.WORD;
    ChREG[ch].WMM.REG.WNCAT.BIT.ICAT = data;
    if (reg != ChREG[ch].WMM.REG.WNCAT.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWNCAT_ENCAT (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WNCAT_ENCAT) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WNCAT.WORD;
    ChREG[ch].WMM.REG.WNCAT.BIT.ENCAT = data;
    if (reg != ChREG[ch].WMM.REG.WNCAT.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWNCAT_NCAT (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WNCAT_NCAT) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WNCAT.WORD;
    ChREG[ch].WMM.REG.WNCAT.BIT.NCAT = data;
    if (reg != ChREG[ch].WMM.REG.WNCAT.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.04) W T I N H ---> Funciones de acceso a Bits. *****************/

int HW_LoadWTINH (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    reg = hwREG.WMM.REG.WTINH;
    ChREG[ch].WMM.REG.WTINH = (WORD)(data + 10);
    if (reg != ChREG[ch].WMM.REG.WTINH) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.05) W I N I 1 ---> Funciones de acceso a Bits. *****************/

int HW_LoadWINI1 (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    reg = hwREG.WMM.REG.WINI1;
    ChREG[ch].WMM.REG.WINI1 = data;
    if (reg != ChREG[ch].WMM.REG.WINI1) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.06) W F I N 1 ---> Funciones de acceso a Bits. *****************/

int HW_LoadWFIN1 (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    reg = hwREG.WMM.REG.WFIN1;
    ChREG[ch].WMM.REG.WFIN1 = data;
    if (reg != ChREG[ch].WMM.REG.WFIN1) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.07) W I N I 2 ---> Funciones de acceso a Bits. *****************/

int HW_LoadWINI2 (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    reg = hwREG.WMM.REG.WINI2;
    ChREG[ch].WMM.REG.WINI2 = data;
    if (reg != ChREG[ch].WMM.REG.WINI2) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.08) W F I N 2 ---> Funciones de acceso a Bits. *****************/

int HW_LoadWFIN2 (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    reg = hwREG.WMM.REG.WFIN2;
    ChREG[ch].WMM.REG.WFIN2 = data;
    if (reg != ChREG[ch].WMM.REG.WFIN2) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.09) W I N I 3 ---> Funciones de acceso a Bits. *****************/

int HW_LoadWINI3 (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    reg = hwREG.WMM.REG.WINI3;
    ChREG[ch].WMM.REG.WINI3 = data;
    if (reg != ChREG[ch].WMM.REG.WINI3) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.10) W F I N 3 ---> Funciones de acceso a Bits. *****************/

int HW_LoadWFIN3 (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    reg = hwREG.WMM.REG.WFIN3;
    ChREG[ch].WMM.REG.WFIN3 = data;
    if (reg != ChREG[ch].WMM.REG.WFIN3) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.12) W O F F ---> Funciones de acceso a Bits. *******************/

int HW_LoadWOFF (short par, short impar, int ch)
{
WORD reg = hwREG.WMM.REG.WOFF.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (par > HW_MAX_WOFF_PAR || par < HW_MIN_WOFF_PAR
        || impar > HW_MAX_WOFF_IMPAR || impar < HW_MIN_WOFF_IMPAR)
            return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);

    ChREG[ch].WMM.REG.WOFF.BIT.PAR = par;
    ChREG[ch].WMM.REG.WOFF.BIT.IMPAR = impar;
    if (reg != ChREG[ch].WMM.REG.WOFF.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.13) W C O W ---> Funciones de acceso a Bits. *******************/

int HW_LoadWCOW_LIGA (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WCOW_LIGA) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WCOW.WORD;
    ChREG[ch].WMM.REG.WCOW.BIT.LIGA = data;
    if (reg != ChREG[ch].WMM.REG.WCOW.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWCOW_TIPO3 (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WCOW_TIPO3) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WCOW.WORD;
    ChREG[ch].WMM.REG.WCOW.BIT.TIPO3 = data;
    if (reg != ChREG[ch].WMM.REG.WCOW.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWCOW_TIPO2 (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WCOW_TIPO2) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WCOW.WORD;
    ChREG[ch].WMM.REG.WCOW.BIT.TIPO2 = data;
    if (reg != ChREG[ch].WMM.REG.WCOW.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWCOW_TIPO1 (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WCOW_TIPO1) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WCOW.WORD;
    ChREG[ch].WMM.REG.WCOW.BIT.TIPO1 = data;
    if (reg != ChREG[ch].WMM.REG.WCOW.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWCOW_UMB (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WCOW_UMB) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WCOW.WORD;
    ChREG[ch].WMM.REG.WCOW.BIT.UMB = data;
    if (reg != ChREG[ch].WMM.REG.WCOW.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.14) W P U L ---> Funciones de acceso a Bits. *******************/

int HW_LoadWPUL_NPUL (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
//    if (data < 1 || data > HW_MAX_WPUL_NPUL+1) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    if (data > HW_MAX_WPUL_NPUL) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WPUL.WORD;
//    ChREG[ch].WMM.REG.WPUL.BIT.NPUL = WORD(data - 1);
    ChREG[ch].WMM.REG.WPUL.BIT.NPUL = WORD(data);
    if (reg != ChREG[ch].WMM.REG.WPUL.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWPUL_TPUL (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data < HW_MIN_WPUL_TPUL || data > HW_MAX_WPUL_TPUL) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WPUL.WORD;
    ChREG[ch].WMM.REG.WPUL.BIT.TPUL = data;
    if (reg != ChREG[ch].WMM.REG.WPUL.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.15) W T R G ---> Funciones de acceso a Bits. *******************/

int HW_LoadWTRG (WORD data)
{
WORD reg = hwREG.WMM.REG.WTRG;
int i;

    for (i=0; i < HW_NUM_CHANNEL; i++) ChREG[i].WMM.REG.WTRG = data;
    if (reg != ChREG[CH].WMM.REG.WTRG) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.16) W U W 1 ---> Funciones de acceso a Bits. *******************/

int HW_LoadWUW1_EN (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WUW1_EN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WUW1.WORD;
    ChREG[ch].WMM.REG.WUW1.BIT.EN = data;
    if (reg != ChREG[ch].WMM.REG.WUW1.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWUW1_TIPO (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WUW1_TIPO) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WUW1.WORD;
    ChREG[ch].WMM.REG.WUW1.BIT.TIPO = data;
    if (reg != ChREG[ch].WMM.REG.WUW1.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWUW1_UMB (short data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WUW1_UMB) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WUW1.WORD;
    ChREG[ch].WMM.REG.WUW1.BIT.UMB = data;
    if (reg != ChREG[ch].WMM.REG.WUW1.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.17) W U W 2 ---> Funciones de acceso a Bits. *******************/

int HW_LoadWUW2_EN (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WUW2_EN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WUW2.WORD;
    ChREG[ch].WMM.REG.WUW2.BIT.EN = data;
    if (reg != ChREG[ch].WMM.REG.WUW2.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWUW2_TIPO (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WUW2_TIPO) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WUW2.WORD;
    ChREG[ch].WMM.REG.WUW2.BIT.TIPO = data;
    if (reg != ChREG[ch].WMM.REG.WUW2.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWUW2_UMB (short data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WUW2_UMB) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WUW2.WORD;
    ChREG[ch].WMM.REG.WUW2.BIT.UMB = data;
    if (reg != ChREG[ch].WMM.REG.WUW2.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.18) W U W 3 ---> Funciones de acceso a Bits. *******************/

int HW_LoadWUW3_EN (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WUW3_EN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WUW3.WORD;
    ChREG[ch].WMM.REG.WUW3.BIT.EN = data;
    if (reg != ChREG[ch].WMM.REG.WUW3.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWUW3_TIPO (WORD data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WUW3_TIPO) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WUW3.WORD;
    ChREG[ch].WMM.REG.WUW3.BIT.TIPO = data;
    if (reg != ChREG[ch].WMM.REG.WUW3.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWUW3_UMB (short data, int ch)
{
WORD reg;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WUW3_UMB) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    reg = hwREG.WMM.REG.WUW3.WORD;
    ChREG[ch].WMM.REG.WUW3.BIT.UMB = data;
    if (reg != ChREG[ch].WMM.REG.WUW3.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (1.19) W M O T ---> Funciones de acceso a Bits. *******************/

int HW_LoadWMOT_MVELDC (WORD data, int ch)
{
WORD reg = hwREG.WMM.REG.WMOT.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WMOT_MVELDC) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WMM.REG.WMOT.BIT.MVELDC = data;
    if (reg != ChREG[ch].WMM.REG.WMOT.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

int HW_LoadWMOT_NPAP(WORD data, int ch)
{
WORD reg = hwREG.WMM.REG.WMOT.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WMOT_NPAP) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WMM.REG.WMOT.BIT.NPAP = data;
    if (reg != ChREG[ch].WMM.REG.WMOT.WORD) ChangeWMM = 1;
    return EHW_NONE;
}

/********** (2) W M C ---> Programacion de coeficientes de filtros. ***********/

int HW_LoadWMC (short *data, int ch)
{
int i;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    for (i=0; i<NUM_MC; i++)
    {
        ChREG[ch].WMC[i] = data[i];
        if (ChREG[ch].WMC[i] != hwREG.WMC[i])
            ChangeWMC = 1;
    }
    return EHW_NONE;
}

/********** (3) W N T R ---> Numero de trazas a adquirir. *********************/

int HW_LoadWNTR (WORD data)
{
int i;

    if (data > HW_MAX_WNTR) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WNTR = data;
    if (ChREG[CH].WNTR != hwREG.WNTR) ChangeWNTR = 1;
    return EHW_NONE;
}

/********** (4) W I N T (B15 = 0) ---> W U M B. *******************************/

int HW_LoadWINT0_UMB (WORD data)
{
WORD reg = hwREG.WINT0.WORD;
int i;

    if (data > HW_MAX_WINT0_UMB) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WINT0.BIT.UMB = data;
    if (reg != ChREG[CH].WINT0.WORD) ChangeWINT0 = 1;
    return EHW_NONE;
}

int HW_LoadWINT0_AIR (WORD data)
{
WORD reg = hwREG.WINT0.WORD;
int i;

    if (data > HW_MAX_WINT0_AIR) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WINT0.BIT.AIR = data;
    if (reg != ChREG[CH].WINT0.WORD) ChangeWINT0 = 1;
    return EHW_NONE;
}

int HW_LoadWINT0_MAN (WORD data)
{
WORD reg = hwREG.WINT0.WORD;
int i;

    if (data > HW_MAX_WINT0_MAN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WINT0.BIT.MAN = data;
    if (reg != ChREG[CH].WINT0.WORD) ChangeWINT0 = 1;
    return EHW_NONE;
}

int HW_LoadWINT0_HPROT (WORD data)
{
WORD reg = hwREG.WINT0.WORD;
int i;

    if (data > HW_MAX_WINT0_HPROT) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WINT0.BIT.HPROT = data;
    if (reg != ChREG[CH].WINT0.WORD) ChangeWINT0 = 1;
    return EHW_NONE;
}

int HW_LoadWINT0_HAPAG (WORD data)
{
WORD reg = hwREG.WINT0.WORD;
int i;

    if (data > HW_MAX_WINT0_HAPAG) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WINT0.BIT.HAPAG = data;
    if (reg != ChREG[CH].WINT0.WORD) ChangeWINT0 = 1;
    return EHW_NONE;
}

int HW_LoadWINT0_HIRES (WORD data)
{
WORD reg = hwREG.WINT0.WORD;
int i;

    if (data > HW_MAX_WINT0_HIRES) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WINT0.BIT.HIRES = data;
    if (reg != ChREG[CH].WINT0.WORD) ChangeWINT0 = 1;
    return EHW_NONE;
}

/********** (4) W I N T (B15 = 1) ---> W E N C. *******************************/

int HW_LoadWINT1_IE (WORD data)
{
WORD reg = hwREG.WINT1.WORD;
int i;

    if (data > 0) data--;
    if (data > HW_MAX_WINT1_IE) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WINT1.BIT.IE = data;
    if (reg != ChREG[CH].WINT1.WORD) ChangeWINT1 = 1;
    return EHW_NONE;
}

int HW_LoadWINT1_NTRZ (WORD data)
{
WORD reg = hwREG.WINT1.WORD;
int i;

    if (data > HW_MAX_WINT1_NTRZ) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WINT1.BIT.NTRZ = data;
    if (reg != ChREG[CH].WINT1.WORD) ChangeWINT1 = 1;
    return EHW_NONE;
}

/********** (5) W T S *********************************************************/

int HW_LoadWTS_R (WORD data, int ch)
{
WORD reg = hwREG.WTS.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    data = (WORD)(2 * (data - 1));
    if (data > HW_MAX_WTS_R) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WTS.BIT.R = data;
    if (reg != ChREG[ch].WTS.WORD) ChangeWTS = 1;
    return EHW_NONE;
}

int HW_LoadWTS_D (WORD data, int ch)
{
WORD reg = hwREG.WTS.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    data = (WORD)((17 - data) % 16);
    if (data > HW_MAX_WTS_D) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WTS.BIT.D = data;
    if (reg != ChREG[ch].WTS.WORD) ChangeWTS = 1;
    return EHW_NONE;
}

int HW_LoadWTS_NE (WORD data, int ch)
{
WORD reg = hwREG.WTS.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    data--;
    if (data > HW_MAX_WTS_NE) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WTS.BIT.NE = data;
    if (reg != ChREG[ch].WTS.WORD) ChangeWTS = 1;
    return EHW_NONE;
}

/********** (6) W C A T *******************************************************/

int HW_LoadWCAT (BYTE *data, WORD ncat, int ch)
{
BYTE aux;
int i;

    if (data != NULL)
    {
        if (ch < 0) ch = CH;
        if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
        if (ncat > HW_MAX_WNCAT_NCAT) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
        for (i=0; i<ncat; i++)
        {
            ChREG[ch].WCAT.BYTE[i] = data[i];
            if (data[i] != hwREG.WCAT.BYTE[i]) ChangeWCAT = 1;
            aux = data[i];
        }
        ChREG[ch].WCAT.BYTE[i] = aux; i++;
        ChREG[ch].WCAT.BYTE[i] = aux; i++;
        for (; i<NUM_CAT*2; i++) ChREG[ch].WCAT.BYTE[i] = 0xFF;
        return EHW_NONE;
    }
    return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
}

/********** (7) W A X (B15 = 0) ---> W A X Y **********************************/

int HW_LoadWAX0_ENCXY (WORD data)
{
WORD reg = hwREG.WAX0.WORD;
int i;

    if (data > HW_MAX_WAX0_ENCXY) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WAX0.BIT.ENCXY = data;
    if (reg != ChREG[CH].WAX0.WORD) ChangeWAX0 = 1;
    return EHW_NONE;
}

int HW_LoadWAX0_HPWA (WORD data)
{
WORD reg = hwREG.WAX0.WORD;
int i;

    if (data > HW_MAX_WAX0_HPWA) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WAX0.BIT.HPWA = data;
    if (reg != ChREG[CH].WAX0.WORD) ChangeWAX0 = 1;
    return EHW_NONE;
}

int HW_LoadWAX0_MENDC (WORD data)
{
WORD reg = hwREG.WAX0.WORD;
int i;

    if (data > HW_MAX_WAX0_MENDC) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WAX0.BIT.MENDC = data;
    if (reg != ChREG[CH].WAX0.WORD) ChangeWAX0 = 1;
    return EHW_NONE;
}

int HW_LoadWAX0_MENPAP (WORD data)
{
WORD reg = hwREG.WAX0.WORD;
int i;

    if (data > HW_MAX_WAX0_MENPAP) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WAX0.BIT.MENPAP = data;
    if (reg != ChREG[CH].WAX0.WORD) ChangeWAX0 = 1;
    return EHW_NONE;
}

int HW_LoadWAX0_MDIRDC (WORD data)
{
WORD reg = hwREG.WAX0.WORD;
int i;

    if (data > HW_MAX_WAX0_MDIRDC) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WAX0.BIT.MDIRDC = data;
    if (reg != ChREG[CH].WAX0.WORD) ChangeWAX0 = 1;
    return EHW_NONE;
}

int HW_LoadWAX0_MDIRPAP (WORD data)
{
WORD reg = hwREG.WAX0.WORD;
int i;

    if (data > HW_MAX_WAX0_MDIRPAP) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WAX0.BIT.MDIRPAP = data;
    if (reg != ChREG[CH].WAX0.WORD) ChangeWAX0 = 1;
    return EHW_NONE;
}

int HW_LoadWAX0_DAT0 (WORD data)
{
WORD reg = hwREG.WAX0.WORD;
int i;

    if (data > HW_MAX_WAX0_DAT0) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WAX0.BIT.DAT0 = data;
    if (reg != ChREG[CH].WAX0.WORD) ChangeWAX0 = 1;
    return EHW_NONE;
}

int HW_LoadWAX0_DAT1 (WORD data)
{
WORD reg = hwREG.WAX0.WORD;
int i;

    if (data > HW_MAX_WAX0_DAT1) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WAX0.BIT.DAT1 = data;
    if (reg != ChREG[CH].WAX0.WORD) ChangeWAX0 = 1;
    return EHW_NONE;
}

int HW_LoadWAX0_SEL (WORD data)
{
WORD reg = hwREG.WAX0.WORD;
int i;

    if (data > HW_MAX_WAX0_SEL) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WAX0.BIT.SEL = data;
    if (reg != ChREG[CH].WAX0.WORD) ChangeWAX0 = 1;
    return EHW_NONE;
}

/********** (7) W A X (B15 = 1) ***********************************************/

int HW_LoadWAX1_ESC (WORD data, int ch)
{
WORD reg = hwREG.WAX1.WORD;

    if (ch < 0) ch = CH;
    if (ch >= HW_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (data > HW_MAX_WAX1_ESC) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[ch].WAX1.BIT.ESC = data;
    if (reg != ChREG[ch].WAX1.WORD) ChangeWAX1 = 1;
    return EHW_NONE;
}

