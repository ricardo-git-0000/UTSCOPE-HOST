// -----------------------------------------------------------------------------
/**
 @file ctgc_hw.cpp

 @brief Este archivo contiene la implementación de las funciones de conversión de datos de la curva TGC.

 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_tgc_sw.h"
#include "c_tgc_sw_config.h"
#include "tgc_error_code.h"
#include "log.h"
#include "utils.h"

using namespace std;

// _____________________________________________________________________________
// ------ CTGC_SW class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_SW::CopyConfig (CTGC_SW *tgc)
{
int result;

   if (tgc == NULL) return ELOG(charETGC_Parameter, ETGC_Parameter);

   enabled_ = tgc->enabled_;
//   hw_offset_db_gain_ = tgc->hw_offset_db_gain_;
//   hw_offset_lin_gain_ = tgc->hw_offset_lin_gain_;
   if ((result = CTGC::CopyConfig((CTGC *)tgc)) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_SW::SetConfig (void)
{
int result;

   if (load_cfg_.config_update)
   {
      load_cfg_.config_update = false;
      if ((result = CTGC::SetConfig()) < 0) return RLOG(result);
      enabled_ = load_cfg_.enabled;
//      hw_offset_db_gain_ = load_cfg_.hw_offset_db_gain;
//      hw_offset_lin_gain_ = load_cfg_.hw_offset_lin_gain;
   }
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_SW::DecoFileVersion (   AnsiString version_file,
                                 unsigned short *field_1,
                                 unsigned short *field_2,
                                 unsigned short *field_3,
                                 unsigned short *field_4)
{
int idx;
AnsiString str;
#if defined(_MSC_VER)
int n_data = (int)version_file.length();

   for (str="", idx=1; idx<=n_data && version_file[idx] != '-'; idx++);

   for (str="", idx=1; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_1 != NULL && str != "") *field_1 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_2 != NULL && str != "") *field_2 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_3 != NULL && str != "") *field_3 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_4 != NULL && str != "") *field_4 = atoi(str.c_str());
#else
int n_data = version_file.Length();

   for (str="", idx=1; idx<=n_data && version_file[idx] != '-'; idx++);

   for (str="", idx=1; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_1 != NULL && str != "") *field_1 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_2 != NULL && str != "") *field_2 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_3 != NULL && str != "") *field_3 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_4 != NULL && str != "") *field_4 = atoi(str.c_str());
#endif
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_SW::LoadFileConfig (fstream &f)
{
int result;
unsigned short field_1, field_2, field_3, field_4;
AnsiString version_file;

   load_cfg_.config_update = false;

// _____________________________________________________________________________
// ----- File Version

   if ((result = ReadField (f, &version_file)) < 0) return (long)ELOG(charETGC_File,ETGC_File);
   if ((result = DecoFileVersion (version_file, &field_1, &field_2, &field_3, &field_4)) < 0)
      return (long)RLOG(result);
   if (field_1 == 0 && field_2 == 0 && field_3 == 0 && field_4 == 1)
	{
      if ((result = LoadConfigData(f)) < 0) return RLOG(result);
	}
	else return ETGC_File;
   load_cfg_.config_update = true;
   if ((result = SetConfig()) < 0) return RLOG(result);
	return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC_SW::LoadConfigData (fstream &f)
{
int result;

// _____________________________________________________________________________
// ----- TGC HW SITAU Config

   // TGC Enabled
   if ((result = ReadField (f, &load_cfg_.enabled)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC HW Gain (dB)
   if ((result = ReadField (f, &load_cfg_.hw_offset_db_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC HW Gain (Linear)
   if ((result = ReadField (f, &load_cfg_.hw_offset_lin_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   if ((result = CTGC::LoadFileConfig(f)) < 0) return RLOG(result);

   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
#if defined(_MSC_VER)
int CTGC_SW::SaveFileConfig_v0 (TFileStream ^f)
#else
int CTGC_SW::SaveFileConfig (TFileStream *f)
#endif
{
int result;

#if defined(_MSC_VER)
   if (f == nullptr) return ELOG(charETGC_File,ETGC_File);
#else
   if (f == NULL) return ELOG(charETGC_File,ETGC_File);
#endif

// _____________________________________________________________________________
// ----- File Version

   if ((result = WriteField (f, AnsiString(SWTGCCFG_VERSION))) < 0) return ELOG(charETGC_File,ETGC_File);

// _____________________________________________________________________________
// ----- TGC HW SITAU Config

   // TGC Enabled
   if ((result = WriteField (f, enabled_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC HW Gain (dB)
   if ((result = WriteField (f, hw_offset_db_gain_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC HW Gain (Linear)
   if ((result = WriteField (f, hw_offset_lin_gain_)) < 0) return ELOG(charETGC_File,ETGC_File);

   if ((result = CTGC::SaveFileConfig_v0(f)) < 0) return RLOG(result);

   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
#if defined(_MSC_VER)
int CTGC_SW::SaveFileConfig(fstream &f)
#else
int CTGC_SW::SaveFileConfig(TFileStream* f)
#endif
{
    int result;


    // _____________________________________________________________________________
    // ----- File Version

    if ((result = WriteField(f, AnsiString(SWTGCCFG_VERSION))) < 0) return ELOG(charETGC_File, ETGC_File);

    // _____________________________________________________________________________
    // ----- TGC HW SITAU Config

       // TGC Enabled
    if ((result = WriteField(f, enabled_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC HW Gain (dB)
    if ((result = WriteField(f, hw_offset_db_gain_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC HW Gain (Linear)
    if ((result = WriteField(f, hw_offset_lin_gain_)) < 0) return ELOG(charETGC_File, ETGC_File);

    if ((result = CTGC::SaveFileConfig(f)) < 0) return RLOG(result);

    return ETGC_NONE;
}
