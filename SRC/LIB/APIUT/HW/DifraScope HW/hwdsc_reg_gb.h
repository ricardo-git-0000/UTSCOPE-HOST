#ifndef hwdsc_reg_gbH
#define hwdsc_reg_gbH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================
#include "hwdsc_reg.h"
#include "tad.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define PRESCALER_TRIGGER_PERIOD		1 	// (us)
#define ENCODER_STEP_TABLE_CAPACITY	16384

// _____________________________________________________________________________
// ------ D I R E C C I O N   R E G I S T R O S
// =============================================================================

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef struct T_EncoderStepTable
{
    bool updated;
    unsigned short n_data;
    unsigned short n_data_start_lines;
    short encoderSteps[ENCODER_STEP_TABLE_CAPACITY];
    short startLines[ENCODER_STEP_TABLE_CAPACITY];
} T_EncoderStepTable;

typedef struct T_EncoderStep
{
    bool updated;
    bool enabled;
    unsigned short index_sel;
    unsigned short encoder_sel;
    unsigned long index_offset;
    unsigned long index_start;
    unsigned long index_end;
    unsigned long index_interval;
	unsigned short reset_encoder_enabled;
    unsigned long filter_encoder_value;
    unsigned short log_enabled;
    T_EncoderStepTable table;
} T_EncoderStep;

// _____________________________________________________________________________
// ------ R E G I S T R O S   G L O B A L E S
// =============================================================================

// =============================================================================
// (Dir: 0) (RD/WR) CTRL:
// -----------------------------------------------------------------------------
typedef union rgCTRL {
    uint32 REG;
	struct {
   	    uint32 E			:1;  // Bit[0]:
        uint32 PRG			:1;  // Bit[1]:
        uint32 BRK			:1;  // Bit[2]:
        uint32 HV			:1;  // Bit[3]:
        //uint32 V12			:1;  // Bit[4]:
        uint32 NOP1			:2;  // Bit[4:5]: Reservado
        uint32 INT			:1;  // Bit[6]:
        uint32 TST			:1;  // Bit[7]:
        uint32 PULE			:1;  // Bit[8]:
        uint32 LED 			:1;  // Bit[9]:
        uint32 INC_HV		:1;  // Bit[10]:
        uint32 UP_HV		:1;  // Bit[11]:
        uint32 CSN			:1;  // Bit[12]:
        uint32 ERC          :1;  // Bit[13]:
        uint32 ALRM         :1;  // Bit[14]:
        uint32 EDA          :1;  // Bit[15]:
        uint32 SW_TRIG		:1;  // Bit[16]:
        uint32 RST_FIFOS	:1;  // Bit[17]:
        uint32 ETM          :1;  // Bit[18]:
        uint32 NOP3			:13; // Bit[19:31]: Reservado
	} BIT;
} rgCTRL;

#define MIN_rgCTRL_E 			0
#define MAX_rgCTRL_E 			1
#define RST_CTRL_E 				0

#define MIN_rgCTRL_PRG 			0
#define MAX_rgCTRL_PRG 			1
#define RST_CTRL_PRG 			1

#define MIN_rgCTRL_BRK			0
#define MAX_rgCTRL_BRK 			1
#define RST_CTRL_BRK				0

#define MIN_rgCTRL_HV 			0
#define MAX_rgCTRL_HV 			1
#define RST_CTRL_HV 				1

//#define MIN_rgCTRL_V12 			0
//#define MAX_rgCTRL_V12 			1
//#define RST_CTRL_V12 			0

#define MIN_rgCTRL_INT 			0
#define MAX_rgCTRL_INT 			1
#define RST_CTRL_INT 			1//0

#define MIN_rgCTRL_TST 			0
#define MAX_rgCTRL_TST 			1
#define RST_CTRL_TST 			0

#define MIN_rgCTRL_PULE			0
#define MAX_rgCTRL_PULE			1
#define RST_CTRL_PULE			1

#define MIN_rgCTRL_LED 			0
#define MAX_rgCTRL_LED 			1
#define RST_CTRL_LED 			1

#define MIN_rgCTRL_INC_HV 		0
#define MAX_rgCTRL_INC_HV 		1
#define RST_CTRL_INC_HV 		0

#define MIN_rgCTRL_UP_HV 		0
#define MAX_rgCTRL_UP_HV 		1
#define RST_CTRL_UP_HV 			0

