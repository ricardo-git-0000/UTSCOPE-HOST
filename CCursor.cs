using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace UTGraph
{
	public class CCursor
	{
		#region Data Types

		public struct T_PositionToValue
		{
			public bool error;
			public float value_x;
			public float value_y;
			public float value_path;
			public Int32 sample_index;
			public Int16 data_raw;
			public float data_value;
		}

		public struct T_CursorMeasure
		{
			public bool enabled;
			public Label label;
			public Int32 label_size_max;
			public String name;
			public String unit;
			public String format;
			public Int32 decimal_places;
			public float value;
		}

		public struct T_CursorCoordinates
		{
			public bool enabled;
			public Label label;
			public Int32 label_size_max;
		}

		#endregion Data Types

		#region Fields

		//private String name_ = "Default";
		private bool enabled_ = true;
		private Int32 type_ = Constants.CURSOR_2D;
		private Int32 graph_type_ = Constants.GRAPH_ANGULAR_IMAGE;
		private Int32 pixel_x_ = 0;
		private Int32 pixel_y_ = 0;
		private Point[] x_line_points_ = null;
		private Point[] y_line_points_ = null;
		private Point position_ = new Point(0, 0);
        //private Point global_position_ = new Point(0, 0);
        private Point back_position_ = new Point(0, 0);
		private Color color_pen_ = Color.Black;
		private Int32 size_pen_ = 1;
		private Int32 canvas_size_point_ = 5;
		private Int32 d_circle_ = 8;
		private Int32 r_circle_ = 4;
		private bool vertical_mouse_click_ = false;
		private bool horizontal_mouse_click_ = false;
		private bool cursor_vertical_ = true;
		private bool cursor_horizontal_ = true;
		private Func<Int32> UpdateMeasureDifference = null;
		private Func<Int32> UpdateSignalMeasureDifference = null;
		private Func<Point, T_PositionToValue> PositionToValue = null;
		private Func<Point, Point> PixelToPosition = null;
		private Func<Point, bool, Point> PositionToPixel = null;
		private Func<Int32, Point[]> XYLinePositionToPixel = null;
		private Func<Int32, Point[]> YXLinePositionToPixel = null;
		private TrackBar track_bar_x_ = null;
		private TrackBar track_bar_y_ = null;

		private String unit_x_ = "mm";
		private String unit_y_ = "mm";
		private String unit_data_ = "%";

		private CMeasure measure_x_ = null;
		private CMeasure measure_y_ = null;
		private CMeasure measure_path_range_ = null;
		private CMeasure measure_data_value_ = null;
		private CMeasure measure_data_raw_ = null;
		private CMeasure measure_data_sample_ = null;
		private CMeasure measure_data_line_ = null;
		private CMeasureCoordinates measure_coordinates_value_ = null;
		private CMeasureCoordinates measure_coordinates_position_ = null;
		private bool measurement_cursor_ = false;

		//private Font measure_font_ = new Font("Arial", 8, FontStyle.Regular);
		//private Font measure_font_cursor_ = new Font("Arial", 8, FontStyle.Regular);
		private bool orthogonal_ = false;

		private T_PositionToValue position_to_value_;

		CSignalMeasure signal_measure_ = null;

		private List<CCursor> associated_cursor_xx_ = new List<CCursor>();
		private List<CCursor> associated_cursor_xy_ = new List<CCursor>();
		private List<CCursor> associated_cursor_yy_ = new List<CCursor>();
		private List<CCursor> associated_cursor_yx_ = new List<CCursor>();
        private List<CCursor> associated_cursor_xx_event_ = new List<CCursor>();
        private List<CCursor> associated_cursor_yy_event_ = new List<CCursor>();
        private List<CCursor> associated_cursor_xy_event_ = new List<CCursor>();
        private List<CCursor> associated_cursor_yx_event_ = new List<CCursor>();

        bool orthogonal_data_format_orientation_ = false;

		private bool raw_data_measure_enabled_ = false;

		private bool gui_control_enabled_ = true;
		private Int32 x_data_min_ = 0;
        private Int32 x_data_max_ = 0;
        private Int32 y_data_min_ = 0;
        private Int32 y_data_max_ = 0;
        private float x_axis_min_ = 0;
        private float x_axis_max_ = 0;
        private float y_axis_min_ = 0;
        private float y_axis_max_ = 0;

        #endregion Fields

        #region Properties

        public Int32 CanvasSizePoint { get => canvas_size_point_; set => canvas_size_point_ = value; }
		public CMeasure Measure_X { get => measure_x_; }
		public CMeasure Measure_Y { get => measure_y_; }
		public CMeasure Measure_PathRange { get => measure_path_range_; }
		public CMeasure Measure_DataValue { get => measure_data_value_; }
		public CMeasure Measure_DataRaw { get => measure_data_raw_; }
		public CMeasure Measure_DataSample { get => measure_data_sample_; }
		public CMeasure Measure_DataLine { get => measure_data_line_; }
		public CMeasureCoordinates Measure_CoordinatesValue { get => measure_coordinates_value_; }
		public CMeasureCoordinates Measure_CoordinatesPosition { get => measure_coordinates_position_; }
		public bool EnableMeasure_X { get => measure_x_.Enabled; set => measure_x_.Enabled = value; }
		public bool EnableMeasure_Y { get => measure_y_.Enabled; set => measure_y_.Enabled = value; }
		public bool EnableMeasure_PathRange { get => measure_path_range_.Enabled; set => measure_path_range_.Enabled = value; }
		public bool EnableMeasure_DataValue { get => measure_data_value_.Enabled; set => measure_data_value_.Enabled = value; }
		public bool EnableMeasure_DataRaw { get => measure_data_raw_.Enabled; set => measure_data_raw_.Enabled = value; }
		public bool EnableMeasure_DataSample { get => measure_data_sample_.Enabled; set => measure_data_sample_.Enabled = value; }
		public bool EnableMeasure_DataLine { get => measure_data_line_.Enabled; set => measure_data_line_.Enabled = value; }
		public bool EnableMeasure_CoordinatesValue { get => measure_coordinates_value_.Enabled; set => measure_coordinates_value_.Enabled = value; }
		public bool EnableMeasure_CoordinatesPosition
		{
			get => measure_coordinates_position_ != null && measure_coordinates_position_.Label != null ? measure_coordinates_position_.Enabled : false;
			set => measure_coordinates_position_.Enabled = value;
		}
		public Font FontMeasure_X { set => measure_x_.Label.Font = value; }
		public Font FontMeasure_Y { set => measure_y_.Label.Font = value; }
		public Font FontMeasure_PathRange { get => measure_path_range_.Label.Font; set => measure_path_range_.Label.Font = value; }
		public Font FontMeasure_DataValue { get => measure_data_value_.Label.Font; set => measure_data_value_.Label.Font = value; }
		public Font FontMeasure_DataRaw { get => measure_data_raw_.Label.Font; set => measure_data_raw_.Label.Font = value; }
		public Font FontMeasure_DataSample { get => measure_data_sample_.Label.Font; set => measure_data_sample_.Label.Font = value; }
		public Font FontMeasure_DataLine { get => measure_data_line_.Label.Font; set => measure_data_line_.Label.Font = value; }
		public Font FontMeasure_CoordinatesValue { get => measure_coordinates_value_.Label.Font; set => measure_coordinates_value_.Label.Font = value; }
		public Font FontMeasure_CoordinatesPosition { get => measure_coordinates_position_.Label.Font; set => measure_coordinates_position_.Label.Font = value; }
		public Color Color { get => color_pen_; }
		public Int32 SizePen { get => size_pen_; set => size_pen_ = value; }
		public Point Position { get => position_; }
		public Int32 SampleIndex { get => position_to_value_.sample_index; }
		public bool Enabled { get => enabled_; set => enabled_ = value; }
		public Int32 CircleRadius { get => r_circle_; }
		public Int32 CircleDiameter { get => d_circle_; }

		public bool OrthogonalDataFormatOrientation { get => orthogonal_data_format_orientation_; set => orthogonal_data_format_orientation_ = value; }

		public Int32 Pixel_X { get => pixel_x_; }
		public Int32 Pixel_Y { get => pixel_y_; }

		public CSignalMeasure SignalMeasures { get => signal_measure_; }

		public bool RawDataMeasureEnabled { get => raw_data_measure_enabled_; }

		public bool GUIControlEnabled { get => gui_control_enabled_; set => gui_control_enabled_ = value; }
		public bool BackupPositionEnabled { get; set; } = true;

        //public String Name { set => name_ = value; }

        public bool EventEnabled { get => event_enabled_;  set => event_enabled_ = value; }

		public Point BackPositionPoint { get => back_position_; }
        public Int32 X_DataMin { get => x_data_min_; }
        public Int32 X_DataMax { get => x_data_max_; }
        public Int32 Y_DataMin { get => y_data_min_; }
        public Int32 Y_DataMax { get => y_data_max_; }
        public float X_AxisMin { get => x_axis_min_; }
        public float X_AxisMax { get => x_axis_max_; }
        public float Y_AxisMin { get => y_axis_min_; }
        public float Y_AxisMax { get => y_axis_max_; }

        #endregion Properties

        #region Public Methods

        // -----------------------------------------------------------------------------
        /**
			 
		*/
        // -----------------------------------------------------------------------------
        public CCursor (	Int32 type = Constants.CURSOR_2D,	
							Int32 graph_type = Constants.GRAPH_ANGULAR_IMAGE,
							bool orthogonal_data_format_orientation = true,
							Func<Point, Point> PixelToPositionFunction = null, 
							Func<Point, bool, Point> PositionToPixelFunction = null,
							Func<Point, T_PositionToValue> PositionToValueFunction = null,
							Func<Int32, Point[]> XYLinePositionToPixelFunction = null,
							Func<Int32, Point[]> YXLinePositionToPixelFunction = null,
							TrackBar track_bar_x = null, 
							TrackBar track_bar_y = null,
							bool measurement_cursor = true)
        {
			graph_type_ = graph_type;
			orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;
			measurement_cursor_ = measurement_cursor;

			switch (type)
			{
				case Constants.CURSOR_HORIZONTAL:
				case Constants.LINE_HORIZONTAL:
					cursor_horizontal_ = true;
					cursor_vertical_ = false;
					type_ = type;
					break;
				case Constants.CURSOR_VERTICAL:
				case Constants.LINE_VERTICAL:
					cursor_horizontal_ = false;
					cursor_vertical_ = true;
					type_ = type;
					break;
				case Constants.CURSOR_2D:
				case Constants.LINE_2D:
				case Constants.CURSOR_SIGNAL:
					cursor_horizontal_ = true;
					cursor_vertical_ = true;
					type_ = type;
					break;
				default:
					cursor_horizontal_ = true;
					cursor_vertical_ = true;
					type_ = Constants.CURSOR_2D;
					break;
			}
			PixelToPosition = PixelToPositionFunction;
			PositionToPixel = PositionToPixelFunction;
			PositionToValue = PositionToValueFunction;
			XYLinePositionToPixel = XYLinePositionToPixelFunction;
			YXLinePositionToPixel = YXLinePositionToPixelFunction;

			if ((track_bar_x_ = track_bar_x) != null)
			{
				track_bar_x_.ValueChanged += new EventHandler(TrackBar_X_Scroll);
				track_bar_x_.MouseUp += new MouseEventHandler(TrackBar_X_MouseUp);
			}
			if ((track_bar_y_ = track_bar_y) != null)
			{
				track_bar_y_.ValueChanged += new EventHandler(TrackBar_Y_Scroll);
				track_bar_y_.MouseUp += new MouseEventHandler(TrackBar_Y_MouseUp);
			}

			if (measurement_cursor)
			{
				measure_x_ = new CMeasure(Constants.img_MEASURE_X, unit_x_, 1);
				measure_y_ = new CMeasure(Constants.img_MEASURE_Y, unit_y_, 1);
				measure_coordinates_value_ = new CMeasureCoordinates(Constants.img_MEASURE_COORDINATES_VALUE, measure_x_, measure_y_);
				measure_path_range_ = new CMeasure("Path", unit_y_, 1);
				measure_data_value_ = new CMeasure(Constants.img_MEASURE_DATA_VALUE, unit_data_, 1);
				measure_data_raw_ = new CMeasure(Constants.img_MEASURE_DATA_RAW, "", 0);
				measure_data_sample_ = new CMeasure("Data Sample", "sample", 0);
				measure_data_line_ = new CMeasure("Line", "line", 0);
				measure_coordinates_position_ = new CMeasureCoordinates(Constants.img_MEASURE_COORDINATES_RAW, measure_data_sample_, measure_data_line_);
				signal_measure_ = new CSignalMeasure();
			}
			SetPositionOnPixel(pixel_x_ / 3, pixel_y_ / 3);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetRawDataMeasureEnabled(bool data)
		{
			raw_data_measure_enabled_ = data;
			if (!raw_data_measure_enabled_)
			{
				EnableMeasure_CoordinatesPosition = false;
				EnableMeasure_DataRaw = false;
				EnableMeasure_DataSample = false;
				EnableMeasure_DataLine = false;
			}
			if (signal_measure_ != null) signal_measure_.SetRawDataMeasure(data);
			//{
			//	signal_measure_.RawDataMeasure = data;
			//	if (!data)
			//	{
			//		signal_measure_.AmplitudeRawMeasureEnabled(false);
			//		signal_measure_.SampleRawMeasureEnabled(false);
			//	}
			//}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font SignalSampleRawMeasureFont()
		{
			if (signal_measure_ != null) return signal_measure_.SampleRawMeasureFont();
			return null;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font SignalAmplitudeRawMeasureFont()
		{
			if (signal_measure_ != null) return signal_measure_.AmplitudeRawMeasureFont();
			return null;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font SignalSampleMeasureFont(String name)
		{
			if (signal_measure_ != null) return signal_measure_.SampleMeasureFont(name);
			return null;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public List<CMeasure> SignalAmplitudeValue()
		{
			if (signal_measure_ != null) return signal_measure_.AmplitudeValue;
			return null;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public List<CMeasure> SignalSampleValue()
		{
			if (signal_measure_ != null) return signal_measure_.SampleValue;
			return null;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font SignalAmplitudeMeasureFont(String name)
		{
			if (signal_measure_ != null) return signal_measure_.AmplitudeMeasureFont(name);
			return null;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SignalSampleRawMeasureFont(Font font)
		{
			if (signal_measure_ != null) signal_measure_.SampleRawMeasureFont(font);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SignalAmplitudeRawMeasureFont(Font font)
		{
			if (signal_measure_ != null) signal_measure_.AmplitudeRawMeasureFont(font);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SignalSampleMeasureFont(String name, Font font)
		{
			bool result = false;

			if (font == null || name == null) return false;
			if (signal_measure_ != null) result = signal_measure_.SampleMeasureFont(name, font);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SignalAmplitudeMeasureFont(String name, Font font)
		{
			bool result = false;

			if (font == null || name == null) return false;
			if (signal_measure_ != null) result = signal_measure_.AmplitudeMeasureFont(name, font);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SignalSampleRawMeasureEnabled()
		{
			if (signal_measure_ != null) return signal_measure_.SampleRawMeasureEnabled();
			return false;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SignalAmplitudeRawMeasureEnabled()
		{
			if (signal_measure_ != null) return signal_measure_.AmplitudeRawMeasureEnabled();
			return false;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SignalSampleMeasureEnabled(String name, out bool data)
		{
			bool result = false;

			data = false;
			if (signal_measure_ != null) result =  signal_measure_.SampleMeasureEnabled(name, out data);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SignalAmplitudeMeasureEnabled(String name, out bool data)
		{
			bool result = false;

			data = false;
			if (signal_measure_ != null) result = signal_measure_.AmplitudeMeasureEnabled(name, out data);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SignalSampleRawMeasureEnabled(bool data)
		{
			if (signal_measure_ != null) signal_measure_.SampleRawMeasureEnabled(data);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SignalAmplitudeRawMeasureEnabled(bool data)
		{
			if (signal_measure_ != null) signal_measure_.AmplitudeRawMeasureEnabled(data);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SignalSampleMeasureEnabled(String name, bool data)
		{
			bool result = false;
			if (signal_measure_ != null) result = signal_measure_.SampleMeasureEnabled(name, data);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SignalAmplitudeMeasureEnabled(String name, bool data)
		{
			bool result = false;
			if (signal_measure_ != null) result = signal_measure_.AmplitudeMeasureEnabled(name, data);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Int32 AddSignalAmplitudeMeasure(String name, String unit, Int32 decimal_places, float min_value, float max_value)
		{
			Int32 result = -1;

			if (signal_measure_ != null)
				result = signal_measure_.AddAmplitudeMeasure(name, unit, decimal_places, min_value, max_value);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Int32 AddSignalSampleMeasure(String name, String unit, Int32 decimal_places, float min_value, float max_value)
		{
			Int32 result = -1;

			if (signal_measure_ != null)
				result = signal_measure_.AddSampleMeasure(name, unit, decimal_places, min_value, max_value);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetSignalAmplitudeMeasureUnit(String name, String unit)
		{
			if (signal_measure_ != null) signal_measure_.SetAmplitudeMeasureUnit(name, unit);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Panel GetPanelSignalMeasure()
		{
			if (signal_measure_ != null) return signal_measure_.PanelMeasure;
			else return null;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdatePanelMeasure(Panel panel_measure)
		{
			Int32 top_1 = 0, top_2 = 0, height_max_1 = 0, height_max_2 = 0, font_height = 0, left_1 = 0, left_2 = 0, font_height_coordinates_value = 0;

			if (panel_measure == null) return;

			while (panel_measure.Controls.Count > 0) panel_measure.Controls.RemoveAt(0);
			if (!Enabled)
			{
				panel_measure.Height = panel_measure.Width = 0;
				return;
			}
			if (EnableMeasure_CoordinatesValue) panel_measure.Controls.Add(Measure_CoordinatesValue.Label);
			if (raw_data_measure_enabled_ && EnableMeasure_CoordinatesPosition) panel_measure.Controls.Add(Measure_CoordinatesPosition.Label);
			if (EnableMeasure_X) panel_measure.Controls.Add(Measure_X.Label);
			if (EnableMeasure_Y) panel_measure.Controls.Add(Measure_Y.Label);
			if (EnableMeasure_PathRange) panel_measure.Controls.Add(Measure_PathRange.Label);
			if (EnableMeasure_DataValue) panel_measure.Controls.Add(Measure_DataValue.Label);
			if (raw_data_measure_enabled_ && EnableMeasure_DataRaw) panel_measure.Controls.Add(Measure_DataRaw.Label);
			if (raw_data_measure_enabled_ && EnableMeasure_DataSample) panel_measure.Controls.Add(Measure_DataSample.Label);
			if (raw_data_measure_enabled_ && EnableMeasure_DataLine) panel_measure.Controls.Add(Measure_DataLine.Label);

			if (Measure_X != null) Measure_X.GetLabelSizeMax();
			if (Measure_Y != null) Measure_Y.GetLabelSizeMax();
			if (Measure_DataSample != null) Measure_DataSample.GetLabelSizeMax();
			if (Measure_DataLine != null) Measure_DataLine.GetLabelSizeMax();
			if (Measure_DataValue != null) Measure_DataValue.GetLabelSizeMax();
			if (Measure_DataRaw != null) Measure_DataRaw.GetLabelSizeMax();
			if (Measure_PathRange != null) Measure_PathRange.GetLabelSizeMax();

			if (Measure_CoordinatesValue.Label != null && EnableMeasure_CoordinatesValue)
			{
				Measure_CoordinatesValue.Label.Left = left_1;
				Measure_CoordinatesValue.Label.Top = top_1;
				left_1 += Measure_CoordinatesValue.GetLabelSizeMax();
				//font_height_coordinates_value = Convert.ToInt32(Measure_CoordinatesValue.label.CreateGraphics().MeasureString(Measure_CoordinatesValue.label.Text, Measure_CoordinatesValue.label.Font).Height);
				font_height_coordinates_value = Convert.ToInt32(TextRenderer.MeasureText(Measure_CoordinatesValue.Label.Text, Measure_CoordinatesValue.Label.Font).Height);
				height_max_1 = height_max_1 < font_height_coordinates_value ? font_height_coordinates_value : height_max_1;
				EnableMeasure_X = false;
				EnableMeasure_Y = false;
			}
			else
			{
				if (Measure_X != null && Measure_X.Label != null && EnableMeasure_X)
				{
					Measure_X.Label.Left = left_1;
					Measure_X.Label.Top = top_1;
					left_1 += Measure_X.LabelSizeMax;
					//font_height = Convert.ToInt32(Measure_X.label.CreateGraphics().MeasureString(Measure_X.label.Text, Measure_X.label.Font).Height);
					font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_X.Label.Text, Measure_X.Label.Font).Height);
					height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
					EnableMeasure_CoordinatesValue = false;
				}
				if (Measure_Y != null && Measure_Y.Label != null && EnableMeasure_Y)
				{
					Measure_Y.Label.Left = left_1;
					Measure_Y.Label.Top = top_1;
					left_1 += Measure_Y.LabelSizeMax;
					//font_height = Convert.ToInt32(Measure_Y.label.CreateGraphics().MeasureString(Measure_Y.label.Text, Measure_Y.label.Font).Height);
					font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_Y.Label.Text, Measure_Y.Label.Font).Height);
					height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
					EnableMeasure_CoordinatesValue = false;
				}
			}
			if (Measure_DataValue != null && Measure_DataValue.Label != null && EnableMeasure_DataValue)
			{
				Measure_DataValue.Label.Left = left_1;
				Measure_DataValue.Label.Top = top_1;
				left_1 += Measure_DataValue.LabelSizeMax;
				//font_height = Convert.ToInt32(Measure_DataValue.label.CreateGraphics().MeasureString(Measure_DataValue.label.Text, Measure_DataValue.label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataValue.Label.Text, Measure_DataValue.Label.Font).Height);
				height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
			}
			if (Measure_PathRange != null && Measure_PathRange.Label != null && EnableMeasure_PathRange)
			{
				Measure_PathRange.Label.Left = left_1;
				Measure_PathRange.Label.Top = top_1;
				left_1 += Measure_PathRange.LabelSizeMax;
				//font_height = Convert.ToInt32(Measure_PathRange.label.CreateGraphics().MeasureString(Measure_PathRange.label.Text, Measure_PathRange.label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_PathRange.Label.Text, Measure_PathRange.Label.Font).Height);
				height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
			}

			if (raw_data_measure_enabled_)
			{
				if (Measure_CoordinatesPosition != null && EnableMeasure_CoordinatesPosition)
				{
					if (EnableMeasure_CoordinatesValue)
					{
						top_2 = top_1 + font_height_coordinates_value;
						left_2 = 0;
					}
					else left_1 = left_2;
					Measure_CoordinatesPosition.Label.Left = left_2;
					Measure_CoordinatesPosition.Label.Top = top_2;
					left_2 += Measure_CoordinatesPosition.GetLabelSizeMax();
					//font_height = Convert.ToInt32(Measure_CoordinatesPosition.label.CreateGraphics().MeasureString(Measure_CoordinatesPosition.label.Text, Measure_CoordinatesPosition.label.Font).Height);
					font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_CoordinatesPosition.Label.Text, Measure_CoordinatesPosition.Label.Font).Height);
					height_max_2 = height_max_2 < font_height ? font_height : height_max_2;
					EnableMeasure_DataSample = false;
					EnableMeasure_DataLine = false;
					if (!EnableMeasure_CoordinatesValue) left_1 = left_2;
				}
				else
				{
					if (Measure_DataSample != null && Measure_DataSample.Label != null && EnableMeasure_DataSample)
					{
						Measure_DataSample.Label.Left = left_2;
						Measure_DataSample.Label.Top = top_2;
						left_2 += Measure_DataSample.LabelSizeMax;
						//font_height = Convert.ToInt32(Measure_DataSample.label.CreateGraphics().MeasureString(Measure_DataSample.label.Text, Measure_DataSample.label.Font).Height);
						font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataSample.Label.Text, Measure_DataSample.Label.Font).Height);
						height_max_2 = height_max_2 < font_height ? font_height : height_max_2;
						EnableMeasure_CoordinatesPosition = false;
					}
					if (Measure_DataLine != null && Measure_DataLine.Label != null && EnableMeasure_DataLine)
					{
						Measure_DataLine.Label.Left = left_2;
						Measure_DataLine.Label.Top = top_2;
						left_2 += Measure_DataLine.LabelSizeMax;
						//font_height = Convert.ToInt32(Measure_DataLine.label.CreateGraphics().MeasureString(Measure_DataLine.label.Text, Measure_DataLine.label.Font).Height);
						font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataLine.Label.Text, Measure_DataLine.Label.Font).Height);
						height_max_2 = height_max_2 < font_height ? font_height : height_max_2;
						EnableMeasure_CoordinatesPosition = false;
					}
				}
				if (Measure_DataRaw != null && Measure_DataRaw.Label != null && EnableMeasure_DataRaw)
				{
					if (EnableMeasure_DataRaw)
					{
						if (EnableMeasure_CoordinatesValue || EnableMeasure_CoordinatesPosition)
						{
							top_2 = top_1 + height_max_1;
							if (!EnableMeasure_CoordinatesPosition) left_2 = Measure_DataValue.Label.Left;
						}
						else left_2 = left_1;
					}
					else left_2 = left_1;
					Measure_DataRaw.Label.Left = left_2;
					Measure_DataRaw.Label.Top = top_2;
					left_2 += Measure_DataRaw.LabelSizeMax;
					if (top_1 == top_2) left_1 = left_2;
					//font_height = Convert.ToInt32(Measure_DataRaw.label.CreateGraphics().MeasureString(Measure_DataRaw.label.Text, Measure_DataRaw.label.Font).Height);
					font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataRaw.Label.Text, Measure_DataRaw.Label.Font).Height);
					height_max_2 = height_max_2 < font_height ? font_height : height_max_2;
				}
			}

			if (Measure_CoordinatesValue != null && Measure_CoordinatesValue.Label != null && EnableMeasure_CoordinatesValue)
			{
				//font_height = Convert.ToInt32(Measure_CoordinatesValue.label.CreateGraphics().MeasureString(Measure_CoordinatesValue.label.Text, Measure_CoordinatesValue.label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_CoordinatesValue.Label.Text, Measure_CoordinatesValue.Label.Font).Height);
				if (font_height < height_max_1) Measure_CoordinatesValue.Label.Top = (height_max_1 - font_height) / 2;
			}
			if (Measure_X != null && Measure_X.Label != null && EnableMeasure_X)
			{
				//font_height = Convert.ToInt32(Measure_X.label.CreateGraphics().MeasureString(Measure_X.label.Text, Measure_X.label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_X.Label.Text, Measure_X.Label.Font).Height);
				if (font_height < height_max_1) Measure_X.Label.Top = (height_max_1 - font_height) / 2;
			}
			if (Measure_Y != null && Measure_Y.Label != null && EnableMeasure_Y)
			{
				//font_height = Convert.ToInt32(Measure_Y.label.CreateGraphics().MeasureString(Measure_Y.label.Text, Measure_Y.label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_Y.Label.Text, Measure_Y.Label.Font).Height);
				if (font_height < height_max_1) Measure_Y.Label.Top = (height_max_1 - font_height) / 2;
			}
			if (raw_data_measure_enabled_ && Measure_CoordinatesPosition != null && EnableMeasure_CoordinatesPosition)
			{
				//font_height = Convert.ToInt32(Measure_CoordinatesPosition.label.CreateGraphics().MeasureString(Measure_CoordinatesPosition.label.Text, Measure_CoordinatesPosition.label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_CoordinatesPosition.Label.Text, Measure_CoordinatesPosition.Label.Font).Height);
				if (top_2 > top_1)
				{
					Measure_CoordinatesPosition.Label.Top = top_2 + (height_max_2 - font_height) / 2;
				}
				else if (font_height < height_max_1) Measure_CoordinatesPosition.Label.Top = (height_max_1 - font_height) / 2;
			}
			if (raw_data_measure_enabled_ && Measure_DataSample.Label != null && Measure_DataSample.Label != null && EnableMeasure_DataSample)
			{
				//font_height = Convert.ToInt32(Measure_DataSample.label.CreateGraphics().MeasureString(Measure_DataSample.label.Text, Measure_DataSample.label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataSample.Label.Text, Measure_DataSample.Label.Font).Height);
				if (top_2 > top_1)
				{
					Measure_DataSample.Label.Top = top_2 + (height_max_2 - font_height) / 2;
				}
				else if (font_height < height_max_1) Measure_DataSample.Label.Top = (height_max_1 - font_height) / 2;
			}
			if (raw_data_measure_enabled_ && Measure_DataLine.Label != null && Measure_DataLine.Label != null && EnableMeasure_DataLine)
			{
				//font_height = Convert.ToInt32(Measure_DataLine.label.CreateGraphics().MeasureString(Measure_DataLine.label.Text, Measure_DataLine.label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataLine.Label.Text, Measure_DataLine.Label.Font).Height);
				if (top_2 > top_1)
				{
					Measure_DataLine.Label.Top = top_2 + (height_max_2 - font_height) / 2;
				}
				else if (font_height < height_max_1) Measure_DataLine.Label.Top = (height_max_1 - font_height) / 2;
			}
			if (Measure_DataValue.Label != null && Measure_DataValue.Label != null && EnableMeasure_DataValue)
			{
				//font_height = Convert.ToInt32(Measure_DataValue.Label.CreateGraphics().MeasureString(Measure_DataValue.Label.Text, Measure_DataValue.Label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataValue.Label.Text, Measure_DataValue.Label.Font).Height);
				if (font_height < height_max_1) Measure_DataValue.Label.Top = (height_max_1 - font_height) / 2;
			}
			if (raw_data_measure_enabled_ && Measure_DataRaw.Label != null && Measure_DataRaw.Label != null && EnableMeasure_DataRaw)
			{
				//font_height = Convert.ToInt32(Measure_DataRaw.Label.CreateGraphics().MeasureString(Measure_DataRaw.Label.Text, Measure_DataRaw.Label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataRaw.Label.Text, Measure_DataRaw.Label.Font).Height);
				if (top_2 > top_1)
				{
					Measure_DataRaw.Label.Top = top_2 + (height_max_2 - font_height) / 2;
				}
				else if (font_height < height_max_1) Measure_DataRaw.Label.Top = (height_max_1 - font_height) / 2;
			}
			if (Measure_PathRange.Label != null && Measure_PathRange.Label != null && EnableMeasure_PathRange)
			{
				//font_height = Convert.ToInt32(Measure_PathRange.Label.CreateGraphics().MeasureString(Measure_PathRange.Label.Text, Measure_PathRange.Label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_PathRange.Label.Text, Measure_PathRange.Label.Font).Height);
				if (font_height < height_max_1) Measure_PathRange.Label.Top = (height_max_1 - font_height) / 2;
			}

			if (top_2 > top_1) panel_measure.Height = height_max_1 + height_max_2 + top_1 + 5;
			else
			{
				panel_measure.Height = height_max_1 > height_max_2 ? height_max_1 : height_max_2;
				panel_measure.Height += top_1 + 5;
			}
			panel_measure.Width = left_1 > left_2 ? left_1 + 2 : left_2 + 2;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetType(Int32 type)
		{
			switch (type)
			{
				case Constants.CURSOR_HORIZONTAL:
				case Constants.LINE_HORIZONTAL:
					cursor_horizontal_ = true;
					cursor_vertical_ = false;
					type_ = type;
					break;
				case Constants.CURSOR_VERTICAL:
				case Constants.LINE_VERTICAL:
					cursor_horizontal_ = false;
					cursor_vertical_ = true;
					type_ = type;
					break;
				case Constants.CURSOR_2D:
				case Constants.LINE_2D:
				case Constants.CURSOR_SIGNAL:
					cursor_horizontal_ = true;
					cursor_vertical_ = true;
					type_ = type;
					break;
				default:
					cursor_horizontal_ = true;
					cursor_vertical_ = true;
					type_ = Constants.CURSOR_2D;
					break;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void ClearAssociatedCursor_XX()
		{
			associated_cursor_xx_event_.Clear();
			associated_cursor_xx_.Clear();
        }
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void ClearAssociatedCursor_YY()
		{
            associated_cursor_yy_event_.Clear();
            associated_cursor_yy_.Clear();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void ClearAssociatedCursor_YX()
		{
            associated_cursor_yx_event_.Clear();
            associated_cursor_yx_.Clear(); 
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void ClearAssociatedCursor_XY()
		{
            associated_cursor_xy_event_.Clear();
            associated_cursor_yx_.Clear(); 
		}
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void RemoveAssociatedCursor_XX(CCursor cursor, bool event_enabled)
        {
            if (event_enabled) associated_cursor_xx_event_.Remove(cursor);
            else associated_cursor_xx_.Remove(cursor);
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void RemoveAssociatedCursor_YY(CCursor cursor, bool event_enabled)
        {
            if (event_enabled) associated_cursor_yy_event_.Remove(cursor);
            else associated_cursor_yy_.Remove(cursor);
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void RemoveAssociatedCursor_YX(CCursor cursor, bool event_enabled)
        {
            if (event_enabled) associated_cursor_yx_event_.Remove(cursor);
            else associated_cursor_yx_.Remove(cursor);
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void RemoveAssociatedCursor_XY(CCursor cursor, bool event_enabled)
        {
            if (event_enabled) associated_cursor_xy_event_.Remove(cursor);
            else associated_cursor_xy_.Remove(cursor);
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void AddAssociatedCursor_XX(CCursor cursor, bool event_enabled = false)
		{
            Int32 i;
            bool found;
            
			if (cursor != null)
			{
                if (event_enabled)
                {
                    for (found = false, i = 0; !found && i < associated_cursor_xx_event_.Count; found = associated_cursor_xx_event_[i] == cursor, i++) ;
                    if (!found) associated_cursor_xx_event_.Add(cursor);
                }
                else
                {
                    for (found = false, i = 0; !found && i < associated_cursor_xx_.Count; found = associated_cursor_xx_[i] == cursor, i++) ;
                    if (!found) associated_cursor_xx_.Add(cursor);
                }
            }
        }
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void AddAssociatedCursor_YY(CCursor cursor, bool event_enabled = false)
		{
            Int32 i;
            bool found;
            
			if (cursor != null)
            {
                if (event_enabled)
                {
                    for (found = false, i = 0; !found && i < associated_cursor_yy_event_.Count; found = associated_cursor_yy_event_[i] == cursor, i++) ;
                    if (!found) associated_cursor_yy_event_.Add(cursor);
                }
                else
                {
                    for (found = false, i = 0; !found && i < associated_cursor_yy_.Count; found = associated_cursor_yy_[i] == cursor, i++) ;
                    if (!found) associated_cursor_yy_.Add(cursor);
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void AddAssociatedCursor_YX(CCursor cursor, bool event_enabled = false)
		{
            Int32 i;
            bool found; 
			
			if (cursor != null)
			{
                if (event_enabled)
                {
                    for (found = false, i = 0; !found && i < associated_cursor_yx_event_.Count; found = associated_cursor_yx_event_[i] == cursor, i++) ;
                    if (!found) associated_cursor_yx_event_.Add(cursor);
                }
                else
                {
                    for (found = false, i = 0; !found && i < associated_cursor_yx_.Count; found = associated_cursor_yx_[i] == cursor, i++) ;
                    if (!found) associated_cursor_yx_.Add(cursor);
                }
            }
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void AddAssociatedCursor_XY(CCursor cursor, bool event_enabled = false)
		{
			Int32 i;
			bool found;

			if (cursor != null)
			{
				if (event_enabled)
				{
					for (found = false, i = 0; !found && i < associated_cursor_xy_event_.Count; found = associated_cursor_xy_event_[i] == cursor, i++) ;
					if (!found) associated_cursor_xy_event_.Add(cursor);
				}
				else
                {
                    for (found = false, i = 0; !found && i < associated_cursor_xy_.Count; found = associated_cursor_xy_[i] == cursor, i++) ;
                    if (!found) associated_cursor_xy_.Add(cursor);
                }
            }
        }
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 UpdateMeasureDifferenceFunction(Func<Int32> function)
		{
			UpdateMeasureDifference = function;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 UpdateSignalMeasureDifferenceFunction(Func<Int32> function)
		{
			UpdateSignalMeasureDifference = function;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Paint(Graphics graph, Rectangle clip)
		{
			if (Enabled)
			{
				switch (type_)
				{
					case Constants.LINE_HORIZONTAL:
					case Constants.LINE_VERTICAL:
					case Constants.LINE_2D:
						Paint_Line(graph);//, clip);
						break;
					default:
						Paint_Cursor(graph, clip);
						break;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Paint_Cursor(Graphics graph, Rectangle clip)
		{
			bool paint_ellipse = cursor_horizontal_ && cursor_vertical_;

			if (cursor_vertical_)
			{
				pixel_x_ = pixel_x_ <= clip.Left ? clip.Left + 1 : pixel_x_;
				pixel_x_ = pixel_x_ >= clip.Right ? clip.Right - 1 : pixel_x_;
			}
			if (cursor_horizontal_)
			{
				pixel_y_ = pixel_y_ <= clip.Top ? clip.Top + 1 : pixel_y_;
				pixel_y_ = pixel_y_ >= clip.Bottom ? clip.Bottom - 1 : pixel_y_;
			}

			// Vertical Line
			if (cursor_vertical_)
			{
				if (!paint_ellipse)
					graph.DrawLine(new Pen(color_pen_, size_pen_), pixel_x_, clip.Top + 1, pixel_x_, clip.Bottom - 1);
				else
				{
					if (pixel_y_ > clip.Top + r_circle_)
						graph.DrawLine(new Pen(color_pen_, size_pen_), pixel_x_, clip.Top + 1, pixel_x_, pixel_y_ - r_circle_);
					if (pixel_y_ < clip.Bottom - r_circle_)
						graph.DrawLine(new Pen(color_pen_, size_pen_), pixel_x_, pixel_y_ + r_circle_, pixel_x_, clip.Bottom - 1);
				}
			}

			// Horizontal Line
			if (cursor_horizontal_)
			{
				if (!paint_ellipse)
					graph.DrawLine(new Pen(color_pen_, size_pen_), clip.Left + 1, pixel_y_, clip.Right - 1, pixel_y_);
				else
				{
					if (pixel_x_ > clip.Left + r_circle_)
						graph.DrawLine(new Pen(color_pen_, size_pen_), clip.Left + 1, pixel_y_, pixel_x_ - r_circle_, pixel_y_);
					if (pixel_x_ < clip.Right - r_circle_)
						graph.DrawLine(new Pen(color_pen_, size_pen_), pixel_x_ + r_circle_, pixel_y_, clip.Right - 1, pixel_y_);
				}
			}
			if (paint_ellipse)
				graph.DrawEllipse(new Pen(color_pen_, size_pen_), pixel_x_ - r_circle_, pixel_y_ - r_circle_, d_circle_, d_circle_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Paint_Line(Graphics graph)//, Rectangle clip)
		{
			bool paint_ellipse = cursor_horizontal_ && cursor_vertical_;
			StringFormat label_draw_format = new StringFormat();

			// Vertical Line
			if (cursor_vertical_ && x_line_points_ != null && x_line_points_.Length > 1)
			{
				//if (!paint_ellipse)
				graph.DrawLines(new Pen(color_pen_, size_pen_), x_line_points_);
				//else
				//{
				//	if (pixel_y_ > clip.Top + r_circle_)
				//		graph.DrawLine(new Pen(color_pen_, size_pen_), pixel_x_, clip.Top + 1, pixel_x_, pixel_y_ - r_circle_);
				//	if (pixel_y_ < clip.Bottom - r_circle_)
				//		graph.DrawLine(new Pen(color_pen_, size_pen_), pixel_x_, pixel_y_ + r_circle_, pixel_x_, clip.Bottom - 1);
				//}
			}

			// Horizontal Line
			if (cursor_horizontal_ && y_line_points_ != null && y_line_points_.Length > 1)
			{
				//if (!paint_ellipse)
				graph.DrawLines(new Pen(color_pen_, size_pen_), y_line_points_);
				//else
				//{
				//	if (pixel_x_ > clip.Left + r_circle_)
				//		graph.DrawLine(new Pen(color_pen_, size_pen_), clip.Left + 1, pixel_y_, pixel_x_ - r_circle_, pixel_y_);
				//	if (pixel_x_ < clip.Right - r_circle_)
				//		graph.DrawLine(new Pen(color_pen_, size_pen_), pixel_x_ + r_circle_, pixel_y_, clip.Right - 1, pixel_y_);
				//}
			}

			if (paint_ellipse)
				graph.DrawEllipse(new Pen(color_pen_, size_pen_), pixel_x_ - r_circle_, pixel_y_ - r_circle_, d_circle_, d_circle_);

			// Create string to draw.
			//String drawString = "Sample Text";

			//label_width = Convert.ToInt32(TextRenderer.MeasureText(drawString, measure_font_cursor_).Width);
			//label_height = Convert.ToInt32(TextRenderer.MeasureText(drawString, measure_font_cursor_).Height);

			//x_label_position = pixel_x_ + size_pen_ + 1;
			//y_label_position = pixel_y_ - 2 * d_circle_ - size_pen_ - 1;

			//x_label_position = x_label_position + label_width < graph.ClipBounds.Width ? x_label_position : x_label_position - label_width - size_pen_ - 1;
			//y_label_position = y_label_position >= 0 ? y_label_position : pixel_y_ + d_circle_;

			//label_rectangle = new Rectangle(new Point(x_label_position, y_label_position), new Size(label_width, label_height));
			//if (color_pen_ != Color.White) graph.FillRectangle(new SolidBrush(Color.White), label_rectangle);
			//else graph.FillRectangle(new SolidBrush(Color.Black), label_rectangle);
			//graph.TextContrast = 0;
			//graph.TextRenderingHint = TextRenderingHint.ClearTypeGridFit;
			//graph.DrawString(drawString, measure_font_cursor_, new SolidBrush(color_pen_), x_label_position, y_label_position);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool OnMouseMove(Int32 x, Int32 y)
		{
			EventHandler handler;
			bool gui_control_enabled = GUIControlEnabled;
			bool event_enabled = event_enabled_;

			if (cursor_vertical_ && cursor_horizontal_)
			{
				if (horizontal_mouse_click_ && vertical_mouse_click_)
				{
					event_enabled_ = false;
					SetPixelOnPosition(x, y);
					if (track_bar_x_ != null) TrackBar_X_Scroll(track_bar_x_);
					else back_position_.X = position_.X + X_DataMin;
                    if (track_bar_y_ != null) TrackBar_Y_Scroll(track_bar_y_);
					else back_position_.Y = position_.Y + Y_DataMin;
                    if (event_enabled)
					{
						handler = EventUpdateAppPaint;
						if (null != handler) handler(this, EventArgs.Empty);
						else
						{
							handler = EventCursorMove;
							if (null != handler) handler(this, EventArgs.Empty);
						}
						event_enabled_ = event_enabled;
					}
					return true;
				}
				else if (Math.Abs(x - pixel_x_) < canvas_size_point_ && Math.Abs(y - pixel_y_) < canvas_size_point_) return true;
				else return false;
			}
			else if (cursor_vertical_ && !cursor_horizontal_)
			{
				if (vertical_mouse_click_)
				{
					event_enabled_ = false;
					SetPixelOnPosition(x, y);
                    if (track_bar_y_ != null) TrackBar_Y_Scroll(track_bar_y_);
                    else back_position_.Y = position_.Y + Y_DataMin;
                    if (event_enabled)
					{
						handler = EventUpdateAppPaint;
						if (null != handler) handler(this, EventArgs.Empty);
						else
						{
							handler = EventCursorMove;
							if (null != handler) handler(this, EventArgs.Empty);
						}
						event_enabled_ = event_enabled;
					}
					return true;
				}
				else if (Math.Abs(x - pixel_x_) < canvas_size_point_) return true;
				else return false;
			}
			else if (!cursor_vertical_ && cursor_horizontal_)
			{
				if (horizontal_mouse_click_)
				{
					event_enabled_  = false;
					SetPixelOnPosition(x, y);
                    if (track_bar_x_ != null) TrackBar_X_Scroll(track_bar_x_);
                    else back_position_.X = position_.X + X_DataMin;
                    if (event_enabled)
					{
						handler = EventUpdateAppPaint;
						if (null != handler) handler(this, EventArgs.Empty);
						else
						{
							handler = EventCursorMove;
							if (null != handler) handler(this, EventArgs.Empty);
						}
						event_enabled_ = event_enabled;
					}
					return true;
				}
				else if (Math.Abs(y - pixel_y_) < canvas_size_point_) return true;
				else return false;
			}
			else return false;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool OnMouseDown(Int32 x, Int32 y)
		{
			if (cursor_vertical_ && Math.Abs(x - pixel_x_) < canvas_size_point_) vertical_mouse_click_ = true;
			else vertical_mouse_click_ = false;
			if (cursor_horizontal_ && Math.Abs(y - pixel_y_) < canvas_size_point_) horizontal_mouse_click_ = true;
			else horizontal_mouse_click_ = false;
			if (cursor_horizontal_ && cursor_vertical_) return vertical_mouse_click_ && horizontal_mouse_click_;
			else if (cursor_horizontal_ && !cursor_vertical_) return horizontal_mouse_click_;
			else if (!cursor_horizontal_ && cursor_vertical_) return vertical_mouse_click_;
			else return false;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void OnMouseUp()
		{
			horizontal_mouse_click_ = false;
			vertical_mouse_click_ = false;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdatePosition(Int32 position_x = -1, Int32 position_y = -1)
		{
			Point pixel;
			Int32 x, y, x_position, y_position;
			Int32 x_range = X_DataMax - X_DataMin;
			Int32 y_range = Y_DataMax - Y_DataMin;

            if (position_x >= 0 && position_y >= 0)
			{
				pixel = PositionToPixel(new Point(position_x, position_y), true);
                BackupPositionEnabled = false;
                SetPixelOnPosition(pixel.X, pixel.Y);
                BackupPositionEnabled = true;
            }
            else
			{
                x_position = BackPositionPoint.X;
                y_position = BackPositionPoint.Y;
                //x_position = global_position_.X;
                //y_position = global_position_.Y;
                y = y_position - Y_DataMin;
                if (y < 0) y = 0;
                if (y > y_range) y = y_range;
                x = x_position - X_DataMin;
                if (x < 0) x = 0;
                if (x > x_range) x = x_range;
                SetPositionOnPixel(x, y);
                //				SetPositionOnPixel(position_.X, position_.Y);
            }
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdatePosition_X(Int32 position_x = -1)
		{
			Point pixel;

			if (position_x >= 0)
			{
				pixel = PositionToPixel(new Point(position_x, position_.Y), true);
                BackupPositionEnabled = false;
                SetPixelOnPosition(pixel.X, pixel.Y);
                BackupPositionEnabled = true;
            }
			else SetPositionOnPixel(position_.X, position_.Y, true, false);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdatePosition_Y(Int32 position_y = -1)
		{
			Point pixel;

			if (position_y >= 0)
			{
				pixel = PositionToPixel(new Point(position_.X, position_y), true);
                BackupPositionEnabled = false; 
				SetPixelOnPosition(pixel.X, pixel.Y);
                BackupPositionEnabled = true;
            }
			else SetPositionOnPixel(position_.X, position_.Y, false, true);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void BackPosition()
		{
			//back_position_ = position_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void RestorePosition()
		{
			//SetPosition(back_position_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Orthogonal()
		{
		Int32 data_int = position_.X;

			BackupPositionEnabled = false;
			position_.X = position_.Y;
			position_.Y = data_int;

			data_int = back_position_.X;
			back_position_.X = back_position_.Y;
			back_position_.Y = data_int;

			if (PositionToValue != null) position_to_value_ = PositionToValue(position_);

			if (type_ == Constants.CURSOR_HORIZONTAL) type_ = Constants.CURSOR_VERTICAL;
			else if (type_ == Constants.CURSOR_VERTICAL) type_ = Constants.CURSOR_HORIZONTAL;
			else if (type_ == Constants.LINE_HORIZONTAL) type_ = Constants.LINE_VERTICAL;
			else if (type_ == Constants.LINE_VERTICAL) type_ = Constants.LINE_HORIZONTAL;
			orthogonal_ = !orthogonal_;

			switch (type_)
			{
				case Constants.CURSOR_HORIZONTAL:
				case Constants.LINE_HORIZONTAL:
					cursor_horizontal_ = true;
					cursor_vertical_ = false;
					break;
				case Constants.CURSOR_VERTICAL:
				case Constants.LINE_VERTICAL:
					cursor_horizontal_ = false;
					cursor_vertical_ = true;
					break;
			}
			if (track_bar_x_ != null)
			{
				track_bar_x_.ValueChanged -= TrackBar_X_Scroll;
				track_bar_x_.MouseUp -= TrackBar_X_MouseUp;
			}
			if (track_bar_y_ != null)
			{
				track_bar_y_.ValueChanged -= TrackBar_Y_Scroll;
				track_bar_y_.MouseUp -= TrackBar_Y_MouseUp;
			}
			if (track_bar_x_ != null && track_bar_y_ != null)
			{
				data_int = track_bar_x_.Maximum;
				track_bar_x_.Maximum = track_bar_y_.Maximum;
				track_bar_y_.Maximum = data_int;

				data_int = track_bar_x_.Minimum;
				track_bar_x_.Minimum = track_bar_y_.Minimum;
				track_bar_y_.Minimum = data_int;

				data_int = track_bar_x_.Value;
				track_bar_x_.Value = track_bar_y_.Value;
				track_bar_y_.Value = data_int;
			}
			if (track_bar_x_ != null && track_bar_y_ != null)
			{
				track_bar_x_.ValueChanged += new EventHandler(TrackBar_X_Scroll);
				track_bar_x_.MouseUp += new MouseEventHandler(TrackBar_X_MouseUp);
				track_bar_y_.ValueChanged += new EventHandler(TrackBar_Y_Scroll);
				track_bar_y_.MouseUp += new MouseEventHandler(TrackBar_Y_MouseUp);
			}
            BackupPositionEnabled = true;
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void SetColor(Color color)
		{
			color_pen_ = color;
			if (signal_measure_ != null) signal_measure_.SetColor(color);
			if (measure_x_ != null && measure_x_.Label != null) 
				measure_x_.Label.ForeColor = color_pen_;
			if (measure_y_ != null && measure_y_.Label != null) 
				measure_y_.Label.ForeColor = color_pen_;
			if (measure_path_range_ != null && measure_path_range_.Label != null) 
				measure_path_range_.Label.ForeColor = color_pen_;
			if (measure_data_value_ != null && measure_data_value_.Label != null) 
				measure_data_value_.Label.ForeColor = color_pen_;
			if (measure_data_raw_ != null && measure_data_raw_.Label != null) 
				measure_data_raw_.Label.ForeColor = color_pen_;
			if (measure_data_sample_ != null && measure_data_sample_.Label != null) 
				measure_data_sample_.Label.ForeColor = color_pen_;
			if (measure_data_line_ != null && measure_data_line_.Label != null) 
				measure_data_line_.Label.ForeColor = color_pen_;
			if (measure_coordinates_value_ != null && measure_coordinates_value_.Label != null) 
				measure_coordinates_value_.Label.ForeColor = color_pen_;
			if (measure_coordinates_position_ != null && measure_coordinates_position_.Label != null) 
				measure_coordinates_position_.Label.ForeColor = color_pen_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetCursorTypeLine(bool interpolator_line)
		{
			if (!interpolator_line)
			{
				if (type_ == Constants.CURSOR_HORIZONTAL) type_ = Constants.LINE_HORIZONTAL;
				else if (type_ == Constants.CURSOR_VERTICAL) type_ = Constants.LINE_VERTICAL;
				else if (type_ == Constants.CURSOR_2D) type_ = Constants.LINE_2D;
			}
			else
			{
				if (type_ == Constants.LINE_HORIZONTAL) type_ = Constants.CURSOR_HORIZONTAL;
				else if (type_ == Constants.LINE_VERTICAL) type_ = Constants.CURSOR_VERTICAL;
				else if (type_ == Constants.LINE_2D) type_ = Constants.CURSOR_2D;
			}
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void SetMeasureRawLabelSize(Int32 x_data_min, Int32 x_data_max, Int32 y_data_min, Int32 y_data_max)
		{
			if (signal_measure_ != null)
			{
				signal_measure_.SetRangeRaw(x_data_min, x_data_max, y_data_min, y_data_max);
			}
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void UpdateRangeData(Int32 x_data_min, Int32 x_data_max, Int32 y_data_min, Int32 y_data_max)
        {
			x_data_min_ = x_data_min;
			x_data_max_ = x_data_max;
			y_data_min_ = y_data_min;
			y_data_max_ = y_data_max;
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void UpdateRangeAxis(float x_axis_min, float x_axis_max, float y_axis_min, float y_axis_max)
        {
			x_axis_min_ = x_axis_min;
			x_axis_max_ = x_axis_max;
			y_axis_min_ = y_axis_min;
			y_axis_max_ = y_axis_max;
        }

        #endregion Public Methods

        #region Private Methods

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void SetMeasure_DataValue(float data)
		{
			measure_data_value_.Set(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetMeasure_DataRaw(float data)
		{
			measure_data_raw_.Set(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetMeasure_DataSample(float data)
		{
			measure_data_sample_.Set(data); 
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetMeasure_DataLine(float data)
		{
			measure_data_line_.Set(data);
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		private void SetPixelOnPosition(Int32 pixel_x, Int32 pixel_y)
		{
			Point pixel, position;
			Point[] line = null;
			bool event_enabled = event_enabled_;
			EventHandler handler;

            if (PixelToPosition != null)
			{
				position = PixelToPosition(new Point(pixel_x, pixel_y));
				if (PositionToPixel != null)
				{
					//if (id_interpolator_ >= 0)
					{
						if (graph_type_ == Constants.GRAPH_SIGNAL || (position.X >= 0 && position.Y >= 0))
						{
							SetPosition(position);
							pixel = PositionToPixel(position_, true);
							pixel_x_ = pixel.X;
							pixel_y_ = pixel.Y;
							if (type_ == Constants.LINE_2D || type_ == Constants.LINE_HORIZONTAL || type_ == Constants.LINE_VERTICAL)
							{
								if (XYLinePositionToPixel != null && (line = XYLinePositionToPixel(position_.X)) != null)
									x_line_points_ = line;
								if (YXLinePositionToPixel != null && (line = YXLinePositionToPixel(position_.Y)) != null)
									y_line_points_ = line;
							}
							UpdateMaeasure();
						}
					}
				}
				event_enabled_ = false;
				if (track_bar_x_ != null && position_.X >= 0)
					track_bar_x_.Value = position_.X > track_bar_x_.Maximum ? track_bar_x_.Maximum : position_.X;
				if (track_bar_y_ != null && position_.Y >= 0)
					track_bar_y_.Value = position_.Y > track_bar_y_.Maximum ? 0 : track_bar_y_.Maximum - position_.Y;
				if (event_enabled)
				{
					handler = EventUpdateAppPaint;
					if (null != handler) handler(this, EventArgs.Empty);
					else
					{
						handler = EventCursorMove;
						if (null != handler) handler(this, EventArgs.Empty);
					}
					event_enabled_ = event_enabled;
				}
			}
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void SetPositionOnPixel()
		{
			SetPositionOnPixel(position_.X, position_.Y);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetPositionOnPixel_X(Int32 position_x, Int32 max_position_x, bool set_track_position = true)
		{
			if (GUIControlEnabled && position_.X != position_x)
			{
                if (max_position_x < track_bar_x_.Maximum)
                    position_x = (Int32)Math.Truncate((decimal)position_.Y / (decimal)max_position_x) * max_position_x + position_x;
                SetPositionOnPixel(position_x, position_.Y, set_track_position, false);
				SetPosition(new Point(position_x, position_.Y));
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetPositionOnPixel_Y(Int32 position_y, Int32 max_position_y, bool set_track_position = true)
		{
			if (GUIControlEnabled && position_.Y != position_y)
			{
				if (max_position_y < track_bar_y_.Maximum)
					position_y = (Int32)Math.Truncate((decimal)position_.Y / (decimal)max_position_y) * max_position_y + position_y;
				SetPositionOnPixel(position_.X, position_y, false, set_track_position);
				SetPosition(new Point(position_.X, position_y));
			}
		}
        // -----------------------------------------------------------------------------
        /**
			 
		*/
        // -----------------------------------------------------------------------------
        public void SetPositionOnPixel(Int32 position_x, Int32 position_y, bool set_track_position_x = true, bool set_track_position_y = true)
		{
			Point pixel;
			Point[] line = null;
			EventHandler handler;
			bool event_enabled = event_enabled_;

            if (track_bar_x_ != null && track_bar_x_.Maximum > 0 && position_x >= track_bar_x_.Minimum)
                Math.DivRem(position_x, track_bar_x_.Maximum + 1, out position_x);
            if (track_bar_y_ != null && track_bar_y_.Maximum > 0 && position_y >= track_bar_y_.Minimum)
                Math.DivRem(position_y, track_bar_y_.Maximum + 1, out position_y);

            if (PositionToPixel != null)
			{
				pixel = PositionToPixel(new Point(position_x, position_y), true);
				if (pixel.X >= 0 && pixel.Y >= 0)
				{
					SetPosition(new Point(position_x, position_y));
					pixel_x_ = pixel.X;
					pixel_y_ = pixel.Y;
				}
				if (type_ == Constants.LINE_2D || type_ == Constants.LINE_HORIZONTAL || type_ == Constants.LINE_VERTICAL)
				{
					if (XYLinePositionToPixel != null && (line = XYLinePositionToPixel(position_.X)) != null)
						x_line_points_ = line;
					if (YXLinePositionToPixel != null && (line = YXLinePositionToPixel(position_.Y)) != null)
						y_line_points_ = line;
				}
			}
			event_enabled_ = false;
			if (set_track_position_x) SetTrackBarPosition_X(position_.X);
			if (set_track_position_y) SetTrackBarPosition_Y(position_.Y);
			if (event_enabled)
			{
				handler = EventUpdateAppPaint;
				if (null != handler) handler(this, EventArgs.Empty);
				else
				{
					handler = EventCursorMove;
					if (null != handler) handler(this, EventArgs.Empty);
				}
				event_enabled_ = event_enabled;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void SetTrackBarPosition(Point position)
		{
			bool event_enabled = event_enabled_;
			EventHandler handler;

            BackupPositionEnabled = false;            
			event_enabled_ = false;
			if (track_bar_x_ != null && position.X >= 0)
				track_bar_x_.Value = position.X > track_bar_x_.Maximum ? track_bar_x_.Maximum : position.X;
			if (track_bar_y_ != null && position.Y >= 0)
				track_bar_y_.Value = position.Y > track_bar_y_.Maximum ? 0 : track_bar_y_.Maximum - position.Y;
			if (event_enabled)
			{
				handler = EventUpdateAppPaint;
				if (null != handler) handler(this, EventArgs.Empty);
				else
				{
					handler = EventCursorMove;
					if (null != handler) handler(this, EventArgs.Empty);
				}
				event_enabled_ = event_enabled;
			}
            BackupPositionEnabled = true;
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        private void SetTrackBarPosition_X(Int32 position_x)
		{
			{
				if (track_bar_x_ != null && position_x >= 0)
				{
                    BackupPositionEnabled = false;
                    track_bar_x_.Value = position_x > track_bar_x_.Maximum ? track_bar_x_.Maximum : position_x;
                    BackupPositionEnabled = true;
                }
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void SetTrackBarPosition_Y(Int32 position)
		{
			{
				if (track_bar_y_ != null && position >= 0)
					track_bar_y_.Value = position > track_bar_y_.Maximum ? 0 : track_bar_y_.Maximum - position;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void TrackBar_X_Scroll(object sender, EventArgs e = null)
		{
			Point pixel;
			Point[] line = null;
			bool gui_control_enabled = GUIControlEnabled;
			EventHandler handler;
			bool event_enabled;

			if (!GUIControlEnabled || sender == null) return;
			
			GUIControlEnabled = false;
			if (((TrackBar)sender).Orientation == Orientation.Vertical) position_.X = ((TrackBar)sender).Maximum - ((TrackBar)sender).Value;
			else position_.X = ((TrackBar)sender).Value;
			if (BackupPositionEnabled) back_position_.X = position_.X + X_DataMin;

			foreach (CCursor item in associated_cursor_xx_event_) 
				item.SetPositionOnPixel_X(position_.X, track_bar_x_.Maximum - track_bar_x_.Minimum + 1);
            foreach (CCursor item in associated_cursor_xx_)
			{
				event_enabled = item.EventEnabled;
				item.EventEnabled = false;
				item.SetPositionOnPixel_X(position_.X, track_bar_x_.Maximum - track_bar_x_.Minimum + 1);
				item.EventEnabled = event_enabled;
			}
			foreach (CCursor item in associated_cursor_xy_)
			{
				event_enabled = item.EventEnabled;
				item.EventEnabled = false;
				item.SetPositionOnPixel_Y(position_.X, track_bar_x_.Maximum - track_bar_x_.Minimum + 1);
				item.EventEnabled = event_enabled;
			}
			if (PositionToValue != null) position_to_value_ = PositionToValue(position_);

			if (PositionToPixel != null)
			{
				pixel = PositionToPixel(position_, true);
				pixel_x_ = pixel.X;
				pixel_y_ = pixel.Y;
				if (type_ == Constants.LINE_2D || type_ == Constants.LINE_HORIZONTAL || type_ == Constants.LINE_VERTICAL)
				{
					if (XYLinePositionToPixel != null && (line = XYLinePositionToPixel(position_.X)) != null)
						x_line_points_ = line;
					if (YXLinePositionToPixel != null && (line = YXLinePositionToPixel(position_.Y)) != null)
						y_line_points_ = line;
				}
			}

			handler = EventUpdateAppPaint;
			if (event_enabled_ && null != handler) handler(this, EventArgs.Empty);
			//else
			{
				handler = EventCursorMove;
				if (null != handler) handler(this, EventArgs.Empty);
			}
			BackupPositionEnabled = true;
            GUIControlEnabled = gui_control_enabled;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void TrackBar_Y_Scroll(object sender, EventArgs e = null)
		{
			Point pixel;
			Point[] line = null;
			EventHandler handler;
			bool event_enabled;

			bool gui_control_enabled = GUIControlEnabled;

			if (!GUIControlEnabled || sender == null || !EventEnabled) return;

			GUIControlEnabled = false;
			if (((TrackBar)sender).Orientation == Orientation.Vertical) position_.Y = ((TrackBar)sender).Maximum - ((TrackBar)sender).Value;
			else position_.Y = ((TrackBar)sender).Value;
			position_.Y = ((TrackBar)sender).RightToLeft == RightToLeft.Yes ? ((TrackBar)sender).Maximum - position_.Y : position_.Y;
			if (BackupPositionEnabled) back_position_.Y = position_.Y + Y_DataMin;

			foreach (CCursor item in associated_cursor_yy_event_) 
				item.SetPositionOnPixel_Y(position_.Y, track_bar_x_.Maximum - track_bar_x_.Minimum + 1);
            foreach (CCursor item in associated_cursor_yy_)
			{
				event_enabled = item.EventEnabled;
				item.EventEnabled = false;
				item.SetPositionOnPixel_Y(position_.Y, track_bar_y_.Maximum - track_bar_y_.Minimum + 1);
				item.EventEnabled = event_enabled;
			}			
			foreach (CCursor item in associated_cursor_yx_) 
			{
				event_enabled = item.EventEnabled;
				item.EventEnabled = false;
				item.SetPositionOnPixel_X(position_.Y, track_bar_y_.Maximum - track_bar_y_.Minimum + 1);
				item.EventEnabled = event_enabled;
			}

			if (PositionToValue != null) position_to_value_ = PositionToValue(position_);

			if (PositionToPixel != null)
			{
				pixel = PositionToPixel(position_, true);
				pixel_x_ = pixel.X;
				pixel_y_ = pixel.Y;
				if (type_ == Constants.LINE_2D || type_ == Constants.LINE_HORIZONTAL || type_ == Constants.LINE_VERTICAL)
				{
					if (XYLinePositionToPixel != null && (line = XYLinePositionToPixel(position_.X)) != null)
						x_line_points_ = line;
					if (YXLinePositionToPixel != null && (line = YXLinePositionToPixel(position_.Y)) != null)
						y_line_points_ = line;
				}
			}
			handler = EventUpdateAppPaint;
			if (event_enabled_ && null != handler) handler(this, EventArgs.Empty);
			//else
			{
				handler = EventCursorMove;
				if (null != handler) handler(this, EventArgs.Empty);
			}
			BackupPositionEnabled = true;
            GUIControlEnabled = gui_control_enabled;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UpdateMaeasure()
		{
			if (!measurement_cursor_) return;
			measure_data_sample_.Set(position_.Y);
			measure_data_line_.Set(position_.X);

			if (signal_measure_ != null)
			{
				if (orthogonal_data_format_orientation_)
				{
					signal_measure_.SetSampleRaw(position_.Y);
					signal_measure_.SetAmplitudeRaw(position_.X);
				}
				else
				{
					signal_measure_.SetSampleRaw(position_.X);
					signal_measure_.SetAmplitudeRaw(position_.Y);
				}
				if (UpdateSignalMeasureDifference != null) UpdateSignalMeasureDifference();
			}

			if (PositionToValue != null)
			{
				position_to_value_ = PositionToValue(position_);
				if (!position_to_value_.error)
				{
					if (signal_measure_ != null)
					{
						signal_measure_.SetSampleRaw(position_.Y);
						signal_measure_.SetAmplitudeRaw(position_.X);
					}
					measure_x_.Set(position_to_value_.value_x);
					measure_y_.Set(position_to_value_.value_y);
					measure_path_range_.Set(position_to_value_.value_path);
					measure_data_raw_.Set(position_to_value_.data_raw);
					measure_data_value_.Set(position_to_value_.data_value);
					if (measure_coordinates_value_ != null && measure_coordinates_value_.Enabled) 
						measure_coordinates_value_.UpdateValue();
					if (measure_coordinates_position_ != null && measure_coordinates_position_.Enabled) 
						measure_coordinates_position_.UpdateValue();
					if (UpdateMeasureDifference != null) UpdateMeasureDifference();
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void TrackBar_X_MouseUp(object sender, EventArgs e)
		{
			OnMouseUp();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void TrackBar_Y_MouseUp(object sender, EventArgs e)
		{
			OnMouseUp();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void SetPosition(Point position)
		{
			position_ = position;
			//back_position_.X = position_.X + X_DataMin;
   //         back_position_.Y = position_.Y + Y_DataMin;
            //index_sample_ = INTERP.GetSampleIndex(position_.Y, position_.X, id_interpolator_);
            //if (PositionToValue != null) position_to_value_ = PositionToValue(position_);
            UpdateMaeasure();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void SetPosition_Y(Int32 position)
		{
			position_ = new Point(position_.X, position);
            //global_position_.Y = position_.Y + Y_DataMin;
            back_position_.Y = position_.Y + Y_DataMin;
            UpdateMaeasure();
		}

		#endregion Private Methods

		#region Public Event

		public bool event_enabled_ = true;
		public event EventHandler EventCursorMove;
		public event EventHandler EventUpdateAppPaint;

		#endregion Public Event

	}
}
