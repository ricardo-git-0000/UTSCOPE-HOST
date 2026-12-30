// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================
#include <vcl.h>
#include <dos.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

//#include "ut_reg.h"
#include "usc.h"
#include "uscreg.h"
#include "ThreadFirmware.h"
#include "usbusc.h"
#include "log.h"

#pragma hdrstop

#pragma package(smart_init)

#pragma resource "*.dfm"

char gb_status_load_firmware[255];
int gb_firmware_progress = 0;
int gb_error = 0;

TFormFirmware *FormFirmware;
#ifdef _BUILDER6
   TSimpleEvent *WakeUSCServer;
#else
   TEvent *WakeUSCServer;
#endif

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
__fastcall TFormFirmware::TFormFirmware(TComponent* Owner)
    : TForm(Owner)
{
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
__fastcall TThread_Firmware::TThread_Firmware ( AnsiString path,
                                                bool CreateSuspended,
                                                bool rd_eeprom)
    : TThread(CreateSuspended)
{
   this->path = path;
   this->rd_eeprom_ = rd_eeprom;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void __fastcall TThread_Firmware::Execute()
{
   if ((gb_error = USC_OpenThread ( path.c_str(),
                                    &gb_firmware_progress,
                                    gb_status_load_firmware,
                                    rd_eeprom_)) < 0)
   {
      RLOG(gb_error);
      USC_Close();
   }
   WakeUSCServer->SetEvent();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ShowFormFirmware (AnsiString path)
{
int max;
AnsiString text;
int err_connect, result;
TWaitResult wait = wrTimeout;
TThread_Firmware *process_firmware;
int firmware_progress;
char status_load_firmware[255];
bool rd_eeprom = false;

   Application->CreateForm(__classid(TFormFirmware), &FormFirmware);
   FormFirmware->path = path;

   max = USC_GetFirmwareSize("");
   text = "Loading Firmware...";
   FormFirmware->Caption = "Ultrascope USB Loading Firmware...";
   FormFirmware->StatusBar->SimplePanel = true;

   if (usb_open() == 0 && usb_inieeprom() == 0)
   {
      rd_eeprom = true;
      max += _EEP_GET_SIZE;
   }

   FormFirmware->ProgressBar->Max = max;
   FormFirmware->ProgressBar->Position = 0;
   FormFirmware->Show();

   status_load_firmware[0] = 0;

	/* Inicializa el evento asociado al fin de ejecucion. */
#ifdef _BUILDER6
	WakeUSCServer = new TSimpleEvent;
#else
	WakeUSCServer = new TEvent(false);
#endif
   WakeUSCServer->ResetEvent();

   process_firmware = new TThread_Firmware ( path,
                                             true,
                                             rd_eeprom); // create but don’t run;
   process_firmware->Priority = tpHighest; // set the priority lower than normal
   process_firmware->Resume(); // now start the thread running

   while (wait == wrTimeout)
   {
      wait = WakeUSCServer->WaitFor(100);
      if (wait == wrTimeout)
      {
         FFirmwareProgress(gb_firmware_progress);
         FFirmwareStatus(gb_status_load_firmware);
      }
   }
   process_firmware->Terminate();
   process_firmware->WaitFor();
   delete WakeUSCServer;
   delete process_firmware;

   FormFirmware->Update();
   return gb_error;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CloseFormFirmware (void)
{
   delete FormFirmware;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void FFirmwareProgress (int progress)
{
    FormFirmware->ProgressBar->Position = progress;
    FormFirmware->Update();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void FFirmwareStatus (char *txt)
{
    FormFirmware->StatusBar->SimpleText = AnsiString(txt);
    FormFirmware->Update();
}

