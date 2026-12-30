#ifndef Usb2Included
#define Usb2Included

#define _TYPE_USB2DLL __import __stdcall

extern "C"
{
BYTE _TYPE_USB2DLL UsbCheckSpeed           (BYTE, BYTE*);
BYTE _TYPE_USB2DLL UsbInit                 (BYTE);
BYTE _TYPE_USB2DLL UsbSetLicense           (char*);
BYTE _TYPE_USB2DLL UsbOpen                 (BYTE);
BYTE _TYPE_USB2DLL UsbClose                (BYTE);
BYTE _TYPE_USB2DLL UsbGetVersion           (char*);
//Prototypes for io-functions
BYTE _TYPE_USB2DLL UsbSetIOState           (BYTE, BYTE, BYTE);
BYTE _TYPE_USB2DLL UsbSetIODir             (BYTE, BYTE, BYTE);
BYTE _TYPE_USB2DLL UsbSetPortState         (BYTE, BYTE, BYTE);
BYTE _TYPE_USB2DLL UsbGetPortState         (BYTE, BYTE, BYTE*);
BYTE _TYPE_USB2DLL UsbSetPortDir           (BYTE, BYTE, BYTE);

//Prototypes for Parallelinterface-functions
BYTE _TYPE_USB2DLL UsbParInit              (BYTE, BYTE);
BYTE _TYPE_USB2DLL UsbParOut               (BYTE, char*, DWORD);
BYTE _TYPE_USB2DLL UsbParIn                (BYTE, char*, DWORD);

//Prototypes for EEPROM-functions
BYTE _TYPE_USB2DLL UsbEEpWriteByte         (BYTE, WORD, BYTE);
BYTE _TYPE_USB2DLL UsbEEpWriteBytes        (BYTE, WORD, BYTE, char*);
BYTE _TYPE_USB2DLL UsbEEpReadByte          (BYTE, WORD, BYTE*);
BYTE _TYPE_USB2DLL UsbEEpReadBytes         (BYTE, WORD, BYTE, char*);
BYTE _TYPE_USB2DLL UsbEEpSetAddr           (BYTE, BYTE);

}

#endif
