using System;
using System.Drawing;
using System.Windows.Forms;

namespace UTGraph
{
    public class CDiffCursor
    {
		#region Data Types

		public struct T_PositionToValue
		{
			public bool error;
			public float value_x;
			public float value_y;
			public float value_path;
			public Int32 sample_index;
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

		private bool enabled_ = true;
		//private Int32 pixel_x_ = 0;
		//private Int32 pixel_y_ = 0;
		//private Point[] x_line_points_ = null;
		//private Point[] y_line_points_ = null;
		private Point position_ = new Point(0, 0);
		//private Point back_position_ = new Point(0, 0);
		private Color color_pen_ = Color.Black;
		private Int32 size_pen_ = 1;
		//private Int32 size_cursor_ = 5;
		//private Int32 d_circle_ = 8;
		//private Int32 r_circle_ = 4;

		//private String unit_x_ = "mm";
		//private String unit_y_ = "mm";
		//private String unit_data_ = "%";

		private CMeasure measure_x_;
		private CMeasure measure_y_;
		private CMeasure measure_path_range_;
		private CMeasure measure_data_value_;
		private CMeasure measure_data_raw_;
		private CMeasure measure_data_sample_;
		private CMeasure measure_data_line_;
		private CMeasure measure_distance_;
		private CMeasureCoordinates measure_coordinates_value_;
		private CMeasureCoordinates measure_coordinates_position_;

		private Font measure_font_ = new Font("Arial", 8, FontStyle.Regular);
		private Font measure_font_cursor_ = new Font("Arial", 8, FontStyle.Regular);
		//private bool orthogonal_ = false;

		//private T_PositionToValue position_to_value_;

		private CCursor cursor_1_ = null;
		private CCursor cursor_2_ = null;

		bool orthogonal_data_format_orientation_ = false;

		private bool raw_data_measure_enabled_ = false;

		#endregion Fields

		#region Properties

		public CMeasure Measure_X { get => measure_x_; }
		public CMeasure Measure_Y { get => measure_y_; }
		public CMeasure Measure_PathRange { get => measure_path_range_; }
		public CMeasure Measure_DataValue { get => measure_data_value_; }
		public CMeasure Measure_DataRaw { get => measure_data_raw_; }
		public CMeasure Measure_DataSample { get => measure_data_sample_; }
		public CMeasure Measure_DataLine { get => measure_data_line_; }
		public CMeasure Measure_Distance { get => measure_distance_; }
		public CMeasureCoordinates Measure_CoordinatesValue { get => measure_coordinates_value_; }
		public CMeasureCoordinates Measure_CoordinatesPosition { get => measure_coordinates_position_; }
		public bool EnableMeasure_X { get => measure_x_.Enabled; set => measure_x_.Enabled = value; }
		public bool EnableMeasure_Y { get => measure_y_.Enabled; set => measure_y_.Enabled = value; }
		public bool EnableMeasure_PathRange { get => measure_path_range_.Enabled; set => measure_path_range_.Enabled = value; }
		public bool EnableMeasure_DataValue { get => measure_data_value_.Enabled;  set => measure_data_value_.Enabled = value; }
		public bool EnableMeasure_DataRaw { get => measure_data_raw_.Enabled; set => measure_data_raw_.Enabled = value; }
		public bool EnableMeasure_DataSample { get => measure_data_sample_.Enabled; set => measure_data_sample_.Enabled = value; }
		public bool EnableMeasure_DataLine { get => measure_data_line_.Enabled; set => measure_data_line_.Enabled = value; }
		public bool EnableMeasure_Distance { get => measure_distance_.Enabled; set => measure_distance_.Enabled = value; }
		public bool EnableMeasure_CoordinatesValue { get => measure_coordinates_value_.Enabled; set => measure_coordinates_value_.Enabled = value; }
		public bool EnableMeasure_CoordinatesPosition { get => measure_coordinates_position_.Enabled; set => measure_coordinates_position_.Enabled = value; }
		public Font FontMeasure_X { set => measure_x_.Label.Font = value; }
		public Font FontMeasure_Y { set => measure_y_.Label.Font = value; }
		public Font FontMeasure_PathRange { get => measure_path_range_.Label.Font;  set => measure_path_range_.Label.Font = value; }
		public Font FontMeasure_DataValue { get => measure_data_value_.Label.Font;  set => measure_data_value_.Label.Font = value; }
		public Font FontMeasure_DataRaw { get => measure_data_raw_.Label.Font; set => measure_data_raw_.Label.Font = value; }
		public Font FontMeasure_DataSample { get => measure_data_sample_.Label.Font; set => measure_data_sample_.Label.Font = value; }
		public Font FontMeasure_DataLine { get => measure_data_line_.Label.Font; set => measure_data_line_.Label.Font = value; }
		public Font FontMeasure_Distance { get => measure_distance_.Label.Font; set => measure_distance_.Label.Font = value; }
		public Font FontMeasure_CoordinatesValue { get => measure_coordinates_value_.Label.Font;  set => measure_coordinates_value_.Label.Font = value; }
		public Font FontMeasure_CoordinatesPosition { get => measure_coordinates_position_.Label.Font; set => measure_coordinates_position_.Label.Font = value; }
		public Color Color { get => color_pen_; }
		public Int32 SizePen { get => size_pen_; set => size_pen_ = value; }
		public Point Position { get => position_; }
		//public Int32 SampleIndex { get => position_to_value_.sample_index; }
		public bool Enabled { get => enabled_; set => enabled_ = value; }
		
