// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

//#include <winsock2.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include "hwdsc_command.h"
#include "hwdsc_comm.h"
#include "hwdsc_reg.h"
#include "hwdsc_error_code.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_reg.h"
#include "hwdsc_config.h"
#include "hwdsc.h"
#include "log.h"
#include "pc_startup_gate.h"
#include "eth_global.h"

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_Reset (void)
{
int result;
uint32 trig_src = hw_gb.TRIGGER_CTRL->TRIG_SRC();

   if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_WR))
      return ELOG(charEHW_Acquire, EHW_Acquire);

   try
   {
      // Disparo por software
      hw_gb.TRIGGER_CTRL->TRIG_SRC(0);
      if ((result = hw_gb.TRIGGER_CTRL->WR(false)) < 0) return RLOG(result);

      // Borra la memoria
      //if ((result = DSC_ClearMemoryLocked()) < 0) return RLOG(result);
      if ((result = DSC_ClearMemory()) < 0) return RLOG(result);

      hw_gb.TRIGGER_CTRL->TRIG_SRC(DSC_StartupHoldingTriggers() ? 0 : trig_src);
      if ((result = hw_gb.TRIGGER_CTRL->WR(false)) < 0) return RLOG(result);
   }
   __finally
   {
      if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
   }



//   difra_trigger_state(dsc_tcp_sd);
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_ResetEncoderValue (int encoder)
{
//int result;

   if (encoder < 0 || encoder >= DSCHW_N_ENCODERS) return ELOG(charEHW_ENCODER,EHW_ENCODER);

   switch(encoder)
   {
   case 0:
      hw_gb.ENC_X_POS->CPX(1);
      hw_gb.ENC_X_POS->WR();
      hw_gb.ENC_X_POS->CPX(0);
      break;
   case 1:
      hw_gb.ENC_Y_POS->CPY(1);
      hw_gb.ENC_Y_POS->WR();
      hw_gb.ENC_Y_POS->CPY(0);
      break;
   default: return ELOG(charEHW_ENCODER,EHW_ENCODER); break;
   }
	return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_ResetEncoderIndex (int encoder)
{
   if (encoder < 0 || encoder >= DSCHW_N_ENCODERS) return ELOG(charEHW_ENCODER,EHW_ENCODER);

   switch(encoder)
   {
   case 0:
      hw_gb.INDEX_X_REG->CIX(1);
      hw_gb.INDEX_X_REG->WR();
      hw_gb.INDEX_X_REG->CIX(0);
      break;
   case 1:
      hw_gb.INDEX_Y_REG->CIY(1);
      hw_gb.INDEX_Y_REG->WR();
      hw_gb.INDEX_Y_REG->CIY(0);
      break;
   default: return ELOG(charEHW_ENCODER,EHW_ENCODER); break;
   }
	return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_Run (int wait)
{
    if (DSC_StartupWorkersHeld()) return 0;
int result = 0;
uint32 reg;

   if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_WR))
      return EHW_NONE;// ELOG(charEHW_Acquire, EHW_Acquire);

   try
   {
      if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_TRIG_STAT, 1, &reg)) < 0)
         return RLOG(result);

      reg &= 0x00000007;
      result = 0;
      if (reg == 1)
      {
         hw_gb.CTRL->SW_TRIG(1);
         result = hw_gb.CTRL->WR();
         hw_gb.CTRL->SW_TRIG(0);
         result = 1;
      }
      //switch (reg)
      //{
      //case 0: // WAIT_REARM
      //   ELOG("ERROR SOFTWARE TRIGGER: WAIT REARM", -1);
      //   break;
      //case 1: // ARMED
      //   hw_gb.CTRL->SW_TRIG(1);
      //   result = hw_gb.CTRL->WR();
      //   hw_gb.CTRL->SW_TRIG(0);
      //   result = 1;
      //   break;
      //case 2: // WAIT_ECHO_DELAY
      //   ELOG("ERROR SOFTWARE TRIGGER: WAIT_ECHO_DELAY", -1);
      //   break;
      //case 3: // WAIT_ECHO
      //   ELOG("ERROR SOFTWARE TRIGGER: WAIT_ECHO", -1);
      //   break;
      //case 4: // WAIT_ACQ_DELAY
      //   ELOG("ERROR SOFTWARE TRIGGER: WAIT_ACQ_DELAY", -1);
      //   break;F
      //case 5: // AQUIRING
      //   ELOG("ERROR SOFTWARE TRIGGER: AQUIRING", -1);
      //   break;
      //case 6: // WAIT_PROCESS
      //   ELOG("ERROR SOFTWARE TRIGGER: WAIT_PROCESS", -1);
      //   break;
      //case 7: // WAIT_T_HOLD
      //   ELOG("ERROR SOFTWARE TRIGGER: WAIT_T_HOLD", -1);
      //   break;
      //}
   }
   __finally
   {
      if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
   }

   if (result < 0) return RLOG(result);
   //if (result > 0)
   //{
   //   if (plock_run_sw != NULL) plock_run_sw->Acquire();
   //   gb_run_sw++;
   //   if (plock_run_sw != NULL) plock_run_sw->Release();
   //}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_ClearMemoryLocked(void)
{
    int result;
    uint32 actual, saved = hw_gb.TRIGGER_CTRL->TRIG_SRC();
    if (gb_no_hw) return EHW_NONE;
    if (!DSC_Connected()) return ELOG("DDR_CLEAR: not connected",EHW_TCP_CONNECT);
    hw_gb.TRIGGER_CTRL->TRIG_SRC(0);
    if ((result=hw_gb.TRIGGER_CTRL->WR(false))<0) return RLOG(result);
    if ((result=difra_read_32(dsc_tcp_sd,5,1,&actual))<0) return RLOG(result);
    if ((actual & 0xC0000000UL)!=0)
        return ELOG("DDR_CLEAR: triggers not disabled",EHW_DataInconsistency);
    if ((result=clear_DDR_confirmed(dsc_tcp_sd,0))<0) return RLOG(result);
    hw_gb.TRIGGER_CTRL->TRIG_SRC(DSC_StartupHoldingTriggers() ? 0 : saved);
    return RLOG(hw_gb.TRIGGER_CTRL->WR(false));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_ClearMemory(void)
{
    int result = EHW_NONE;

    if (DSC_Connected()) result = clear_DDR(dsc_tcp_sd, 0);
    return RLOG(result);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int DSC_ClearMemory(void)
//{
//    if (gb_plock_tcp!=NULL && !gb_plock_tcp->Acquire(CS_WR))
//        return ELOG(charEHW_Acquire,EHW_Acquire);
//    try 
//    { 
//        return DSC_ClearMemoryLocked(); 
//    }
//    __finally 
//    { 
//        if (gb_plock_tcp!=NULL) gb_plock_tcp->Release(); 
//    }
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//void HW_Stop(void)
//{
//int result;
//uint32 trig_src = 0;
//uint16 address = hw_gb.TRIGGER_CTRL->GetAddress();
//uint32 num_data = hw_gb.TRIGGER_CTRL->GetNumData();
//
//   if (DSC_Connected())
//   {
//      if ((result = difra_write_32 (dsc_tcp_sd, address, num_data/4, (const uint32 *)&trig_src)) < 0)
//         {RLOG(result);}
//   }
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//void HW_Start(void)
//{
//int result;
//uint32 trig_src = hw_gb.TRIGGER_CTRL->TRIG_SRC();
//uint16 address = hw_gb.TRIGGER_CTRL->GetAddress();
//uint32 num_data = hw_gb.TRIGGER_CTRL->GetNumData();
//
//   if (DSC_Connected())
//   {
//      if ((result = difra_write_32 (dsc_tcp_sd, address, num_data/4, (const uint32 *)&trig_src)) < 0)
//         {RLOG(result);}
//   }
//}


static PCStartupGate dsc_startup_gate;
int DSC_StartupBegin(void)
{
    return dsc_startup_gate.Begin() ? EHW_NONE : ELOG("STARTUP: already preparing",EHW_Acquire);
}
bool DSC_StartupHoldingTriggers(void) { return dsc_startup_gate.HoldTriggers(); }
bool DSC_StartupWorkersHeld(void) { return dsc_startup_gate.WorkersHeld(); }
int DSC_StartupCommit(void)
{
    return dsc_startup_gate.Commit() ? EHW_NONE : ELOG("STARTUP: invalid commit",EHW_Acquire);
}
int DSC_StartupRelease(void) { return dsc_startup_gate.Release() ? EHW_NONE : ELOG("STARTUP: cancelled",EHW_Acquire); }
void DSC_StartupFail(void) { dsc_startup_gate.Fail(); }
void DSC_StartupEndFailure(void) { dsc_startup_gate.EndFailure(); }
int DSC_StartupEnterStop(void) { return dsc_startup_gate.BeginStop() ? EHW_NONE : ELOG("STARTUP: stop requested while preparing",EHW_Acquire); }
void DSC_StartupLeaveStop(bool success) { dsc_startup_gate.EndStop(success); }

int DSC_StartupForceOff(void)
{
    int result;
    uint32 actual=0;
    if (gb_no_hw) { hw_gb.TRIGGER_CTRL->TRIG_SRC(0); return EHW_NONE; }
    if (!DSC_Connected()) return ELOG("STARTUP: not connected",EHW_TCP_CONNECT);
    if (gb_plock_tcp!=NULL && !gb_plock_tcp->Acquire(CS_WR))
        return ELOG(charEHW_Acquire,EHW_Acquire);
    try {
        hw_gb.TRIGGER_CTRL->TRIG_SRC(0);
        if ((result=hw_gb.TRIGGER_CTRL->WR(false))<0) return RLOG(result);
        if ((result=difra_read_32(dsc_tcp_sd,5,1,&actual))<0) return RLOG(result);
        if ((actual & 0xC0000000UL)!=0)
            return ELOG("STARTUP: trigger disable not confirmed",EHW_DataInconsistency);
        return EHW_NONE;
    }
    __finally { if (gb_plock_tcp!=NULL) gb_plock_tcp->Release(); }
}
