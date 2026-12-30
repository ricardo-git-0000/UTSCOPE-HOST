#include "hwdef.h"
#include "hw_v1.h"
#include "log.h"

int HW_IOSpeed (void) {return RLOG(io_speed());}
int HW_IOVersion (char *data) {return RLOG(io_version(data));}

