using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Imaging;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace UTGraph
{
    public class CMeasure
    {
		#region Data Types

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

		public bool enabled_ = false;
		public Label label_ = null;
		public Int32 label_size_max_ = 0;
		public float value_size_max_ = 0;
		public String name_ = "";
		public String unit_ = "";
		public String format_ = "";
		public Int32 decimal_places_ = 0;
		public float value_ = 0;
		public float value_min_ = 0;
		public float value_max_ = 0;
		public float value_range_ = 0;
		//public CMeasure measure_coordinate_1_ = null;
		//public CMeasure measure_coordinate_2_ = null;

		private Font measure_font_ = new Font("Arial", 8, FontStyle.Regular);
		private Font measure_font_cursor_ = new Font("Arial", 8, FontStyle.Regular);

		#endregion Fields

		#region Properties

		public String Name { get => name_; }
		//public Font Font { get => measure_font_; }
		public String Unit { get => unit_; }
		public bool Enabled { get => enabled_; set => enabled_ = value; }
		public Label Label { get => label_; }
		public Int32 DecimalPlaces { get => decimal_places_; }
		public Int32 LabelSizeMax { get => label_size_max_; }
		public float Value { get => value_; }
		public float ValueSizeMax { get => value_size_max_; }

		public String Format { get => format_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CMeasure(String name, String unit, Int32 decimal_places)
        {
			enabled_ = true;
			decimal_places_ = decimal_places;
			format_ = String.Format("N{0}", decimal_places);
			name_ = name;
			unit_ = unit;
			label_ = new Label
			{
				Text = name_ + ": ---" + unit_,
				Font = measure_font_,
				AutoSize = true,
				//AutoEllipsis = true,
				//BorderStyle = BorderStyle.FixedSingle,
				Margin = new Padding(0, 0, 0, 0),
				Padding = new Padding(0, 0, 0, 0),
				TextAlign = ContentAlignment.MiddleLeft,
				Dock = DockStyle.None,
				BackColor = Color.Transparent
			};
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public CMeasure(CMeasure measure_1, CMeasure measure_2)
		//{
		//	if (measure_1 != null && measure_2 != null)
		//	{
		//		measure_coordinate_1_ = measure_1;
		//		measure_coordinate_2_ = measure_2;
		//		enabled_ = true;
		//		label_ = new Label
		//		{
		//			Text = name_ + ": ---" + unit_,
		//			Font = measure_font_,
		//			AutoSize = true,
		//			//BorderStyle = BorderStyle.FixedSingle,
		//			Margin = new Padding(0, 0, 0, 0),
		//			Padding = new Padding(0, 0, 0, 0),
		//			TextAlign = ContentAlignment.MiddleLeft,
		//			Dock = DockStyle.None,
		//			BackColor = Color.Transparent
		//		};
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetDecimalPlaces(Int32 data)
		{
			decimal_places_ = data;
			format_ = String.Format("N{0}", decimal_places_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnit(String data)
		{
			unit_ = data;
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void Set (float value)
        {
			value_ = value;
			LabelString(value_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetRange(float value_min, float value_max)
		{
			Int32 data_int;

			if (value_max < value_min)
			{
				value_min_ = value_max;
				value_max_ = value_min;
			}
			else if (value_max == value_min)
			{
				value_max_ = value_max;
				value_min_ = value_max - 1;
			}
			else
			{
				value_max_ = value_max;
				value_min_ = value_min;
			}
			value_range_ = value_max_ - value_min_;

			LabelString(value_min_);
			label_size_max_ = Convert.ToInt32(TextRenderer.MeasureText(label_.Text, label_.Font).Width);
			LabelString(value_max_);
			data_int = Convert.ToInt32(TextRenderer.MeasureText(label_.Text, label_.Font).Width);
			if (data_int > label_size_max_) label_size_max_ = data_int;
			LabelString(value_);
			//LabelString(value_min_);
			//label_size_max_ = label_.Width;
			//LabelString(value_max_);
			//if (label_.Width > label_size_max_) label_size_max_ = label_.Width;
			//LabelString(value_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetLabelSizeMax()
		{
			Int32 data_int;

			LabelString(value_min_);
			label_size_max_ = Convert.ToInt32(TextRenderer.MeasureText(label_.Text, label_.Font).Width);
			LabelString(value_max_);
			data_int = Convert.ToInt32(TextRenderer.MeasureText(label_.Text, label_.Font).Width);
			if (data_int > label_size_max_)
			{
				label_size_max_ = data_int;
				value_size_max_ = value_max_;
			}
			else value_size_max_ = value_min_;
			LabelString(value_);
			return label_size_max_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public String ValueString()
		{
			return value_.ToString(format_) + " " + unit_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public String ValueString(float value, bool print_name = false)
		{
			if (print_name && name_ != "") return name_ + ": " + value.ToString(format_) + " " + unit_;
			else return value.ToString(format_) + " " + unit_;
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void LabelString(float value)
		{
			if (label_ != null) label_.Text = ValueString(value);
			//{
			//	if (name_ != "")
			//		label_.Text = name_ + ": " + value.ToString(format_) + " " + unit_;
			//	else
			//		label_.Text = value.ToString(format_) + " " + unit_;
			//}
		}

		#endregion Private Methods

	}
}
