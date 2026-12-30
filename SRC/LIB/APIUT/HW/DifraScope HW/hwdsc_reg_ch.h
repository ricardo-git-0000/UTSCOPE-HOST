#ifndef hwdsc_reg_chH
#define hwdsc_reg_chH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================
#include "hwdsc_reg.h"
#include "utils.h"
#include "tad.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define DSC_PRESCALER_ACQ_DELAY  			100	// 100 ns
#define DSC_C_DAC_T_WP                      100	// 100 ns
#define DSC_PRESCALER_ECHO_DELAY_FACTOR   1000	// 1 us
#define DSC_PRESCALER_ECHO_FACTOR 		   1000	// 1 us
#define DSC_PRESCALER_THOLD_FACTOR 		   1  	// 1 us
#define DSC_PRESCALER_DYNAMIC_GAIN 		   100	// 100 ns
#define DSC_PRESCALER_PULSER				   5		// 5 ns
#define DSC_OFFSET_PULSER		            5     // 72 ns Versión anterior a HWv0.1.8
                                                // 5 ns Versión igual y posterior a HWv0.1.8
#define DSC_MIN_SAMPLES_GATE	0
#define DSC_MAX_SAMPLES_GATE	0xFFFF

#define DSC_N_REG_CHANNEL	16

// _____________________________________________________________________________
// ------ D I R E C C I O N   R E G I S T R O S
// =============================================================================

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ R E G I S T R O S   D E   C A D A    C A N A L
// =============================================================================

// (Dir: 0) (RD/WR) MISC_CHANNEL:
// -----------------------------------------------------------------------------
typedef union rgMISC_CHANNEL {
	uint32 REG;
	struct {
		uint32 RED_FACTOR	:8;  // Bit[0:7]:
		uint32 EMIT_CH		:5;  // Bit[8:12]:
		uint32 RECV_CH		:5;  // Bit[13:17]:
      uint32 NXT_PROG	:5;  // Bit[18:22]:
      uint32 NOP			:3;  // Bit[23:25]: Reservado
      uint32 NIAS			:1;  // Bit[26]:
      uint32 AT			:1;  // Bit[27]:
      uint32 HILO			:1;  // Bit[28]:
      uint32 VID_RF		:1;  // Bit[29]:
      uint32 COMPE		:1;  // Bit[30]:
      uint32 CONT			:1;  // Bit[31]:
	} BIT;
} rgMISC_CHANNEL;

#define MIN_rgMISC_CHANNEL_RED_FACTOR	1
#define MAX_rgMISC_CHANNEL_RED_FACTOR	255
#define RST_MISC_CHANNEL_RED_FACTOR		1

#define MIN_rgMISC_CHANNEL_EMIT_CH		0
#define MAX_rgMISC_CHANNEL_EMIT_CH		31
#define RST_MISC_CHANNEL_EMIT_CH			0

#define MIN_rgMISC_CHANNEL_RECV_CH		0
#define MAX_rgMISC_CHANNEL_RECV_CH		31
#define RST_MISC_CHANNEL_RECV_CH			0

#define MIN_rgMISC_CHANNEL_NXT_PROG		0
#define MAX_rgMISC_CHANNEL_NXT_PROG		31
#define RST_MISC_CHANNEL_NXT_PROG		0

#define MIN_rgMISC_CHANNEL_NIAS			0
#define MAX_rgMISC_CHANNEL_NIAS			1
#define RST_MISC_CHANNEL_NIAS				0

#define MIN_rgMISC_CHANNEL_AT				0
#define MAX_rgMISC_CHANNEL_AT				1
#define RST_MISC_CHANNEL_AT				0

#define MIN_rgMISC_CHANNEL_HILO			0
#define MAX_rgMISC_CHANNEL_HILO			1
#define RST_MISC_CHANNEL_HILO				0

#define MIN_rgMISC_CHANNEL_VID_RF		0
#define MAX_rgMISC_CHANNEL_VID_RF		1
#define RST_MISC_CHANNEL_VID_RF			0

#define MIN_rgMISC_CHANNEL_COMPE			0
#define MAX_rgMISC_CHANNEL_COMPE			1
#define RST_MISC_CHANNEL_COMPE			0

#define MIN_rgMISC_CHANNEL_CONT			0
#define MAX_rgMISC_CHANNEL_CONT			1
#define RST_MISC_CHANNEL_CONT				0

