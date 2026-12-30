/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */
#include "uscdef.h"
#include "errusc.h"
#include "log.h"
#include "usc.h"
#include "uscreg.h"
#include "uscinfo.h"
#include "uscdat.h"
#include "uscbuffer.h"
#include "usceeprom.h"
#include "com.h"
#include "log.h"
#include "hw\hw_v1.h"
#include "hw\hwreg_v1.h"
#include "define.h"
#include "utils.h"
#include "ThreadFirmware.h"

/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
   ====================================================================== */
#include <alloc.h>
#include <stdlib.h>
#include <io.h>
#include <math.h>
#include <fcntl.h>
#include <mem.h>
#include <dos.h>
#include <stdio.h>
#include <time.h>

/* ______________________________________________________________________
   ------ V A R I A B L E S   G L O B A L E S ---------------------------
   ====================================================================== */
TUSCInfo USCInfo;
BYTE USCInfo_gate_linked = 1;
BYTE USCInfo_gate_min = 1;

TCalGain CalGain[USC_NUM_CHANNEL];
TChannel Ch[USC_NUM_CHANNEL];
TChannel USC;
TCommon COM;
TUSC_EEPROM gb_usc_eeprom;
TCalc CALC[USC_NUM_CHANNEL];
int gb_acq_mode_ant = 0;
int gb_usc_rf_filter_limit_low = 0;
short int *gb_usc_mem = NULL;

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X T E R N A S ---------------------------
   ====================================================================== */

int USC_ReadMem (short *data, ULONG *numdat, ULONG numdatmax);

/* ______________________________________________________________________
   ------ F U N C I O N E S   N O   E X P O R T A D A S -----------------
   ====================================================================== */

/* ----------------------------------------------------------------------
   USC_IniReg
   ==========
Descripcion:
   Inicializacion de las variables.
   ---------------------------------------------------------------------- */
void USC_IniReg (void)
{
int i, g;

//    gb_usc_eeprom.ok = false;
    gb_usc_eeprom.n_data = 0;
    gb_usc_eeprom.data.clear();

    COM._USCOpen = 0;
    COM.USC_GainRFdB = 0;
    COM._GainRFdB = 0;
    COM._AScanCounter = 0;
    COM._IniAScanCounter = 1;
    COM._AScanPerdidas = 0;
//    COM._FirmwareProgress = 0;
    COM._Multicanal = 0;
    COM._NumDatosAScan = 1000;
    COM._AmpP = USC_APUL_400V;
    COM.USC_AmpP = 0;
    COM._SignENCX = 1;
    COM._SignENCY = 1;
    for (i=0; i<USC_NUM_CHANNEL; i++)
    {
        CALC[i].enable = 0;
        CALC[i].thr_detect_VID = 0;
        CALC[i].thr_detect_RF = 0;
        CALC[i].thr_calc = 0;
        CALC[i].data_calc.t = 0;
        CALC[i].data_calc.a = 0;
        CALC[i].data_calc.ad = 0;
        CALC[i].data_calc.nmu = 0;
        CALC[i].data_detect.t = 0;
        CALC[i].data_detect.a = 0;
        CALC[i].data_detect.ad = 0;
        CALC[i].data_detect.nmu = 0;
        Ch[i]._Delay = 0;
        Ch[i]._GainRF = 0;
        Ch[i]._TAdq = 12.5;
        Ch[i]._USCNMu = 1000;
        Ch[i]._Ganancia = 20;
        Ch[i]._GananciaCAT = 20;
        Ch[i]._FactorGAN = 0;
        Ch[i]._Frec_P = 5000;
        Ch[i]._Frec_B = USC_MAX_TransducerFrequency_ST;
        Ch[i]._Frec_A = 0;
        Ch[i]._EscalaVID = 0;
        Ch[i]._acqMode = 0;
        Ch[i]._FiltroRF = 0;
        Ch[i]._FiltroEMI = 0;
        Ch[i]._FiltroEMIHW = 0;
        Ch[i]._FiltroEMISW = 0;
        Ch[i]._NFiltroEMI = 0;
        Ch[i]._Promedio = 0;
        Ch[i]._NPromedio = 0;
        Ch[i]._NumDatos = 0;
        Ch[i]._Reject = 0;
        Ch[i]._PES = 0;
        Ch[i]._GateEnlaza_NMuIni = 0;
        Ch[i]._EncoderAScanX = 0;
        Ch[i]._EncoderAScanY = 0;
        Ch[i]._AScan_Count = 0;
        Ch[i]._AScan = NULL;
        Ch[i]._DataUpdate = 0;
        for (g=0; g<USC_NUM_GATES; g++)
        {
            Ch[i]._Gate[g].TIni = 0;
            Ch[i]._Gate[g].TFin = 1;
            Ch[i]._Gate[g].NMIni = 0;
            Ch[i]._Gate[g].NMFin = 500;
            Ch[i]._Gate[g].Apk_App = 0;
            Ch[i]._Gate[g].Umbral = 0;
            Ch[i]._Gate[g].Tipo = 0;
            Ch[i]._Gate[g].Enable = 0;
            Ch[i]._Gate[g].peak = 0;
            Ch[i]._Gate[g].Apk = 0;
            Ch[i]._Gate[g].NMpk = 0;
            Ch[i]._Gate[g].Tpk = 0;
        }
    }

    USCInfo.n_pulses = 1;
    USCInfo.emi_filter = 1;
    USCInfo.average = 1;
    USCInfo.cat = 1;
    USCInfo.sampling_frequency = 1;
    USCInfo.encoder_trigger = 1;
    USCInfo.external_trigger = 1;
    USCInfo.prf_trigger = 1;
    USCInfo.trigger_level = 1;
    USCInfo.factor_comp = 1;
    USCInfo.video = 1;
    USCInfo.encoder_y = 1;
}
/* ----------------------------------------------------------------------
   USC_IniUSC
   ==========
Descripcion:
   Inicializacion de los parametros de configuracion del Ultrascope.
   Ademas crea el buffer de datos del Ultrascope.
   ---------------------------------------------------------------------- */
