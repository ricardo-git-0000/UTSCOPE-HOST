using System;
using System.Runtime.InteropServices;
using System.Text;

namespace APIUT_Wrapper
{
    public class APIUT
	{
        #region Fields

        public const string dll_path_ = @"apiut_x64.dll";
		//public const string dll_path_ = @"apiut_x86.dll";

		#endregion Fields

		#region Property

		public string DLLPath {get => dll_path_;}

        #endregion Property

        #region Members (APIUT.DLL Functions)

        #region System Functions

        // _____________________________________________________________________________
        // ------ System Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        int UT_SaveFileConfig_EthernetLog(char* file_log);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SaveFileConfig_EthernetLog(String file_log);

        // -----------------------------------------------------------------------------
        /**
        int UT_SendEthernetConfigPort(char* data, int size_data);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SendEthernetConfigPort(Byte[] data, Int32 size_data);
        
		// -----------------------------------------------------------------------------
        /**
        int UT_OpenSys(char* ip_address, int tcp_port, int udp_port);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_OpenSys(String ip_address, Int32 tcp_port, Int32 udp_port);

		// -----------------------------------------------------------------------------
		/**
        int UT_CloseSys(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CloseSys();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetNoHardware(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetNoHardware(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetNoHardware(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetNoHardware();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSignalTest(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSignalTest(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSignalTest(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSignalTest();

		// -----------------------------------------------------------------------------
		/**
        int UT_InfoBandwidthSystem(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_InfoBandwidthSystem();

		// -----------------------------------------------------------------------------
		/**
        void UT_ResetBandwidthSystem(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void UT_ResetBandwidthSystem();

		// -----------------------------------------------------------------------------
		/**
        void UT_SetLowFrequencySystem(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void UT_SetLowFrequencySystem();

		// -----------------------------------------------------------------------------
		/**
        void UT_SetStandardFrequencySystem(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void UT_SetStandardFrequencySystem();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetError(Int32 error_code, char *str);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetError(Int32 error_code, StringBuilder str);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetFileLogPath(char* path);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetFileLogPath(String  data);

		// -----------------------------------------------------------------------------
		/**
        void UT_SetFileScanDataEnabled(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void UT_SetFileScanDataEnabled(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetFileScanDataEnabled(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetFileScanDataEnabled();

		// -----------------------------------------------------------------------------
		/**
        void UT_SetFileLogEnabled(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void UT_SetFileLogEnabled(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetFileLogEnabled(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetFileLogEnabled();

		// -----------------------------------------------------------------------------
		/**
        int UT_InfoUTChannelName(char* data, int size_mem, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_InfoUTChannelName(StringBuilder data, Int32 size_mem, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_InfoUTChannelIsEmitter(int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_InfoUTChannelIsEmitter(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_InfoUTChannelIsReceiver(int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_InfoUTChannelIsReceiver(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_InfoUTConnectorsNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_InfoUTConnectorsNumber();

		// -----------------------------------------------------------------------------
		/**
        int UT_InfoLibraryVersion(char* data, Int32 mem_size);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_InfoLibraryVersion(StringBuilder data, Int32 size_mem);

		// -----------------------------------------------------------------------------
		/**
        int UT_InfoAPIMathVersion(char* data, Int32 mem_size);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_InfoAPIMathVersion(StringBuilder data, Int32 size_mem);

		// -----------------------------------------------------------------------------
		/**
        int UT_InfoMathLibraryVersion(char* data, Int32 mem_size);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_InfoMathLibraryVersion(StringBuilder data, Int32 size_mem);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetDSC_HWVersion(Int32* branch, Int32* major, Int32* minor);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetDSC_HWVersion(ref Int32 branch, ref Int32 major, ref Int32 minor);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetDSC_SWVersion(Int32* branch, Int32* major, Int32* minor);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetDSC_SWVersion(ref Int32 branch, ref Int32 major, ref Int32 minor);

		// -----------------------------------------------------------------------------
		/**
        int UT_LoadFileConfig(char* file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_LoadFileConfig(string file);

		// -----------------------------------------------------------------------------
		/**
        int UT_SaveFileConfig(char* file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SaveFileConfig(string file);

		// -----------------------------------------------------------------------------
		/**
        int UT_PrintFileConfig(char* file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_PrintFileConfig(string file);

		// -----------------------------------------------------------------------------
		/**
        int UT_LoadXMLFileConfig(char* file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_LoadXMLFileConfig(string file);

		// -----------------------------------------------------------------------------
		/**
        int UT_SaveXMLFileConfig(char* file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SaveXMLFileConfig(string file);

		// -----------------------------------------------------------------------------
		/**
        int UT_SaveFileAcquisition(char* file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SaveFileAcquisition(String file);

		// -----------------------------------------------------------------------------
		/**
        int UT_LoadFileAcquisition(char* file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_LoadFileAcquisition(String file);

		// -----------------------------------------------------------------------------
		/**
        int UT_SaveACQFileAcquisition(char* file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SaveACQFileAcquisition(String file);

		// -----------------------------------------------------------------------------
		/**
        int UT_LoadACQFileAcquisition(char* file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_LoadACQFileAcquisition(String file);

        // -----------------------------------------------------------------------------
        /**
        int UT_FileAcquisition_Progress(char* str, int *progress);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_FileAcquisition_Progress(StringBuilder str, ref Int32 progress);

		// -----------------------------------------------------------------------------
		/**
        int UT_LoadFileAcquisition_Size(int *progress_auxiliar, int *progress_trigger);
        */
		// -----------------------------------------------------------------------------
		//[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		//public static extern Int32 UT_LoadFileAcquisition_Size(ref Int32 progress_auxiliar, ref Int32 progress_trigger);

