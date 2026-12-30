#include "uscdef.h"
#include "usccalc.h"
#include "uscreg.h"
#include "uscbuffer.h"
#include "hw\hw_v1.h"
#include "hw\hwreg_v1.h"
#include "errusc.h"
#include "log.h"
#include "utils.h"
#include "usc.h"

#include <math.h>

int gb_min_srate = 1;
int gb_min_reductor_factor = 1;

//========================================================
/*                       invspec
											 ==========

Descripcion: Realiza la inversion espectral de N coeficientes pasados en *B

Parametros:
		N= numero de coeficientes
		B= array de coeficientes de entrada/salida

Efectos laterales:
		Modifica los coeficientes pasados por referencia
*/
//----------------------------------------------------

void invspec(int N, float *B)
{
int i, m;

	 m=(N+1)/2;
	 for (i=0; i<=N; i++)
			B[i]=-B[i];
	 B[m]=1+B[m];
} // fin invspec


//========================================================
/*                        fpbajo
												==========

Descripcion: Calcula filtro paso-bajo de orden N,
						 frecuencia corte fc (relativa a Nyquist=fs/2)

Parametros:
	 N= orden del filtro. Nota: numero de coeficientes = N+1
	 fc = frecuencia de corte relativa a la de Nyquist fs/2
	 *B = puntero a vector de coeficientes resultantes

*/
//----------------------------------------------------

void fpbajo (int N, float fc, float *B)

{
float pi=3.141592;
float win[255];
int k;
float sB;

	 for (k=0; k<255; k++)
			win[k]=0;
	 sB=0;
	 for (k=0; k<=N; k++)          // Calcular ventana de Hamming
			win[k]=0.54-0.46*cos(2*pi*k/N);

	 for (k=0; k < N/2; k++)
	 {
			B[k]=win[k]*sin(pi*fc*(k-N/2))/(k-N/2);
			sB=sB+B[k];
	 }
	 B[N/2]= win[N/2]*pi*fc;
	 sB=sB+B[N/2];
	 for (k=N/2+1; k <= N; k++)
	 {
			if ((k-N/2) != 0) B[k]=win[k]*sin(pi*fc*(k-N/2))/(k-N/2);
			sB=sB+B[k];
	 }
// Normalización para ganancia unidad a frecuencia cero:
	 for (k=0; k<=N && sB != 0; k++)
			B[k]= B[k]/sB;
} // fin fpbajo


//========================================================
/*                       fpbanda
											 ==========

Descripcion: Calcula filtro paso-banda  de orden N

Parametros:
	 N = orden del filtro. Nota: numero coeficientes = N+1
	 fb = frecuencia baja relativa a la de Nyquist = fmuestreo/2
	 fa = frecuencia alta relativa a la de Nyquist = fmuestreo/2
	 *BA = puntero a vector de coeficientes

*/
//----------------------------------------------------

void fpbanda (int N, float fb, float fa, float *BA)
{
float BB[255];
int k;

	 fpbajo(N, fb, BB);            // Paso-bajo en fb
	 fpbajo(N, fa, BA);            // Paso-bajo en fa
	 invspec(N, BA);               // Paso-alto en fa
	 for (k=0; k<=N; k++)
	 BA[k] = BB[k] + BA[k];        // Notch entre fb y fa
	 invspec(N, BA);               // Paso-banda entre fb y fa
} // fin fpbanda


//========================================================
/*                      discretiza
												==========

Descripcion: Discretiza los coeficientes a b bits, con maxima ganancia
						 esto es, el coeficiente mayor se iguala a 2.^(b-1)-1

Parametros:
	 N = orden del filtro (numero coeficientes = N+1)
	 *B = puntero a vector de coeficientes de entrada
	 *Bd = puntero a vector de coeficientes discretizados (salida)

*/
//----------------------------------------------------

