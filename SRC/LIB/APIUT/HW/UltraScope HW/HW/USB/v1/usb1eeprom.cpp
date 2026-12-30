#include "usb1eeprom.h"
#include "usb1.h"
#include "usb1usc.h"
#include "errusb1.h"
#include "log.h"
#include "usb2dll.h"

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb1_inieeprom(void)
{
BYTE data;
int test = 0;

    if (UsbEEpSetAddr(ID_USB,0x50))
    {
        if (UsbEEpWriteByte(ID_USB,_EEP_DIR_TEST,0xAA)
            && UsbEEpReadByte(ID_USB,_EEP_DIR_TEST,&data)) test = 1;
    }
    if (!test)
    {
        if (UsbEEpSetAddr(ID_USB,0x51))
        {
            if (UsbEEpWriteByte(ID_USB,_EEP_DIR_TEST,0xAA)
                && UsbEEpReadByte(ID_USB,_EEP_DIR_TEST,&data)) test = 1;
        }
    }
    if (test) return EUSB1_NONE;
    else return ELOG("Error de acceso a la memoria EEPROM interna del Ultrascope.",EUSB1_EEPROM_USC);
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb1_rdeeprom(WORD dir, BYTE *data)
{
    if (!UsbEEpReadByte(ID_USB,dir,data))
        return ELOG("Error de acceso a la memoria EEPROM interna del Ultrascope.",EUSB1_EEPROM_USC);
    return EUSB1_NONE;
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb1_wreeprom(WORD dir, BYTE data)
{
    if (!UsbEEpWriteByte(ID_USB,dir,data))
        return ELOG("Error de acceso a la memoria EEPROM interna del Ultrascope.",EUSB1_EEPROM_USC);
    return EUSB1_NONE;
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb1_rdeeprombuf(WORD dir, WORD ndat, void *data, int *progress)
{
BYTE *ptr = (BYTE*)data;
int i;

   for (i=0; i<ndat; i++,dir++,ptr++)
   {
      if (!UsbEEpReadByte(ID_USB,dir,ptr))
         return ELOG("Error de acceso a la memoria EEPROM interna del Ultrascope.",EUSB1_EEPROM_USC);
      if (progress != NULL) (*progress)++;
   }
   return EUSB1_NONE;
}

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb1_wreeprombuf(WORD dir, WORD ndat, void *data)
{
BYTE *ptr = (BYTE*)data;
int i;

    for (i=0; i<ndat; i++,dir++,ptr++)
        if (!UsbEEpWriteByte(ID_USB,dir,*ptr))
            return ELOG("Error de acceso a la memoria EEPROM interna del Ultrascope.",EUSB1_EEPROM_USC);
    return EUSB1_NONE;
}