class CMISC_CHANNEL : public CRegister
{
	public:
   	CMISC_CHANNEL(uint16 dir);
      ~CMISC_CHANNEL() {};
   	int32 RED_FACTOR (uint32 data);
		int32 EMIT_CH (uint32 data);
		int32 RECV_CH (uint32 data);
      int32 NXT_PROG (uint32 data);
      int32 NIAS (uint32 data);
      int32 AT (uint32 data);
      int32 HILO (uint32 data);
      int32 VID_RF (uint32 data);
      int32 COMPE (uint32 data);
      int32 CONT (uint32 data);

//   	uint32 RED_FACTOR (void) {if (reg.BIT.RED_FACTOR > 2) return reg.BIT.RED_FACTOR; else return 2;}
   	uint32 RED_FACTOR (void) {return reg.BIT.RED_FACTOR;}
		uint32 EMIT_CH (void) {return reg.BIT.EMIT_CH;}
		uint32 RECV_CH (void) {return reg.BIT.RECV_CH;}
      uint32 NXT_PROG (void) {return reg.BIT.NXT_PROG;}
      uint32 NIAS (void) {return reg.BIT.NIAS;}
      uint32 AT (void) {return reg.BIT.AT;}
      uint32 HILO (void) {return reg.BIT.HILO;}
      uint32 VID_RF (void) {return reg.BIT.VID_RF;}
      uint32 COMPE (void) {return reg.BIT.COMPE;}
      uint32 CONT (void) {return reg.BIT.CONT;}
      uint32 GetRegister(void) { return reg.REG; }

   protected:
   	rgMISC_CHANNEL reg;
};

// (Dir: 1) (RD/WR) FILT:
// -----------------------------------------------------------------------------
typedef union rgFILT {
    uint32 REG;
	struct {
   	    uint32 COEF_PTR :11; // Bit[0:10]:
        uint32 NOP1		:5;  // Bit[11:15]: Reservado
        uint32 N_COEF	:4;  // Bit[16:19]:
        uint32 NOP2		:11; // Bit[20:30]: Reservado
        uint32 LOAD		:1;  // Bit[31]:
	} BIT;
} rgFILT;

#define MIN_rgFILT_COEF_PTR		0
#define MAX_rgFILT_COEF_PTR		2047
#define RST_FILT_COEF_PTR			0

#define MIN_rgFILT_N_COEF			1
#define MAX_rgFILT_N_COEF			15
#define RST_FILT_N_COEF				3

#define MIN_rgFILT_LOAD				0
#define MAX_rgFILT_LOAD				1
#define RST_FILT_LOAD				1

class CFILT : public CRegister
{
	public:
   	CFILT(uint16 dir);
      ~CFILT() {};
   	int32 COEF_PTR (uint32 data);
		int32 N_COEF (uint32 data);
		int32 LOAD (uint32 data);

   	uint32 COEF_PTR (void) {return reg.BIT.COEF_PTR;}
		uint32 N_COEF (void) {return reg.BIT.N_COEF;}
		uint32 LOAD (void) {return reg.BIT.LOAD;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgFILT reg;
};

// (Dir: 2) (RD/WR) PULSER:
// -----------------------------------------------------------------------------
typedef union rgPULSER {
	uint32 REG;
	struct {
   	uint32 PULSE_N_WIDTH	   :8; // Bit[0:7]:
		uint32 TRAIN_LENGTH	   :8; // Bit[8:15]:
		uint32 PUL_MOD			   :2; // Bit[16:17]:
   	uint32 PULSER_PRESCALER	:6; // Bit[18:23]:
   	uint32 PULSE_P_WIDTH	   :8; // Bit[24:31]:
	} BIT;
} rgPULSER;

#define MIN_rgPULSER_PULSE_N_WIDTH 	1
#define MAX_rgPULSER_PULSE_N_WIDTH 	254
#define RST_PULSER_PULSE_N_WIDTH		10

#define MIN_rgPULSER_PULSE_P_WIDTH 	1
#define MAX_rgPULSER_PULSE_P_WIDTH 	254
#define RST_PULSER_PULSE_P_WIDTH		10

#define MIN_rgPULSER_TRAIN_LENGTH	1
#define MAX_rgPULSER_TRAIN_LENGTH	255
#define RST_PULSER_TRAIN_LENGTH		1

#define MIN_rgPULSER_PUL_MOD			0
#define MAX_rgPULSER_PUL_MOD			3
#define RST_PULSER_PUL_MOD				0

#define MIN_rgPULSER_PRESCALER	   1
#define MAX_rgPULSER_PRESCALER	   0x3F
#define RST_PULSER_PRESCALER		   0x1

class CPULSER : public CRegister
{
	public:
   	CPULSER(uint16 dir);
      ~CPULSER() {};
   	int32 PULSE_P_WIDTH (uint32 data);
      int32 PULSE_N_WIDTH (uint32 data);
		int32 TRAIN_LENGTH (uint32 data);
		int32 PUL_MOD (uint32 data);
		int32 PULSER_PRESCALER (uint32 data);