void discretiza(int N, int b, float *B, short *Bd)
{
float aux, mxB;
int i;
int mxK;

	mxK=(1 << (b-1))-1;
	mxB=-1E10;    //un valor exageradamente bajo...
	for (i=0; i<=N; i++)
    {
        if (fabs(B[i]) > mxB) mxB = B[i];
    }
	for (i=0; mxB>0 && i<=N; i++)
    {
        aux = B[i] / mxB;
		Bd[i]= Round16(mxK * aux);
    }
} // fin discretiza


//========================================================
/*                       espectro
												==========

Descripcion: Calcula el espectro del vector x, de N muestras, N=par
// El espectro se compone de N/2 puntos, desde frecuencia 0 a la de Nyquist
// Para un vector con un numero impar de muestras, añadir una a 0.
// Para obtener un espectro de 100 puntos, a¤adir los ceros necesarios al
// vector de entrada x hasta completar N=200.

{

Parametros:
	 N = numero de muestras del vector de entrada
	 *x = puntero a vector de muestras de entrada
	 *y = puntero a vector de espectro de salida

Devuelve:
		Devuelve el valor maximo del espectro (util para normalizar)
*/
//----------------------------------------------------

float espectro(int N, float *x, float *y)
{
int i, k;
float Re, Im;
float maxspec=0.0;
float aux;

   for (k=0; k< N/2-1; k++)
   {
      Re=0.0;
      Im=0.0;
      aux = 2*M_PI*(float)k;
      for (i=0; i<= N; i++)
      {
	 Re= Re + x[i]*cos(aux*i/(N+1.0));
	 Im= Im + x[i]*sin(aux*i/(N+1.0));
      } //fin bucle i
      y[k]= sqrt(Re*Re + Im*Im);
      if (y[k] > maxspec)
	 maxspec=y[k];
   } // fin bucle k
   return maxspec;

} // fin espectro

//========================================================
/*                     funit
											=======

Descripcion: Calcula un filtro unidad

Parametros:
	 N = orden del filtro (numero coefs = N+1)
	 *B = puntero a vector de coeficientes

*/
//----------------------------------------------------
void funit(int N, float *B)
{
WORD k;
	 for (k=0; k<=N; k++)
			B[k]= 0.0;
	 B[N/2] = 1.0;
}

//========================================================
/*                      CalculaFiltro
			=============

Descripcion: Obtiene los coeficientes discretizados para un filtro FIR
	     de orden NFIL (global), con NBITCOE bits cada uno (global)

Parametros:
     fb: frecuencia baja
     fa: frecuencia alta
     fs: frecuencia de muestreo

Notas: si fb <= fs/NFIL crea un paso-bajo con frecuencia de corte fa
       si, adem s, fa >= fs/2, crea un paso-todo (filtro unidad)

Devuelve: el valor te¢rico del escalado ¢ptimo para ecualizar la amplitud
	  de la respuesta a la del filtro unidad.

*/
//----------------------------------------------------
WORD CalculaFiltro(float fb, float fa, float fs, short *Bd)
{
float  spec[2*NFIL];               // espectro del filtro
WORD k = 0;
float max;
float B[NFIL+1];
WORD aux;
float fa_max = fs/2. - fs/NFIL;

   if (gb_usc_low_frequency_system == 0 && fb < gb_usc_rf_filter_limit_low)
      fb = gb_usc_rf_filter_limit_low;

    fa /= 1000.;
    fb /= 1000.;
    if (fs > 0)
    {
//    fa /= (80. / fs);
//    if (fa >= 3.*fs/8.) fa = 3.*fs/8.;
    if (fa > fa_max) fa = fs / 2.;

    if (fb<=fs/NFIL) fpbajo(NFIL, 2.*fa/fs, B);
    else fpbanda(NFIL, 2.*fb/fs, 2.*fa/fs, B);

    discretiza(NFIL, NBITCOE, B, Bd);
    for (k=0; k<NFIL+1;k++) B[k] = (float)Bd[k];
    max=espectro(NFIL, B, spec);            //maximo de espectro
    aux=(1 << NBITCOE)-1;                   //maximo valor con NBITCOE
    max=2.0*max/(aux+1);                    //maximo normalizado
    k = Round16u(aux/max);               //escala calculada
    if (k > aux) k = aux;
    }
    return k;
}

