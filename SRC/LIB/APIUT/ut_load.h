#ifndef ut_loadH
#define ut_loadH

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================


// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================


// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

int UT_LoadUTVirtualChannels(void);
int UT_LoadHWVirtualChannels(void);
int UT_UpdateScanData2 ( int ch,
                        unsigned int *progress_auxiliar=NULL,
                        unsigned int *progress_trigger=NULL,
                        char *progress_status=NULL,
                        int *signal_end=NULL);
CPtr *UT_Load_ScanData (long index_aux, int ch);
int UT_LoadTXRXVirtualChannel (int tx, int rx, int pe_tr, int ch);
int UT_LoadGain (float data, int ch);
int UT_LoadAcquisition (char *file_name, bool load_config=true);

#endif
