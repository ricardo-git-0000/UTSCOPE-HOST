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
		// DATA TYPES
		public const String tSTRING = "String";
		public const String tINT32 = "Int32";
		public const String tBOOLEAN = "Boolean";
		public const String tARRAY_FLOAT = "ArrayFloat";
		public const String tColor = "Color";

		// ELEMENTS TYPES
		public const String ePARAMETER = "Parameter";
		public const String eCONTROL = "Control";
		public const String ePEN = "Pen";
		public const String eSIGNAL = "Signal";
		public const String eIMAGE = "Image";

		// ATTRIBUTES
		public const String aNAME = "Name";
		public const String aTYPE = "Type";
		public const String aVALUE = "Value";
		public const String aINDEX = "Index";
		public const String aSTEPS = "Steps";
		public const String aPRECISION = "Precision";
		public const String aPEN_COLOR = "Pen_Color";
		public const String aBACK_COLOR = "Back_Color";
		public const String aPEN_WIDTH = "Pen_Width";
		public const String aPOINT_RADIUS = "Point_Radius";
		public const String aPALETTE = "Palette";

		// SECTIONS
		public const String sCONTROL_CONFIG = "Control_Config";
		public const String sFORM_CONFIG = "Form_Config";
		public const String sAPP_CONFIG = "App_Config";
		public const String sAPP_OPTIONS = "App_Options";
		public const String sIMAGE_CONFIG = "Image_Config";
		public const String sVCH_VIEW_CONFIG = "VirtualChannel_";
		public const String sASCAN_CONFIG = "A-Scan";
		//public const String sESCAN_CONFIG = "E-Scan";
		public const String sBSCAN_CONFIG = "B-Scan";
		public const String sCSCAN_AMPLITUDE_CONFIG = "C-Scan_Amplitude";
		public const String sCSCAN_POSITION_CONFIG = "C-Scan_Position";

		// ---- Scan Image Config 
		public const String img_ASCAN_HORIZONTAL = "(A-Scan Signals) Horizontal Parallel";
		public const String img_BSCAN_ASCAN = "(B-Scan Image) A-Scan Enabled";
		public const String img_CSCAN_PARALLEL = "(C-Scan Images) Vertical Parallel";
		// ---- Scan Image Config

		// ---- Virtual Channel Image Config 
		public const String img_INTERPOLATED = "Image Interpolate Enabled";
		public const String img_PALETTE = "Image Palette";
		public const String img_PALETTE_COLORS = "Image Palette Colors Number";
		public const String img_PALETTE_HIGH = "Image Palette High Threshold";
		public const String img_PALETTE_LOW = "Image Palette Low Threshold";
		public const String img_MEAN_FILTER_ENABLED = "Image Mean Filter Enabled";
		public const String img_MEAN_FILTER_KERNEL_X = "Image Mean Filter Kernel X";
		public const String img_MEAN_FILTER_KERNEL_Y = "Image Mean Filter Kernel Y";
		public const String img_MEDIAN_FILTER_ENABLED = "Image Median Filter Enabled";
		public const String img_MEDIAN_FILTER_KERNEL_X = "Image Median Filter Kernel X";
		public const String img_MEDIAN_FILTER_KERNEL_Y = "Image Median Filter Kernel Y";
		public const String img_ASPECT_RATIO = "Image Aspect Ratio";
		public const String img_HORIZONTAL_MIRROR = "Image Horizontal Mirror";
		public const String img_VERTICAL_MIRROR = "Image vertical Mirror";
		public const String img_ORTHOGONAL = "Image Orthogonal";
		// ---- Virtual Channel Config

		// ---- APP Config 
		public const String app_HARDWARE_ENABLED = "Hardware Enabled";
		public const String app_LOAD_FIRMWARE_UCI = "Load Firmware UCI";
		public const String app_SITAU_HARDWARE_ENABLED = "SITAU Hardware Enabled";
		// ---- APP Config

		// ---- APP Options
		public const String app_HW_GATE = "Hardware Gate";
		public const String app_SW_GATE = "Software Gate";
		public const String app_ASCAN = "A-Scan Signal";
		public const String app_BSCAN = "B-Scan Image";
		public const String app_CSCAN = "C-Scan Image";
		// ---- APP Options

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

		public const String gui_ATTENUATION_COEFFICIENT = "Attenuation Coefficient";

		public const String gui_PROBE_FREQUENCY = "Probe Frequency [MHz]";
		public const String gui_PROBE_PITCH = "Probe Pitch [mm]";
		public const String gui_PROBE_ELEMENTS_NUMBER = "Probe Elements Number";

		public const String gui_RF_FILTER_LOW = "Filter Low Frequency [KHz]";
		public const String gui_RF_FILTER_HIGH = "Filter High Frequency [KHz]";
		public const String gui_SAMPLING_FREQUENCY = "Sampling Frequency [MHz]";
		public const String gui_REDUCTION_FACTOR = "Reduction Factor";
		public const String gui_AVERAGE_NUMBER = "Average Number";
		public const String gui_EMI_NUMBER = "EMI Number";

		public const String gui_GATE_START = "Gate Start [mm]";
		public const String gui_GATE_WIDTH = "Gate Width [mm]";
		public const String gui_GATE_THRESHOLD = "Gate Threshold [%]";

		public const String gui_SCAN_SW_PRF = "Scan Software Trigger PRF [Hz]";

		public const String gui_SCAN_TRIGGER_LENGTH = "Scan Trigger Length [mm]";
		public const String gui_SCAN_TRIGGER_RESOLUTION = "Scan Trigger Resolution [mm]";
		public const String gui_SCAN_AUXILIAR_LENGTH = "Scan Auxiliar Length [mm]";
		public const String gui_SCAN_AUXILIAR_RESOLUTION = "Scan Auxiliar Resolution [mm]";

		public const String gui_PA_ANGULAR_START_ANGLE = "(PA) Angular Start Angle [º]";
		public const String gui_PA_ANGULAR_END_ANGLE = "(PA) Angular End Angle [º]";
		public const String gui_PA_EMISSION_FOCAL_POINT = "(PA) Emission Focal Point [mm]";
		public const String gui_PA_RECEPTION_FOCAL_POINT = "(PA) Reception Focal Point [mm]";

		public const String gui_TAB_ACTIVE = "Tab Active";

		public const String gui_ALIGN_HORIZONTAL = "/AlignHorizontal";
		public const String gui_ALIGN_VERTICAL = "/AlignVertical";

		// ---- GUI Controls 
	}
}