   	uint32 PULSE_P_WIDTH (void) {return Round32u((float)reg.BIT.PULSE_P_WIDTH*(float)DSC_PRESCALER_PULSER);}
   	uint32 PULSE_N_WIDTH (void) {return Round32u((float)reg.BIT.PULSE_N_WIDTH*(float)DSC_PRESCALER_PULSER);}
		uint32 TRAIN_LENGTH (void) {return reg.BIT.TRAIN_LENGTH;}
		uint32 PUL_MOD (void) {return reg.BIT.PUL_MOD;}
		uint32 PULSER_PRESCALER (void) {return reg.BIT.PULSER_PRESCALER;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgPULSER reg;
};

// (Dir: 4) (RD/WR) ACQ_CTRL:
// -----------------------------------------------------------------------------
typedef union rgACQ_CTRL {
	uint32 REG;
	struct {
   	uint32 SCAN_LENGTH		:16; // Bit[0:15]:
		uint32 NOP					:4;  // Bit[16:19]: Reservado
      uint32 DECIMATE_FACTOR	:12; // Bit[20:31]:
	} BIT;
} rgACQ_CTRL;

#define MIN_rgACQ_CTRL_SCAN_LENGTH			3
#define MAX_rgACQ_CTRL_SCAN_LENGTH        65535//20480//16383
#define RST_ACQ_CTRL_SCAN_LENGTH				300

#define MIN_rgACQ_CTRL_DECIMATE_FACTOR		0
#define MAX_rgACQ_CTRL_DECIMATE_FACTOR		0xFFF
#define RST_ACQ_CTRL_DECIMATE_FACTOR		0

class CACQ_CTRL : public CRegister
{
	public:
   	CACQ_CTRL(uint16 dir);
      ~CACQ_CTRL() {};
   	int32 SCAN_LENGTH (uint32 data);
		int32 DECIMATE_FACTOR (uint32 data);

   	uint32 SCAN_LENGTH (void) {return reg.BIT.SCAN_LENGTH;}
		uint32 DECIMATE_FACTOR (void) {return reg.BIT.DECIMATE_FACTOR;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgACQ_CTRL reg;
};

// (Dir: 5) (RD/WR) ACQ_DELAY:
// -----------------------------------------------------------------------------
typedef union rgACQ_DELAY {
	uint32 REG;
	struct {
   	uint32 ACQ_DELAY	:18; // Bit[0:19]:
		uint32 NOP		 	:14; // Bit[20:31]: Reservado
	} BIT;
} rgACQ_DELAY;

#define MIN_rgACQ_DELAY_ACQ_DELAY		0
#define MAX_rgACQ_DELAY_ACQ_DELAY		0x3FFFF
#define RST_ACQ_DELAY_ACQ_DELAY			0

class CACQ_DELAY : public CRegister
{
	public:
   	CACQ_DELAY(uint16 dir);
      ~CACQ_DELAY() {};
   	int32 ACQ_DELAY (uint32 data);

   	uint32 ACQ_DELAY (void) {return reg.BIT.ACQ_DELAY;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgACQ_DELAY reg;
};

// (Dir: 6) (RD/WR) ECHO_CTRL_0:
// -----------------------------------------------------------------------------
typedef union rgECHO_CTRL_0 {
	uint32 REG;
	struct {
   	uint32 ECHO_DELAY		:16; // Bit[0:15]:
		uint32 ECHO_MAX_TIME	:16; // Bit[16:31]:
	} BIT;
} rgECHO_CTRL_0;

#define MIN_rgECHO_CTRL_0_ECHO_DELAY			0
#define MAX_rgECHO_CTRL_0_ECHO_DELAY			0xFFFF
#define RST_ECHO_CTRL_0_ECHO_DELAY				MIN_rgECHO_CTRL_0_ECHO_DELAY

#define MIN_rgECHO_CTRL_0_ECHO_MAX_TIME		0
#define MAX_rgECHO_CTRL_0_ECHO_MAX_TIME		0xFFFF
#define RST_ECHO_CTRL_0_ECHO_MAX_TIME			0 //xFFFF

class CECHO_CTRL_0 : public CRegister
{
	public:
   	CECHO_CTRL_0(uint16 dir);
      ~CECHO_CTRL_0() {};
   	int32 ECHO_DELAY (uint32 data);
   	int32 ECHO_MAX_TIME (uint32 data);

