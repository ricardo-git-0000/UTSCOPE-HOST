//---------------------------------------------------------------------------
#ifndef hwdsc_commandH
#define hwdsc_commandH
//---------------------------------------------------------------------------

//int HW_Run (int wait);
int HW_Reset (void);
int DSC_ClearMemory (void);
int HW_ResetEncoderValue (int encoder);
int HW_ResetEncoderIndex (int encoder);
void HW_Stop (void);
void HW_Start (void);

/* Internal: caller already owns gb_plock_tcp. */
int DSC_ClearMemoryLocked(void);

int DSC_StartupBegin(void);
bool DSC_StartupHoldingTriggers(void);
bool DSC_StartupWorkersHeld(void);
int DSC_StartupCommit(void);
int DSC_StartupRelease(void);
void DSC_StartupFail(void);
void DSC_StartupEndFailure(void);
int DSC_StartupEnterStop(void);
void DSC_StartupLeaveStop(bool success);
int DSC_StartupForceOff(void);

#endif
