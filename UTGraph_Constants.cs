using System;

namespace UTGraph
{
	static public class Constants
    {
		public const String LOG_FILE_NAME = "LOG_WINGRAPH.TXT";
		public const float ZOOM_FACTOR = (float)1.15;

		// CAxis
		public const Int32 AXIS_HORIZONTAL	= 0;
        public const Int32 AXIS_VERTICAL	= 1;

		// CGraph_AScan
		public const Int32 ASCAN_ACQ_MODE_RF	= 0;
		public const Int32 ASCAN_UNIT_US		= 0;
		public const Int32 ASCAN_UNIT_MM		= 1;

		public const String GATE = "Gate";
		public const String HW_GATE = "HW Gate";
		public const String SW_GATE = "SW Gate";
		public const String TGC = "TGC";

		// CGraph_CScan
		public const Int32 CSCAN_AMPLITUDE		= 0;
		public const Int32 CSCAN_POSITION		= 1;
		public const Int32 CSCAN_ATTENUATION	= 2;

		// CGraph_Image
		public const Int32 INTERPOLATOR_Low						= 1;
		public const Int32 INTERPOLATOR_High					= 2;
		public const Int32 INTERPOLATOR_Bilinear				= 3;
		public const Int32 INTERPOLATOR_Bicubic					= 4;
		public const Int32 INTERPOLATOR_NearestNeighbor			= 5;
		public const Int32 INTERPOLATOR_HighQualityBilinear		= 6;
		public const Int32 INTERPOLATOR_HighQualityBicubic		= 7;
		public const Int32 SCAN_Square							= 8;
		public const Int32 SCAN_Angular							= 9;

		public const String MEASURE_Distance = "Distance";
		public const String MEASURE_Time = "Time";
		public const String MEASURE_Amplitude = "Amplitude";
		public const String MEASURE_X = "X";
		public const String MEASURE_Y = "Y";
		public const String MEASURE_BothCoordinatesValue = "Coordinates Value";
		public const String MEASURE_BothCoordinatesPosition = "Coordinates Position";
		public const String MEASURE_DataValue = "Data Value";
		public const String MEASURE_DataRaw = "Data Raw";
		public const String MEASURE_DataSample = "Data Sample";
		public const String MEASURE_DataLine = "Data Line";
		public const String MEASURE_Path = "Path";
		public const String MEASURE_Coordinates = "Coordinates";
		public const String MEASURE_Cursor_1 = "Cursor 1";
		public const String MEASURE_Cursor_2 = "Cursor 2";
		public const String MEASURE_Diff_Cursors = "Abs(Cur1 - Cur2)";

		// CPalette
		public const Int32 PALETTE_PERCENT		= 0;
		public const Int32 PALETTE_PERCENT_dB	= 1;
		public const Int32 PALETTE_RF			= 0;
		public const Int32 PALETTE_VIDEO		= 1;

		// CCursor
		public const Int32 CURSOR_HORIZONTAL	= 0;
		public const Int32 CURSOR_VERTICAL		= 1;
		public const Int32 CURSOR_2D			= 2;
		public const Int32 LINE_HORIZONTAL		= 3;
		public const Int32 LINE_VERTICAL		= 4;
		public const Int32 LINE_2D				= 5;
		public const Int32 CURSOR_SIGNAL		= 6;

		public const Int32 GRAPH_SIGNAL			= 0;
		public const Int32 GRAPH_ANGULAR_IMAGE	= 1;
		public const Int32 GRAPH_SQUARE_IMAGE	= 2;

		public const Int32 INTERPOLATOR_ANGULAR = 0; 
		public const Int32 INTERPOLATOR_ANGULAR_SQUARE	= 1;
		public const Int32 INTERPOLATOR_SQUARE			= 2;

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
		//public const String eFONT = "Font";
		public const String eMEASURE = "Measure";
		public const String eGATE = "Gate";
		public const String eGRAPH_LINE = "GraphLine";
		public const String eGRAPH_SIGNAL = "GraphSignal";
		public const String eCURSOR = "Cursor";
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
		public const String aENABLED = "Enabled";
		public const String aCANVAS_SIZE_POINT = "Canvas_Size_Point";
		public const String aCANVAS_POINT = "Canvas_Point";
		public const String aENABLED_CURSOR_1 = "Cursor_1";
		public const String aENABLED_CURSOR_2 = "Cursor_2";
		public const String aENABLED_DIFF = "Diff";
		public const String aFONT = "Font";
		public const String aFONT_SIZE = "Font_Size";
		public const String aFONT_STYLE = "Font_Style";
		public const String aPRECISION_AMPLITUDE = "Precision_Amplitude";
		public const String aPRECISION_POSITION = "Precision_Position";