#define MIN_rgCTRL_CSN	 		0
#define MAX_rgCTRL_CSN 			1
#define RST_CTRL_CSN	 			0

#define MIN_rgCTRL_SW_TRIG 	0
#define MAX_rgCTRL_SW_TRIG 	1
#define RST_CTRL_SW_TRIG 		0

#define MIN_rgCTRL_RST_FIFOS 	0
#define MAX_rgCTRL_RST_FIFOS 	1
#define RST_CTRL_RST_FIFOS 	0

#define MIN_rgCTRL_ERC 	      0
#define MAX_rgCTRL_ERC 	      1
#define RST_CTRL_ERC 	      0

#define MIN_rgCTRL_ALRM 	      0
#define MAX_rgCTRL_ALRM 	      1
#define RST_CTRL_ALRM 	      0

#define MIN_rgCTRL_EDA 	      0
#define MAX_rgCTRL_EDA 	      1
#define RST_CTRL_EDA 	      0

#define MIN_rgCTRL_ETM 	      0
#define MAX_rgCTRL_ETM 	      1
#define RST_CTRL_ETM 	      0

class CCTRL : public CRegister
{
	public:
   	CCTRL(uint16 dir);
      ~CCTRL() {}
      int32 E (uint32 data);
      int32 PRG (uint32 data);
      int32 BRK (uint32 data);
      int32 HV (uint32 data);
      //int32 V12 (uint32 data);
      int32 INT (uint32 data);
      int32 TST (uint32 data);
      int32 PULE (uint32 data);
      int32 LED (uint32 data);
      int32 INC_HV (uint32 data);
      int32 UP_HV (uint32 data);
      int32 CSN (uint32 data);
      int32 SW_TRIG (uint32 data);
      int32 RST_FIFOS (uint32 data);
      int32 ERC(uint32 data);
      int32 ALRM(uint32 data);
      int32 EDA(uint32 data);
      int32 ETM(uint32 data);

      uint32 E (void) {return reg.BIT.E;}
      uint32 PRG (void) {return reg.BIT.PRG;}
      uint32 BRK (void) {return reg.BIT.BRK;}
      uint32 HV (void) {return reg.BIT.HV;}
      //uint32 V12 (void) {return reg.BIT.V12;}
      uint32 INT (void) {return reg.BIT.INT;}
      uint32 TST (void) {return reg.BIT.TST;}
      uint32 PULE (void) {return reg.BIT.PULE;}
      uint32 LED (void) {return reg.BIT.LED;}
      uint32 INC_HV (void) {return reg.BIT.INC_HV;}
      uint32 UP_HV (void) {return reg.BIT.UP_HV;}
      uint32 CSN (void) {return reg.BIT.CSN;}
      uint32 SW_TRIG (void) {return reg.BIT.SW_TRIG;}
      uint32 RST_FIFOS (void) {return reg.BIT.RST_FIFOS;}
      uint32 ERC(void) { return reg.BIT.ERC; }
      uint32 ALRM(void) { return reg.BIT.ALRM; }
      uint32 EDA(void) { return reg.BIT.EDA; }
      uint32 ETM(void) { return reg.BIT.ETM; }

   private:
   	rgCTRL reg;
};

// =============================================================================
// (Dir: 2) (RD/WR) TRIG_STAT:
// -----------------------------------------------------------------------------
typedef union rgTRIG_STAT {
	uint32 REG;
	struct {
   	uint32 FSM_STAT					:3;  // Bit[0:2]:
		uint32 FSM_STAT_ERROR			:3;  // Bit[3:5]:
		uint32 TNAEF__CTE					:1;  // Bit[6]:
      uint32 TPEF__CTEG					:1;  // Bit[7]:
      uint32 TCE							:1;  // Bit[8]:
      uint32 ADC							:1;  // Bit[9]:
      uint32 ECE							:1;  // Bit[10]:
      uint32 HCE							:1;  // Bit[11]:
      uint32 CR							:1;  // Bit[12]:
      uint32 PR							:1;  // Bit[13]:
      uint32 PD							:1;  // Bit[14]:
      uint32 NOP1							:1;  // Bit[15]: Reservado
      uint32 CURRENT_PROG__SET_PROG	:5;  // Bit[16:20]:
      uint32 NOP2							:10; // Bit[21:30]: Reservado
      uint32 SPV							:1;  // Bit[31]:
	} BIT;
} rgTRIG_STAT;

