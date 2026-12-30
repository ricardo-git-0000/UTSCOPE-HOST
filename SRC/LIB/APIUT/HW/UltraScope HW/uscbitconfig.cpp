#include "uscdef.h"
#include "usc.h"
#include "usceeprom.h"
#include "log.h"
#include "define.h"
#include "hwreg_v1.h"
#include "uscreg.h"


//---------------------------------------------------------------------------

int USC_EEPROM (void)
{
#ifdef _EEPROM
    return 1;
#else
    return 0;
#endif
}


int USC_RDCFGair (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 0;
   if ((result = USC_inieeprom()) < 0)
   {
      RLOG(result);
      return gb_usc_low_frequency_system;
   }
   if ((result = USC_rdeeprom(_EEP_DIR_AIR,&data)) < 0)
   {
      RLOG(result);
      return gb_usc_low_frequency_system;
   }
   result = (data >> _EEP_BIT_AIR);
   result = result ^ 0xFF;
   return (result & 0x01);
#else
   return gb_usc_low_frequency_system;
#endif
}

int USC_RDCFGmch (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 0;
   if ((result = USC_inieeprom()) < 0) return RLOG(result);
   if ((result = USC_rdeeprom(_EEP_DIR_MCH,&data)) < 0) return RLOG(result);
   result = (data >> _EEP_BIT_MCH);
   result = result ^ 0xFF;
   return (result & 0x01);
#else
   return 1;
#endif
}

int USC_RDCFGthr (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_THR,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_THR);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGusb (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
   if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_USB,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_USB);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGrf (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
   if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_RF,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_RF);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGemi (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_EMI,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_EMI);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGnpul (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_NPUL,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_NPUL);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGenc (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_ENC,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_ENC);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGprf (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_PRF,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_PRF);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}


int USC_RDCFGext (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_EXT,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_EXT);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGglink (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_GLNK,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_GLNK);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGtrg (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_TRG,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_TRG);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGrfg (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_RFG,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_RFG);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGsrate (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_SRATE,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_SRATE);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGgmin (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_GMIN,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_GMIN);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGavr (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_AVR,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_AVR);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGcat (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_CAT,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_CAT);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGbscan (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_BSCAN,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_BSCAN);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGfcomp (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_FACTOR_COMP,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_FACTOR_COMP);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGvid (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_VIDEO,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_VIDEO);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGangt (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_ANGT,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_ANGT);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGcvel (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_VEL_CAL,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_VEL_CAL);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGcscan (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_CDSCAN,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_CDSCAN);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}

int USC_RDCFGency (void)
{
#ifdef _EEPROM
int result;
BYTE data = 0xFF;

   if (usc_gb_no_hw) return 1;
    if ((result = USC_inieeprom()) < 0) return RLOG(result);
    if ((result = USC_rdeeprom(_EEP_DIR_ENCODER_Y,&data)) < 0) return RLOG(result);
    result = (data >> _EEP_BIT_ENCODER_Y);
    result = result ^ 0xFF;
    return (result & 0x01);
#else
    return 1;
#endif
}