   	uint32 ECHO_DELAY (void) {return reg.BIT.ECHO_DELAY;}
   	uint32 ECHO_MAX_TIME (void) {return reg.BIT.ECHO_MAX_TIME;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgECHO_CTRL_0 reg;
};

// (Dir: 7) (RD/WR) ECHO_CTRL_1:
// -----------------------------------------------------------------------------
typedef union rgECHO_CTRL_1 {
	uint32 REG;
	struct {
   	uint32 ECHO_THRHD	:13; // Bit[0:12]:
		uint32 NOP1			:3;  // Bit[13:15]:
		uint32 ECHO_POS	:4;  // Bit[16:19]:
		uint32 NOP2			:11; // Bit[20:30]:
		uint32 ECHOE		:1;  // Bit[31]:
	} BIT;
} rgECHO_CTRL_1;

#define MIN_rgECHO_CTRL_1_ECHO_THRHD		0
#define MAX_rgECHO_CTRL_1_ECHO_THRHD		8191
#define RST_ECHO_CTRL_1_ECHO_THRHD			2047

#define MIN_rgECHO_CTRL_1_ECHO_POS			0
#define MAX_rgECHO_CTRL_1_ECHO_POS			15
#define RST_ECHO_CTRL_1_ECHO_POS				0

#define MIN_rgECHO_CTRL_1_ECHOE				0
#define MAX_rgECHO_CTRL_1_ECHOE				1
#define RST_ECHO_CTRL_1_ECHOE					0

class CECHO_CTRL_1 : public CRegister
{
	public:
   	CECHO_CTRL_1(uint16 dir);
      ~CECHO_CTRL_1() {};
   	int32 ECHO_THRHD (uint32 data);
   	int32 ECHO_POS (uint32 data);
   	int32 ECHOE (uint32 data);

   	uint32 ECHO_THRHD (void) {return reg.BIT.ECHO_THRHD;}
   	uint32 ECHO_POS (void) {return reg.BIT.ECHO_POS;}
   	uint32 ECHOE (void) {return reg.BIT.ECHOE;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgECHO_CTRL_1 reg;
};

// (Dir: 8) (RD/WR) MULTITRACE:
// -----------------------------------------------------------------------------
typedef union rgMULTITRACE {
	uint32 REG;
	struct {
   	uint32 THOLD					:16; // Bit[0:15]:
		uint32 N_MEAN					:3;  // Bit[16:18]:
		uint32 N_EMI					:2;  // Bit[19:20]:
		uint32 MULTITRACE_CONF		:2;   // Bit[21:22]:
                                       // 0 --> None
                                       // 1 --> Average
                                       // 2 --> EMI
		uint32 NOP						:9;  // Bit[23:31]:
	} BIT;
} rgMULTITRACE;

#define MIN_rgMULTITRACE_THOLD				0
#define MAX_rgMULTITRACE_THOLD				0xFFFF
#define RST_MULTITRACE_THOLD					0

#define MIN_rgMULTITRACE_N_MEAN				0
#define MAX_rgMULTITRACE_N_MEAN				7
#define RST_MULTITRACE_N_MEAN					0

#define MIN_rgMULTITRACE_N_EMI				0
#define MAX_rgMULTITRACE_N_EMI				3
#define RST_MULTITRACE_N_EMI					0

#define MIN_rgMULTITRACE_MULTITRACE_CONF	0
#define MAX_rgMULTITRACE_MULTITRACE_CONF	3
#define RST_MULTITRACE_MULTITRACE_CONF		0

class CMULTITRACE : public CRegister
{
	public:
   	CMULTITRACE(uint16 dir);
      ~CMULTITRACE() {};
   	int32 THOLD (uint32 data);
   	int32 N_MEAN (uint32 data);
   	int32 N_EMI (uint32 data);
   	int32 MULTITRACE_CONF (uint32 data);

