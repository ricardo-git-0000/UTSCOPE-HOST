// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

#include "ut_config_v1.h"
#include "ut_config.h"
#include "ut_error_code.h"
#if !defined(_MSC_VER)
   #include "usc.h"
   #include "uscconfig_v1.h"
#endif
#include "hwdsc.h"
#include "hwdsc_config_v1.h"
#include "log.h"
#include "cfg_hw.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "fileformat.h"

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

vector<CVirtualChannel_v1 *> gb_load_config_virtual_channel;
int gb_load_scan_time = 0;
int gb_load_scan_lines = DEFAULT_SW_SCAN_LINES_TRG;
int gb_load_scan_lines_view = DEFAULT_SW_SCAN_LINES_TRG;
int gb_load_trigger_source = 0;
float gb_load_config_velocity = (float)5.9;
vector<float> gb_load_encoder_scan_length;
vector<float> gb_load_encoder_scan_resolution;
vector<int> gb_load_encoder_scan_resolution_steps;
vector<int> gb_load_encoder_sign;
vector<int> gb_load_encoder_steps_mm;
int gb_load_encoder_trigger = 0;
int gb_load_sw_gate_number = 1;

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
long UT_LoadConfig_v1 (char *file, char *date, long file_position)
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
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((char*)d,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Información del sistema
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&hw_type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	fgetpos(f,(fpos_t*)&new_file_position);
	fclose(f);
   f = NULL;

// ===> PARAMETROS HARDWARE

	if ((f = fopen(file,"rb")) == NULL) return ELOG(charEUT_FILE,EUT_FILE);

	if (fseek(f, new_file_position, SEEK_SET) != 0) return ELOG(charEUT_FILE,EUT_FILE);

// ===> PARAMETROS SOFTWARE

   // Scan lines
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_scan_lines)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_scan_lines,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (gb_load_scan_lines <= 0) gb_load_scan_lines = DEFAULT_SW_SCAN_LINES_TRG;

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Scan lines view
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_scan_lines_view)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_scan_lines_view,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Trigger source
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_trigger_source)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_trigger_source,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	gb_load_trigger_source = 0;

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Software scan time
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_scan_time)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_scan_time,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// CANALES VIRTUALES

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	// Numero de canales virtuales
	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&data_int,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   gb_load_config_virtual_channel.resize(data_int);
   gb_load_config_virtual_channel.assign(data_int, NULL);

   for (i=0; i<gb_load_config_virtual_channel.size(); i++)
   {
      gb_load_config_virtual_channel[i] = new CVirtualChannel_v1;

   	// ID
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->id,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Rx Channel
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->rx,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Tx Channel
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->tx,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Material
      if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size > 250) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((char*)str,1,data_size,f) != data_size) return ELOG(charEUT_FILE,EUT_FILE);
      gb_load_config_virtual_channel[i]->material = AnsiString(str);

      // Material Velocity Type
      if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((int*)&gb_load_config_virtual_channel[i]->material_velocity_type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Material Velocity
      if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
      if (fread((float*)&gb_load_config_virtual_channel[i]->material_velocity,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      if (gb_load_config_virtual_channel[i]->material_velocity <= 0) gb_load_config_virtual_channel[i]->material_velocity = (float)5.9;

      // PCS
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->pcs,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Thickness
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->thickness,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Auto Sampling Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->auto_sampling_frequency,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Pulso-eco ó Transmisión
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->pe_tr,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Filtro RF: Enable
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->fir_enable,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Filtro RF: Low Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->fir_low_frequency,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Filtro RF: High Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->fir_high_frequency,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Reject
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->reject,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Probe Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->probe_frequency,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Probe Angle
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->probe_angle,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Delay Probe
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->delay_probe,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Auto Pulse Width
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->auto_pulse_width,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// SW Gates Number
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_sw_gate_number,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      for (j=0; j<SW_N_GATES; j++)
      {
      	// Enabled
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((int*)&gb_load_config_virtual_channel[i]->sw_gate[j].enable,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Type
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((int*)&gb_load_config_virtual_channel[i]->sw_gate[j].type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Start
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((float*)&gb_load_config_virtual_channel[i]->sw_gate[j].start,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Width
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((float*)&gb_load_config_virtual_channel[i]->sw_gate[j].width,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Threshold
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((float*)&gb_load_config_virtual_channel[i]->sw_gate[j].threshold,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// View Type
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((int*)&gb_load_config_virtual_channel[i]->sw_gate[j].view_type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      }
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Number
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(n_encoder)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&n_encoder,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   gb_load_encoder_sign.resize(n_encoder);
   gb_load_encoder_steps_mm.resize(n_encoder);
   gb_load_encoder_scan_length.resize(n_encoder);
   gb_load_encoder_scan_resolution.resize(n_encoder);
   gb_load_encoder_scan_resolution_steps.resize(n_encoder);

   // Encoder Trigger
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_encoder_trigger)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_encoder_trigger,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Sign
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_load_encoder_sign[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_encoder_sign[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Steps / mm
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_load_encoder_steps_mm[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_encoder_steps_mm[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Scan Length
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_load_encoder_scan_length[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_encoder_scan_length[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Scan Resolution
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_load_encoder_scan_resolution[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_encoder_scan_resolution[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Scan Resolution Steps
   if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_load_encoder_scan_resolution_steps[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_encoder_scan_resolution_steps[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File End

	if (fread((char*)str,UTCFG_v1_SIZE+1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,UTCFG_v1) != 0) return ELOG(charEUT_FILE,EUT_FILE);
   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCFG) return ELOG(charEUT_FILE,EUT_FILE);

	fgetpos(f,(fpos_t*)&new_file_position);
   fclose(f);
   f = NULL;

	if (date != NULL) memcpy(date, d, UTCFG_v1_SIZE_DATE);
//   UT_UpdateVersionConfig_v1();
}
__finally
{
   if (f != NULL) fclose(f);
}
   return new_file_position;
}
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
long UT_LoadConfig_v0 (char *file, char *date, long file_position)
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
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   if (fread((unsigned long*)&data_size,sizeof(unsigned long),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((char*)d,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// Información del sistema
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&hw_type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	fgetpos(f,(fpos_t*)&new_file_position);
	fclose(f);
   f = NULL;

// ===> PARAMETROS HARDWARE

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((new_file_position = USC_LoadConfig(file, new_file_position)) < 0)
         return (int)RLOG((int)new_file_position);
      USC_PRGAll();
#endif
   }
   else
   {
	   if ((new_file_position = (unsigned long)DSC_LoadConfig(file, (int64)new_file_position)) < 0)
         return (int)RLOG((int)new_file_position);
   }

	if ((f = fopen(file,"rb")) == NULL) return ELOG(charEUT_FILE,EUT_FILE);

	if (fseek(f, new_file_position, SEEK_SET) != 0) return ELOG(charEUT_FILE,EUT_FILE);

// ===> PARAMETROS SOFTWARE

   // Material Velocity
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((float*)&gb_load_config_velocity,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (gb_load_config_velocity <=0) gb_load_config_velocity = (float)5.9;

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Scan lines
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_scan_lines)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_scan_lines,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (gb_load_scan_lines <= 0) gb_load_scan_lines = DEFAULT_SW_SCAN_LINES_TRG;

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Scan lines view
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_scan_lines_view)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_scan_lines_view,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Trigger source
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_trigger_source)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_trigger_source,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	gb_load_trigger_source = 0;

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Software scan time
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_scan_time)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_scan_time,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// CANALES VIRTUALES

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	// Numero de canales virtuales
	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&data_int,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   gb_load_config_virtual_channel.resize(data_int);
   gb_load_config_virtual_channel.assign(data_int, NULL);

   for (i=0; i<gb_load_config_virtual_channel.size(); i++)
   {
      gb_load_config_virtual_channel[i] = new CVirtualChannel_v1;

   	// ID
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->id,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Rx Channel
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->rx,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Tx Channel
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->tx,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// PCS
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->pcs,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Thickness
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->thickness,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Auto Sampling Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->auto_sampling_frequency,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Pulso-eco ó Transmisión
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->pe_tr,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Filtro RF: Enable
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->fir_enable,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Filtro RF: Low Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->fir_low_frequency,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Filtro RF: High Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->fir_high_frequency,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Reject
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->reject,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Probe Frequency
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->probe_frequency,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Probe Angle
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->probe_angle,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      // Delay Probe
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_config_virtual_channel[i]->delay_probe,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

   	// Auto Pulse Width
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_config_virtual_channel[i]->auto_pulse_width,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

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
   	   if (fread((int*)&gb_load_config_virtual_channel[i]->sw_gate[j].enable,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Type
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((int*)&gb_load_config_virtual_channel[i]->sw_gate[j].type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Start
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((float*)&gb_load_config_virtual_channel[i]->sw_gate[j].start,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Width
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((float*)&gb_load_config_virtual_channel[i]->sw_gate[j].width,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// Threshold
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(float)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((float*)&gb_load_config_virtual_channel[i]->sw_gate[j].threshold,sizeof(float),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

      	// View Type
      	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	      if (data_size != sizeof(int)) return ELOG(charEUT_FILE,EUT_FILE);
   	   if (fread((int*)&gb_load_config_virtual_channel[i]->sw_gate[j].view_type,sizeof(int),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
      }
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Number
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(n_encoder)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&n_encoder,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   gb_load_encoder_sign.resize(n_encoder);
   gb_load_encoder_steps_mm.resize(n_encoder);
   gb_load_encoder_scan_resolution.resize(n_encoder);
   gb_load_encoder_scan_resolution_steps.resize(n_encoder);

   // Encoder Trigger
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data_size != sizeof(gb_load_encoder_trigger)) return ELOG(charEUT_FILE,EUT_FILE);
	if (fread((int*)&gb_load_encoder_trigger,data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Sign
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_load_encoder_sign[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_encoder_sign[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Steps / mm
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_load_encoder_steps_mm[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_encoder_steps_mm[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Scan Resolution
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_load_encoder_scan_resolution[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((float*)&gb_load_encoder_scan_resolution[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   // Encoder Scan Resolution Steps
	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_iCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

   for (i=0; i<n_encoder; i++)
   {
   	if (fread((uint32*)&data_size,sizeof(uint32),1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	   if (data_size != sizeof(gb_load_encoder_scan_resolution_steps[i])) return ELOG(charEUT_FILE,EUT_FILE);
   	if (fread((int*)&gb_load_encoder_scan_resolution_steps[i],data_size,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   }

	if (fread((uint8*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCAMPO) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File End

	if (fread((char*)str,UTCFG_v1_SIZE+1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,UTCFG_v1) != 0) return ELOG(charEUT_FILE,EUT_FILE);
   if (fread((int*)&data,1,1,f) != 1) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v1_fCFG) return ELOG(charEUT_FILE,EUT_FILE);

	fgetpos(f,(fpos_t*)&new_file_position);
   fclose(f);
   f = NULL;

	if (date != NULL) memcpy(date, d, UTCFG_v1_SIZE_DATE);
//   UT_UpdateVersionConfig_v1();
}
__finally
{
   if (f != NULL) fclose(f);
}
   return new_file_position;
}

