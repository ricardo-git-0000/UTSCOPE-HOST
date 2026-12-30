using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Imaging;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using static UTGraph.CGraph_BScan;

namespace UTGraph
{
    public class CGate
    {
		#region Data Types

		public struct T_HWGate
		{
			public String name;
			public Int32 id_gate;
			public bool enabled;
			public Point start_gate;
			public float start_gate_mm;
			public float start_gate_us;
			public Point end_gate;
			public float end_gate_mm;
			public float end_gate_us;
			public Int32 width;

			public bool alarm;
			public Int16 peak;
			public Int16 position;

			public Int32 id_line;
			public Int32 id_circle;
		}

		public struct T_SWGate
		{
			public String name;
			public Int32 id_gate;
			public bool enabled;
			public Point start_gate;
			public float start_gate_mm;
			public float start_gate_us;
			public Point end_gate;
			public float end_gate_mm;
			public float end_gate_us;
			public Int32 width;

			public bool alarm;
			public float peak;
			public float position;

			public Int32 id_line;
			public Int32[] id_circle;
		}
		public struct T_AngularImagePositionToValue
		{
			public bool error;
			public float value_x;
			public float value_y;
			public float value_path;
			public Int32 sample_index;
		}

		public struct T_SquareImagePositionToValue
		{
			public bool error;
			public float value_x;
			public float value_y;
			public Int32 sample_index;
		}

		public struct T_SignalPositionToValue
		{
			public bool error;
			public float value_x;
			public float value_y;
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

		#endregion Data Types

		#region Fields

		public Int32 id_ = -1;
		public bool enabled_ = false;
		public Panel panel_ = null;
		public Panel panel_value_ = null;
		public Label label_name_ = null;
		public Label label_value_ = null;
		public Int32 label_width_max_ = 0;
		public Int32 label_height_max_ = 0;
		public float peak_value_size_max_ = 0;
		public float position_value_size_max_ = 0;
		public String name_ = "";
		public String unit_peak_ = "";
		public String unit_position_ = "";
		public String format_peak_ = "";
		public String format_position_ = "";
		public Int32 decimal_places_peak_ = 0;
		public Int32 decimal_places_position_ = 0;
		public float peak_value_ = 0;
		public float position_value_ = 0;
		public bool alarm_ = false;
		public float peak_min_ = 0;
		public float peak_max_ = 0;
		public float position_min_ = 0;
		public float position_max_ = 0;
		public float peak_range_ = 0;
		public float position_range_ = 0;

		private Font measure_font_ = new Font("Arial", 8, FontStyle.Regular);
		private Font measure_font_cursor_ = new Font("Arial", 8, FontStyle.Regular);

		public Color color_ = Color.Black;
		//public Int32 pen_width_ = 1;

		#endregion Fields

		#region Properties

		public String Name { get => name_; }
		//public Font Font { get => measure_font_; }
		public String UnitPeak { get => unit_peak_; set => unit_peak_ = value; }
		public String UnitPosition { get => unit_position_; set => unit_position_ = value; }
		public bool Enabled { get => enabled_; set => enabled_ = value; }
		public Label Label { get => label_value_; }
		public Panel Panel { get => panel_; }
		public Panel PanelValue { get => panel_value_; }
		public Int32 DecimalPlacesPeak { get => decimal_places_peak_; }
		public Int32 DecimalPlacesPosition { get => decimal_places_position_; }
		public Int32 LabelWidthMax { get => label_width_max_; }

		public Int32 LabelHeighthMax { get => label_height_max_; }
		public float PeakValue { get => peak_value_; }
		public float PositionValue { get => position_value_; }
		public float PeakValueSizeMax { get => peak_value_size_max_; }
		public float PositionValueSizeMax { get => position_value_size_max_; }

