//---------------------------------------------------------------------------

#ifndef ThreadFirmwareH
#define ThreadFirmwareH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <ComCtrls.hpp>

//---------------------------------------------------------------------------
class TFormFirmware : public TForm
{
__published:	// IDE-managed Components
   TStatusBar *StatusBar;
   TProgressBar *ProgressBar;
private:	// User declarations
public:		// User declarations
   AnsiString path;
   __fastcall TFormFirmware(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFormFirmware *FormFirmware;
//---------------------------------------------------------------------------



//---------------------------------------------------------------------------
class TThread_Firmware : public TThread
{
private:
   AnsiString path;
   int hw_type;
   bool rd_eeprom_;
protected:
   void __fastcall Execute();
public:
   __fastcall TThread_Firmware ( AnsiString path,
                                 bool CreateSuspended,
                                 bool rd_eeprom);
};

//---------------------------------------------------------------------------

int ShowFormFirmware (AnsiString path);
void CloseFormFirmware (void);
void FFirmwareProgress (int prg);
void FFirmwareStatus (char *txt);
#endif