   	uint32 THOLD (void) {return reg.BIT.THOLD;}
   	uint32 N_MEAN (void) {return reg.BIT.N_MEAN;}
   	uint32 N_EMI (void) {return reg.BIT.N_EMI;}
   	uint32 MULTITRACE_CONF (void) {return reg.BIT.MULTITRACE_CONF;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgMULTITRACE reg;
};

// (Dir: 9) (RD/WR) GAIN_CTRL_0:
// -----------------------------------------------------------------------------
typedef union rgGAIN_CTRL_0 {
	uint32 REG;
	struct {
   	uint32 STATIC_DIGITAL_GAIN		:16; // Bit[0:15]:
		uint32 STATIC_ANALOG_GAIN		:8;  // Bit[16:23]:
		uint32 ATC_STATIC_STEPS			:8;  // Bit[24:31]:
	} BIT;
} rgGAIN_CTRL_0;

#define MIN_rgGAIN_CTRL_0_STATIC_DIGITAL_GAIN			0
#define MAX_rgGAIN_CTRL_0_STATIC_DIGITAL_GAIN			0xFFFF
#define RST_GAIN_CTRL_0_STATIC_DIGITAL_GAIN				0x40

#define MIN_rgGAIN_CTRL_0_STATIC_ANALOG_GAIN				0
#define MAX_rgGAIN_CTRL_0_STATIC_ANALOG_GAIN				255
#define RST_GAIN_CTRL_0_STATIC_ANALOG_GAIN				128
#define DSC_MIN_ANALOG_GAIN				                     0
#define DSC_MAX_ANALOG_GAIN			                        60

#define MIN_rgGAIN_CTRL_0_ATC_STATIC_STEPS				0
#define MAX_rgGAIN_CTRL_0_ATC_STATIC_STEPS				255
#define RST_GAIN_CTRL_0_ATC_STATIC_STEPS					1

class CGAIN_CTRL_0 : public CRegister
{
	public:
   	CGAIN_CTRL_0(uint16 dir);
      ~CGAIN_CTRL_0() {};
   	int32 STATIC_DIGITAL_GAIN (uint32 data);
   	int32 STATIC_ANALOG_GAIN (uint32 data);
   	int32 ATC_STATIC_STEPS (uint32 data);

   	uint32 STATIC_DIGITAL_GAIN (void) {return reg.BIT.STATIC_DIGITAL_GAIN;}
   	uint32 STATIC_ANALOG_GAIN (void) {return reg.BIT.STATIC_ANALOG_GAIN;}
   	uint32 ATC_STATIC_STEPS (void) {return reg.BIT.ATC_STATIC_STEPS;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgGAIN_CTRL_0 reg;
};

// (Dir: 10) (RD/WR) GAIN_CTRL_1:
// -----------------------------------------------------------------------------
typedef union rgGAIN_CTRL_1 {
	uint32 REG;
	struct {
   	uint32 ATC_ADDR_START	:11; // Bit[0:10]:
		uint32 ATC_ADDR_END		:11; // Bit[11:21]:
		uint32 ATC_STEP_TIME		:8;  // Bit[22:29]:
		uint32 NOP					:1;  // Bit[30]:
		uint32 ATCE					:1;  // Bit[31]:
	} BIT;
} rgGAIN_CTRL_1;

#define MIN_rgGAIN_CTRL_1_ATC_ADDR_START			0
#define MAX_rgGAIN_CTRL_1_ATC_ADDR_START			2047
#define RST_GAIN_CTRL_1_ATC_ADDR_START				0

#define MIN_rgGAIN_CTRL_1_ATC_ADDR_END				0
#define MAX_rgGAIN_CTRL_1_ATC_ADDR_END				2047
#define RST_GAIN_CTRL_1_ATC_ADDR_END				0

#define MIN_rgGAIN_CTRL_1_ATC_STEP_TIME			1
#define MAX_rgGAIN_CTRL_1_ATC_STEP_TIME			255
#define RST_GAIN_CTRL_1_ATC_STEP_TIME				1

#define MIN_rgGAIN_CTRL_1_ATCE						0
#define MAX_rgGAIN_CTRL_1_ATCE						1
#define RST_GAIN_CTRL_1_ATCE							0

class CGAIN_CTRL_1 : public CRegister
{
	public:
   	CGAIN_CTRL_1(uint16 dir);
      ~CGAIN_CTRL_1() {};
   	int32 ATC_ADDR_START (uint32 data);
   	int32 ATC_ADDR_END (uint32 data);
   	int32 ATC_STEP_TIME (uint32 data);
   	int32 ATCE (uint32 data);

   	uint32 ATC_ADDR_START (void) {return reg.BIT.ATC_ADDR_START;}
   	uint32 ATC_ADDR_END (void) {return reg.BIT.ATC_ADDR_END;}
   	uint32 ATC_STEP_TIME (void) {return reg.BIT.ATC_STEP_TIME;}
   	uint32 ATCE (void) {return reg.BIT.ATCE;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgGAIN_CTRL_1 reg;
};

// (Dir: 11) (RD/WR) WIN_1_X:
// -----------------------------------------------------------------------------
typedef union rgWIN_1_X {
	uint32 REG;
	struct {
   	uint32 WIN_1_START	:16; // Bit[0:15]:
		uint32 WIN_1_LENGTH	:16; // Bit[16:31]:
	} BIT;
} rgWIN_1_X;

#define MIN_rgWIN_1_X_WIN_1_START		  	0
#define MAX_rgWIN_1_X_WIN_1_START		  	0xFFFF
#define RST_WIN_1_X_WIN_1_START				0

#define MIN_rgWIN_1_X_WIN_1_LENGTH		  	0
#define MAX_rgWIN_1_X_WIN_1_LENGTH		  	0xFFFF
#define RST_WIN_1_X_WIN_1_LENGTH				10

class CWIN_1_X : public CRegister
{
	public:
   	CWIN_1_X(uint16 dir);
      ~CWIN_1_X() {};
   	int32 WIN_1_START (uint32 data);
   	int32 WIN_1_LENGTH (uint32 data);
   	int32 HW_WIN_1_START (uint32 data);
   	int32 HW_WIN_1_LENGTH (uint32 data);