#define MIN_rgTRIG_STAT_FSM_STAT							0
#define MAX_rgTRIG_STAT_FSM_STAT							7
#define RST_TRIG_STAT_FSM_STAT							0

#define MIN_rgTRIG_STAT_FSM_STAT_ERROR					0
#define MAX_rgTRIG_STAT_FSM_STAT_ERROR					7
#define RST_TRIG_STAT_FSM_STAT_ERROR					0

#define MIN_rgTRIG_STAT_TNAEF__CTE						0
#define MAX_rgTRIG_STAT_TNAEF__CTE						1
#define RST_TRIG_STAT_TNAEF__CTE							0

#define MIN_rgTRIG_STAT_TPEF__CTEG						0
#define MAX_rgTRIG_STAT_TPEF__CTEG						1
#define RST_TRIG_STAT_TPEF__CTEG							0

#define MIN_rgTRIG_STAT_TCE								0
#define MAX_rgTRIG_STAT_TCE								1
#define RST_TRIG_STAT_TCE									0

#define MIN_rgTRIG_STAT_ADC								0
#define MAX_rgTRIG_STAT_ADC								1
#define RST_TRIG_STAT_ADC									0

#define MIN_rgTRIG_STAT_ECE								0
#define MAX_rgTRIG_STAT_ECE								1
#define RST_TRIG_STAT_ECE									0

#define MIN_rgTRIG_STAT_HCE								0
#define MAX_rgTRIG_STAT_HCE								1
#define RST_TRIG_STAT_HCE									0

#define MIN_rgTRIG_STAT_CR									0
#define MAX_rgTRIG_STAT_CR									1
#define RST_TRIG_STAT_CR									0

#define MIN_rgTRIG_STAT_PR									0
#define MAX_rgTRIG_STAT_PR									1
#define RST_TRIG_STAT_PR									0

#define MIN_rgTRIG_STAT_PD									0
#define MAX_rgTRIG_STAT_PD									1
#define RST_TRIG_STAT_PD									0

#define MIN_rgTRIG_STAT_CURRENT_PROG__SET_PROG		0
#define MAX_rgTRIG_STAT_CURRENT_PROG__SET_PROG		32
#define RST_TRIG_STAT_CURRENT_PROG__SET_PROG			0

#define MIN_rgTRIG_STAT_SPV								0
#define MAX_rgTRIG_STAT_SPV								1
#define RST_TRIG_STAT_SPV									0

class CTRIG_STAT : public CRegister
{
	public:
   	CTRIG_STAT(uint16 dir);
      ~CTRIG_STAT() {};
   	int32 FSM_STAT (uint32 data);
		int32 FSM_STAT_ERROR (uint32 data);
		int32 TNAEF__CTE (uint32 data);
      int32 TPEF__CTEG (uint32 data);
      int32 TCE (uint32 data);
      int32 ADC (uint32 data);
      int32 ECE (uint32 data);
      int32 HCE (uint32 data);
      int32 CR (uint32 data);
      int32 PR (uint32 data);
      int32 PD (uint32 data);
      int32 CURRENT_PROG__SET_PROG (uint32 data);
      int32 SPV (uint32 data);

   	uint32 FSM_STAT (void) {return reg.BIT.FSM_STAT;}
		uint32 FSM_STAT_ERROR (void) {return reg.BIT.FSM_STAT_ERROR;}
		uint32 TNAEF__CTE (void) {return reg.BIT.TNAEF__CTE;}
      uint32 TPEF__CTEG (void) {return reg.BIT.TPEF__CTEG;}
      uint32 TCE (void) {return reg.BIT.TCE;}
      uint32 ADC (void) {return reg.BIT.ADC;}
      uint32 ECE (void) {return reg.BIT.ECE;}
      uint32 HCE (void) {return reg.BIT.HCE;}
      uint32 CR (void) {return reg.BIT.CR;}
      uint32 PR (void) {return reg.BIT.PR;}
      uint32 PD (void) {return reg.BIT.PD;}
      uint32 CURRENT_PROG__SET_PROG (void) {return reg.BIT.CURRENT_PROG__SET_PROG;}
      uint32 SPV (void) {return reg.BIT.SPV;}

