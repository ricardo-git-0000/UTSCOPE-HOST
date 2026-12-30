#ifndef hwdsc_regH
#define hwdsc_regH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================
//#include <SyncObjs.hpp>
#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

//using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_critical_section.h"
#include "hwdsc_protocol.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define TRM_HEADER  			0xC51C
#define TRM_FOOTER  			0xDECA

#define DSC_SIZE_HEADER 			28
#define DSC_SIZE_HEADER_v010B 	32
#define DSC_SIZE_HEADER_v0111 	33

#define DSC_CONNECT_TIMEOUT_MAX  20 // secons
#define DSC_CONNECT_RETRY_MAX  10

#define DSC_FCLK	               100.

#define DSC_SIZE_BITS_DATA_ACQ	16

// Número de coeficientes del filtro pasa banda.
#define DSC_FIR_COEF_NUM       64

// Número de bits de los coeficientes del filtro pasa banda.
#define DSC_FIR_COEF_BIT_NUM   16

#define DSC_MIN_GAIN	0.
#define DSC_MAX_GAIN	100.

// _____________________________________________________________________________
// ------ D I R E C C I O N   R E G I S T R O S
// =============================================================================

#define DSC_GlobalRegisters_Offset	0x0000
#define DSC_GlobalRegisters_Size	2048
#define DSC_ad_CTRL	 				0 + DSC_GlobalRegisters_Offset
#define DSC_ad_TRIG_STAT			2 + DSC_GlobalRegisters_Offset
#define DSC_ad_ACQ_CTRL_GB			3 + DSC_GlobalRegisters_Offset
#define DSC_ad_TRIGGER_CTRL			5 + DSC_GlobalRegisters_Offset
#define DSC_ad_INDEX_X_REG			12 + DSC_GlobalRegisters_Offset
#define DSC_ad_INDEX_Y_REG			13 + DSC_GlobalRegisters_Offset
#define DSC_ad_DA                   17 + DSC_GlobalRegisters_Offset
#define DSC_ad_FRAME_RD_PTR			20 + DSC_GlobalRegisters_Offset
#define DSC_ad_PATTERN_LEN			21 + DSC_GlobalRegisters_Offset
#define DSC_ad_FRAME_CNT	  		22 + DSC_GlobalRegisters_Offset
#define DSC_ad_FRAME_READ			23 + DSC_GlobalRegisters_Offset
#define DSC_ad_ENC_X_TRIG			24 + DSC_GlobalRegisters_Offset
#define DSC_ad_ENC_X_POS			25 + DSC_GlobalRegisters_Offset
#define DSC_ad_ENC_Y_TRIG			26 + DSC_GlobalRegisters_Offset
#define DSC_ad_ENC_Y_POS			27 + DSC_GlobalRegisters_Offset
#define DSC_ad_SW_HW_VER   		    28 + DSC_GlobalRegisters_Offset
#define DSC_ad_PULSER_DEADTIME	    29 + DSC_GlobalRegisters_Offset
#define DSC_ad_ENC_XY_EXTRA	        30 + DSC_GlobalRegisters_Offset

#define DSC_ChannelRegisters_Offset		0x1000 / 4
#define DSC_ChannelRegisters_Size		2048
#define DSC_ad_MISC_CHANNEL 		      0 + DSC_ChannelRegisters_Offset
#define DSC_ad_FILT 					      1 + DSC_ChannelRegisters_Offset
#define DSC_ad_PULSER 				      2 + DSC_ChannelRegisters_Offset
#define DSC_ad_ACQ_CTRL 				   4 + DSC_ChannelRegisters_Offset
#define DSC_ad_ACQ_DELAY 			      5 + DSC_ChannelRegisters_Offset
#define DSC_ad_ECHO_CTRL_0 			   6 + DSC_ChannelRegisters_Offset
#define DSC_ad_ECHO_CTRL_1 			   7 + DSC_ChannelRegisters_Offset
#define DSC_ad_MULTITRACE 			      8 + DSC_ChannelRegisters_Offset
#define DSC_ad_GAIN_CTRL_0 			   9 + DSC_ChannelRegisters_Offset
#define DSC_ad_GAIN_CTRL_1 			   10 + DSC_ChannelRegisters_Offset
#define DSC_ad_WIN_1_X 				      11 + DSC_ChannelRegisters_Offset
#define DSC_ad_WIN_2_X 				      12 + DSC_ChannelRegisters_Offset
#define DSC_ad_WIN_3_X 				      13 + DSC_ChannelRegisters_Offset
#define DSC_ad_WIN_2_1_Y 			      14 + DSC_ChannelRegisters_Offset
#define DSC_ad_WIN_CTRL_3_Y 		      15 + DSC_ChannelRegisters_Offset