		public String Format { get => format_peak_; }
		public Color ColorGate { get => color_; }
		//public Int32 PenWidth { get => pen_width_; set => pen_width_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CGate(Int32 id_gate, String unit_peak, Int32 decimal_places_peak, String unit_position, Int32 decimal_places_position, Color color, Int32 pen_width)
        {
			id_ = id_gate;
			Create(String.Format("G{0}", id_gate), unit_peak, decimal_places_peak, unit_position, decimal_places_position, color, pen_width);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CGate(String name, String unit_peak, Int32 decimal_places_peak, String unit_position, Int32 decimal_places_position, Color color, Int32 pen_width)
		{
			Create(name, unit_peak, decimal_places_peak, unit_position, decimal_places_position, color, pen_width);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Config(String unit_peak, Int32 decimal_places_peak, String unit_position, Int32 decimal_places_position, Color color, Int32 pen_width)
		{
			color_ = color;
			//pen_width_ = pen_width;
			UnitPeak = unit_peak;
			UnitPosition = unit_position;
			SetDecimalPlacesPeak(decimal_places_peak);
			SetDecimalPlacesPosition(decimal_places_position);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Create(String name, String unit_peak, Int32 decimal_places_peak, String unit_position, Int32 decimal_places_position, Color color, Int32 pen_width)
		{
			enabled_ = true;
			name_ = name;
			color_ = color;
			//pen_width_ = pen_width;
			SetDecimalPlacesPeak(decimal_places_peak);
			SetDecimalPlacesPosition(decimal_places_position);
			UnitPeak = unit_peak;
			UnitPosition = unit_position;
			panel_ = new Panel { Name = "panel_", BorderStyle = BorderStyle.Fixed3D };// BackColor = SystemColors.Control, };
			label_name_ = new Label
			{
				Text = name_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				AutoSize = false,
				//AutoEllipsis = true,
				BorderStyle = BorderStyle.None,
				Margin = new Padding(0, 0, 0, 0),
				Padding = new Padding(3, 1, 3, 3),
				TextAlign = ContentAlignment.MiddleCenter,
				Dock = DockStyle.Left,
				BackColor = Color.Transparent,
				//Location = new Point(2, 2),
			};
			label_name_.Width = Convert.ToInt32(TextRenderer.MeasureText(label_name_.Text, label_name_.Font).Width) + label_name_.Padding.Horizontal;

			panel_value_ = new Panel { Name = "panel_value_", BorderStyle = BorderStyle.Fixed3D, Dock = DockStyle.Left, };
			panel_.Controls.Add(panel_value_);
			panel_.Controls.Add(label_name_);

			label_value_ = new Label
			{
				Text = name_ + ": --- " + unit_position_ + " (--- " + unit_peak_ + ")",
				Font = measure_font_,
				AutoSize = false,
				//AutoEllipsis = true,
				BorderStyle = BorderStyle.None,
				Margin = new Padding(0, 0, 0, 0),
				Padding = new Padding(3, 1, 3, 3),
				TextAlign = ContentAlignment.MiddleCenter,
				Dock = DockStyle.None,
				BackColor = Color.White,
				Location = new Point(2, 2),
			};
			panel_value_.Controls.Add(label_value_);
			GetLabelSizeMax();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetEnabled(bool data)
		{
			enabled_ = data;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Font(Font data)
		{
			panel_.Font = data;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 Height()
		{
			return panel_.Height;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetColor(Color color)
		{
			color_ = color;
			panel_value_.BackColor = color;
			label_name_.ForeColor = color;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetDecimalPlacesPeak(Int32 data)
		{
			decimal_places_peak_ = data;
			format_peak_ = String.Format("N{0}", decimal_places_peak_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetDecimalPlacesPosition(Int32 data)
		{
			decimal_places_position_ = data;
			format_position_ = String.Format("N{0}", decimal_places_position_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Set (float peak, float position, bool alarm)
        {
			peak_value_ = peak;
			position_value_ = position;
			alarm_ = alarm;
			LabelString(peak_value_, position_value_, alarm_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetRange(float peak_min, float peak_max, float position_min, float position_max)
		{
			if (peak_max < peak_min)
			{
				peak_min_ = peak_max;
				peak_max_ = peak_min;
			}
			else if (peak_max == peak_min)
			{
				peak_max_ = peak_max;
				peak_min_ = peak_max - 1;
			}
			else
			{
				peak_max_ = peak_max;
				peak_min_ = peak_min;
			}
			peak_range_ = peak_max_ - peak_min_;

			if (position_max < position_min)
			{
				position_min_ = position_max;
				position_max_ = position_min;
			}
			else if (position_max == position_min)
			{
				position_max_ = position_max;
				position_min_ = position_max - 1;
			}
			else
			{
				position_max_ = position_max;
				position_min_ = position_min;
			}
			position_range_ = position_max_ - position_min_;
			GetLabelSizeMax();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetLabelSizeMax()
		{
			Int32 width, height;

			label_width_max_ = Convert.ToInt32(TextRenderer.MeasureText(ValueString(peak_min_, position_min_, true), label_value_.Font).Width);
			label_height_max_ = Convert.ToInt32(TextRenderer.MeasureText(ValueString(peak_min_, position_min_, true), label_value_.Font).Height);
			peak_value_size_max_ = peak_min_;
			position_value_size_max_ = position_min_;

			if ((width = Convert.ToInt32(TextRenderer.MeasureText(ValueString(peak_min_, position_max_, true), label_value_.Font).Width)) > label_width_max_)
			{
				label_width_max_ = width;
				peak_value_size_max_ = peak_min_;
				position_value_size_max_ = position_max_;
			}
			if ((height = Convert.ToInt32(TextRenderer.MeasureText(ValueString(peak_min_, position_max_, true), label_value_.Font).Height)) > label_height_max_) label_height_max_ = height;

			if ((width = Convert.ToInt32(TextRenderer.MeasureText(ValueString(peak_max_, position_min_, true), label_value_.Font).Width)) > label_width_max_)
			{
				label_width_max_ = width;
				peak_value_size_max_ = peak_min_;
				position_value_size_max_ = position_max_;
			}
			if ((height = Convert.ToInt32(TextRenderer.MeasureText(ValueString(peak_min_, position_min_, true), label_value_.Font).Height)) > label_height_max_) label_height_max_ = height;

			if ((width = Convert.ToInt32(TextRenderer.MeasureText(ValueString(peak_max_, position_max_, true), label_value_.Font).Width)) > label_width_max_)
			{
				label_width_max_ = width;
				peak_value_size_max_ = peak_min_;
				position_value_size_max_ = position_max_;
			}
			if ((height = Convert.ToInt32(TextRenderer.MeasureText(ValueString(peak_max_, position_max_, true), label_value_.Font).Height)) > label_height_max_) label_height_max_ = height;

			//label_value_.Width = label_width_max_;
			//label_value_.Height = label_height_max_;
			label_width_max_ += 35 + label_value_.Padding.Horizontal;
			label_height_max_ += label_value_.Padding.Vertical;
			panel_value_.Width = label_width_max_;// label_value_.Width + 18;
			panel_.Height = label_height_max_ + 12;
			panel_.Width = panel_value_.Width + label_name_.Width;
			label_value_.Width = panel_value_.Width - 10;// - 18;
			label_value_.Height = panel_value_.Height - 8;// - 28;

			LabelString(peak_value_, position_value_, alarm_);
			return label_width_max_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public String ValueString()
		{
			String peak_str = decimal_places_peak_ > 0 ? peak_value_.ToString(format_peak_) : Math.Round(peak_value_).ToString();
			String position_str = decimal_places_position_ > 0 ? position_value_.ToString(format_position_) : Math.Round(position_value_).ToString();

			return position_str + " " + unit_position_ + " (" + peak_str + " " + unit_peak_ + ")";
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public String ValueString(float peak, float position, bool alarm, bool print_name = false)
		{
			String peak_str, position_str;

			if (alarm)
			{
				peak_str = decimal_places_peak_ > 0 ? peak_value_.ToString(format_peak_) : Math.Round(peak_value_).ToString();
				position_str = decimal_places_position_ > 0 ? position_value_.ToString(format_position_) : Math.Round(position_value_).ToString();
				if (print_name && name_ != "") return name_ + ": " + position_str + " " + unit_position_ + " (" + peak_str + " " + unit_peak_ + ")";
				else return position_str + " " + unit_position_ + " (" + peak_str + " " + unit_peak_ + ")";
			}
			else
			{
				if (print_name && name_ != "") return name_ + ": --- " + unit_position_ + " (--- " + unit_peak_ + ")";
				else return "--- " + unit_position_ + " (--- " + unit_peak_ + ")";
			}
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void LabelString(float peak, float position, bool alarm)
		{
			if (label_value_ != null) label_value_.Text = ValueString(peak, position, alarm);
		}

		#endregion Private Methods

	}
}