   private:
   	rgTRIG_STAT reg;
};

// =============================================================================
// (Dir: 3) (RD/WR) ACQ_CTRL:
// -----------------------------------------------------------------------------
typedef union rgACQ_CTRL_GB {
	uint32 REG;
	struct {
   	uint32 DECIMATE_FACTOR	:4;  // Bit[0:3]:
		uint32 NOP1					:12; // Bit[4:15]: Reservado
		uint32 SCAN_LENGTH		:14; // Bit[16:29]:
      uint32 NOP2					:2;  // Bit[30:31]: Reservado
	} BIT;
} rgACQ_CTRL_GB;

#define MIN_rgACQ_CTRL_GB_DECIMATE_FACTOR		0
#define MAX_rgACQ_CTRL_GB_DECIMATE_FACTOR		15
#define MIN_rgACQ_CTRL_GB_SCAN_LENGTH			0
#define MAX_rgACQ_CTRL_GB_SCAN_LENGTH			16383

class CACQ_CTRL_GB : public CRegister
{
	public:
   	CACQ_CTRL_GB(uint16 dir);
      ~CACQ_CTRL_GB() {};
   	int32 DECIMATE_FACTOR (uint32 data);
		int32 SCAN_LENGTH (uint32 data);

   	uint32 DECIMATE_FACTOR (void) {return reg.BIT.DECIMATE_FACTOR;}
		uint32 SCAN_LENGTH (void) {return reg.BIT.SCAN_LENGTH;}

   private:
   	rgACQ_CTRL_GB reg;
};

// =============================================================================
// (Dir: 5) (RD/WR) TRIGGER_CTRL:
// -----------------------------------------------------------------------------
typedef union rgTRIGGER_CTRL {
	uint32 REG;
	struct {
   	uint32 TRIGGER_PERIOD	:20; // Bit[0:19]:
		uint32 NOP					:10; // Bit[20:29]: Reservado
		uint32 TRIG_SRC			:2;  // Bit[30:31]:
                                   // 0 -> Disparo por software
                                   // 1 -> Disparo por señal externa
                                   // 2 -> Disparo periodico (PRF)
                                   // 3 -> Disparo por encoder
	} BIT;
} rgTRIGGER_CTRL;

#define MIN_rgTRIGGER_CTRL_TRIGGER_PERIOD		1
#define MAX_rgTRIGGER_CTRL_TRIGGER_PERIOD		0xFFFFF
#define RST_TRIGGER_CTRL_TRIGGER_PERIOD		1000

#define MIN_rgTRIGGER_CTRL_TRIG_SRC				0
#define MAX_rgTRIGGER_CTRL_TRIG_SRC				4
#define RST_TRIGGER_CTRL_TRIG_SRC				0

#define TRG_SW			0
#define TRG_SCAN_EXT	1
#define TRG_SCAN_PRF	2
#define TRG_SCAN_ENC	3
#define TRG_SCAN_SW		4

class CTRIGGER_CTRL : public CRegister
{
	public:
   	CTRIGGER_CTRL(uint16 dir);
      ~CTRIGGER_CTRL() {};
   	int32 TRIGGER_PERIOD (uint32 data);
		int32 TRIG_SRC (uint32 data);

   	uint32 TRIGGER_PERIOD (void) {return reg.BIT.TRIGGER_PERIOD;}
		uint32 TRIG_SRC (void) {return reg.BIT.TRIG_SRC;}

   private:
   	rgTRIGGER_CTRL reg;
};

// =============================================================================
// (Dir: 12) (RD/WR) INDEX_X_REG:
// -----------------------------------------------------------------------------
typedef union rgINDEX_X_REG {
	uint32 REG;
	struct {
		uint32 NOP		:31; // Bit[0:30]:
		uint32 CIX		:1;  // Bit[31]:
	} BIT;
} rgINDEX_X_REG;

#define MIN_rgINDEX_X_REG_CIX       0
#define MAX_rgINDEX_X_REG_CIX			1
#define RST_INDEX_X_REG_CIX			0

class CINDEX_X_REG : public CRegister
{
	public:
   	CINDEX_X_REG(uint16 dir);
      ~CINDEX_X_REG() {};
		int32 CIX (uint32 data);
		uint32 CIX (void) {return reg.BIT.CIX;}

   private:
   	rgINDEX_X_REG reg;
};