		public bool OrthogonalDataFormatOrientation_ { get => orthogonal_data_format_orientation_; set => orthogonal_data_format_orientation_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public CDiffCursor (CCursor cursor_1, CCursor cursor_2)
        {
			cursor_1_ = cursor_1;
			cursor_2_ = cursor_2;

			if (cursor_1_ != null && cursor_2_ != null)
			{
				measure_x_ = new CMeasure(Constants.img_MEASURE_X, cursor_1_.Measure_X.Unit, cursor_1_.Measure_X.DecimalPlaces);
				//measure_x_.Enabled = cursor_1_.EnableMeasure_X && cursor_2_.EnableMeasure_X;

				measure_y_ = new CMeasure(Constants.img_MEASURE_Y, cursor_1_.Measure_Y.Unit, cursor_1_.Measure_Y.DecimalPlaces);
				//measure_y_.Enabled = cursor_1_.EnableMeasure_Y && cursor_2_.EnableMeasure_Y;

				measure_coordinates_value_ = new CMeasureCoordinates(Constants.img_MEASURE_COORDINATES_VALUE, measure_x_, measure_y_);

				measure_path_range_ = new CMeasure("Path", cursor_1_.Measure_PathRange.Unit, cursor_1_.Measure_PathRange.DecimalPlaces);
				//measure_path_range_.Enabled = cursor_1_.EnableMeasure_PathRange && cursor_2_.EnableMeasure_PathRange;

				measure_data_value_ = new CMeasure(Constants.img_MEASURE_DATA_VALUE, cursor_1_.Measure_DataValue.Unit, cursor_1_.Measure_DataValue.DecimalPlaces);
				//measure_data_value_.Enabled = cursor_1_.EnableMeasure_DataValue && cursor_2_.EnableMeasure_DataValue;

				measure_data_raw_ = new CMeasure(Constants.img_MEASURE_DATA_RAW, cursor_1_.Measure_DataRaw.Unit, cursor_1_.Measure_DataRaw.DecimalPlaces);
				//measure_data_raw_.Enabled = cursor_1_.EnableMeasure_DataRaw && cursor_2_.EnableMeasure_DataRaw;

				measure_data_sample_ = new CMeasure("Data Sample", cursor_1_.Measure_DataSample.Unit, cursor_1_.Measure_DataSample.DecimalPlaces);
				//measure_data_sample_.Enabled = cursor_1_.EnableMeasure_DataSample && cursor_2_.EnableMeasure_DataSample;

				measure_data_line_ = new CMeasure("Line", cursor_1_.Measure_DataLine.Unit, cursor_1_.Measure_DataLine.DecimalPlaces);
				//measure_data_line_.Enabled = cursor_1_.EnableMeasure_DataLine && cursor_2_.EnableMeasure_DataLine;

				measure_distance_ = new CMeasure("Distance", cursor_1_.Measure_X.Unit, cursor_1_.Measure_X.DecimalPlaces);
				//measure_distance_.Enabled = cursor_1_.EnableMeasure_Distance && cursor_2_.EnableMeasure_DataLine;

				measure_coordinates_position_ = new CMeasureCoordinates(Constants.img_MEASURE_COORDINATES_RAW, measure_data_sample_, measure_data_line_);
			}

			//measure_coordinates_value_.label = new Label
			//{
			//	Text = "   ",// "(--- " + measure_x_.Unit + ", --- " + measure_y_.Unit,
			//	Font = measure_font_,
			//	AutoSize = true,
			//	//BorderStyle = BorderStyle.FixedSingle,
			//	Margin = new Padding(0, 0, 0, 0),
			//	Padding = new Padding(0, 0, 0, 0),
			//	TextAlign = ContentAlignment.MiddleCenter,
			//	Dock = DockStyle.None,
			//	BackColor = Color.Transparent
			//};
			//measure_coordinates_position_.Enabled = true;
			//measure_coordinates_position_.label = new Label
			//{
			//	Text = "   ",// "(--- " + measure_x_.Unit + ", --- " + measure_y_.Unit,
			//	Font = measure_font_,
			//	AutoSize = true,
			//	//BorderStyle = BorderStyle.FixedSingle,
			//	Margin = new Padding(0, 0, 0, 0),
			//	Padding = new Padding(0, 0, 0, 0),
			//	TextAlign = ContentAlignment.MiddleCenter,
			//	Dock = DockStyle.None,
			//	BackColor = Color.Transparent
			//};
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void RawDataMeasureEnabled(bool data)
		{
			raw_data_measure_enabled_ = data;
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
			if (EnableMeasure_Distance) panel_measure.Controls.Add(Measure_Distance.Label);

			if (Measure_X != null) Measure_X.GetLabelSizeMax();
			if (Measure_Y != null) Measure_Y.GetLabelSizeMax();
			if (Measure_DataSample != null) Measure_DataSample.GetLabelSizeMax();
			if (Measure_DataLine != null) Measure_DataLine.GetLabelSizeMax();
			if (Measure_DataValue != null) Measure_DataValue.GetLabelSizeMax();
			if (Measure_DataRaw != null) Measure_DataRaw.GetLabelSizeMax();
			if (Measure_PathRange != null) Measure_PathRange.GetLabelSizeMax();
			if (Measure_Distance != null) Measure_Distance.GetLabelSizeMax();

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
			if (Measure_Distance != null && Measure_Distance.Label != null && EnableMeasure_Distance)
			{
				Measure_Distance.Label.Left = left_1;
				Measure_Distance.Label.Top = top_1;
				left_1 += Measure_Distance.LabelSizeMax;
				//font_height = Convert.ToInt32(Measure_PathRange.label.CreateGraphics().MeasureString(Measure_PathRange.label.Text, Measure_PathRange.label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_Distance.Label.Text, Measure_Distance.Label.Font).Height);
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
					if (EnableMeasure_DataValue)
					{
						if (EnableMeasure_CoordinatesValue || EnableMeasure_CoordinatesPosition)
						{
							top_2 = top_1 + height_max_1;
							if (!EnableMeasure_CoordinatesPosition) left_2 = Measure_DataValue.Label.Left;
						}
						else left_2 = left_1;
					}
					else if (EnableMeasure_Distance)
					{
						if (EnableMeasure_CoordinatesValue || EnableMeasure_CoordinatesPosition)
						{
							top_2 = top_1 + height_max_1;
							if (!EnableMeasure_CoordinatesPosition) left_2 = Measure_Distance.Label.Left;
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
			if (Measure_Distance.Label != null && Measure_Distance.Label != null && EnableMeasure_Distance)
			{
				//font_height = Convert.ToInt32(Measure_PathRange.Label.CreateGraphics().MeasureString(Measure_PathRange.Label.Text, Measure_PathRange.Label.Font).Height);
				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_Distance.Label.Text, Measure_Distance.Label.Font).Height);
				if (font_height < height_max_1) Measure_Distance.Label.Top = (height_max_1 - font_height) / 2;
			}

			if (top_2 > top_1) panel_measure.Height = height_max_1 + height_max_2 + top_1 + 5;
			else
			{
				panel_measure.Height = height_max_1 > height_max_2 ? height_max_1 : height_max_2;
				panel_measure.Height += top_1 + 5;
			}
			panel_measure.Width = left_1 > left_2 ? left_1 + 2 : left_2 + 2;
		}

		//public void UpdatePanelMeasure(Panel panel_measure)
		//{
		//	Int32 top_1 = 0, top_2 = 0, height_max_1 = 0, height_max_2 = 0, font_height = 0, left_1 = 0, left_2 = 0, font_height_coordinates_value = 0;

		//	if (panel_measure == null) return;

		//	while (panel_measure.Controls.Count > 0) panel_measure.Controls.RemoveAt(0);
		//	if (!Enabled)
		//	{
		//		panel_measure.Height = panel_measure.Width = 0;
		//		return;
		//	}
		//	if (EnableMeasure_CoordinatesValue) panel_measure.Controls.Add(Measure_CoordinatesValue.Label);
		//	if (EnableMeasure_CoordinatesPosition) panel_measure.Controls.Add(Measure_CoordinatesPosition.Label);
		//	if (EnableMeasure_X) panel_measure.Controls.Add(Measure_X.Label);
		//	if (EnableMeasure_Y) panel_measure.Controls.Add(Measure_Y.Label);
		//	if (EnableMeasure_PathRange) panel_measure.Controls.Add(Measure_PathRange.Label);
		//	if (EnableMeasure_DataValue) panel_measure.Controls.Add(Measure_DataValue.Label);
		//	if (EnableMeasure_DataRaw) panel_measure.Controls.Add(Measure_DataRaw.Label);
		//	if (EnableMeasure_DataSample) panel_measure.Controls.Add(Measure_DataSample.Label);
		//	if (EnableMeasure_DataLine) panel_measure.Controls.Add(Measure_DataLine.Label);
		//	if (EnableMeasure_Distance) panel_measure.Controls.Add(Measure_Distance.Label);

		//	if (Measure_X != null) Measure_X.GetLabelSizeMax();
		//	if (Measure_Y != null) Measure_Y.GetLabelSizeMax();
		//	if (Measure_DataSample != null) Measure_DataSample.GetLabelSizeMax();
		//	if (Measure_DataLine != null) Measure_DataLine.GetLabelSizeMax();
		//	if (Measure_DataValue != null) Measure_DataValue.GetLabelSizeMax();
		//	if (Measure_DataRaw != null) Measure_DataRaw.GetLabelSizeMax();
		//	if (Measure_PathRange != null) Measure_PathRange.GetLabelSizeMax();
		//	if (Measure_Distance != null) Measure_Distance.GetLabelSizeMax();

		//	if (Measure_CoordinatesValue.Label != null && EnableMeasure_CoordinatesValue)
		//	{
		//		Measure_CoordinatesValue.Label.Left = left_1;
		//		Measure_CoordinatesValue.Label.Top = top_1;
		//		left_1 += Measure_CoordinatesValue.GetLabelSizeMax();
		//		//font_height_coordinates_value = Convert.ToInt32(Measure_CoordinatesValue.label.CreateGraphics().MeasureString(Measure_CoordinatesValue.label.Text, Measure_CoordinatesValue.label.Font).Height);
		//		font_height_coordinates_value = Convert.ToInt32(TextRenderer.MeasureText(Measure_CoordinatesValue.Label.Text, Measure_CoordinatesValue.Label.Font).Height);
		//		height_max_1 = height_max_1 < font_height_coordinates_value ? font_height_coordinates_value : height_max_1;
		//		EnableMeasure_X = false;
		//		EnableMeasure_Y = false;
		//	}
		//	else
		//	{
		//		if (Measure_X != null && Measure_X.Label != null && EnableMeasure_X)
		//		{
		//			Measure_X.Label.Left = left_1;
		//			Measure_X.Label.Top = top_1;
		//			left_1 += Measure_X.LabelSizeMax;
		//			//font_height = Convert.ToInt32(Measure_X.label.CreateGraphics().MeasureString(Measure_X.label.Text, Measure_X.label.Font).Height);
		//			font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_X.Label.Text, Measure_X.Label.Font).Height);
		//			height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
		//			EnableMeasure_CoordinatesValue = false;
		//		}
		//		if (Measure_Y != null && Measure_Y.Label != null && EnableMeasure_Y)
		//		{
		//			Measure_Y.Label.Left = left_1;
		//			Measure_Y.Label.Top = top_1;
		//			left_1 += Measure_Y.LabelSizeMax;
		//			//font_height = Convert.ToInt32(Measure_Y.label.CreateGraphics().MeasureString(Measure_Y.label.Text, Measure_Y.label.Font).Height);
		//			font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_Y.Label.Text, Measure_Y.Label.Font).Height);
		//			height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
		//			EnableMeasure_CoordinatesValue = false;
		//		}
		//	}
		//	if (Measure_DataValue != null && Measure_DataValue.Label != null && EnableMeasure_DataValue)
		//	{
		//		Measure_DataValue.Label.Left = left_1;
		//		Measure_DataValue.Label.Top = top_1;
		//		left_1 += Measure_DataValue.LabelSizeMax;
		//		//font_height = Convert.ToInt32(Measure_DataValue.label.CreateGraphics().MeasureString(Measure_DataValue.label.Text, Measure_DataValue.label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataValue.Label.Text, Measure_DataValue.Label.Font).Height);
		//		height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
		//	}
		//	if (Measure_PathRange != null && Measure_PathRange.Label != null && EnableMeasure_PathRange)
		//	{
		//		Measure_PathRange.Label.Left = left_1;
		//		Measure_PathRange.Label.Top = top_1;
		//		left_1 += Measure_PathRange.LabelSizeMax;
		//		//font_height = Convert.ToInt32(Measure_PathRange.label.CreateGraphics().MeasureString(Measure_PathRange.label.Text, Measure_PathRange.label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_PathRange.Label.Text, Measure_PathRange.Label.Font).Height);
		//		height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
		//	}
		//	if (Measure_Distance != null && Measure_Distance.Label != null && EnableMeasure_Distance)
		//	{
		//		Measure_Distance.Label.Left = left_1;
		//		Measure_Distance.Label.Top = top_1;
		//		left_1 += Measure_Distance.LabelSizeMax;
		//		//font_height = Convert.ToInt32(Measure_PathRange.label.CreateGraphics().MeasureString(Measure_PathRange.label.Text, Measure_PathRange.label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_Distance.Label.Text, Measure_Distance.Label.Font).Height);
		//		height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
		//	}

		//	if (raw_data_measure_enabled_)
		//	{
		//		if (Measure_CoordinatesPosition != null && EnableMeasure_CoordinatesPosition)
		//		{
		//			if (EnableMeasure_CoordinatesValue)
		//			{
		//				top_2 = top_1 + font_height_coordinates_value;
		//				left_2 = 0;
		//			}
		//			else left_1 = left_2;
		//			Measure_CoordinatesPosition.Label.Left = left_2;
		//			Measure_CoordinatesPosition.Label.Top = top_2;
		//			left_2 += Measure_CoordinatesPosition.GetLabelSizeMax();
		//			//font_height = Convert.ToInt32(Measure_CoordinatesPosition.label.CreateGraphics().MeasureString(Measure_CoordinatesPosition.label.Text, Measure_CoordinatesPosition.label.Font).Height);
		//			font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_CoordinatesPosition.Label.Text, Measure_CoordinatesPosition.Label.Font).Height);
		//			height_max_2 = height_max_2 < font_height ? font_height : height_max_2;
		//			EnableMeasure_DataSample = false;
		//			EnableMeasure_DataLine = false;
		//			if (!EnableMeasure_CoordinatesValue) left_1 = left_2;
		//		}
		//		else
		//		{
		//			if (Measure_DataSample != null && Measure_DataSample.Label != null && EnableMeasure_DataSample)
		//			{
		//				Measure_DataSample.Label.Left = left_2;
		//				Measure_DataSample.Label.Top = top_2;
		//				left_2 += Measure_DataSample.LabelSizeMax;
		//				//font_height = Convert.ToInt32(Measure_DataSample.label.CreateGraphics().MeasureString(Measure_DataSample.label.Text, Measure_DataSample.label.Font).Height);
		//				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataSample.Label.Text, Measure_DataSample.Label.Font).Height);
		//				height_max_2 = height_max_2 < font_height ? font_height : height_max_2;
		//				EnableMeasure_CoordinatesPosition = false;
		//			}
		//			if (Measure_DataLine != null && Measure_DataLine.Label != null && EnableMeasure_DataLine)
		//			{
		//				Measure_DataLine.Label.Left = left_2;
		//				Measure_DataLine.Label.Top = top_2;
		//				left_2 += Measure_DataLine.LabelSizeMax;
		//				//font_height = Convert.ToInt32(Measure_DataLine.label.CreateGraphics().MeasureString(Measure_DataLine.label.Text, Measure_DataLine.label.Font).Height);
		//				font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataLine.Label.Text, Measure_DataLine.Label.Font).Height);
		//				height_max_2 = height_max_2 < font_height ? font_height : height_max_2;
		//				EnableMeasure_CoordinatesPosition = false;
		//			}
		//		}
		//		if (Measure_DataRaw != null && Measure_DataRaw.Label != null && EnableMeasure_DataRaw)
		//		{
		//			if (EnableMeasure_DataValue)
		//			{
		//				if (EnableMeasure_CoordinatesValue || EnableMeasure_CoordinatesPosition)
		//				{
		//					top_2 = top_1 + height_max_1;
		//					if (!EnableMeasure_CoordinatesPosition) left_2 = Measure_DataValue.Label.Left;
		//				}
		//				else left_2 = left_1;
		//			}
		//			else if (EnableMeasure_Distance)
		//			{
		//				if (EnableMeasure_CoordinatesValue || EnableMeasure_CoordinatesPosition)
		//				{
		//					top_2 = top_1 + height_max_1;
		//					if (!EnableMeasure_CoordinatesPosition) left_2 = Measure_Distance.Label.Left;
		//				}
		//				else left_2 = left_1;
		//			}
		//			else left_2 = left_1;
		//			Measure_DataRaw.Label.Left = left_2;
		//			Measure_DataRaw.Label.Top = top_2;
		//			left_2 += Measure_DataRaw.LabelSizeMax;
		//			if (top_1 == top_2) left_1 = left_2;
		//			//font_height = Convert.ToInt32(Measure_DataRaw.label.CreateGraphics().MeasureString(Measure_DataRaw.label.Text, Measure_DataRaw.label.Font).Height);
		//			font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataRaw.Label.Text, Measure_DataRaw.Label.Font).Height);
		//			height_max_2 = height_max_2 < font_height ? font_height : height_max_2;
		//		}
		//	}

		//	if (Measure_CoordinatesValue != null && Measure_CoordinatesValue.Label != null && EnableMeasure_CoordinatesValue)
		//	{
		//		//font_height = Convert.ToInt32(Measure_CoordinatesValue.label.CreateGraphics().MeasureString(Measure_CoordinatesValue.label.Text, Measure_CoordinatesValue.label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_CoordinatesValue.Label.Text, Measure_CoordinatesValue.Label.Font).Height);
		//		if (font_height < height_max_1) Measure_CoordinatesValue.Label.Top = (height_max_1 - font_height) / 2;
		//	}
		//	if (Measure_X != null && Measure_X.Label != null && EnableMeasure_X)
		//	{
		//		//font_height = Convert.ToInt32(Measure_X.label.CreateGraphics().MeasureString(Measure_X.label.Text, Measure_X.label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_X.Label.Text, Measure_X.Label.Font).Height);
		//		if (font_height < height_max_1) Measure_X.Label.Top = (height_max_1 - font_height) / 2;
		//	}
		//	if (Measure_Y != null && Measure_Y.Label != null && EnableMeasure_Y)
		//	{
		//		//font_height = Convert.ToInt32(Measure_Y.label.CreateGraphics().MeasureString(Measure_Y.label.Text, Measure_Y.label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_Y.Label.Text, Measure_Y.Label.Font).Height);
		//		if (font_height < height_max_1) Measure_Y.Label.Top = (height_max_1 - font_height) / 2;
		//	}
		//	if (raw_data_measure_enabled_ && Measure_CoordinatesPosition != null && EnableMeasure_CoordinatesPosition)
		//	{
		//		//font_height = Convert.ToInt32(Measure_CoordinatesPosition.label.CreateGraphics().MeasureString(Measure_CoordinatesPosition.label.Text, Measure_CoordinatesPosition.label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_CoordinatesPosition.Label.Text, Measure_CoordinatesPosition.Label.Font).Height);
		//		if (top_2 > top_1)
		//		{
		//			Measure_CoordinatesPosition.Label.Top = top_2 + (height_max_2 - font_height) / 2;
		//		}
		//		else if (font_height < height_max_1) Measure_CoordinatesPosition.Label.Top = (height_max_1 - font_height) / 2;
		//	}
		//	if (raw_data_measure_enabled_ && Measure_DataSample.Label != null && Measure_DataSample.Label != null && EnableMeasure_DataSample)
		//	{
		//		//font_height = Convert.ToInt32(Measure_DataSample.label.CreateGraphics().MeasureString(Measure_DataSample.label.Text, Measure_DataSample.label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataSample.Label.Text, Measure_DataSample.Label.Font).Height);
		//		if (top_2 > top_1)
		//		{
		//			Measure_DataSample.Label.Top = top_2 + (height_max_2 - font_height) / 2;
		//		}
		//		else if (font_height < height_max_1) Measure_DataSample.Label.Top = (height_max_1 - font_height) / 2;
		//	}
		//	if (raw_data_measure_enabled_ && Measure_DataLine.Label != null && Measure_DataLine.Label != null && EnableMeasure_DataLine)
		//	{
		//		//font_height = Convert.ToInt32(Measure_DataLine.label.CreateGraphics().MeasureString(Measure_DataLine.label.Text, Measure_DataLine.label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataLine.Label.Text, Measure_DataLine.Label.Font).Height);
		//		if (top_2 > top_1)
		//		{
		//			Measure_DataLine.Label.Top = top_2 + (height_max_2 - font_height) / 2;
		//		}
		//		else if (font_height < height_max_1) Measure_DataLine.Label.Top = (height_max_1 - font_height) / 2;
		//	}
		//	if (Measure_DataValue.Label != null && Measure_DataValue.Label != null && EnableMeasure_DataValue)
		//	{
		//		//font_height = Convert.ToInt32(Measure_DataValue.Label.CreateGraphics().MeasureString(Measure_DataValue.Label.Text, Measure_DataValue.Label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataValue.Label.Text, Measure_DataValue.Label.Font).Height);
		//		if (font_height < height_max_1) Measure_DataValue.Label.Top = (height_max_1 - font_height) / 2;
		//	}
		//	if (raw_data_measure_enabled_ && Measure_DataRaw.Label != null && Measure_DataRaw.Label != null && EnableMeasure_DataRaw)
		//	{
		//		//font_height = Convert.ToInt32(Measure_DataRaw.Label.CreateGraphics().MeasureString(Measure_DataRaw.Label.Text, Measure_DataRaw.Label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_DataRaw.Label.Text, Measure_DataRaw.Label.Font).Height);
		//		if (top_2 > top_1)
		//		{
		//			Measure_DataRaw.Label.Top = top_2 + (height_max_2 - font_height) / 2;
		//		}
		//		else if (font_height < height_max_1) Measure_DataRaw.Label.Top = (height_max_1 - font_height) / 2;
		//	}
		//	if (Measure_PathRange.Label != null && Measure_PathRange.Label != null && EnableMeasure_PathRange)
		//	{
		//		//font_height = Convert.ToInt32(Measure_PathRange.Label.CreateGraphics().MeasureString(Measure_PathRange.Label.Text, Measure_PathRange.Label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_PathRange.Label.Text, Measure_PathRange.Label.Font).Height);
		//		if (font_height < height_max_1) Measure_PathRange.Label.Top = (height_max_1 - font_height) / 2;
		//	}
		//	if (Measure_Distance.Label != null && Measure_Distance.Label != null && EnableMeasure_Distance)
		//	{
		//		//font_height = Convert.ToInt32(Measure_PathRange.Label.CreateGraphics().MeasureString(Measure_PathRange.Label.Text, Measure_PathRange.Label.Font).Height);
		//		font_height = Convert.ToInt32(TextRenderer.MeasureText(Measure_Distance.Label.Text, Measure_Distance.Label.Font).Height);
		//		if (font_height < height_max_1) Measure_Distance.Label.Top = (height_max_1 - font_height) / 2;
		//	}

		//	if (top_2 > top_1) panel_measure.Height = height_max_1 + height_max_2 + top_1 + 5;
		//	else
		//	{
		//		panel_measure.Height = height_max_1 > height_max_2 ? height_max_1 : height_max_2;
		//		panel_measure.Height += top_1 + 5;
		//	}
		//	panel_measure.Width = left_1 > left_2 ? left_1 + 2 : left_2 + 2;
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Paint(Graphics graph, Rectangle clip)
		{
			if (Enabled) Paint_Cursor(graph, clip);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Paint_Cursor(Graphics graph, Rectangle clip)
		{
			if (measure_distance_.Enabled && (cursor_1_ != null && cursor_2_ != null))
			{
				graph.DrawLine(new Pen(color_pen_, size_pen_), cursor_1_.Pixel_X, cursor_1_.Pixel_Y, cursor_2_.Pixel_X, cursor_2_.Pixel_Y);
				if (!cursor_1_.Enabled) 
					graph.DrawEllipse(new Pen(color_pen_, size_pen_), 
						cursor_1_.Pixel_X - cursor_1_.CircleRadius, cursor_1_.Pixel_Y - cursor_1_.CircleRadius, 
						cursor_1_.CircleDiameter, cursor_1_.CircleDiameter);
				if (!cursor_2_.Enabled)
					graph.DrawEllipse(new Pen(color_pen_, size_pen_),
						cursor_2_.Pixel_X - cursor_2_.CircleRadius, cursor_2_.Pixel_Y - cursor_2_.CircleRadius,
						cursor_2_.CircleDiameter, cursor_1_.CircleDiameter);
			}

		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetColor(Color color)
		{
			color_pen_ = color;
			if (measure_x_.Label != null) measure_x_.Label.ForeColor = color_pen_;
			if (measure_y_.Label != null) measure_y_.Label.ForeColor = color_pen_;
			if (measure_path_range_.Label != null) measure_path_range_.Label.ForeColor = color_pen_;
			if (measure_data_value_.Label != null) measure_data_value_.Label.ForeColor = color_pen_;
			if (measure_data_raw_.Label != null) measure_data_raw_.Label.ForeColor = color_pen_;
			if (measure_data_sample_.Label != null) measure_data_sample_.Label.ForeColor = color_pen_;
			if (measure_data_line_.Label != null) measure_data_line_.Label.ForeColor = color_pen_;
			if (measure_distance_.Label != null) measure_distance_.Label.ForeColor = color_pen_;
			if (measure_coordinates_value_.Label != null) measure_coordinates_value_.Label.ForeColor = color_pen_;
			if (measure_coordinates_position_.Label != null) measure_coordinates_position_.Label.ForeColor = color_pen_;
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
			//LabelMeasure_DataValue(measure_data_value_.value);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetMeasure_DataRaw(float data)
		{
			measure_data_raw_.Set(data);
			//LabelMeasure_DataRaw(measure_data_raw_.value);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetMeasure_DataSample(float data)
		{
			measure_data_sample_.Set(data);
			//LabelMeasure_DataSample(measure_data_sample_.value);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetMeasure_DataLine(float data)
		{
			measure_data_line_.Set(data);
			//LabelMeasure_DataLine(measure_data_line_.value);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateMeasure()
		{
			float abs_x, abs_y;
			if (cursor_1_ != null && cursor_2_ != null)
			{
				abs_x = Math.Abs(cursor_1_.Measure_X.Value - cursor_2_.Measure_X.Value);
				abs_y = Math.Abs(cursor_1_.Measure_Y.Value - cursor_2_.Measure_Y.Value);
				measure_data_sample_.Set(Math.Abs(cursor_1_.Measure_DataSample.Value - cursor_2_.Measure_DataSample.Value));
				measure_data_line_.Set(Math.Abs(cursor_1_.Measure_DataLine.Value - cursor_2_.Measure_DataLine.Value));
				measure_x_.Set(abs_x);
				measure_y_.Set(abs_y);
				measure_path_range_.Set(Math.Abs(cursor_1_.Measure_PathRange.Value - cursor_2_.Measure_PathRange.Value));
				measure_data_raw_.Set(Math.Abs(cursor_1_.Measure_DataRaw.Value - cursor_2_.Measure_DataRaw.Value));
				measure_data_value_.Set(Math.Abs(cursor_1_.Measure_DataValue.Value - cursor_2_.Measure_DataValue.Value));
				measure_distance_.Set((float)Math.Sqrt(Math.Pow(abs_x, 2) + Math.Pow(abs_y, 2)));
				if (measure_coordinates_value_.Enabled) measure_coordinates_value_.UpdateValue();
				if (measure_coordinates_position_.Enabled) measure_coordinates_position_.UpdateValue();
			}
		}

		#endregion Private Methods

	}
}
