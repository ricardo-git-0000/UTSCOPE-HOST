#ifndef hwdsc_calcH
#define hwdsc_calcH

#include "tad.h"

int DSC_TGCGainToRegisters(float gain_db, unsigned char *analog_gain, unsigned short *digital_gain);
uint16 DSC_dBToDA (float data);
float DSC_DATodB (uint32 data);
uint16 DSC_CalculaFiltro ( float fb,
                           float fa,
                           float fs,
                           int NFIL,
                           int NBITCOE,
                           short *Bd,
                           float *factor,
                           vector<float> &fft);

#endif