// =============================================================================
// (Dir: 13) (RD/WR) INDEX_Y_REG:
// -----------------------------------------------------------------------------
typedef union rgINDEX_Y_REG {
	uint32 REG;
	struct {
		uint32 NOP		:31; // Bit[0:30]:
		uint32 CIY		:1;  // Bit[31]:
	} BIT;
} rgINDEX_Y_REG;

#define MIN_rgINDEX_Y_REG_CIY       0
#define MAX_rgINDEX_Y_REG_CIY			1
#define RST_INDEX_Y_REG_CIY			0

class CINDEX_Y_REG : public CRegister
{
	public:
   	CINDEX_Y_REG(uint16 dir);
      ~CINDEX_Y_REG() {};
		int32 CIY (uint32 data);
		uint32 CIY (void) {return reg.BIT.CIY;}

   private:
   	rgINDEX_Y_REG reg;
};

// =============================================================================
// (Dir: 17) (RD/WR) DA:
// -----------------------------------------------------------------------------
typedef union rgDA {
    uint32 REG;
    struct {
        uint32 SPI_DATA :8;     // Bit[0:7]:
        uint32 NOP      :19;    // Bit[8:26]:
        uint32 SPV      :1;     // Bit[27]:
        uint32 SPB      :1;     // Bit[28]:
        uint32 SPR      :1;     // Bit[29]:
        uint32 SPE      :1;     // Bit[30]:
        uint32 EDA      :1;     // Bit[31]:
    } BIT;
} rgDA;

#define MIN_rgDA_SPI_DATA   0
#define MAX_rgDA_SPI_DATA   0XFF
#define RST_DA_SPI_DATA     0

#define MIN_rgDA_SPV        0
#define MAX_rgDA_SPV        1
#define RST_DA_SPV			0

#define MIN_rgDA_SPB        0
#define MAX_rgDA_SPB		1
#define RST_DA_SPB			0

#define MIN_rgDA_SPR        0
#define MAX_rgDA_SPR		1
#define RST_DA_SPR			0

#define MIN_rgDA_SPE        0
#define MAX_rgDA_SPE		1
#define RST_DA_SPE			0

#define MIN_rgDA_EDA        0
#define MAX_rgDA_EDA		1
#define RST_DA_EDA			0

class CDA : public CRegister
{
public:
    CDA(uint16 dir);
    ~CDA() {};
    int32 SPI_DATA(uint32 data);
    int32 SPV(uint32 data);
    int32 SPB(uint32 data);
    int32 SPR(uint32 data);
    int32 SPE(uint32 data);
    int32 EDA(uint32 data);

    uint32 SPI_DATA(void) { return reg.BIT.SPI_DATA; }
    uint32 SPV(void) { return reg.BIT.SPV; }
    uint32 SPB(void) { return reg.BIT.SPB; }
    uint32 SPR(void) { return reg.BIT.SPR; }
    uint32 SPE(void) { return reg.BIT.SPE; }
    uint32 EDA(void) { return reg.BIT.EDA; }

private:
    rgDA reg;
};

// =============================================================================
// (Dir: 24) (RD/WR) ENC_X_TRIG:
// -----------------------------------------------------------------------------
typedef union rgENC_X_TRIG {
	uint32 REG;
	struct {
   	uint32 TRIG_STEPS_X	:12; // Bit[0:11]:
		uint32 NOP			   :18; // Bit[12:29]:
		uint32 EXE				:1;  // Bit[30]:
      uint32 TXE				:1;  // Bit[31]:
	} BIT;
} rgENC_X_TRIG;

#define MIN_rgENC_X_TRIG_TRIG_STEPS_X     0
#define MAX_rgENC_X_TRIG_TRIG_STEPS_X		0xFFF
#define RST_ENC_X_TRIG_TRIG_STEPS_X		   0

#define MIN_rgENC_X_TRIG_EXE				   0
#define MAX_rgENC_X_TRIG_EXE					1
#define RST_ENC_X_TRIG_EXE					   1

#define MIN_rgENC_X_TRIG_TXE					0
#define MAX_rgENC_X_TRIG_TXE					1
#define RST_ENC_X_TRIG_TXE					   0