        // SECTIONS
		public const String sVCH_VIEW_CONFIG = "VirtualChannel_";
		public const String sIMAGE_CONFIG = "Image_Config";
		public const String sASCAN_CONFIG = "A-Scan";
		public const String sASCAN_HORIZONTAL_CONFIG = "A-Scan_Horizontal";
		public const String sASCAN_VERTICAL_CONFIG = "A-Scan_Vertical";
		public const String sBSCAN_CONFIG = "B-Scan";
		public const String sESCAN_CONFIG = "E-Scan";
		public const String sESCAN_PCI_CONFIG = "E-Scan_PCI";
		public const String sCSCAN_CONFIG = "C-Scan";
		public const String sCSCAN_AMPLITUDE_CONFIG = "C-Scan_Amplitude";
		public const String sCSCAN_POSITION_CONFIG = "C-Scan_Position";

        // ---- Scan Image Config 
        public const String img_MEASURE_RAW_ENABLED = "Raw Data Measure Enabled";
		public const String img_MEASURE_DATA_RAW = "Data Raw";
		public const String img_MEASURE_DATA_VALUE = "Data Value";
		public const String img_MEASURE_X = "X";
		public const String img_MEASURE_Y = "Y";
		public const String img_MEASURE_COORDINATES_VALUE = "Coordinates Value";
		public const String img_MEASURE_COORDINATES_RAW = "Coordinates Position";
		// ---- Scan Image Config

		// ---- Virtual Channel Image Config 
		public const String img_INTERPOLATED = "Image Interpolate Enabled";
		public const string img_ASCAN_VIEW = "A-Scan View";
		public const String img_PALETTE_VIEW = "Image Palette view";
		public const String img_PALETTE = "Image Palette";
		public const String img_PALETTE_COLORS = "Image Palette Colors Number";
		public const String img_PALETTE_HIGH_COLOR_ENABLED = "Image Palette High Color Enabled";
		public const String img_PALETTE_LOW_COLOR_ENABLED = "Image Palette Low Color Enabled";
		public const String img_PALETTE_COLOR_HIGH = "Image Palette High Color";
		public const String img_PALETTE_COLOR_LOW = "Image Palette Low Color";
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
		public const String img_GATE_LINES_ENABLED = "Gate Lines Enabled";
		public const String img_GATE_POINTS_ENABLED = "Gate Points Enabled";
		public const String img_CURSOR_1 = "Measure Cursor 1";
		public const String img_CURSOR_2 = "Measure Cursor 2";
		public const String img_CURSOR_DIFF = "Measure Cursor Diff";
		public const String img_GRID = "Grid";
		public const String img_SIGNAL = "Signal";
		public const String img_BACKGROUND = "Background";
		public const String img_MEASURE_SAMPLE_RAW = "Sample";
		public const String img_MEASURE_AMPLITUDE_RAW = "AD Value";
		public const String img_MEASURE_DISTANCE_UT_PATH = "Distance";
		public const String img_MEASURE_TIME_UT_PATH = "Time";
		public const String img_MEASURE_AMPLITUDE = "Amplitude";
        public const String img_CSCAN_GATE_VIEW = "C-Scan Gate View";

        // ---- Virtual Channel Config

        // ---- NDTKit Palette
        public const String img_NDTKit_PALETTE = "palette";
		public const String img_NDTKit_ALL_COLORS = "allColors";
		public const String img_NDTKit_ALL_MIN_COLORS = "allMinColors";
		public const String img_NDTKit_ALL_MAX_COLORS = "allMaxColors";
		public const String img_NDTKit_COLOR = "color";
		public const String img_NDTKit_COLOR_RED = "red";
		public const String img_NDTKit_COLOR_GREEN = "green";
		public const String img_NDTKit_COLOR_BLUE = "blue";
		// ---- NDTKit Palette

		// ---- APP Options
		public const String app_HW_GATE = "Hardware Gate";
		public const String app_SW_GATE = "Software Gate";
		public const String app_TGCPoints = "TGC Points";
		public const String app_TGCCurve = "TGC Curve";
		public const String app_ASCAN = "A-Scan Signal";
		public const String app_BSCAN = "B-Scan Image";
		public const String app_CSCAN = "C-Scan Image";
		public const String app_SignalGrid = "Signal Grid";
		// ---- APP Options

		public const String gui_ALIGN_HORIZONTAL = "_AlignHorizontal";
		public const String gui_ALIGN_VERTICAL = "_AlignVertical";
	}
}
