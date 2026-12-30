//---------------------------------------------------------------------------

#ifndef uscdatH
#define uscdatH

#include "tad.h"


//---------------------------------------------------------------------------


extern "C"
{
int RoundSup_F(float x);
WORD USC_GateNMPeak (float data, int ch=-1);
long TAdqToNTic(float data);
long NMuestrasToNTic(int data, int ch=-1);
WORD dBToUSC(float data);
float USCTodB(WORD data, int ch=-1);

}
#endif
