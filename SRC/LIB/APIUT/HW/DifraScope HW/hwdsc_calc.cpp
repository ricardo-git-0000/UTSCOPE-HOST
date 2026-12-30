#include "utils.h"
#if defined(_MSC_VER)
   #define _USE_MATH_DEFINES
#endif
#include <math.h>
#include <stdlib.h>
#include <dos.h>
#include <float.h>

#include <algorithm>

#include "hwdsc_calc.h"
#include "hwdsc_error_code.h"
#include "tad.h"
#include "hwdsc_reg.h"
//#include "api_math.h"
#include "mathlib.h"
#include "log.h"

using namespace std;

int gb_fir_print_file = 1;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_TGCGainToRegisters(float gain_db, unsigned char *analog_gain, unsigned short *digital_gain)
{
unsigned short data_ushort;
float digital_gain_db, digital_gain_dec;

   if (gain_db < 0) gain_db = 0;
   if (gain_db <= 48)
   {
      data_ushort = DSC_dBToDA(gain_db);
      if (data_ushort > 0xFF)
      {
         ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
         if (analog_gain != NULL) *analog_gain = 0xFF;
      }
      else if (analog_gain != NULL) *analog_gain = data_ushort;
      digital_gain_db = 0;
   }
   else
   {
      digital_gain_db = gain_db - 48;
      if (analog_gain != NULL) *analog_gain = 0xFF;
   }

   if (digital_gain != NULL)
   {
      digital_gain_dec = (float)pow((int)10,(float)digital_gain_db/(float)20.);
      *digital_gain = Round16u(digital_gain_dec * 64);
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint16 DSC_dBToDA (float data) {return Round16u((data + (float)2.) * (float)255. / (float)50.);}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_DATodB (uint32 data)
{
float result;

   result = (float)data * (float)50. / (float)255. - (float)2.;
   if (result < 0) result = 0;
   return result;
}
// -----------------------------------------------------------------------------
/**
 Realiza la inversion espectral de N coeficientes pasados en *B.
 Efectos laterales: Modifica los coeficientes pasados por referencia.

 @param[in] N Numero de coeficientes.

 @param[in] B Array de coeficientes de entrada/salida.
*/
// -----------------------------------------------------------------------------
void DSC_invspec(int N, float *B)
{
    int i, m;

    m=(N+1)/2;
    for (i=0; i<=N; i++)
        B[i]=-B[i];
    B[m]=1+B[m];
}
// -----------------------------------------------------------------------------
/**
 Calcula el espectro del vector x, de N muestras, N=par
 El espectro se compone de N/2 puntos, desde frecuencia 0 a la de Nyquist
 Para un vector con un numero impar de muestras, añadir una a 0.
 Para obtener un espectro de 100 puntos, a¤adir los ceros necesarios al
 vector de entrada x hasta completar N=200.

 @param[in] N Numero de muestras del vector de entrada.

 @param[in] x Puntero a vector de muestras de entrada.

 @param[in] y Puntero a vector de espectro de salida.

 @return Devuelve el valor maximo del espectro (util para normalizar).
*/
// -----------------------------------------------------------------------------
float DSC_espectro(int N, float *x, float *y)
{
    int i, k;
    float Re, Im;
    float maxspec=0.0;
    float aux;

    for (k=0; k< N/2-1; k++)
    {
        Re=0.0;
        Im=0.0;
        aux = 2 * (float)M_PI * (float)k;
        for (i=0; i<= N; i++)
        {
	    Re= Re + x[i] * (float)cos(aux*i/(N+1.0));
	    Im= Im + x[i] * (float)sin(aux*i/(N+1.0));
        }//fin bucle i
        y[k]= sqrt(Re*Re + Im*Im);
        if (y[k] > maxspec)
	    maxspec=y[k];
    }
    return maxspec;
}
// -----------------------------------------------------------------------------
/**
 Discretiza los coeficientes a b bits, con maxima ganancia esto es, el
 coeficiente mayor se iguala a 2.^(b-1)-1.

 @param[in] N  Orden del filtro (numero coeficientes = N+1).

 @param[in] B  Puntero a vector de coeficientes de entrada.

 @param[in] Bd Puntero a vector de coeficientes discretizados (salida).
*/
// -----------------------------------------------------------------------------
void DSC_discretiza(int N, int b, float *B, short *Bd)
{
    float aux, mxB;
    int i;
    int mxK;

    mxK=(1 << (b-1))-1;
    mxB=-1E10;    //un valor exageradamente bajo...

    for (i=0; i<=N; i++)
    {
        if (fabs(B[i]) > mxB)
            mxB = fabs(B[i]);
    }
	for (i=0; mxB>0 && i<N; i++)
    {
        // Normalizar a 1 (todos los coeficientes son < 1)
        aux = B[i]; // / mxB;  // SOLUCION PARA SEÑALES SATURADAS DE 1 MHZ
        // Convierte a 10 bits
        Bd[i]= Round16(mxK * aux);
    }
}
// -----------------------------------------------------------------------------
/**
 Calcula filtro paso-bajo de orden N, frecuencia corte fc (relativa a Nyquist=fs/2).

 @param[in] N  Orden del filtro.
               Nota: numero de coeficientes = N+1.

 @param[in] fc Frecuencia de corte relativa a la de Nyquist fs/2.

 @param[in] B  Puntero a vector de coeficientes resultantes.
*/
// -----------------------------------------------------------------------------
void DSC_fpbajo (int N, float fc, float *B)
{
float pi = (float)M_PI;//3.141592;
vector<float> win;//[255];
int k;
float sB;

    win.resize(N*2);
    for (k=0; k<win.size(); k++)
        win[k]=0;
    sB=0;

    for (k=0; k<=N; k++)          // Calcular ventana de Hamming
        win[k] = (float)0.54 - (float)0.46 * (float)cos(2*pi*k/N);

    for (k=0; k < N/2; k++)
    {
        B[k]=win[k]*sin(pi*fc*(k-N/2))/(k-N/2);
        sB=sB+B[k];
    }//end for

    B[N/2]= win[N/2]*pi*fc;
    sB=sB+B[N/2];

    for (k=N/2+1; k <= N; k++)
    {
        if ((k-N/2) != 0)
            B[k]=win[k]*sin(pi*fc*(k-N/2))/(k-N/2);
        sB=sB+B[k];
    }//end for

    // Normalización para ganancia unidad a frecuencia cero:
    for (k=0; k<=N && sB != 0; k++)
        B[k]= B[k]/sB;
}
// -----------------------------------------------------------------------------
/**
 Calcula filtro paso-banda de orden N.

 @param[in] N  Orden del filtro.
               Nota: numero coeficientes = N+1.

 @param[in] fb Frecuencia baja relativa a la de Nyquist = fmuestreo/2.

 @param[in] fa Frecuencia alta relativa a la de Nyquist = fmuestreo/2

 @param[in] BA Puntero a vector de coeficientes.
*/
// -----------------------------------------------------------------------------
void DSC_fpbanda (int N, float fb, float fa, float *BA)
{
vector<float> BB;//[255];
int k;

    BB.resize(N*2);
    DSC_fpbajo(N, fb, &BB[0]);            // Paso-bajo en fb
    DSC_fpbajo(N, fa, BA);            // Paso-bajo en fa
    DSC_invspec(N, BA);               // Paso-alto en fa
    for (k=0; k<=N; k++)
        BA[k] = BB[k] + BA[k];    // Notch entre fb y fa
    DSC_invspec(N, BA);               // Paso-banda entre fb y fa
}
// -----------------------------------------------------------------------------
/**
 Obtiene los coeficientes discretizados para un filtro FIR de orden NFIL
 (global), con NBITCOE bits cada uno (global).

 Notas: si fb <= fs/NFIL crea un paso-bajo con frecuencia de corte fa
        si, ademas, fa >= fs/2, crea un paso-todo (filtro unidad)

 @param[in] fb Frecuencia baja (kHz).

 @param[in] fa Frecuencia alta (kHz).

 @param[in] fs Frecuencia de muestreo (KHz).

 @return El valor te¢rico del escalado ¢ptimo para ecualizar la amplitud
	      de la respuesta a la del filtro unidad.
*/
// -----------------------------------------------------------------------------
//#define MAX_COEF 65
// OJO: NFIL debe ser menor que MAX_COEF
uint16 DSC_CalculaFiltro ( float fb,
                           float fa,
                           float fs,
                           int NFIL,
                           int NBITCOE,
                           short *Bd,
                           float *factor,
                           vector<float> &fft)
{
//float  kk, spec[2*MAX_COEF];               // espectro del filtro
unsigned short k = 0;
float max;
vector<float> B;//[MAX_COEF+1];

   B.resize(NFIL + 1);

   if (gb_dsc_bandwidth_system != 1 && fb < gb_dsc_rf_filter_limit_low)
      fb = (float)gb_dsc_rf_filter_limit_low;

    if (fs > DSC_FCLK * 1000) fs = DSC_FCLK * 1000;
    float fa_max = fs/(float)2. - fs/NFIL;

    fa /= 1000.;
    fb /= 1000.;
    fs /= 1000.;
    if (fs > 0)
    {
        if (fa > fa_max)
            fa = fs / (float)2.;

/*        if (fb<=fs/NFIL)
            fpbajo(NFIL, 2.*fa/fs, B);
        else*/
            DSC_fpbanda(NFIL, (float)2.*fb/fs, (float)2.*fa/fs, &B[0]);
            if (gb_fir_print_file)
            {
               FILE* fd = fopen("fir.txt", "w+");
               for (int j = 0; j < NFIL; j++)
                  fprintf(fd, "%f ", B[j]);
               fclose(fd);
            }

/*            FILE *fd = fopen("f.txt", "w+");
			for(int j=0; j<NFIL; j++)
                fprintf(fd,"%f ",B[j]);
            fclose(fd);*/

        DSC_discretiza(NFIL, NBITCOE, &B[0], Bd);
//		for (k=0; k<NFIL+1;k++)
		for (k=0; k<NFIL;k++)
            B[k] = (float)Bd[k];
		for (; k<B.size(); k++) B[k] = 0;

      // Maximo de espectro
//      max = DSC_espectro(NFIL, B, spec);

      // (api_math) Maximo de espectro
      fft.resize(NFIL/2+1);
#if defined(_API_MATH)
int result;

   if ((result = A_fft(&B[0], NFIL, &fft[0], NFIL/2+1, &max, NULL)) < 0)
         RLOG(result);
#else
vector<float> spec;//[2*MAX_COEF];               // espectro del filtro

      spec.resize(2 * NFIL);
      max = DSC_espectro(NFIL, &B[0], &spec[0]);
#endif
      if (factor != NULL)
      {
         if (max != 0) *factor = (float)1. / max;
         else *factor = (float)1.;
      }

//      kk = 1/max;
/*		k = Round32(1023. / (2.0 * max) * 32767.);
		if (k>32767)
			k = 32767;
*/
//   k = Round32(1023. / (2.0 * max) * 16384.);
//		if (k>16384)
//			k = 16384;

/*        aux = (1 << NBITCOE)-1;                   //maximo valor con NBITCOE
		max = 2.0*max/(aux+1);                    //maximo normalizado
		k = (WORD)Round16u(aux/max);               //escala calculada
		if (k > aux)
			k = aux;*/
	}
//    return k*32;

	if (gb_fir_print_file)
   {
   	FILE *fd = fopen("fir_dsc.txt", "w+");
    	for(int j=0; j<NFIL; j++)
      	fprintf(fd,"%d ",(short int)Bd[j]);
    	fclose(fd);
   }

//	k = 32767; // SOLUCION PARA SEÑALES SATURADAS DE 1 MHZ
	k = 16384;//0x4000
	return k;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int FIR_SaveData(char* file, float* fir_coeff, int n_fir_coeff, float fir_factor, float* fir_coeff_fft, int n_fir_coeff_fft, float* signal, short int* filtered_signal, int n_samples, float sampling_frequency, float sw_fir_low_frequency, float sw_fir_high_frequency)
{
   //FILE* f = NULL;
   //unsigned short data_ushort;
   //int result;

   //try
   //{
   //   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // Mascara Big-Little Endian
   //   data_ushort = 0x1234;
   //   fwrite((unsigned short*)&data_ushort, sizeof(unsigned short), 1, f);

   //   // Sampling Frequency
   //   if ((result = WriteField(f, sw_fir_high_frequency)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // Low Frequency
   //   if ((result = WriteField(f, sw_fir_low_frequency)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // High Frequency
   //   if ((result = WriteField(f, sampling_frequency)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // N Samples
   //   if ((result = WriteField(f, n_samples)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // FIR Factor
   //   if ((result = WriteField(f, fir_factor)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // N FIR Coefficients
   //   if ((result = WriteField(f, n_fir_coeff)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // FIR Coefficients
   //   if ((result = WriteField(f, fir_coeff, n_fir_coeff)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // Original Signal
   //   if ((result = WriteField(f, signal, (unsigned long)n_samples)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // Filtered Signal
   //   if ((result = WriteField(f, filtered_signal, (unsigned long)n_samples)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // N FIR Coefficients FFT
   //   if ((result = WriteField(f, n_fir_coeff_fft)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);

   //   // FIR Coefficients FFT
   //   if ((result = WriteField(f, fir_coeff_fft, (unsigned long)n_fir_coeff_fft)) < 0)
   //      return ELOG(charEAPP_FILE, EAPP_FILE);
   //}
   //__finally
   //{
   //   if (f != NULL) fclose(f);
   //}
   return EHW_NONE;
}



