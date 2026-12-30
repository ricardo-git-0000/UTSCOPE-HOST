#include "hwdef.h"
/*********************************************************
		 FICHEROS A INCLUIR
*********************************************************/
#include "hw_v1.h"
#include "hwreg_v1.h"
#include <sys\timeb.h>

/*******************************************************************************
*******************************************************************************/

/********** (0) R D P E ---> Funciones de acceso a Bits. **********************/

WORD HW_RDPE (void) {return io_inport(adRDPE);}

/********** (1) R D P K ---> Funciones de acceso a Bits. **********************/

WORD HW_RDPK (void) {return io_inport(adRDPK);}

/********** (2) R D N D A T ---> Funciones de acceso a Bits. ******************/

ULONG HW_RDNDAT (void) {return (ULONG)(io_inport(adRNDAT) * 2);}

/********** (3) R M M ---> Funciones de acceso a Bits. ************************/

//WORD HW_RMM (void) {return io_inport(adRMM);}

/********** (4) R D N M U ---> Funciones de acceso a Bits. ********************/

WORD HW_RDNMU (void)
{
/*int aux = io_inport(adRNMU);
   aux = io_inport(adRNDAT);
   return  aux;*/
   return io_inport(adRNMU) * 2;
}

/********** (5) R D T R Z ---> Funciones de acceso a Bits. ********************/

void HW_RDTRZ (unsigned int ndat, short *datos)
{
//#ifdef _USC_USB
   io_inportbuf(adRDTRZ,ndat,datos);
/*#else
unsigned int i;

    for (i=0; i<ndat; i++)
	    datos[i] = io_inport(adRDTRZ);
#endif*/
}

/********** (6) R D I D N ---> Funciones de acceso a Bits. ********************/

WORD HW_RDIDN (void) {return io_inport(adRIDN);}

/********** (7) R D E N C ---> Funciones de acceso a Bits. ********************/

void HW_RDENC (long *encx, long *ency)
{
LWORD aux1, aux2, x, y;

	  aux1 = io_inport(adRDENC);  //Parte baja
	  aux2 = io_inport(adRDENC);  //Parte alta
     y = ((aux2 << 16) + aux1) & 0xFFFFFFFF;
	  aux1 = io_inport(adRDENC);  //Parte baja
	  aux2 = io_inport(adRDENC);  //Parte alta
     x = ((aux2 << 16) + aux1) & 0xFFFFFFFF;
     (*encx) = x;
     (*ency) = y;
}


void HW_ReadMem (unsigned int NumDat, short *Datos)
{
    io_inportbuf(adRDTRZ,(WORD)NumDat,Datos);
}

//int HW_ReadNumDatosMem (void) {return io_inport(adRNDAT) * 2;}

int HW_WaitHTRG(void)
{
WORD st;
int result = 0, fin = 0;
struct timeb start, t;
unsigned int timeout = 1000;
unsigned int m;

   ftime(&start);
   while (!fin)
   {
      ftime(&t);
      m = (t.time - start.time) * 1000 + t.millitm;
      if (m > timeout) fin = 1;
      st = HW_RDPE();
      if ((st & MASC_HTRG) == MASC_HTRG) result = fin = 1;
   }
   return result;
}

WORD HW_WaitEOP(void)
{
WORD st;
//long i;
int fin = 0;
struct timeb start, t;
unsigned int timeout = 1000;
unsigned int m;

    ftime(&start);
    while (!fin)
    {
        ftime(&t);
        m = (t.time - start.time) * 1000 + t.millitm;
        if (m > timeout)
            fin = 1;
	    st = HW_RDPE();
        // No esta en proceso.
        if ((st & MASC_RUN) != MASC_RUN) fin = 1;
        // No se ha producido el disoaro en el tiempo programado.
        if ((st & MASC_ERDSP) == MASC_ERDSP) fin = 1;
    }
    return st;
}

int HW_FPGAOK (void)
{
WORD aux;

    aux= HW_RDIDN();
    return (aux==0xC51C);
}







