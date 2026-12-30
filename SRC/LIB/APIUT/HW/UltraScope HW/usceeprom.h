//---------------------------------------------------------------------------

#ifndef usceepromH
#define usceepromH
//---------------------------------------------------------------------------

#include "tad.h"
#include <vector.h>

typedef struct TUSC_EEPROM {
   bool ok;
   unsigned short n_data;
   vector<unsigned char> data;
} TUSC_EEPROM;


#define _EEP_CODE_BIT_USC       0xA5
#define _EEP_CODE_BIT_APP       0x5A

#define _EEP_SIZE_BIT_CONFIG    64
#define APP_EEP_SIZE_BIT_CONFIG    64

#define _EEP_DIR_BIT_USC        0x1
#define _EEP_DIR_BIT_APP        0x10
#define _EEP_DIR_GAN            0x100
#define _EEP_SIZE               0x1FFF
#define _EEP_GET_SIZE           0x0600

// Direccion Flash 0x02

#define _EEP_DIR_AIR        _EEP_DIR_BIT_USC + 1
#define _EEP_BIT_AIR        0

#define _EEP_DIR_MCH        _EEP_DIR_BIT_USC + 1
#define _EEP_BIT_MCH        1

#define _EEP_DIR_THR        _EEP_DIR_BIT_USC + 1
#define _EEP_BIT_THR        2

#define _EEP_DIR_USB        _EEP_DIR_BIT_USC + 1
#define _EEP_BIT_USB        3

#define _EEP_DIR_RF         _EEP_DIR_BIT_USC + 1
#define _EEP_BIT_RF         4

#define _EEP_DIR_EMI        _EEP_DIR_BIT_USC + 1
#define _EEP_BIT_EMI        5

#define _EEP_DIR_NPUL       _EEP_DIR_BIT_USC + 1
#define _EEP_BIT_NPUL       6

#define _EEP_DIR_ENC        _EEP_DIR_BIT_USC + 1
#define _EEP_BIT_ENC        7

// Direccion Flash 0x03

#define _EEP_DIR_PRF        _EEP_DIR_BIT_USC + 2
#define _EEP_BIT_PRF        0

#define _EEP_DIR_EXT        _EEP_DIR_BIT_USC + 2
#define _EEP_BIT_EXT        1

#define _EEP_DIR_GLNK       _EEP_DIR_BIT_USC + 2
#define _EEP_BIT_GLNK       2

#define _EEP_DIR_TRG        _EEP_DIR_BIT_USC + 2
#define _EEP_BIT_TRG        3

#define _EEP_DIR_RFG        _EEP_DIR_BIT_USC + 2
#define _EEP_BIT_RFG        4

#define _EEP_DIR_GMIN       _EEP_DIR_BIT_USC + 2
#define _EEP_BIT_GMIN       6

#define _EEP_DIR_AVR        _EEP_DIR_BIT_USC + 2
#define _EEP_BIT_AVR        7

// Direccion Flash 0x04

#define _EEP_DIR_CAT        _EEP_DIR_BIT_USC + 3
#define _EEP_BIT_CAT        0

#define _EEP_DIR_SRATE      _EEP_DIR_BIT_USC + 3
#define _EEP_BIT_SRATE      1

#define _EEP_DIR_FACTOR_COMP      _EEP_DIR_BIT_USC + 3
#define _EEP_BIT_FACTOR_COMP      2

#define _EEP_DIR_VIDEO      _EEP_DIR_BIT_USC + 3
#define _EEP_BIT_VIDEO      3

#define _EEP_DIR_ENCODER_Y      _EEP_DIR_BIT_USC + 3
#define _EEP_BIT_ENCODER_Y      4


// APP Direccion Flash 0x01

#define _EEP_DIR_BSCAN          _EEP_DIR_BIT_APP + 1
#define _EEP_BIT_BSCAN          1

#define _EEP_DIR_CDSCAN         _EEP_DIR_BIT_APP + 1
#define _EEP_BIT_CDSCAN         2

#define _EEP_DIR_SAVE_ASCAN     _EEP_DIR_BIT_APP + 1
#define _EEP_BIT_SAVE_ASCAN     3

#define _EEP_DIR_ANGT           _EEP_DIR_BIT_APP + 1
#define _EEP_BIT_ANGT           4

#define _EEP_DIR_PRF_INSP       _EEP_DIR_BIT_APP + 1
#define _EEP_BIT_PRF_INSP       5

#define _EEP_DIR_VEL_CAL       _EEP_DIR_BIT_APP + 1
#define _EEP_BIT_VEL_CAL       6

int USC_GetEEPROMData (TUSC_EEPROM *eeprom, int n_data, int *progress);

#endif
