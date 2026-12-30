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
    public class CGateDiff
    {
		#region Data Types

		#endregion Data Types

		#region Fields

		private CGate gate_1_ = null;
		private CGate gate_2_ = null;
		private CGate gate_diff_ = null;

		#endregion Fields

		#region Properties

		public String Name { get => gate_diff_ != null ? gate_diff_.Name : ""; }
		//public Font Font { get => measure_font_; }
		public String UnitPeak { get => gate_diff_ != null ? gate_diff_.UnitPeak : ""; }//set => unit_peak_ = value; }
		public String UnitPosition { get => gate_diff_ != null ? gate_diff_.UnitPosition : ""; }//set => unit_position_ = value; }
		public bool Enabled { get => gate_diff_ != null ? gate_diff_.Enabled : false; }//set => enabled_ = value; }
		public Label Label { get => gate_diff_ != null ? gate_diff_.Label : null; }
		public Panel Panel { get => gate_diff_ != null ? gate_diff_.Panel : null; }
		public Panel PanelValue { get => gate_diff_ != null ? gate_diff_.PanelValue : null; }
		public Int32 DecimalPlacesPeak { get => gate_diff_ != null ? gate_diff_.DecimalPlacesPeak : 0; }
		public Int32 DecimalPlacesPosition { get => gate_diff_ != null ? gate_diff_.DecimalPlacesPosition : 0; }
		public Int32 LabelWidthMax { get => gate_diff_ != null ? gate_diff_.LabelWidthMax : 0; }

		public Int32 LabelHeighthMax { get => gate_diff_ != null ? gate_diff_.LabelHeighthMax : 0; }
		public float PeakValue { get => gate_diff_ != null ? gate_diff_.PeakValue : 0; }
		public float PositionValue { get => gate_diff_ != null ? gate_diff_.PositionValue : 0; }
		public float PeakValueSizeMax { get => gate_diff_ != null ? gate_diff_.PeakValueSizeMax : 0; }
		public float PositionValueSizeMax { get => gate_diff_ != null ? gate_diff_.PositionValueSizeMax : 0; }

		public String Format { get => gate_diff_ != null ? gate_diff_.Format : ""; }
		public Color ColorGate { get => gate_diff_ != null ? gate_diff_.ColorGate : Color.Black; }
		//public Int32 PenWidth { get => gate_diff_ != null ? gate_diff_.PenWidth : 0; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CGateDiff(CGate gate_1, CGate gate_2, String unit_peak, Int32 decimal_places_peak, String unit_position, Int32 decimal_places_position)
        {
			if (gate_1 == null || gate_2 == null) return;
			if (gate_1.id_ < 0 || gate_2.id_ < 0) return;
			gate_1_ = gate_1;
			gate_2_ = gate_2;
			gate_diff_ = new CGate(String.Format("| G{0}-G{1} |", gate_1_.id_, gate_2_.id_), unit_peak, decimal_places_peak, unit_position, decimal_places_position, Color.Black, 1);		
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 Height()
		{
			if (gate_diff_ != null) return gate_diff_.Height();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Font(Font data)
		{
			if (gate_diff_ != null) gate_diff_.Font(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetEnabled(bool data)
		{
			if (gate_diff_ != null) gate_diff_.SetEnabled(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetColor(Color color)
		{
			if (gate_diff_ != null) gate_diff_.SetColor(color);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetDecimalPlacesPeak(Int32 data)
		{
			if (gate_diff_ != null) gate_diff_.SetDecimalPlacesPeak(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetDecimalPlacesPosition(Int32 data)
		{
			if (gate_diff_ != null) gate_diff_.SetDecimalPlacesPosition(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue ()
        {
			if (gate_1_ != null && gate_2_ != null && gate_diff_ != null)
				gate_diff_.Set(Math.Abs(gate_1_.PeakValue - gate_2_.PeakValue), Math.Abs(gate_1_.PositionValue - gate_2_.PositionValue), true);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetRange(float peak_min, float peak_max, float position_min, float position_max)
		{
			if (gate_diff_ != null) gate_diff_.SetRange(peak_min, peak_max, position_min, position_max);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetLabelSizeMax()
		{
			if (gate_diff_ != null) return gate_diff_.GetLabelSizeMax();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public String ValueString()
		{
			if (gate_diff_ != null) return gate_diff_.ValueString();
			return "";
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public String ValueString(float peak, float position, bool alarm, bool print_name = false)
		{
			if (gate_diff_ != null) return gate_diff_.ValueString(peak, position, alarm, print_name);
			return "";
		}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

	}
}
