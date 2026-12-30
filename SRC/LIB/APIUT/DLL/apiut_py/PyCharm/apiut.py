"""@package apiut.py

"""
import os
import numpy as np
import ctypes
import platform

class C_APIUT(object):

    # -----------------------------------------------------------------------------
    """
    Specify the argument and return types of our C functions
    """
    # -----------------------------------------------------------------------------
    def FunctionPrototyping(self):

        self.dll.UT_InfoLibraryVersion.argtypes = [ctypes.c_char_p, ctypes.c_int32]
        self.dll.UT_InfoLibraryVersion.restype = ctypes.c_int32

        self.dll.UT_InfoAPIMathVersion.argtypes = [ctypes.c_char_p, ctypes.c_int32]
        self.dll.UT_InfoAPIMathVersion.restype = ctypes.c_int32

        self.dll.UT_InfoMathLibraryVersion.argtypes = [ctypes.c_char_p, ctypes.c_int32]
        self.dll.UT_InfoMathLibraryVersion.restype = ctypes.c_int32

        self.dll.UT_GetDSC_HWVersion.argtypes = [ctypes.POINTER(ctypes.c_int32),
                                                 ctypes.POINTER(ctypes.c_int32),
                                                 ctypes.POINTER(ctypes.c_int32)]
        self.dll.UT_GetDSC_HWVersion.restype = ctypes.c_int32

        self.dll.UT_GetDSC_SWVersion.argtypes = [ctypes.POINTER(ctypes.c_int32),
                                                 ctypes.POINTER(ctypes.c_int32),
                                                 ctypes.POINTER(ctypes.c_int32)]
        self.dll.UT_GetDSC_SWVersion.restype = ctypes.c_int32

        self.dll.UT_OpenSys.argtypes = [ctypes.c_char_p, ctypes.c_int, ctypes.c_int]
        self.dll.UT_OpenSys.restype = ctypes.c_int

        self.dll.UT_CloseSys.restype = ctypes.c_int32

        self.dll.UT_SetNoHardware.argtypes = [ctypes.c_int32]
        self.dll.UT_SetNoHardware.restype = ctypes.c_int32

        self.dll.UT_GetNoHardware.restype = ctypes.c_int32
        
        self.dll.UT_LoadFileConfig.argtypes = [ctypes.c_char_p]
        self.dll.UT_LoadFileConfig.restype = ctypes.c_int32

        self.dll.UT_SaveFileConfig.argtypes = [ctypes.c_char_p]
        self.dll.UT_SaveFileConfig.restype = ctypes.c_int32

        self.dll.UT_PrintFileConfig.argtypes = [ctypes.c_char_p]
        self.dll.UT_PrintFileConfig.restype = ctypes.c_int32

        self.dll.UT_LoadFileAcquisition.argtypes = [ctypes.c_char_p]
        self.dll.UT_LoadFileAcquisition.restype = ctypes.c_int32

        self.dll.UT_SaveFileAcquisition.argtypes = [ctypes.c_char_p]
        self.dll.UT_SaveFileAcquisition.restype = ctypes.c_int32

        self.dll.UT_GetError.argtypes = [ctypes.c_int32, ctypes.c_char_p]
        self.dll.UT_GetError.restype = ctypes.c_int32

        self.dll.UT_GetAScanDataNumber.restype = ctypes.c_int32

        self.dll.UT_GetBufferAScanLastData.argtypes = [ctypes.POINTER(ctypes.c_short),
                                                       ctypes.c_uint32,
                                                       ctypes.POINTER(ctypes.c_ulong),
                                                       ctypes.POINTER(ctypes.c_ulong),
                                                       ctypes.POINTER(ctypes.c_ulong),
                                                       ctypes.c_int32]
        self.dll.UT_GetBufferAScanLastData.restype = ctypes.c_int32

        self.dll.UT_Trigger.restype = ctypes.c_int32

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def __init__(self):
        dll_file_x64 = "apiut_x64.dll"
        dll_file_x86 = "apiut_x86.dll"
        
        libdir = os.path.dirname(os.path.abspath(__file__))       
        if platform.machine().endswith('64') == True:
            lib_name = dll_file_x64
        else:
            lib_name = dll_file_x86

        libpath = os.path.join(libdir, lib_name)
        self.dll = ctypes.cdll.LoadLibrary(libpath)
        self.FunctionPrototyping()
        print("\rAPIUT.DLL Version: {0:s}".format(self.UT_InfoLibraryVersion()))

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def __del__(self):       
        lib_handle = self.dll._handle
        del self.dll
        ctypes.windll.kernel32.FreeLibrary.argtypes = [ctypes.wintypes.HMODULE]
        ctypes.windll.kernel32.FreeLibrary(lib_handle)