class CENC_X_TRIG : public CRegister
{
	public:
   	CENC_X_TRIG(uint16 dir);
      ~CENC_X_TRIG() {};
   	int32 TRIG_STEPS_X (uint32 data);
		int32 EXE (uint32 data);
		int32 TXE (uint32 data);

   	uint32 TRIG_STEPS_X (void) {return reg.BIT.TRIG_STEPS_X;}
		uint32 EXE (void) {return reg.BIT.EXE;}
		uint32 TXE (void) {return reg.BIT.TXE;}

   private:
   	rgENC_X_TRIG reg;
};

// =============================================================================
// (Dir: 25) (RD/WR) ENC_X_POS:
// -----------------------------------------------------------------------------
typedef union rgENC_X_POS {
	uint32 REG;
	struct {
   	uint32 POS_X	:24; // Bit[0:23]:
		uint32 NOP		:7;  // Bit[24:30]:
		uint32 CPX		:1;  // Bit[31]:
	} BIT;
} rgENC_X_POS;

#define MIN_rgENC_X_POS_POS_X       0
#define MAX_rgENC_X_POS_POS_X	      0xFFFFFF
#define RST_ENC_X_POS_POS_X		   0

#define MIN_rgENC_X_POS_CPX         0
#define MAX_rgENC_X_POS_CPX			1
#define RST_ENC_X_POS_CPX				0

class CENC_X_POS : public CRegister
{
	public:
   	CENC_X_POS(uint16 dir);
      ~CENC_X_POS() {};
   	int32 POS_X (uint32 data);
		int32 CPX (uint32 data);

   	uint32 POS_X (void) {return reg.BIT.POS_X;}
		uint32 CPX (void) {return reg.BIT.CPX;}

   private:
   	rgENC_X_POS reg;
};

// =============================================================================
// (Dir: 26) (RD/WR) ENC_Y_TRIG:
// -----------------------------------------------------------------------------
typedef union rgENC_Y_TRIG {
	uint32 REG;
	struct {
   	uint32 TRIG_STEPS_Y	:12; // Bit[0:11]:
		uint32 NOP			   :18; // Bit[12:29]:
		uint32 EYE				:1;  // Bit[30]:
      uint32 TYE				:1;  // Bit[31]:
	} BIT;
} rgENC_Y_TRIG;

#define MIN_rgENC_Y_TRIG_TRIG_STEPS_Y     0
#define MAX_rgENC_Y_TRIG_TRIG_STEPS_Y		0xFFF
#define RST_ENC_Y_TRIG_TRIG_STEPS_Y		   0

#define MIN_rgENC_Y_TRIG_EYE				   0
#define MAX_rgENC_Y_TRIG_EYE					1
#define RST_ENC_Y_TRIG_EYE					   1

#define MIN_rgENC_Y_TRIG_TYE					0
#define MAX_rgENC_Y_TRIG_TYE					1
#define RST_ENC_Y_TRIG_TYE					   0

class CENC_Y_TRIG : public CRegister
{
	public:
   	CENC_Y_TRIG(uint16 dir);
      ~CENC_Y_TRIG() {};
   	int32 TRIG_STEPS_Y (uint32 data);
		int32 EYE (uint32 data);
		int32 TYE (uint32 data);

   	uint32 TRIG_STEPS_Y (void) {return reg.BIT.TRIG_STEPS_Y;}
		uint32 EYE (void) {return reg.BIT.EYE;}
		uint32 TYE (void) {return reg.BIT.TYE;}

   private:
   	rgENC_Y_TRIG reg;
};

// =============================================================================
// (Dir: 27) (RD/WR) ENC_Y_POS:
// -----------------------------------------------------------------------------
typedef union rgENC_Y_POS {
	uint32 REG;
	struct {
   	uint32 POS_Y	:24; // Bit[0:23]:
		uint32 NOP		:7;  // Bit[24:30]:
		uint32 CPY		:1;  // Bit[31]:
	} BIT;
} rgENC_Y_POS;

#define MIN_rgENC_Y_POS_POS_Y       0
#define MAX_rgENC_Y_POS_POS_Y	      0xFFFFFF
#define RST_ENC_Y_POS_POS_Y		   0

#define MIN_rgENC_Y_POS_CPY			0
#define MAX_rgENC_Y_POS_CPY			1
#define RST_ENC_Y_POS_CPY				0

