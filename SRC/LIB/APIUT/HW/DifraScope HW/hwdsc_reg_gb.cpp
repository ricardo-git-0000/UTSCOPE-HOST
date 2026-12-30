// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <stdlib.h>
//#include <winsock2.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "hwdsc_reg_gb.h"
#include "hwdsc_error_code.h"
#include "hwdsc_reg.h"
#include "hwdsc.h"
#include "log.h"
#include "hwdsc_comm.h"
#include "ut_calc.h"
#include "cfg_hw.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

CGlobal hw_gb;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

// _____________________________________________________________________________
// ------ R E G I S T R O S   G L O B A L E S
// =============================================================================

// =============================================================================
// (Dir: 0) (RD/WR) CTRL:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CCTRL::CCTRL(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::E (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_E || data > MAX_rgCTRL_E)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.E = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::PRG (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_PRG || data > MAX_rgCTRL_PRG)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.PRG = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::BRK (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_BRK || data > MAX_rgCTRL_BRK)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.BRK = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::HV (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_HV || data > MAX_rgCTRL_HV)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.HV = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
//int32 CCTRL::V12 (uint32 data)
//{
//uint32 backup = reg.REG;
//
//	if (data < MIN_rgCTRL_V12 || data > MAX_rgCTRL_V12)
//   	return ELOG(charEHW_RANGO, EHW_RANGO);
//
//   reg.BIT.V12 = data;
//   if (reg.REG != backup) _update = 1;
//   return EHW_NONE;
//}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::INT (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_INT || data > MAX_rgCTRL_INT)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.INT = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::TST (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_TST || data > MAX_rgCTRL_TST)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TST = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::PULE (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_PULE || data > MAX_rgCTRL_PULE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.PULE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::LED (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_LED || data > MAX_rgCTRL_LED)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.LED = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::INC_HV (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_INC_HV || data > MAX_rgCTRL_INC_HV)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.INC_HV = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::UP_HV (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_UP_HV || data > MAX_rgCTRL_UP_HV)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.UP_HV = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::CSN (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_CSN || data > MAX_rgCTRL_CSN)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.CSN = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::SW_TRIG (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_SW_TRIG || data > MAX_rgCTRL_SW_TRIG)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.SW_TRIG = data;
   if (reg.REG != backup && data == 1) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::RST_FIFOS (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_RST_FIFOS || data > MAX_rgCTRL_RST_FIFOS)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.RST_FIFOS = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::ERC(uint32 data)
{
   uint32 backup = reg.REG;

   if (data < MIN_rgCTRL_ERC || data > MAX_rgCTRL_ERC)
      return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ERC = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::ALRM(uint32 data)
{
	uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_ALRM || data > MAX_rgCTRL_ALRM)
		return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.ALRM = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::EDA(uint32 data)
{
	uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_EDA || data > MAX_rgCTRL_EDA)
		return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.EDA = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CCTRL::ETM(uint32 data)
{
	uint32 backup = reg.REG;

	if (data < MIN_rgCTRL_ETM || data > MAX_rgCTRL_ETM)
		return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.ETM = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}

// =============================================================================
// (Dir: 2) (RD/WR) TRIG_STAT_REG:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CTRIG_STAT::CTRIG_STAT(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::FSM_STAT (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_FSM_STAT || data > MAX_rgTRIG_STAT_FSM_STAT)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.FSM_STAT = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::FSM_STAT_ERROR (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_FSM_STAT_ERROR || data > MAX_rgTRIG_STAT_FSM_STAT_ERROR)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.FSM_STAT_ERROR = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::TNAEF__CTE (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_TNAEF__CTE || data > MAX_rgTRIG_STAT_TNAEF__CTE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TNAEF__CTE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::TPEF__CTEG (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_TPEF__CTEG || data > MAX_rgTRIG_STAT_TPEF__CTEG)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TPEF__CTEG = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::TCE (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_TCE || data > MAX_rgTRIG_STAT_TCE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TCE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::ADC (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_ADC || data > MAX_rgTRIG_STAT_ADC)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ADC = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::ECE (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_ECE || data > MAX_rgTRIG_STAT_ECE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ECE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::HCE (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_HCE || data > MAX_rgTRIG_STAT_HCE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.HCE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::CR (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_CR || data > MAX_rgTRIG_STAT_CR)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.CR = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::PR (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_PR || data > MAX_rgTRIG_STAT_PR)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.PR = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::PD (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_PD || data > MAX_rgTRIG_STAT_PD)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.PD = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::CURRENT_PROG__SET_PROG (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_CURRENT_PROG__SET_PROG || data > MAX_rgTRIG_STAT_CURRENT_PROG__SET_PROG)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.CURRENT_PROG__SET_PROG = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIG_STAT::SPV (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIG_STAT_SPV || data > MAX_rgTRIG_STAT_SPV)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.SPV = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 3) (RD/WR) ACQ_CTRL:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CACQ_CTRL_GB::CACQ_CTRL_GB(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CACQ_CTRL_GB::DECIMATE_FACTOR (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgACQ_CTRL_GB_DECIMATE_FACTOR || data > MAX_rgACQ_CTRL_GB_DECIMATE_FACTOR)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.DECIMATE_FACTOR = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CACQ_CTRL_GB::SCAN_LENGTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgACQ_CTRL_GB_SCAN_LENGTH || data > MAX_rgACQ_CTRL_GB_SCAN_LENGTH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.SCAN_LENGTH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 5) (RD/WR) TRIGGER_CTRL:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CTRIGGER_CTRL::CTRIGGER_CTRL(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIGGER_CTRL::TRIGGER_PERIOD (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIGGER_CTRL_TRIGGER_PERIOD || data > MAX_rgTRIGGER_CTRL_TRIGGER_PERIOD)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TRIGGER_PERIOD = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CTRIGGER_CTRL::TRIG_SRC (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgTRIGGER_CTRL_TRIG_SRC || data > MAX_rgTRIGGER_CTRL_TRIG_SRC)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TRIG_SRC = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 12) (RD/WR) INDEX_X_REG:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CINDEX_X_REG::CINDEX_X_REG(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CINDEX_X_REG::CIX(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgINDEX_X_REG_CIX || data > MAX_rgINDEX_X_REG_CIX)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.CIX = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 13) (RD/WR) INDEX_Y_REG:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CINDEX_Y_REG::CINDEX_Y_REG(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CINDEX_Y_REG::CIY(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgINDEX_Y_REG_CIY || data > MAX_rgINDEX_Y_REG_CIY)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.CIY = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 13) (RD/WR) INDEX_Y_REG:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CDA::CDA(uint16 address)
{
	reg.REG = 0;
	_update = 1;
	this->_cmd = PROTOCOL_CMD_WR;
	this->_num_data = sizeof(reg.REG);
	this->_address = address;
	this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CDA::SPI_DATA(uint32 data)
{
	uint32 backup = reg.REG;

	if (data < MIN_rgDA_SPI_DATA || data > MAX_rgDA_SPI_DATA) return ELOG(charEHW_RANGO, EHW_RANGO);
	reg.BIT.SPI_DATA = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CDA::SPV(uint32 data)
{
	uint32 backup = reg.REG;

	if (data < MIN_rgDA_SPV || data > MAX_rgDA_SPV) return ELOG(charEHW_RANGO, EHW_RANGO);
	reg.BIT.SPV = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CDA::SPB(uint32 data)
{
	uint32 backup = reg.REG;

	if (data < MIN_rgDA_SPB || data > MAX_rgDA_SPB) return ELOG(charEHW_RANGO, EHW_RANGO);
	reg.BIT.SPB = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CDA::SPR(uint32 data)
{
	uint32 backup = reg.REG;

	if (data < MIN_rgDA_SPR || data > MAX_rgDA_SPR) return ELOG(charEHW_RANGO, EHW_RANGO);
	reg.BIT.SPR = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CDA::SPE(uint32 data)
{
	uint32 backup = reg.REG;

	if (data < MIN_rgDA_SPE || data > MAX_rgDA_SPE) return ELOG(charEHW_RANGO, EHW_RANGO);
	reg.BIT.SPE = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CDA::EDA(uint32 data)
{
	uint32 backup = reg.REG;

	if (data < MIN_rgDA_EDA || data > MAX_rgDA_EDA) return ELOG(charEHW_RANGO, EHW_RANGO);
	reg.BIT.EDA = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}

// =============================================================================
// (Dir: 24) (RD/WR) ENC_X_TRIG:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CENC_X_TRIG::CENC_X_TRIG(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_X_TRIG::TRIG_STEPS_X(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_X_TRIG_TRIG_STEPS_X || data > MAX_rgENC_X_TRIG_TRIG_STEPS_X)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TRIG_STEPS_X = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_X_TRIG::EXE(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_X_TRIG_EXE || data > MAX_rgENC_X_TRIG_EXE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.EXE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_X_TRIG::TXE(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_X_TRIG_TXE || data > MAX_rgENC_X_TRIG_TXE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TXE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 25) (RD/WR) ENC_X_POS:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CENC_X_POS::CENC_X_POS(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_X_POS::POS_X(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_X_POS_POS_X || data > MAX_rgENC_X_POS_POS_X)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.POS_X = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_X_POS::CPX(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_X_POS_CPX || data > MAX_rgENC_X_POS_CPX)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.CPX = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 26) (RD/WR) ENC_Y_TRIG:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CENC_Y_TRIG::CENC_Y_TRIG(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_Y_TRIG::TRIG_STEPS_Y(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_Y_TRIG_TRIG_STEPS_Y || data > MAX_rgENC_Y_TRIG_TRIG_STEPS_Y)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TRIG_STEPS_Y = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_Y_TRIG::EYE(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_Y_TRIG_EYE || data > MAX_rgENC_Y_TRIG_EYE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.EYE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_Y_TRIG::TYE(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_Y_TRIG_TYE || data > MAX_rgENC_Y_TRIG_TYE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TYE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 27) (RD/WR) ENC_Y_POS:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CENC_Y_POS::CENC_Y_POS(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_Y_POS::POS_Y(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_Y_POS_POS_Y || data > MAX_rgENC_Y_POS_POS_Y)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.POS_Y = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_Y_POS::CPY(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_Y_POS_CPY || data > MAX_rgENC_Y_POS_CPY)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.CPY = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 28) (RD/WR) SW_HW_VER:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CSW_HW_VER::CSW_HW_VER(uint16 address)
{
	reg.REG = 0;
   _update = 0;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
   this->update_hw = false;
   this->update_sw = false;
}
/* .............................................................................
   .......................................................................... */
void CSW_HW_VER::SW (uint32 data)
{
   reg.BIT.SW.REG = (uint16)data;
   update_sw = true;
}
/* .............................................................................
   .......................................................................... */
void CSW_HW_VER::HW (uint32 data)
{
   reg.BIT.HW.REG = (uint16)data;
   update_hw = true;
}

// =============================================================================
// (Dir: 29) (RD/WR) PULSER_DEADTIME:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CPULSER_DEADTIME::CPULSER_DEADTIME(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CPULSER_DEADTIME::PDT(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgPULSER_DEADTIME_PDT || data > MAX_rgPULSER_DEADTIME_PDT) return ELOG(charEHW_RANGO, EHW_RANGO);
   reg.BIT.PDT = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 30) (RD/WR) ENC_XY_EXTRA:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CENC_XY_EXTRA::CENC_XY_EXTRA(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_XY_EXTRA::ADD_REV_X(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_XY_EXTRA_ADD_REV || data > MAX_rgENC_XY_EXTRA_ADD_REV)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ADD_REV_X = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CENC_XY_EXTRA::ADD_REV_Y(uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgENC_XY_EXTRA_ADD_REV || data > MAX_rgENC_XY_EXTRA_ADD_REV)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ADD_REV_Y = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// _____________________________________________________________________________
// ------ D I F R A S C O P E
// =============================================================================
CGlobal::CGlobal()
{
	encoderStep.updated = false;
	encoderStep.index_sel = 0;
	encoderStep.encoder_sel = 0;
	encoderStep.index_offset = 0;
	encoderStep.index_interval = 0;
	encoderStep.reset_encoder_enabled = 0;
	encoderStep.table.updated = false;
	encoderStep.table.n_data = 0;

	high_voltage_update = 1;

	ptr_register.clear();

   // Global register 0
	CTRL = new CCTRL(DSC_ad_CTRL);
   CTRL->E (MIN_rgCTRL_E);
   CTRL->PRG (MIN_rgCTRL_PRG);
   CTRL->BRK (MIN_rgCTRL_BRK);
   CTRL->HV (MIN_rgCTRL_HV);
   //CTRL->V12 (MIN_rgCTRL_V12);
   CTRL->INT (RST_CTRL_INT);
   CTRL->TST (MIN_rgCTRL_TST);
   CTRL->PULE (MIN_rgCTRL_PULE);
   CTRL->LED (MIN_rgCTRL_LED);
   CTRL->INC_HV (MIN_rgCTRL_INC_HV);
   CTRL->UP_HV (MIN_rgCTRL_UP_HV);
   CTRL->CSN (MIN_rgCTRL_CSN);
   CTRL->SW_TRIG (MIN_rgCTRL_SW_TRIG);
   CTRL->RST_FIFOS (MIN_rgCTRL_RST_FIFOS);
   CTRL->ETM(MIN_rgCTRL_ETM);
   ptr_register.push_back (CTRL->GetPtrRegister());

   // Global register 1
	TRIG_STAT = new CTRIG_STAT(DSC_ad_TRIG_STAT);
	TRIG_STAT->FSM_STAT (MIN_rgTRIG_STAT_FSM_STAT);
	TRIG_STAT->FSM_STAT_ERROR (MIN_rgTRIG_STAT_FSM_STAT_ERROR);
	TRIG_STAT->TNAEF__CTE (MIN_rgTRIG_STAT_TNAEF__CTE);
	TRIG_STAT->TPEF__CTEG (MIN_rgTRIG_STAT_TPEF__CTEG);
	TRIG_STAT->TCE (MIN_rgTRIG_STAT_TCE);
	TRIG_STAT->ADC (MIN_rgTRIG_STAT_ADC);
	TRIG_STAT->ECE (MIN_rgTRIG_STAT_ECE);
	TRIG_STAT->HCE (MIN_rgTRIG_STAT_HCE);
	TRIG_STAT->CR (MIN_rgTRIG_STAT_CR);
	TRIG_STAT->PR (MIN_rgTRIG_STAT_PR);
	TRIG_STAT->PD (MIN_rgTRIG_STAT_PD);
	TRIG_STAT->CURRENT_PROG__SET_PROG (MIN_rgTRIG_STAT_CURRENT_PROG__SET_PROG);
	TRIG_STAT->SPV (MIN_rgTRIG_STAT_SPV);
   ptr_register.push_back (TRIG_STAT->GetPtrRegister());

   // Global register 2
	TRIGGER_CTRL = new CTRIGGER_CTRL(DSC_ad_TRIGGER_CTRL);
	TRIGGER_CTRL->TRIGGER_PERIOD (MIN_rgTRIGGER_CTRL_TRIGGER_PERIOD);
	TRIGGER_CTRL->TRIG_SRC (MIN_rgTRIGGER_CTRL_TRIG_SRC);
   ptr_register.push_back (TRIGGER_CTRL->GetPtrRegister());

   // Global register 3
	ENC_X_TRIG = new CENC_X_TRIG(DSC_ad_ENC_X_TRIG);
	ENC_X_TRIG->TRIG_STEPS_X (MIN_rgENC_X_TRIG_TRIG_STEPS_X);
	ENC_X_TRIG->EXE (MIN_rgENC_X_TRIG_EXE);
	ENC_X_TRIG->TXE (MIN_rgENC_X_TRIG_TXE);
   ptr_register.push_back (ENC_X_TRIG->GetPtrRegister());

   // Global register 4
	ENC_X_POS = new CENC_X_POS(DSC_ad_ENC_X_POS);
	ENC_X_POS->POS_X (MIN_rgENC_X_POS_POS_X);
	ENC_X_POS->CPX (MIN_rgENC_X_POS_CPX);
   ptr_register.push_back (ENC_X_POS->GetPtrRegister());

   // Global register 5
	ENC_Y_TRIG = new CENC_Y_TRIG(DSC_ad_ENC_Y_TRIG);
	ENC_Y_TRIG->TRIG_STEPS_Y (MIN_rgENC_Y_TRIG_TRIG_STEPS_Y);
	ENC_Y_TRIG->EYE (MIN_rgENC_Y_TRIG_EYE);
	ENC_Y_TRIG->TYE (MIN_rgENC_Y_TRIG_TYE);
   ptr_register.push_back (ENC_Y_TRIG->GetPtrRegister());

   // Global register 6
	ENC_Y_POS = new CENC_Y_POS(DSC_ad_ENC_Y_POS);
	ENC_Y_POS->POS_Y (MIN_rgENC_Y_POS_POS_Y);
	ENC_Y_POS->CPY (MIN_rgENC_Y_POS_CPY);
   ptr_register.push_back (ENC_Y_POS->GetPtrRegister());

   // Global register 7
	SW_HW_VER = new CSW_HW_VER(DSC_ad_SW_HW_VER);
   ptr_register.push_back (SW_HW_VER->GetPtrRegister());

   // Global register 8
	PULSER_DEADTIME = new CPULSER_DEADTIME(DSC_ad_PULSER_DEADTIME);
	PULSER_DEADTIME->PDT (MAX_rgPULSER_DEADTIME_PDT);
   ptr_register.push_back (PULSER_DEADTIME->GetPtrRegister());

   // Global register 9
	ENC_XY_EXTRA = new CENC_XY_EXTRA(DSC_ad_ENC_XY_EXTRA);
	ENC_XY_EXTRA->ADD_REV_X (MIN_rgENC_XY_EXTRA_ADD_REV);
	ENC_XY_EXTRA->ADD_REV_Y (MIN_rgENC_XY_EXTRA_ADD_REV);
   ptr_register.push_back (ENC_XY_EXTRA->GetPtrRegister());

   // Global register 10
	INDEX_X_REG = new CINDEX_X_REG(DSC_ad_INDEX_X_REG);
	INDEX_X_REG->CIX (MIN_rgINDEX_X_REG_CIX);
   ptr_register.push_back (INDEX_X_REG->GetPtrRegister());

   // Global register 11
	INDEX_Y_REG = new CINDEX_Y_REG(DSC_ad_INDEX_Y_REG);
	INDEX_Y_REG->CIY (MIN_rgINDEX_Y_REG_CIY);
   ptr_register.push_back (INDEX_Y_REG->GetPtrRegister());

   // Global register 12
   DA = new CDA(DSC_ad_DA);
   DA->SPI_DATA(MIN_rgDA_SPI_DATA);
   DA->SPV(MIN_rgDA_SPV);
   DA->SPB(MIN_rgDA_SPB);
   DA->SPR(MIN_rgDA_SPR);
   DA->SPE(MIN_rgDA_SPE);
   DA->EDA(MIN_rgDA_EDA);
   ptr_register.push_back(DA->GetPtrRegister());

   LoadDefaultConfig();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CGlobal::~CGlobal()
{
	delete CTRL;
	delete TRIG_STAT;
	delete TRIGGER_CTRL;
	delete ENC_X_TRIG;
	delete ENC_X_POS;
	delete ENC_Y_TRIG;
	delete ENC_Y_POS;
	delete SW_HW_VER;
	delete PULSER_DEADTIME;
	delete ENC_XY_EXTRA;
	delete INDEX_X_REG;
	delete INDEX_Y_REG;
	delete DA;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint32 CGlobal::GetRegister (int reg)
{
	if (reg < 0 && reg >= ptr_register.size()) {return ELOG(charEHW_NO_REG,EHW_NO_REG)}
   return *(ptr_register[reg]);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint32 CGlobal::SetRegister (uint32 data, int reg)
{
   if (reg != 7) // Si no es el registro SW_HW_VERSION
   {
   	if (reg < 0 && reg >= ptr_register.size()) {return ELOG(charEHW_NO_REG,EHW_NO_REG)}
         *(ptr_register[reg]) = data;
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CGlobal::LoadDefaultConfig (void)
{
   CTRL->E (RST_CTRL_E);
   CTRL->PRG (RST_CTRL_PRG);
   CTRL->BRK (RST_CTRL_BRK);
   CTRL->HV (RST_CTRL_HV);
   //CTRL->V12 (RST_CTRL_V12);
   CTRL->INT (RST_CTRL_INT);
   CTRL->TST (RST_CTRL_TST);
   CTRL->PULE (RST_CTRL_PULE);
   CTRL->LED (RST_CTRL_LED);
   CTRL->INC_HV (RST_CTRL_INC_HV);
   CTRL->UP_HV (RST_CTRL_UP_HV);
   CTRL->CSN (RST_CTRL_CSN);
   CTRL->SW_TRIG (RST_CTRL_SW_TRIG);
   CTRL->RST_FIFOS (RST_CTRL_RST_FIFOS);
   CTRL->ERC(RST_CTRL_ERC);
   CTRL->ALRM(RST_CTRL_ALRM);
   CTRL->EDA(RST_CTRL_EDA);

	TRIG_STAT->FSM_STAT (RST_TRIG_STAT_FSM_STAT);
	TRIG_STAT->FSM_STAT_ERROR (RST_TRIG_STAT_FSM_STAT_ERROR);
	TRIG_STAT->TNAEF__CTE (RST_TRIG_STAT_TNAEF__CTE);
	TRIG_STAT->TPEF__CTEG (RST_TRIG_STAT_TPEF__CTEG);
	TRIG_STAT->TCE (RST_TRIG_STAT_TCE);
	TRIG_STAT->ADC (RST_TRIG_STAT_ADC);
	TRIG_STAT->ECE (RST_TRIG_STAT_ECE);
	TRIG_STAT->HCE (RST_TRIG_STAT_HCE);
	TRIG_STAT->CR (RST_TRIG_STAT_CR);
	TRIG_STAT->PR (RST_TRIG_STAT_PR);
	TRIG_STAT->PD (RST_TRIG_STAT_PD);
	TRIG_STAT->CURRENT_PROG__SET_PROG (RST_TRIG_STAT_CURRENT_PROG__SET_PROG);
	TRIG_STAT->SPV (RST_TRIG_STAT_SPV);

	TRIGGER_CTRL->TRIGGER_PERIOD (RST_TRIGGER_CTRL_TRIGGER_PERIOD);
	TRIGGER_CTRL->TRIG_SRC (RST_TRIGGER_CTRL_TRIG_SRC);

	ENC_X_TRIG->TRIG_STEPS_X (RST_ENC_X_TRIG_TRIG_STEPS_X);
	ENC_X_TRIG->EXE (RST_ENC_X_TRIG_EXE);
	ENC_X_TRIG->TXE (RST_ENC_X_TRIG_TXE);

	ENC_X_POS->POS_X (RST_ENC_X_POS_POS_X);
	ENC_X_POS->CPX (RST_ENC_X_POS_CPX);

	ENC_Y_TRIG->TRIG_STEPS_Y (RST_ENC_Y_TRIG_TRIG_STEPS_Y);
	ENC_Y_TRIG->EYE (RST_ENC_Y_TRIG_EYE);
	ENC_Y_TRIG->TYE (RST_ENC_Y_TRIG_TYE);

	ENC_Y_POS->POS_Y (RST_ENC_Y_POS_POS_Y);
	ENC_Y_POS->CPY (RST_ENC_Y_POS_CPY);

	PULSER_DEADTIME->PDT (RST_PULSER_DEADTIME_PDT);

	ENC_XY_EXTRA->ADD_REV_X (RST_ENC_XY_EXTRA_ADD_REV);
	ENC_XY_EXTRA->ADD_REV_Y (RST_ENC_XY_EXTRA_ADD_REV);

	INDEX_X_REG->CIX (RST_INDEX_X_REG_CIX);
	INDEX_Y_REG->CIY (RST_INDEX_Y_REG_CIY);

	DA->SPI_DATA(RST_DA_SPI_DATA);
	DA->SPV(RST_DA_SPV);
	DA->SPB(RST_DA_SPB);
	DA->SPR(RST_DA_SPR);
	DA->SPE(RST_DA_SPE);
	DA->EDA(RST_DA_EDA);

	SetPulseAmplitude(RST_PULSER_PULSE_APMPLITUDE,1);
   high_voltage_update = 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::GetPulseAmplitude (void)
{
   return RLOG(UT_CalPulseAmplitude(high_voltage_code));
}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CGlobal::CalPulseAmplitude (int data, unsigned char *n_pulses)
//{
//int result;
//
//	switch (data)
//   {
//	case 0: result = 20; if (n_pulses != NULL) *n_pulses = 4; break;
//	case 1: result = 30; if (n_pulses != NULL) *n_pulses = 36; break;
//	case 2: result = 50; if (n_pulses != NULL) *n_pulses = 63; break;
//	case 3: result = 75; if (n_pulses != NULL) *n_pulses = 76; break;
//	case 4: result = 100; if (n_pulses != NULL) *n_pulses = 84; break;
//	case 5: result = 125; if (n_pulses != NULL) *n_pulses = 88; break;
//	case 6: result = 150; if (n_pulses != NULL) *n_pulses = 90; break;
//	case 7: result = 200; if (n_pulses != NULL) *n_pulses = 93; break;
//	case 8: result = 300; if (n_pulses != NULL) *n_pulses = 97; break;
//	case 9:
//   default: result = 400; if (n_pulses != NULL) *n_pulses = 99; break;
//   }
//   return result;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CGlobal::CalPulseAmplitudeCode(int data)
//{
//	int result;
//
//	if (data >= 400) result = 9;
//	else if (data >= 300) result = 8;
//	else if (data >= 200) result = 7;
//	else if (data >= 150) result = 6;
//	else if (data >= 125) result = 5;
//	else if (data >= 100) result = 4;
//	else if (data >= 75) result = 3;
//	else if (data >= 50) result = 2;
//	else if (data >= 30) result = 1;
//	else result = 0;
//	return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::SetPulseAmplitude (int data, int save)
{
int result;
uint8 backup = high_voltage_n_pulses;

	if (cfg_hw != NULL && data > cfg_hw->GetHighVoltageMaximumCode())
		data = cfg_hw->GetHighVoltageMaximumCode();

	if ((result = UT_CalPulseAmplitude(data,&high_voltage_n_pulses)) < 0)
   	return RLOG(result);

   high_voltage_code = data;
   if (high_voltage_n_pulses != backup) high_voltage_update = 1;
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::SetEncoderStepTableEnabled(unsigned char index_sel, unsigned char encoder_sel, int index_offset, int index_start, int index_end, unsigned long index_interval, unsigned char reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled)
{
	encoderStep.enabled = true;
	encoderStep.index_sel = index_sel;
	encoderStep.encoder_sel = encoder_sel;
	encoderStep.index_offset = index_offset;
	encoderStep.index_start = index_start;
	encoderStep.index_end = index_end;
	encoderStep.index_interval = index_interval;
	encoderStep.reset_encoder_enabled = reset_encoder_enabled;
	encoderStep.filter_encoder_value = filter_encoder_value;
	encoderStep.log_enabled = log_enabled;
	encoderStep.updated = true;
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::SetEncoderStepTableDisabled(void)
{
	if (encoderStep.enabled) { encoderStep.enabled = false; encoderStep.updated = true; }
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::SetEncoderStepTable(short * table_encoder_steps, short* table_start_lines, unsigned short n_data)
{
	if (n_data == 0) return EHW_NONE;
	if (n_data >= ENCODER_STEP_TABLE_CAPACITY) return ELOG(charEHW_RANGO, EHW_RANGO);

// PRUEBAS 
	//int kk = 17 * 16;
	//encoderStep.table.n_data = n_data-kk;
	//for (int i = 0; i < encoderStep.table.n_data; i++)
	//{
	//	encoderStep.table.data[i] = table[i + kk] / 100 - 50;
	//	if (encoderStep.table.data[i] <= 10) encoderStep.table.data[i] = 12;
	//}
// PRUEBAS 

// PRUEBAS 
	for (int i = 0; i < n_data; i++)
	{
		table_encoder_steps[i] = table_encoder_steps[i]/10;
	}
// PRUEBAS 

	encoderStep.table.n_data = n_data;
	memcpy(encoderStep.table.encoderSteps, table_encoder_steps, n_data * (sizeof(short)));
	if (table_start_lines != NULL)
	{
		memcpy(encoderStep.table.startLines, table_start_lines, n_data * (sizeof(short)));
		encoderStep.table.n_data_start_lines = n_data;
	}
	else encoderStep.table.n_data_start_lines = 0;
	encoderStep.table.updated = true;
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::GetEncoderStepTable(vector<uint32> &encoder_index)
{
	if (encoderStep.index_sel > encoder_index.size()) return ELOG(charEHW_RANGO, EHW_RANGO);
	int index = encoder_index[encoderStep.index_sel];
	if (index < 0 || index >= encoderStep.table.n_data) return 0;
	return encoderStep.table.encoderSteps[index];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::GetEncoderStepTable(uint32 encoder_index)
{
	encoder_index += encoderStep.index_start;
	if (encoder_index < 0 || encoder_index >= encoderStep.table.n_data) return 0;
	return encoderStep.table.encoderSteps[encoder_index];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::GetEncoderStepTableStartLines(uint32 encoder_index)
{
	encoder_index += encoderStep.index_start;
	if (encoder_index < 0 || encoder_index >= encoderStep.table.n_data_start_lines) return 0;
	return encoderStep.table.startLines[encoder_index];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CGlobal::Update(void)
{
	CTRL->SetUpdate();
   TRIG_STAT->SetUpdate();
   TRIGGER_CTRL->SetUpdate();
   ENC_X_TRIG->SetUpdate();
   ENC_X_POS->SetUpdate();
   ENC_Y_TRIG->SetUpdate();
   ENC_Y_POS->SetUpdate();
   INDEX_X_REG->SetUpdate();
   INDEX_Y_REG->SetUpdate();
   DA->SetUpdate();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::WR(int check_update)
{
int result = EHW_NONE;

	CTRL->WR(check_update);
	TRIG_STAT->WR(check_update);
	TRIGGER_CTRL->WR(check_update);
	ENC_X_TRIG->WR(check_update);
	ENC_X_POS->WR(check_update);
	ENC_Y_TRIG->WR(check_update);
	ENC_Y_POS->WR(check_update);
	PULSER_DEADTIME->WR(check_update);
	ENC_XY_EXTRA->WR(check_update);
	INDEX_X_REG->WR(check_update);
	INDEX_Y_REG->WR(check_update);
	DA->WR(check_update);

	if (high_voltage_update || !check_update)
	{
		if (DSC_Connected())
		    result = difra_set_HV(dsc_tcp_sd, high_voltage_n_pulses, 1);
	}
	high_voltage_update = 0;

	if (encoderStep.table.updated || !check_update)
	{
		if (DSC_Connected())
			result = difra_set_encoder_step_table(dsc_tcp_sd, encoderStep.table.encoderSteps, encoderStep.table.n_data);
	}
	encoderStep.table.updated = false;

	if (encoderStep.updated || !check_update)
	{
		if (DSC_Connected())
		{
			if (encoderStep.enabled)
			{
				result = difra_set_encoder_step_table_enabled(dsc_tcp_sd, encoderStep.index_sel, encoderStep.encoder_sel, encoderStep.index_offset, encoderStep.index_start, encoderStep.index_end, encoderStep.index_interval, encoderStep.reset_encoder_enabled, encoderStep.filter_encoder_value, encoderStep.log_enabled);
				CTRL->INT(1);
			}
			else
			{
				result = difra_set_encoder_step_table_disabled(dsc_tcp_sd);
				CTRL->INT(0);
			}
			CTRL->WR(check_update);


		}
	}
	encoderStep.updated = false;

	return RLOG(result);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::OnChange(void)
{
	if (CTRL->OnChange()) return 1;
	if (TRIG_STAT->OnChange()) return 1;
	if (TRIGGER_CTRL->OnChange()) return 1;
	if (ENC_X_TRIG->OnChange()) return 1;
	if (ENC_X_POS->OnChange()) return 1;
	if (ENC_Y_TRIG->OnChange()) return 1;
	if (ENC_Y_POS->OnChange()) return 1;
	if (INDEX_X_REG->OnChange()) return 1;
	if (INDEX_Y_REG->OnChange()) return 1;
	if (DA->OnChange()) return 1;
	if (high_voltage_update) return 1;
	if (encoderStep.updated || encoderStep.table.updated) return 1;
	return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CGlobal::SetRegister_Address (uint32 data, uint16 address)
{
int found = 0;

	if (CTRL->GetAddress() == address) {CTRL->SetRegister(data); found = 1;}
	if (!found && TRIG_STAT->GetAddress() == address) {TRIG_STAT->SetRegister(data); found = 1;}
	if (!found && TRIGGER_CTRL->GetAddress() == address) {TRIGGER_CTRL->SetRegister(data); found = 1;}
	if (!found && ENC_X_TRIG->GetAddress() == address) {ENC_X_TRIG->SetRegister(data); found = 1;}
	if (!found && ENC_X_POS->GetAddress() == address) {ENC_X_POS->SetRegister(data); found = 1;}
	if (!found && ENC_Y_TRIG->GetAddress() == address) {ENC_Y_TRIG->SetRegister(data); found = 1;}
	if (!found && ENC_Y_POS->GetAddress() == address) {ENC_Y_POS->SetRegister(data); found = 1;}
	if (!found && PULSER_DEADTIME->GetAddress() == address) {PULSER_DEADTIME->SetRegister(data); found = 1;}
	if (!found && ENC_XY_EXTRA->GetAddress() == address) {ENC_XY_EXTRA->SetRegister(data); found = 1;}
	if (!found && INDEX_X_REG->GetAddress() == address) {INDEX_X_REG->SetRegister(data); found = 1;}
	if (!found && INDEX_Y_REG->GetAddress() == address) {INDEX_Y_REG->SetRegister(data); found = 1;}
	if (!found && DA->GetAddress() == address) {DA->SetRegister(data); found = 1;}
	return found;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CGlobal::PrintFileConfig (FILE *f)
{
int i, j, k;

   if (f == NULL) return;

   if (CTRL != NULL)
   {
      fprintf(f, "\r\n   CTRL [Addr.%d] = 0x%08X", CTRL->GetAddress(), CTRL->GetRegister());
      fprintf(f, "\r\n            (%d) E", CTRL->E());
      fprintf(f, "\r\n            (%d) PRG", CTRL->PRG());
      fprintf(f, "\r\n            (%d) BRK", CTRL->BRK());
      fprintf(f, "\r\n            (%d) HV", CTRL->HV());
      //fprintf(f, "\r\n            (%d) V12", CTRL->V12());
      fprintf(f, "\r\n            (%d) INT", CTRL->INT());
      fprintf(f, "\r\n            (%d) TST", CTRL->TST());
      fprintf(f, "\r\n            (%d) PULE", CTRL->PULE());
      fprintf(f, "\r\n            (%d) LED", CTRL->LED());
      fprintf(f, "\r\n            (%d) SW_TRIG", CTRL->SW_TRIG());
      fprintf(f, "\r\n");
   }
   if (TRIGGER_CTRL != NULL)
   {
      fprintf(f, "\r\n   TRIGGER_CTRL [Addr.%d] = 0x%08X", TRIGGER_CTRL->GetAddress(), TRIGGER_CTRL->GetRegister());
      fprintf(f, "\r\n            (%d) TRIGGER_PERIOD", TRIGGER_CTRL->TRIGGER_PERIOD());
      fprintf(f, "\r\n            (%d) TRIG_SRC", TRIGGER_CTRL->TRIG_SRC());
      fprintf(f, "\r\n");
   }
   if (INDEX_X_REG != NULL)
   {
      fprintf(f, "\r\n   INDEX_X_REG [Addr.%d] = 0x%08X", INDEX_X_REG->GetAddress(), INDEX_X_REG->GetRegister());
      fprintf(f, "\r\n            (%d) CIX", INDEX_X_REG->CIX());
      fprintf(f, "\r\n");
   }
   if (INDEX_Y_REG != NULL)
   {
      fprintf(f, "\r\n   INDEX_Y_REG [Addr.%d] = 0x%08X", INDEX_Y_REG->GetAddress(), INDEX_Y_REG->GetRegister());
      fprintf(f, "\r\n            (%d) CIY", INDEX_Y_REG->CIY());
      fprintf(f, "\r\n");
   }
   if (ENC_X_TRIG != NULL)
   {
      fprintf(f, "\r\n   ENC_X_TRIG [Addr.%d] = 0x%08X", ENC_X_TRIG->GetAddress(), ENC_X_TRIG->GetRegister());
      fprintf(f, "\r\n            (%d) TRIG_STEPS_X", ENC_X_TRIG->TRIG_STEPS_X());
      fprintf(f, "\r\n            (%d) EXE", ENC_X_TRIG->EXE());
      fprintf(f, "\r\n            (%d) TXE", ENC_X_TRIG->TXE());
      fprintf(f, "\r\n");
   }
   if (ENC_Y_TRIG != NULL)
   {
      fprintf(f, "\r\n   ENC_Y_TRIG [Addr.%d] = 0x%08X", ENC_Y_TRIG->GetAddress(), ENC_Y_TRIG->GetRegister());
      fprintf(f, "\r\n            (%d) TRIG_STEPS_Y", ENC_Y_TRIG->TRIG_STEPS_Y());
      fprintf(f, "\r\n            (%d) EYE", ENC_Y_TRIG->EYE());
      fprintf(f, "\r\n            (%d) TYE", ENC_Y_TRIG->TYE());
      fprintf(f, "\r\n");
   }
   if (PULSER_DEADTIME != NULL)
   {
      fprintf(f, "\r\n   PULSER_DEADTIME [Addr.%d] = 0x%08X", PULSER_DEADTIME->GetAddress(), PULSER_DEADTIME->GetRegister());
      fprintf(f, "\r\n            (%d) PDT", PULSER_DEADTIME->PDT());
      fprintf(f, "\r\n");
   }
   if (ENC_XY_EXTRA != NULL)
   {
      fprintf(f, "\r\n   ENC_XY_EXTRA [Addr.%d] = 0x%08X", ENC_XY_EXTRA->GetAddress(), ENC_XY_EXTRA->GetRegister());
      fprintf(f, "\r\n            (%d) ADD_REV_X", ENC_XY_EXTRA->ADD_REV_X());
      fprintf(f, "\r\n            (%d) ADD_REV_Y", ENC_XY_EXTRA->ADD_REV_Y());
      fprintf(f, "\r\n");
   }
   if (DA != NULL)
   {
	   fprintf(f, "\r\n   DA [Addr.%d] = 0x%08X", DA->GetAddress(), DA->GetRegister());
	   fprintf(f, "\r\n            (%d) EDA", DA->EDA());
	   fprintf(f, "\r\n");
   }

   if (hw_tgc._mem.size() > 0)
   {
      fprintf(f, "\r\n   TGC Memory:");
      for (i=k=0; i<hw_tgc._mem.size(); k+=16)
      {
         fprintf(f, "\r\n   (%4d)", k);
         for (j=0; j<16; j++, i++)
            fprintf(f, " 0x%08X", hw_tgc._mem[i]);
      }
   }
   else fprintf(f, "\r\n   TGC Memory = Null");
   fprintf(f, "\r\n");

   if (hw_fir._mem.size() > 0)
   {
      fprintf(f, "\r\n   FIR Memory:");
      for (i=k=0; i<hw_fir._mem.size(); k+=16)
      {
         fprintf(f, "\r\n   (%4d)", k);
         for (j=0; j<16; j++, i++)
            fprintf(f, " 0x%08X", hw_fir._mem[i]);
      }
   }
   else fprintf(f, "\r\n   FIR Memory = Null");
   fprintf(f, "\r\n");
}