void USC_IniUSC (void)
{
int i,j,result;

    if (COM._USCOpen == 0)
    {
        BUFCreate();
        COM._USCOpen = 1;
    }

    result = USC_SetMotorDCEnable (INI_MotorDCEnable);
    result = USC_SetMotorPAPEnable (INI_MotorPAPEnable);
    result = USC_SetMotorPAPDir (INI_MotorPAPDir);
    result = USC_SetMotorDCDir (INI_MotorDCDir);
    result = USC_SetMotorDCSpeed (INI_MotorDCSpeed);
    result = USC_SetMotorNPAP (INI_MotorNPAP);
    result = USC_LoadTrigLevelTimeout (INI_TrigLevelTimeout);
    result = USC_LoadTrigLevelEnable (INI_TrigLevelEnable);
    result = USC_LoadTrigLevel (INI_TrigLevel);
    result = USC_LoadAscanEnable (INI_AscanEnable);
    result = USC_LoadPRF (INI_PRF);
    result = USC_LoadTrigSource (INI_TrigSource);
    result = USC_LoadPulserEnable (INI_PulserEnable);
    result = USC_SetEncoderConfig (INI_EncoderConfig);
    result = USC_SetEncoderTrigger (0);
    result = USC_SetSamplesNumMAX (INI_SamplesNumMAX);
    result = USC_SetEncoderZero ();
    result = USC_SetAscanNum (INI_AscanNum);
    result = USC_SetDelayHighResolution (INI_DelayHighResolution);
    result = USC_SetPRFSave (INI_PRFSave);
    result = USC_SetChannel (INI_Channel);
    result = USC_SetPreAmpPWR (INI_PreAmpPWR);
    result = USC_SetAir (INI_Air);
    result = USC_FuenteOff (INI_FuenteOff);
//    result = USC_SetPulseAmplitude (INI_PulseAmplitude, 1);

    for (i=0; i<USC_NUM_CHANNEL; i++)
    {
        result = USC_LoadAcqMode (INI_AcqMode, i);
        result = USC_LoadOffset (INI_OffsetPar, INI_OffsetImpar, i);
        result = USC_LoadAttenuatorEnable (INI_Attenuator, i);
        result = USC_LoadReceive (INI_Receive, i);
        result = USC_LoadGain (INI_Gain, i);
        result = USC_LoadAcqTime (INI_AcqTime, i);
        result = USC_LoadReductionFactor (INI_ReductionFactor, i);
        result = USC_LoadSamplingFreq (INI_SamplingFreq, i);
        result = USC_LoadDelay (INI_Delay, i);
        result = USC_LoadPulseWidth (INI_PulseWidth, i);
        result = USC_LoadPulsesNum (INI_PulsesNum, i);
        result = USC_LoadEMIFilterEnable (INI_EMIFilterEnable, i);
        result = USC_LoadRFFilterEnable (INI_RFFilterEnable, i);
        result = USC_LoadRFLowFreq (INI_RFLowFreq, i);
        result = USC_LoadRFHighFreq (USC_RangeMaxRFFilterFrequency(), i);
        result = USC_LoadTransducerFreq (INI_TransducerFreq, i);
        result = USC_LoadEMIFilterNum (INI_EMIFilterNum, i);
        result = USC_LoadGainRFEnable (INI_GainRFEnable, i);
        result = USC_LoadAverageEnable (INI_AverageEnable, i);
        result = USC_LoadAverageNum (INI_AverageNum, i);
        result = USC_SetReject (INI_Reject, i);
        result = USC_SetLinkedGate (INI_LinkedGate, i);
        result = USC_SetCATEnable (INI_CATEnable, i);

        for (j=0; j<USC_NUM_GATES; j++)
    	{
            result = USC_SetGateEnable (INI_GateEnable, j, i);
            result = USC_LoadStartGate (INI_StartGate, j, i);
            result = USC_LoadEndGate (INI_EndGate, j, i);
            result = USC_LoadThrGate (INI_ThrGate, j, i);
            result = USC_LoadTypeGate (INI_TypeGate, j, i);
            Ch[i]._Gate[j].Apk_App = 0;
            Ch[i]._Gate[j].Apk = 0;
            Ch[i]._Gate[j].Tpk = 0;
            Ch[i]._Gate[j].peak = 0;
            Ch[i]._Gate[j].NMpk = 0;
        }
        CalGain[i].Ini();
        Ch[i]._DataUpdate = 0;
        Ch[i]._NumDatos = 0;
        Ch[i]._PES = 0;
        Ch[i]._GateEnlaza_NMuIni = 0;
        Ch[i]._EncoderAScanX = 0;
        Ch[i]._EncoderAScanY = 0;
    }
    USC_PRGAll();
}
/* ----------------------------------------------------------------------
   USC_DelUSC
   ==========
Descripcion:
   Libera la memoria reservada con la funcion USC_IniUSC.
   ---------------------------------------------------------------------- */
void USC_DelUSC (void)
{
    BUFDelete();
    COM._USCOpen = 0;
}

/* ----------------------------------------------------------------------
   TCalGain::EEPROM
   ================
Descripcion:
   Carga la configuracion desde un archivo. El archivo debe haber sido creado
   previamente con la funcion 'USC_SaveConfig'.

Parametros:
   eep: Nombre del archivo.
   ---------------------------------------------------------------------- */
void TCalGain::EEPROM (T_CalGainEEPROM eep)
{
int sig,fin,i;

    ok = eep.ok;
    GainAD = eep.GainAD;
    tg = eep.tg;
    for (i=0; i<=MAX_GAIN_AMP*10; i++)
    {
        curva[i].factor = 1;
        curva[i].da = eep.curva[i];
        curva[i].gainCAT = USCTodB((WORD)(GainAD - eep.curva[i]));
        curva[i].high = 0;
    }
    for (fin=0; i<NUM_CURVA_GAIN && !fin; i++)
    {
        curva[i].high = 1;
        curva[i].factor = 1;
        curva[i].da = eep.curva[i];
        curva[i].gainCAT = USCTodB((WORD)(GainAD - eep.curva[i]));
        if (curva[i].da >= GainAD) {sig = i; fin = 1;}
    }
    for (; i<NUM_CURVA_GAIN; i++)
    {
        curva[i].factor = exp(log(10.)*(i-sig)/200.);
        curva[i].da = GainAD;
        curva[i].gainCAT = 0;
        curva[i].high = 1;
    }
}

void TCalGain::Ini (void)
{
int i;

    ok = 0;
    for (i=0; i<MAX_GAIN_AMP*10; i++)
    {
        curva[i].high = 0;
        curva[i].factor = 1;
        curva[i].da = 0;
        curva[i].gainCAT = 0;
    }
    for (; i<NUM_CURVA_GAIN; i++)
    {
        curva[i].high = 1;
        curva[i].factor = 1;
        curva[i].da = 0;
        curva[i].gainCAT = 0;
    }
    curva[MAX_GAIN_AMP*10].da = 255;
    curva[MAX_GAIN_AMP*10].gainCAT = 0;
}

BYTE TCalGain::Get (int i, float *factor, float *cat, BYTE *high)
{
int ind = i*10;

    if (ind < NUM_CURVA_GAIN)
    {
        *factor = curva[ind].factor;
        *high = curva[ind].high;
        *cat = curva[ind].gainCAT;
        return curva[ind].da;
    }
    return 0;
}
int TCalGain::GetMaxAmp (float *factor, float *cat, BYTE *high)
{
int i, fin;

    for (fin=0,i=NUM_CURVA_GAIN-1; !fin && i>0; i--)
        if (curva[i].da < GainAD) fin = 1;
    *factor = curva[i].factor;
    *cat = curva[i].gainCAT;
    *high = curva[i].high;
    return i;
}

void TCalGain::Set10 (BYTE g)
{
BYTE g10;
BYTE g40 = curva[400].da;
int x, y;

    curva[100].da = g10 = g;
    tg = ((float)g40 - (float)g10) / 300.;

    for (x=0; x<=MAX_GAIN_AMP*10; x++)
    {
        y = Round32(tg * ((float)x - 100.) + (float)g10);
        if (y < 0) y = 0;
        if (y > GainAD) y = GainAD;
        curva[x].da = (BYTE)y;
        curva[x].gainCAT = USCTodB((WORD)(GainAD - y));
        curva[x].high = 0;
    }
    GainAD = curva[480].da;
    for (; x<NUM_CURVA_GAIN; x++) curva[x].high = 1;
}

void TCalGain::Set40 (BYTE g) {curva[400].da = g;}

void TCalGain::SetMaxAD(BYTE g) {curva[480].da = GainAD = g;}

