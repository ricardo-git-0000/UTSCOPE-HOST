// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <io.h>
#include <cstring>
#include <fstream>
#include <iostream>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "hwdsc_config.h"
#include "hwdsc_config_v0.h"
#include "hwdsc_config_v1.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_error_code.h"
#include "log.h"
#include "hwdsc.h"
#include "fileformat.h"
#include "tad.h"
#include "hwdsc_comm.h"
#include "eth.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

TConfigData gb_cfg;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

using namespace std;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void DSC_ClearConfigData (void)
{
   gb_cfg.hw_ch.clear();
   gb_cfg.gate_enable.clear();
   gb_cfg.gate_type.clear();
   gb_cfg.hw_gb.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_UpdateConfigData_v0 (void)
{
int i, n_data, n_ch = (int)thw_ch_v0.size();

   if (n_ch <= 0) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   if (n_ch != tgate_enable_v0.size()) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   if (n_ch != tgate_type_v0.size()) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   n_data = (int)thw_ch_v0[0].size();
   for (i=1; i<n_data; i++)
   {
      if (thw_ch_v0[i].size() != n_data) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   }
   n_data = (int)tgate_enable_v0[0].size();
   for (i=1; i<n_data; i++)
   {
      if (tgate_enable_v0[i].size() != n_data) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
      if (tgate_type_v0[i].size() != n_data) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   }

// .............................................................................
   DSC_ClearConfigData();

// .............................................................................
   gb_cfg.hw_ch.resize(n_ch);
   for (i=0; i<n_ch; i++) gb_cfg.hw_ch[i] = thw_ch_v0[i];

   gb_cfg.gate_enable.resize(n_ch);
   for (i=0; i<n_ch; i++) gb_cfg.gate_enable[i] = tgate_enable_v0[i];

   gb_cfg.gate_type.resize(n_ch);
   for (i=0; i<n_ch; i++) gb_cfg.gate_type[i] = tgate_type_v0[i];

   gb_cfg.hw_gb = thw_gb_v0;

   gb_cfg.config_high_voltage_code = gb_load_config_high_voltage_code_v0;
   switch (gb_cfg.config_high_voltage_code)
   {
	case 11: gb_cfg.config_high_voltage_code = 9; break;
	case 10: gb_cfg.config_high_voltage_code = 9; break;
	case 9: gb_cfg.config_high_voltage_code = 8; break;
   }

// .............................................................................
   thw_ch_v0.clear();
   tgate_type_v0.clear();
   tgate_enable_v0.clear();
   thw_gb_v0.clear();

   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_UpdateConfigData_v1 (void)
{
int i, n_data, n_ch = (int)gb_cfg_v1.hw_ch.size();

   if (n_ch <= 0) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   if (n_ch != gb_cfg_v1.gate_enable.size()) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   if (n_ch != gb_cfg_v1.gate_type.size()) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   n_data = (int)gb_cfg_v1.hw_ch[0].size();
   for (i=1; i<n_data; i++)
   {
      if (gb_cfg_v1.hw_ch[i].size() != n_data) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   }
   n_data = (int)gb_cfg_v1.gate_enable[0].size();
   for (i=1; i<n_data; i++)
   {
      if (gb_cfg_v1.gate_enable[i].size() != n_data) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
      if (gb_cfg_v1.gate_type[i].size() != n_data) return ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   }

// .............................................................................
   DSC_ClearConfigData();

// .............................................................................
   gb_cfg.hw_ch.resize(n_ch);
   for (i=0; i<n_ch; i++) gb_cfg.hw_ch[i] = gb_cfg_v1.hw_ch[i];

   gb_cfg.gate_enable.resize(n_ch);
   for (i=0; i<n_ch; i++) gb_cfg.gate_enable[i] = gb_cfg_v1.gate_enable[i];

   gb_cfg.gate_type.resize(n_ch);
   for (i=0; i<n_ch; i++) gb_cfg.gate_type[i] = gb_cfg_v1.gate_type[i];

   gb_cfg.hw_gb = gb_cfg_v1.hw_gb;

   gb_cfg.config_high_voltage_code = gb_cfg_v1.config_high_voltage_code;
   switch (gb_cfg.config_high_voltage_code)
   {
	case 11: gb_cfg.config_high_voltage_code = 9; break;
	case 10: gb_cfg.config_high_voltage_code = 9; break;
	case 9: gb_cfg.config_high_voltage_code = 8; break;
   }

// .............................................................................
   gb_cfg_v1.hw_ch.clear();
   gb_cfg_v1.gate_enable.clear();
   gb_cfg_v1.gate_type.clear();
   gb_cfg_v1.hw_gb.clear();
   gb_cfg_v1.hw_gb.clear();

   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 DSC_LoadConfigData (fstream &f)
{
uint8 data;
uint32 data_ulong;
int i, j, n_reg, n_ch, data_int, result;
char str[255];
unsigned long n_bytes;

// _____________________________________________________________________________
// ----- DATE, TIME

   if ((result = ReadField (f, str, 255)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Config Data

   for (i=0; i<gb_cfg.hw_ch.size(); i++)
   {
      gb_cfg.hw_ch[i].clear();
      gb_cfg.gate_enable[i].clear();
      gb_cfg.gate_type[i].clear();
   }
   gb_cfg.hw_ch.clear();
   gb_cfg.gate_enable.clear();
   gb_cfg.gate_type.clear();
   gb_cfg.hw_gb.clear();

// REGISTROS HARDWARE GLOBALES

   // Número de registros hardware globales
   if ((result = ReadField (f, &n_reg)) < 0) return RLOG(result);

   // Registros globales
   for (j=0; j<n_reg; j++)
   {
      if ((result = ReadField (f, &data_ulong)) < 0) return RLOG(result);
		gb_cfg.hw_gb.push_back(data_ulong);
   }

// REGISTROS SOFTWARE GLOBALES

   // High Voltage Code
   if ((result = ReadField (f, &gb_cfg.config_high_voltage_code)) < 0) return RLOG(result);

// REGISTROS DE LOS CANALES

   // Número de canales del sistema
   if ((result = ReadField (f, &n_ch)) < 0) return RLOG(result);
   gb_cfg.hw_ch.resize(n_ch);
   gb_cfg.gate_enable.resize(n_ch);
   gb_cfg.gate_type.resize(n_ch);

	for (i=0; i<n_ch; i++)
   {
      // REGISTROS HARDWARE LOCALES DE LOS CANALES

      // Número de registros locales
      if ((result = ReadField (f, &n_reg)) < 0) return RLOG(result);

      // Registros locales
   	for (j=0; j<n_reg; j++)
      {
         if ((result = ReadField (f, &data_ulong)) < 0) return RLOG(result);
	      gb_cfg.hw_ch[i].push_back(data_ulong);
      }

      // REGISTROS SOFTWARE DE LOS CANALES

      // Número de puertas
      if ((result = ReadField (f, &n_reg)) < 0) return RLOG(result);

	   for (j=0; j<n_reg; j++)
   	{
         // Gate Enabled
         if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);
         gb_cfg.gate_enable[i].push_back(data_int);

         // Gate Type
         if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);
         gb_cfg.gate_type[i].push_back(data_int);
   	}
   }

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = HWDSC_CFG_SIZE + 1;
	memset(str, 0, n_bytes);
	if (FS_Read(f, (char*)str, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);
	if (strcmp(str,HWDSC_CFG) != 0) return ELOG(charEHW_FILE,EHW_FILE);

   n_bytes = sizeof(data);
	if (FS_Read(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);
	if (data != HWDSC_CFG_fCFG) return ELOG(charEHW_FILE,EHW_FILE);

   return FS_RDPosition(f);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 DSC_LoadConfig (char *file, int64 file_position)
{
int64 new_file_position;
int result, id_version = -1;
char data;
char str[255];
unsigned long n_bytes;

	if (file == NULL) return ELOG(charEHW_FILE,EHW_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEHW_FILE,EHW_FILE);

   fstream f(file, ios_base::in | ios_base::binary);
   if (!f.is_open()) return ELOG(charEHW_FILE, EHW_FILE);

try
{
	if (file_position > 0)
    {
        if (FS_Seek(f, file_position, FS_SeekBegin) != file_position) return ELOG(charEHW_FILE,EHW_FILE);
    }
    else if (file_position < 0)
    {
        if (FS_Seek(f, (int64)0, FS_SeekEnd) != FS_Size(f)) return ELOG(charEHW_FILE,EHW_FILE);
    }
    if ((new_file_position = DSC_LoadConfig(f, file, file_position)) < 0) return RLOG((int)new_file_position);

//// _____________________________________________________________________________
//// ----- Mark File Start
//
//   n_bytes = sizeof(data);
//	if (FS_Read(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);
//	if (data != HWDSC_CFG_iCFG) return ELOG(charEHW_FILE,EHW_FILE);
//
//   n_bytes = HWDSC_CFG_SIZE + 1;
//	memset(str, 0, n_bytes);
//	if (FS_Read(f, (char*)str, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);
//	if (strcmp(str,HWDSC_CFG) != 0) return ELOG(charEHW_FILE,EHW_FILE);
//
//// _____________________________________________________________________________
//// ----- Configuration File Version
//
//    if ((result = ReadField (f, str, 255)) < 0)
//    {
//        FS_Close(f);
//	    if ((new_file_position = DSC_LoadConfig_v1(file, &id_version, (long)file_position)) < 0)
//            return RLOG((int)new_file_position);
//    }
//
//    if (id_version == -1)
//    {
//        if (str[15] == '2')
//        {
//            if ((new_file_position = DSC_LoadConfigData(f)) < 0) return RLOG((int)file_position);
//            id_version = 2;
//        } 
//        else
//        {
//            FS_Close(f);
//            if ((new_file_position = DSC_LoadConfig_v1(file, &id_version, (long)file_position)) < 0)
//                return RLOG((int)new_file_position);
//        }
//    }
//
//   switch(id_version)
//   {
//   case 0:
//      if ((result = DSC_UpdateConfigData_v0()) < 0) return RLOG(result);
//      break;
//   case 1:
//      if ((result = DSC_UpdateConfigData_v1()) < 0) return RLOG(result);
//      break;
//   case 2: break;
//   default: return ELOG(charEHW_FILE,EHW_FILE); break;
//   }
}
__finally
{
    FS_Close(f);
}
    return new_file_position;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 DSC_LoadConfig(fstream &f, char* file, int64 file_position)
{
    int64 new_file_position;
    int result, id_version = -1;
    char data;
    char str[255];
    unsigned long n_bytes;

    // _____________________________________________________________________________
    // ----- Mark File Start

    n_bytes = sizeof(data);
    if (FS_Read(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE, EHW_FILE);
    if (data != HWDSC_CFG_iCFG) return ELOG(charEHW_FILE, EHW_FILE);

    n_bytes = HWDSC_CFG_SIZE + 1;
    memset(str, 0, n_bytes);
    if (FS_Read(f, (char*)str, n_bytes) != n_bytes) return ELOG(charEHW_FILE, EHW_FILE);
    if (strcmp(str, HWDSC_CFG) != 0) return ELOG(charEHW_FILE, EHW_FILE);

    // _____________________________________________________________________________
    // ----- Configuration File Version

    if ((result = ReadField(f, str, 255)) < 0)
    {
        FS_Close(f);
        if ((new_file_position = DSC_LoadConfig_v1(file, &id_version, (long)file_position)) < 0) return RLOG((int)new_file_position);
    }

    if (id_version == -1)
    {
        if (str[15] == '2')
        {
            if ((new_file_position = DSC_LoadConfigData(f)) < 0) return RLOG((int)file_position);
            id_version = 2;
        }
        else
        {
            FS_Close(f);
            if ((new_file_position = DSC_LoadConfig_v1(file, &id_version, (long)file_position)) < 0) return RLOG((int)new_file_position);
        }
    }
    switch (id_version)
    {
    case 0:
        if ((result = DSC_UpdateConfigData_v0()) < 0) return RLOG(result);
        break;
    case 1:
        if ((result = DSC_UpdateConfigData_v1()) < 0) return RLOG(result);
        break;
    case 2: break;
    default: return ELOG(charEHW_FILE, EHW_FILE); break;
    }
    return new_file_position;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
#if defined(_MSC_VER)
int64 DSC_SaveConfig (TFileStream ^f, int64 file_position)
#else
int64 DSC_SaveConfig (TFileStream *f, int64 file_position)
#endif
{
//TFileStream *f = NULL;
uint8 data;
uint32 data_ulong;
int i, j, n_reg, n_ch, data_int, result;
time_t fh;
char str[255];
unsigned long n_bytes;//, new_file_position;

#if defined(_MSC_VER)
   if (f == nullptr) return ELOG(charEHW_FILE,EHW_FILE);
#else
   if (f == NULL) return ELOG(charEHW_FILE,EHW_FILE);
#endif

   if (file_position >= 0)
   {
      if (FS_Seek(f, file_position, FS_SeekBegin) != file_position)
         return ELOG(charEHW_FILE,EHW_FILE);
   }
   else
   {
      if (FS_Seek(f, (int64)0, FS_SeekEnd) != FS_Size(f)) return ELOG(charEHW_FILE,EHW_FILE);
   }

// _____________________________________________________________________________
// ----- Mark File Start

   data = HWDSC_CFG_iCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);

   n_bytes = HWDSC_CFG_SIZE + 1;
	if (FS_Write(f,(char*)HWDSC_CFG, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   strcpy(str,(char*)HWDSC_CFG_VERSION);
   if ((result = WriteField (f, str, (unsigned long)strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, HWDSC_CFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

   if ((result = WriteField (f, str, (unsigned long)strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Config Data

// REGISTROS HARDWARE GLOBALES

   // Número de registros hardware globales
	n_reg = hw_gb.GetRegistersNumber();
   if ((result = WriteField (f, n_reg)) < 0) return RLOG(result);

   // Registros globales
   for (j=0; j<n_reg; j++)
   {
      data_ulong = hw_gb.GetRegister(j);
      if ((result = WriteField (f, data_ulong)) < 0) return RLOG(result);
   }

// REGISTROS SOFTWARE GLOBALES

   // High Voltage Code
   data_int = hw_gb.GetPulseAmplitudeCode();
   if ((result = WriteField (f, data_int)) < 0) return RLOG(result);

// REGISTROS DE LOS CANALES

   // Número de canales del sistema
	n_ch = (int)hw_ch.size();
   if ((result = WriteField (f, n_ch)) < 0) return RLOG(result);

	for (i=0; i<n_ch; i++)
   {
      // REGISTROS HARDWARE LOCALES DE LOS CANALES

      // Número de registros locales
   	n_reg = hw_ch[i]->GetRegistersNumber();
      if ((result = WriteField (f, n_reg)) < 0) return RLOG(result);

      // Registros locales
   	for (j=0; j<n_reg; j++)
      {
   		data_ulong = hw_ch[i]->GetRegister(j);
         if ((result = WriteField (f, data_ulong)) < 0) return RLOG(result);
      }

      // REGISTROS SOFTWARE DE LOS CANALES

      // Número de puertas
   	n_reg = DSCHW_N_GATES;
      if ((result = WriteField (f, n_reg)) < 0) return RLOG(result);

	   for (j=0; j<n_reg; j++)
   	{
         // Gate Enabled
      	data_int = hw_ch[i]->GetGateEnable(j);
         if ((result = WriteField (f, data_int)) < 0) return RLOG(result);

         // Gate Type
      	data_int = hw_ch[i]->GetGateType(j);
         if ((result = WriteField (f, data_int)) < 0) return RLOG(result);
   	}
   }

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = HWDSC_CFG_SIZE + 1;
	if (FS_Write(f,(char*)HWDSC_CFG, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);

	data = HWDSC_CFG_fCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE,EHW_FILE);

//	new_file_position = f->Position;
//}
//__finally
//{
//   if (f != NULL)
//   {
//      FlushFileBuffers((HANDLE)f);
//      delete f;
//   }
//   f = NULL;
//}
//	return new_file_position;
	return f->Position;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 DSC_SaveConfig(fstream &f, int64 file_position)
{
    uint8 data;
    uint32 data_ulong;
    int i, j, n_reg, n_ch, data_int, result;
    time_t fh;
    char str[255];
    unsigned long n_bytes;

    if (file_position >= 0)
    {
        if (FS_Seek(f, file_position, FS_SeekBegin) != file_position)
            return ELOG(charEHW_FILE, EHW_FILE);
    }
    else
    {
        if (FS_Seek(f, (int64)0, FS_SeekEnd) != FS_Size(f)) return ELOG(charEHW_FILE, EHW_FILE);
    }

    // _____________________________________________________________________________
    // ----- Mark File Start

    data = HWDSC_CFG_iCFG;
    n_bytes = sizeof(data);
    if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE, EHW_FILE);

    n_bytes = HWDSC_CFG_SIZE + 1;
    if (FS_Write(f, (char*)HWDSC_CFG, n_bytes) != n_bytes) return ELOG(charEHW_FILE, EHW_FILE);

    // _____________________________________________________________________________
    // ----- Configuration File Version

    strcpy(str, (char*)HWDSC_CFG_VERSION);
    if ((result = WriteField(f, str, (unsigned long)strlen(str) + 1)) < 0) return RLOG(result);

    // _____________________________________________________________________________
    // ----- DATE, TIME

    fh = time(NULL);
    strftime(str, HWDSC_CFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

    if ((result = WriteField(f, str, (unsigned long)strlen(str) + 1)) < 0) return RLOG(result);

    // _____________________________________________________________________________
    // ----- Config Data

    // REGISTROS HARDWARE GLOBALES

       // Número de registros hardware globales
    n_reg = hw_gb.GetRegistersNumber();
    if ((result = WriteField(f, n_reg)) < 0) return RLOG(result);

    // Registros globales
    for (j = 0; j < n_reg; j++)
    {
        data_ulong = hw_gb.GetRegister(j);
        if ((result = WriteField(f, data_ulong)) < 0) return RLOG(result);
    }

    // REGISTROS SOFTWARE GLOBALES

       // High Voltage Code
    data_int = hw_gb.GetPulseAmplitudeCode();
    if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    // REGISTROS DE LOS CANALES

       // Número de canales del sistema
    n_ch = (int)hw_ch.size();
    if ((result = WriteField(f, n_ch)) < 0) return RLOG(result);

    for (i = 0; i < n_ch; i++)
    {
        // REGISTROS HARDWARE LOCALES DE LOS CANALES

        // Número de registros locales
        n_reg = hw_ch[i]->GetRegistersNumber();
        if ((result = WriteField(f, n_reg)) < 0) return RLOG(result);

        // Registros locales
        for (j = 0; j < n_reg; j++)
        {
            data_ulong = hw_ch[i]->GetRegister(j);
            if ((result = WriteField(f, data_ulong)) < 0) return RLOG(result);
        }

        // REGISTROS SOFTWARE DE LOS CANALES

        // Número de puertas
        n_reg = DSCHW_N_GATES;
        if ((result = WriteField(f, n_reg)) < 0) return RLOG(result);

        for (j = 0; j < n_reg; j++)
        {
            // Gate Enabled
            data_int = hw_ch[i]->GetGateEnable(j);
            if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

            // Gate Type
            data_int = hw_ch[i]->GetGateType(j);
            if ((result = WriteField(f, data_int)) < 0) return RLOG(result);
        }
    }

    // _____________________________________________________________________________
    // ----- Mark File End

    n_bytes = HWDSC_CFG_SIZE + 1;
    if (FS_Write(f, (char*)HWDSC_CFG, n_bytes) != n_bytes) return ELOG(charEHW_FILE, EHW_FILE);

    data = HWDSC_CFG_fCFG;
    n_bytes = sizeof(data);
    if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEHW_FILE, EHW_FILE);

    return f.tellp();
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int UT_LoadFileConfig_EthernetLog (char *file_log)
{
int result, n_data = 0;
SOCKET tcp_socket = dsc_tcp_sd;//INVALID_SOCKET;
SOCKET udp_socket = dsc_udp_sd;//INVALID_SOCKET;
vector<unsigned short> buffer;
T_UDPData data;

//return 0;

   if ((result = open_connection (  "192.168.2.10",
                                    5001,
                                    6008,
                                    3,
                                    &tcp_socket,
                                    &udp_socket)) < 0)
      return -1;

   if ((result = tcp_send_file(file_log, tcp_socket)) < 0) return -1;

   while (n_data == 0)
   {
      if ((result = tcp_send_run(tcp_socket)) < 0) return -1;
      if ((n_data = udp_recv(tcp_socket, udp_socket, buffer)) < 0) return -1;
   }
   if ((result = udp_deco(buffer, &data)) < 0) return -1;

   udp_close(udp_socket);
   tcp_close(tcp_socket);

   return 0;
}

