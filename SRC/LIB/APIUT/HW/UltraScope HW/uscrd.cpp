/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */
#include "uscdef.h"
#include "usc.h"
#include "uscreg.h"
#include "uscbuffer.h"
#include "hw\hw_v1.h"
#include "errusc.h"
#include "log.h"

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X T E R N A S ---------------------------
   ====================================================================== */

int USC_AdqMem (WORD *st, unsigned long *data);

/* ______________________________________________________________________
   ------ F U N C I O N E S   N O   E X P O R T A D A S -----------------
   ====================================================================== */
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int USC_ReadMem (short *data, ULONG *numdat, ULONG numdatmax)
{
ULONG ndat, ndat_aux;
short tndat;
int fin;
WORD disp = HW_GetWRCO_DISP();
#define SIZE_BLQ_READ   65535

    *numdat = 0;
    if (disp == USC_WRCO_DISP_PRF && HW_GetWINT0_MAN())
    {
        HW_ClearMem();
        HW_ReadMem(1, &tndat);
        ndat = tndat*2;
        data[0] = tndat;
        HW_ReadMem(ndat-1, data+1);
        *numdat = ndat;
        return EUSC_NONE;
    }
    else ndat = (ULONG)HW_RDNDAT();

    if (ndat == 0)
        return EUSC_NONE;

    if (ndat > SIZE_BUFFER)
        return ELOG("Error desbordamiento de buffer (durante la adquisicion), el numero de datos leidos es superior al tamaño del buffer de los canales.",EUSC_BUFFER_ADQ_OVF_1);

    // Numero datos en memoria > 65535
    if (ndat > SIZE_BLQ_READ)
    {
        // Numero datos en memoria < 65535 * 2 (n. datos max ultrascope)
        if (ndat < SIZE_BLQ_READ*2)
        {
            HW_ReadMem((WORD)SIZE_BLQ_READ, data);
            HW_ReadMem((WORD)(ndat-SIZE_BLQ_READ), &data[SIZE_BLQ_READ]);
        }
        // Numero datos en memoria >= 65535 * 2 (n. datos max ultrascope)
        else
        {
            HW_ReadMem((WORD)SIZE_BLQ_READ, data);
            HW_ReadMem((WORD)SIZE_BLQ_READ, &data[SIZE_BLQ_READ]);

            for (ndat_aux = SIZE_BLQ_READ*2, fin = 0; !fin; ndat_aux += SIZE_BLQ_READ*2)
            {
                ndat = HW_RDNDAT();
                if (ndat_aux + ndat > numdatmax)
                    return ELOG("Error desbordamiento de buffer (durante la adquisicion), el numero de datos leidos es superior al tamaño del buffer temporal de adquisicion.",EUSC_BUFFER_ADQ_OVF_2);
                if (ndat > SIZE_BLQ_READ)
                {
                    if (ndat < SIZE_BLQ_READ*2)
                    {
                        HW_ReadMem((WORD)SIZE_BLQ_READ, &data[ndat_aux]);
                        HW_ReadMem((WORD)(ndat-SIZE_BLQ_READ), &data[ndat_aux+SIZE_BLQ_READ]);
                        ndat += ndat_aux;
                        fin = 1;
                    }
                    else
                    {
                        HW_ReadMem((WORD)SIZE_BLQ_READ, &data[ndat_aux]);
                        HW_ReadMem((WORD)SIZE_BLQ_READ, &data[ndat_aux+SIZE_BLQ_READ]);
                    }
                }
                else {HW_ReadMem(ndat, &data[ndat_aux]); ndat += ndat_aux; fin = 1;}
            }
        }
    }
    // Numero datos en memoria <= SIZE_BLQ_READ
    else HW_ReadMem(ndat, data);
    *numdat = ndat;
    return EUSC_NONE;
}

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */

/* ----------------------------------------------------------------------
   USC_RDRegEncoderCounter
   =======================
Descripcion:
   Lee el valor actual de los contadores de los encoders.

Parámetros:
   (*encx): El numero incremental de pasos actual del encoder X.
            El signo del numero de pasos indica el sentido de giro.
   (*ency): El numero incremental de pasos actual del encoder Y.
            El signo del numero de pasos indica el sentido de giro.
   ---------------------------------------------------------------------- */
void USC_RDRegEncoderCounter(long *encx, long *ency)
{
   HW_RDENC(encx, ency);
   (*encx) *= COM._SignENCX;
   (*ency) *= COM._SignENCY;
}
/* ----------------------------------------------------------------------
   USC_ErrorCheck_WR
   ===============
Descripcion:
   Lee el valor actual de la palabra de estado.
   Si en se detecta un error de desbordamiento de memoria, se borra la memoria,
   y se inicializan los punteros de acceso.

Devuelve:
   La palabra de estado.
   ---------------------------------------------------------------------- */
int USC_ErrorCheck_WR (void)
{
unsigned short st = HW_RDPE();

    if (st & USC_MASC_ERWR)
    {
        HW_ClearMem();
        return ELOG(charEUSC_PE_RW,EUSC_PE_RW);
    }
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_RDRegAscanSamplesNum
   ========================
Descripcion:
   Lee el numero de muestras del ultimo Ascan procesado por el Ultrascope.

Devuelve:
   El numero de muestras efectivamente adquiridas en el ciclo de procesamiento
   actual.
   ---------------------------------------------------------------------- */
ULONG USC_RDRegAscanSamplesNum (void) {return (ULONG)HW_RDNMU();}
/* ----------------------------------------------------------------------
   USC_RDRegMemoryDataNum
   ======================
Descripcion:
   Lee el numero de muestras almacenadas en la memoria del Ultrascope,
   muestras correspondientes a uno o a varias Ascan adquiridas.

Devuelve:
   El numero de muestras almacenadas en la memoria del Ultrascope.
   ---------------------------------------------------------------------- */
ULONG USC_RDRegMemoryDataNum (void) {return HW_RDNDAT();}
/* ----------------------------------------------------------------------
   USC_RDRegFirmware
   =================
Descripcion:
   Comprueba si está cargado el Firmware.

Devuelve:
   0 --> el Firmware no está cargado.
   1 --> el Firmware está cargado.
   ---------------------------------------------------------------------- */
int USC_RDRegFirmware (void) {return HW_FPGAOK();}