class CENC_Y_POS : public CRegister
{
	public:
   	CENC_Y_POS(uint16 dir);
      ~CENC_Y_POS() {};
   	int32 POS_Y (uint32 data);
		int32 CPY (uint32 data);

   	uint32 POS_Y (void) {return reg.BIT.POS_Y;}
		uint32 CPY (void) {return reg.BIT.CPY;}

   private:
   	rgENC_Y_POS reg;
};

// =============================================================================
// (Dir: 28) (RD/WR) SW_HW_VER:
// -----------------------------------------------------------------------------
typedef union TDSC_VER {
	uint16 REG;
	struct {
   	uint32 MINOR	:8; // Bit[0:7]:
   	uint32 MAJOR	:4; // Bit[8:11]:
   	uint32 BRANCH	:4; // Bit[12:15]:
	} BIT;
} TDSC_VER;
typedef union rgSW_HW_VER {
	uint32 REG;
   struct {
      TDSC_VER HW;
      TDSC_VER SW;
   } BIT;
} rgSW_HW_VER;
//typedef union rgSW_HW_VER {
//	uint32 REG;
//	struct {
//   	uint32 MINOR_HW	:8; // Bit[0:7]:
//   	uint32 MAJOR_HW	:4; // Bit[8:11]:
//   	uint32 BRANCH_HW	:4; // Bit[12:15]:
//   	uint32 MINOR_SW	:8; // Bit[16:23]:
//   	uint32 MAJOR_SW	:4; // Bit[24:27]:
//   	uint32 BRANCH_SW	:4; // Bit[28:31]:
//	} BIT;
//} rgSW_HW_VER;

class CSW_HW_VER : public CRegister
{
	public:
   	CSW_HW_VER(uint16 dir);
      ~CSW_HW_VER() {};

   	uint32 BRANCH_SW (void) {return reg.BIT.SW.BIT.BRANCH;}
   	uint32 MAJOR_SW (void) {return reg.BIT.SW.BIT.MAJOR;}
   	uint32 MINOR_SW (void) {return reg.BIT.SW.BIT.MINOR;}
   	uint32 BRANCH_HW (void) {return reg.BIT.HW.BIT.BRANCH;}
   	uint32 MAJOR_HW (void) {return reg.BIT.HW.BIT.MAJOR;}
		uint32 MINOR_HW (void) {return reg.BIT.HW.BIT.MINOR;}

   	void SW (uint32 data);// {reg.BIT.SW.REG = (uint16)data;}
		void HW (uint32 data);// {reg.BIT.HW.REG = (uint16)data;}
   	uint16 SW (void) {return reg.BIT.SW.REG;}
		uint16 HW (void) {return reg.BIT.HW.REG;}

		bool UpdateHW (void) {return update_hw;}
		bool UpdateSW (void) {return update_sw;}

   private:
   	rgSW_HW_VER reg;
      bool update_hw;
      bool update_sw;
};

// =============================================================================
// (Dir: 29) (RD/WR) PULSER_DEADTIME:
// -----------------------------------------------------------------------------
typedef union rgPULSER_DEADTIME {
	uint32 REG;
	struct {
   	uint32 PDT	:4;  // Bit[0:3]:
		uint32 NOP  :27; // Bit[4:31]:
	} BIT;
} rgPULSER_DEADTIME;

#define MIN_rgPULSER_DEADTIME_PDT   0
#define MAX_rgPULSER_DEADTIME_PDT   0xF
#define RST_PULSER_DEADTIME_PDT		0xF   // 0xF Versión anterior a HWv0.1.8
                                          // 0x1 Versión igual y posterior a HWv0.1.8
#define RST_PULSER_DEADTIME_PDT_HF	0x1   // 0xF Versión anterior a HWv0.1.8
                                          // 0x1 Versión igual y posterior a HWv0.1.8

class CPULSER_DEADTIME : public CRegister
{
	public:
   	CPULSER_DEADTIME(uint16 dir);
      ~CPULSER_DEADTIME() {};
   	int32 PDT (uint32 data);

   	uint32 PDT (void) {return reg.BIT.PDT;}

   private:
   	rgPULSER_DEADTIME reg;
};

