#include "tofd_prc.h"
#include "log.h"
#include "tofd_err.h"
#include "utils.h"

#include <math.h>

/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetSpatialResolution (	int sample,
										float velocity,
										float sampling_frequency,
                        		float delay,
										float pcs,
                              float frequency)
{
float t = (float)sample / sampling_frequency + delay;
float dt = 0.5 * velocity * t;
float T = 1.5 / frequency;
float dT = 0.5 * velocity * (t + T);
float pt, pT;

	pcs *= 0.5;
	if (fabs(dt-pcs) < 1e-3) dt = pcs;
	else if (dt < pcs) return ELOG(charETOFD_PCS,ETOFD_PCS);

	if (fabs(dT-pcs) < 1e-3) dT = pcs;
	else if (dT < pcs) return ELOG(charETOFD_PCS,ETOFD_PCS);

	pT = sqrt(pow(dT,2) - pow(pcs,2));
   pt = sqrt(pow(dt,2) - pow(pcs,2));
   return sqrt(pow(dT,2) - pow(pcs,2)) - sqrt(pow(dt,2) - pow(pcs,2));
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetDepthSample (	int sample,
								float velocity,
								float sampling_frequency,
                        float delay,
								float pcs)
{
float dt = 0.5 * ((float)sample / sampling_frequency + delay) * velocity;

	pcs *= 0.5;
	if (fabs(dt-pcs) < 1e-3) dt = pcs;
	else if (dt < pcs) return ELOG(charETOFD_PCS,ETOFD_PCS);

//   return 0.5 * sqrt(pow(dt,2) - pow(pcs,2));
   return sqrt(pow(dt,2) - pow(pcs,2));
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetLWDeadZone (  	float velocity,
               			float frequency,
               			float pcs)
{
float T = 1.5 / frequency;

//	if (dt < 0.5*pcs) return ELOG(charETOFD_PCS,ETOFD_PCS);

//   return (float)(0.5 * sqrt(pow((velocity * (pcs/velocity + t_lw)),2) - pow(pcs,2)));
   return (float)(sqrt(pow((0.5 * velocity * (pcs/velocity + T)),2) - pow(pcs*0.5,2)));
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetBWLimit (  	float velocity,
							float frequency,
                     float pcs,
                     float thickness)
{
float t_lw = 1.5 / (2 * frequency);
float t_bw = sqrt(pow(pcs*0.5,2) + pow(thickness,2)) / velocity;

   return (float)(sqrt(pow((velocity * (t_bw + t_lw)),2) - pow(pcs*0.5,2)) - thickness);
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetBWPath (    float pcs,
                     float thickness)
{
   return (float)(2. * sqrt(pow(thickness,2) + pow(pcs*0.5,2)));
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float GetPCSDelayNull (	float velocity,
								float sampling_frequency,
               			int lateral_wave)
{
   // PCS para un tiempo de delay nulo
   return (float)((float)lateral_wave * velocity / sampling_frequency);
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
float Delay(  	float velocity,
               float sampling_frequency,
               float pcs,
               float acq_delay,
               int lateral_wave)
{
   // Tiempo de delay desde el disparo
   return (float)((float)lateral_wave / sampling_frequency + acq_delay - pcs / velocity);
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
int GetHyperbolicCursor (	int n_point,
									int sample,
                           int ascan,
									float velocity,
            					float sampling_frequency,
                           float delay,
                           float scan_step,
            					float *y,
                           float *z)
{
int a, i;
float t, d_tof, tof;

   // Tiempo de vuelo del cursor
   tof = sample / sampling_frequency + delay;

   // Distancia del Tiempo de vuelo del cursor
   d_tof = tof * velocity / 2;

   for (a=-n_point/2,i=0; i<n_point; i++, a++)
   {
      t = 2 * sqrt(pow(a * scan_step,2) + pow(d_tof,2)) / velocity;
      t -= delay;
      z[i] = t * sampling_frequency;
      y[i] = a + ascan;
   }
   return ETOFD_NONE;
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
int GetLateralWaveStraightening (	short *od,
												short *lws,
	                                 int n_ascan,
   	                              int n_samples,
      	                           int type_lws,
         	                        int start_sample,
            	                     int end_sample,
               	                  int threshold)
{
int i, j, s, a_ind, s_ind_od, s_ind_lws, *ind_zero, status, signal_sign;
int first_peak, sample_peak_max, sample_peak_min, eval_peak_max;
int lw_start_sample, n_zeros, lw_start_sample_n_ascan, zero_sample, peak_max_sample, peak_min_sample;
short peak_min, peak_max, v_ant, eval_peak_min;
bool fin;
int threshold_min = threshold * -1;
int threshold_max = threshold;

   if (od == NULL) return 0;

	if ((ind_zero = (int*)malloc(n_ascan * sizeof(int))) == NULL)
   	return ELOG(charETOFD_MEM,ETOFD_MEM);

   if (start_sample > end_sample)
   {
      i = start_sample;
      start_sample = end_sample;
      end_sample = i;
   }
   if (end_sample - start_sample <= 0) return ELOG(charETOFD_NoDataToCalc, ETOFD_NoDataToCalc);

   if (type_lws < 0 || type_lws > 3) type_lws = LWS_FIRST_MAX;

	// Recorre la imagen
   for (i=0; i<n_ascan; i++)
   {
      a_ind = i * n_samples; // Indice del ascan
      ind_zero[i] = 0;

		switch (type_lws)
      {
// METODO DEL PRIMER CRUZE POR CERO A PARTIR DEL PRIMER MAXIMO / MINIMO QUE SUPERA
// LA MEDIA
      case LWS_FIRST_MIN_AVR:
      case LWS_FIRST_MAX_AVR:

         // Média de los valores máximos
         peak_max = 0;
         for (j=start_sample; j<end_sample; j++)
         {
            s_ind_od = a_ind + j; // Indice de la muestra
            if (od[s_ind_od] > 0)
                peak_max += od[s_ind_od];
         }
         peak_max /= n_samples;

         // Média de los valores mínimos
         peak_min = 0;
         for (j=start_sample; j<end_sample; j++)
         {
            s_ind_od = a_ind + j; // Indice de la muestra
            if (od[s_ind_od] < 0)
                peak_min += od[s_ind_od];
         }
         peak_min /= n_samples;

      	v_ant = 0;

      	status = ST_FIND_PEAK;
      	signal_sign = 0;
			first_peak = 1;
         zero_sample = 0;

        	// Recorre la ventana de busqueda de la onda lateral
        	for (fin=false, j=start_sample; !fin && j<end_sample; j++)
         {
         	s_ind_od = a_ind + j; // Indice de la muestra

            switch(status)
            {
         	// Comprueba si la señal comienza ascendiendo o descendiendo
            case ST_FIND_PEAK:
            	if (type_lws == LWS_FIRST_MIN_AVR)
               {
            		if (od[s_ind_od] < threshold_min && od[s_ind_od] < peak_min) status = ST_NEG;
               }
               else
               {
	            	if (od[s_ind_od] > threshold_max && od[s_ind_od] > peak_max) status = ST_POS;
               }
               if (status == ST_FIND_PEAK)
               {
               	if (od[s_ind_od] == 0) zero_sample = j;//ind_zero[i] = j;
                  else if ((od[s_ind_od] > 0) && (signal_sign == 0))
                  {
                  	zero_sample = j;//ind_zero[i] = j;
                     signal_sign = 1;
                  }
                  else if ((od[s_ind_od] < 0) && (signal_sign == 1))
                  {
                  	zero_sample = j;//ind_zero[i] = j;
                     signal_sign = 0;
                  }
               }
               break;

            // Busca un máximo
            case ST_POS:
            	if (first_peak == 0)
               {
               	if (od[s_ind_od] > threshold_max && od[s_ind_od] > peak_max)
                  {
                  	first_peak = 1;
                     ind_zero[i] = zero_sample;
                     fin = true;
                  }
               }
               else if (od[s_ind_od] > threshold_max && od[s_ind_od] > peak_max)
               {
               	peak_max = od[s_ind_od];
                  sample_peak_max = j;
                  v_ant = peak_max;
               }
               else
               {
               	if (first_peak == 0)
                  {
                  	first_peak = 1;
                     status = ST_FIND_PEAK;
                  }
                  else status = ST_POS_ZERO;
               }
               break;

            // Busca el paso por cero con flanco descendente (después de un máximo)
            case ST_POS_ZERO:
            	if (od[s_ind_od] <= 0)
               {
               	zero_sample = j;//ind_zero[i] = j;
                  first_peak = 0;
                  peak_min = eval_peak_min;
                  status = ST_NEG;
               }
               else if (od[s_ind_od] < v_ant) v_ant = od[s_ind_od];
               else
               {
               	peak_min = eval_peak_min;
                  status = ST_NEG;
               }
               break;

            // Busca un mínimo
            case ST_NEG:
            	if (first_peak == 0)
               {
               	if (od[s_ind_od] < threshold_min && od[s_ind_od] < peak_min)
                  {
                  	first_peak = 1;
                     ind_zero[i] = zero_sample;
                     fin = true;
                  }
               }
               else if (od[s_ind_od] < threshold_min && od[s_ind_od] < peak_min)
               {
               	peak_min = od[s_ind_od];
                  sample_peak_min = j;
                  v_ant = peak_min;
               }
               else
               {
               	if (first_peak == 0)
                  {
                  	first_peak = 1;
                     status = ST_FIND_PEAK;
                  }
                  else status = ST_NEG_ZERO;
               }
               break;

            // Busca el paso por cero con flanco ascendente (después de un mínimo)
            case ST_NEG_ZERO:
            	if (od[s_ind_od] >= 0)
               {
               	zero_sample = j;//ind_zero[i] = j;
                  first_peak = 0;
                  peak_max = eval_peak_max;
                  status = ST_POS;
               }
               else if (od[s_ind_od] > v_ant) v_ant = od[s_ind_od];
               else
               {
               	peak_min = eval_peak_min;
                  status = ST_NEG;
               }
               break;
            }
         }
         break;

// METODO DEL CRUZE POR CERO A PARTIR DEL MAXIMO
    	case LWS_FIRST_MAX:

        	// Recorre la ventana de busqueda de la onda lateral, buscando el máximo
         peak_max_sample = peak_max = 0;
        	for (j=start_sample; j<end_sample; j++)
         {
         	s_ind_od = a_ind + j;
         	if (od[s_ind_od] > threshold_max && od[s_ind_od] > peak_max)
            {
            	peak_max_sample = j;
               peak_max = od[s_ind_od];
            }
         }
         // Busca el paso por cero anterior al máximo
        	for (fin=false,j=peak_max_sample; !fin && j>start_sample; j--)
         {
         	s_ind_od = a_ind + j;
         	if (od[s_ind_od] <= 0)
            {
                ind_zero[i] = j;
                fin = true;
            }
         }
         break;

// METODO DEL CRUZE POR CERO A PARTIR DEL MINIMO
		case LWS_FIRST_MIN:

   		// Recorre la ventana de busqueda de la onda lateral buscando el mínimo
   		peak_min_sample = peak_min = 0;
   		for (j=start_sample; j<end_sample; j++)
         {
         	s_ind_od = a_ind + j;
         	if (od[s_ind_od] < threshold_min && od[s_ind_od] < peak_min)
            {
            	peak_min_sample = j;
               peak_min = od[s_ind_od];
            }
         }
         // Busca el paso por cero anterior al mínimo
        	for (fin=false,j=peak_min_sample; !fin && j>start_sample; j--)
         {
        		s_ind_od = a_ind + j;
            if (od[s_ind_od] >= 0)
            {
            	ind_zero[i] = j;
            	fin = true;
            }
         }
         break;
      }
	}

	for (lw_start_sample_n_ascan=lw_start_sample=j=0; j<n_ascan; j++)
   {
      if (ind_zero[j] < end_sample-1 && ind_zero[j] > 0)
      {
         lw_start_sample += ind_zero[j];
         lw_start_sample_n_ascan++;
      }
      else ind_zero[j] = -1;
   }
   if (lw_start_sample_n_ascan > 0)
      lw_start_sample = Round32(lw_start_sample / lw_start_sample_n_ascan);

	for (i=0; i<n_ascan; i++)
   {
   	a_ind = i * n_samples;	// Indice del ascan
      if (ind_zero[i] > 0) n_zeros = ind_zero[i] - lw_start_sample;
      else n_zeros = 0;
      if (n_zeros == 0)
      {
			for (j=0; j<n_samples; j++)
         {
         	s_ind_od = a_ind + j;
      		lws[s_ind_od] = od[s_ind_od];
         }
      }
      else if (n_zeros < 0) // Introduce ceros al principio
      {
      	n_zeros = n_zeros * (-1);
         // Introduce ceros iniciales
			for (j=0; j<n_zeros; j++)
         {
         	s_ind_od = a_ind + j;
      		lws[s_ind_od] = 0;
         }
         // Copia los datos originales
			for (s=0; j<n_samples; j++, s++)
         {
            s_ind_lws = a_ind + j;
            s_ind_od = a_ind + s;
      		lws[s_ind_lws] = od[s_ind_od];
         }
      }
      else // Introduce ceros al final
      {
      	// Copia los datos originales
			for (j=0,s=n_zeros; s<n_samples; s++, j++)
         {
         	s_ind_lws = a_ind + j;
            s_ind_od = a_ind + s;
      		lws[s_ind_lws] = od[s_ind_od];
         }
         // Introduce ceros finales
			for (; j<n_samples; j++)
         {
         	s_ind_lws = a_ind + j;
      		lws[s_ind_lws] = 0;
         }
      }
   }
   free(ind_zero);
   return lw_start_sample;
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
int GetLinearization (	short *od,
								short *img_red,
                        vector<float> &distance,
                        int n_ascan,
                        int n_samples,
                        int start_sample,
                        float sampling_frequency,
                        float velocity,
                        float pcs,
                        float delay)
{
float aux1, aux2, d_max, t_lateral = pcs / velocity;
int i, r, j, a_ind, ar_ind, r_ind, s_ind;
int n_samples_red = n_samples - start_sample;
short *matrix_red;
int *y;
float *d;

	if (distance.size() != n_samples_red)
   	return ELOG(charETOFD_RANGE,ETOFD_RANGE);

   // Genera una imagen reducida que comienza con la onda lateral
   for (i=0; i<n_ascan; i++)
   {
   	a_ind = i *  n_samples;
      ar_ind = i *  n_samples_red;
   	for (r=0,j=start_sample; j<n_samples; r++,j++)
      {
      	s_ind = a_ind + j;
         r_ind = ar_ind + r;
   		img_red[r_ind] = od[s_ind];
      }
   }

   // Genera las coordenadas Z (mm) de la imágen
   for (i=0; i<n_samples_red; i++)
   	if ((distance[i] = GetDepthSample(	i + start_sample,
														velocity,
														sampling_frequency,
                        						delay,
                                          pcs)) < 0) return RLOG(distance[i]);
//      distance[i] = 1./2. * sqrt(pow(velocity,2) * pow((t_lateral + (float)i / sampling_frequency),2) - pow(pcs,2) + 1e-3);

   return ETOFD_NONE;
}
/*------------------------------------------------------------------------------
  ----------------------------------------------------------------------------*/
int GetSAFT (	short *od,
               short *saft,
               int n_ascan,
               int n_samples,
               int n_signals,
               float velocity,
               float sampling_frequency,
               float delay,
					float scan_step,
               int range_max_signal,
               int range_min_signal,
               float threshold)
{
int i, j, s, s_od, ns, od_ind, saft_ind;
float v_threshold;
short max_amp;
double sum;

//threshold = 1;
//   n_signals = 1;

   // Tiempo de delay desde el disparo
//   delay = pcs / velocity - lateral_wave / sampling_frequency;

   for (i=0; i<n_ascan; i++)
   {
   	saft_ind = i * n_samples; 	// Indice al ASCAN de la imagen SAFT
      // Recorre las muestras de la señal A-Scan original.
      for (s=0; s<n_samples; s++, saft_ind++)
      {
         saft[saft_ind] = 0;

         // Recorre la ventana de señales de la imagen original
         for (j=0, ns=0; j<n_signals/2; j++)
         {
            // Indice a la muestra
            s_od = (sqrt(pow((s/sampling_frequency+delay)*velocity,2) + pow(j*scan_step,2)) / velocity - delay) * sampling_frequency;
            if (s_od < n_samples)
            {
               if (j == 0) // Si es la primera señal (A-Scan)
               {
                  od_ind = i * n_samples + s_od;
                  max_amp = od[od_ind]; // La máxima amplitud de la señal para cada muestra es la correspondiente a la primera señal de la ventana (señal que se está procesando)
                  v_threshold = fabs(max_amp * threshold);
//                  saft[saft_ind] = max_amp;
                  sum = max_amp;
                  ns++;
               }
               else
               {
                  if (i - j >= 0)
                  {
                     od_ind = (i - j) * n_samples + s_od;
//                     saft[saft_ind] += od[od_ind];
                     sum += od[od_ind];
                     if (abs(od[od_ind]) > v_threshold) ns++;
                  }
                  if (i + j < n_ascan)
                  {
                     od_ind = (i + j) * n_samples + s_od;
//                     saft[saft_ind] += od[od_ind];
                     sum += od[od_ind];
                     if (abs(od[od_ind]) > v_threshold) ns++;
                  }
               }
            }
         }
//         if (ns > 0) saft[saft_ind] /= ns;
         if (ns > 0) sum /= ns;
         if (sum > range_max_signal) saft[saft_ind] = range_max_signal;
         else if (sum < range_min_signal) saft[saft_ind] = range_min_signal;
         else saft[saft_ind] = sum;
      }
   }
   return ETOFD_NONE;
}

