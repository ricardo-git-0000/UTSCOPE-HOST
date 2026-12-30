//---------------------------------------------------------------------------
#include "hwdsc_info.h"
#include "hwdsc_reg.h"
#include "hwdsc_config.h"
#include "hwdsc.h"

/* -----------------------------------------------------------------------------
   ST_SetGain
   ==========
 Descripcion:
   Lee el valor del registro RCO_TEST correspondiente al flag que indica si
   se utiliza la señal de test o no

 Parametros:
   parametro 1:
   parametro 2:

 Devuelve: (Ver codigos de error en 'ut_err.h')

 Dependencias:
   -------------------------------------------------------------------------- */
int HW_MaxChannelsNumber (void)
{
	return (int)DSCHW_N_CHANNEL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_InfoBandwidthSystem (void)
{
   return gb_dsc_bandwidth_system;
}


