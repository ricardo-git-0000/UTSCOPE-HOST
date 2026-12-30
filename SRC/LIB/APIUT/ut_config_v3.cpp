// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

#include "ut_config_v3.h"
#include "ut_config_v1.h"
#include "ut_config_v2.h"
#include "ut_error_code.h"
#if !defined(_MSC_VER)
   #include "usc.h"
   #include "uscconfig_v1.h"
#endif
#include "hwdsc.h"
#include "hwdsc_config_v1.h"
#include "hwdsc_reg_gb.h"
#include "log.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "CFG_HW.h"
#include "fileformat.h"

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

TUT_ConfigData_v3 gb_ut_cfg_v3;

// ----------------------------------------------------------------------------
/**
   ST_LoadConfig
   ==============
Descripcion:
   Carga la configuracion desde un archivo. El archivo debe haber sido creado
   previamente con la funcion 'USC_SaveConfig'.

Parametros:
   (*file): Nombre del archivo.
   (*date): Devuelve la fecha y hora en la que la configuracion fue salvada.
            El formato es una cadena de caracteres (dd/mm/YYYY HH:MM:SS).
            El tamaño de esta cadena debe ser de 20 caracteres.

Devuelve:
   - La última posición leida en el archivo.
   - (Ver codigos de error en 'return.h')

*/
// -----------------------------------------------------------------------------
long UT_LoadConfigMem_v3 (char *file, char *date, long file_position)
{
FILE *f = NULL;
long new_file_position;
uint8 data;
//float fdata;
uint32 data_size;
int data_int;
char str[255];
char d[255];
//int result;
int i, j, n_encoder;
int hw_type;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEUT_FILE,EUT_FILE);
	if ((f = fopen(file,"rb")) == NULL) return ELOG(charEUT_FILE,EUT_FILE);