//========================================================
/*                      CalculaFilVideo
			===============

Descripcion: Calcula y programa el filtro de video ¢ptimo en funci¢n de
	     la frecuencia de la se¤al y de la de muestreo

Parametros:
	  fr: frecuencia de la se¤al de radiofrecuencia
     fs: frecuencia de muestreo
     fact: puntero a variable float para normalizar (factor escalado)

Devuelve:
     El orden del filtro

*/
//----------------------------------------------------

WORD CalculaFilVideo (WORD frec_t, float fs, float *fact)
{
WORD Nopt = 0;
float fr;

    fr = frec_t / 1000.;
    if (fr > 0)
    {
        *fact = 1.0;
        if (fr>fs/2)
            Nopt = 1;
        else
        {
            Nopt = Round16u(fs/fr);
            if (Nopt > 16) Nopt = 16;
            if (Nopt <= 2) *fact = 2./Nopt;
            else if (Nopt <= 4) *fact = 4./Nopt;
            else if (Nopt <= 8) *fact = 8./Nopt;
            else *fact = 16./Nopt;
        }
    }
    if (Nopt == 1) *fact = 2;
    else if (Nopt ==2) *fact = 1;
//    (*fact) *= 1.01;
//    (*fact) *= 1.7;
    (*fact) *= 1.5;

    return Nopt;
}  //fin CalculaFilVideo


/* ----------------------------------------------------------------------
    USC_CalculaFactorCompresion
    ===========================
Descripcion:
    Calcula el factor de mopresión minimo permitido.

Devuelve:
    El factor de compresion minimo permitido para que no se desborde
    la memoria.
   ---------------------------------------------------------------------- */
int USC_CalculaFactorCompresion(int ch)
{
long size_adq, size_red;
int srate, factorc = 0;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if ((srate = HW_GetWTS_D(ch)) < 0) return RLOG(srate);
    if (srate > 0)
    {
        // Factor inical = 1
        factorc = 1;
        size_red = size_adq = Ch[ch]._TAdq * USC_RangeMaxSamplingFrequency() /
            (float)srate + USC_STX_ASCAN + USC_ETX_ASCAN + NMUESTRAS_MAS + 14;

        // Si esta limitado el numero de muestras
        if (COM._NumDatosAScan > 0) size_red = COM._NumDatosAScan;

        // Si se aplica el filtro EMI Software
        if (Ch[ch]._FiltroEMI && Ch[ch]._FiltroEMISW)
        {
            size_adq *= Ch[ch]._NFiltroEMI;
            size_red *= Ch[ch]._NFiltroEMI;
        }
        // Si se aplica el promedio Software
        if (Ch[ch]._Promedio)
        {
            size_adq *= Ch[ch]._NPromedio;
            size_red *= Ch[ch]._NPromedio;
        }
        // Si esta activado el modo multicanal RONDA
        if (COM._Multicanal)
        {
            size_adq *= USC_NUM_CHANNEL;
            size_red *= USC_NUM_CHANNEL;
        }
        if (size_red > USC_MAX_NMU_ASCAN) size_red = USC_MAX_NMU_ASCAN;
        if (size_adq > size_red) factorc = Round32(((float)size_adq / (float)size_red) + 0.5) + 1;
        if (factorc > USC_MAX_FACTOR_R) factorc = USC_MAX_FACTOR_R;
    }
    gb_min_reductor_factor = factorc;
    return factorc;
}