   	uint32 WIN_1_START (void) {return reg.BIT.WIN_1_START;}
   	uint32 WIN_1_LENGTH (void) {return reg.BIT.WIN_1_LENGTH;}
   	uint32 HW_WIN_1_START (void) {return hw_reg.BIT.WIN_1_START;}
   	uint32 HW_WIN_1_LENGTH (void) {return hw_reg.BIT.WIN_1_LENGTH;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgWIN_1_X reg;
   	rgWIN_1_X hw_reg;
};

// (Dir: 12) (RD/WR) WIN_2_X:
// -----------------------------------------------------------------------------
typedef union rgWIN_2_X {
	uint32 REG;
	struct {
   	uint32 WIN_2_START	:16; // Bit[0:15]:
		uint32 WIN_2_LENGTH	:16; // Bit[16:31]:
	} BIT;
} rgWIN_2_X;

#define MIN_rgWIN_2_X_WIN_2_START			0
#define MAX_rgWIN_2_X_WIN_2_START			0xFFFF
#define RST_WIN_2_X_WIN_2_START				0

#define MIN_rgWIN_2_X_WIN_2_LENGTH			0
#define MAX_rgWIN_2_X_WIN_2_LENGTH			0xFFFF
#define RST_WIN_2_X_WIN_2_LENGTH				10

class CWIN_2_X : public CRegister
{
	public:
   	CWIN_2_X(uint16 dir);
      ~CWIN_2_X() {};
   	int32 WIN_2_START (uint32 data);
   	int32 WIN_2_LENGTH (uint32 data);
   	int32 HW_WIN_2_START (uint32 data);
   	int32 HW_WIN_2_LENGTH (uint32 data);

   	uint32 WIN_2_START (void) {return reg.BIT.WIN_2_START;}
   	uint32 WIN_2_LENGTH (void) {return reg.BIT.WIN_2_LENGTH;}
   	uint32 HW_WIN_2_START (void) {return hw_reg.BIT.WIN_2_START;}
   	uint32 HW_WIN_2_LENGTH (void) {return hw_reg.BIT.WIN_2_LENGTH;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgWIN_2_X reg;
   	rgWIN_2_X hw_reg;
};

// (Dir: 13) (RD/WR) WIN_3_X:
// -----------------------------------------------------------------------------
typedef union rgWIN_3_X {
	uint32 REG;
	struct {
   	uint32 WIN_3_START	:16; // Bit[0:15]:
		uint32 WIN_3_LENGTH	:16; // Bit[16:31]:
	} BIT;
} rgWIN_3_X;

#define MIN_rgWIN_3_X_WIN_3_START			0
#define MAX_rgWIN_3_X_WIN_3_START			0xFFFF
#define RST_WIN_3_X_WIN_3_START				0

#define MIN_rgWIN_3_X_WIN_3_LENGTH			0
#define MAX_rgWIN_3_X_WIN_3_LENGTH			0xFFFF
#define RST_WIN_3_X_WIN_3_LENGTH				10


class CWIN_3_X : public CRegister
{
	public:
   	CWIN_3_X(uint16 dir);
      ~CWIN_3_X() {};
   	int32 WIN_3_START (uint32 data);
   	int32 WIN_3_LENGTH (uint32 data);
   	int32 HW_WIN_3_START (uint32 data);
   	int32 HW_WIN_3_LENGTH (uint32 data);