void TCalGain::Set49 (BYTE g)
{
int x, y;

    curva[490].da = g;
    for (x=481; x<NUM_CURVA_GAIN; x++)
    {
        y = Round32(tg * ((float)x - 490.) + (float)g);
        if (y < 0) y = 0;
        if (y > GainAD) y = GainAD;
        curva[x].da = (BYTE)y;
        curva[x].gainCAT = USCTodB((WORD)(GainAD - y));
    }
}

void TCalGain::Set60 (void)
{
int i, fin, sig;

    for (fin=0,i=NUM_CURVA_GAIN-1; !fin && i>0; i--,sig++)
        if (curva[i].da < GainAD) fin = 1;

    sig = i;
    for (; i<NUM_CURVA_GAIN; i++)
    {
        curva[i].factor = exp(log(10.)*(i-sig)/200.);
        curva[i].da = GainAD;
        curva[i].gainCAT = 0;
    }
}

unsigned int USC_ReadNumMuestrasBuffer (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return BUFFER[ch].ReadNumMuestras();
}

unsigned int USC_ReadNumDatosBuffer (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return BUFFER[ch].ReadNumDatos();
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
WORD USC_GetTrama_PES (short *trama, unsigned int ndat)
{
    // Palabra de estado
    if (ndat > 1) return (WORD)trama[1];
    else return 0;
}
unsigned long FindWord(short *trama, unsigned long tr, unsigned int ndat)
{
unsigned long result;
int enc;

    for (enc=result=0; tr+result<ndat && enc == 0; result++)
    {
        if (trama[tr+result] == (short)0xC51C)
            enc = 1;
    }
    return result+1+tr;
}

int USC_DecoBuffer (short *trama, unsigned long ndat)
{
unsigned int tr;
BYTE ch;
int result = EUSC_NONE;
unsigned long nmu;
bool fin;

    for (fin=false,tr = 0; tr < ndat && !fin; )
    {
	// Palabra de estado
        ch = (BYTE)(USC_GetTrama_PES(&trama[tr], ndat-tr) & 0x07);

        // Numero de datos de la AScan
        nmu = USC_GetTrama_NMu(&trama[tr], ndat-tr);

        if (ch>=USC_NUM_CHANNEL)
        {
            if ((tr = FindWord(trama, tr, ndat)) >= ndat) return ELOG("Error trama incorrecta en el buffer del canal, la trama leida indica que se corresponde con un canal que no esta habilitado.",EUSC_BUFFER_FTR_CH_1);
            if (tr > SIZE_BUFFER) tr = 0;
        }
        else if (nmu < 14)
        {
            if ((tr = FindWord(trama, tr, ndat)) >= ndat) return ELOG("Error trama incorrecta en el buffer del canal, la trama leida del buffer del canal indica que contiene un numero de datos inferior al tamaño minimo correcpondiente a la cabecera.",EUSC_BUFFER_RD_NDAT);
            if (tr > SIZE_BUFFER) tr = 0;
        }

        else if (tr + nmu > ndat)
        {
            if ((tr = FindWord(trama, tr, ndat)) >= ndat) return ELOG("Error trama incorrecta en el buffer del canal, la trama leida del buffer del canal indica que contiene un numero de datos superior al tamaño de la trama.",EUSC_BUFFER_FTR_NDAT_2);
            if (tr > SIZE_BUFFER) tr = 0;
        }

        else if (trama[tr+nmu-2] != (short)0xC51C)
        {
            if ((tr = FindWord(trama, tr, ndat)) >= ndat) return ELOG("Error trama incorrecta en el buffer del canal, la trama leida del buffer no tiene la palabra de control.",EUSC_BUFFER_RD_WORD);
            if (tr > SIZE_BUFFER) tr = 0;
        }

    	else if (nmu > 0 && nmu <= ndat)
        {
            if (tr + nmu > ndat)
                return ELOG("Error trama incorrecta en el buffer del canal, la trama leida del buffer del canal indica que contiene un numero de datos inferior al programado.",EUSC_BUFFER_FTR_NDAT_3);
            if (ch >= USC_NUM_CHANNEL)
                return ELOG("Error trama incorrecta en el buffer del canal, la trama leida indica que se corresponde con un canal que no existe.",EUSC_BUFFER_FTR_CH_2);
            if ((result = BUFFER[ch].Add(&trama[tr], nmu)) < 0) return RLOG(result);
            tr+=nmu;
        }
        else tr = ndat;
    }
	return EUSC_NONE;
}


/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
void USC_CopyChannel (int i)
{
int j;

    Ch[i]._Delay = USC._Delay;    // ms
    Ch[i]._TAdq = USC._TAdq;     // µs
    Ch[i]._USCNMu = USC._USCNMu;
    Ch[i]._Ganancia = USC._Ganancia;
    Ch[i]._GananciaCAT = USC._GananciaCAT;
//    Ch[i]._USCGain = USC._USCGain;
    Ch[i]._FactorGAN = USC._FactorGAN;
    Ch[i]._Frec_P = USC._Frec_P;    // MHz
    Ch[i]._Frec_B = USC._Frec_B;    // MHz
    Ch[i]._Frec_A = USC._Frec_A;    // MHz
//    Ch[i]._FrecM = USC._FrecM;
//    Ch[i]._USCSRate = USC._USCSRate;
    Ch[i]._EscalaVID = USC._EscalaVID;
    Ch[i]._FiltroRF = USC._FiltroRF;
    Ch[i]._NumDatos = USC._NumDatos;
    Ch[i]._Reject = USC._Reject;
    Ch[i]._PES = USC._PES;
    Ch[i]._GateEnlaza_NMuIni = USC._GateEnlaza_NMuIni;
    Ch[i]._EncoderAScanX = USC._EncoderAScanX;
    Ch[i]._EncoderAScanY = USC._EncoderAScanY;
    for (j=0; j<USC_NUM_GATES; j++)
    {
        Ch[i]._Gate[j].TIni = USC._Gate[j].TIni; // microsec
        Ch[i]._Gate[j].TFin = USC._Gate[j].TFin;
        Ch[i]._Gate[j].Apk_App = USC._Gate[j].Apk_App;
        Ch[i]._Gate[j].Umbral = USC._Gate[j].Umbral;
	    Ch[i]._Gate[j].Tipo = USC._Gate[j].Tipo;      // true : maximo; false: minimo
	    Ch[i]._Gate[j].Enable = USC._Gate[j].Enable;
        Ch[i]._Gate[j].Apk = USC._Gate[j].Apk;
        Ch[i]._Gate[j].Tpk = USC._Gate[j].Tpk;              //tiempo pico ventanas
	    Ch[i]._Gate[j].peak = USC._Gate[j].peak;                  //amplitud pico ventanas
		Ch[i]._Gate[j].NMpk = USC._Gate[j].NMpk;              //tiempo pico ventanas
    }
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int USC_AdqMem (unsigned long *data)
{
int result;
unsigned long ndat;
unsigned short st;

    st = HW_RDPE();
    *data = 0;
    if (st & USC_MASC_ERWR)
    {
        USC_ClearMem();
        return ELOG("Error desbordamiento de memoria interna del Ultrascope.",EUSC_MEM_USC);
    }
    if ((result = USC_ReadMem(gb_usc_mem, &ndat, USC_SIZE_MEM)) < 0) return RLOG(result);
    if (ndat > 0)
    {
        if ((result = USC_DecoBuffer(gb_usc_mem, ndat)) < 0)
        {
         HW_ClearMem();
         return RLOG(result);
        }
    }
//    if (usc_mem != NULL) free (usc_mem);
    *data = ndat;
    return RLOG(result)
}

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */

/* ----------------------------------------------------------------------
   USC_ClearMem
   ============
Descripcion:
   Coloca en la posición 0 el puntero de lectura de la memoria delUltrascope,
   no la borra, ademas inicializa el buffer de datos.
   ---------------------------------------------------------------------- */
void USC_ClearMem (void)
{
int i;
WORD disp;

    /* USC_Stop() da problemas cuando el disparo es externo. Este cambio lo hago
       para el de madera, ya que por cada golpe solo quiero la primera ascan
       y elimino el resto por los rebotes.
       ANTES: no habia 'if (HW_GetWRCO_DISP() != WRCO_DISP_TRGX)'*/
    disp = HW_GetWRCO_DISP();
    HW_SetWRCO_DISP(USC_WRCO_DISP_SOFT);
    HW_ClearMem();                 //Vaciar memoria de trazas
    for (i=0; i<USC_NUM_CHANNEL; i++)
    {
        BUFFER[i].Clear();
        Ch[i]._DataUpdate = 0;
    }
    HW_SetWRCO_DISP(disp);
}
/* ----------------------------------------------------------------------
   USC_OpenHW
   ==========
Descripcion:
   Abre el acceso al Ultrascope, y reserva la memoria necesaria para su control.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_OpenHW (char *path)
{
int result;

    USC_IniReg();
// Win32
#ifdef _WIN32
    USCInfo.OS = i_OS_WIN32;
#endif

//// USC Aire
//    USCInfo.LowBW = HW_GetLowBW(); //i_BW_AIR;

// USC Interface
    USCInfo.Interface = HW_GetInterface();

// USC Multi-Threading
#ifdef _CRITICAL_SECTION
    USCInfo.CriticalSection = i_CRITICAL_SECTION;
#endif

// USC 8-Bits
#ifdef _8BITS
    USCInfo.NBits = i_NBITS_8;
#else
    USCInfo.NBits = i_NBITS_10;
#endif

// USC DLL
#ifdef _DLL
    USCInfo.CodeDLL = i_CODE_DLL;
#endif

    USCInfo.NumChannel = USC_NUM_CHANNEL;
    USCInfo.NumGates = USC_NUM_GATES;

    AnsiString str;
    str = AnsiString(_USC_VERSION_DLL);
    strcpy(USCInfo.VersionDLL,str.c_str());

    strcpy(USCInfo.VersionDLL,_USC_VERSION_DLL);

    if ((result = HW_Open(path)) < 0) return RLOG(result);
    USCInfo.VelUSB = USC_IOSpeed();
    switch(USCInfo.VelUSB)
    {
    case i_USB_1_1: strcpy(USCInfo.SpeedUSBDLL,"USB 1.1"); break;
    case i_USB_2_0: strcpy(USCInfo.SpeedUSBDLL,"USB 2.0"); break;
    default: strcpy(USCInfo.SpeedUSBDLL,"ERROR IO Speed"); break;
    }

    USC_IOVersion(USCInfo.VersionUSBDLL);

//    USC_inieeprom();
// Lee los datos de la memoria EEPROM

// .............................................................................
// C A R A C T E R I S T I C A S   H A B I L I T A D A S   E N   E E P R O M

// ---> Low Frequency System
    gb_usc_low_frequency_system = USC_RDCFGair();

// ---> PULSER: Numero de pulsos
#ifdef _MOD_NPULSOS
    if ((result = USC_RDCFGnpul()) < 0)
        USCInfo.n_pulses = 1;
    else
    {
        if (result == 0)
        {
            USC_SetPulsesNum(1);
            USCInfo.n_pulses = 0;
        }
        else USCInfo.n_pulses = 1;
    }
#else
    USC_SetPulsesNum(1);
    USCInfo.n_pulses = 0;
#endif

// ---> DSP: Filtro EMI
#ifdef _MOD_FILTRO_EMI
    if ((result = USC_RDCFGemi()) < 0)
        USCInfo.emi_filter = 1;
    else
    {
        if (result == 0)
        {
            USC_SetEMIFilterEnable(0);
            USCInfo.emi_filter = 0;
        }
        else USCInfo.emi_filter = 1;
    }
#else
    USC_SetEMIFilterEnable(0);
    USCInfo.emi_filter = 0;
#endif

// ---> DSP: Promediador
#ifdef _MOD_PROMEDIO
    if ((result = USC_RDCFGavr()) < 0)
        USCInfo.average = 1;
    else
    {
        if (result == 0)
        {
            USC_SetAverageEnable(0);
            USCInfo.average = 0;
        }
        else USCInfo.average = 1;
    }
#else
    USC_SetAverageEnable(0);
    USCInfo.average = 0;
#endif

// ---> Curva CAT
#ifdef _MOD_CAT
    if ((result = USC_RDCFGcat()) < 0)
        USCInfo.cat = 1;
    else
    {
        if (result == 0)
        {
            USC_SetCATEnable(0);
            USCInfo.cat = 0;
        }
        else USCInfo.cat = 1;
    }
#else
    USC_SetCATEnable(0);
    USCInfo.cat = 0;
#endif

// ---> Frecuencia de muestreo
#ifdef _MOD_FRECM_VAR
    if ((result = USC_RDCFGsrate()) < 0)
        USCInfo.sampling_frequency = 1;
    else
    {
        if (result == 0)
            USCInfo.sampling_frequency = 0;
        else USCInfo.sampling_frequency = 1;
    }
#else
    USCInfo.sampling_frequency = 0;
#endif

// ---> Disparo por encoder
#ifdef _MOD_DISP_ENC
    if ((result = USC_RDCFGenc()) < 0)
        USCInfo.encoder_trigger = 1;
    else
    {
        if (result == 0)
            USCInfo.encoder_trigger = 0;
        else USCInfo.encoder_trigger = 1;
    }
#else
    USCInfo.encoder_trigger = 0;
#endif

// ---> Disparo por señal externa
#ifdef _MOD_DISP_EXT
    if ((result = USC_RDCFGext()) < 0)
        USCInfo.external_trigger = 1;
    else
    {
        if (result == 0)
            USCInfo.external_trigger = 0;
        else USCInfo.external_trigger = 1;
    }
#else
    USCInfo.external_trigger = 0;
#endif

// ---> Disparo por PRF
#ifdef _MOD_DISP_PRF
    if ((result = USC_RDCFGprf()) < 0)
        USCInfo.prf_trigger = 1;
    else
    {
        if (result == 0)
            USCInfo.prf_trigger = 0;
        else USCInfo.prf_trigger = 1;
    }
#else
    USCInfo.prf_trigger = 0;
#endif

// ---> Nivel de disparo
#ifdef _MOD_TRG_LEVEL
    if ((result = USC_RDCFGtrg()) < 0)
        USCInfo.trigger_level = 1;
    else
    {
        if (result == 0)
            USCInfo.trigger_level = 0;
        else USCInfo.trigger_level = 1;
    }
#else
    USCInfo.trigger_level = 0;
#endif

// ---> Factor de compresion
#ifdef _MOD_FACTOR_COMP
    if ((result = USC_RDCFGfcomp()) < 0)
        USCInfo.factor_comp = 1;
    else
    {
        if (result == 0)
            USCInfo.factor_comp = 0;
        else USCInfo.factor_comp = 1;
    }
#else
    USCInfo.factor_comp = 0;
#endif

// ---> VIDEO
#ifdef _MOD_VIDEO
    if ((result = USC_RDCFGvid()) < 0)
        USCInfo.video = 1;
    else
    {
        if (result == 0)
        {
            USC_SetAcqMode(1);
            USCInfo.video = 0;
        }
        else USCInfo.video = 1;
    }
#else
    USC_SetAcqMode(1);
    USCInfo.video = 0;
#endif


// ---> Encoder Y
#ifdef _MOD_ENCODER_Y
    if ((result = USC_RDCFGency()) < 0)
        USCInfo.encoder_y = 1;
    else
    {
        if (result == 0)
        {
            USC_SetEncoderTrigger(0);
            USCInfo.encoder_y = 0;
        }
        else USCInfo.encoder_y = 1;
    }
#else
    USC_SetEncoderTrigger(0);
    USCInfo.encoder_y = 0;
#endif

// ---> GATE: Linked Gate
#ifdef _MOD_LNK_GATES
    if ((result = USC_RDCFGglink()) < 0)
        USCInfo_gate_linked = 1;
    else
    {
        if (result == 0)
        {
            USC_SetLinkedGate(0);
            USCInfo_gate_linked = 0;
        }
        else USCInfo_gate_linked = 1;
    }
#else
   USC_SetLinkedGate(0);
//   USCInfo_gate_link = 0;
#endif

// ---> GATE: Linked Gate
#ifdef _MOD_GATE_MIN
    if ((result = USC_RDCFGgmin()) < 0)
        USCInfo_gate_min = 1;
    else
    {
        if (result == 0)
        {
            for (int g=0; g<USC_NUM_GATES; g++) USC_SetTypeGate(1,g);
            USCInfo_gate_min = 0;
        }
        else USCInfo_gate_min = 1;
    }
#else
   for (int g=0; g<USC_NUM_GATES; g++) USC_SetTypeGate(1,g);
   USCInfo_gate_min = 0;
#endif



// .............................................................................


    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_Close
   =========
Descripcion:
   Cierra el acceso al Ultrascope, y libera la memoria necesaria para su control.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_Close (void)
{
    USC_DelUSC();
    if (gb_usc_mem != NULL) free(gb_usc_mem);
    gb_usc_mem = NULL;
    HW_Close();
    flag_open = 0;
    return EUSC_NONE;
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
int usc_info (void)
{
int result;
FILE *fd;
struct date d;
struct time t;
char str [255];

   if ((fd = fopen ("USC.TXT", "wt")) == NULL)
      return ELOG("Error archivo USC.TXT, acceso al archivo incorrecto.",EUSC_FILE);

   getdate(&d);
   gettime(&t);
   fprintf (fd, "%02d-%02d-%02d %02d:%02d:%02d UltraScope System Data\r\n",
         	d.da_day, d.da_mon, d.da_year,
            t.ti_hour, t.ti_min, t.ti_sec);

   USC_GetInfoDLLVersion(str);
   fprintf (fd, "\r\n   UltraScope Library Version: %s", str);

   result = USC_GetInfoInterface();
   if (result == 1)
   {
      result = USC_GetInfoUSBTypeCode();
      if (result == 0)
         fprintf (fd, "\r\n   Interfaz:                  USB 1.1");
      else if (result == 1)
         fprintf (fd, "\r\n   Interfaz:                  USB 2.0");
      else if (result < 0)
         fprintf (fd, "\r\n   Interfaz:                  USB Error (%d)",result);
      else
         fprintf (fd, "\r\n   Interfaz:                  USB desconocido",result);
   }
   else if (result == 2)
      fprintf (fd, "\r\n   Interfaz:                  PC104");
   else
      fprintf (fd, "\r\n   Interfaz:                  Desconocido");

   if ((result = USC_IOVersion(str)) < 0)
      fprintf (fd, "\r\n   USB Driver Library:         Error (%d)", result);
   else
      fprintf (fd, "\r\n   USB Driver Library:         %s", str);

   USC_GetInfoFirmwareName(str);
   fprintf (fd, "\r\n   Firmware Name:              %s", str);

   USC_GetInfoFirmwareFPGA(str);
   fprintf (fd, "\r\n   Firmware Device:            %s", str);

   USC_GetInfoFirmwareDate(str);
   fprintf (fd, "\r\n   Firmware Date:              %s", str);

   USC_GetInfoFirmwareTime(str);
   fprintf (fd, "\r\n   Firmware Time:              %s", str);

   result = USC_InfoLowFrequencySystem();
   if (result == 1)
      fprintf (fd, "\r\n   Bandwidth:                  Low Frequeny");
   else
      fprintf (fd, "\r\n   Bandwidth:                  Standard");

   fclose(fd);

   return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_Open
   ========
Descripcion:
   Abre el acceso al Ultrascope, y reserva la memoria necesaria para su control.
   Ademas carga el firmware y configura los parametros por defecto.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_Open (char *path)
{
int result;

   result = ShowFormFirmware(AnsiString(path));
   CloseFormFirmware();
   if (result < 0) return RLOG(result);
   return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_Open
   ========
Descripcion:
   Abre el acceso al Ultrascope, y reserva la memoria necesaria para su control.
   Ademas carga el firmware y configura los parametros por defecto.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_OpenThread ( char *path,
                     int *firmware_progress,
                     char *status_load_firmware,
                     bool rd_eeprom)
{
int result;
unsigned char usb_speed;
char file[255], str_info[255], str[255];
AnsiString status;

   USC_GetInfoDLLVersion(str);
   log_ini(str);

    if ((result = USC_OpenHW(path)) < 0) return RLOG(result);
    if (path != NULL)
    {
        strcpy(file,path);
        strcat(file,USC_FIRMWARE_FILE);
    }
    else strcpy(file,USC_FIRMWARE_FILE);

    usb_speed = USC_IOSpeed();
    USC_IOVersion(str);
    USC_LedRed();

    if (usb_speed == 1) status = "Interface USB 2.0";
    else status = "Interface USB 1.1";
    status += "    Versión USB Library: " + AnsiString(str);
    strcpy(status_load_firmware, status.c_str());

    if ((result = USC_LoadFirmware(file, firmware_progress)) < 0) return RLOG(result);

    if ((result = USC_CalibraGanancia_Reset()) < 0) return RLOG(result);
    if (USC_LoadCurvaGananciaEEPROM() < 0)
    {
        if (path != NULL)
        {
            strcpy(file,path);
            strcat(file,USC_GAIN_FILE);
        }
        else strcpy(file,USC_GAIN_FILE);
        if ((result = USC_LoadCurvaGanancia(file)) < 0) {RLOG(result);}
    }
    else
    {
      sprintf (str_info, "\r\n   --> Loading Gain Curve form EEPROM... Ok");
      log_info(str_info);
    }

   result = USC_GetInfoInterface();
   if (result == 1)
   {
      result = USC_GetInfoUSBTypeCode();
      if (result == 0)
      {
         sprintf (str_info, "\r\n\r\n   Interfaz:                   USB 1.1");
         log_info(str_info);
      }
      else if (result == 1)
      {
         sprintf (str_info, "\r\n\r\n   Interfaz:                   USB 2.0");
         log_info(str_info);
      }
      else if (result < 0)
      {
         sprintf (str_info, "\r\n\r\n   Interfaz:                   USB Error");
         log_info(str_info);
      }
      else
      {
         sprintf (str_info, "\r\n\r\n   Interfaz:                   USB Unknown");
         log_info(str_info);
      }
   }
   else if (result == 2)
   {
      sprintf (str_info, "\r\n\r\n   Interfaz:                   PC104");
      log_info(str_info);
   }
   else
   {
      sprintf (str_info, "\r\n\r\n   Interfaz:                   Unknown");
      log_info(str_info);
   }

   if ((result = USC_IOVersion(str)) < 0)
   {
      sprintf (str_info, "\r\n   USB Driver Library:         Error (%d)", result);
      log_info(str_info);
   }
   else
   {
      sprintf (str_info, "\r\n   USB Driver Library:         %s", str);
      log_info(str_info);
   }

   USC_GetInfoFirmwareName(str);
   sprintf (str_info, "\r\n   Firmware Name:              %s", str);
   log_info(str_info);

   USC_GetInfoFirmwareFPGA(str);
   sprintf (str_info, "\r\n   Firmware Device:            %s", str);
   log_info(str_info);

   USC_GetInfoFirmwareDate(str);
   sprintf (str_info, "\r\n   Firmware Date:              %s", str);
   log_info(str_info);

   USC_GetInfoFirmwareTime(str);
   sprintf (str_info, "\r\n   Firmware Time:              %s", str);
   log_info(str_info);

   result = USC_InfoLowFrequencySystem();
   if (result == 1)
   {
      sprintf (str_info, "\r\n   Bandwidth:                  Low Frequeny");
      log_info(str_info);
   }
   else
   {
      sprintf (str_info, "\r\n   Bandwidth:                  Standard");
      log_info(str_info);
   }

   if (rd_eeprom)
   {
      status += "   Reading EEPROM Memory...";
      strcpy(status_load_firmware, status.c_str());
//      strcpy(status_load_firmware, "Reading EEPROM Memory...");
      USC_GetEEPROMData (&gb_usc_eeprom, _EEP_GET_SIZE, firmware_progress);
   }

   if ((gb_usc_mem = (short *)malloc (sizeof(short) * (USC_SIZE_MEM)+10)) == NULL)
      return ELOG("Error de memoria (malloc), reserva de memoria dinamica incorrecta.",EUSC_MEM);

   return EUSC_NONE;
}

/* ----------------------------------------------------------------------
   USC_SetAdjustOffset
   ===================
Descripcion:
   Calibra el offset tanto de las muestras pares como de las impares.

Parametros:
   (*par):   Devuelve el offset correspondiente a las muestras pares.
   (*impar): Devuelve el offset correspondiente a las muestras impares.
   ch:       Numero de canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetAdjustOffset (short *par, short *impar, int ch)
{
int result;
WORD bk_fdisp, bk_adqmode, bk_filtroemi, bk_filtrorf;
float bk_gain;
ULONG numdat, numdat_acq;
WORD p,j,i;
float med_par, med_impar;
short *datos, par_l = 0, impar_l = 0;
clock_t start;

   if (Ch[0]._TAdq < 0.0001) return 0;

    if ((result = USC_GetTrigSource()) < 0) return RLOG(result);
    bk_fdisp = (WORD)result;
    if ((result = USC_GetGain(ch)) < 0) return RLOG(result);
    bk_gain = (WORD)result;
//    if ((result = USC_GetReductionFactor(ch)) < 0) return RLOG(result);
//    bk_factorcomp = (WORD)result;
//    if ((result = USC_GetDownSamplingFactor(ch)) < 0) return RLOG(result);
//    bk_factordiezmado = (WORD)result;
    if ((result = USC_GetAcqMode(ch)) < 0) return RLOG(result);
    bk_adqmode = (WORD)result;
    if ((result = USC_GetEMIFilterEnable(ch)) < 0) return RLOG(result);
    bk_filtroemi = (WORD)result;
    if ((result = USC_GetRFFilterEnable(ch)) < 0) return RLOG(result);
    bk_filtrorf = (WORD)result;
//    if ((bk_tadq = USC_GetAcqTime(ch)) < 0) return (int)bk_tadq;

//    USC_Stop();
    USC_SetTrigSource(0);
	USC_LoadOffset(0,0,ch);
    USC_LoadAscanEnable(1);
//	USC_LoadAcqTime(USC_SamplesNumToAcqTime(2000,ch),ch);
	USC_LoadAcqMode(USC_ADQMODE_RF,ch);
	USC_LoadEMIFilterEnable(0,ch);
	USC_LoadRFFilterEnable(0,ch);
//	USC_LoadGain(0,ch);
//    USC_LoadPulserEnable(1);
	USC_PRG();
	USC_ClearMem();
	USC_Run();

   // Espera tres veces el tiempo de adquisición
   start = clock();
   while (((clock() - start) * 1000000 / CLK_TCK) < (Ch[0]._TAdq * 3));

   numdat = USC_RDRegAscanSamplesNum();
   if (numdat > 20 && numdat < 65535)
   {
      if ((datos = (short *)calloc (1,sizeof(short)*numdat+10)) == NULL)
         return ELOG("Error de memoria (malloc), reserva de memoria dinamica incorrecta.",EUSC_MEM);
      USC_ReadMem(datos, &numdat_acq, numdat);
      if (numdat_acq > 20 && numdat_acq < numdat)
      {
         for (med_par=med_impar=p=i=0,j=2; j<numdat-20 && j<numdat_acq-20;)
    	   {
	    	   med_impar += datos[j]; j++; i++;
		      if (j<numdat) med_par += datos[j]; j++; p++;
    	   }
      }
      free(datos);
   }
	USC_ClearMem();
   if (par != NULL) *par = 0;
   if (impar != NULL) *impar = 0;
	if (p > 0 && i > 0)
	{
		med_par = med_par / p;
		med_impar = med_impar / i;
        par_l = Round16(med_par*(-1));
        impar_l = Round16(med_impar*(-1));
		if (par != NULL) *par = par_l;
		if (impar != NULL) *impar = impar_l;
	}
	USC_LoadOffset(par_l,impar_l,ch);
	USC_LoadAcqMode(bk_adqmode,ch);
	USC_LoadEMIFilterEnable(bk_filtroemi,ch);
	USC_LoadRFFilterEnable(bk_filtrorf,ch);
   USC_PRG();
	return RLOG(USC_SetTrigSource(bk_fdisp))
}
/* ----------------------------------------------------------------------
   USC_Acq
   =======
Descripcion:
   1. Inicia el ciclo de adquisicion y procesamiento del Ultrascope (Sólo con
      la fuente de disparo por software)
   2. Transfiere todos los datos de la memoria del Ultrascope al buffer del PC
      para su posterior lectura con la funcion 'USC_GetBuffer' seguida de las
      funciones del tipo READ ('USC_ReadAscan()', 'USC_ReadGates()', etc).
   Realiza el promediado y el filtrado EMI por software, segun los parametros
   configurados:
   - El promediado sólo se realiza si la fuente de disparo es por software.
   - El Filtrado EMI lo realiza con cualquier fuente de disparo si es por
   hardware 'USC_GetEMIFilterHW() == 1', si el filtrado se realiza por software
   'USC_GetEMIFilterSW() == 1', sólo se realiza si la fuente de disparo es por
   software.

Parámetros:
   (*st):     Palabra de estado
   (*numdat): Numero de datos transferidos desde la memoria del Ultrascope.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_Acq (unsigned long *numdat)
{
int ch = HW_GetChannel();
int g, i;
WORD iProm, iAScan, iEMI, ndat;
short *AScanProm;
short *ascan;
WORD numrun;
long auxl;
int result;
//unsigned long nmu;
//WORD st;
unsigned short gate_nmu[USC_NUM_GATES];
short gate_amp[USC_NUM_GATES];
ULONG ndatmem, size;

    *numdat = 0;
    if (USC_GetTrigSource() == 0)
    {
        for (i=0; i<USC_NUM_GATES; i++) {Ch[ch]._Gate[i].Apk = 0; Ch[ch]._Gate[i].peak=false;}

//        USC_ClearMem();
        if (HW_GetWRCO_NIVEL() == 0)
            HW_ClearMem();
        if (Ch[ch]._Promedio)
        {
  // P R O M E D I O   &   F I L T R O   E M I ===================
            if (Ch[ch]._FiltroEMI && Ch[ch]._FiltroEMISW)
            {
                if (Ch[ch]._NPromedio < 2) Ch[ch]._NPromedio = 2;
                if (Ch[ch]._NFiltroEMI < 2) Ch[ch]._NFiltroEMI = 2;
                numrun = (WORD)(Ch[ch]._NPromedio * Ch[ch]._NFiltroEMI);
                if (numrun == 0) numrun = 1;
                for (iProm=0; iProm<numrun; iProm++)
                {
                  if ((result = USC_Run()) < 0)
                     return RLOG(result);
                }

                ndat = USC_RDRegAscanSamplesNum();
                if (COM._Multicanal) ndat *= (WORD)USC_NUM_CHANNEL;

                size = (ndat)*(numrun);
                AScanProm = new short [size+100];
                ascan = new short [ndat+100];
                USC_ReadMem(AScanProm, &size, size);

                ascan[0] = AScanProm[0];
                ascan[1] = AScanProm[1];
                for (g=0; g<USC_NUM_GATES; g++)
                {
                    // Max
                    if (Ch[ch]._Gate[g].Tipo) gate_amp[g] = -1023;
                    // Min
                    else gate_amp[g] = 1023;
                    gate_nmu[g] = Ch[ch]._Gate[g].NMIni;
                }
                for (iAScan=2; iAScan<ndat; iAScan++)
                {
                    auxl = AScanProm[iAScan];
                    for(iProm=0; iProm<numrun-Ch[ch]._NFiltroEMI; iProm+=Ch[ch]._NFiltroEMI)
                    {
                        for (iEMI=1; iEMI<Ch[ch]._NFiltroEMI; iEMI++)
                        {
                            if (abs(AScanProm[iAScan + ndat * iProm]) > abs(AScanProm[iAScan + ndat * (iProm+iEMI)]))
                                AScanProm[iAScan + ndat * iProm] = AScanProm[iAScan + ndat * (iProm+iEMI)];
                        }
                        auxl += AScanProm[iAScan + ndat * iProm];
                    }
                    ascan[iAScan] = Round16((float)auxl / (float)Ch[ch]._NPromedio);
                    for (g=0; g<USC_NUM_GATES; g++)
                    {
                        if (iAScan > Ch[ch]._Gate[g].NMIni &&
                            iAScan < Ch[ch]._Gate[g].NMFin)
                        {
                            // Max
                            if (Ch[ch]._Gate[g].Tipo)
                            {
                                if (gate_amp[g] < ascan[iAScan])
                                {
                                    gate_amp[g] = ascan[iAScan];
                                    gate_nmu[g] = iAScan;
                                }
                            }
                            // Min
                            else
                            {
                                if (gate_amp[g] > ascan[iAScan])
                                {
                                    gate_amp[g] = ascan[iAScan];
                                    gate_nmu[g] = iAScan;
                                }
                            }
                        }
                    }
                }
                for (iAScan=WORD(ndat-12),g=0; g<USC_NUM_GATES; g++,iAScan+=(WORD)2)
                {
                    ascan[iAScan] = gate_amp[g];
                    ascan[iAScan+1] = gate_nmu[g];
                }
                result = USC_DecoBuffer(ascan, ndat);
                *numdat = ndat;
                delete [] AScanProm;
                delete [] ascan;
            }
  // =============================================================
  // P R O M E D I O   &   N O   F I L T R O   E M I =============
            else
            {
                if (Ch[ch]._NPromedio < 2) Ch[ch]._NPromedio = 2;
                numrun = Ch[ch]._NPromedio;
                if (numrun == 0) numrun = 1;
                for (iProm=0; iProm<numrun; iProm++)
                {
                  if ((result = USC_Run()) < 0)
                     return RLOG(result);
                }

                ndat = USC_RDRegAscanSamplesNum();
                if (COM._Multicanal) ndat *= (WORD)USC_NUM_CHANNEL;

                size = USC_RDRegMemoryDataNum();

                if (size < ndat * numrun)
                  return ELOG("Error en la lectura del numero de datos",EUSC_BUFFER_RD_NDAT);

                AScanProm = new short [size+1000];
                ascan = new short [ndat+14+1000];
                USC_ReadMem(AScanProm, &size, size);

                ascan[0] = AScanProm[0];
                ascan[1] = AScanProm[1];
                for (g=0; g<USC_NUM_GATES; g++)
                {
                    // Max
                    if (Ch[ch]._Gate[g].Tipo) gate_amp[g] = -1023;
                    // Min
                    else gate_amp[g] = 1023;
                    gate_nmu[g] = Ch[ch]._Gate[g].NMIni;
                }
                for (iAScan=2; iAScan<ndat; iAScan++)
                {
                    auxl = AScanProm[iAScan];
                    for(iProm=1; iProm<numrun; iProm++)
                        auxl += AScanProm[iAScan + ndat * iProm];
                    ascan[iAScan] = Round16((float)auxl / (float)Ch[ch]._NPromedio);
                    for (g=0; g<USC_NUM_GATES; g++)
                    {
                        if (iAScan > Ch[ch]._Gate[g].NMIni &&
                            iAScan < Ch[ch]._Gate[g].NMFin)
                        {
                            // Max
                            if (Ch[ch]._Gate[g].Tipo)
                            {
                                if (gate_amp[g] < ascan[iAScan])
                                {
                                    gate_amp[g] = ascan[iAScan];
                                    gate_nmu[g] = iAScan;
                                }
                            }
                            // Min
                            else
                            {
                                if (gate_amp[g] > ascan[iAScan])
                                {
                                    gate_amp[g] = ascan[iAScan];
                                    gate_nmu[g] = iAScan;
                                }
                            }
                        }
                    }
                }
                // Puertas
                for (iAScan=(WORD)(ndat-12),g=0; g<USC_NUM_GATES; g++,iAScan+=(WORD)2)
                {
                    ascan[iAScan] = gate_amp[g];
                    ascan[iAScan+1] = gate_nmu[g];
                }
                result = USC_DecoBuffer(ascan, ndat);
                *numdat= ndat;
                delete [] ascan;
                delete [] AScanProm;
            }
        }
  // =============================================================
  // N O   P R O M E D I O  &  F I L T R O   E M I ===============
        else if (Ch[ch]._FiltroEMI && Ch[ch]._FiltroEMISW)
        {
            if (Ch[ch]._NFiltroEMI < 2) Ch[ch]._NFiltroEMI = 2;
            numrun = Ch[ch]._NFiltroEMI;
            if (numrun == 0) numrun = 1;
            for (iEMI=0; iEMI<numrun; iEMI++)
            {
                  if ((result = USC_Run()) < 0)
                     return RLOG(result);
            }

            ndat = USC_RDRegAscanSamplesNum();
            ndatmem = USC_RDRegMemoryDataNum();
            if (COM._Multicanal) ndat *= (WORD)USC_NUM_CHANNEL;

            size = (ndat)*Ch[ch]._NFiltroEMI;
            AScanProm = new short [size+100];
            ascan = new short [ndat+100];

            if ((result = USC_ReadMem(AScanProm, &ndatmem, size)) < 0) return RLOG(result);

            ascan[0] = AScanProm[0];
            ascan[1] = AScanProm[1];
            for (g=0; g<USC_NUM_GATES; g++)
            {
                // Max
                if (Ch[ch]._Gate[g].Tipo) gate_amp[g] = -1023;
                // Min
                else gate_amp[g] = 1023;
                gate_nmu[g] = Ch[ch]._Gate[g].NMIni;
            }
            for (iAScan=2; iAScan<ndat; iAScan++)
            {
                ascan[iAScan] = AScanProm[iAScan];
                for (iEMI=1; iEMI<Ch[ch]._NFiltroEMI; iEMI++)
                    if (abs(ascan[iAScan]) > abs(AScanProm[iAScan + ndat * iEMI]))
                        ascan[iAScan] = AScanProm[iAScan + ndat * iEMI];
                for (g=0; g<USC_NUM_GATES; g++)
                {
                    if (iAScan > Ch[ch]._Gate[g].NMIni &&
                        iAScan < Ch[ch]._Gate[g].NMFin)
                    {
                        // Max
                        if (Ch[ch]._Gate[g].Tipo)
                        {
                            if (gate_amp[g] < ascan[iAScan])
                            {
                                gate_amp[g] = ascan[iAScan];
                                gate_nmu[g] = iAScan;
                            }
                        }
                        // Min
                        else
                        {
                            if (gate_amp[g] > ascan[iAScan])
                            {
                                gate_amp[g] = ascan[iAScan];
                                gate_nmu[g] = iAScan;
                            }
                        }
                    }
                }
            }

            for (iAScan=(WORD)(ndat-12),g=0; g<USC_NUM_GATES; g++,iAScan+=(WORD)2)
            {
                ascan[iAScan] = gate_amp[g];
                ascan[iAScan+1] = gate_nmu[g];
            }
            result = USC_DecoBuffer(ascan, ndat);
            *numdat = ndat;
            delete [] AScanProm;
            delete [] ascan;
        }
  // =============================================================
  // N O   P R O M E D I O   &   N O   F I L T R O   E M I =======
        else
        {
            USC_Run();
            result = USC_AdqMem(numdat); // numero de datos de la trama
        }
    }
    else result = USC_AdqMem(numdat);

    return RLOG(result);
}
/* ----------------------------------------------------------------------
   USC_LoadFirmware
   ================
Descripcion:
   Carga el archivo que contiene el Firmware del Ultrascope.

Parametros:
   (*file):    puntero a la cadena de caracteres que contiene la ruta de
               acceso y el nombre del archivo de firmware.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadFirmware (char *file, int *firmware_progress)
{
int i, j, result;
FILE *fp;
int info_err = 0;
int lee, fin;
short par, impar;
char str_info[255];

    if (file == NULL)
    {
      sprintf (str_info, "\r\n   --> Opening Firmware File (USC.BIT)... Error Name", file);
      log_info(str_info);
      return ELOG("Error abriendo archivo del firmware (USC.BIT), acceso al archivo incorrecto.",EUSC_FILE);
    }
    if (!FileExists(AnsiString(file)))
    {
      sprintf (str_info, "\r\n   --> Opening Firmware File (USC.BIT)... Error Name", file);
      log_info(str_info);
      return ELOG("Error abriendo archivo del firmware (USC.BIT), acceso al archivo incorrecto.",EUSC_FILE);
    }

    if ((fp = fopen(file, "rb")) == NULL)
    {
      sprintf (str_info, "\r\n   --> Opening Firmware File (%s)... Error", file);
      log_info(str_info);
      return ELOG("Error abriendo archivo del firmware (USC.BIT), acceso al archivo incorrecto.",EUSC_FILE);
    }

    // NameBIT
    fseek(fp, 0x10L, SEEK_SET);
    for (fin=j=0; !info_err && j<SIZE_NAME_BIT && !fin; j++,i++)
    {
        if ((lee = fgetc(fp)) == EOF) info_err = fin = 1;
        else
        {
            USCInfo.NameBIT[j] = (char)lee;
            if (USCInfo.NameBIT[j] == 0x00) fin = 1;
        }
    }        for (j=0; j<3; j++,i++) fgetc(fp);

    // FPGABIT
    for (fin=j=0; !info_err && j<SIZE_FPGA_BIT && !fin; j++,i++)
    {
        if ((lee = fgetc(fp)) == EOF) info_err = fin = 1;
        else
        {
            USCInfo.FPGABIT[j] = (char)lee;
            if (USCInfo.FPGABIT[j] == 0x00) fin = 1;
        }
    }
    for (j=0; j<3; j++,i++) fgetc(fp);

    // DateBIT
    for (fin=j=0; !info_err && j<SIZE_DATE_BIT && !fin; j++,i++)
    {
        if ((lee = fgetc(fp)) == EOF) info_err = fin = 1;
        else
        {
            USCInfo.DateBIT[j] = (char)lee;
            if (USCInfo.DateBIT[j] == 0x00) fin = 1;
        }
    }
    for (j=0; j<3; j++,i++) fgetc(fp);

    // TimeBIT
    for (fin=j=0; !info_err && j<SIZE_TIME_BIT && !fin; j++,i++)
    {
        if ((lee = fgetc(fp)) == EOF) info_err = fin = 1;
        else
        {
            USCInfo.TimeBIT[j] = (char)lee;
            if (USCInfo.TimeBIT[j] == 0x00) fin = 1;
        }
    }

    fseek(fp, 0L, SEEK_END);
    fclose(fp);

    if ((result = HW_LoadFirmware(file, firmware_progress)) < 0)
      return RLOG(result);

    USC_IniUSC();
//#ifdef _USC_AIR
   if (USC_InfoLowFrequencySystem() == 1) // Low Frequency System
   {
       if ((result = USC_SetAir(1)) < 0) return RLOG(result);
   }
   else
   {
//#else
      if ((result = USC_SetAir(0)) < 0) return RLOG(result);
   }
//#endif
    if ((result = USC_SetAdjustOffset(&par, &impar,0)) < 0) return RLOG(result);
    USC_SetEncoderZero();
    return RLOG(USC_SetChannel(0));
}
/* ----------------------------------------------------------------------
   USC_AscanCounterIni
   ===================
Descripcion:
   Inicializa el contador de Ascan adquiridas.
   ---------------------------------------------------------------------- */
void USC_AscanCounterIni (void) {COM._IniAScanCounter = 1;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_Connected(void) {return flag_open;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_GetFirmwareSize (char *path)
{
char file[255];
int handle;
int firmware_size = 0;

   sprintf(file, "%s%s", path, USC_FIRMWARE_FILE);
   if (!FileExists(AnsiString(file)))
      return ELOG("Error abriendo archivo del firmware (.BIT), acceso al archivo incorrecto.",EUSC_FILE);
   if ((handle = open (file, O_BINARY)) >= 0)
      firmware_size = filelength(handle);
   close(handle);

   return firmware_size;
}


