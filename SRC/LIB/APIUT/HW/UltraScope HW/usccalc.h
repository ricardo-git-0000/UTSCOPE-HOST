//---------------------------------------------------------------------------

#ifndef usccalcH
#define usccalcH

#include "tad.h"
//---------------------------------------------------------------------------

extern int gb_min_srate;
extern int gb_min_reductor_factor;

//========================================================
/*                      Set_Gan_dB
												==========

Descripcion: Establece la ganancia estatica de forma astuta
en base de datos:
   a) De 0 a 20 dB usa atenuador + gan amplificador
   b) De 20 dB a 68 dB, atenuador=0 dB + amplificador
   c) De 68 a 80 dB, como b) + higan (12 dB)
   d) De 80 a 100 dB ademas escala filtro RF
      Atenuador = 0, -6, -12 y -20 dB. Se cambia a:
		 20, 14, 8  y 0 dB de "ganancia"

Parametros:
	 ch: numero de canal a programar (0..MAXCAN)

Devuelve:
	 0: Todo OK
	 1: Numero de canal incorrecto

NOTA:
	 En el futuro, convendra disponer de una tabla de calibrado
*/
//----------------------------------------------------
//int Set_Gan_dB (WORD ch, float dB);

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
void invspec (int N, float *B);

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
void fpbajo (int N, float fc, float *B);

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
void fpbanda (int N, float fb, float fa, float *BA);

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
void discretiza (int N, int b, float *B, short *Bd);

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
float espectro(int N, float *x, float *y);

//========================================================
/*                     funit
											=======

Descripcion: Calcula un filtro unidad

Parametros:
	 N = orden del filtro (numero coefs = N+1)
	 *B = puntero a vector de coeficientes

*/
//----------------------------------------------------
void funit (int N, float *B);

//========================================================
/*                         ProgFiltro
													 ==========

Descripcion: Programa en base de datos los parametros del filtro RF

Parametros:
	 ch: numero de canal
	 fb: frecuencia baja (es <=fs/N para paso-bajo), MHz
	 fa: frecuencia alta (es >= fs/2 para unidad si fb <= fs/N), MHz
	 fs: frecuencia de muestreo (puede venir de la base de datos), MHz

Devuelve:
	 0: todo OK
	 1: numero de canal erroneo

NOTA:
	 Esta funcion debe ser llamada cuando se cambia fs
*/
//----------------------------------------------------
//int ProgFiltro(int ch, float fb, float fa, float fs);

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
WORD CalculaFiltro (float fb, float fa, float fs, short *Bd);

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
WORD CalculaFilVideo (WORD frec_t, float fs, float *fact);


/* ----------------------------------------------------------------------
    USC_CalculaFactorCompresion
    ===========================
Descripcion:
    Calcula el factor de mopresión minimo permitido.

Devuelve:
    El factor de compresion minimo permitido para que no se desborde
    la memoria.
   ---------------------------------------------------------------------- */
int USC_CalculaFactorCompresion(int ch=-1);

int USC_CalculaFactorDiezmado (int ch=-1);

#endif