   	uint32 WIN_3_START (void) {return reg.BIT.WIN_3_START;}
   	uint32 WIN_3_LENGTH (void) {return reg.BIT.WIN_3_LENGTH;}
   	uint32 HW_WIN_3_START (void) {return hw_reg.BIT.WIN_3_START;}
   	uint32 HW_WIN_3_LENGTH (void) {return hw_reg.BIT.WIN_3_LENGTH;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgWIN_3_X reg;
   	rgWIN_3_X hw_reg;
};

// (Dir: 14) (RD/WR) WIN_2_1_Y:
// -----------------------------------------------------------------------------
typedef union rgWIN_2_1_Y {
	uint32 REG;
	struct {
   	uint32 WIN_1_THRHLD	:16; // Bit[0:15]:
		uint32 WIN_2_THRHLD	:16; // Bit[16:31]:
	} BIT;
} rgWIN_2_1_Y;

#define MIN_rgWIN_2_1_Y_WIN_1_THRHLD			0
#define MAX_rgWIN_2_1_Y_WIN_1_THRHLD			0xFFFF
#define RST_WIN_2_1_Y_WIN_1_THRHLD				0

#define MIN_rgWIN_2_1_Y_WIN_2_THRHLD			0
#define MAX_rgWIN_2_1_Y_WIN_2_THRHLD			0xFFFF
#define RST_WIN_2_1_Y_WIN_2_THRHLD				0

class CWIN_2_1_Y : public CRegister
{
	public:
   	CWIN_2_1_Y(uint16 dir);
      ~CWIN_2_1_Y() {};
   	int32 WIN_1_THRHLD (uint32 data);
   	int32 WIN_2_THRHLD (uint32 data);

   	uint32 WIN_1_THRHLD (void) {return reg.BIT.WIN_1_THRHLD;}
   	uint32 WIN_2_THRHLD (void) {return reg.BIT.WIN_2_THRHLD;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgWIN_2_1_Y reg;
};

// (Dir: 15) (RD/WR) WIN_CTRL_3_Y:
// -----------------------------------------------------------------------------
typedef union rgWIN_CTRL_3_Y {
	uint32 REG;
	struct {
   	uint32 WIN_3_THRHLD	:16; // Bit[0:15]:
		uint32 W_MAX_MIN_0	:1;  // Bit[16]:
		uint32 W_MAX_MIN_1	:1;  // Bit[17]:
		uint32 W_MAX_MIN_2	:1;  // Bit[18]:
		uint32 W_P_N_G_0		:1;  // Bit[19]:
		uint32 W_P_N_G_1		:1;  // Bit[20]:
		uint32 W_P_N_G_2		:1;  // Bit[21]:
		uint32 W_FLK_0			:1;  // Bit[22]:
		uint32 W_FLK_1			:1;  // Bit[23]:
		uint32 W_FLK_2			:1;  // Bit[24]:
		uint32 W_LNK			:2;  // Bit[25:26]: Ligada las ventanas 2 y 3 a la ventana 1.
                                // 00 -> No ligadas
                                // 01 -> Ventana 2 ligada a la 1.
                                // 10 -> Ventana 3 ligada a la 1.
                                // 11 -> Ventanas 2 y 3 ligadas a la 1.
		uint32 NOP				:2;  // Bit[27:28]:
		uint32 W_EN_0			:1;  // Bit[29]:
		uint32 W_EN_1			:1;  // Bit[30]:
		uint32 W_EN_2			:1;  // Bit[31]:
	} BIT;
} rgWWIN_CTRL_3_Y;

#define MIN_rgWIN_CTRL_3_Y_WIN_3_THRHLD	0
#define MAX_rgWIN_CTRL_3_Y_WIN_3_THRHLD	0xFFFF
#define RST_WIN_CTRL_3_Y_WIN_3_THRHLD		0

#define MIN_rgWIN_CTRL_3_Y_W_MAX_MIN		0
#define MAX_rgWIN_CTRL_3_Y_W_MAX_MIN		1
#define RST_WIN_CTRL_3_Y_W_MAX_MIN			0

#define MIN_rgWIN_CTRL_3_Y_W_P_N_G		   0
#define MAX_rgWIN_CTRL_3_Y_W_P_N_G		   1
#define RST_WIN_CTRL_3_Y_W_P_N_G			   0

#define MIN_rgWIN_CTRL_3_Y_W_FLK				0
#define MAX_rgWIN_CTRL_3_Y_W_FLK				1
#define RST_WIN_CTRL_3_Y_W_FLK				0

#define MIN_rgWIN_CTRL_3_Y_W_LNK				0
#define MAX_rgWIN_CTRL_3_Y_W_LNK				3
#define RST_WIN_CTRL_3_Y_W_LNK				0

#define MIN_rgWIN_CTRL_3_Y_W_EN				0
#define MAX_rgWIN_CTRL_3_Y_W_EN				1
#define RST_WIN_CTRL_3_Y_W_EN					0

class CWIN_CTRL_3_Y : public CRegister
{
	public:
   	CWIN_CTRL_3_Y(uint16 dir);
      ~CWIN_CTRL_3_Y() {};
   	int32 WIN_3_THRHLD (uint32 data);
		int32 W_MAX_MIN_0 (uint32 data);
		int32 W_MAX_MIN_1 (uint32 data);
		int32 W_MAX_MIN_2 (uint32 data);
		int32 W_P_N_G_0 (uint32 data);
		int32 W_P_N_G_1 (uint32 data);
		int32 W_P_N_G_2 (uint32 data);
		int32 W_FLK_0 (uint32 data);
		int32 W_FLK_1 (uint32 data);
   	int32 W_FLK_2 (uint32 data);
		int32 W_LNK (uint32 data);
   	int32 W_EN_0 (uint32 data);
   	int32 W_EN_1 (uint32 data);
   	int32 W_EN_2 (uint32 data);

