//---------------------------------------------------------------------------

#ifndef hwdsc_usrflashH
#define hwdsc_usrflashH

int HW_RDUserFlash (unsigned int dir, void *data, int num_bytes);

int HW_WRUserFlash (unsigned int dir, void *data, int num_bytes);

#endif