# _________________________________________________________________________________
# ------ System Functions
# =================================================================================

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_OpenSys(self, ip_address, tcp_port, udp_port):
        result = ctypes.c_int32()
        branch = ctypes.c_int32()
        major = ctypes.c_int32()
        minor = ctypes.c_int32()

        result = self.dll.UT_OpenSys(ip_address.encode('utf-8'), tcp_port, udp_port)
        if result < 0:
            self.UT_GetError(result)
            self.UT_CloseSys()
         
        else:
            version = ctypes.create_string_buffer(255)

            result = self.dll.UT_InfoAPIMathVersion (version, 255)
            if result < 0: self.UT_GetError(result)
            else: print("\rAPI Math Version:", str(version.value,'utf-8'))

            result = self.dll.UT_InfoMathLibraryVersion (version, 255)
            if result < 0: self.UT_GetError(result)
            else: print("\rAPI Math Library Version:", str(version.value,'utf-8'))

            result = self.dll.UT_GetDSC_HWVersion (ctypes.byref(branch), ctypes.byref(major), ctypes.byref(minor))
            if result < 0: self.UT_GetError(result)
            else: print("\rFirmware HW Version: v.%d.%d.%d" % (branch.value, major.value, minor.value))

            result = self.dll.UT_GetDSC_SWVersion (ctypes.byref(branch), ctypes.byref(major), ctypes.byref(minor))
            if result < 0: self.UT_GetError(result)
            else: print("\rFirmware SW Version: v.%d.%d.%d" % (branch.value, major.value, minor.value))

        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_CloseSys(self): return self.dll.UT_CloseSys()

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetNoHardware(self, data):
        result = self.dll.UT_SetNoHardware(data)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetNoHardware(self):
        result = self.dll.UT_GetNoHardware()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_LoadFileConfig(self, file):
        result = self.dll.UT_LoadFileConfig(file.encode('utf-8'))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SaveFileConfig(self, file):
        result = self.dll.UT_SaveFileConfig(file.encode('utf-8'))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_PrintFileConfig(self, file):
        result = self.dll.UT_PrintFileConfig(file.encode('utf-8'))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_LoadFileAcquisition(self, file):
        result = self.dll.UT_LoadFileAcquisition(file.encode('utf-8'))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SaveFileAcquisition(self, file):
        result = self.dll.UT_SaveFileAcquisition(file.encode('utf-8'))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetError(self, error_code):
        error_msg = ctypes.create_string_buffer(255)
        self.dll.UT_GetError(ctypes.c_int32(error_code), error_msg)
        print("\r", str(error_msg.value,'utf-8'), flush=True)

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_InfoLibraryVersion(self):
        data = ctypes.create_string_buffer(255)
        self.dll.UT_InfoLibraryVersion(data, 255)
        return str(data.value,'utf-8')

# _________________________________________________________________________________
# ------ Acquisition Data Functions
# =================================================================================