   	uint32 WIN_3_THRHLD (void) {return reg.BIT.WIN_3_THRHLD;}
		uint32 W_MAX_MIN_0 (void) {return reg.BIT.W_MAX_MIN_0;}
		uint32 W_MAX_MIN_1 (void) {return reg.BIT.W_MAX_MIN_1;}
		uint32 W_MAX_MIN_2(void) {return reg.BIT.W_MAX_MIN_2;}
		uint32 W_P_N_G_0 (void) {return reg.BIT.W_P_N_G_0;}
		uint32 W_P_N_G_1 (void) {return reg.BIT.W_P_N_G_1;}
		uint32 W_P_N_G_2 (void) {return reg.BIT.W_P_N_G_2;}
		uint32 W_FLK_0 (void) {return reg.BIT.W_FLK_0;}
		uint32 W_FLK_1 (void) {return reg.BIT.W_FLK_1;}
		uint32 W_FLK_2 (void) {return reg.BIT.W_FLK_2;}
		uint32 W_LNK (void) {return reg.BIT.W_LNK;}
		uint32 W_EN_0 (void) {return reg.BIT.W_EN_0;}
		uint32 W_EN_1 (void) {return reg.BIT.W_EN_1;}
		uint32 W_EN_2 (void) {return reg.BIT.W_EN_2;}
      uint32 GetRegister(void) { return reg.REG; }

   private:
   	rgWIN_CTRL_3_Y reg;
};

#define DSC_MIN_TGC_TIME_STEP	 100 // ns
#define DSC_MAX_TGC_TIME_STEP	 100 * MAX_rgGAIN_CTRL_1_ATC_STEP_TIME // ns

// _____________________________________________________________________________
// ------ D I F R A S C O P E
// =============================================================================

class CChannel
{
public:
	CChannel(int ch);
   ~CChannel();
   void LoadDefaultConfig (void);
   int GetRegistersNumber (void) {return (int)ptr_register.size();}
   int CopyRegisters(CChannel* src);
   uint32 GetRegister (int reg);
   uint32 SetRegister (uint32 data, int reg);
   int SetRegister_Address (uint32 data, uint16 address);
   void Update (void);
   int OnChange(void);
   int WR(int check_update=1);
   int SetGateEnable (int gate, int data);
	int GetGateEnable (int gate);
   int SetGateType (int gate, int data);
	int GetGateType (int gate);
   void PrintFileConfig (FILE *f);

	CMISC_CHANNEL		*MISC_CHANNEL;		// (Dir 0)
   CFILT 				*FILT;				// (Dir 1)
   CPULSER 				*PULSER;				// (Dir 2)
   CACQ_CTRL 			*ACQ_CTRL;			// (Dir 4)
   CACQ_DELAY 			*ACQ_DELAY;			// (Dir 5)
   CECHO_CTRL_0 		*ECHO_CTRL_0;		// (Dir 6)
   CECHO_CTRL_1 		*ECHO_CTRL_1;		// (Dir 7)
   CMULTITRACE 		*MULTITRACE;		// (Dir 8)
   CGAIN_CTRL_0 		*GAIN_CTRL_0;		// (Dir 9)
   CGAIN_CTRL_1 		*GAIN_CTRL_1;		// (Dir 10)
   CWIN_1_X 			*WIN_1_X;			// (Dir 11)
   CWIN_2_X 			*WIN_2_X;			// (Dir 12)
   CWIN_3_X 			*WIN_3_X;			// (Dir 13)
   CWIN_2_1_Y 			*WIN_2_1_Y;			// (Dir 14)
   CWIN_CTRL_3_Y 		*WIN_CTRL_3_Y;		// (Dir 15)

//   CMEM *TGC;
   vector<uint8> tgc;
   int update_tgc;
   vector<uint32 *> ptr_register;
   vector<int16> fir_coefficients;
   vector<float> fir_coefficients_fft;
   vector<float> sw_fir_coefficients;
   vector<float> sw_fir_coefficients_fft;
   float fir_factor;
   float sw_fir_factor;
};

extern vector<CChannel *> hw_ch;

#endif


