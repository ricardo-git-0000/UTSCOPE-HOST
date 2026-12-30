#include "usb1usc.h"
#include "usb1.h"
#include "errusb1.h"
#include "log.h"
#include "usb2dll.h"

rgPARW PARW;
rgPAIO PAIO;

int usb1_wrport (BYTE bit, BYTE data)
{
    switch(bit)
    {
    case 0: PARW.BIT.B0 = data; break;
    case 4: PARW.BIT.B4 = data; break;
    case 5: PARW.BIT.B5 = data; break;
    case 6: PARW.BIT.B6 = data; break;
    case 7: PARW.BIT.B7 = data; break;
    default:
        return ELOG("Error de acceso al puerto de entradas / salidas. Intento de acceso a una linea no definida como IO.",EUSB1_PORT);
        break;
    }
    if (!UsbSetPortState (ID_USB,0,PARW.BYTE))
        return ELOG("Error escribiendo en el puerto de salida del dispositivo USB.",EUSB1_USBSETPORTSTATE);
    return EUSB1_NONE;
}

int usb1_rdport (BYTE bit, BYTE *data)
{
rgPARD PARD;

    if (!UsbGetPortState (ID_USB,0,&PARD.BYTE))
        return ELOG("Error leyendo en el puerto de salida del dispositivo USB.",EUSB1_USBSETPORTSTATE);
    switch(bit)
    {
    case 0: *data = PARD.BIT.B0; break;
    case 4: *data = PARD.BIT.B4; break;
    case 5: *data = PARD.BIT.B5; break;
    case 6: *data = PARD.BIT.B6; break;
    case 7: *data = PARD.BIT.B7; break;
    default:
        return ELOG("Error de acceso al puerto de entradas / salidas. Intento de acceso a una linea no definida como IO.",EUSB1_PORT);
        break;
    }
    return EUSB1_NONE;
}
/*
1 --> salida
0 --> entrada
*/
int usb1_ioport (BYTE bit, BYTE data)
{
    switch(bit)
    {
    case 0: PAIO.BIT.B0 = data; break;
    case 4: PAIO.BIT.B4 = data; break;
    case 5: PAIO.BIT.B5 = data; break;
    case 6: PAIO.BIT.B6 = data; break;
    case 7: PAIO.BIT.B7 = data; break;
    default:
        return ELOG("Error de acceso al puerto de entradas / salidas. Intento de acceso a una linea no definida como IO.",EUSB1_PORT);
        break;
    }
    if (!UsbSetPortDir(ID_USB,0,PAIO.BYTE))
        return ELOG("Error al configurar las lineas de direccionamiento del dispositivo USB.",EUSB1_USBSETPORTDIR);
    return EUSB1_NONE;
}

