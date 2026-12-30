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
    public class CMeasureCoordinates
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
		public String name_ = "";
		public CMeasure measure_coordinate_1_ = null;
		public CMeasure measure_coordinate_2_ = null;

		private Font measure_font_ = new Font("Arial", 8, FontStyle.Regular);
		private Font measure_font_cursor_ = new Font("Arial", 8, FontStyle.Regular);

		#endregion Fields

		#region Properties

		public String Name { get => name_; }
		public bool Enabled { get => enabled_; set => enabled_ = value; }
		public Label Label { get => label_; }
		public Int32 LabelSizeMax { get => label_size_max_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CMeasureCoordinates(String name, CMeasure measure_1, CMeasure measure_2)
		{
			if (measure_1 != null && measure_2 != null)
			{
				name_ = name;
				measure_coordinate_1_ = measure_1;
				measure_coordinate_2_ = measure_2;
				enabled_ = true;
				label_ = new Label
				{
					//Text = name_ + ": ---" + unit_,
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
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetLabelSizeMax()
		{
			label_size_max_ = 0;
			if (measure_coordinate_1_ != null && measure_coordinate_2_ != null)
			{
				LabelString(measure_coordinate_1_.ValueSizeMax, measure_coordinate_2_.ValueSizeMax);
				label_size_max_ = Convert.ToInt32(TextRenderer.MeasureText(label_.Text, label_.Font).Width);
				UpdateValue();
			}
			return label_size_max_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue(bool print_name = false)
		{
			if (label_ != null)
			{
				if (print_name && name_ != "")
					label_.Text = name_ + ": (" + measure_coordinate_1_.ValueString() + " / " + measure_coordinate_2_.ValueString() + ")";
				else
					label_.Text = "(" + measure_coordinate_1_.ValueString() + " / " + measure_coordinate_2_.ValueString() + ")";
			}
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void LabelString(float value_1, float value_2, bool print_name = false)
		{
			if (label_ != null)
			{
				if (print_name && name_ != "")
					label_.Text = name_ + ": (" + measure_coordinate_1_.ValueString(value_1) + " / " + measure_coordinate_2_.ValueString(value_2) + ")";
				else
					label_.Text = "(" + measure_coordinate_1_.ValueString(value_1) + " / " + measure_coordinate_2_.ValueString(value_2) + ")";
			}
		}

		#endregion Private Methods

	}
}
