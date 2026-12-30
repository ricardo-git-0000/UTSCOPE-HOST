#include "uscdef.h"
#include "uscbuffer.h"
#include "uscreg.h"
#include "usc.h"
#include "com.h"
#include "hw\hw_v1.h"
#include "errusc.h"
#include "log.h"
#include "utils.h"

short *BUFFERDATA = NULL;
TBuffer BUFFER[USC_NUM_CHANNEL];

unsigned long TBuffer::ReadNumMuestras (void)
{
unsigned long tr = rd;
unsigned long ndat, result = 0;

    if (numdatos > 0)
    {
        // Numero de datos de la AScan
        if (tr > SIZE_BUFFER) tr = 0;
        ndat = (unsigned short)buffer[tr] * 2;
        if ((ndat - 7 * 2) < 0)
            Clear();
        else result = ndat - 7 * 2;
    }
    return result;
}

unsigned int TBuffer::ReadNumDatos (void)
{
    return numdatos;
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
void TBuffer::Clear (void) {wr = rd = numdatos = 0;}
int TBuffer::Add (short *trama, unsigned int ndat)
{
unsigned int blq1, blq2;

    if (ndat > 0)
    {
#ifdef _CRITICAL_SECTION
        plock->Acquire(); // lock out other threads
#endif
        if (numdatos + ndat > SIZE_BUFFER)
        {
            Clear();
            HW_ClearMem();
#ifdef _CRITICAL_SECTION
            plock->Release();
#endif
            return ELOG("Error desbordamiento de buffer TIPO 1 (al incrementar el buffer de canal), el numero de datos leidos es superior al tamaño del buffer de los canales.",EUSC_BUFFER_ADD_OVF_1);
        }
        else
        {
            if (wr >= rd)
            {
                if (wr + ndat > SIZE_BUFFER)
                {
                    blq1 = SIZE_BUFFER - wr;
                    memcpy(&buffer[wr], trama, blq1*2);
                    wr=0;
                    blq2 = ndat - blq1;
                    if (rd < blq2)
                    {
                        Clear();
                        HW_ClearMem();
#ifdef _CRITICAL_SECTION
                        plock->Release();
#endif
                        return ELOG("Error desbordamiento de buffer TIPO 2 (al incrementar el buffer de canal), el numero de datos leidos es superior al tamaño del buffer de los canales.",EUSC_BUFFER_ADD_OVF_2);
                    }
                    else
                    {
                        memcpy(&buffer[wr], trama+blq1, blq2*2);
                        wr+=blq2;
                    }
                }
                else
                {
                    memcpy(&buffer[wr], trama, ndat*2);
                    wr+=ndat;
                }
            }
            else
            {
                if (rd - wr < ndat)
                {
                    Clear();
                    HW_ClearMem();
#ifdef _CRITICAL_SECTION
                    plock->Release();
#endif
                    return ELOG("Error desbordamiento de buffer TIPO 3 (al incrementar el buffer de canal), el numero de datos leidos es superior al tamaño del buffer de los canales.",EUSC_BUFFER_ADD_OVF_3);
                }
                else
                {
                    memcpy(&buffer[wr], trama, ndat*2);
                    wr+=ndat;
                }
            }
            numdatos+=ndat;
        }
    }
#ifdef _CRITICAL_SECTION
    plock->Release();
#endif
    return EUSC_NONE;
}

int TBuffer::Read (short *ascan, unsigned long *ndat_ascan, unsigned long *ndat)
{
unsigned long tr = rd;
BYTE ch;
unsigned long i, ical, aux;
short apk;
WORD nmupk, pe;
float apk_app, esc, reject_min, reject_max;
unsigned int dif;
int result = EUSC_NONE;

    *ndat = 0;
    *ndat_ascan = 0;
    if (numdatos > 0)
    {
#ifdef _CRITICAL_SECTION
        plock->Acquire(); // lock out other threads
#endif
        // Numero de datos de la AScan y la información adicional.
        if (tr >= SIZE_BUFFER)
        tr = 0;
        aux = (unsigned short)buffer[tr] * 2;
        if ((aux - 7 * 2) < 0)
        {
            Clear();
#ifdef _CRITICAL_SECTION
            plock->Release();
#endif
            return ELOG("Error trama incorrecta en el buffer del canal, la trama leida del buffer del canal indica que contiene un numero de datos inferior al tamaño minimo correcpondiente a la cabecera.",EUSC_BUFFER_RD_NDAT);
        }
        {tr++; if (tr >= SIZE_BUFFER)
        tr=0;}

        // Palabra de estado
        pe = buffer[tr];
        ch = (BYTE)(pe & 0x07);
        Ch[ch]._PES = pe;
        Ch[ch]._NumDatos = aux - 7 * 2;
        {tr++; if (tr >= SIZE_BUFFER)
        tr=0;}

        esc = Ch[ch]._FactorGAN;
        if (HW_GetWRCO_MODO(ch) == USC_ADQMODE_VID) esc *= Ch[ch]._EscalaVID;

        if (Ch[ch]._NumDatos > 0 && ascan!= NULL)
        {
            if (HW_GetWRCO_MODO(ch) == USC_ADQMODE_VID)
            {
                for (i=0; i<Ch[ch]._NumDatos; i++)
                {
                    if (i<Ch[ch]._USCNMu)
                    {
                        ascan[i] = buffer[tr] * esc;
                        if (ascan[i] > 1023) ascan[i] = 1023;

                        if (ascan[i] > USC_AMP_MAX_VID) ascan[i] = USC_AMP_MAX_VID;

                        if (Ch[ch]._Reject > 0)
                        {
                            reject_min = (float)Ch[ch]._Reject * USC_AMP_MAX_VID / 100.;
                            if ((float)ascan[i] < reject_min) ascan[i] = 0;
                        }

    #ifdef _8BITS
                        ascan[i] = ascan[i] / 4;
                        if (ascan[i] > 255) ascan[i] = 255;
    #endif
                    }
                    {tr++; if (tr >= SIZE_BUFFER)
                    tr=0;}
                }
            }
            else
            {
                for (CALC[ch].found=0,i=0; i<Ch[ch]._NumDatos; i++)
                {
                    if (i<Ch[ch]._USCNMu)
                    {
                        ascan[i] = buffer[tr] * esc;
                        if (ascan[i] > USC_AMP_MAX_RF) ascan[i] = USC_AMP_MAX_RF;
                        if (ascan[i] < USC_AMP_MIN_RF) ascan[i] = USC_AMP_MIN_RF;

                        // Calculo del tiempo inicial de un pulso que supere un umbral determinado
                        if (CALC[ch].enable && !CALC[ch].found)
                        {
                            if (ascan[i] >= CALC[ch].thr_detect_RF)
                            {
                                CALC[ch].data_detect.ad = ascan[i];
                                CALC[ch].data_detect.nmu = i;
                                CALC[ch].data_detect.t = USC_SamplesNumToAcqTime(i,ch);
                                CALC[ch].data_detect.a = USC_ADToATP(ascan[i], ch);
                                for (ical=i; !CALC[ch].found && ical > 0; ical--)
                                {
                                    if (ascan[ical] <= CALC[ch].thr_calc)
                                    {
                                        CALC[ch].data_calc.ad = ascan[ical];
                                        CALC[ch].data_calc.nmu = ical;
                                        CALC[ch].data_calc.t = USC_SamplesNumToAcqTime(ical,ch);
                                        CALC[ch].data_calc.a = USC_ADToATP(ascan[ical], ch);
                                        CALC[ch].found = 1;
                                    }
                                }
                            }
                        }
                        // -----------------------------------------------------------------------
                        if (Ch[ch]._Reject > 0)
                        {
                            reject_min = (float)Ch[ch]._Reject * USC_AMP_MAX_RF / 100.;
                            reject_max = (float)Ch[ch]._Reject * USC_AMP_MIN_RF / 100.;
                            if ((ascan[i] > 0 && (float)ascan[i] < reject_min) ||
                                (ascan[i] < 0 && (float)ascan[i] > reject_max))
                                ascan[i] = 0;
                        }

    #ifdef _8BITS
                        ascan[i] = ascan[i] / 4;
                        if (ascan[i] > 127) ascan[i] = 127;
                        if (ascan[i] < -128) ascan[i] = -128;
    #endif
                    }
                    {tr++; if (tr >= SIZE_BUFFER)
                    tr=0;}
                }
            }
        }

        // Puertas
        for (i=0; i<USC_NUM_GATES; i++)
        {
            if (Ch[ch]._Gate[i].Enable)
            {
                apk = buffer[tr]; {tr++; if (tr >= SIZE_BUFFER) tr=0;}
                apk *= esc;
                if (apk > USC_AMP_MAX_VID) apk = USC_AMP_MAX_VID;

                nmupk = buffer[tr]; {tr++; if (tr >= SIZE_BUFFER) tr=0;}

                apk_app = USC_ADToATP(apk, ch);
                if (Ch[ch]._Gate[i].Tipo && apk_app >= Ch[ch]._Gate[i].Umbral)
                    Ch[ch]._Gate[i].peak = true;
                else if (!Ch[ch]._Gate[i].Tipo && apk_app <= Ch[ch]._Gate[i].Umbral)
                    Ch[ch]._Gate[i].peak = true;
                else Ch[ch]._Gate[i].peak = false;

                if (Ch[ch]._Gate[i].peak)
                {
                    Ch[ch]._Gate[i].Apk = apk;
                    Ch[ch]._Gate[i].Apk_App = apk_app;
                    Ch[ch]._Gate[i].NMpk = Round16u((float)nmupk / (float)HW_GetWTS_R(ch));
                    Ch[ch]._Gate[i].Tpk = USC_SamplesNumToAcqTime(Ch[ch]._Gate[i].NMpk,ch);
                }
            }
            else {tr+=2; if (tr >= SIZE_BUFFER)
            tr=0;}
        }

        // Tiempo Inicial de la puerta enlazada 2
        Ch[ch]._GateEnlaza_NMuIni = buffer[tr];
        {tr+=2; if (tr >= SIZE_BUFFER)
        tr=0;}

        // Lectura de encoder Y Lo
        Ch[ch]._EncoderAScanY = buffer[tr] & 0xFFFF;
        {tr++; if (tr >= SIZE_BUFFER)
        tr=0;}

        // Lectura de encoder Y Hi
        Ch[ch]._EncoderAScanY |= (buffer[tr]<<16);
        {tr++; if (tr >= SIZE_BUFFER)
        tr=0;}

        // Lectura de encoder X Lo
        Ch[ch]._EncoderAScanX = buffer[tr] & 0xFFFF;
        {tr++; if (tr >= SIZE_BUFFER)
        tr=0;}

        // Lectura de encoder X Hi
        Ch[ch]._EncoderAScanX |= (buffer[tr]<<16);
        {tr++; if (tr >= SIZE_BUFFER)
        tr=0;}

        // Palabras de seguridad
        if ((WORD)buffer[tr] != 0xC51C)
        {
            Clear(); Ch[ch]._NumDatos = 0;
#ifdef _CRITICAL_SECTION
            plock->Release();
#endif
            return ELOG("Error trama incorrecta en el buffer del canal, la trama leida del buffer no tiene la palabra de control.",EUSC_BUFFER_RD_WORD);
        }
        {tr++; if (tr >= SIZE_BUFFER)tr=0;}

        // Contador
        Ch[ch]._AScan_Count = (WORD)buffer[tr];
        if (COM._IniAScanCounter)
        {
            COM._AScanCounter = (WORD)buffer[tr];
            COM._AScanPerdidas = 0;
            if (COM._AScanCounter != 0xFFFF) COM._IniAScanCounter = 0;
        }
        else
        {
            dif = (WORD)abs((WORD)buffer[tr] - (WORD)COM._AScanCounter);
            if (dif > 1 && (WORD)buffer[tr] != 0xFFFF && (WORD)COM._AScanCounter != 0)
                COM._AScanPerdidas += dif;
            COM._AScanCounter = (WORD)buffer[tr];
            if (COM._AScanCounter == 0xFFFF)
                COM._AScanCounter = 0;
        }
        {tr++; if (tr >= SIZE_BUFFER)
         tr=0;}

        rd = tr;
        numdatos -= aux;
        *ndat = aux;
//            *ndat_ascan = Ch[ch]._NumDatos;
        *ndat_ascan = Ch[ch]._USCNMu;
#ifdef _CRITICAL_SECTION
        plock->Release();
#endif
    }
    return EUSC_NONE;
}


void BUFCreate (void)
{
int i;

	BUFFERDATA = (short *)malloc (sizeof(short)*SIZE_BUFFER*USC_NUM_CHANNEL);
	if (BUFFERDATA == NULL)
    {
        ELOG("Error de memoria (malloc), reserva de memoria dinamica incorrecta.",EUSC_MEM);
        exit(1);
    }
    for (i=0; i<USC_NUM_CHANNEL; i++)
    {
#ifdef _CRITICAL_SECTION
        BUFFER[i].plock = new TCriticalSection();
#endif
        BUFFER[i].buffer = &BUFFERDATA[i];
        BUFFER[i].Clear();
    }
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
void BUFDelete (void)
{
int i;

	if (BUFFERDATA != NULL) free(BUFFERDATA);
   BUFFERDATA = NULL;
   for (i=0; i<USC_NUM_CHANNEL; i++)
   {
#ifdef _CRITICAL_SECTION
      if (BUFFER[i].plock != NULL) {delete BUFFER[i].plock; BUFFER[i].plock = NULL;}
#endif
      BUFFER[i].buffer = NULL;
      BUFFER[i].wr = BUFFER[i].rd = BUFFER[i].numdatos = 0;
   }
}

