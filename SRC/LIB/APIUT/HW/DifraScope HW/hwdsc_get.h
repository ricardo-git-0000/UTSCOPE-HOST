#ifndef hw_getH
#define hw_getH

#include <vector>

using namespace std;

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ P R O T O T I P O S   D E   F U N C I O N E S -----------------
// ======================================================================

int  ST_GetFocalLawMaterialEntranceV (vector<float> &xe, vector<float> &ze, vector<float> &angle);

//RCO_BLIN (48 Bases)
int ST_GetBarridoLineal(int *bLin);

//RCO_TEST (48 Módulos)
//int ST_GetSignalTest(int *test);

float ST_GetOffsetSample (void);

//-------------------------------
//-------------------------------
float ST_GetAdqIniTiempo(void);
//-------------------------------
float ST_GetAdqFinTiempo(void);
//-------------------------------

//-------------------------------
float ST_GetDistanciaAdq(void);
//-------------------------------
float ST_GetTiempoEntreMuestras(void);
//-------------------------------
//-------------------------------

//-------------------------------
int ST_GetFocDinActiv(void);
//-------------------------------
//-------------------------------

unsigned long ST_GetFirmwareSize (char *path);
unsigned long ST_GetAscanDataNumberHW (void);
int ST_GetPulseAmplitude (int data, unsigned short *np);
float ST_GetMWedgeVelocity (int data);
float ST_GetMWedgeHeight (int data);
int ST_GetThrPosGate (int nGate);

int ST_GetCodeToPulseAmplitude (int data);

int ST_GetEncoderCalibration (int data);

int   ST_GetCATGain (float* CATG);
int   ST_GetCATTime (float* CATT);

int   ST_GetCATRange (void);

unsigned short  ST_GetTimeStampTimerFactor (void);

int ST_GetUpdateInterpolate(void);

float ST_GetDistanciaEntreMuestras(void);
int   ST_GetScanError (void);
int   ST_GetScanActive (void);
int ST_GetPulseAmplitudeFactor (void);
int   ST_GetHWGateCtrlBits(int idPuerta, int* liga, int* mxmn, int* wpos, int* hwin, int* liga_gate, int* flk);

unsigned short ST_GetDownSamplingFactor (void);

//AnsiString ST_GetEncConnector(int encId);

int ST_GetStartElement (	vector<unsigned short> &emission_start_element,
									vector<unsigned short> &reception_start_element,
                           vector<unsigned short> &start_element);

int ST_GetEmissionStartElement (vector<unsigned short> &emission_start_element);

int ST_GetDDFSharedLines (void);

int ST_GetScanReceptionStartElement (void);
int ST_GetScanEmissionStartElement (void);
int ST_GetScanReceptionAperture (void);
int ST_GetScanEmissionAperture (void);

int DSC_UpdateVersion(void);

#endif