try
{
	if (file_position >= 0)
   {
      if (fseek(f, file_position, SEEK_SET) != 0) return ELOG(charEUT_FILE,EUT_FILE);
   }
	else
   {
      if (fseek(f, 0, SEEK_END) != 0) return ELOG(charEUT_FILE,EUT_FILE);
   }

// _____________________________________________________________________________
// ----- DATE, TIME

   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((char*)d,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- APIUT library Version

   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((char*)str,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Información del sistema
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&hw_type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// ===> PARAMETROS SOFTWARE

   // Scan lines
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_ut_cfg_v3.scan_lines)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_ut_cfg_v3.scan_lines,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (gb_ut_cfg_v3.scan_lines <= 0) gb_ut_cfg_v3.scan_lines = DEFAULT_SW_SCAN_LINES_TRG;

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Scan lines view
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_ut_cfg_v3.scan_lines_view)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_ut_cfg_v3.scan_lines_view,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Trigger source
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_ut_cfg_v3.trigger_source)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_ut_cfg_v3.trigger_source,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	gb_ut_cfg_v3.trigger_source = 0;

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Software scan time
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_ut_cfg_v3.scan_time)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_ut_cfg_v3.scan_time,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// CANALES VIRTUALES

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	// Numero de canales virtuales
	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&data_int,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   gb_ut_cfg_v3.virtual_channel.resize(data_int);
   gb_ut_cfg_v3.virtual_channel.assign(data_int, NULL);

   for (i=0; i<gb_ut_cfg_v3.virtual_channel.size(); i++)
   {
      gb_ut_cfg_v3.virtual_channel[i] = new CVirtualChannel_v3;

   	// ID
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->id,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Rx Channel
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->rx,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Tx Channel
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->tx,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Material
      if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size > 250) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((char*)str,1,data_size,f) != data_size) return ELOG(charEUT_FILE,EUT_FILE);
      gb_ut_cfg_v3.virtual_channel[i]->material = AnsiString(str);

      // Material Velocity Type
      if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->material_velocity_type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Material Velocity
      if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->material_velocity,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (gb_ut_cfg_v3.virtual_channel[i]->material_velocity <= 0) gb_ut_cfg_v3.virtual_channel[i]->material_velocity = (float)5.9;

      // PCS
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->pcs,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Thickness
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->thickness,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Auto Sampling Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->auto_sampling_frequency,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Pulso-eco ó Transmisión
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->pe_tr,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Filtro RF: Enable
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->fir_enable,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Filtro RF: Low Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->fir_low_frequency,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Filtro RF: High Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->fir_high_frequency,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Reject
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->reject,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Probe Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->probe_frequency,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Probe Angle
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->probe_angle,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Delay Probe
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->delay_probe,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Auto Pulse Width
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->auto_pulse_width,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Rectified wave
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->rectified,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Acquisition Mode
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->acq_mode,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Acquisition Distance (mm)
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->acq_distance,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Acquisition Time (us)
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->acq_time,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// SW Filter Enabled
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->sw_fir_enable,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// SW Filter Low Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->sw_fir_low_frequency,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// SW Filter High Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->sw_fir_high_frequency,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // SW Gates Number
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&data_int,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_int != SW_N_GATES) return ELOG(charEUT_FILE,EUT_FILE);

      for (j=0; j<SW_N_GATES; j++)
      {
      	// Enabled
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].enable,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Type
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Start
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].start,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Width
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].width,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Threshold
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((float*)&gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].threshold,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// View Type
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((int*)&gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].view_type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      }
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Number
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(n_encoder)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&n_encoder,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   gb_ut_cfg_v3.encoder_sign.resize(n_encoder);
   gb_ut_cfg_v3.encoder_steps_mm.resize(n_encoder);
   gb_ut_cfg_v3.encoder_scan_length.resize(n_encoder);
   gb_ut_cfg_v3.encoder_scan_resolution.resize(n_encoder);
   gb_ut_cfg_v3.encoder_scan_resolution_steps.resize(n_encoder);

   // Encoder Trigger
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_ut_cfg_v3.encoder_trigger)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_ut_cfg_v3.encoder_trigger,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Auxiliar
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_ut_cfg_v3.encoder_auxiliar)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_ut_cfg_v3.encoder_auxiliar,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Auxiliar Scan Enabled
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_ut_cfg_v3.auxiliar_scan_enabled)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_ut_cfg_v3.auxiliar_scan_enabled,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Sign
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_ut_cfg_v3.encoder_sign[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.encoder_sign[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Steps / mm
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_ut_cfg_v3.encoder_steps_mm[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.encoder_steps_mm[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Scan Length
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_ut_cfg_v3.encoder_scan_length[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.encoder_scan_length[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Scan Resolution
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_ut_cfg_v3.encoder_scan_resolution[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_ut_cfg_v3.encoder_scan_resolution[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Scan Resolution Steps
   if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_ut_cfg_v3.encoder_scan_resolution_steps[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_ut_cfg_v3.encoder_scan_resolution_steps[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File End

	if (fread((char*)str,UTCFG_v3_SIZE+1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,UTCFG_v3) != 0) return ELOG(charEUT_FILE,EUT_FILE);
   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCFG) return ELOG(charEUT_FILE,EUT_FILE);

	fgetpos(f,(fpos_t*)&new_file_position);
	fclose(f);
   f = NULL;

// ===> PARAMETROS HARDWARE

//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//	   if ((new_file_position = USC_LoadConfig_v1(file, date, new_file_position)) < 0)
//         return RLOG(result);
//      USC_PRGAll();
//   }
//   else
//   {
//	   if ((new_file_position = DSC_LoadConfig_v1(file, date, new_file_position)) < 0)
//         return RLOG(result);
//   }

	if (date != NULL) memcpy(date, d, UTCFG_v3_SIZE_DATE);
}
__finally
{
   if (f != NULL) fclose(f);
}
   return new_file_position;
}
/* ----------------------------------------------------------------------
   ST_LoadConfig
   ==============
Descripcion:
   Carga la configuracion desde un archivo. El archivo debe haber sido creado
   previamente con la funcion 'USC_SaveConfig'.

Parametros:
   (*file): Nombre del archivo.
   (*date): Devuelve la fecha y hora en la que la configuracion fue salvada.
            El formato es una cadena de caracteres (dd/mm/YYYY HH:MM:SS).
            El tamaño de esta cadena debe ser de 20 caracteres.

Devuelve:
   - La última posición leida en el archivo.
   - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
long UT_LoadConfig_v3 ( char *file,
                        int *id_version,
                        int *hw_type,
                        long file_position)
{
long new_file_position;
//int result;//, bak_low_frequency_system;
char data;
FILE *f = NULL;
//char version[255];
char str[255];

   if (id_version != NULL) *id_version = -1;
	memset(str, 0, UTCFG_v3_SIZE+1);

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEUT_FILE,EUT_FILE);
	if ((f = fopen(file,"rb")) == NULL) return ELOG(charEUT_FILE,EUT_FILE);

try
{
	if (file_position >= 0)
   {
      if (fseek(f, file_position, SEEK_SET) != 0) return ELOG(charEUT_FILE,EUT_FILE);
   }
	else
   {
      if (fseek(f, 0, SEEK_END) != 0) return ELOG(charEUT_FILE,EUT_FILE);
   }

// _____________________________________________________________________________
// ----- Configuration File Start

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCFG) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((char*)str,UTCFG_v3_SIZE+1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,UTCFG_v3) != 0) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((char*)str,UTCFG_v3_VERSION_SIZE+1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((char*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v3_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   fgetpos(f, (fpos_t *)&new_file_position);
   fclose(f);
   f = NULL;

// ----- Hardware type

//   // HW --> Difrascope
//   if (version[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_DSC)
//   {
//      if (UT_GetHardwareType() == 1)
//      {
//         UT_SetHardwareType(0);
//         HW_CreateRegisters();
//      }
//   }
//
//   // HW --> Ultrascope
//   else if (version[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_USC)
//      UT_SetHardwareType(1);

// ----- Format File

//   bak_low_frequency_system = UT_InfoLowFrequencySystem();
   if (str[15] == '3')
   {
	   if ((new_file_position = UT_LoadConfigMem_v3(file, NULL, new_file_position)) < 0)
         return RLOG((int)new_file_position);
      if (id_version != NULL) *id_version = 3;
      if (hw_type != NULL)
      {
         if (str[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_DSC) // HW --> UltraScope
            *hw_type = HW_TYPE_DIFRASCOPE;
         else if (str[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_USC) // HW --> DifraScope
            *hw_type = HW_TYPE_ULTRASCOPE;
         else return ELOG(charEUT_FILE,EUT_FILE);
      }
   }
   else if (str[15] == '2')
   {
	   if ((new_file_position = UT_LoadConfig_v2(file, NULL, new_file_position)) < 0)
         return RLOG((int)new_file_position);
      if (id_version != NULL) *id_version = 2;
      if (hw_type != NULL)
      {
         if (str[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_DSC) // HW --> UltraScope
            *hw_type = HW_TYPE_DIFRASCOPE;
         else if (str[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_USC) // HW --> DifraScope
            *hw_type = HW_TYPE_ULTRASCOPE;
         else return ELOG(charEUT_FILE,EUT_FILE);
      }
   }
   else if (str[15] == '1')
   {
	   if ((new_file_position = UT_LoadConfig_v1(file, NULL, new_file_position)) < 0)
         return RLOG((int)new_file_position);
      if (id_version != NULL) *id_version = 1;
      if (hw_type != NULL)
      {
         if (str[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_DSC) // HW --> UltraScope
            *hw_type = HW_TYPE_DIFRASCOPE;
         else if (str[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_USC) // HW --> DifraScope
            *hw_type = HW_TYPE_ULTRASCOPE;
         else return ELOG(charEUT_FILE,EUT_FILE);
      }
   }
   else
   {
	   if ((new_file_position = UT_LoadConfig_v0(file, NULL, new_file_position)) < 0)
         return RLOG((int)new_file_position);
      if (id_version != NULL) *id_version = 0;
      if (hw_type != NULL)
      {
         if (str[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_DSC) // HW --> UltraScope
            *hw_type = HW_TYPE_DIFRASCOPE;
         else if (str[UTCFG_v3_VERSION_HW] == UTCFG_v3_VERSION_HW_USC) // HW --> DifraScope
            *hw_type = HW_TYPE_ULTRASCOPE;
         else return ELOG(charEUT_FILE,EUT_FILE);
      }
   }

// CONFIGURACIÓN INICIAL FIJA POR DEFECTO
//   if (gb_hw_type == HW_TYPE_DIFRASCOPE)
//	   hw_gb.TRIGGER_CTRL->TRIG_SRC(TRG_SCAN_SW); // Disparo por software

//   if ((result = UT_SetConfig()) < 0)
//      return RLOG(result);
}
__finally
{
   if (f != NULL) fclose(f);
}
   return new_file_position;
}

