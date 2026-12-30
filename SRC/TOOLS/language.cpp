// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <syncobjs.hpp>
#include <IniFiles.hpp>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "language.h"
#include "sys.h"

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
UnicodeString GetLanguage(void)
{
TIniFile *iniFile;
UnicodeString lang;

	iniFile = new TIniFile(ChangeFileExtension(Application->ExeName, ".ini"));
	lang = iniFile->ReadString(SEC_INI_SYS_CONFIG, INI_Language, "en");
	delete iniFile;

	return lang;
}

