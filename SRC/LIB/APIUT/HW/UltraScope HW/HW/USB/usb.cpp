#include "usbdef.h"
#include "usbusc.h"
#include "errusb.h"
#include "log.h"

#if defined(_USB_v1)
    #include "v1\usb1usc.h"
#elif defined(_USB_v2)
     #include "v2\usb20.h"
#elif defined(_USB_v3)
     #include "v3\usb30.h"
#endif

#include <stdio.h>

//==============================================================================

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_open (char *path)
{
#if defined(_USB_v1)
    return RLOG(usb1_open(path));
#elif defined(_USB_v2)
//    int result = OpenUSB();
    return RLOG(usb2_loadFX2("cypress.bix"));
//diego    return LoadFirmware_FX2("cypress.bix",NULL);
#elif defined(_USB_v3)
    return RLOG(usb3_loadFX2("cypress.bix"));
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_close (void)
{
#if defined(_USB_v1)
    return usb1_close();
#elif defined(_USB_v2)
    return usb2_close();
#elif defined(_USB_v3)
    return usb3_close();
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
/*void delay(int n)
{
#ifdef _USB_v1
    usb1_delay(n);
#elif _USB_v2
    usb2_delay(n);
#endif
}
*/
int usb_inportbuf (WORD dir, WORD ndat, short *datos)
{
#if defined(_USB_v1)
    return RLOG(usb1_inportbuf(dir,ndat,datos));
#elif defined(_USB_v2)
    return RLOG(usb2_inportbuf(dir, ndat*2, (BYTE *)datos));
#elif defined(_USB_v3)
    return RLOG(usb3_inportbuf(dir, ndat*2, (BYTE *)datos));
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

//==============================================================================


int usb_inport (WORD dir)
{
#if defined(_USB_v1)
    return RLOG(usb1_inport(dir));
#elif defined(_USB_v2)
short dato;
//WORD buf[2048];
int result = usb2_inport(dir,(short*)&dato);
/*result = InportBloque(dir,2048, (BYTE *)&buf);
dato = 0;
result = InportBloque(dir,2, (BYTE *)&dato);
dato = 0;
result = InPort(dir,&dato);
dato = 0;
result = InPort(dir,&dato);*/
    return (int)dato;
#elif defined(_USB_v3)
short dato;
int result = usb3_inport(dir,(short*)&dato);
    return (int)dato;
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

//==============================================================================
int usb_outport (WORD dir, WORD dato)
{
#if defined(_USB_v1)
    return RLOG(usb1_outport(dir,dato));
#elif defined(_USB_v2)
    return RLOG(usb2_outport(dir, dato));
#elif defined(_USB_v3)
    return RLOG(usb3_outport(dir, dato));
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

//==============================================================================
int usb_outportbuf (WORD dir, WORD ndat, WORD *data)
{
#if defined(_USB_v1)
    return RLOG(usb1_outportbuf(dir,ndat,data));
#elif defined(_USB_v2)
    return RLOG(usb2_outportbuf(dir, (BYTE *)data, ndat*2));
#elif defined(_USB_v3)
    return RLOG(usb3_outportbuf(dir, (BYTE *)data, ndat*2));
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}


//========================================================
//----------------------------------------------------


int usb_loadfirmware(char *file, int *progress)
{
#if defined(_USB_v1)
    return RLOG(usb1_loadfirmware(file,progress));
#elif defined(_USB_v2)
int result;

    result = usb2_loadfirmware(file,progress);
    result = usb_inport(12);
    if ((short)result != (short)0xC51C)
        return ELOG("Error verificacion FPGA Ultrascope, error al verificar la palabra de seguridad del Ultrascope.",EUSB_USCWORD1);
	return EUSB_NONE;
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}


int usb_wrport (BYTE bit, BYTE data)
{
#if defined(_USB_v1)
    return RLOG(usb1_wrport(bit,data));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

int usb_rdport (BYTE bit, BYTE *data)
{
#if defined(_USB_v1)
    return RLOG(usb1_rdport(bit,data));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}
/*
1 --> salida
0 --> entrada
*/
int usb_ioport (BYTE bit, BYTE data)
{
#if defined(_USB_v1)
    return RLOG(usb1_ioport(bit,data));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}



/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_speed (void)
{
#if defined(_USB_v1)
    return RLOG(usb1_speed());
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_version (char *ver)
{
#if defined(_USB_v1)
    return RLOG(usb1_version(ver));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_inieeprom(void)
{
#if defined(_USB_v1)
    return RLOG(usb1_inieeprom());
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_rdeeprom(WORD dir, BYTE *data)
{
#if defined(_USB_v1)
    return RLOG(usb1_rdeeprom(dir,data));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_wreeprom(WORD dir, BYTE data)
{
#if defined(_USB_v1)
    return RLOG(usb1_wreeprom(dir,data));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_rdeeprombuf(WORD dir, WORD ndat, void *data, int *progress)
{
#if defined(_USB_v1)
    return RLOG(usb1_rdeeprombuf(dir,ndat,data,progress));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_wreeprombuf(WORD dir, WORD ndat, void *data)
{
#if defined(_USB_v1)
    return RLOG(usb1_wreeprombuf(dir,ndat,data));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#elif defined(_USB_v3)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}











