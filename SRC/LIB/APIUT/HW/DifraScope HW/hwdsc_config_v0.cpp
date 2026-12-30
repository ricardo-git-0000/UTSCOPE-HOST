// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

//#include "hwdsc_config.h"
#include "hwdsc_config_v0.h"
#include "fileformat.h"
//#include "hwdsc_config.h"
#include "hwdsc_error_code.h"
#include "log.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

vector<vector<uint32> > thw_ch_v0;
vector<uint32> thw_gb_v0;
vector<vector<int> > tgate_enable_v0;
vector<vector<int> > tgate_type_v0;
int gb_load_config_high_voltage_code_v0;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

using namespace std;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_LoadConfig_ChannelsReg_v0 (FILE *f)
{
uint8 data;
uint32 data_ulong, r;
int i, j, n_reg, data_int, n_ch;

	if (f == NULL) return ELOG(charEHW_FILE,EHW_FILE);

   if (fread((uint8*)&data,1,1,f) != 1) {fclose(f); return EHW_FILE;}
   if (data != HWDSC_CFG_v0_iCAMPO) {fclose(f); return EHW_FILE;}

   for (i=0; i<thw_ch_v0.size(); i++) thw_ch_v0[i].clear();
   thw_ch_v0.clear();
   thw_gb_v0.clear();

// REGISTROS HARDWARE DE LOS CANALES
   // Numero de canales
	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) {fclose(f); return EHW_FILE;}
   if (data_ulong != sizeof(int)) {fclose(f); return EHW_FILE;}
	if (fread((uint32*)&n_ch,sizeof(uint32),1,f) != 1) {fclose(f); return EHW_FILE;}

	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) {fclose(f); return EHW_FILE;}
   if (data_ulong != sizeof(uint32)) {fclose(f); return EHW_FILE;}

   thw_ch_v0.resize(n_ch);
//   n_reg = hw_ch[0]->GetRegistersNumber();
   n_reg = HWDSC_CFG_v0_N_CH_REG;
	for (i=0; i<n_ch; i++)
   {
		for (j=0; j<n_reg; j++)
   	{
   		if (fread((uint32*)&r,sizeof(uint32),1,f) != 1) {fclose(f); return EHW_FILE;}
	      thw_ch_v0[i].push_back(r);
      }
   }

// REGISTROS HARDWARE GLOBALES
//   n_reg = hw_gb.GetRegistersNumber();
   n_reg = HWDSC_CFG_v0_N_GB_REG;
   for (j=0; j<n_reg; j++)
   {
      if (fread((uint32*)&r,sizeof(uint32),1,f) != 1) {fclose(f); return EHW_FILE;}
		thw_gb_v0.push_back(r);
   }

// REGISTROS SOFTWARE DE LOS CANALES
	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) {fclose(f); return EHW_FILE;}
   if (data_ulong != sizeof(int)) {fclose(f); return EHW_FILE;}
   tgate_enable_v0.resize(n_ch);
   tgate_type_v0.resize(n_ch);
	for (i=0; i<n_ch; i++)
	{
      tgate_enable_v0[i].clear();
      tgate_type_v0[i].clear();
      for (j=0; j<DSCHW_N_GATES_v0; j++)
      {
//         if (fread((int*)&tgate_enable[i],sizeof(int),1,f) != 1) {fclose(f); return EHW_FILE;}
//         if (fread((int*)&tgate_type[i],sizeof(int),1,f) != 1) {fclose(f); return EHW_FILE;}
         if (fread((int*)&data_int,sizeof(int),1,f) != 1) {fclose(f); return EHW_FILE;}
         tgate_enable_v0[i].push_back(data_int);
         if (fread((int*)&data_int,sizeof(int),1,f) != 1) {fclose(f); return EHW_FILE;}
         tgate_type_v0[i].push_back(data_int);
      }
   }

// REGISTROS SOFTWARE GLOBALES

   // High Voltage Code
	if (fread((uint32*)&data_ulong,sizeof(uint32),1,f) != 1) {fclose(f); return EHW_FILE;}
   if (data_ulong != sizeof(int)) {fclose(f); return EHW_FILE;}
   if (fread((int*)&gb_load_config_high_voltage_code_v0,sizeof(int),1,f) != 1) {fclose(f); return EHW_FILE;}

   if (fread((uint8*)&data,1,1,f) != 1) {fclose(f); return EHW_FILE;}
	if (data != HWDSC_CFG_v0_fCAMPO) {fclose(f); return EHW_FILE;}

	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int UpdateVersionConfig_v0 (void)
