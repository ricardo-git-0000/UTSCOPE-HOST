// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "hwdsc_reg_ch.h"
#include "hwdsc_error_code.h"
#include "hwdsc_config.h"
#include "log.h"
#include "utils.h"

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <stdlib.h>

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

vector<CChannel *> hw_ch;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

// _____________________________________________________________________________
// ------ R E G I S T R O S   D E   L O S   C A N A L E S
// =============================================================================

// =============================================================================
// (Dir: 0) (RD/WR) MISC_CHANNEL:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CMISC_CHANNEL::CMISC_CHANNEL(uint16 address)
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
int32 CMISC_CHANNEL::RED_FACTOR (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMISC_CHANNEL_RED_FACTOR || data > MAX_rgMISC_CHANNEL_RED_FACTOR)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

//   reg.BIT.RED_FACTOR = 0;
   reg.BIT.RED_FACTOR = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMISC_CHANNEL::EMIT_CH (uint32 data)
{
uint32 backup = reg.REG;

	if (data > MAX_rgMISC_CHANNEL_EMIT_CH) data = 0;

	if (data < MIN_rgMISC_CHANNEL_EMIT_CH || data > MAX_rgMISC_CHANNEL_EMIT_CH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.EMIT_CH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMISC_CHANNEL::RECV_CH (uint32 data)
{
uint32 backup = reg.REG;

	if (data > MAX_rgMISC_CHANNEL_EMIT_CH) data = 0;

	if (data < MIN_rgMISC_CHANNEL_RECV_CH || data > MAX_rgMISC_CHANNEL_RECV_CH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.RECV_CH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMISC_CHANNEL::NXT_PROG (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMISC_CHANNEL_NXT_PROG || data > MAX_rgMISC_CHANNEL_NXT_PROG)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.NXT_PROG = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMISC_CHANNEL::NIAS (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMISC_CHANNEL_NIAS || data > MAX_rgMISC_CHANNEL_NIAS)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.NIAS = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMISC_CHANNEL::AT (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMISC_CHANNEL_AT || data > MAX_rgMISC_CHANNEL_AT)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.AT = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMISC_CHANNEL::HILO (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMISC_CHANNEL_HILO || data > MAX_rgMISC_CHANNEL_HILO)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.HILO = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMISC_CHANNEL::VID_RF (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMISC_CHANNEL_VID_RF || data > MAX_rgMISC_CHANNEL_VID_RF)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.VID_RF = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMISC_CHANNEL::COMPE (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMISC_CHANNEL_COMPE || data > MAX_rgMISC_CHANNEL_COMPE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.COMPE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMISC_CHANNEL::CONT (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMISC_CHANNEL_CONT || data > MAX_rgMISC_CHANNEL_CONT)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.CONT = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 1) (RD/WR) FILT:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CFILT::CFILT(uint16 address)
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
int32 CFILT::COEF_PTR (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgFILT_COEF_PTR || data > MAX_rgFILT_COEF_PTR)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.COEF_PTR = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CFILT::N_COEF (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgFILT_N_COEF || data > MAX_rgFILT_N_COEF)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.N_COEF = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CFILT::LOAD (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgFILT_LOAD || data > MAX_rgFILT_LOAD)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.LOAD = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 2) (RD/WR) PULSER:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CPULSER::CPULSER(uint16 address)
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
int32 CPULSER::PULSE_P_WIDTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgPULSER_PULSE_P_WIDTH) data = MIN_rgPULSER_PULSE_P_WIDTH;
	if (data > MAX_rgPULSER_PULSE_P_WIDTH) data = MAX_rgPULSER_PULSE_P_WIDTH;

   reg.BIT.PULSE_P_WIDTH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CPULSER::PULSE_N_WIDTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgPULSER_PULSE_N_WIDTH || data > MAX_rgPULSER_PULSE_N_WIDTH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.PULSE_N_WIDTH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CPULSER::TRAIN_LENGTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgPULSER_TRAIN_LENGTH || data > MAX_rgPULSER_TRAIN_LENGTH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.TRAIN_LENGTH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CPULSER::PUL_MOD (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgPULSER_PUL_MOD || data > MAX_rgPULSER_PUL_MOD)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.PUL_MOD = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CPULSER::PULSER_PRESCALER (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgPULSER_PRESCALER || data > MAX_rgPULSER_PRESCALER)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.PULSER_PRESCALER = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 4) (RD/WR) ACQ_CTRL:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CACQ_CTRL::CACQ_CTRL(uint16 address)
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
int32 CACQ_CTRL::SCAN_LENGTH (uint32 data)
{
uint32 backup = reg.REG;

//	if (data < MIN_rgACQ_CTRL_SCAN_LENGTH || data > MAX_rgACQ_CTRL_SCAN_LENGTH)
//   	return ELOG(charEHW_RANGO, EHW_RANGO);

   if (data < MIN_rgACQ_CTRL_SCAN_LENGTH) data = MIN_rgACQ_CTRL_SCAN_LENGTH;
   if (data > MAX_rgACQ_CTRL_SCAN_LENGTH) data = MAX_rgACQ_CTRL_SCAN_LENGTH;

   reg.BIT.SCAN_LENGTH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CACQ_CTRL::DECIMATE_FACTOR (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgACQ_CTRL_DECIMATE_FACTOR || data > MAX_rgACQ_CTRL_DECIMATE_FACTOR)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.DECIMATE_FACTOR = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 5) (RD/WR) ACQ_DELAY:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CACQ_DELAY::CACQ_DELAY(uint16 address)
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
int32 CACQ_DELAY::ACQ_DELAY (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgACQ_DELAY_ACQ_DELAY || data > MAX_rgACQ_DELAY_ACQ_DELAY)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ACQ_DELAY = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 6) (RD/WR) ECHO_CTRL_0:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CECHO_CTRL_0::CECHO_CTRL_0(uint16 address)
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
int32 CECHO_CTRL_0::ECHO_DELAY (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgECHO_CTRL_0_ECHO_DELAY || data > MAX_rgECHO_CTRL_0_ECHO_DELAY)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ECHO_DELAY = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CECHO_CTRL_0::ECHO_MAX_TIME (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgECHO_CTRL_0_ECHO_MAX_TIME || data > MAX_rgECHO_CTRL_0_ECHO_MAX_TIME)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ECHO_MAX_TIME = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 7) (RD/WR) ECHO_CTRL_1:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CECHO_CTRL_1::CECHO_CTRL_1(uint16 address)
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
int32 CECHO_CTRL_1::ECHO_THRHD (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgECHO_CTRL_1_ECHO_THRHD || data > MAX_rgECHO_CTRL_1_ECHO_THRHD)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ECHO_THRHD = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CECHO_CTRL_1::ECHO_POS (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgECHO_CTRL_1_ECHO_POS || data > MAX_rgECHO_CTRL_1_ECHO_POS)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ECHO_POS = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CECHO_CTRL_1::ECHOE (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgECHO_CTRL_1_ECHOE || data > MAX_rgECHO_CTRL_1_ECHOE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ECHOE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 8) (RD/WR) MULTITRACE:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CMULTITRACE::CMULTITRACE(uint16 address)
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
int32 CMULTITRACE::THOLD (uint32 data)
{
uint32 backup = reg.REG;

//	if (data < MIN_rgMULTITRACE_THOLD || data > MAX_rgMULTITRACE_THOLD)
//   	return ELOG(charEHW_RANGO, EHW_RANGO);
	if (data < MIN_rgMULTITRACE_THOLD) data = MIN_rgMULTITRACE_THOLD;
   if (data > MAX_rgMULTITRACE_THOLD) data = MAX_rgMULTITRACE_THOLD;

   reg.BIT.THOLD = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMULTITRACE::N_MEAN (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMULTITRACE_N_MEAN || data > MAX_rgMULTITRACE_N_MEAN)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.N_MEAN = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMULTITRACE::N_EMI (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMULTITRACE_N_EMI || data > MAX_rgMULTITRACE_N_EMI)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.N_EMI = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CMULTITRACE::MULTITRACE_CONF (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgMULTITRACE_MULTITRACE_CONF || data > MAX_rgMULTITRACE_MULTITRACE_CONF)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.MULTITRACE_CONF = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 9) (RD/WR) GAIN_CTRL_0:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CGAIN_CTRL_0::CGAIN_CTRL_0(uint16 address)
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
int32 CGAIN_CTRL_0::STATIC_DIGITAL_GAIN (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgGAIN_CTRL_0_STATIC_DIGITAL_GAIN || data > MAX_rgGAIN_CTRL_0_STATIC_DIGITAL_GAIN)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.STATIC_DIGITAL_GAIN = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CGAIN_CTRL_0::STATIC_ANALOG_GAIN (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgGAIN_CTRL_0_STATIC_ANALOG_GAIN || data > MAX_rgGAIN_CTRL_0_STATIC_ANALOG_GAIN)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.STATIC_ANALOG_GAIN = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CGAIN_CTRL_0::ATC_STATIC_STEPS (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgGAIN_CTRL_0_ATC_STATIC_STEPS || data > MAX_rgGAIN_CTRL_0_ATC_STATIC_STEPS)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ATC_STATIC_STEPS = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 10) (RD/WR) GAIN_CTRL_1:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CGAIN_CTRL_1::CGAIN_CTRL_1(uint16 address)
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
int32 CGAIN_CTRL_1::ATC_ADDR_START (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgGAIN_CTRL_1_ATC_ADDR_START || data > MAX_rgGAIN_CTRL_1_ATC_ADDR_START)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ATC_ADDR_START = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CGAIN_CTRL_1::ATC_ADDR_END (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgGAIN_CTRL_1_ATC_ADDR_END || data > MAX_rgGAIN_CTRL_1_ATC_ADDR_END)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ATC_ADDR_END = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CGAIN_CTRL_1::ATC_STEP_TIME (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgGAIN_CTRL_1_ATC_STEP_TIME || data > MAX_rgGAIN_CTRL_1_ATC_STEP_TIME)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ATC_STEP_TIME = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CGAIN_CTRL_1::ATCE (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgGAIN_CTRL_1_ATCE || data > MAX_rgGAIN_CTRL_1_ATCE)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.ATCE = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 11) (RD/WR) WIN_1_X:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CWIN_1_X::CWIN_1_X(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
   this->_ptr_data_hw = (uint32*)&hw_reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_1_X::WIN_1_START (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_1_X_WIN_1_START || data > MAX_rgWIN_1_X_WIN_1_START)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.WIN_1_START = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_1_X::WIN_1_LENGTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_1_X_WIN_1_LENGTH || data > MAX_rgWIN_1_X_WIN_1_LENGTH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.WIN_1_LENGTH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_1_X::HW_WIN_1_START (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_1_X_WIN_1_START || data > MAX_rgWIN_1_X_WIN_1_START)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   hw_reg.BIT.WIN_1_START = data;
   if (hw_reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_1_X::HW_WIN_1_LENGTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_1_X_WIN_1_LENGTH || data > MAX_rgWIN_1_X_WIN_1_LENGTH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   hw_reg.BIT.WIN_1_LENGTH = data;
   if (hw_reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 12) (RD/WR) WIN_2_X:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CWIN_2_X::CWIN_2_X(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
   this->_ptr_data_hw = (uint32*)&hw_reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_2_X::WIN_2_START (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_2_X_WIN_2_START || data > MAX_rgWIN_2_X_WIN_2_START)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.WIN_2_START = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_2_X::WIN_2_LENGTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_2_X_WIN_2_LENGTH || data > MAX_rgWIN_2_X_WIN_2_LENGTH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.WIN_2_LENGTH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_2_X::HW_WIN_2_START (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_2_X_WIN_2_START || data > MAX_rgWIN_2_X_WIN_2_START)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   hw_reg.BIT.WIN_2_START = data;
   if (hw_reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_2_X::HW_WIN_2_LENGTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_2_X_WIN_2_LENGTH || data > MAX_rgWIN_2_X_WIN_2_LENGTH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   hw_reg.BIT.WIN_2_LENGTH = data;
   if (hw_reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 13) (RD/WR) WIN_3_X:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CWIN_3_X::CWIN_3_X(uint16 address)
{
	reg.REG = 0;
   _update = 1;
   this->_cmd = PROTOCOL_CMD_WR;
   this->_num_data = sizeof(reg.REG);
   this->_address = address;
   this->_ptr_data = (uint32*)&reg.REG;
   this->_ptr_data_hw = (uint32*)&hw_reg.REG;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_3_X::WIN_3_START (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_3_X_WIN_3_START || data > MAX_rgWIN_3_X_WIN_3_START)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.WIN_3_START = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_3_X::WIN_3_LENGTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_3_X_WIN_3_LENGTH || data > MAX_rgWIN_3_X_WIN_3_LENGTH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.WIN_3_LENGTH = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_3_X::HW_WIN_3_START (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_3_X_WIN_3_START || data > MAX_rgWIN_3_X_WIN_3_START)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   hw_reg.BIT.WIN_3_START = data;
   if (hw_reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_3_X::HW_WIN_3_LENGTH (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_3_X_WIN_3_LENGTH || data > MAX_rgWIN_3_X_WIN_3_LENGTH)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   hw_reg.BIT.WIN_3_LENGTH = data;
   if (hw_reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 14) (RD/WR) WIN_2_1_Y:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CWIN_2_1_Y::CWIN_2_1_Y(uint16 address)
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
int32 CWIN_2_1_Y::WIN_1_THRHLD (uint32 data)
{
uint32 backup = reg.REG;

	data &= MAX_rgWIN_2_1_Y_WIN_1_THRHLD;
	if (data < MIN_rgWIN_2_1_Y_WIN_1_THRHLD || data > MAX_rgWIN_2_1_Y_WIN_1_THRHLD)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.WIN_1_THRHLD = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_2_1_Y::WIN_2_THRHLD (uint32 data)
{
uint32 backup = reg.REG;

   data &= MAX_rgWIN_2_1_Y_WIN_2_THRHLD;
	if (data < MIN_rgWIN_2_1_Y_WIN_2_THRHLD || data > MAX_rgWIN_2_1_Y_WIN_2_THRHLD)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.WIN_2_THRHLD = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// =============================================================================
// (Dir: 15) (RD/WR) WIN_CTRL_3_Y:
// -----------------------------------------------------------------------------
/* .............................................................................
   .......................................................................... */
CWIN_CTRL_3_Y::CWIN_CTRL_3_Y(uint16 address)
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
int32 CWIN_CTRL_3_Y::WIN_3_THRHLD (uint32 data)
{
uint32 backup = reg.REG;

   data &= MAX_rgWIN_CTRL_3_Y_WIN_3_THRHLD;
	if (data < MIN_rgWIN_CTRL_3_Y_WIN_3_THRHLD || data > MAX_rgWIN_CTRL_3_Y_WIN_3_THRHLD)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.WIN_3_THRHLD = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_CTRL_3_Y::W_MAX_MIN_0 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_MAX_MIN || data > MAX_rgWIN_CTRL_3_Y_W_MAX_MIN)
		return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.W_MAX_MIN_0 = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
	.......................................................................... */
int32 CWIN_CTRL_3_Y::W_MAX_MIN_1 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_MAX_MIN || data > MAX_rgWIN_CTRL_3_Y_W_MAX_MIN)
		return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.W_MAX_MIN_1 = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
	.......................................................................... */
int32 CWIN_CTRL_3_Y::W_MAX_MIN_2 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_MAX_MIN || data > MAX_rgWIN_CTRL_3_Y_W_MAX_MIN)
		return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.W_MAX_MIN_2 = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_CTRL_3_Y::W_P_N_G_0 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_P_N_G || data > MAX_rgWIN_CTRL_3_Y_W_P_N_G)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.W_P_N_G_0 = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_CTRL_3_Y::W_P_N_G_1 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_P_N_G || data > MAX_rgWIN_CTRL_3_Y_W_P_N_G)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.W_P_N_G_1 = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_CTRL_3_Y::W_P_N_G_2 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_P_N_G || data > MAX_rgWIN_CTRL_3_Y_W_P_N_G)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.W_P_N_G_2 = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
	.......................................................................... */
int32 CWIN_CTRL_3_Y::W_FLK_0 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_FLK || data > MAX_rgWIN_CTRL_3_Y_W_FLK)
		return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.W_FLK_0 = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
	.......................................................................... */
int32 CWIN_CTRL_3_Y::W_FLK_1 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_FLK || data > MAX_rgWIN_CTRL_3_Y_W_FLK)
		return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.W_FLK_1 = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
	.......................................................................... */
int32 CWIN_CTRL_3_Y::W_FLK_2 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_FLK || data > MAX_rgWIN_CTRL_3_Y_W_FLK)
		return ELOG(charEHW_RANGO, EHW_RANGO);

	reg.BIT.W_FLK_2 = data;
	if (reg.REG != backup) _update = 1;
	return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_CTRL_3_Y::W_LNK (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_LNK || data > MAX_rgWIN_CTRL_3_Y_W_LNK)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.W_LNK = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_CTRL_3_Y::W_EN_0 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_EN || data > MAX_rgWIN_CTRL_3_Y_W_EN)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.W_EN_0 = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_CTRL_3_Y::W_EN_1 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_EN || data > MAX_rgWIN_CTRL_3_Y_W_EN)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.W_EN_1 = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}
