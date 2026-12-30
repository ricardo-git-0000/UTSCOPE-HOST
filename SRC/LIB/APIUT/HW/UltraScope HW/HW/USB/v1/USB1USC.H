#ifndef usb1uscH
#define usb1uscH

/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */
#include "tad.h"

/* ______________________________________________________________________
   ------ T I P O   D E   F U N C I O N E S -----------------------------
   ====================================================================== */
#ifdef _usbusc_DLL
    #define _TYPE_usbusc __export
#else
    #define _TYPE_usbusc
#endif
       
/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */
extern "C"
{
int _TYPE_usbusc usb1_open (char *path=NULL);

int _TYPE_usbusc usb1_close (void);

int _TYPE_usbusc usb1_inport (WORD dir);

int _TYPE_usbusc usb1_inportbuf (WORD dir, WORD ndat, short *data);

int _TYPE_usbusc usb1_outport (WORD dir, WORD dato);

int _TYPE_usbusc usb1_outportbuf (WORD dir, WORD ndat, WORD *data);

int _TYPE_usbusc usb1_loadfirmware (char *file, int *progress);

int _TYPE_usbusc usb1_inieeprom (void);

int _TYPE_usbusc usb1_rdeeprom (WORD dir, BYTE *data);

int _TYPE_usbusc usb1_wreeprom (WORD dir, BYTE data);

int _TYPE_usbusc usb1_rdeeprombuf (WORD dir, WORD ndat, void *data, int *progress=NULL);

int _TYPE_usbusc usb1_wreeprombuf (WORD dir, WORD ndat, void *data);

int _TYPE_usbusc usb1_speed (void);

int _TYPE_usbusc usb1_version (char *ver);

int _TYPE_usbusc usb1_rdport (BYTE bit, BYTE *data);

int _TYPE_usbusc usb1_wrport (BYTE bit, BYTE data);

int _TYPE_usbusc usb1_ioport (BYTE bit, BYTE data);
}
#endif