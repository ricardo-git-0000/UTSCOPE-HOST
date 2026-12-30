using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Xml;

namespace UTView.TOOLS
{
	static class Constants
	{
		public const String LOG_FILE_NAME = "LOG_APP.txt";

		// DATA TYPES
		public const String tSTRING = "String";
		public const String tINT32 = "Int32";
		public const String tBOOLEAN = "Boolean";
		public const String tARRAY_FLOAT = "ArrayFloat";
		//public const String tColor = "Color";

		// ELEMENTS TYPES
		public const String ePARAMETER = "Parameter";
		public const String eCONTROL = "Control";
		//public const String ePEN = "Pen";
		//public const String eSIGNAL = "Signal";
		//public const String eIMAGE = "Image";

		// ATTRIBUTES
		public const String aNAME = "Name";
		public const String aTYPE = "Type";
		public const String aVALUE = "Value";
		public const String aINDEX = "Index";
		public const String aSTEPS = "Steps";
		public const String aPRECISION = "Precision";

        // SECTIONS
        public const String sVIEW_CONFIG = "ViewConfig"; 
		public const String sCONTROL_CONFIG = "Control_Config";
		public const String sAPP_CONFIG = "App_Config";
		public const String sAPP_OPTIONS = "App_Options";
		public const String sCSCAN_AMPLITUDE_CONFIG = "C-Scan_Amplitude";
		public const String sCSCAN_POSITION_CONFIG = "C-Scan_Position";

        // ---- APP View Config
        public const String view_ASCAN_ENABLED = "A-Scan Enabled";
        public const String view_BSCAN_ENABLED = "B-Scan Enabled";
        public const String view_CSCAN_ENABLED = "C-Scan Enabled";
        public const String view_ASCAN_MULTIPLE_ROWS = "(A-Scan Signals) Multiple Rows";
        public const String view_ASCAN_IN_BSCAN = "(B-Scan Image) A-Scan Enabled";
        public const String view_CSCAN_PARALLEL = "(C-Scan Images) Vertical Parallel";
        public const String view_TRIGGER_ERRORS = "Trigger Errors Enabled";
        // ---- APP View Config

        // ---- APP Config 
        public const String app_ADVANCED_MENU = "Advanced Menu";
		public const String app_HARDWARE_ENABLED = "Hardware Enabled";
		public const String app_LOG_FILES_ENABLED = "Log Files Enabled";
        public const String app_ACQ_FILE_SCANNING_ENABLED = "Acquisition File Scanning";
        public const String app_LOG_FILES_PATH = "Log Files Path";
        public const String app_CONTROL_SERVER_ENABLED = "Control Server Enabled";
        public const String app_IP_ADDRESS = "IP Address";
		public const String app_TCP_PORT = "TCP Port";
		public const String app_UDP_PORT = "UDP Port";
		// ---- APP Config

		// ---- GUI Controls 
		public const String gui_PULSER_AMPLITUDE = "Pulse Amplitude [V]";
		public const String gui_PULSER_WIDTH = "Pulse Width [ns]";
		public const String gui_PULSES_NUMBER = "Pulses Number";

		public const String gui_ACQ_DELAY = "Acq. Delay [us]";
		public const String gui_ACQ_RANGE = "Acq. Range [mm]";
		public const String gui_GAIN = "Gain [dB]";

		public const String gui_MATERIAL_VELOCITY = "Material Velocity [m/s]";
		public const String gui_PRF = "PRF [Hz]";
		public const String gui_TRIGGER_LEVEL = "Trigger Level [%]";
		public const String gui_DYNAMIC_RANGE = "Log. Dynamic Range [dB]";

		public const String gui_PROBE_FREQUENCY = "Probe Frequency [MHz]";
		public const String gui_PROBE_AUTO_PULSE = "Probe Auto-Pulse";
		public const String gui_PROBE_AUTO_SAMPLING_FREQUENCY = "Probe Auto-Sampling Frequency";

		public const String gui_RF_FILTER_LOW_KHZ = "Filter Low Frequency [KHz]";
		public const String gui_RF_FILTER_LOW_MHZ = "Filter Low Frequency [MHz]";
		public const String gui_RF_FILTER_LOW_BROADBAND_MHZ = "Filter Low Frequency Broadband [MHz]";
		public const String gui_RF_FILTER_HIGH_KHZ = "Filter High Frequency [KHz]";
		public const String gui_RF_FILTER_HIGH_MHZ = "Filter High Frequency [MHz]";
		public const String gui_RF_FILTER_HIGH_BROADBAND_MHZ = "Filter High Frequency Broadband [MHz]";
		public const String gui_SAMPLING_FREQUENCY = "Sampling Frequency [MHz]";
		public const String gui_REDUCTION_FACTOR = "Reduction Factor";
		public const String gui_AVERAGE_NUMBER = "Average Number";
		public const String gui_EMI_NUMBER = "EMI Number";
		public const String gui_EMA_FACTOR = "EMA Filter Factor";
		public const String gui_SMA_KERNEL = "EMA Filter Kernel";

		public const String gui_HW_GATE_START = "HW Gate Start [mm]";
		public const String gui_HW_GATE_WIDTH = "HW Gate Width [mm]";
		public const String gui_HW_GATE_THRESHOLD = "HW Gate Threshold [%]";

		public const String gui_SW_GATE_START = "SW Gate Start [mm]";
		public const String gui_SW_GATE_WIDTH = "SW Gate Width [mm]";
		public const String gui_SW_GATE_THRESHOLD = "SW Gate Threshold [%]";

		public const String gui_SCAN_SW_PRF = "Scan Software Trigger PRF [Hz]";

		public const String gui_SCAN_TRIGGER_LENGTH = "Scan Trigger Length [mm]";
		public const String gui_SCAN_TRIGGER_RESOLUTION = "Scan Trigger Resolution [mm]";
		public const String gui_SCAN_AUXILIAR_LENGTH = "Scan Auxiliar Length [mm]";
		public const String gui_SCAN_AUXILIAR_RESOLUTION = "Scan Auxiliar Resolution [mm]";

		public const String gui_TAB_ACTIVE = "Tab Active";
		public const String gui_ASCAN_ROWS = "(A-Scan) Config View Rows Enabled";
		public const String gui_BSCAN_VERTICAL_ASCAN = "(B-Scan) Vertical A-Scan  Enabled";
		public const String gui_CSCAN_TABS = "(C-Scan) Tabs Enabled";

		public const String gui_ALIGN_HORIZONTAL = "/AlignHorizontal";
		public const String gui_ALIGN_VERTICAL = "/AlignVertical";

		// ---- GUI Controls 

		// ---- GUI Controls (TGC)
		public const String gui_TGC_ECHO_START_DISTANCE = "TGC Echo Start Distance [mm]";
		public const String gui_TGC_PTO_DISTANCE = "TGC Point Distance [mm]";
		public const String gui_TGC_PTO_GAIN = "TGC Point Gain [dB]";
		public const String gui_TGC_SLP_START_DISTANCE = "TGC Slope Start Distance [mm]";
		public const String gui_TGC_SLP_WIDTH_DISTANCE = "TGC Slope Width Distance [mm]";
		public const String gui_TGC_SLP_START_GAIN = "TGC Start Gain [dB]";
		public const String gui_TGC_SLP_END_GAIN = "TGC Slope End Gain [dB]";
		public const String gui_TGC_SLOPE = "TGC Slope [º]";
		// ---- GUI Controls (TGC)

	}
}