#define DSC_FIRCoefficients_Offset     0x2000 / 4
#define DSC_FIRCoefficients_Size		   4096

#define DSC_TGCPoints_Offset		      0x3000 / 4
#define DSC_TGCPoints_Size		         4096//2048

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ C O M A N D O S
// =============================================================================
class CRegister
{
	public:
   	CRegister();
      CRegister(int address, int num_data);
      ~CRegister() {}
      uint16 GetAddress (void) {return _address;}
      uint32 GetNumData (void) {return _num_data;}
      void Command (vector<TCommand> &command, int code, int get_update);
      int WR (int check_update=1);
      int RD (uint32 *data) {return TCP_CommandRD (_address, _num_data, data);}
      void Restore (void);
		uint32 GetRegister (void) {return *_ptr_data;};
      void SetRegister (uint32 data);
      uint32 *GetPtrRegister (void) {return (uint32*)_ptr_data;};
      void SetUpdate(void) { _update = 1;}
      void ResetUpdate(void) { _update = 0;}
      int GetUpdate(void) {return _update;}
      int OnChange(void) {return _update;}

   protected:
   	int _update;
      uint16 _address;
      uint16 _cmd;
      uint32 _num_data;
      uint32 *_ptr_data;
      uint32 *_ptr_data_hw;
      uint32 _restore;
      vector<uint16> _tr;
};

class CMEM : public CRegister
{
public:
	CMEM(int address, int num_data);
   ~CMEM() {};
   uint16 GetAddress(void) {return _address;}
   uint32 GetSize(void) {return (uint32)_mem.size() / (uint32)4;}
   int Reset (uint32 data=0);
   int Load (uint32 *data, int32 addr, int size_data);
   int SetAddressRange(uint16 addr_start, uint16 addr_end);

   vector<uint32> _mem;

private:
   uint16 _addr_start;
   uint16 _addr_end;
};

extern CMEM hw_fir;
extern CMEM hw_tgc;
extern int DSC_SW_FIR_COEF_NUM;
extern CTimer gb_no_hw_acq_time_stamp;

void HW_CreateRegisters (void);
void HW_DeleteRegisters (void);
int DSC_PRG (int check_update=1);
//long DSC_SaveConfig (char *file, long filepos);
int HW_SetConfig (void);
int HW_RDAcquisitionData (uint16 *buffer, int buffer_size, bool ack_always, bool clear_ethernet=false);
int DSC_RDEncoderValue (long *encoder, int id_encoder);
int DSC_RDEncoderIndex (unsigned long *encoder, int id_encoder);
//int DSC_RDEncoder (long *value, long *index, int id_encoder);
int HW_OpenSys (char *ip_address, int tcp_port, int udp_port);
int HW_OpenConnection ( char *ip_address,
                        int tcp_port,
                        int udp_port);
int HW_RDConnectionConfig (struct network_parameters_s* p_net_param);
int HW_WRConnectionConfig (struct network_parameters_s* p_net_param);
int HW_GetTCPPort(void);
int HW_GetUDPPort(void);
char *HW_GetIPAddress(void);
int DSC_CloseSys (void);
int HW_CloseConnection (void);
int HW_PrintRegisters (void);
int HW_PrintGlobalRegisters (void);
int HW_PrintChannelRegisters (void);
int HW_PrintMemory (uint16 address, uint32 size, char *file);
void ResetGlobalVariables_hwdsc_reg (void);
void HW_PrintFileConfig(FILE *f);

//extern int gb_run_sw;
//extern CCriticalSection *plock_run_sw;
extern int gb_connect_timeout;
extern int gb_connect_retry;
//extern int gb_no_hw;
extern int gb_register_to_file_gb;
extern int gb_register_to_file_ch;
extern int gb_register_to_file_fir;
extern int gb_dsc_rf_filter_limit_low;
extern int gb_ethernet_connected;
extern int gb_dsc_bandwidth_system;

extern int gb_tcp_port;
extern int gb_udp_port;
extern char gb_ip_address[30];

extern char gb_ethernet_file_log[255];

extern vector<unsigned long> gb_no_hw_acq_index;
extern vector<int> gb_no_hw_log_acq_index;
extern int gb_no_hw_acq_encoder_value;
extern int gb_no_hw_acq_encoder_index;

extern float gb_pulse_p_width_factor;
extern float gb_prf;
extern bool gb_acq_stoped;
extern bool gb_hw_updated;

#endif


