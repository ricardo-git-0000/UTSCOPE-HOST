//---------------------------------------------------------------------------

#ifndef uscbufferH
#define uscbufferH
//---------------------------------------------------------------------------
#include "tad.h"
#include "uscreg.h"

#define SIZE_BUFFER	    20*1024*1024

typedef struct TBuffer {
/*class TBuffer
{
private:*/
    unsigned long numdatos;
    unsigned long wr;
    unsigned long rd;
    short *buffer;//[SIZE_BUFFER];
#ifdef _CRITICAL_SECTION
    TCriticalSection *plock;
#endif

//public:
//    TBuffer();
//    ~TBuffer();
//    unsigned int BUFLoad (void);
    int Add (short *trama, unsigned int ndat);
	void Clear (void);
    int Read (short *ascan, unsigned long *ndat_ascan, unsigned long *data);
    unsigned long ReadNumMuestras (void);
    unsigned int ReadNumDatos (void);
//    unsigned int BUFGetNumDatosTrama (void);
} TBuffer;

void BUFCreate (void);
void BUFDelete (void);

extern short *BUFFERDATA;
extern TBuffer BUFFER[USC_NUM_CHANNEL];

#endif
