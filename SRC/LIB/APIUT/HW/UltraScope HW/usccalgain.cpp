#include "uscdef.h"
#include "usc.h"
#include "usccalgain.h"
#include "usceeprom.h"
#include "uscreg.h"
#include "hw\hw_v1.h"
#include "errusc.h"
#include "log.h"

#include <stdio.h>
#include <dos.h>

int USC_LoadCurvaGanancia(char *file)
{
FILE *f;
struct time t;
struct date d;
int i;
BYTE data;
TCalGain t_CalGain[USC_NUM_CHANNEL];
char str_info[255];

    for (i=0; i<USC_NUM_CHANNEL; i++) CalGain[i].ok = 0;

    if (file == NULL)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (USC.GAN)... Error Name");
      log_info(str_info);
      return ELOG("Error abriendo archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (!FileExists(AnsiString(file)))
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (USC.GAN)... Error Name");
      log_info(str_info);
      return ELOG("Error abriendo archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if ((f = fopen(file,"rb")) == NULL)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error", file);
      log_info(str_info);
      return ELOG("Error abriendo archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }

// Fecha
    if (fread((char*)&data,1,1,f) != 1)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (data != USCCFG_iCAMPO)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (fread((struct date*)&d,sizeof(struct date),1,f) != 1)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (fread((char*)&data,1,1,f) != 1)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (data != USCCFG_fCAMPO)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }

// Hora
    if (fread((char*)&data,1,1,f) != 1)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (data != USCCFG_iCAMPO)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (fread((struct time*)&t,sizeof(struct time),1,f) != 1)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (fread((char*)&data,1,1,f) != 1)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (data != USCCFG_fCAMPO)
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
      log_info(str_info);
      fclose(f);
      return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    }

// Curva de calibracion
    for (i=0; i<USC_NUM_CHANNEL; i++)
    {
        if (fread((char*)&data,1,1,f) != 1)
        {
         sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
         log_info(str_info);
         fclose(f);
         return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
        }
        if (data != USCCFG_iCAMPO)
        {
         sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
         log_info(str_info);
         fclose(f);
         return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
        }

        if (fread((TCalGain*)&t_CalGain[i],sizeof(TCalGain),1,f) != 1)
        {
         sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
         log_info(str_info);
         fclose(f);
         return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
        }

        if (fread((char*)&data,1,1,f) != 1)
        {
         sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
         log_info(str_info);
         fclose(f);
         return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
        }
        if (data != USCCFG_fCAMPO)
        {
         sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Error Format", file);
         log_info(str_info);
         fclose(f);
         return ELOG("Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
        }
    }
    fclose(f);

    sprintf (str_info, "\r\n   --> Loading Gain Curve form File (%s)... Ok", file);
    log_info(str_info);

    for (i=0; i<USC_NUM_CHANNEL; i++) CalGain[i] = t_CalGain[i];
    for (i=0; i<USC_NUM_CHANNEL; i++) CalGain[i].ok = 1;
    return EUSC_NONE;
}

int USC_LoadCurvaGananciaEEPROM(void)
{
struct time t;
struct date d;
int i;
BYTE data;
T_CalGainEEPROM t_CalGainEEPROM[USC_NUM_CHANNEL];
WORD ptr_eep = _EEP_DIR_GAN;
int result;

    for (i=0; i<USC_NUM_CHANNEL; i++) CalGain[i].ok = 0;

// Fecha
    if ((result = io_rdeeprom(ptr_eep, (BYTE*)&data)) < 0) return RLOG(result);
    ptr_eep++;
    if (data != USCCFG_iCAMPO) return ELOG("Error formato de datos de curva de ganancia en EEPROM.",EUSC_EEPROM_GAIN);

    if ((result = io_rdeeprombuf(ptr_eep, sizeof(struct date),(struct date*)&d)) < 0) return RLOG(result);
    ptr_eep+=(WORD)sizeof(struct date);

    if ((result = io_rdeeprom(ptr_eep, (BYTE*)&data)) < 0) return RLOG(result);
    ptr_eep++;
    if (data != USCCFG_fCAMPO) return ELOG("Error formato de datos de curva de ganancia en EEPROM.",EUSC_EEPROM_GAIN);

// Hora
    if ((result = io_rdeeprom(ptr_eep, (BYTE*)&data)) < 0) return RLOG(result);
    ptr_eep++;
    if (data != USCCFG_iCAMPO) return ELOG("Error formato de datos de curva de ganancia en EEPROM.",EUSC_EEPROM_GAIN);

    if ((result = io_rdeeprombuf(ptr_eep, sizeof(struct time),(struct time*)&t)) < 0) return RLOG(result);
    ptr_eep+=(WORD)sizeof(struct time);

    if ((result = io_rdeeprom(ptr_eep, (BYTE*)&data)) < 0) return RLOG(result);
    ptr_eep++;
    if (data != USCCFG_fCAMPO) return ELOG("Error formato de datos de curva de ganancia en EEPROM.",EUSC_EEPROM_GAIN);

// Curva de calibracion
    for (i=0; i<USC_NUM_CHANNEL; i++)
    {
        if ((result = io_rdeeprom(ptr_eep, (BYTE*)&data)) < 0) return RLOG(result);
        ptr_eep++;
        if (data != USCCFG_iCAMPO) return ELOG("Error formato de datos de curva de ganancia en EEPROM.",EUSC_EEPROM_GAIN);

        if ((result = io_rdeeprombuf(ptr_eep, sizeof(T_CalGainEEPROM),(T_CalGainEEPROM*)&t_CalGainEEPROM[i])) < 0) return RLOG(result);
        ptr_eep+=(WORD)sizeof(T_CalGainEEPROM);

        if ((result = io_rdeeprom(ptr_eep, (BYTE*)&data)) < 0) return RLOG(result);
        ptr_eep++;
        if (data != USCCFG_fCAMPO) return ELOG("Error formato de datos de curva de ganancia en EEPROM.",EUSC_EEPROM_GAIN);
    }

    for (i=0; i<USC_NUM_CHANNEL; i++)
        CalGain[i].EEPROM(t_CalGainEEPROM[i]);
    for (i=0; i<USC_NUM_CHANNEL; i++) CalGain[i].ok = 1;
    return EUSC_NONE;
}

int USC_SaveCurvaGanancia(char *file)
{
FILE *f;
struct time t;
struct date d;
BYTE data;
int i,j;
WORD ptr_eep = _EEP_DIR_GAN;
T_CalGainEEPROM eep;

    if (file == NULL) return ELOG("Error abriendo archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    if ((f = fopen(file,"wb")) == NULL) return ELOG("Error abriendo archivo de curva de ganancia (USC.GAN), acceso al archivo incorrecto.",EUSC_FILE);
    getdate(&d);
    gettime(&t);

// Información del Ultrascope
/*    data = USCCFG_iCAMPO;
    fwrite((char*)&data,1,1,f);
    io_wreeprom(ptr_eep, data); ptr_eep++;

    fwrite((TUSCInfo*)&USCInfo,sizeof(TUSCInfo),1,f);
    io_wreeprombuf(ptr_eep, sizeof(TUSCInfo), (TUSCInfo*)&USCInfo);
    ptr_eep+=(WORD)sizeof(TUSCInfo);

    data = USCCFG_fCAMPO;
    fwrite((char*)&data,1,1,f);
    io_wreeprom(ptr_eep, data); ptr_eep++;
*/
// Fecha
    data = USCCFG_iCAMPO;
    fwrite((char*)&data,1,1,f);
    io_wreeprom(ptr_eep, data); ptr_eep++;

    fwrite((struct date*)&d,sizeof(struct date),1,f);
    io_wreeprombuf(ptr_eep, sizeof(struct date), (struct date*)&d);
    ptr_eep+=(WORD)sizeof(struct date);

    data = USCCFG_fCAMPO;
    fwrite((char*)&data,1,1,f);
    io_wreeprom(ptr_eep, data); ptr_eep++;

// Hora
    data = USCCFG_iCAMPO;
    fwrite((char*)&data,1,1,f);
    io_wreeprom(ptr_eep, data); ptr_eep++;

    fwrite((struct time*)&t,sizeof(struct time),1,f);
    io_wreeprombuf(ptr_eep, sizeof(struct time), (struct date*)&t);
    ptr_eep+=(WORD)sizeof(struct time);

    data = USCCFG_fCAMPO;
    fwrite((char*)&data,1,1,f);
    io_wreeprom(ptr_eep, data); ptr_eep++;

// Curva de calibracion
    for (i=0; i<USC_NUM_CHANNEL; i++)
    {
        data = USCCFG_iCAMPO;
        fwrite((char*)&data,1,1,f);
        io_wreeprom(ptr_eep, data); ptr_eep++;

        fwrite((TCalGain*)&CalGain[i],sizeof(TCalGain),1,f);
        eep.GainAD = CalGain[i].GainAD;
        eep.tg = CalGain[i].tg;
        eep.ok = CalGain[i].ok;
        for (j=0; j<NUM_CURVA_GAIN; j++) eep.curva[j] = CalGain[i].curva[j].da;
        io_wreeprombuf(ptr_eep, sizeof(T_CalGainEEPROM), (T_CalGainEEPROM*)&eep);
        ptr_eep+=(WORD)sizeof(T_CalGainEEPROM);

        data = USCCFG_fCAMPO;
        fwrite((char*)&data,1,1,f);
        io_wreeprom(ptr_eep, data); ptr_eep++;
    }
    fclose(f);
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
    USC_GetGain
    ===========
Devuelve: valor de ganancia total programada en dB. (0 .. 80dB)
   ---------------------------------------------------------------------- */
int USC_CalibracionGainOK (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return CalGain[ch].ok;
}

int USC_SetCalibracionGainOK (int data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    CalGain[ch].ok = (BYTE)data;
    return 0;
}

int USC_GetCalibracion8dB (float *f, float *c, BYTE *h, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    *f = CalGain[ch].curva[80].factor;
    *c = CalGain[ch].curva[80].gainCAT;
    *h = CalGain[ch].curva[80].high;
    return CalGain[ch].curva[80].da;
}

int USC_GetCalibracion40dB (float *f, float *c, BYTE *h, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    *f = CalGain[ch].curva[400].factor;
    *c = CalGain[ch].curva[400].gainCAT;
    *h = CalGain[ch].curva[400].high;
    return CalGain[ch].curva[400].da;
}

int USC_GetCalibracion10dB (float *f, float *c, BYTE *h, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    *f = CalGain[ch].curva[100].factor;
    *c = CalGain[ch].curva[100].gainCAT;
    *h = CalGain[ch].curva[100].high;
    return CalGain[ch].curva[100].da;
}

int USC_GetCalibracion49dB (float *f, float *c, BYTE *h, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    *f = CalGain[ch].curva[490].factor;
    *c = CalGain[ch].curva[490].gainCAT;
    *h = CalGain[ch].curva[490].high;
    return CalGain[ch].curva[490].da;
}

int USC_GetCalibracion60dB (float *f, float *c, BYTE *h, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return CalGain[ch].GetMaxAmp(f,c,h);
}

float USC_GetCurvaGananciaTg (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return CalGain[ch].tg;
}

BYTE USC_GetCurvaGanancia (int i, float *f, BYTE *h, float *c, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (i < NUM_CURVA_GAIN)
    {
        *f = CalGain[ch].curva[i].factor;
        *h = CalGain[ch].curva[i].high;
        *c = CalGain[ch].curva[i].gainCAT;
        return CalGain[ch].curva[i].da;
    }
    return 0;
}

int USC_CalibraGanancia_MaxAD (int ch)
{
int result;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if ((result = HW_GetWGAN_GAIN(ch)) < 0) return RLOG(result);
//    CalGain[ch].SetMaxAD(Ch[ch]._USCGain);
    CalGain[ch].SetMaxAD((BYTE)result);
    return EUSC_NONE;
}

int USC_GetCalibraGanancia_MaxAD (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return CalGain[ch].GainAD;
}

int USC_CalibraGanancia_dB10 (int ch)
{
int result;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if ((result = HW_GetWGAN_GAIN(ch)) < 0) return RLOG(result);
//    CalGain[ch].Set10(Ch[ch]._USCGain);
    CalGain[ch].Set10((BYTE)result);
    return EUSC_NONE;
}

int USC_CalibraGanancia_dB40 (int ch)
{
int result;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if ((result = HW_GetWGAN_GAIN(ch)) < 0) return RLOG(result);
//    CalGain[ch].Set40(Ch[ch]._USCGain);
    CalGain[ch].Set40((BYTE)result);
    return EUSC_NONE;
}

int USC_CalibraGanancia_Reset (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    CalGain[ch].Ini();
    return EUSC_NONE;
}

int USC_CalibraGanancia_dB49 (int ch)
{
int result;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if ((result = HW_GetWGAN_GAIN(ch)) < 0) return RLOG(result);
//    CalGain[ch].Set49(Ch[ch]._USCGain);
    CalGain[ch].Set49((BYTE)result);
    return EUSC_NONE;
}

int USC_CalibraGanancia_dB60 (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    CalGain[ch].Set60();
    return EUSC_NONE;
}




