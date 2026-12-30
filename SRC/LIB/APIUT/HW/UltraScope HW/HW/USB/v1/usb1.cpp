#include "usb1.h"
#include "usb1usc.h"
#include "errusb1.h"
#include "log.h"
#include "usb2dll.h"

#include <stdio.h>
#include <Registry.hpp>

//---------------------------------------------------------------------------

#define EN_PRG  7
#define PRG     4
#define CHK     6
//==============================================================================

int ID_USB = -1;

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb1_open (char *path)
{
char file[255];
char str_info[255];
TRegistry *registry = new TRegistry(KEY_READ);
AnsiString route = "SYSTEM\\CurrentControlSet\\Services\\EZUSB\\Enum";
AnsiString identification = "#{a5dcbf10-6530-11d2-901f-00c04fb951ed}";
AnsiString vid_pid_usc = "vid_04b4&pid_8613";
AnsiString vid_pid, port_connect, port_information;
DWORD num_device_connected = 0;
WORD puerto = 0;
int i;
bool fin = false;

   registry->RootKey = HKEY_LOCAL_MACHINE;

   // "false" porque no se quiere crear si no existe
   if (registry->OpenKey(route,false))
      num_device_connected = registry->ReadInteger("Count");

   for (i=0; !fin && i < num_device_connected; i++)
   {
      // Información del puerto donde estan conectados
      port_connect = LowerCase(registry->ReadString(IntToStr((int)i)));
      port_connect = port_connect.SubString(port_connect.Pos('\\')+1, port_connect.Length()); //Eliminio "USB\\"
      port_information = port_connect.SubString(port_connect.Pos('\\')+1, port_connect.Length()); //Conservo informacion del Puerto
      vid_pid = port_connect.SubString(1,port_connect.Pos('\\')-1); //Conservo VID y PID del dispositivo
      identification = "\\\\?\\usb#" + vid_pid + "#" + port_information + identification;
      puerto = port_information.SubString(port_information.Length(),1).ToInt();
      if (vid_pid_usc == vid_pid)
      {
         fin = true;
         if (ID_USB < 0) ID_USB = i;
         else if (ID_USB != i) fin = false;
      }
   }
   if (!fin)
   {
      sprintf (str_info, "\r\n   --> Openning USB Device... Error");
      log_info(str_info);
      return ELOG("Error al abrir el interface USB.",EUSB1_INTERFACEOPEN);
   }

   if (path != NULL)
   {
      strcpy(file,path);
      strcat(file,LICENSE_FILE);
   }
   else strcpy(file,LICENSE_FILE);

    if (!UsbSetLicense(file))
    {
      sprintf (str_info, "\r\n   --> Openning License File (%s)... Error", file);
      log_info(str_info);
      return ELOG("Error de licencia, acceso incorrecto al archivo 'license.dat' de licencia de uso del driver de acceso al puerto USB.",EUSB1_USBSETLICENSE);
    }
    sprintf (str_info, "\r\n   --> Openning License File (%s)... Ok", file);
    log_info(str_info);

    if (!UsbInit(ID_USB))
        return ELOG("Error al inicializar el interface USB.",EUSB1_USBINIT);
    if (!UsbOpen(ID_USB))
        return ELOG("Error al abrir el interface USB.",EUSB1_INTERFACEOPEN);
    if (!UsbSetPortDir(ID_USB,0,255))
        return ELOG("Error al configurar las lineas de direccionamiento del dispositivo USB.",EUSB1_USBSETPORTDIR);
    if (!UsbParInit(ID_USB,5))
        return ELOG("Error al inicializar el puerto paralelo del dispositivo USB.",EUSB1_USBPARINIT);
    return EUSB1_NONE;
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb1_close (void)
{
    if (!UsbClose(ID_USB))
        return ELOG("Error al cerrar el interface USB.",EUSB1_INTERFACECLOSE);
    return EUSB1_NONE;
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
void usb1_delay(int n)
{
char buf[2] = {0,0};
int i;

   for (i=0; i<n; i++) UsbParOut(ID_USB,buf,10000);
}

int usb1_inportbuf (WORD dir, WORD ndat, short *datos)
{
char *ptr;

    ptr = (char *)datos;
    PARW.BIT.DIR = dir;
    if (!UsbSetPortState(ID_USB,0,PARW.BYTE))
        return ELOG("Error al direccionar un registro del Ultrascope mediante el dispositivo USB",EUSB1_USBSETPORTSTATE);
    if (!UsbParIn(ID_USB,ptr,ndat))
        return ELOG("Error al leer un dato desde el interface USB.",EUSB1_USBPARIN);
    return EUSB1_NONE;
}

//==============================================================================


int usb1_inport (WORD dir)
{
char *ptr;
unsigned int result = 0;

    ptr = (char *)&result;
    PARW.BIT.DIR = dir;
    if (!UsbSetPortState(ID_USB,0,PARW.BYTE))
        return ELOG("Error al direccionar un registro del Ultrascope mediante el dispositivo USB",EUSB1_USBSETPORTSTATE);
    if (!UsbParIn(ID_USB,ptr,1))
        return ELOG("Error al leer un dato desde el interface USB.",EUSB1_USBPARIN);
    return result;
}

//==============================================================================
int usb1_outport (WORD dir, WORD dato)
{
char *ptr;

    ptr = (char *)&dato;
    PARW.BIT.DIR = dir;
    PARW.BIT.B5 = 1;
    if (!UsbSetPortState(ID_USB,0,PARW.BYTE))
        return ELOG("Error al direccionar un registro del Ultrascope mediante el dispositivo USB",EUSB1_USBSETPORTSTATE);
    if (!UsbParOut(ID_USB,ptr,1))
        return ELOG("Error al escribir un dato en el interface USB.",EUSB1_USBPAROUT);
    return EUSB1_NONE;
}

//==============================================================================
int usb1_outportbuf (WORD dir, WORD ndat, WORD *data)
{
char *ptr;

    ptr = (char *)data;
    PARW.BIT.DIR = dir;
    PARW.BIT.B5 = 1;
    if (!UsbSetPortState(ID_USB,0,PARW.BYTE))
        return ELOG("Error al direccionar un registro del Ultrascope mediante el dispositivo USB",EUSB1_USBSETPORTSTATE);
    if (!UsbParOut(ID_USB,ptr,ndat))
        return ELOG("Error al escribir un dato en el interface USB.",EUSB1_USBPAROUT);
    return EUSB1_NONE;
}


//========================================================
//----------------------------------------------------


int usb1_loadfirmware(char *file, int *progress)
{
#define NUM_BYTES 65
char din[8*NUM_BYTES];
FILE *fd;
unsigned short buf[NUM_BYTES+1];
unsigned short buffer;
unsigned short mascara;
int t, c, i;
int result;
char str_info[255];

    if (file == NULL)
    {
      sprintf (str_info, "\r\n   --> Openning Firmware File (USC.BIT)... Error Name");
      log_info(str_info);
      return ELOG("Error al abrir el archivo (USC.BIT) que contiene el firmware.",EUSB1_FILE);
    }
    if (!UsbSetPortState(ID_USB,0,0))
        return ELOG("Error al direccionar un registro del Ultrascope mediante el dispositivo USB",EUSB1_USBSETPORTSTATE);
    if (!UsbSetPortState(ID_USB,0,0xFF))
        return ELOG("Error al direccionar un registro del Ultrascope mediante el dispositivo USB",EUSB1_USBSETPORTSTATE);
	usb1_outport(EN_PRG,0x8000);       // Habilitar HPRG=1
	usb1_outport(PRG,0x4000);     // Activar /PROGRAM

	usb1_delay(1);                // Borrar memoria configuracion
	usb1_outport(PRG,0x0000);   // Desactivar /PROGRAM
	usb1_delay(1);                // Por si acaso...

    if ((result = usb1_outport(0,0x0000)) < 0) return result;

    if (!UsbParInit(ID_USB,4))
        return ELOG("Error al inicializar el puerto paralelo del dispositivo USB.",EUSB1_USBPARINIT);
	buffer = 0;

    if (!FileExists(AnsiString(file)))
    {
      sprintf (str_info, "\r\n   --> Openning Firmware File (%s)... Error", file);
      log_info(str_info);
      return ELOG("Error al abrir el archivo (USC.BIT) que contiene el firmware.",EUSB1_FILE);
    }
    if ((fd = fopen(file, "rb")) == NULL)
    {
      sprintf (str_info, "\r\n   --> Openning Firmware File (%s)... Error", file);
      log_info(str_info);
      return ELOG("Error al abrir el archivo (USC.BIT) que contiene el firmware.",EUSB1_FILE);
    }

   sprintf (str_info, "\r\n   --> Openning Firmware File (%s)... Ok", file);
   log_info(str_info);

   // Eliminar la cabecera del fichero
	while (buffer != 0xFF) buffer = (unsigned short)fgetc(fd);

   // Se envia el caracter 0xFF bit a bit
//    LOG("DBG --> USB load firmware  FF - start");
	for (i=0; i<8; i++) din[i] = 0xFF;
   if (!UsbParOut(ID_USB,din,8))
   {
      sprintf (str_info, "\r\n   --> Loading Firmware File (%s)... Error Parallel Port Write", file);
      log_info(str_info);
      fclose(fd);
      return ELOG("Error al escribir un dato en el interface USB.",EUSB1_USBPAROUT);
   }

    *progress = 0;
	while (!feof(fd))            //Programando FPGA ...
    {
		// Se envia cada caracter bit a bit empezando por el mas significativo
        for (c=t=0; t<NUM_BYTES; t++)
        {
            buf[t] = (unsigned short)fgetc(fd);
            mascara = 0x80;
            for (i=7; i>=0; i--, c++)
            {
                if ((buf[t] & mascara) != 0) din[c] = 0x01;
                else din[c] = 0x00;
	   		    mascara /= (unsigned short)2;
		    }
        }
        if (!UsbParOut(ID_USB,din,8*NUM_BYTES))
        {
            sprintf (str_info, "\r\n   --> Loading Firmware File (%s)... Error Parallel Port Write", file);
            log_info(str_info);
            fclose(fd);
            return ELOG("Error al escribir un dato en el interface USB.",EUSB1_USBPAROUT);
        }

        (*progress)+=NUM_BYTES;
	}
	fclose(fd);

   //Unos cuantos unos finales
	for (i=0; i<8; i++) din[i] = 0xFF;

   if (!UsbParOut(ID_USB,din,8))
   {
      sprintf (str_info, "\r\n   --> Loading Firmware File (%s)... Error Parallel Port Write", file);
      log_info(str_info);
      return ELOG("Error al escribir un dato en el interface USB.",EUSB1_USBPAROUT);
   }
   if (!UsbParInit(ID_USB,5))
   {
      sprintf (str_info, "\r\n   --> Loading Firmware File (%s)... Error Parallel Port Init", file);
      log_info(str_info);
      return ELOG("Error al inicializar el puerto paralelo del dispositivo USB.",EUSB1_USBPARINIT);
   }
	if (usb1_inport(CHK) != 0xC51C)
   {
      sprintf (str_info, "\r\n   --> Loading Firmware File (%s)... Error Control Word", file);
      log_info(str_info);
      return ELOG("Error al cargar el firmware. Palabra de seguridad incorrecta.",EUSB1_USCWORD1);
   }

   sprintf (str_info, "\r\n   --> Loading Firmware File (%s)... Ok", file);
   log_info(str_info);

	return EUSB1_NONE;
}