//{
//int i, j, n_data, n_ch = thw_ch_v0.size();
//
//   if (n_ch <= 0) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
////   if (n_ch != thw_gb_v0.size()) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
//   if (n_ch != tgate_enable_v0.size()) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
//   if (n_ch != tgate_type_v0.size()) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
//
//   n_data = thw_ch_v0[0].size();
//   gb_cfg.hw_ch.resize(n_ch);
//	for (i=0; i<n_ch; i++)
//   {
//      if (n_data != thw_ch_v0[i].size())
//         return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
//      gb_cfg.hw_ch[i].resize(n_data);
//   	for (j=0; j<n_data; j++)
//         gb_cfg.hw_ch[i][j] = thw_ch_v0[i][j];
//   }
//
//   n_data = thw_gb_v0.size();
//	gb_cfg.hw_gb.resize(n_data);
//   for (i=0; i<n_data; i++)
//      gb_cfg.hw_gb[i] = thw_gb_v0[i];
//
//   n_data = tgate_enable_v0[0].size();
//   gb_cfg.gate_enable.resize(n_ch);
//	for (i=0; i<n_ch; i++)
//   {
//      if (n_data != tgate_enable_v0[i].size())
//         return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
//      gb_cfg.gate_enable[i].resize(n_data);
//   	for (j=0; j<n_data; j++)
//         gb_cfg.gate_enable[i][j] = tgate_enable_v0[i][j];
//   }
//
//   n_data = tgate_type_v0[0].size();
//   gb_cfg.gate_type.resize(n_ch);
//	for (i=0; i<n_ch; i++)
//   {
//      if (n_data != tgate_type_v0[i].size())
//         return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
//      gb_cfg.gate_type[i].resize(n_data);
//   	for (j=0; j<n_data; j++)
//         gb_cfg.gate_type[i][j] = tgate_type_v0[i][j];
//   }
//
//   gb_cfg.config_high_voltage_code = gb_load_config_high_voltage_code_v0;
//
//	return EHW_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadConfig_v0 (char *file, char *date, long filepos)
{
FILE *f = NULL;
uint8 data;
//char d[HWDSC_CFG_v0_SIZE_DATE];
char str[HWDSC_CFG_v0_SIZE+1];
//uint32 data_ulong;
long result;
long pos;

	fill(str,&str[HWDSC_CFG_v0_SIZE+1],0);

	if (file == NULL) return ELOG(charEHW_FILE,EHW_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEHW_FILE,EHW_FILE);
   if ((f = fopen(file,"rb")) == NULL) return ELOG(charEHW_FILE,EHW_FILE);

   if (filepos >= 0)
   {
      if (fseek(f, filepos, SEEK_SET) != 0) return ELOG(charEHW_FILE,EHW_FILE);
   }
   else
   {
      if (fseek(f, 0, SEEK_END) != 0) return ELOG(charEHW_FILE,EHW_FILE);
   }

// Inicio de configuracion
	if (fread((uint8*)&data,1,1,f) != 1) {fclose(f); return EHW_FILE;}
   if (data != HWDSC_CFG_v0_iCFG) {fclose(f); return EHW_FILE;}
   if (fread((char*)str,HWDSC_CFG_v0_SIZE,1,f) != 1) {fclose(f); return EHW_FILE;}
   if (strcmp(str,HWDSC_CFG_v0) != 0) {fclose(f); return EHW_FILE;}

	if ((result = HW_LoadConfig_ChannelsReg_v0(f)) < 0) return (int)RLOG((int)result);

// Fin de configuracion
	if (fread((uint8*)&data,1,1,f) != 1) {fclose(f); return EHW_FILE;}
	if (data != HWDSC_CFG_v0_fCFG) {fclose(f); return EHW_FILE;}
	if (fread((char*)str,HWDSC_CFG_v0_SIZE,1,f) != 1) {fclose(f); return EHW_FILE;}
	if (strcmp(str,HWDSC_CFG_v0) != 0) {fclose(f); return EHW_FILE;}

	fgetpos(f,(fpos_t*)&pos);
	fclose(f);

	//if (date != NULL) memcpy(date, d, HWDSC_CFG_v0_SIZE_DATE);

//	if ((result = UpdateVersionConfig_v0())< 0) return RLOG(result);

	return pos;
}