# ------ Control Acquisition Functions --------------------------------------------

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_MemoryClear(self):
        result = self.dll.UT_MemoryClear()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_Acquiring(self):
        result = self.dll.UT_Acquiring()
        if result < 0: self.UT_GetError(int(result))
        return result

    # ------ Start / Stop Automatic Acquisition Functions -------------------------

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_StartEncoderScan(self, id_encoder):
        result = self.dll.UT_StartEncoderScan(id_encoder)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_StartExternalTriggerScan(self):
        result = self.dll.UT_StartExternalTriggerScan()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_StartPRFScan(self):
        result = self.dll.UT_StartPRFScan()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_StartSwPRFScan(self, freq_hz):
        result = self.dll.UT_StartSwPRFScan(freq_hz)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetExternalTriggerMask(self, data):
        result = self.dll.UT_SetExternalTriggerMask(data)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetExternalTriggerMask(self):
        result = self.dll.UT_GetExternalTriggerMask()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_Stop(self):
        result = self.dll.UT_Stop()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_Start(self):
        result = self.dll.UT_Start()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetBufferAScanLastData(self, id_vch):
        # result = ctypes.c_int32()
        n_samples = ctypes.c_int32()
        n_ascan = ctypes.c_int32()
        n_data = ctypes.c_uint32()
        index_trigger = ctypes.c_uint32()
        index_auxiliar = ctypes.c_uint32()

        n_samples = self.UT_GetAScanDataNumber(id_vch)
        n_ascan = self.UT_GetScanLinesTrigger()
        if n_samples < 0: self.UT_GetError(n_samples)
        elif n_ascan < 0: self.UT_GetError(n_ascan)
        else:
            dll_data = (ctypes.c_short * n_samples)()
            #n_data = ctypes.c_uint32()
            result = self.dll.UT_GetBufferAScanLastData (dll_data,
                                                         n_samples,
                                                         n_data,
                                                         index_trigger,
                                                         index_auxiliar,
                                                         id_vch)
            if result < 0: self.UT_GetError(result)

        return result, np.array(dll_data), n_data.value, index_trigger.value, index_auxiliar.value

    # ------ User Trigger Acquisition Functions -----------------------------------

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetAScanDataNumber(self, id_vch):
        result = self.dll.UT_GetAScanDataNumber(id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetAScanDataNumber(self, id_vch):
        result = self.dll.UT_GetAScanDataNumber(id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

# ------ User Trigger Acquisition Functions -----------------------------------

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_Trigger(self):
        result = self.dll.UT_Trigger()
        if result < 0: self.UT_GetError(int(result))
        return result

# _________________________________________________________________________________
# ------ Acquisition Parameters Functions
# =================================================================================

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetGain(self, data, id_vch):
        result = self.dll.UT_SetGain(data, id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetGain(self, id_vch):
        result = self.dll.UT_GetGain(id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetAcqMode(self, data, id_vch):
        result = self.dll.UT_SetAcqMode(data, id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetAcqMode(self, id_vch):
        result = self.dll.UT_GetAcqMode(id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetAttenuator(self, data, id_vch):
        result = self.dll.UT_SetAttenuator(data, id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetAttenuator(self, id_vch):
        result = self.dll.UT_GetAttenuator(id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetSamplingFrequency(self, data, id_vch):
        result = self.dll.UT_SetSamplingFrequency(data, id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetSamplingFrequency(self, id_vch):
        result = self.dll.UT_GetSamplingFrequency(id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetMaterialVelocity(self, data, id_vch):
        result = self.dll.UT_SetMaterialVelocity(data, id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetMaterialVelocity(self, id_vch):
        result = self.dll.UT_GetMaterialVelocity(id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetAcqDistance(self, data, id_vch):
        result = self.dll.UT_SetAcqDistance(data, id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetAcqDistance(self, id_vch):
        result = self.dll.UT_GetAcqDistance(id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetAcqTime(self, data, id_vch):
        result = self.dll.UT_SetAcqTime(data, id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetAcqTime(self, id_vch):
        result = self.dll.UT_GetAcqTime(id_vch)
        if result < 0: self.UT_GetError(int(result))
        return result

# _________________________________________________________________________________
# ------ Virtual Channels Configuration
# =================================================================================

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetVirtualChannelsNumber(self):
        result = self.dll.UT_GetVirtualChannelsNumber()
        if result < 0: self.UT_GetError(int(result))
        return result

# _________________________________________________________________________________
# ------ Pulser Functions
# =================================================================================

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetPulserEnable(self, data):
        self.dll.UT_SetPulserEnable.argtypes = [ctypes.c_int32]
        self.dll.UT_SetPulserEnable.restype = ctypes.c_int32
        result = self.dll.UT_SetPulserEnable(ctypes.c_int32(data))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetPulserEnable(self):
        self.dll.UT_GetPulserEnable.restype = ctypes.c_int32
        result = self.dll.UT_GetPulserEnable()
        if result < 0: self.UT_GetError(int(result))
        return result
    
    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetPulser(self, n_pulses, pulse_width):
        self.dll.UT_SetPulser.argtypes = [ctypes.c_int32, ctypes.c_float]
        self.dll.UT_SetPulser.restype = ctypes.c_int32
        result = self.dll.UT_SetPulser(ctypes.c_int32(n_pulses), ctypes.c_float(pulse_width))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetPulseWidth(self):
        self.dll.UT_GetPulseWidth.restype = ctypes.c_float
        result = self.dll.UT_GetPulseWidth()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetPulsesNumber(self):
        self.dll.UT_GetPulsesNumber.restype = ctypes.c_int32
        result = self.dll.UT_GetPulsesNumber()
        if result < 0: self.UT_GetError(int(result))
        return result
    
# _________________________________________________________________________________
# ------ Encoder Functions
# =================================================================================

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetEncoderZero(self, id_encoder):
        self.dll.UT_SetEncoderZero.restype = ctypes.c_int32
        result = self.dll.UT_SetEncoderZero(ctypes.c_int32(id_encoder))
        if result < 0: self.UT_GetError(int(result))
        return result
    
    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetAllEncoderZero(self):
        self.dll.UT_SetAllEncoderZero.restype = ctypes.c_int32
        result = self.dll.UT_SetAllEncoderZero()
        if result < 0: self.UT_GetError(int(result))
        return result
    
    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetEncoderSign(self, id_encoder):
        self.dll.UT_SetEncoderSign.argtypes = [ctypes.c_int32]
        self.dll.UT_SetEncoderSign.restype = ctypes.c_int32
        result = self.dll.UT_SetEncoderSign(ctypes.c_int32(id_encoder))
        if result < 0: self.UT_GetError(int(result))
        return result
    
    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetEncoderSign(self, id_encoder):
        self.dll.UT_GetEncoderSign.argtypes = [ctypes.c_int32]
        self.dll.UT_GetEncoderSign.restype = ctypes.c_int32
        result = self.dll.UT_GetEncoderSign(ctypes.c_int32(id_encoder))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetEncoderTrigger(self, id_encoder):
        self.dll.UT_SetEncoderTrigger.argtypes = [ctypes.c_int32]
        self.dll.UT_SetEncoderTrigger.restype = ctypes.c_int32
        result = self.dll.UT_SetEncoderTrigger(ctypes.c_int32(id_encoder))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetEncoderTrigger(self):
        self.dll.UT_GetEncoderTrigger.restype = ctypes.c_int32
        result = self.dll.UT_GetEncoderTrigger()
        if result < 0: self.UT_GetError(int(result))
        return result
    
    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetEncoderCalibration(self, data, id_encoder):
        self.dll.UT_SetEncoderCalibration.argtypes = [ctypes.c_int32, ctypes.c_int32]
        self.dll.UT_SetEncoderCalibration.restype = ctypes.c_int32
        result = self.dll.UT_SetEncoderCalibration(ctypes.c_int32(data), ctypes.c_int32(id_encoder))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetEncoderCalibration(self, id_encoder):
        self.dll.UT_GetEncoderCalibration.argtypes = [ctypes.c_int32]
        self.dll.UT_GetEncoderCalibration.restype = ctypes.c_int32
        result = self.dll.UT_GetEncoderCalibration(ctypes.c_int32(id_encoder))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetLastEncoderTriggerSteps(self):
        self.dll.UT_GetLastEncoderTriggerSteps.restype = ctypes.c_long
        return self.dll.UT_GetLastEncoderTriggerSteps()

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetLastEncoderTriggerMilimiters(self):
        self.dll.UT_GetLastEncoderTriggerMilimiters.restype = ctypes.c_float
        return self.dll.UT_GetLastEncoderTriggerMilimiters()
    
# _________________________________________________________________________________
# ------ Scan Functions
# =================================================================================

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetScanLinesTrigger(self):
        self.dll.UT_GetScanLinesTrigger.restype = ctypes.c_int32
        result = self.dll.UT_GetScanLinesTrigger()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetScanResolutionTrigger(self):
        self.dll.UT_GetScanResolutionTrigger.restype = ctypes.c_float
        result = self.dll.UT_GetScanResolutionTrigger()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetScanLengthTrigger(self):
        self.dll.UT_GetScanLengthTrigger.restype = ctypes.c_float
        result = self.dll.UT_GetScanLengthTrigger()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetScanLengthTrigger(self, data):
        self.dll.UT_SetScanLengthTrigger.argtypes = [ctypes.c_float]        
        self.dll.UT_SetScanLengthTrigger.restype = ctypes.c_int32
        result = self.dll.UT_SetScanLengthTrigger(ctypes.c_float(data))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetScanResolutionTrigger(self, data):
        self.dll.UT_SetScanResolutionTrigger.argtypes = [ctypes.c_float]        
        self.dll.UT_SetScanResolutionTrigger.restype = ctypes.c_int32
        result = self.dll.UT_SetScanResolutionTrigger(ctypes.c_float(data))
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_GetScanResolutionStepsTrigger(self):
        self.dll.UT_GetScanResolutionStepsTrigger.restype = ctypes.c_int32
        result = self.dll.UT_GetScanResolutionStepsTrigger()
        if result < 0: self.UT_GetError(int(result))
        return result
    
# _________________________________________________________________________________
# ------ Focal Law Parameters 
# =================================================================================

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_SetFullMatrixCapture(self):
        self.dll.UT_SetFullMatrixCapture.restype = ctypes.c_int32
        result = self.dll.UT_SetFullMatrixCapture()
        if result < 0: self.UT_GetError(int(result))
        return result

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_DeleteFocalLaws(self):
        self.dll.UT_DeleteFocalLaws.restype = ctypes.c_int32
        result = self.dll.UT_DeleteFocalLaws()
        if result < 0: self.UT_GetError(int(result))
        return result

    # _____________________________________________________________________________
    # ------ Range Functions
    # =============================================================================

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_RangeVirtualChannelsNumber(self): return self.dll.UT_RangeVirtualChannelsNumber()

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_RangeUTChannelsNumber(self): return self.dll.UT_RangeUTChannelsNumber()

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_RangeEncodersNumber(self): return self.dll.UT_RangeEncodersNumber()

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_RangeHWGatesNumber(self): return self.dll.UT_RangeHWGatesNumber()

    # -----------------------------------------------------------------------------
    """
    """
    # -----------------------------------------------------------------------------
    def UT_RangeSWGatesNumber(self): return self.dll.UT_RangeSWGatesNumber()