// =============================================================================
// (Dir: 30) (RD/WR) ENC_XY_EXTRA:
// -----------------------------------------------------------------------------
typedef union rgENC_XY_EXTRA {
	uint32 REG;
	struct {
   	uint32 ADD_REV_X :12; // Bit[0:11]:
   	uint32 NOP1      :4;  // Bit[12:15]:
		uint32 ADD_REV_Y :12; // Bit[16:27]:
   	uint32 NOP2      :4;  // Bit[28:31]:
	} BIT;
} rgENC_XY_EXTRA;

#define MIN_rgENC_XY_EXTRA_ADD_REV  0x000
#define MAX_rgENC_XY_EXTRA_ADD_REV   0xFFF
#define RST_ENC_XY_EXTRA_ADD_REV		0x000

class CENC_XY_EXTRA : public CRegister
{
	public:
   	CENC_XY_EXTRA(uint16 dir);
      ~CENC_XY_EXTRA() {};
   	int32 ADD_REV_X(uint32 data);
   	int32 ADD_REV_Y(uint32 data);

   	uint32 ADD_REV_X (void) {return reg.BIT.ADD_REV_X;}
   	uint32 ADD_REV_Y (void) {return reg.BIT.ADD_REV_Y;}

   private:
   	rgENC_XY_EXTRA reg;
};

// _____________________________________________________________________________
// ------ D I F R A S C O P E
// =============================================================================

#define MIN_rgPULSER_PULSE_APMPLITUDE	0
#define MAX_rgPULSER_PULSE_APMPLITUDE	9
#define RST_PULSER_PULSE_APMPLITUDE		0  // 20 V

class CGlobal
{
private:
	int ST_GetPulseAmplitude (int data, unsigned char *n_pulses);

    int high_voltage_code;
    int high_voltage_update;
    uint8 high_voltage_n_pulses;

public:
	CGlobal();
   ~CGlobal();
   void LoadDefaultConfig(void);
   int SetPulseAmplitude (int data, int save);
   int SetEncoderStepTableEnabled(unsigned char index_sel, unsigned char encoder_sel, int index_offset, int index_start, int index_end, unsigned long index_interval, unsigned char reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled);
   int SetEncoderStepTableDisabled(void);
   int SetEncoderStepTable(short* table_encoder_steps, short* table_start_lines, unsigned short n_data);
   int GetEncoderStepTable(vector<uint32> &encoder_index);
   int GetEncoderStepTable(uint32 encoder_index);
   int GetEncoderStepTableStartLines(uint32 encoder_index);
   int GetRegistersNumber (void) {return (int)ptr_register.size();}
   int GetPulseAmplitude (void);// {return high_voltage;}
   int GetPulseAmplitudeCode (void) {return high_voltage_code;}
   //int CalPulseAmplitude (int data, unsigned char *n_pulses=NULL);
   //int CalPulseAmplitudeCode(int data);
   uint32 GetRegister (int reg);
	uint32 SetRegister (uint32 data, int reg);
   int SetRegister_Address (uint32 data, uint16 address);
   void Command(vector<TCommand> &command, int code, int get_update=1);
   void Update(void);
   int OnChange(void);
   int WR(int check_update=1);
   void PrintFileConfig (FILE *f);
   unsigned long GetFilterEncoderValue(void) { return encoderStep.filter_encoder_value; }

	CCTRL 			    *CTRL;			    // (Dir 0)
   CTRIG_STAT 		    *TRIG_STAT;		    // (Dir 2)
   CTRIGGER_CTRL 	    *TRIGGER_CTRL;	    // (Dir 5)
   CINDEX_X_REG         *INDEX_X_REG;	    // (Dir 12)
   CINDEX_Y_REG         *INDEX_Y_REG;	    // (Dir 13)
   CDA                  *DA;	            // (Dir 17)
   CENC_X_TRIG 	        *ENC_X_TRIG;	    // (Dir 24)
   CENC_X_POS 	        *ENC_X_POS;	        // (Dir 25)
   CENC_Y_TRIG 	        *ENC_Y_TRIG;	    // (Dir 26)
   CENC_Y_POS 	        *ENC_Y_POS;	        // (Dir 27)
   CSW_HW_VER 	        *SW_HW_VER;	        // (Dir 28)
   CPULSER_DEADTIME     *PULSER_DEADTIME;   // (Dir 29)
   CENC_XY_EXTRA        *ENC_XY_EXTRA;      // (Dir 30)

   vector<uint32 *> ptr_register;
   T_EncoderStep encoderStep;
};

extern CGlobal hw_gb;

#endif