int USC_CalculaFactorDiezmado (int ch)
{
float f, tmax;
float frecm;// = FREC_MUESTREO_MAX;
WORD srate;
unsigned long n_samples;
BOOL enc;
WORD srate_tadq = 1;
int result;

   if (ch < 0) ch = HW_GetChannel();
   else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);

   if (Ch[ch]._acqMode == USC_ADQMODE_VID)
   {
      if (Ch[ch]._Frec_P != 0) f = 16 * Ch[ch]._Frec_P / 1000.;
      else f = 16;
      if (f > USC_RangeMaxSamplingFrequency()) f = USC_RangeMaxSamplingFrequency();
      srate_tadq = Round16u(USC_RangeMaxSamplingFrequency()/f);
   }
   else f = USC_RangeMaxSamplingFrequency();
   for (srate = Round16u(USC_RangeMaxSamplingFrequency()/f), enc=false; srate <= 16 && !enc;)
   {
      if (f > 20 && srate < 4)
      {
         tmax = 2. * (float)srate / (4. - (float)srate) * 100. -
            ((float)NMUESTRAS_MAS * (float)srate / USC_RangeMaxSamplingFrequency());
         if (Ch[ch]._TAdq > tmax) {srate++; srate_tadq++;}
         else enc = true;//{srate_tadq = srate; enc = true;}

         if (enc)
         {
//            if (Ch[ch]._FiltroEMI)
//            {
               n_samples = Ch[ch]._TAdq * USC_RangeMaxSamplingFrequency() / (float)HW_GetWTS_D(ch);
               if (n_samples < FIFO_SYS) {Ch[ch]._FiltroEMIHW = 1; Ch[ch]._FiltroEMISW = 0;}
               else {srate++; enc = false;}
//            }
//            else {Ch[ch]._FiltroEMIHW = 0; Ch[ch]._FiltroEMISW = 0;}
         }
         f = USC_RangeMaxSamplingFrequency() / srate;
      }
//            else if (Ch[ch]._FiltroEMI)
//            {
//                nmu = (Ch[ch]._TAdq / (float)((float)srate / 2. * CLOCK_SYS));
//                if (nmu < FIFO_SYS) {Ch[ch]._FiltroEMIHW = 1; Ch[ch]._FiltroEMISW = 0; enc = true;}
//                else {Ch[ch]._FiltroEMIHW = 0; Ch[ch]._FiltroEMISW = 1; srate++; enc = false;}
//            }
      else enc = true;
   }
   if (srate > 16) srate = 16;
//   if (!Ch[ch]._FiltroEMIHW) srate = srate_tadq;

//   n_samples = Ch[ch]._TAdq * USC_RangeMaxSamplingFrequency() / (float)srate;
//   if (n_samples < FIFO_SYS) {Ch[ch]._FiltroEMIHW = 1; Ch[ch]._FiltroEMISW = 0;}
//   else {Ch[ch]._FiltroEMIHW = 0; Ch[ch]._FiltroEMISW = 1;}

   frecm = USC_RangeMaxSamplingFrequency() / (float)srate;
//   if (!Ch[ch]._FiltroEMIHW && frecm < 20 && HW_GetWRCO_MODO(ch)!=USC_ADQMODE_VID) srate = 4;

//   if (Ch[ch]._FiltroEMI)
//   {
//      if ((result = HW_LoadWRCO_EMI(Ch[ch]._FiltroEMIHW)) < 0) return RLOG(result);
//   }
//   else
//   {
//      if ((result = HW_LoadWRCO_EMI(0)) < 0) return RLOG(result);
//   }
   gb_min_srate = srate;
   return srate;
}
/* ----------------------------------------------------------------------
   USC_GetPulseAmplitude
   =====================
Descripcion:
   Lee el valor programado de la tension del pulso de excitacion.

Devuelve (V): - Tension del pulso.
   ---------------------------------------------------------------------- */
float USC_CalPulseAmplitude (int data)
{
float result;

    switch(data)
    {
    case 0: result = 20; break;
    case 1: result = 30; break;
    case 2: result = 50; break;
    case 3: result = 75; break;
    case 4: result = 100; break;
    case 5: result = 125; break;
    case 6: result = 150; break;
    case 7: result = 200; break;
    case 8: result = 250; break;
    case 9: result = 300; break;
    case 10: result = 350; break;
    case 11: result = 400; break;
    default:
        result = ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
        break;
    }
    return result;
}

