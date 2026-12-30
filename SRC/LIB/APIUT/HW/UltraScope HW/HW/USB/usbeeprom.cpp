#include "usbdef.h"
#include "usbusc.h"
#include "errusb.h"
#include "log.h"

#if defined(_USB_v1)
    #include "v1\usb1usc.h"
#elif defined(_USB_v2)
    #include "v2\usb20.h"
#endif

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_inieeprom(void)
{
#if defined(_USB_v1)
    return RLOG(usb1_inieeprom());
#elif defined(_USB_v2)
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
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_rdeeprombuf(WORD dir, WORD ndat, void *data)
{
#if defined(_USB_v1)
    return RLOG(usb1_rdeeprombuf(dir,ndat,data));
#elif defined(_USB_v2)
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
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