		// -----------------------------------------------------------------------------
		/**
        int UT_UpdateScanData_Progress(char* str, int *progress_auxiliar, int *progress_trigger);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_UpdateScanData_Progress(StringBuilder str, ref Int32 progress_auxiliar, ref Int32 progress_trigger);

		// -----------------------------------------------------------------------------
		/**
        int UT_UpdateScanData(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_UpdateScanData(Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_UpdateScanData_SWGate(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_UpdateScanData_SWGate(Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetMemory_BufferDifraScope(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetMemory_BufferDifraScope();

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetMemoryUsed_BufferDifraScope(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetMemoryUsed_BufferDifraScope();

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetMemoryUsed_BufferAcquisitions(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetMemoryUsed_BufferAcquisitions();

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetMemoryUsed_BufferAcquisitionsNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetMemoryUsed_BufferAcquisitionsNumber();

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetMemory_AcquisitionDataChannel(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetMemory_AcquisitionDataChannel();

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetMemoryUsed_BufferFrames(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetMemoryUsed_BufferFrames(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetMemoryUsed_BufferFramesNumber(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetMemoryUsed_BufferFramesNumber(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetNetConfig(char* ip_address, int tcp_port, int short udp_port);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetNetConfig(String ip_address, Int32 tcp_port, Int32 udp_port);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetNetConfig(char* ip_address, int *tcp_port, int short *udp_port);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetNetConfig(StringBuilder ip_address, ref Int32 tcp_port, ref Int32 udp_port);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetServerLogEnabled(int data);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetServerLogEnabled(Int32 data);

        // -----------------------------------------------------------------------------
        /**
        int UT_GetServerLogEnabled(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetServerLogEnabled();

        #endregion System Functions

        #region Acquisition Data Functions

        // _____________________________________________________________________________
        // ------ Acqusition Data Functions
        // =============================================================================

        // ------ Control Acquisition Functions ----------------------------------------

        // -----------------------------------------------------------------------------
        /**
        void UT_SetAuxiliaryStartIndex(int data);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern void UT_SetAuxiliaryStartIndex(Int32 data);
        
        // -----------------------------------------------------------------------------
        /**
        int UT_GetBufferLastIndex(unsigned long* index_trigger, unsigned long* index_auxiliar, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferLastIndex(ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        void UT_SetLeftShift(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void UT_SetLeftShift(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAScanDataNumber (int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAScanDataNumber(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        void UT_MemoryClear(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void UT_MemoryClear();

		// -----------------------------------------------------------------------------
		/**
        int UT_Acquiring(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_Acquiring();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEndScan(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEndScan();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetOutStartLineScan(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetOutStartLineScan();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetOutEndLineScan(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetOutEndLineScan();

		// -----------------------------------------------------------------------------
		/**
        int UT_Stop(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_Stop();

		// -----------------------------------------------------------------------------
		/**
        int UT_Start(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_Start();

        // -----------------------------------------------------------------------------
        /**
        int UT_Pause(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_Pause();

        // -----------------------------------------------------------------------------
        /**
        int UT_Continue(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_Continue();

        // -----------------------------------------------------------------------------
        /**
        void UT_BufferClear(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern void UT_BufferClear();

        // -----------------------------------------------------------------------------
        /**
        int UT_StartMode(int mode, int auxiliary_start_index);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_StartMode(Int32 mode, Int32 auxiliary_start_index);

		// ------ Automatic Acquire Acquisition Functions -------------------------

		// -----------------------------------------------------------------------------
		/**
        int UT_ACQ_StartPRF(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ACQ_StartPRF();

		// -----------------------------------------------------------------------------
		/**
        int UT_ACQ_StartExternalTrigger(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ACQ_StartExternalTrigger();

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_ACQ_GetBufferAcquisitionNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_ACQ_GetBufferAcquisitionNumber();

		// -----------------------------------------------------------------------------
		/**
        void UT_ACQ_ClearMemory(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void UT_ACQ_ClearMemory();

		// -----------------------------------------------------------------------------
		/**
        int UT_ACQ_GetBuffer_1(short int* data, unsigned long size_data, unsigned long* counter, unsigned long* time_stamp, unsigned short* status, int timeout_ms, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ACQ_GetBuffer_1(ref Int16 data, UInt32 size_data, ref UInt32 counter, ref UInt32 time_stamp, ref UInt16 status, Int32 timeut_ms, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_ACQ_GetBuffer_2(short int* data, unsigned long size_data, unsigned long* counter, unsigned long* time_stamp, short int* hw_gate_peak, short int* hw_gate_peak_pos, short int* hw_gate_alarm, short int* sw_gate_peak, short int* sw_gate_peak_pos, short int* sw_gate_alarm, unsigned short* status, int timeout_ms, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ACQ_GetBuffer_2(ref Int16 data, UInt32 size_data, ref UInt32 counter, ref UInt32 time_stamp, ref Int16 hw_gate_peak, ref Int16 hw_gate_peak_pos, ref Int16 hw_gate_alarm, ref Int16 sw_gate_peak, ref Int16 sw_gate_peak_pos, ref Int16 sw_gate_alarm, ref UInt16 status, Int32 timeut_ms, Int32 id_vch);

		// ------ Start / Stop Automatic Acquisition Functions -------------------------

		// -----------------------------------------------------------------------------
		/**
        int UT_StartEncoderScan(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_StartEncoderScan(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_StartEncoderScan(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_StartExternalTriggerScan();

		// -----------------------------------------------------------------------------
		/**
        int UT_StartPRFScan(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_StartPRFScan();

		// -----------------------------------------------------------------------------
		/**
        int UT_StartSwPRFScan(Int32 freq_hz);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_StartSwPRFScan(Int32 freq_hz);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAScanDataFormat(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAScanDataFormat(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAScanDataFormat(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAScanDataFormat();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateDataFormat(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateDataFormat(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWGateDataFormat(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetHWGateDataFormat();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferAScanData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferAScanData(ref Int16 data, UInt32 size_data, ref UInt32 n_data, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferAScanData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferAScanData_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferAScanLastData (short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferAScanLastData(ref Int16 data, UInt32 size_data, ref UInt32 n_data, ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferAScanLastData_int8 (__int8* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferAScanLastData_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetBScanDataNumber(int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern ulong UT_GetBScanDataNumber(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferBScanData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferBScanData(ref Int16 data, UInt32 size_data, ref UInt32 n_data, UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferBScanData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferBScanData_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferBScanLastData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_auxiliar, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferBScanLastData(ref Int16 data, UInt32 size_data, ref UInt32 n_data, ref UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferBScanLastData_int8(__int8* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_auxiliar, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferBScanLastData_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, ref UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferBScanTriggerData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferBScanTriggerData(ref Int16 data, UInt32 size_data, ref UInt32 n_data, UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferBScanTriggerData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferBScanTriggerData_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, UInt32 index_auxiliar, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetCScanHWGatePeakADValue_DataNumber(int gate, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetCScanHWGatePeakADValue_DataNumber(Int32 gate, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferCScanHWGate_PeakADValue (short int* data, unsigned long size_data, unsigned long* n_data, int gate, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferCScanHWGate_PeakADValue(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferCScanHWGate_PeakADValue_int8 (__int8* data, unsigned long size_data, unsigned long* n_data, int gate, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferCScanHWGate_PeakADValue_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetCScanHWGatePeakADValue_DataNumber(int gate, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetCScanHWGatePositionSample_DataNumber(Int32 gate, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferCScanHWGate_PeakADValue (   short Int32* data,
                                                    unsigned long size_data,
                                                    unsigned long* n_data,
                                                    int gate,
                                                    int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferCScanHWGate_PositionSample(ref Int16 data,
																			UInt32 size_data,
																			ref UInt32 n_data,
																			Int32 gate,
																			Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetCScanHWGateAlarm_DataNumber(int gate, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetCScanHWGateAlarm_DataNumber(Int32 gate, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferCScanHWGate_Alarm (short Int32* data, unsigned long size_data, unsigned long* n_data, int gate, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferCScanHWGate_Alarm(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetCScanSWGatePeakADValue_DataNumber(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetCScanSWGatePeakADValue_DataNumber(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferCScanSWGate_PeakADValue(short int* data, unsigned long size_data, unsigned long* n_data, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferCScanSWGate_PeakADValue(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetCScanSWGatePositionSample_DataNumber(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetCScanSWGatePositionSample_DataNumber(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferCScanSWGate_PositionSample(short int* data, unsigned long size_data, unsigned long* n_data, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferCScanSWGate_PositionSample(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetCScanSWGateAlarm_DataNumber(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetCScanSWGateAlarm_DataNumber(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferCScanSWGate_Alarm(short int* data, unsigned long size_data, unsigned long* n_data, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferCScanSWGate_Alarm(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferHWGate(short int* ptr_peak_ad_value, short int* ptr_position, unsigned short* ptr_start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short* ptr_alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferHWGate(ref Int16 ptr_peak_ad_value, ref Int16 ptr_position, ref Int16 ptr_start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 ptr_alarm, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferHWGate_int8(__int8* ptr_peak_ad_value, short int* ptr_position, unsigned short* ptr_start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short* ptr_alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferHWGate_int8(ref SByte ptr_peak_ad_value, ref Int16 ptr_position, ref Int16 ptr_start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 ptr_alarm, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferSWGate_Alarm(unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferSWGate_Alarm(UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_GetBufferSWGate(short int* peak_ad_value, short int* position_sample, unsigned short* start_sample, unsigned short* end_sample, float* peak_value, float* position_time, float* position_distance, unsigned short* alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferSWGate(ref Int16 peak_ad_value, ref Int16 position_sample, ref Int16 start_sample, ref Int16 end_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 alarm, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferSWGate_MultiplePeaks(short int* peak_ad_value, short int* position_sample, unsigned short* start_sample, float* peak_value, float* position_time, float* position_distance, unsigned short* alarm, int n_peaks, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch)
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferSWGate_MultiplePeaks(ref Int16 peak_ad_value, ref Int16 position_sample, ref Int16 start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 alarm, Int32 n_peaks, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferSWGateValue(float* ptr_peak, float* ptr_position, unsigned short* ptr_start_sample, unsigned short* ptr_alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferSWGateValue(ref float ptr_peak, ref float ptr_position, ref Int16 ptr_start_sample, ref Int16 ptr_alarm, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferHWGateLastData(short int* peak_ad_value, short int* position_sample, unsigned short* start_sample, float* peak_value, float* position_time, float* position_distance, unsigned short* alarm, unsigned long* index_trigger, unsigned long* index_auxiliar, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferHWGateLastData(ref Int16 peak_ad_value, ref Int16 position_sample, ref UInt16 start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref UInt16 alarm, ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetBufferHWGateLastData_int8(short int* peak_ad_value, short int* position_sample, unsigned short* start_sample, float* peak_value, float* position_time, float* position_distance, unsigned short* alarm, unsigned long* index_trigger, unsigned long* index_auxiliar, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferHWGateLastData_int8(ref SByte peak_ad_value, ref Int16 position_sample, ref UInt16 start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref UInt16 alarm, ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        long UT_GetBufferEncoderValueLast(unsigned long* index_trg, unsigned long* index_aux, int id_encoder, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetBufferEncoderValueLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_encoder, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        long UT_GetBufferEncoderValue(unsigned long index_trg, unsigned long index_aux, int id_encoder, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetBufferEncoderValue(UInt32 index_trg, UInt32 index_aux, Int32 id_encoder, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferEncoderIndexLast(unsigned long* index_trg, unsigned long* index_aux, int id_encoder, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferEncoderIndexLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_encoder, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferEncoderIndex(unsigned long index_trg, unsigned long index_aux, int id_encoder, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferEncoderIndex(UInt32 index_trg, UInt32 index_aux, Int32 id_encoder, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned short UT_GetBufferTriggerErrorLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt16 UT_GetBufferTriggerErrorLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned short UT_GetBufferTriggerError(unsigned long index_trg, unsigned long index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt16 UT_GetBufferTriggerError(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferTimeStampLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferTimeStampLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferTimeStamp(unsigned long index_trg, unsigned long index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferTimeStamp(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferAcqCounterLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferAcqCounterLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferAcqCounter(unsigned long index_trg, unsigned long index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferAcqCounter(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferTrgCounterLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferTrgCounterLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferTrgCounter(unsigned long index_trg, unsigned long index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferTrgCounter(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned short UT_GetBufferHWFreeMemoryLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt16 UT_GetBufferHWFreeMemoryLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferUserTagLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferUserTagLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned short UT_GetBufferHWFreeMemory(unsigned long index_trg, unsigned long index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt16 UT_GetBufferHWFreeMemory(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetBufferUserTag(unsigned long index_trg, unsigned long index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetBufferUserTag(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetTriggerErrorPRFCounter(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetTriggerErrorPRFCounter();

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetTriggerErrorNoArmedCounter(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetTriggerErrorNoArmedCounter();

        // -----------------------------------------------------------------------------
        /**
        unsigned long UT_GetTriggerErrorNoMemoryCounter(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern UInt32 UT_GetTriggerErrorNoMemoryCounter();

        // -----------------------------------------------------------------------------
        /**
        unsigned char UT_GetBufferDataLostLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Byte UT_GetBufferDataLostLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        unsigned char UT_GetBufferDataLost(unsigned long index_trg, unsigned long index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Byte UT_GetBufferDataLost(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);

        // ------ User Trigger Acquisition Functions -----------------------------------

        // -----------------------------------------------------------------------------
        /**
        int UT_Trigger (void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_Trigger();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTriggerAScanData (short Int32* data, Int32 size_mem, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTriggerAScanData(ref Int16 data, Int32 size_mem, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTriggerHWGate (   short Int32* peak_ad_value,
                                    short Int32* position_sample,
                                    unsigned short* start_sample,
                                    float* peak_percent,
                                    float* position_time,
                                    unsigned short* alarm,
                                    Int32 gate,
                                    Int32 ch);        
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTriggerHWGate(ref Int16 peak_ad_value,
															ref Int16 position_sample,
															ref UInt16 start_sample,
															ref float peak_percent,
															ref float position_time,
															ref UInt16 alarm,
															Int32 gate,
															Int32 ch);

		#endregion Acquisition Data Functions

		#region Acquisition Parameters Functions

		// _____________________________________________________________________________
		// ------ Acquisition Parameters Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int UT_SetGain(float data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetGain(float data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetGain(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetGain(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAcqMode(Int32 data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAcqMode(Int32 data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAcqMode(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAcqMode(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAttenuator(Int32 data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAttenuator(Int32 data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAttenuator(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAttenuator(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTriggerLevelEnable(Int32 data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTriggerLevelEnable(Int32 data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTriggerLevel(float data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTriggerLevel(float data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetMaterialVelocity(float data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetMaterialVelocity(float data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetMaterialVelocity(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetMaterialVelocity(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetMaterialVelocityType(char* material, int material_velocity_type, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetMaterialVelocityType(String material, Int32 material_velocity_type, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetMaterialVelocityType(int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetMaterialVelocityType(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetMaterial(char* data, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetMaterial(String data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetMaterial(char* data, int size_mem, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetMaterial(StringBuilder data, Int32 size_mem, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetPRF(float data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetPRF(float data);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetPRF(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetPRF();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSwPRF(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSwPRF(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetSwPRF(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetSwPRF();

		// -----------------------------------------------------------------------------
		/**
        float UT_SetAcqDistance(float data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_SetAcqDistance(float data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetAcqDistance(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetAcqDistance(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_SetAcqTime(float data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_SetAcqTime(float data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetAcqTime(nt ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetAcqTime(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAcqDelayTime(float data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAcqDelayTime(float data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetAcqDelayTime(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetAcqDelayTime(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAcqDelayDistance(float data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAcqDelayDistance(float data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetAcqDelayDistance(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetAcqDelayDistance(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTriggerSource(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTriggerSource(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTriggerSource(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTriggerSource();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTriggerLevelEnable(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTriggerLevelEnable(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetTriggerLevel(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetTriggerLevel(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSamplesTime(float* samples_time, Int32 size_data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSamplesTime(ref float samples_time, Int32 size_data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSamplesDistance(float* samples_distance, Int32 size_data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSamplesDistance(ref float samples_distance, Int32 size_data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTriggerEntryPoint (float *x_coordinate, int size_data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTriggerEntryPoint(ref float x_coordinate, Int32 size_data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAuxiliarEntryPoint (float *coordinate_auxiliar_line, int size_data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAuxiliarEntryPoint(ref float coordinate_auxiliar_line, Int32 size_data);

		#endregion Acquisition Parameters Functions

		#region Pulser Functions

		// _____________________________________________________________________________
		// ------ Pulser Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int UT_SetPulserEnable(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetPulserEnable(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetPulserEnable(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetPulserEnable();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetPulseWidth(float pulse_width, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetPulseWidth(float pulse_width, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetPulseWidth(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetPulseWidth(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetPulsesNumber(Int32 n_pulses, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetPulsesNumber(Int32 n_pulses, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetPulsesNumber(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetPulsesNumber(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetPulseAmplitude(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetPulseAmplitude(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetPulseAmplitude(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetPulseAmplitude();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetPulseAmplitudeCode(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetPulseAmplitudeCode();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAutoPulseWidth(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAutoPulseWidth(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAutoPulseWidth(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAutoPulseWidth();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetExternalTriggerMask(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetExternalTriggerMask(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetExternalTriggerMask(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetExternalTriggerMask();

		#endregion Pulser Functions

		#region Digital Signal Processing Functions

		// _____________________________________________________________________________
		// ------ Digital Signal Processing Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
		int UT_SetSamplingFrequency(Int32 data, Int32 ch);
		*/
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSamplingFrequency(Int32 data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetSamplingFrequency(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetSamplingFrequency(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAutoSamplingFrequency(Int32 data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAutoSamplingFrequency(Int32 data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAutoSamplingFrequency(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAutoSamplingFrequency(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetDownSamplingFactor(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetDownSamplingFactor(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetProcessingType(Int32 type, Int32 n_signals, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetProcessingType(Int32 type, Int32 n_signals, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetProcessingType(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetProcessingType(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetProcessingNSignals(Int32 type, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetProcessingNSignals(Int32 type, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAverageNSignalsRegister(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAverageNSignalsRegister(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEMIFilterNSignalsRegister(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEMIFilterNSignalsRegister(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetReductionFactor(Int32 data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetReductionFactor(Int32 data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetReductionFactor(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetReductionFactor(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWRFFilterLimitLow(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWRFFilterLimitLow(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWRFFilterLimitLow(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetHWRFFilterLimitLow();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWRFFilterEnable(Int32 data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWRFFilterEnable(Int32 data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWRFFilterEnable(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetHWRFFilterEnable(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWRFFilter(float low_frequency, float high_frequency, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWRFFilter(float low_frequency, float high_frequency, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetHWRFFilterLow(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetHWRFFilterLow(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetHWRFFilterHigh(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetHWRFFilterHigh(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAutoRFFilter(Int32 data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAutoRFFilter(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAutoRFFilter(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAutoRFFilter();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetEMAFilter(int enabled, float factor, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEMAFilter(Int32 enabled, float factor, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSMAFilter(int enabled, int kernel, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSMAFilter(Int32 enabled, Int32 kernel, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEMAFilter(int enabled, float kernel, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEMAFilter(ref Int32 enabled, ref float kernel, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSMAFilter(int enabled, int kernel, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSMAFilter(ref Int32 enabled, ref int kernel, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetAScanAlignmentEnabled(int data, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetAScanAlignmentEnabled(Int32 data, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetAScanAlignmentThreshold(float data, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetAScanAlignmentThreshold(float data, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetAScanAlignmentStartDistance(float data, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetAScanAlignmentStartDistance(float data, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetAScanAlignmentStartTime(float data, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetAScanAlignmentStartTime(float data, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetAScanAlignmentEndDistance(float data, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetAScanAlignmentEndDistance(float data, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetAScanAlignmentEndTime(float data, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetAScanAlignmentEndTime(float data, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_GetAScanAlignmentEnabled(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetAScanAlignmentEnabled(Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        float UT_GetAScanAlignmentThreshold(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern float UT_GetAScanAlignmentThreshold(Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        float UT_GetAScanAlignmentStartDistance(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern float UT_GetAScanAlignmentStartDistance(Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        float UT_GetAScanAlignmentStartTime(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern float UT_GetAScanAlignmentStartTime(Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        float UT_GetAScanAlignmentStartSamples(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetAScanAlignmentStartSamples(Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        float UT_GetAScanAlignmentEndDistance(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern float UT_GetAScanAlignmentEndDistance(Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        float UT_GetAScanAlignmentEndTime(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern float UT_GetAScanAlignmentEndTime(Int32 id_vch);
		
		// -----------------------------------------------------------------------------
        /**
        float UT_GetAScanAlignmentEndSamples(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetAScanAlignmentEndSamples(Int32 id_vch);

        #endregion Digital Signal Processing Functions

        #region Virtual Channels Functions

        // _____________________________________________________________________________
        // ------ Virtual Channels Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        int UT_AddVirtualChannel(char *name, int tx, int rx, int pe_tr);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_AddVirtualChannel(String name, Int32 tx, Int32 rx, Int32 pe_tr);

		// -----------------------------------------------------------------------------
		/**
        int UT_DeleteVirtualChannel(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_DeleteVirtualChannel(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_DeleteVirtualChannelName(char *name);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_DeleteVirtualChannelName(String name);

		// -----------------------------------------------------------------------------
		/**
        int UT_DeleteVirtualChannels(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_DeleteVirtualChannels();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetVirtualChannelsNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetVirtualChannelsNumber();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetVirtualChannelName(char* name, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetVirtualChannelName(StringBuilder data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTXVirtualChannel(Int32 ind);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTXVirtualChannel(Int32 ind);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetRXVirtualChannel(Int32 ind);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetRXVirtualChannel(Int32 ind);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetVirtualChannelMode(int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetVirtualChannelMode(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTXRXVirtualChannel(int tx, int rx, int pe_tr, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTXRXVirtualChannel(Int32 tx, Int32 rx, Int32 pe_tr, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetVirtualChannelMode(int data, int ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetVirtualChannelMode(Int32 data, Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSelectedVirtualChannel(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSelectedVirtualChannel(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSelectedVirtualChannel(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSelectedVirtualChannel();

		// -----------------------------------------------------------------------------
		/**
        int UT_CopyChannel(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CopyChannel(Int32 id_vch);

		#endregion Virtual Channels Functions

		#region TGC Curve Functions

		// _____________________________________________________________________________
		// ------ TGC Curve Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCEnable(int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCEnable(Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCEnable(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCEnable(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_DeleteTGCPoint (int point, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_DeleteTGCPoint(Int32 point, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_AddTGCPoint(int point, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_AddTGCPoint(int point, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_AddTGCPointTime(float time, float gain, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_AddTGCPointTime(float time, float gain, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_AddTGCPointDistance(float distance, float gain, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_AddTGCPointDistance(float distance, float gain, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCType (int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCType(Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCType (int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCType(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCSoftwareEnabled (int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern int UT_GetTGCSoftwareEnabled(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCHardwareEnabled (int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern int UT_GetTGCHardwareEnabled(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCConfigType (int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCConfigType(Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCConfigType (int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCConfigType(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int  UT_SetTGCPointTime(float time, float gain, int point, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCPointTime(float time, float gain, Int32 point, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCPointDistance(float distance, float gain, int point, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCPointDistance(float distance, float gain, Int32 point, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCSlopeDistance(float start_point_distance, float start_gain, float end_gain, float width_distance, float slope, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCSlopeDistance(float start_point_distance, float start_gain, float end_gain, float width_distance, float slope, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCCurveDistance (float *distance, float *gain, int n_points, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCCurveDistance(float[] distance, float[] gain, Int32 n_points, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCPointsTime(float* tgc_time, float* tgc_gain, int size_data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCPointsTime(ref float tgc_time, ref float tgc_gain, Int32 size_data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCPointsDistance(float* tgc_distance, float* tgc_gain, int size_data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCPointsDistance(ref float tgc_distance, ref float tgc_gain, Int32 size_data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetPointsTGCTime(float* time, float* gain, int size_data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		//[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		//public static extern Int32 UT_GetPointsTGCTime(ref float time, ref float gain, Int32 size_data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetPointsTGCDistance(float* time, float* gain, int size_data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		//[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		//public static extern Int32 UT_GetPointsTGCDistance(ref float distance, ref float gain, Int32 size_data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCPtos_PointsNumber (int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCPtos_PointsNumber(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCPtoCfgPointsNumber (int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCPtoCfgPointsNumber(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCPtoCfgPointsTime (float *time, float *gain, int size_data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCPtoCfgPointsTime(ref float time, ref float gain, Int32 size_data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCPtoCfgPointsDkistance (float *distance, float *gain, int size_data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCPtoCfgPointsDistance(ref float distance, ref float gain, Int32 size_data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCInterpolatedPointsNumber (int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCInterpolatedPointsNumber(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
		int UT_GetTGCInterpolatedPointsTime(float* time, float* gain, int mem_size, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCInterpolatedPointsTime(ref float time, ref float gain, Int32 mem_size, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
		int UT_GetTGCInterpolatedPointsDistance(float* distance, float* gain, int mem_size, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCInterpolatedPointsDistance(ref float distance, ref float gain, Int32 mem_size, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSlopeTGCSize (int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSlopeTGCSize(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCLinkedEchoStartEnable(int data, int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCLinkedEchoStartEnable(Int32 data, Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCLinkedEchoStartEnable(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCLinkedEchoStartEnable(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCLinkedEchoStartDistance(float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCLinkedEchoStartDistance(float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetTGCLinkedEchoStartDistance(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetTGCLinkedEchoStartDistance(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCExtended(int extended_start, int extended_end, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCExtended(Int32 extended_start, Int32 extended_end, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCSlopeExtendedStartGain(int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCSlopeExtendedStartGain(Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTGCSlopeExtendedEndGain(int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTGCSlopeExtendedEndGain(Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCPointsStartExtended(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCPointsStartExtended(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCPointsEndExtended(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCPointsEndExtended(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCSlopeExtendedStartGain(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCSlopeExtendedStartGain(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCSlopeExtendedEndGain(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCSlopeExtendedEndGain(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetTGCSlope(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetTGCSlope(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetTGCWidthDistance(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetTGCWidthDistance(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCPointsStartPointDistance(float* distance, float* gain, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCPointsStartPointDistance(ref float distance, ref float gain, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetTGCSlopeStartPointDistance(float* distance, float* gain, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetTGCSlopeStartPointDistance(ref float distance, ref float gain, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetTGCSlopeEndGain(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetTGCSlopeEndGain(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_TGCReset(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_TGCReset(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_TGCPrintFileConfig(char *file);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_TGCPrintFileConfig(String file);

		#endregion TGC Curve Functions

		#region UT Probe Functions

		// _____________________________________________________________________________
		// ------ UT Probe Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int UT_SetTransducerFrequency(float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetTransducerFrequency(float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetTransducerFrequency(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetTransducerFrequency(Int32 id_vch);

		#endregion UT Probe Functions

		#region Hardware Gates Functions

		// _____________________________________________________________________________
		// ------ Hardware Gates Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateEnable(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateEnable(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWGateEnable(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetHWGateEnable(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateType(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateType(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWGateType(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetHWGateType(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateFirstLinked(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateFirstLinked(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWGateFirstLinked(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetHWGateFirstLinked(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateStartDistance(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateStartDistance(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateStartTime(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateStartTime(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateStartSamples(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateStartSamples(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetHWGateStartDistance(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetHWGateStartDistance(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetHWGateStartTime(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetHWGateStartTime(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWGateStartSamples(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetHWGateStartSamples(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateWidthDistance(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateWidthDistance(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateWidthTime(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateWidthTime(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateWidthSamples(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateWidthSamples(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetHWGateWidthDistance(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetHWGateWidthDistance(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetHWGateWidthTime(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetHWGateWidthTime(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWGateWidthSamples(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetHWGateWidthSamples(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateThresholdValue(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetHWGateThresholdValue(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetHWGateThresholdAD(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		//[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		//public static extern Int32 UT_SetHWGateThresholdAD(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetHWGateThresholdValue(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetHWGateThresholdValue(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWGateThresholdAD(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetHWGateThresholdAD(Int32 id_gate, Int32 id_vch);

		#endregion Hardware Gates Functions

		#region Software Gates Functions

		// _____________________________________________________________________________
		// ------ Software Gates Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateEnable(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateEnable(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSWGateEnable(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSWGateEnable(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateType(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateType(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSWGateType(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSWGateType(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateStartDistance(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateStartDistance(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateStartTime(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateStartTime(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateStartSamples(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateStartSamples(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetSWGateStartDistance(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetSWGateStartDistance(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetSWGateStartTime(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetSWGateStartTime(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSWGateStartSamples(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSWGateStartSamples(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateWidthDistance(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateWidthDistance(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateWidthTime(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateWidthTime(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateWidthSamples(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateWidthSamples(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetSWGateWidthDistance(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetSWGateWidthDistance(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetSWGateWidthTime(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetSWGateWidthTime(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSWGateWidthSamples(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSWGateWidthSamples(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateThresholdValue(int id_gate, float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateThresholdValue(Int32 id_gate, float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateThresholdAD(int id_gate, int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateThresholdAD(Int32 id_gate, Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetSWGateThresholdValue(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetSWGateThresholdValue(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetHWGateThresholdAD(int id_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSWGateThresholdAD(Int32 id_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetSWGateFirstLinked(int id_gate, int id_linked_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetSWGateFirstLinked(Int32 id_gate, Int32 id_linked_gate, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetSWGateFirstLinked(int id_gate, int &id_linked_gate, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetSWGateFirstLinked(Int32 id_gate, out Int32 id_linked_gate, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SWGateRangeListDistanceAdd(float start, float end, float startTrg, float endTrg, float startAux, float endAux, int id_gate, int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SWGateRangeListDistanceAdd(float start, float end, float startTrg, float endTrg, float startAux, float endAux, Int32 id_gate, Int32 id_vch);
        // -----------------------------------------------------------------------------
        /**
        int UT_SWGateRangeListClear(Int32 id_gate, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SWGateRangeListClear(Int32 id_gate, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SWGateCreateRangeImage(Int32 id_gate, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SWGateCreateRangeImage(Int32 id_gate, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetSWGateRangeListEnabled(Int32 data, Int32 id_gate, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetSWGateRangeListEnabled(Int32 data, Int32 id_gate, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetWaveletEnable(Int32 data, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetWaveletEnable(Int32 data, Int32 id_vch);

        // -----------------------------------------------------------------------------
        /**
        int UT_GetWaveletEnable(Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetWaveletEnable(Int32 id_vch);

        #endregion Software Gates Functions

        #region Encoder Functions

        // _____________________________________________________________________________
        // ------ Encoder Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        int UT_RDEncoderValue(long* data, int id_encoder);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RDEncoderValue(ref Int32 data, Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_RDEncoderIndex(unsigned long* data, int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RDEncoderIndex(ref UInt32 data, Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetEncoderZero(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEncoderZero(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAllEncoderZero(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAllEncoderZero();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetEncoderSign(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEncoderSign(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEncoderSign(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEncoderSign(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetEncoderTrigger(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEncoderTrigger(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEncoderTrigger(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEncoderTrigger();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetEncoderValueAuxiliar(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEncoderValueAuxiliar(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEncoderValueAuxiliar(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEncoderValueAuxiliar();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetEncoderIndexAuxiliar(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEncoderIndexAuxiliar(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEncoderIndexAuxiliar(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEncoderIndexAuxiliar();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEncoderAuxiliarType(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEncoderAuxiliarType();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetAuxiliarEncoderEnabled(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetAuxiliarEncoderEnabled(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAuxiliarEncoderEnabled(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAuxiliarEncoderEnabled();

        // -----------------------------------------------------------------------------
        /**
        int UT_SetAuxiliaraxisEnabled(int data);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetAuxiliarAxisEnabled(Int32 data);

        // -----------------------------------------------------------------------------
        /**
        int UT_GetAuxiliarAxisEnabled(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetAuxiliarAxisEnabled();
        
		// -----------------------------------------------------------------------------
        /**
        int UT_SetEncoderCalibration(int data, int id_encoder);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEncoderCalibration(Int32 data, Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEncoderCalibration(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEncoderCalibration(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetEncoderScanResolution(float data, int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEncoderScanResolution(float data, Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetEncoderScanResolution(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetEncoderScanResolution(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetEncoderScanResolutionSteps(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetEncoderScanResolutionSteps(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetEncoderScanLength(float data, int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEncoderScanLength(float data, Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetEncoderScanLength(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetEncoderScanLength(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        long UT_GetLastEncoderSteps(int id_encoder, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetLastEncoderSteps(Int32 id_encoder, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetLastEncoderIndex(int id_encoder, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetLastEncoderIndex(Int32 id_encoder, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetLastEncoderPosition(int id_encoder, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetLastEncoderPosition(Int32 id_encoder, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        long UT_GetBufferScanEncoder(int id_encoder, unsigned long index_trg, unsigned long index_aux);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetBufferScanEncoder(Int32 id_encoder, UInt32 index_trg, UInt32 index_aux);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetBufferScanEncoderDistance(int id_encoder, unsigned long index_trg, unsigned long index_aux);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetBufferScanEncoderDistance(Int32 id_encoder, UInt32 index_trg, UInt32 index_aux);

		// -----------------------------------------------------------------------------
		/**
        unsigned long UT_GetBufferScanEncoderIndex(int id_encoder, unsigned long index_trg, unsigned long index_aux);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern UInt32 UT_GetBufferScanEncoderIndex(Int32 id_encoder, UInt32 index_trg, UInt32 index_aux);

        // -----------------------------------------------------------------------------
        /**
        int UT_SetEncoderStepTableEnabled(unsigned short index_sel, unsigned short encoder_sel, int index_offset, int index_start, int index_end, unsigned long index_interval, unsigned short reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled)
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetEncoderStepTableEnabled(UInt16 index_sel, UInt16 encoder_sel, Int32 index_offset, Int32 index_start, Int32 index_end, UInt32 index_interval, UInt16 reset_encoder_enabled, UInt32 filter_encoder_value, UInt16 log_enabled);
        // -----------------------------------------------------------------------------
        /**
        int UT_SetEncoderStepTableDisabled(void)
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetEncoderStepTableDisabled();

        // -----------------------------------------------------------------------------
        /**
        int UT_SetEncoderStepTable(short* table_encoder_steps, short* table_start_lines, unsigned short n_data);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_SetEncoderStepTable(short[] table_encoder_steps, short[] table_start_lines, UInt16 n_data);

        // -----------------------------------------------------------------------------
        /**
        int UT_GetEncoderStepTableConfig(unsigned short* index_sel, unsigned short* encoder_sel, int* index_offset, int* index_start, int* index_end, unsigned long* index_interval, unsigned short* reset_encoder_enabled, unsigned long *filter_encoder_value, unsigned short *log_enabled);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetEncoderStepTableConfig(ref UInt16 index_sel, ref UInt16 encoder_sel, ref Int32 index_offset, ref Int32 index_start, ref Int32 index_end, ref UInt32 index_interval, ref UInt16 reset_encoder_enabled, ref UInt32 filter_encoder_value, ref UInt16 log_enabled);
        
		#endregion Encoder Functions

        #region Scan Functions

        // _____________________________________________________________________________
        // ------ Scan Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        int UT_GetScanLinesTrigger(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetScanLinesTrigger();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetScanLinesAuxiliar(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetScanLinesAuxiliar();

		// -----------------------------------------------------------------------------
		/**
		float UT_SetScanResolutionTrigger(float data);
		*/
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetScanResolutionTrigger(float data);

		// -----------------------------------------------------------------------------
		/**
		float UT_GetScanResolutionTrigger(void);
		*/
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetScanResolutionTrigger();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetScanResolutionTriggerSteps(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetScanResolutionTriggerSteps();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetScanResolutionAuxiliar(float data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetScanResolutionAuxiliar(float data);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetScanResolutionAuxiliar(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetScanResolutionAuxiliar();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetScanResolutionAuxiliarSteps(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetScanResolutionAuxiliarSteps();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetScanLengthTrigger(float data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetScanLengthTrigger(float data);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetScanLengthTrigger(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetScanLengthTrigger();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetScanLengthAuxiliar(float data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetScanLengthAuxiliar(float data);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetScanLengthAuxiliar(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetScanLengthAuxiliar();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetAcquisitionsToEndLine(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetAcquisitionsToEndLine();

		// -----------------------------------------------------------------------------
		/**
        int UT_GetScanAuxiliarEnabled(void);
        */
		// -----------------------------------------------------------------------------
		//[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		//public static extern Int32 UT_GetScanAuxiliarEnabled();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetScanAuxiliarEnabled(int data);
        */
		// -----------------------------------------------------------------------------
		//[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		//public static extern Int32 UT_SetScanAuxiliarEnabled(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetScanCarriageReturn(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetScanCarriageReturn(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetScanCarriageReturn(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetScanCarriageReturn();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetScanStartLeft(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetScanStartLeft(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetScanStartLeft(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetScanStartLeft();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetScanStartUp(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetScanStartUp(Int32 data);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetScanStartUp(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetScanStartUp();

		// -----------------------------------------------------------------------------
		/**
        int UT_SetOffsetLine(int data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetOffsetLine(Int32 data);

        // -----------------------------------------------------------------------------
        /**
        int UT_GetOffsetLine(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern Int32 UT_GetOffsetLine();

        #endregion Scan Functions

        #region Range Functions

        // _____________________________________________________________________________
        // ------ Range Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        float UT_RangeMaxPulseAmplitude(void);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
        public static extern float UT_RangeMaxPulseAmplitude();
        
		// -----------------------------------------------------------------------------
        /**
        float UT_RangeMaxAcqDistance(int id_vch);
        */
        // -----------------------------------------------------------------------------
        [DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMaxAcqDistance(int id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMinAcqDistance(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMinAcqDistance(int id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMaxAcqTime(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMaxAcqTime(int id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMinAcqTime(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMinAcqTime(int id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMaxAcqDelayDistance(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMaxAcqDelayDistance(int id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMaxAcqDelayTime(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMaxAcqDelayTime(int id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMinAcqDelayDistance(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMinAcqDelayDistance(int id_vch);

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMinAcqDelayTime(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMinAcqDelayTime(int id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMinSignalAmplitude_AScan(int id_ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMinSignalAmplitude_AScan(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMaxSignalAmplitude_AScan(int id_ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMaxSignalAmplitude_AScan(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMinSignalAmplitude_HWGate(int id_ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMinSignalAmplitude_HWGate(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMaxSignalAmplitude_HWGate(int id_ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMaxSignalAmplitude_HWGate(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMinSignalAmplitude_FSH(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMinSignalAmplitude_FSH(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMaxSignalAmplitude_FSH(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMaxSignalAmplitude_FSH(Int32 ch);

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeEncodersNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeEncodersNumber();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeHWGatesNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeHWGatesNumber();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeSWGatesNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeSWGatesNumber();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMaxDecimationFactor(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMaxDecimationFactor();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMinDecimationFactor(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMinDecimationFactor();

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMaxRFFilter(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMaxRFFilter();

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMinRFFilter(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMinRFFilter();

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMinPulseWidth(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMinPulseWidth();

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMaxPulseWidth(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMaxPulseWidth();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMaxReductionFactor(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMaxReductionFactor();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMinReductionFactor(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMinReductionFactor();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMaxAverageNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMaxAverageNumber();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMinAverageNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMinAverageNumber();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMaxEMINumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMaxEMINumber();

		// -----------------------------------------------------------------------------
		/**
        int UT_RangeMinEMINumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_RangeMinEMINumber();

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMaxTransducerFrequency(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMaxTransducerFrequency();

		// -----------------------------------------------------------------------------
		/**
        float UT_RangeMinTransducerFrequency(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_RangeMinTransducerFrequency();

		// -----------------------------------------------------------------------------
		/**
		float UT_GetMaxAcqTime(int acq_mode, float sampling_frequency, int processing_type, int *code_limit);
		*/
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetMaxAcqTime(Int32 acq_mode, float sampling_frequency, Int32 processing_type, out Int32 code_limit);

		// -----------------------------------------------------------------------------
		/**
        float UT_GetMaxAcqDistance(int id_vch, int acq_mode, float sampling_frequency, int processing_type);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern float UT_GetMaxAcqDistance(Int32 id_vch, Int32 acq_mode, float sampling_frequency, Int32 processing_type);

		// -----------------------------------------------------------------------------
		/**
        int UT_CheckAcqTime_Video(int id_vch, int* code_limit, float* max_acq_time);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CheckAcqTime_Video(Int32 id_vch, out Int32 code_limit, out float max_acq_time);

		// -----------------------------------------------------------------------------
		/**
        int UT_CheckAcqDistance_Video(int id_vch, int* code_limit, float* max_acq_distance);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CheckAcqDistance_Video(Int32 id_vch, out Int32 code_limit, out float max_acq_distance);

		// -----------------------------------------------------------------------------
		/**
        int UT_CheckTransducerFrequency(int id_vch, float transducer_frequency, float* auto_sampling_frequency);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CheckTransducerFrequency(Int32 id_vch, float transducer_frequency, out float auto_sampling_frequency);

		// -----------------------------------------------------------------------------
		/**
        int UT_CheckSamplingFrequency(int id_vch, float sampling_frequency, float* max_acq_time, float* max_acq_distance);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CheckSamplingFrequency(Int32 id_vch, float sampling_frequency, out float max_acq_time, out float max_acq_distance);

		// -----------------------------------------------------------------------------
		/**
        int UT_CheckDownSamplingFactor(int id_vch, int down_sampling_factor, float* max_acq_time, float* max_acq_distance);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CheckDownSamplingFactor(Int32 id_vch, Int32 down_sampling_factor, out float max_acq_time, out float max_acq_distance);

		// -----------------------------------------------------------------------------
		/**
        int UT_CheckAcqModeVIDEO(int id_vch, float* max_acq_time, float* max_acq_distance);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CheckAcqModeVIDEO(Int32 id_vch, out float max_acq_time, out float max_acq_distance);

		#endregion Range Functions

		#region System Configuration

		// _____________________________________________________________________________
		// ------ System Configuration
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgExternalTrigger(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgExternalTrigger();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgEncoderTrigger(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgEncoderTrigger();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgPRFTrigger(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgPRFTrigger();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgTOFDSoftware(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgTOFDSoftware();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgTGCCurve(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgTGCCurve();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgBScan(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgBScan();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgCScan(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgCScan();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgReport(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgReport();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgEncoder(int id_encoder);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgEncoder(Int32 id_encoder);

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgPulseBurst(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgPulseBurst();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgEMIFilter(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgEMIFilter();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgFIRFilter(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgFIRFilter();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgAverage(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgAverage();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgCompressionFactor(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgCompressionFactor();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgTriggerLevel(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgTriggerLevel();

		// -----------------------------------------------------------------------------
		/**
        int UT_CfgSamplingFrequency(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_CfgSamplingFrequency();

		#endregion System Configuration

		#region Logarithmic Functions

		// _____________________________________________________________________________
		// ------ Logarithmic Dynamic Range Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_SetAllChannelsEnabled(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_SetAllChannelsEnabled();

		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_SetEnabled(int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_SetEnabled(Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_GetEnabled(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_GetEnabled(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_GetAmplifierType(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_GetAmplifierType(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_SetSmoothing(int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_SetSmoothing(Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_GetSmoothingNumber(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_GetSmoothingNumber(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_GetSmoothingName(char* data, int size_mem, int id_alog, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_GetSmoothingName(StringBuilder data, Int32 size_mem, Int32 id_alog, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_GetSmoothing(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_GetSmoothing(Int32 id_vch);


		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_SetDynamicRange(float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_SetDynamicRange(float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_ALOG_GetDynamicRange(float *data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_ALOG_GetDynamicRange(ref float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetLogarithmicRepresentation(int data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetLogarithmicRepresentation(Int32 data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetLogarithmicRepresentation(int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetLogarithmicRepresentation(Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_SetLogDynamicRange(float data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_SetLogDynamicRange(float data, Int32 id_vch);

		// -----------------------------------------------------------------------------
		/**
        int UT_GetLogDynamicRange(float *data, int id_vch);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_GetLogDynamicRange(ref float data, Int32 id_vch);

		#endregion Logarithmic Functions

		#region NDT Kit Functions

		// _____________________________________________________________________________
		// ------ NDT Kit Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int UT_NDTKit_Save(char* file, int id_vch, int id_gate);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 UT_NDTKit_Save(String file, Int32 id_vch, Int32 id_gate);

		#endregion NDT Kit Functions

		#region UTSCOPE Statistics Functions

		// _____________________________________________________________________________
		// ------ UTSCOPE Statistics Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
		void UT_DataRate_ServerSendData(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_DataRate_ServerSendData(StringBuilder data);

		// -----------------------------------------------------------------------------
		/**
		void UT_DataRate_ServerReceiveData(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_DataRate_ServerReceiveData(StringBuilder data);

		// -----------------------------------------------------------------------------
		/**
		void UT_DataRate_ClientSendData(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_DataRate_ClientSendData(StringBuilder data);

		// -----------------------------------------------------------------------------
		/**
		void UT_DataRate_ClientReceiveData(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_DataRate_ClientReceiveData(StringBuilder data);

		// -----------------------------------------------------------------------------
		/**
		void UT_DataRate_EthernetData(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_DataRate_EthernetData(StringBuilder data);

		// -----------------------------------------------------------------------------
		/**
		void UT_TimesRate_EthernetData(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_TimesRate_EthernetData(StringBuilder data);

		// -----------------------------------------------------------------------------
		/**
		void UT_DataRate_ImageAcq(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_DataRate_ImageAcq(StringBuilder data);

		// -----------------------------------------------------------------------------
		/**
		void UT_TimeOn_ImageAcq(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_TimeOn_ImageAcq(StringBuilder data);

		// -----------------------------------------------------------------------------
		/**
		void UT_DataRate_ImageRead(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_DataRate_ImageRead(StringBuilder data);

		// -----------------------------------------------------------------------------
		/**
		void UT_StatisticsReset(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern void UT_StatisticsReset();

		#endregion UTSCOPE Statistics Functions

		#region APIUT Server Functions

		// _____________________________________________________________________________
		// ------ APIUT Server Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
		int UT_ServerOpen(int port, char *external_app);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ServerOpen(Int32 port, String external_app);

		// -----------------------------------------------------------------------------
		/**
		int UT_ServerClose(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ServerClose();

		// -----------------------------------------------------------------------------
		/**
		int UT_ServerReset(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ServerReset();

		// -----------------------------------------------------------------------------
		/**
		int UT_ServerSendLog(char *message, int *type);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ServerSendLog(StringBuilder data, ref Int32 type);

		// -----------------------------------------------------------------------------
		/**
		int UT_ServerReceiveLog(char *message, int *type);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ServerReceiveLog(StringBuilder data, ref Int32 type);

		// -----------------------------------------------------------------------------
		/**
		int UT_GetServerPort(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_GetServerPort();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ServerSendMessageBufferNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ServerSendBufferDataNumber();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ServerReceiveMessageBufferNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ServerReceiveBufferDataNumber();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ServerSentDataSize(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ServerSentDataSize();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ServerSentData(unsigned long* n_data_frames, unsigned long* n_data_struct, unsigned long* n_data_files);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ServerSentData(ref UInt32 n_data_frames, ref UInt32 n_data_struct, ref UInt32 n_data_files);

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ServerReceivedDataSize(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ServerReceivedDataSize();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ServerReceivedData(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ServerReceivedData();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ServerSendBufferLogNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ServerSendBufferLogNumber();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ServerReceiveBufferLogNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ServerReceiveBufferLogNumber();

		#endregion APIUT Server Functions

		#region APIUT Client Functions

		// _____________________________________________________________________________
		// ------ APIUT Client Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
		int UT_ClientOpen(char* ip_address, int tcp_port);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ClientOpen(String ip_address, Int32 tcp_port);

		// -----------------------------------------------------------------------------
		/**
		int UT_ClientClose(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ClientClose();

		// -----------------------------------------------------------------------------
		/**
		int UT_ClientReset(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ClientReset();

		// -----------------------------------------------------------------------------
		/**
		int UT_ClientSendLog(char *message, int *type);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ClientSendLog(StringBuilder data, ref Int32 type);

		// -----------------------------------------------------------------------------
		/**
		int UT_ClientReceiveLog(char *message, int *type);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_ClientReceiveLog(StringBuilder data, ref Int32 type);

		// -----------------------------------------------------------------------------
		/**
		int UT_GetClientInfo(char* ip_address, int tcp_port);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 UT_GetClientInfo(StringBuilder ip_address, ref Int32 tcp_port);

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ClientSendMessageBufferNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ClientSendBufferDataNumber();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ClientReceiveMessageBufferNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ClientReceiveBufferDataNumber();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ClientSentDataSize(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ClientSentDataSize();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ClientSentData(unsigned long* n_data_frames, unsigned long* n_data_struct, unsigned long* n_data_files);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ClientSentData(ref UInt32 n_data_frames, ref UInt32 n_data_struct, ref UInt32 n_data_files);

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ClientReceivedDataSize(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ClientReceivedDataSize();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ClientReceivedData(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ClientReceivedData();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ClientSendBufferLogNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ClientSendBufferLogNumber();

		// -----------------------------------------------------------------------------
		/**
		unsigned long UT_ClientReceiveBufferLogNumber(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern UInt32 UT_ClientReceiveBufferLogNumber();

		#endregion APIUT Client Functions

		#endregion Members (APIUT.DLL Functions)
	}
}