/* .............................................................................
   .......................................................................... */
int32 CWIN_CTRL_3_Y::W_EN_2 (uint32 data)
{
uint32 backup = reg.REG;

	if (data < MIN_rgWIN_CTRL_3_Y_W_EN || data > MAX_rgWIN_CTRL_3_Y_W_EN)
   	return ELOG(charEHW_RANGO, EHW_RANGO);

   reg.BIT.W_EN_2 = data;
   if (reg.REG != backup) _update = 1;
   return EHW_NONE;
}

// _____________________________________________________________________________
// ------ D I F R A S C O P E
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CChannel::CChannel(int ch)
{
	ptr_register.clear();
	MISC_CHANNEL = new CMISC_CHANNEL	(ch * DSC_N_REG_CHANNEL + DSC_ad_MISC_CHANNEL);
   MISC_CHANNEL->RED_FACTOR (MIN_rgMISC_CHANNEL_RED_FACTOR);
   MISC_CHANNEL->EMIT_CH (MIN_rgMISC_CHANNEL_EMIT_CH);
   MISC_CHANNEL->EMIT_CH (MIN_rgMISC_CHANNEL_EMIT_CH);
   MISC_CHANNEL->NXT_PROG (MIN_rgMISC_CHANNEL_NXT_PROG);
   MISC_CHANNEL->NIAS (MIN_rgMISC_CHANNEL_NIAS);
   MISC_CHANNEL->AT (MIN_rgMISC_CHANNEL_AT);
   MISC_CHANNEL->HILO (MIN_rgMISC_CHANNEL_HILO);
   MISC_CHANNEL->VID_RF (MIN_rgMISC_CHANNEL_VID_RF);
   MISC_CHANNEL->COMPE (MIN_rgMISC_CHANNEL_COMPE);
   MISC_CHANNEL->CONT (MIN_rgMISC_CHANNEL_CONT);
   ptr_register.push_back (MISC_CHANNEL->GetPtrRegister());

   FILT = new CFILT	(ch * DSC_N_REG_CHANNEL + DSC_ad_FILT);
   FILT->COEF_PTR (ch * Round32u(DSC_FIRCoefficients_Size / (2 * DSCHW_N_CHANNEL)));
   //FILT->COEF_PTR (MIN_rgFILT_COEF_PTR);
   FILT->N_COEF (MIN_rgFILT_N_COEF);
   FILT->LOAD (MIN_rgFILT_LOAD);
   ptr_register.push_back (FILT->GetPtrRegister());

   PULSER = new CPULSER (ch * DSC_N_REG_CHANNEL + DSC_ad_PULSER);
	PULSER->PULSE_P_WIDTH (MIN_rgPULSER_PULSE_P_WIDTH);
	PULSER->PULSE_N_WIDTH (MIN_rgPULSER_PULSE_N_WIDTH);
	PULSER->TRAIN_LENGTH (MIN_rgPULSER_TRAIN_LENGTH);
	PULSER->PUL_MOD (MIN_rgPULSER_PUL_MOD);
	PULSER->PULSER_PRESCALER (MIN_rgPULSER_PRESCALER);
   ptr_register.push_back (PULSER->GetPtrRegister());

   ACQ_CTRL = new CACQ_CTRL (ch * DSC_N_REG_CHANNEL + DSC_ad_ACQ_CTRL);
	ACQ_CTRL->SCAN_LENGTH (MIN_rgACQ_CTRL_SCAN_LENGTH);
	ACQ_CTRL->DECIMATE_FACTOR (MIN_rgACQ_CTRL_DECIMATE_FACTOR);
   ptr_register.push_back (ACQ_CTRL->GetPtrRegister());

   ACQ_DELAY = new CACQ_DELAY (ch * DSC_N_REG_CHANNEL + DSC_ad_ACQ_DELAY);
	ACQ_DELAY->ACQ_DELAY (MIN_rgACQ_DELAY_ACQ_DELAY);
   ptr_register.push_back (ACQ_DELAY->GetPtrRegister());

   ECHO_CTRL_0 = new CECHO_CTRL_0 (ch * DSC_N_REG_CHANNEL + DSC_ad_ECHO_CTRL_0);
//	ECHO_CTRL_0->ECHO_DELAY (MIN_rgECHO_CTRL_0_ECHO_DELAY);
	ECHO_CTRL_0->ECHO_DELAY (MAX_rgECHO_CTRL_0_ECHO_DELAY);
	ECHO_CTRL_0->ECHO_MAX_TIME (MIN_rgECHO_CTRL_0_ECHO_MAX_TIME);
   ptr_register.push_back (ECHO_CTRL_0->GetPtrRegister());

   ECHO_CTRL_1 = new CECHO_CTRL_1 (ch * DSC_N_REG_CHANNEL + DSC_ad_ECHO_CTRL_1);
   ECHO_CTRL_1->ECHO_THRHD (MIN_rgECHO_CTRL_1_ECHO_THRHD);
   ECHO_CTRL_1->ECHO_POS (MIN_rgECHO_CTRL_1_ECHO_POS);
   ECHO_CTRL_1->ECHOE (MIN_rgECHO_CTRL_1_ECHOE);
   ptr_register.push_back (ECHO_CTRL_1->GetPtrRegister());

   MULTITRACE = new CMULTITRACE	(ch * DSC_N_REG_CHANNEL + DSC_ad_MULTITRACE);
   MULTITRACE->THOLD (MIN_rgMULTITRACE_THOLD);
   MULTITRACE->N_MEAN (MIN_rgMULTITRACE_N_MEAN);
   MULTITRACE->N_EMI (MIN_rgMULTITRACE_N_EMI);
   MULTITRACE->MULTITRACE_CONF (MIN_rgMULTITRACE_MULTITRACE_CONF);
   ptr_register.push_back (MULTITRACE->GetPtrRegister());

   GAIN_CTRL_0 = new CGAIN_CTRL_0 (ch * DSC_N_REG_CHANNEL + DSC_ad_GAIN_CTRL_0);
   GAIN_CTRL_0->STATIC_DIGITAL_GAIN (MIN_rgGAIN_CTRL_0_STATIC_DIGITAL_GAIN);
   GAIN_CTRL_0->STATIC_ANALOG_GAIN (MIN_rgGAIN_CTRL_0_STATIC_ANALOG_GAIN);
   GAIN_CTRL_0->ATC_STATIC_STEPS (MIN_rgGAIN_CTRL_0_ATC_STATIC_STEPS);
   ptr_register.push_back (GAIN_CTRL_0->GetPtrRegister());

   GAIN_CTRL_1 = new CGAIN_CTRL_1 (ch * DSC_N_REG_CHANNEL + DSC_ad_GAIN_CTRL_1);
   GAIN_CTRL_1->ATC_ADDR_START (MIN_rgGAIN_CTRL_1_ATC_ADDR_START);
   GAIN_CTRL_1->ATC_ADDR_END (MIN_rgGAIN_CTRL_1_ATC_ADDR_END);
   GAIN_CTRL_1->ATC_STEP_TIME (MIN_rgGAIN_CTRL_1_ATC_STEP_TIME);
   GAIN_CTRL_1->ATCE (MIN_rgGAIN_CTRL_1_ATCE);
   ptr_register.push_back (GAIN_CTRL_1->GetPtrRegister());

   WIN_1_X = new CWIN_1_X	(ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_1_X);
   WIN_1_X->WIN_1_START (MIN_rgWIN_1_X_WIN_1_START);
   WIN_1_X->WIN_1_LENGTH (MIN_rgWIN_1_X_WIN_1_LENGTH);
   ptr_register.push_back (WIN_1_X->GetPtrRegister());

   WIN_2_X = new CWIN_2_X	(ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_2_X);
   WIN_2_X->WIN_2_START (MIN_rgWIN_2_X_WIN_2_START);
   WIN_2_X->WIN_2_LENGTH (MIN_rgWIN_2_X_WIN_2_LENGTH);
   ptr_register.push_back (WIN_2_X->GetPtrRegister());

   WIN_3_X = new CWIN_3_X	(ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_3_X);
   WIN_3_X->WIN_3_START (MIN_rgWIN_3_X_WIN_3_START);
   WIN_3_X->WIN_3_LENGTH (MIN_rgWIN_3_X_WIN_3_LENGTH);
   ptr_register.push_back (WIN_3_X->GetPtrRegister());

   WIN_2_1_Y = new CWIN_2_1_Y (ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_2_1_Y);
   WIN_2_1_Y->WIN_1_THRHLD (MIN_rgWIN_2_1_Y_WIN_1_THRHLD);
   WIN_2_1_Y->WIN_2_THRHLD (MIN_rgWIN_2_1_Y_WIN_2_THRHLD);
   ptr_register.push_back (WIN_2_1_Y->GetPtrRegister());

   WIN_CTRL_3_Y = new CWIN_CTRL_3_Y (ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_CTRL_3_Y);
	WIN_CTRL_3_Y->WIN_3_THRHLD (MIN_rgWIN_CTRL_3_Y_WIN_3_THRHLD);
	WIN_CTRL_3_Y->W_MAX_MIN_0 (MIN_rgWIN_CTRL_3_Y_W_MAX_MIN);
	WIN_CTRL_3_Y->W_MAX_MIN_1 (MIN_rgWIN_CTRL_3_Y_W_MAX_MIN);
	WIN_CTRL_3_Y->W_MAX_MIN_2 (MIN_rgWIN_CTRL_3_Y_W_MAX_MIN);
	WIN_CTRL_3_Y->W_P_N_G_0 (MIN_rgWIN_CTRL_3_Y_W_P_N_G);
	WIN_CTRL_3_Y->W_P_N_G_1 (MIN_rgWIN_CTRL_3_Y_W_P_N_G);
	WIN_CTRL_3_Y->W_P_N_G_2 (MIN_rgWIN_CTRL_3_Y_W_P_N_G);
	WIN_CTRL_3_Y->W_FLK_0 (MIN_rgWIN_CTRL_3_Y_W_FLK);
	WIN_CTRL_3_Y->W_FLK_1 (MIN_rgWIN_CTRL_3_Y_W_FLK);
	WIN_CTRL_3_Y->W_FLK_2 (MIN_rgWIN_CTRL_3_Y_W_FLK);
	WIN_CTRL_3_Y->W_LNK (MIN_rgWIN_CTRL_3_Y_W_LNK);
	WIN_CTRL_3_Y->W_EN_0 (MIN_rgWIN_CTRL_3_Y_W_EN);
	WIN_CTRL_3_Y->W_EN_1 (MIN_rgWIN_CTRL_3_Y_W_EN);
	WIN_CTRL_3_Y->W_EN_2 (MIN_rgWIN_CTRL_3_Y_W_EN);
   ptr_register.push_back (WIN_CTRL_3_Y->GetPtrRegister());

   this->fir_coefficients.resize(DSC_FIR_COEF_NUM);
   this->fir_coefficients_fft.resize(DSC_FIR_COEF_NUM);
   this->sw_fir_coefficients.resize(DSC_SW_FIR_COEF_NUM);
   this->sw_fir_coefficients_fft.resize(DSC_SW_FIR_COEF_NUM);
   this->fir_factor = 1;
   this->sw_fir_factor = 1;

//   TGC = new CMEM(DSC_TGCPoints_Offset, DSC_TGCPoints_Size);
   this->update_tgc = 1;

   LoadDefaultConfig();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CChannel::~CChannel()
{
	delete MISC_CHANNEL;
   delete FILT;
   delete PULSER;
   delete ACQ_CTRL;
   delete ACQ_DELAY;
   delete ECHO_CTRL_0;
   delete ECHO_CTRL_1;
   delete MULTITRACE;
   delete GAIN_CTRL_0;
   delete GAIN_CTRL_1;
   delete WIN_1_X;
   delete WIN_2_X;
   delete WIN_3_X;
   delete WIN_2_1_Y;
   delete WIN_CTRL_3_Y;
//   delete TGC;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CChannel::LoadDefaultConfig (void)
{
   MISC_CHANNEL->RED_FACTOR (RST_MISC_CHANNEL_RED_FACTOR);
   MISC_CHANNEL->EMIT_CH (RST_MISC_CHANNEL_EMIT_CH);
   MISC_CHANNEL->EMIT_CH (RST_MISC_CHANNEL_EMIT_CH);
   MISC_CHANNEL->NXT_PROG (RST_MISC_CHANNEL_NXT_PROG);
   MISC_CHANNEL->NIAS (RST_MISC_CHANNEL_NIAS);
   MISC_CHANNEL->AT (RST_MISC_CHANNEL_AT);
   MISC_CHANNEL->HILO (RST_MISC_CHANNEL_HILO);
   MISC_CHANNEL->VID_RF (RST_MISC_CHANNEL_VID_RF);
   MISC_CHANNEL->COMPE (RST_MISC_CHANNEL_COMPE);
   MISC_CHANNEL->CONT (RST_MISC_CHANNEL_CONT);

//   FILT->COEF_PTR (ch * Round32u(DSC_FIRCoefficients_Size / (2 * DSCHW_N_CHANNEL)));
   FILT->N_COEF (RST_FILT_N_COEF);
   FILT->LOAD (RST_FILT_LOAD);

	PULSER->PULSE_P_WIDTH (RST_PULSER_PULSE_P_WIDTH);
	PULSER->PULSE_N_WIDTH (RST_PULSER_PULSE_N_WIDTH);
	PULSER->TRAIN_LENGTH (RST_PULSER_TRAIN_LENGTH);
	PULSER->PUL_MOD (RST_PULSER_PUL_MOD);
	PULSER->PULSER_PRESCALER (RST_PULSER_PRESCALER);

	ACQ_CTRL->SCAN_LENGTH (RST_ACQ_CTRL_SCAN_LENGTH);
	ACQ_CTRL->DECIMATE_FACTOR (RST_ACQ_CTRL_DECIMATE_FACTOR);

	ACQ_DELAY->ACQ_DELAY (RST_ACQ_DELAY_ACQ_DELAY);

	ECHO_CTRL_0->ECHO_DELAY (RST_ECHO_CTRL_0_ECHO_DELAY);
	ECHO_CTRL_0->ECHO_MAX_TIME (RST_ECHO_CTRL_0_ECHO_MAX_TIME);

   ECHO_CTRL_1->ECHO_THRHD (RST_ECHO_CTRL_1_ECHO_THRHD);
   ECHO_CTRL_1->ECHO_POS (RST_ECHO_CTRL_1_ECHO_POS);
   ECHO_CTRL_1->ECHOE (RST_ECHO_CTRL_1_ECHOE);

   MULTITRACE->THOLD (RST_MULTITRACE_THOLD);
   MULTITRACE->N_MEAN (RST_MULTITRACE_N_MEAN);
   MULTITRACE->N_EMI (RST_MULTITRACE_N_EMI);
   MULTITRACE->MULTITRACE_CONF (RST_MULTITRACE_MULTITRACE_CONF);

   GAIN_CTRL_0->STATIC_DIGITAL_GAIN (RST_GAIN_CTRL_0_STATIC_DIGITAL_GAIN);
   GAIN_CTRL_0->STATIC_ANALOG_GAIN (RST_GAIN_CTRL_0_STATIC_ANALOG_GAIN);
   GAIN_CTRL_0->ATC_STATIC_STEPS (RST_GAIN_CTRL_0_ATC_STATIC_STEPS);

   GAIN_CTRL_1->ATC_ADDR_START (RST_GAIN_CTRL_1_ATC_ADDR_START);
   GAIN_CTRL_1->ATC_ADDR_END (RST_GAIN_CTRL_1_ATC_ADDR_END);
   GAIN_CTRL_1->ATC_STEP_TIME (RST_GAIN_CTRL_1_ATC_STEP_TIME);
   GAIN_CTRL_1->ATCE (RST_GAIN_CTRL_1_ATCE);

   WIN_1_X->WIN_1_START (RST_WIN_1_X_WIN_1_START);
   WIN_1_X->WIN_1_LENGTH (RST_WIN_1_X_WIN_1_LENGTH);

   WIN_2_X->WIN_2_START (RST_WIN_2_X_WIN_2_START);
   WIN_2_X->WIN_2_LENGTH (RST_WIN_2_X_WIN_2_LENGTH);

   WIN_3_X->WIN_3_START (RST_WIN_3_X_WIN_3_START);
   WIN_3_X->WIN_3_LENGTH (RST_WIN_3_X_WIN_3_LENGTH);

   WIN_2_1_Y->WIN_1_THRHLD (RST_WIN_2_1_Y_WIN_1_THRHLD);
   WIN_2_1_Y->WIN_2_THRHLD (RST_WIN_2_1_Y_WIN_2_THRHLD);

	WIN_CTRL_3_Y->WIN_3_THRHLD (RST_WIN_CTRL_3_Y_WIN_3_THRHLD);
	WIN_CTRL_3_Y->W_MAX_MIN_0 (RST_WIN_CTRL_3_Y_W_MAX_MIN);
	WIN_CTRL_3_Y->W_MAX_MIN_1 (RST_WIN_CTRL_3_Y_W_MAX_MIN);
	WIN_CTRL_3_Y->W_MAX_MIN_2 (RST_WIN_CTRL_3_Y_W_MAX_MIN);
	WIN_CTRL_3_Y->W_P_N_G_0 (RST_WIN_CTRL_3_Y_W_P_N_G);
	WIN_CTRL_3_Y->W_P_N_G_1 (RST_WIN_CTRL_3_Y_W_P_N_G);
	WIN_CTRL_3_Y->W_P_N_G_2 (RST_WIN_CTRL_3_Y_W_P_N_G);
	WIN_CTRL_3_Y->W_FLK_0 (RST_WIN_CTRL_3_Y_W_FLK);
	WIN_CTRL_3_Y->W_FLK_1 (RST_WIN_CTRL_3_Y_W_FLK);
	WIN_CTRL_3_Y->W_FLK_2 (RST_WIN_CTRL_3_Y_W_FLK);
	WIN_CTRL_3_Y->W_LNK (RST_WIN_CTRL_3_Y_W_LNK);
	WIN_CTRL_3_Y->W_EN_0 (RST_WIN_CTRL_3_Y_W_EN);
	WIN_CTRL_3_Y->W_EN_1 (RST_WIN_CTRL_3_Y_W_EN);
	WIN_CTRL_3_Y->W_EN_2 (RST_WIN_CTRL_3_Y_W_EN);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint32 CChannel::GetRegister (int reg)
{
uint32 result;

   switch(reg)
   {
   case 0: result = MISC_CHANNEL->GetRegister(); break;
   case 1: result = FILT->GetRegister(); break;
   case 2: result = PULSER->GetRegister(); break;
   case 3: result = ACQ_CTRL->GetRegister(); break;
   case 4: result = ACQ_DELAY->GetRegister(); break;
   case 5: result = ECHO_CTRL_0->GetRegister(); break;
   case 6: result = ECHO_CTRL_1->GetRegister(); break;
   case 7: result = MULTITRACE->GetRegister(); break;
   case 8: result = GAIN_CTRL_0->GetRegister(); break;
   case 9: result = GAIN_CTRL_1->GetRegister(); break;
   case 10: result = WIN_1_X->GetRegister(); break;
   case 11: result = WIN_2_X->GetRegister(); break;
   case 12: result = WIN_3_X->GetRegister(); break;
   case 13: result = WIN_2_1_Y->GetRegister(); break;
   case 14: result = WIN_CTRL_3_Y->GetRegister(); break;
   default: result = ELOG(charEHW_NO_REG,EHW_NO_REG); break;
   }
   return result;
//	if (reg < 0 && reg >= ptr_register.size()) {return ELOG(charEHW_NO_REG,EHW_NO_REG)}
//   return *(ptr_register[reg]);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint32 CChannel::SetRegister (uint32 data, int reg)
{
   switch(reg)
   {
   case 0: MISC_CHANNEL->SetRegister(data); break;
   case 1: FILT->SetRegister(data); break;
   case 2: PULSER->SetRegister(data); break;
   case 3: ACQ_CTRL->SetRegister(data); break;
   case 4: ACQ_DELAY->SetRegister(data); break;
   case 5: ECHO_CTRL_0->SetRegister(data); break;
   case 6: ECHO_CTRL_1->SetRegister(data); break;
   case 7: MULTITRACE->SetRegister(data); break;
   case 8: GAIN_CTRL_0->SetRegister(data); break;
   case 9: GAIN_CTRL_1->SetRegister(data); break;
   case 10: WIN_1_X->SetRegister(data); break;
   case 11: WIN_2_X->SetRegister(data); break;
   case 12: WIN_3_X->SetRegister(data); break;
   case 13: WIN_2_1_Y->SetRegister(data); break;
   case 14: WIN_CTRL_3_Y->SetRegister(data); break;
   default: return ELOG(charEHW_NO_REG,EHW_NO_REG); break;
   }
//	if (reg < 0 && reg >= ptr_register.size()) {return ELOG(charEHW_NO_REG,EHW_NO_REG)}
//   *(ptr_register[reg]) = data;
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CChannel::CopyRegisters(CChannel *src)
{
   if (src == NULL) return ELOG(charEHW_RANGO, EHW_RANGO);
   MISC_CHANNEL->SetRegister(src->MISC_CHANNEL->GetRegister());
   FILT->SetRegister(src->FILT->GetRegister());
   PULSER->SetRegister(src->PULSER->GetRegister());
   ACQ_CTRL->SetRegister(src->ACQ_CTRL->GetRegister());
   ACQ_DELAY->SetRegister(src->ACQ_DELAY->GetRegister());
   ECHO_CTRL_0->SetRegister(src->ECHO_CTRL_0->GetRegister());
   ECHO_CTRL_1->SetRegister(src->ECHO_CTRL_1->GetRegister());
   MULTITRACE->SetRegister(src->MULTITRACE->GetRegister());
   GAIN_CTRL_0->SetRegister(src->GAIN_CTRL_0->GetRegister());
   GAIN_CTRL_1->SetRegister(src->GAIN_CTRL_1->GetRegister());
   WIN_1_X->SetRegister(src->WIN_1_X->GetRegister());
   WIN_2_X->SetRegister(src->WIN_2_X->GetRegister());
   WIN_3_X->SetRegister(src->WIN_3_X->GetRegister());
   WIN_2_1_Y->SetRegister(src->WIN_2_1_Y->GetRegister());
   WIN_CTRL_3_Y->SetRegister(src->WIN_CTRL_3_Y->GetRegister());
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CChannel::Update (void)
{
	MISC_CHANNEL->SetUpdate();
   FILT->SetUpdate();
	PULSER->SetUpdate();
	ACQ_CTRL->SetUpdate();
	ACQ_DELAY->SetUpdate();
	ECHO_CTRL_0->SetUpdate();
	ECHO_CTRL_1->SetUpdate();
	MULTITRACE->SetUpdate();
	GAIN_CTRL_0->SetUpdate();
	GAIN_CTRL_1->SetUpdate();
	WIN_1_X->SetUpdate();
	WIN_2_X->SetUpdate();
	WIN_3_X->SetUpdate();
	WIN_2_1_Y->SetUpdate();
	WIN_CTRL_3_Y->SetUpdate();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CChannel::WR(int check_update)
{
int result;

	if ((result = MISC_CHANNEL->WR(check_update)) < 0) return RLOG(result);
   if ((result = FILT->WR(check_update)) < 0) return RLOG(result);
	if ((result = PULSER->WR(check_update)) < 0) return RLOG(result);
	if ((result = ACQ_CTRL->WR(check_update)) < 0) return RLOG(result);
	if ((result = ACQ_DELAY->WR(check_update)) < 0) return RLOG(result);
	if ((result = ECHO_CTRL_0->WR(check_update)) < 0) return RLOG(result);
	if ((result = ECHO_CTRL_1->WR(check_update)) < 0) return RLOG(result);
	if ((result = MULTITRACE->WR(check_update)) < 0) return RLOG(result);
	if ((result = GAIN_CTRL_0->WR(check_update)) < 0) return RLOG(result);
	if ((result = GAIN_CTRL_1->WR(check_update)) < 0) return RLOG(result);
	if ((result = WIN_1_X->WR(check_update)) < 0) return RLOG(result);
	if ((result = WIN_2_X->WR(check_update)) < 0) return RLOG(result);
	if ((result = WIN_3_X->WR(check_update)) < 0) return RLOG(result);
	if ((result = WIN_2_1_Y->WR(check_update)) < 0) return RLOG(result);
	if ((result = WIN_CTRL_3_Y->WR(check_update)) < 0) return RLOG(result);
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CChannel::OnChange(void)
{
	if (MISC_CHANNEL->OnChange()) return 1;
	if (FILT->OnChange()) return 1;
	if (PULSER->OnChange()) return 1;
	if (ACQ_CTRL->OnChange()) return 1;
	if (ACQ_DELAY->OnChange()) return 1;
	if (ECHO_CTRL_0->OnChange()) return 1;
	if (ECHO_CTRL_1->OnChange()) return 1;
	if (MULTITRACE->OnChange()) return 1;
	if (GAIN_CTRL_0->OnChange()) return 1;
	if (GAIN_CTRL_1->OnChange()) return 1;
	if (WIN_1_X->OnChange()) return 1;
	if (WIN_2_X->OnChange()) return 1;
	if (WIN_3_X->OnChange()) return 1;
	if (WIN_2_1_Y->OnChange()) return 1;
	if (WIN_CTRL_3_Y->OnChange()) return 1;
   return update_tgc;
//	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CChannel::SetGateEnable (int gate, int data)
{
	if (gate < 0 || gate >= DSCHW_N_GATES) return ELOG(charEHW_GATE, EHW_GATE);
	if (data < 0 || data > 1) return ELOG(charEHW_RANGO,EHW_RANGO);
	switch(gate)
	{
	case 0: WIN_CTRL_3_Y->W_EN_0(data); break;
	case 1: WIN_CTRL_3_Y->W_EN_1(data); break;
	case 2: WIN_CTRL_3_Y->W_EN_2(data); break;
	}
//   gate_enable_[gate] = data;
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CChannel::GetGateEnable (int gate)
{
int result = 0;

	if (gate < 0 || gate >= DSCHW_N_GATES) return ELOG(charEHW_RANGO,EHW_RANGO);
	switch(gate)
	{
	case 0: result = WIN_CTRL_3_Y->W_EN_0(); break;
	case 1: result = WIN_CTRL_3_Y->W_EN_1(); break;
	case 2: result = WIN_CTRL_3_Y->W_EN_2(); break;
	}
	return result;
}
// -----------------------------------------------------------------------------
/**
 	0 -> Minimum
	1 -> Maximum
	2 -> Positive Edge
	3 -> Negative Edge
*/
// -----------------------------------------------------------------------------
int CChannel::SetGateType (int gate, int data)
{
uint32 flk, max_min;

	if (gate < 0 || gate >= DSCHW_N_GATES) return ELOG(charEHW_GATE, EHW_GATE);
	switch(data)
	{
	// Minimum
	case 0:
		flk = 0;			// No Edge
		max_min = 1;	// Minimum
		break;
	// Maximum
	case 1:
		flk = 0;			// No Edge
		max_min = 0;	// Maximum
		break;
	// Positive Edge
	case 2:
		flk = 1;			// Edge
		max_min = 0;	// Maximum
		break;
	// Negative Edge
	case 3:
		flk = 1;			// Edge
		max_min = 1;	// Minimum
		break;
	default: return ELOG(charEHW_RANGO,EHW_RANGO); break;
	}
	switch(gate)
	{
	case 0:
		WIN_CTRL_3_Y->W_FLK_0(flk);
		WIN_CTRL_3_Y->W_MAX_MIN_0(max_min);
		break;
	case 1:
		WIN_CTRL_3_Y->W_FLK_1(flk);
		WIN_CTRL_3_Y->W_MAX_MIN_1(max_min);
		break;
	case 2:
		WIN_CTRL_3_Y->W_FLK_2(flk);
		WIN_CTRL_3_Y->W_MAX_MIN_2(max_min);
		break;
	}
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**
  	0 -> Minimum
	1 -> Maximum
	2 -> Positive Edge
	3 -> Negative Edge
*/
// -----------------------------------------------------------------------------
int CChannel::GetGateType (int gate)
{
int result = 0;
uint32 flk, max_min;

	if (gate < 0 || gate >= DSCHW_N_GATES) return ELOG(charEHW_GATE, EHW_GATE);
	switch(gate)
	{
	case 0:
		flk = WIN_CTRL_3_Y->W_FLK_0();
		max_min = WIN_CTRL_3_Y->W_MAX_MIN_0();
		break;
	case 1:
		flk = WIN_CTRL_3_Y->W_FLK_1();
		max_min = WIN_CTRL_3_Y->W_MAX_MIN_1();
		break;
	case 2:
		flk = WIN_CTRL_3_Y->W_FLK_2();
		max_min = WIN_CTRL_3_Y->W_MAX_MIN_2();
		break;
	}
	if (flk == 0 && max_min == 1) result = 0;
	else if (flk == 0 && max_min == 0) result = 1;
	else if (flk == 1 && max_min == 0) result = 2;
	else if (flk == 1 && max_min == 1) result = 3;
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CChannel::SetRegister_Address (uint32 data, uint16 address)
{
int found = 0;

	if (MISC_CHANNEL->GetAddress() == address)
      {MISC_CHANNEL->SetRegister(data); found = 1;}
	if (!found && FILT->GetAddress() == address)
      {FILT->SetRegister(data); found = 1;}
	if (!found && PULSER->GetAddress() == address)
      {PULSER->SetRegister(data); found = 1;}
	if (!found && ACQ_CTRL->GetAddress() == address)
      {ACQ_CTRL->SetRegister(data); found = 1;}
	if (!found && ACQ_DELAY->GetAddress() == address)
      {ACQ_DELAY->SetRegister(data); found = 1;}
	if (!found && ECHO_CTRL_0->GetAddress() == address)
      {ECHO_CTRL_0->SetRegister(data); found = 1;}
	if (!found && ECHO_CTRL_1->GetAddress() == address)
      {ECHO_CTRL_1->SetRegister(data); found = 1;}
	if (!found && MULTITRACE->GetAddress() == address)
      {MULTITRACE->SetRegister(data); found = 1;}
	if (!found && GAIN_CTRL_0->GetAddress() == address)
      {GAIN_CTRL_0->SetRegister(data); found = 1;}
	if (!found && GAIN_CTRL_1->GetAddress() == address)
      {GAIN_CTRL_1->SetRegister(data); found = 1;}
	if (!found && WIN_1_X->GetAddress() == address)
      {WIN_1_X->SetRegister(data); found = 1;}
	if (!found && WIN_2_X->GetAddress() == address)
      {WIN_2_X->SetRegister(data); found = 1;}
	if (!found && WIN_3_X->GetAddress() == address)
      {WIN_3_X->SetRegister(data); found = 1;}
	if (!found && WIN_2_1_Y->GetAddress() == address)
      {WIN_2_1_Y->SetRegister(data); found = 1;}
	if (!found && WIN_CTRL_3_Y->GetAddress() == address)
      {WIN_CTRL_3_Y->SetRegister(data); found = 1;}
   return found;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CChannel::PrintFileConfig (FILE *f)
{
 int i;

   if (f == NULL) return;

   if (MISC_CHANNEL != NULL)
   {
      fprintf(f, "\r\n   MISC_CHANNEL [Addr.%d] = 0x%08X", MISC_CHANNEL->GetAddress(), MISC_CHANNEL->GetRegister());
      fprintf(f, "\r\n            (%d) RED_FACTOR", MISC_CHANNEL->RED_FACTOR());
      fprintf(f, "\r\n            (%d) EMIT_CH", MISC_CHANNEL->EMIT_CH());
      fprintf(f, "\r\n            (%d) RECV_CH", MISC_CHANNEL->RECV_CH());
      fprintf(f, "\r\n            (%d) NXT_PROG", MISC_CHANNEL->NXT_PROG());
      fprintf(f, "\r\n            (%d) NIAS", MISC_CHANNEL->NIAS());
      fprintf(f, "\r\n            (%d) AT", MISC_CHANNEL->AT());
      fprintf(f, "\r\n            (%d) HILO", MISC_CHANNEL->HILO());
      fprintf(f, "\r\n            (%d) VID_RF", MISC_CHANNEL->VID_RF());
      fprintf(f, "\r\n            (%d) COMPE", MISC_CHANNEL->COMPE());
      fprintf(f, "\r\n            (%d) CONT", MISC_CHANNEL->CONT());
      fprintf(f, "\r\n");
   }
   if (FILT != NULL)
   {
      fprintf(f, "\r\n   FILT [Addr.%d] = 0x%08X", FILT->GetAddress(), FILT->GetRegister());
      fprintf(f, "\r\n            (%d) COEF_PTR", FILT->COEF_PTR());
      fprintf(f, "\r\n            (%d) N_COEF", FILT->N_COEF());
      fprintf(f, "\r\n            (%d) LOAD", FILT->LOAD());
      fprintf(f, "\r\n");
   }
   if (PULSER != NULL)
   {
      fprintf(f, "\r\n   PULSER [Addr.%d] = 0x%08X", PULSER->GetAddress(), PULSER->GetRegister());
      fprintf(f, "\r\n            (%d) PULSE_P_WIDTH", PULSER->PULSE_P_WIDTH());
      fprintf(f, "\r\n            (%d) PULSE_N_WIDTH", PULSER->PULSE_N_WIDTH());
      fprintf(f, "\r\n            (%d) TRAIN_LENGTH", PULSER->TRAIN_LENGTH());
      fprintf(f, "\r\n            (%d) PUL_MOD", PULSER->PUL_MOD());
      fprintf(f, "\r\n            (%d) PULSER_PRESCALER", PULSER->PULSER_PRESCALER());
      fprintf(f, "\r\n");
   }
   if (ACQ_CTRL != NULL)
   {
      fprintf(f, "\r\n   ACQ_CTRL [Addr.%d] = 0x%08X", ACQ_CTRL->GetAddress(), ACQ_CTRL->GetRegister());
      fprintf(f, "\r\n            (%d) SCAN_LENGTH", ACQ_CTRL->SCAN_LENGTH());
      fprintf(f, "\r\n            (%d) DECIMATE_FACTOR", ACQ_CTRL->DECIMATE_FACTOR());
      fprintf(f, "\r\n");
   }
   if (ACQ_DELAY != NULL)
   {
      fprintf(f, "\r\n   ACQ_DELAY [Addr.%d] = 0x%08X", ACQ_DELAY->GetAddress(), ACQ_DELAY->GetRegister());
      fprintf(f, "\r\n            (%d) ACQ_DELAY", ACQ_DELAY->ACQ_DELAY());
      fprintf(f, "\r\n");
   }
   if (ECHO_CTRL_0 != NULL)
   {
      fprintf(f, "\r\n   ECHO_CTRL_0 [Addr.%d] = 0x%08X", ECHO_CTRL_0->GetAddress(), ECHO_CTRL_0->GetRegister());
      fprintf(f, "\r\n            (%d) ECHO_DELAY", ECHO_CTRL_0->ECHO_DELAY());
      fprintf(f, "\r\n            (%d) ECHO_MAX_TIME", ECHO_CTRL_0->ECHO_MAX_TIME());
      fprintf(f, "\r\n");
   }
   if (ECHO_CTRL_1 != NULL)
   {
      fprintf(f, "\r\n   ECHO_CTRL_1 [Addr.%d] = 0x%08X", ECHO_CTRL_1->GetAddress(), ECHO_CTRL_1->GetRegister());
      fprintf(f, "\r\n            (%d) ECHO_THRHD", ECHO_CTRL_1->ECHO_THRHD());
      fprintf(f, "\r\n            (%d) ECHO_POS", ECHO_CTRL_1->ECHO_POS());
      fprintf(f, "\r\n            (%d) ECHOE", ECHO_CTRL_1->ECHOE());
      fprintf(f, "\r\n");
   }
   if (MULTITRACE != NULL)
   {
      fprintf(f, "\r\n   MULTITRACE [Addr.%d] = 0x%08X", MULTITRACE->GetAddress(), MULTITRACE->GetRegister());
      fprintf(f, "\r\n            (%d) THOLD", MULTITRACE->THOLD());
      fprintf(f, "\r\n            (%d) N_MEAN", MULTITRACE->N_MEAN());
      fprintf(f, "\r\n            (%d) N_EMI", MULTITRACE->N_EMI());
      fprintf(f, "\r\n            (%d) MULTITRACE_CONF", MULTITRACE->MULTITRACE_CONF());
      fprintf(f, "\r\n");
   }
   if (GAIN_CTRL_0 != NULL)
   {
      fprintf(f, "\r\n   GAIN_CTRL_0 [Addr.%d] = 0x%08X", GAIN_CTRL_0->GetAddress(), GAIN_CTRL_0->GetRegister());
      fprintf(f, "\r\n            (%d) STATIC_DIGITAL_GAIN", GAIN_CTRL_0->STATIC_DIGITAL_GAIN());
      fprintf(f, "\r\n            (%d) STATIC_ANALOG_GAIN", GAIN_CTRL_0->STATIC_ANALOG_GAIN());
      fprintf(f, "\r\n            (%d) ATC_STATIC_STEPS", GAIN_CTRL_0->ATC_STATIC_STEPS());
      fprintf(f, "\r\n");
   }
   if (GAIN_CTRL_1 != NULL)
   {
      fprintf(f, "\r\n   GAIN_CTRL_1 [Addr.%d] = 0x%08X", GAIN_CTRL_1->GetAddress(), GAIN_CTRL_1->GetRegister());
      fprintf(f, "\r\n            (%d) ATC_ADDR_START", GAIN_CTRL_1->ATC_ADDR_START());
      fprintf(f, "\r\n            (%d) ATC_ADDR_END", GAIN_CTRL_1->ATC_ADDR_END());
      fprintf(f, "\r\n            (%d) ATC_STEP_TIME", GAIN_CTRL_1->ATC_STEP_TIME());
      fprintf(f, "\r\n            (%d) ATCE", GAIN_CTRL_1->ATCE());
      fprintf(f, "\r\n");
   }
   if (WIN_1_X != NULL)
   {
      fprintf(f, "\r\n   WIN_1_X [Addr.%d] = 0x%08X", WIN_1_X->GetAddress(), WIN_1_X->GetRegister());
      fprintf(f, "\r\n            (%d) WIN_1_START", WIN_1_X->WIN_1_START());
      fprintf(f, "\r\n            (%d) WIN_1_LENGTH", WIN_1_X->WIN_1_LENGTH());
      fprintf(f, "\r\n");
   }
   if (WIN_2_X != NULL)
   {
      fprintf(f, "\r\n   WIN_2_X [Addr.%d] = 0x%08X", WIN_2_X->GetAddress(), WIN_2_X->GetRegister());
      fprintf(f, "\r\n            (%d) WIN_2_START", WIN_2_X->WIN_2_START());
      fprintf(f, "\r\n            (%d) WIN_2_LENGTH", WIN_2_X->WIN_2_LENGTH());
      fprintf(f, "\r\n");
   }
   if (WIN_3_X != NULL)
   {
      fprintf(f, "\r\n   WIN_3_X [Addr.%d] = 0x%08X", WIN_3_X->GetAddress(), WIN_3_X->GetRegister());
      fprintf(f, "\r\n            (%d) WIN_2_START", WIN_3_X->WIN_3_START());
      fprintf(f, "\r\n            (%d) WIN_2_LENGTH", WIN_3_X->WIN_3_LENGTH());
      fprintf(f, "\r\n");
   }
   if (WIN_2_1_Y != NULL)
   {
      fprintf(f, "\r\n   WIN_2_1_Y [Addr.%d] = 0x%08X", WIN_2_1_Y->GetAddress(), WIN_2_1_Y->GetRegister());
      fprintf(f, "\r\n            (%d) WIN_1_THRHLD", WIN_2_1_Y->WIN_1_THRHLD());
      fprintf(f, "\r\n            (%d) WIN_2_THRHLD", WIN_2_1_Y->WIN_2_THRHLD());
      fprintf(f, "\r\n");
   }
   if (tgc.size() > 0)
   {
      fprintf(f, "\r\n   TGC Curve = ");
      for (i=0; i<tgc.size(); i++) fprintf(f, " 0x%02X", (int)tgc[i]);
   }
   else fprintf(f, "\r\n   TGC Curve = Null");
}


