using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.Windows.Forms;
using UTGraph.TOOLS;
using static UTGraph.TOOLS.XMLFile;

namespace UTGraph
{
    public class CGraph_AScan : CGraph_Signal
    {
		#region Data Types

		public struct T_TGC_Point
		{
			public Int32 id;
			public String name;
		}
		public struct T_TGC
		{
			public Color color_point;
			public Color color_curve;
			public Int32 pen_width_point;
			public Int32 pen_width_curve;
			public Int32 point_radius;
			public Int32 id_curve;
			public List<T_TGC_Point> circles;
			public bool enabled;
			public List<PointF> points;
			public List<PointF> interpolated_points;
		}

		#endregion Data Types

		#region Fields

		private float line_max_amplitude_fsh_ = 1;
		private float line_min_amplitude_fsh_ = 0;
		private float line_max_range_fsh_ = 1;
		private float line_min_range_fsh_ = 0;

		private float acq_start_time_ = 0;
		private float acq_end_time_ = 1;
		private float acq_start_distance_ = 0;
		private float acq_end_distance_ = 1;

		private Int32 min_amplitude_ = 0;
		private Int32 max_amplitude_ = 1;
		private float min_amplitude_fsh_ = 0;
		private float max_amplitude_fsh_ = 1;
     
		private CGate.T_HWGate[] hw_gate_ = null;
		private CGate.T_SWGate[] sw_gate_ = null;
		private T_TGC tgc_;
		private List<CGate> hw_gate_meaure_ = new List<CGate>();
		private List<CGateDiff> hw_gate_meaure_diff_ = new List<CGateDiff>();
		private List<CGate> sw_gate_meaure_ = new List<CGate>();
		private List<CGateDiff> sw_gate_meaure_diff_ = new List<CGateDiff>();

		//private Int32 radius_peak_gate_ = 3;
		//private Int32 radius_tgc_point_ = 3;

		private Panel panel_hw_gates_measures_ = null;
		private Panel panel_hw_gates_measures_left_ = null;
		private Panel panel_hw_gates_measures_values_ = null;
		private Panel panel_hw_gates_measures_diff_ = null;
		private Label label_hw_gates_ = null;
		private Panel panel_sw_gates_measures_ = null;
		private Panel panel_sw_gates_measures_left_ = null;
		private Panel panel_sw_gates_measures_values_ = null;
		private Panel panel_sw_gates_measures_diff_ = null;
		private Label label_sw_gates_ = null;

		private String amplitude_unit_ = "%";
		private String range_unit_ = "mm";

		#endregion Fields

		#region Properties

		#endregion Properties


		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CGraph_AScan (Panel panel_image, Int32 id_vch, CView view, bool orthogonal_data_format_orientation = true) : 
            base (panel_image, id_vch, orthogonal_data_format_orientation, view)
        {
			E.Open();

			panel_sw_gates_measures_ = new Panel
			{
				Name = "panel_sw_gates_measures_",
				Dock = DockStyle.Fill,
				BorderStyle = BorderStyle.None,
			};
			panel_sw_gates_measures_left_ = new Panel
			{
				Name = "panel_sw_gates_measures_left_",
				Dock = DockStyle.Left,
				BackColor = Color.LightBlue,
				BorderStyle = BorderStyle.Fixed3D,				
				Width = 40,
			};
			panel_sw_gates_measures_values_ = new Panel
			{
				Name = "panel_sw_gates_measures_values_",
				Dock = DockStyle.Left,
				//BackColor = Color.LightBlue,
				BorderStyle = BorderStyle.Fixed3D,
				Width = 40,
			};
			panel_sw_gates_measures_diff_ = new Panel
			{
				Name = "panel_sw_gates_measures_diff_",
				Dock = DockStyle.Left,
				//BackColor = Color.LightBlue,
				BorderStyle = BorderStyle.Fixed3D,
				Width = 40,
			};
			label_sw_gates_ = new Label
			{
				Name = "label_sw_gates_",
				AutoSize = false,
				BackColor = Color.Transparent,
				BorderStyle = BorderStyle.None,
				Dock = DockStyle.Fill,
				TextAlign = ContentAlignment.MiddleLeft,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Text = "SW Gates",
			};
			panel_sw_gates_measures_left_.Width = TextRenderer.MeasureText(label_sw_gates_.Text, label_sw_gates_.Font).Width + 6;
			panel_sw_gates_measures_left_.Controls.Add(label_sw_gates_);
			panel_sw_gates_measures_.Controls.Add(panel_sw_gates_measures_diff_);
			panel_sw_gates_measures_.Controls.Add(panel_sw_gates_measures_values_);
			panel_sw_gates_measures_.Controls.Add(panel_sw_gates_measures_left_);

			panel_hw_gates_measures_ = new Panel
			{
				Name = "panel_hw_gates_measures_",
				Dock = DockStyle.Fill,
				BorderStyle = BorderStyle.None,
			};
			panel_hw_gates_measures_left_ = new Panel
			{
				Name = "panel_hw_gates_measures_left_",
				Dock = DockStyle.Left,
				BackColor = Color.LightBlue,
				BorderStyle = BorderStyle.Fixed3D,
				Width = 40,
			};
			panel_hw_gates_measures_values_ = new Panel
			{
				Name = "panel_hw_gates_measures_values_",
				Dock = DockStyle.Left,
				//BackColor = Color.LightBlue,
				BorderStyle = BorderStyle.Fixed3D,
				Width = 40,
			};
			panel_hw_gates_measures_diff_ = new Panel
			{
				Name = "panel_hw_gates_measures_diff_",
				Dock = DockStyle.Left,
				//BackColor = Color.LightBlue,
				BorderStyle = BorderStyle.Fixed3D,
				Width = 40,
			};
			label_hw_gates_ = new Label
			{
				Name = "label_hw_gates_",
				AutoSize = false,
				//Height = 40,
				BackColor = Color.Transparent,
				Dock = DockStyle.Fill,
				TextAlign = ContentAlignment.MiddleLeft,
				BorderStyle = BorderStyle.None,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Text = "HW Gates",
			};
			panel_hw_gates_measures_left_.Width = TextRenderer.MeasureText(label_hw_gates_.Text, label_hw_gates_.Font).Width + 6;
			panel_hw_gates_measures_left_.Controls.Add(label_hw_gates_);
			panel_hw_gates_measures_.Controls.Add(panel_hw_gates_measures_diff_);
			panel_hw_gates_measures_.Controls.Add(panel_hw_gates_measures_values_);
			panel_hw_gates_measures_.Controls.Add(panel_hw_gates_measures_left_);

			if (panel_sw_gates_measures_left_.Width > panel_hw_gates_measures_left_.Width) panel_hw_gates_measures_left_.Width = panel_sw_gates_measures_left_.Width;
			else panel_sw_gates_measures_left_.Width = panel_hw_gates_measures_left_.Width;

			PanelTopUser_1.Controls.Add(panel_sw_gates_measures_);
			PanelTopUser_2.Controls.Add(panel_hw_gates_measures_);

			if (base.FormConfig != null) base.FormConfig.UpdateMeasureControlsPosition();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public new void UpdateView(CView view)
		{
			base.UpdateView(view);
			Update_HWGates();
			Update_SWGates();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetRangeUnit(String data)
		{
			range_unit_ = data;
			if (range_unit_ == "mm") base.RangeConfig(this.acq_start_distance_, acq_end_distance_, range_unit_);
			else base.RangeConfig(this.acq_start_time_, acq_end_time_, range_unit_);
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void SetAmplitudeUnit(String data)
		{
			amplitude_unit_ = data;
			base.SetAmplitudeUnit(Constants.MEASURE_Amplitude, amplitude_unit_);

		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public new void UpdateView_MeasureCursor_1(CView view)
		{
			base.UpdateView_MeasureCursor_1(view);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public new void UpdateView_MeasureCursor_2(CView view)
		{
			base.UpdateView_MeasureCursor_2(view);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_HWGates(CView view)
		{
			view_ = view;
			Update_HWGates();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_SWGates(CView view)
		{
			view_ = view;
			Update_SWGates();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config (   Int32 min_amplitude,
                                Int32 max_amplitude,
                                float min_amplitude_fsh,
                                float max_amplitude_fsh, 
                                float acq_start_time,
                                float acq_start_distance,
                                float acq_end_time,
                                float acq_end_distance,
								float[] coordinate_samples_time,
                                float[] coordinate_samples_distance,
                                bool update = true)
        {
            Int32 result = -1;

			acq_start_time_ = acq_start_time;
			acq_end_time_ = acq_end_time;
			acq_start_distance_ = acq_start_distance;
			acq_end_distance_ = acq_end_distance;
			min_amplitude_ = min_amplitude;
			max_amplitude_ = max_amplitude;
			min_amplitude_fsh_ = min_amplitude_fsh;
			max_amplitude_fsh_ = max_amplitude_fsh;

            if ((result = base.Config(min_amplitude, max_amplitude, min_amplitude_fsh, max_amplitude_fsh, acq_start_time, acq_start_distance, acq_end_time, acq_end_distance, coordinate_samples_time, coordinate_samples_distance, 0, update)) < 0)
                return E.Log(result);
            
			//if (range_unit_ == "mm")
			//{
			//	if ((result = base.Config (	min_amplitude, 
			//								max_amplitude, 
			//								min_amplitude_fsh, 
			//								max_amplitude_fsh,
			//								acq_start_distance,
			//								acq_end_distance,
   //                                         coordinate_samples_distance, 
			//								0, 
			//								update)) < 0)
			//		return E.Log(result);
			//}
			//else
			//{
			//	if ((result = base.Config (	min_amplitude, 
			//								max_amplitude, 
			//								min_amplitude_fsh, 
			//								max_amplitude_fsh,
			//								acq_start_time,
			//								acq_end_time,
   //                                         coordinate_samples_time,
   //                                         0,  
			//								update)) < 0)
			//		return E.Log(result);
			//}
            base.AddSampleValue(Constants.MEASURE_Distance, "mm", 3, acq_start_distance_, acq_end_distance_);
            base.AddSampleValue(Constants.MEASURE_Time, "us", 3, acq_start_time_, acq_end_time_);
            base.AddAmplitudeValue(Constants.MEASURE_Amplitude, amplitude_unit_, 1, min_amplitude_fsh, max_amplitude_fsh);
            return 0;
        }
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void HWGate_Enabled(bool data, Int32 id_gate)
		{
			if (id_gate > 0 && id_gate < hw_gate_.Length)
			{
				hw_gate_[id_gate].enabled = data;
				base.LineVisible(hw_gate_[id_gate].id_line, data, 0);
				base.CircleVisible(hw_gate_[id_gate].id_circle, data, 0);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SWGate_Enabled(bool data, Int32 id_gate)
		{
			if (id_gate > 0 && id_gate < sw_gate_.Length)
			{
				sw_gate_[id_gate].enabled = data;
				base.LineVisible(sw_gate_[id_gate].id_line, data, 0);
				foreach (int item in sw_gate_[id_gate].id_circle) base.CircleVisible(item, data, 0);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_TGC(T_TGC tgc)
		{
			int i;
			List<PointF> tgc_interpolated_points;
			List<PointF> tgc_points;
			T_TGC_Point circle;

			tgc.id_curve = base.CurveConfig("TGC", tgc.color_curve, tgc.pen_width_curve, 0);
			base.CurveVisible(tgc.id_curve, tgc.enabled, 0);
			base.CircleDeleteGroup(Constants.TGC, 0);

			if (tgc.circles == null) tgc.circles = new List<T_TGC_Point>();
			tgc.circles.Clear();
			if (tgc.points != null && tgc.points.Count > 0)
			{
				if (orthogonal_data_format_orientation_)
				{
					tgc_points = new List<PointF>();
					foreach (PointF item in tgc.points) tgc_points.Add(new PointF(item.Y, item.X));
				}
				else tgc_points = new List<PointF>(tgc.points);
				for (i = 0; i < tgc.points.Count; i++)
				{						
					circle.name = String.Format("TGC_{0}", i);
					circle.id = base.CircleConfig(circle.name, Constants.TGC, tgc.color_point, tgc.pen_width_point, CCircle.T_Circle_Type.FillCircle, tgc.point_radius, 0);
					base.CircleValue(circle.id, tgc_points[i], 0);
					base.CircleVisible(circle.id, tgc.enabled, 0);
					tgc.circles.Add(circle);
				}
				if (orthogonal_data_format_orientation_)
				{
					base.CircleRangeValue_Y(acq_start_distance_, acq_end_distance_, 0);
					base.CircleRangeValue_X(0, 100, 0);
				}
				else
				{
					base.CircleRangeValue_X(acq_start_distance_, acq_end_distance_, 0);
					base.CircleRangeValue_Y(0, 100, 0);
				}
			}
			if (tgc.interpolated_points != null && tgc.interpolated_points.Count > 0)
			{
				if (orthogonal_data_format_orientation_)
				{
					base.CurveRangeValue_Y(acq_start_distance_, acq_end_distance_, 0);
					base.CurveRangeValue_X(0, 100, 0);
				}
				else
				{
					base.CurveRangeValue_X(acq_start_distance_, acq_end_distance_, 0);
					base.CurveRangeValue_Y(0, 100, 0);
				}
				if (orthogonal_data_format_orientation_)
				{
					tgc_interpolated_points = new List<PointF>();
					foreach (PointF item in tgc.interpolated_points) tgc_interpolated_points.Add(new PointF(item.Y, item.X));
				}
				else tgc_interpolated_points = new List<PointF>(tgc.interpolated_points);
				base.CurveValue(tgc.id_curve, tgc_interpolated_points, 0);
			}
			tgc_ = tgc;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_HWGates(CGate.T_HWGate[] gates)
		{
			hw_gate_ = gates;
			Update_HWGates();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Config_SWGates(CGate.T_SWGate[] gates)
		{
			sw_gate_ = gates;
			Update_SWGates();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Update_HWGates()
		{
			Int32 i, j, k, left, left_sw, left_hw, height;
			CView.T_VIEW_Signal view_signal;

			if (view_ != null && hw_gate_ != null)
			{
				view_signal = orthogonal_data_format_orientation_ ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;

				for (i = 0; i < hw_gate_.Length && i < view_signal.hw_gate.Length; i++)
				{
                    base.LineVisible(hw_gate_[i].id_line, hw_gate_[i].enabled, 0);
                    base.CircleVisible(hw_gate_[i].id_circle, false, 0);
                    hw_gate_[i].id_line = base.LineConfig(String.Format("{0} {1} ({2})", Constants.HW_GATE, i, orthogonal_data_format_orientation_ ? "V" : "H"),
										view_signal.hw_gate[i].view_line.color,
										view_signal.hw_gate[i].view_line.size_pen,
										CLine.T_Line_Type.DoubleLine,
										CLine.T_Line_Type.DoubleLine,
										hw_gate_[i].start_gate,
										hw_gate_[i].end_gate,
										0,
										true);
					hw_gate_[i].id_circle = base.CircleConfig(String.Format("{0} {1} ({2})", Constants.HW_GATE, i, orthogonal_data_format_orientation_ ? "V" : "H"),
										Constants.HW_GATE,
										view_signal.hw_gate[i].view_ascan_point.color,
										view_signal.hw_gate[i].view_ascan_point.size_pen,
										CCircle.T_Circle_Type.FillCircle,
										5,
										0);
					if (orthogonal_data_format_orientation_) base.CircleRangeValue_X(0, line_max_amplitude_fsh_, 0);
					else base.CircleRangeValue_Y(0, line_max_amplitude_fsh_, 0);
				}

				if (view_ != null && hw_gate_meaure_.Count != view_signal.hw_gate.Length)
				{
					hw_gate_meaure_.Clear();
					for (i = 0; i < hw_gate_.Length && i < view_signal.hw_gate.Length; i++)
					{
						hw_gate_meaure_.Add(new CGate(	i, 
							amplitude_unit_, 
							view_signal.hw_gate[i].decimal_places_amplitude, 
							range_unit_, 
							view_signal.hw_gate[i].decimal_places_position, 
							view_signal.hw_gate[i].view_line.color, 
							view_signal.hw_gate[i].view_line.size_pen));
						hw_gate_meaure_[hw_gate_meaure_.Count - 1].SetRange(min_amplitude_fsh_, max_amplitude_fsh_, hw_gate_[i].start_gate_mm, hw_gate_[i].end_gate_mm);
					}
					hw_gate_meaure_diff_.Clear();
					for (i = 0; i < hw_gate_meaure_.Count; i++)
					{
						for (j = i + 1; j < hw_gate_meaure_.Count; j++)
						{
							hw_gate_meaure_diff_.Add(new CGateDiff(hw_gate_meaure_[i], hw_gate_meaure_[j], amplitude_unit_, 1, range_unit_, 1));
						}
					}
				}
				else
				{
					for (i = 0; i < hw_gate_.Length && i < view_signal.hw_gate.Length; i++)
					{
						hw_gate_meaure_[i].Config(amplitude_unit_,
							view_signal.hw_gate[i].decimal_places_amplitude,
							range_unit_,
							view_signal.hw_gate[i].decimal_places_position,
							view_signal.hw_gate[i].view_line.color,
							view_signal.hw_gate[i].view_line.size_pen);
						hw_gate_meaure_[i].SetRange(min_amplitude_fsh_, max_amplitude_fsh_, hw_gate_[i].start_gate_mm, hw_gate_[i].end_gate_mm);
					}
				}

				for (i = 0; i < hw_gate_.Length && i < view_signal.hw_gate.Length && i < hw_gate_meaure_.Count; i++)
				{
					hw_gate_meaure_[i].Label.Font = view_signal.hw_gate[i].font;
					hw_gate_meaure_[i].GetLabelSizeMax();
				}

				for (i = 0; i < hw_gate_.Length && i < view_signal.hw_gate.Length && i < hw_gate_meaure_diff_.Count; i++)
				{
					hw_gate_meaure_diff_[i].Font(view_signal.hw_gate[i].font);
					hw_gate_meaure_diff_[i].GetLabelSizeMax();
				}

				while (panel_hw_gates_measures_values_.Controls.Count > 0) panel_hw_gates_measures_values_.Controls.RemoveAt(0);
				height = left = 0;
				for (i = 0; i < hw_gate_.Length && i < hw_gate_meaure_.Count && i < view_signal.hw_gate.Length; i++)
				{
					if (hw_gate_[i].enabled && view_signal.hw_gate[i].enabled)
					{
						hw_gate_meaure_[i].SetColor(view_signal.hw_gate[i].view_line.color);
						height = height > hw_gate_meaure_[i].Height() ? height : hw_gate_meaure_[i].Height();
						panel_hw_gates_measures_values_.Controls.Add(hw_gate_meaure_[i].Panel);
						hw_gate_meaure_[i].Panel.Left = left;
						left = hw_gate_meaure_[i].Panel.Right + 2;
						hw_gate_meaure_[i].Enabled = true;
					}
					else hw_gate_meaure_[i].Enabled = false;
				}

				while (panel_hw_gates_measures_diff_.Controls.Count > 0) panel_hw_gates_measures_diff_.Controls.RemoveAt(0);
				left = 0;
				for (i = k = 0; i < hw_gate_.Length && k < hw_gate_meaure_diff_.Count && i < view_signal.hw_gate.Length; i++)
				{
					for (j = i + 1; j < hw_gate_.Length && k < hw_gate_meaure_diff_.Count && j < view_signal.hw_gate.Length; j++, k++)
					{
						if (hw_gate_[i].enabled && hw_gate_[j].enabled && view_signal.hw_gate[i].enabled && view_signal.hw_gate[j].enabled)
						{
							hw_gate_meaure_diff_[k].SetColor(Color.Black);
							height = height > hw_gate_meaure_diff_[k].Height() ? height : hw_gate_meaure_diff_[k].Height();
							if (hw_gate_meaure_diff_[k].Panel != null)
							{
								panel_hw_gates_measures_diff_.Controls.Add(hw_gate_meaure_diff_[k].Panel);
								hw_gate_meaure_diff_[k].Panel.Left = left;
								left = hw_gate_meaure_diff_[k].Panel.Right + 2;
							}
							hw_gate_meaure_diff_[k].SetEnabled(true);
						}
						else hw_gate_meaure_diff_[k].SetEnabled(false);
					}
				}
				if (panel_hw_gates_measures_diff_.Controls.Count > 0)
					panel_hw_gates_measures_diff_.Width = panel_hw_gates_measures_diff_.Controls[panel_hw_gates_measures_diff_.Controls.Count - 1].Right;

				left_sw = left_hw = 0;
				foreach (CGate item in hw_gate_meaure_) left_hw = item.Enabled && left_hw < item.Panel.Right ? item.Panel.Right : left_hw;
				foreach (CGate item in sw_gate_meaure_) left_sw = item.Enabled && left_sw < item.Panel.Right ? item.Panel.Right : left_sw;
				if (left_hw == 0) PanelTopUser_2.Visible = false;
				else
				{
					left_sw += 4;
					left_hw += 4;
					panel_hw_gates_measures_values_.Width = left_hw;
					if (panel_sw_gates_measures_values_ != null)
					{
						if (left_sw < left_hw) panel_sw_gates_measures_values_.Width = panel_hw_gates_measures_values_.Width = left_hw;
						else panel_hw_gates_measures_values_.Width = panel_sw_gates_measures_values_.Width = left_sw;
					}

					left_sw = left_hw = 0;
					foreach (CGateDiff item in hw_gate_meaure_diff_)
					{
						if (item.Panel != null) left_hw = item.Enabled && left_hw < item.Panel.Right ? item.Panel.Right : left_hw;
					}
					foreach (CGateDiff item in sw_gate_meaure_diff_)
					{
						if (item.Panel != null) left_sw = item.Enabled && left_sw < item.Panel.Right ? item.Panel.Right : left_sw;
					}
					if (left_hw == 0) panel_hw_gates_measures_diff_.Visible = false; 
					else
					{
						left_sw += 4;
						left_hw += 4;
						panel_hw_gates_measures_diff_.Width = left_hw;
						if (panel_sw_gates_measures_diff_ != null)
						{
							if (left_sw < left_hw) panel_sw_gates_measures_diff_.Width = panel_hw_gates_measures_diff_.Width = left_hw;
							else panel_hw_gates_measures_diff_.Width = panel_sw_gates_measures_diff_.Width = left_sw;
						}
						panel_hw_gates_measures_diff_.Visible = true;
					}

					PanelTopUser_2.Visible = true;
					PanelTopUser_2.Height = height;
				}
                CanvasSizeChanged();
            }
            else PanelTopUser_2.Visible = false;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Update_SWGates(Int32 n_peaks = 10)
		{
			Int32 i, j, k, left, left_sw, left_hw, height;
			CView.T_VIEW_Signal view_signal;

			if (view_ != null && sw_gate_ != null)
			{
				view_signal = orthogonal_data_format_orientation_ ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;
				for (i = 0; i < sw_gate_.Length && i < view_signal.sw_gate.Length; i++)
				{
                    base.LineVisible(sw_gate_[i].id_line, sw_gate_[i].enabled, 0);
                    sw_gate_[i].id_line = base.LineConfig(String.Format("{0} {1} ({2})", Constants.SW_GATE, i, orthogonal_data_format_orientation_ ? "V" : "H"),
										view_signal.sw_gate[i].view_line.color,
										view_signal.sw_gate[i].view_line.size_pen,
										CLine.T_Line_Type.SingleLine,
										CLine.T_Line_Type.SingleLine,
										sw_gate_[i].start_gate,
										sw_gate_[i].end_gate,
										0,
										true);

					Array.Resize(ref sw_gate_[i].id_circle, n_peaks);
					for (j = 0; j<n_peaks; j++)
					{
                        base.CircleVisible(sw_gate_[i].id_circle[j], false, 0);
                        sw_gate_[i].id_circle[j] = base.CircleConfig(String.Format("{0} {1}_{2} ({3})", Constants.SW_GATE, i, j, orthogonal_data_format_orientation_ ? "V" : "H"),
											Constants.SW_GATE,
											view_signal.sw_gate[i].view_ascan_point.color,
											view_signal.sw_gate[i].view_ascan_point.size_pen,
											CCircle.T_Circle_Type.FillCircle,
											5,
											0);
						if (orthogonal_data_format_orientation_) base.CircleRangeValue_X(0, line_max_amplitude_fsh_, 0);
						else base.CircleRangeValue_Y(0, line_max_amplitude_fsh_, 0);
					}
				}

				if (view_ != null && sw_gate_meaure_.Count != view_signal.sw_gate.Length)
				{
					sw_gate_meaure_.Clear();
					for (i = 0; i < sw_gate_.Length && i < view_signal.sw_gate.Length; i++)
					{
						sw_gate_meaure_.Add(new CGate(i,
							amplitude_unit_,
							view_signal.sw_gate[i].decimal_places_amplitude, 
							range_unit_,
							view_signal.sw_gate[i].decimal_places_position, 
							view_signal.sw_gate[i].view_line.color, 
							view_signal.sw_gate[i].view_line.size_pen));
						sw_gate_meaure_[sw_gate_meaure_.Count - 1].SetRange(min_amplitude_fsh_, max_amplitude_fsh_, sw_gate_[i].start_gate_mm, sw_gate_[i].end_gate_mm);
					}						
					sw_gate_meaure_diff_.Clear();
					for (i = 0; i < sw_gate_meaure_.Count; i++)
					{
						for (j = i + 1; j < sw_gate_meaure_.Count; j++)
						{
							sw_gate_meaure_diff_.Add(new CGateDiff(sw_gate_meaure_[i], sw_gate_meaure_[j], amplitude_unit_, 1, range_unit_, 1));
						}
					}
				}
				else
				{
					for (i = 0; i < sw_gate_.Length && i < view_signal.sw_gate.Length; i++)
					{
						sw_gate_meaure_[i].Config(amplitude_unit_,
							view_signal.sw_gate[i].decimal_places_amplitude,
							range_unit_,
							view_signal.sw_gate[i].decimal_places_position,
							view_signal.sw_gate[i].view_line.color,
							view_signal.sw_gate[i].view_line.size_pen);
						sw_gate_meaure_[i].SetRange(min_amplitude_fsh_, max_amplitude_fsh_, sw_gate_[i].start_gate_mm, sw_gate_[i].end_gate_mm);
					}
				}

				for (i = 0; i < view_signal.sw_gate.Length && i < sw_gate_meaure_.Count; i++)
				{
					sw_gate_meaure_[i].Font(view_signal.sw_gate[i].font);
					sw_gate_meaure_[i].GetLabelSizeMax();
				}

				for (i = 0; i < view_signal.sw_gate.Length && i < sw_gate_meaure_diff_.Count; i++)
				{
					sw_gate_meaure_diff_[i].Font(view_signal.sw_gate[i].font);
					sw_gate_meaure_diff_[i].GetLabelSizeMax();
				}

				while (panel_sw_gates_measures_values_.Controls.Count > 0) panel_sw_gates_measures_values_.Controls.RemoveAt(0);
				height = left = 0;
				for (i = 0; i < sw_gate_.Length && i < sw_gate_meaure_.Count && i < view_signal.sw_gate.Length; i++)
				{
					if (sw_gate_[i].enabled && view_signal.sw_gate[i].enabled)
					{
						sw_gate_meaure_[i].SetColor(view_signal.sw_gate[i].view_line.color);
						height = height > sw_gate_meaure_[i].Height() ? height : sw_gate_meaure_[i].Height();
						panel_sw_gates_measures_values_.Controls.Add(sw_gate_meaure_[i].Panel);
						sw_gate_meaure_[i].Panel.Left = left;
						left = sw_gate_meaure_[i].Panel.Right + 2;
						sw_gate_meaure_[i].Enabled = true;
					}
					else sw_gate_meaure_[i].Enabled = false;
				}

				while (panel_sw_gates_measures_diff_.Controls.Count > 0) panel_sw_gates_measures_diff_.Controls.RemoveAt(0);
				left = 0;
				for (i = k = 0; i < sw_gate_.Length && k < sw_gate_meaure_diff_.Count && i < view_signal.sw_gate.Length; i++)
				{
					for (j = i + 1; j < sw_gate_.Length && k < sw_gate_meaure_diff_.Count && j < view_signal.sw_gate.Length; j++, k++)
					{
						if (sw_gate_[i].enabled && sw_gate_[j].enabled && view_signal.sw_gate[i].enabled && view_signal.sw_gate[j].enabled)
						{
							sw_gate_meaure_diff_[k].SetColor(Color.Black);
							height = height > sw_gate_meaure_diff_[k].Height() ? height : sw_gate_meaure_diff_[k].Height();
							if (sw_gate_meaure_diff_[k].Panel != null)
							{
								panel_sw_gates_measures_diff_.Controls.Add(sw_gate_meaure_diff_[k].Panel);
								sw_gate_meaure_diff_[k].Panel.Left = left;
								left = sw_gate_meaure_diff_[k].Panel.Right + 2;
							}
							sw_gate_meaure_diff_[k].SetEnabled(true);
						}
						else sw_gate_meaure_diff_[k].SetEnabled(false);
					}
				}
				if (panel_sw_gates_measures_diff_.Controls.Count > 0)
					panel_sw_gates_measures_diff_.Width = panel_sw_gates_measures_diff_.Controls[panel_sw_gates_measures_diff_.Controls.Count - 1].Right;

				left_sw = left_hw = 0;
				foreach (CGate item in sw_gate_meaure_) left_sw = item.Enabled && left_sw < item.Panel.Right ? item.Panel.Right : left_sw;
				foreach (CGate item in hw_gate_meaure_) left_hw = item.Enabled && left_hw < item.Panel.Right ? item.Panel.Right : left_hw;
				if (left_sw == 0) PanelTopUser_1.Visible = false;
				else
				{
					left_sw += 4;
					left_hw += 4;
					panel_sw_gates_measures_values_.Width = left_sw;
					if (panel_hw_gates_measures_values_ != null)
					{
						if (left_sw < left_hw) panel_sw_gates_measures_values_.Width = panel_hw_gates_measures_values_.Width = left_hw;
						else panel_hw_gates_measures_values_.Width = panel_sw_gates_measures_values_.Width = left_sw;
					}

					left_sw = left_hw = 0;
					foreach (CGateDiff item in sw_gate_meaure_diff_)
					{
						if (item.Panel != null) left_sw = item.Enabled && left_sw < item.Panel.Right ? item.Panel.Right : left_sw;
					}
					foreach (CGateDiff item in hw_gate_meaure_diff_)
					{
						if (item.Panel != null) left_hw = item.Enabled && left_hw < item.Panel.Right ? item.Panel.Right : left_hw;
					}
					if (left_sw == 0) panel_sw_gates_measures_diff_.Visible = false;
					else
					{
						left_sw += 4;
						left_hw += 4;
						panel_sw_gates_measures_diff_.Width = left_sw;
						if (panel_hw_gates_measures_diff_ != null)
						{
							if (left_sw < left_hw) panel_sw_gates_measures_diff_.Width = panel_hw_gates_measures_diff_.Width = left_hw;
							else panel_hw_gates_measures_diff_.Width = panel_sw_gates_measures_diff_.Width = left_sw;
						}
						panel_sw_gates_measures_diff_.Visible = true;
					}

					PanelTopUser_1.Visible = true;
					PanelTopUser_1.Height = height;
				}
                CanvasSizeChanged();
            }
            else PanelTopUser_1.Visible = false;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public Int32 LineConfig(float min_amplitude_fsh, float max_amplitude_fsh, float min_range_fsh, float max_range_fsh)
		{
			if (min_amplitude_fsh < max_amplitude_fsh && min_range_fsh < max_range_fsh)
			{
				line_min_amplitude_fsh_ = min_amplitude_fsh;
				line_max_amplitude_fsh_ = max_amplitude_fsh;
				line_min_range_fsh_ = min_range_fsh;
				line_max_range_fsh_ = max_range_fsh;
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		//public void RenderLine(float[] x_data, float[] y_data)
		//{
		//	Int32 x, y, i;

		//	if (x_data != null && y_data != null && picture_box_ != null)
		//	{
		//		line_points_.Clear();
		//		for (i = 0; i < x_data.Length && i < y_data.Length; i++)
		//		{
		//			if (orthogonal_data_format_orientation_)
		//			{
		//				y = Convert.ToInt32(picture_box_.Height * (x_data[i] - line_min_range_fsh_) / (line_max_range_fsh_ - line_min_range_fsh_));
		//				x = Convert.ToInt32(picture_box_.Width * (y_data[i] - line_min_amplitude_fsh_) / (line_max_amplitude_fsh_ - line_min_amplitude_fsh_));
		//			}
		//			else
		//			{
		//				x = Convert.ToInt32(picture_box_.Width * x_data[i] / (line_x_values_ - 1));
		//				y = picture_box_.Height - Convert.ToInt32(picture_box_.Height * (y_data[i] - line_min_amplitude_fsh_) / (line_max_amplitude_fsh_ - line_min_amplitude_fsh_));
		//			}
		//			line_points_.Add(new Point(x, y));
		//		}
		//		picture_box_.Refresh();
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void LoadHWGatePeak(Int32 gate, bool alarm, Int16 peak, Int16 position, float peak_value, float position_time, float position_distance, Int16 start_sample = -1)
		{
			if (hw_gate_ == null || gate < 0 || gate >= hw_gate_.Length) return;
			hw_gate_[gate].peak = peak;
			hw_gate_[gate].position = position;
			hw_gate_[gate].alarm = alarm;
			if (start_sample >= 0)
			{
				hw_gate_[gate].start_gate.X = start_sample;
				hw_gate_[gate].end_gate.X = start_sample + hw_gate_[gate].width;
				LineConfig_Range(hw_gate_[gate].id_line, hw_gate_[gate].start_gate, hw_gate_[gate].end_gate, 0);
			}
			if (orthogonal_data_format_orientation_) base.CircleValue(hw_gate_[gate].id_circle, peak, position, 0);
			else base.CircleValue(hw_gate_[gate].id_circle, position, peak, 0);
			base.CircleVisible(hw_gate_[gate].id_circle, alarm, 0);

			if (gate >= 0 && gate < hw_gate_meaure_.Count) hw_gate_meaure_[gate].Set(peak_value, position_distance, alarm);
			foreach (CGateDiff item in hw_gate_meaure_diff_) item.UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void LoadSWGatePeak(Int32 gate, bool alarm, Int16 peak, Int16 position, float peak_value, float position_time, float position_distance, Int16 start_sample, Int16 end_sample)
		{
			//int width;

			if (sw_gate_ == null || gate < 0 || gate >= sw_gate_.Length) return;
			//foreach (Int32 item in sw_gate_[gate].id_circle) base.CircleVisible(item, false, 0);
			sw_gate_[gate].peak = peak;
			sw_gate_[gate].position = position;
			sw_gate_[gate].alarm = alarm;
			if (start_sample >= 0)
			{
				sw_gate_[gate].start_gate.X = start_sample;
                if (end_sample > 0) sw_gate_[gate].end_gate.X = end_sample;
                else sw_gate_[gate].end_gate.X = start_sample + sw_gate_[gate].width;
				LineConfig_Range(sw_gate_[gate].id_line, sw_gate_[gate].start_gate, sw_gate_[gate].end_gate, 0);
			}
            else if (end_sample > 0)
            {
				sw_gate_[gate].end_gate.X = end_sample;
                if (end_sample > 0) sw_gate_[gate].start_gate.X = start_sample;
                else sw_gate_[gate].start_gate.X = end_sample - sw_gate_[gate].width;
                LineConfig_Range(sw_gate_[gate].id_line, sw_gate_[gate].start_gate, sw_gate_[gate].end_gate, 0);
            }

            if (sw_gate_[gate].id_circle.Length > 0)
			{
				if (orthogonal_data_format_orientation_) base.CircleValue(sw_gate_[gate].id_circle[0], peak, position, 0);
				else base.CircleValue(sw_gate_[gate].id_circle[0], position, peak, 0);
				base.CircleVisible(sw_gate_[gate].id_circle[0], alarm, 0);
			}

			if (gate >= 0 && gate < sw_gate_meaure_.Count) sw_gate_meaure_[gate].Set(peak_value, position_distance, alarm);
			foreach (CGateDiff item in sw_gate_meaure_diff_) item.UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void LoadSWGateMultiplePeak(Int32 gate, bool alarm, Int16[] peak, Int16[] position, float[] peak_value, float[] position_time, float[] position_distance, Int16 start_sample = -1)
		{
			int i;

			if (sw_gate_ == null || gate < 0 || gate >= sw_gate_.Length) return;

			foreach (Int32 item in sw_gate_[gate].id_circle) base.CircleVisible(item, false, 0);
			//sw_gate_[gate].peak = peak;
			//sw_gate_[gate].position = position;
			sw_gate_[gate].alarm = alarm;
			if (start_sample > 0)
			{
				sw_gate_[gate].start_gate.X = start_sample;
				sw_gate_[gate].end_gate.X = start_sample + sw_gate_[gate].width;
				LineConfig_Range(sw_gate_[gate].id_line, sw_gate_[gate].start_gate, sw_gate_[gate].end_gate, 0);
			}
			if (peak != null && position != null && peak.Length == position.Length)
			{
				if (peak.Length == position.Length)
				{
					if (orthogonal_data_format_orientation_)
					{
						for (i = 0; i < peak.Length && i < sw_gate_[gate].id_circle.Length; i++)
						{
							base.CircleValue(sw_gate_[gate].id_circle[i], peak[i], position[i], 0);
							base.CircleVisible(sw_gate_[gate].id_circle[i], position[i] >= 0 && alarm, 0);
						}
					}
					else
					{
						for (i = 0; i < peak.Length && i < sw_gate_[gate].id_circle.Length; i++)
						{
							base.CircleValue(sw_gate_[gate].id_circle[i], position[i], peak[i], 0);
							base.CircleVisible(sw_gate_[gate].id_circle[i], position[i] >= 0 && alarm, 0);
						}
					}					
				}
			}

			if (peak_value != null && position_distance != null && peak_value.Length == position_distance.Length)
			{
				if (gate >= 0 && gate < sw_gate_meaure_.Count)
				{
					for (i = 0; i < peak_value.Length; i++) sw_gate_meaure_[gate].Set(peak_value[i], position_distance[i], alarm);
				}
			}
			foreach (CGateDiff item in sw_gate_meaure_diff_) item.UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(String xml_file, String section, String subsection = null)
		{
			String name;
			Font font;
			List<T_XMLAttribute> attribute = new List<T_XMLAttribute>();
			XMLViewConfiguration xml;
			List<CMeasure> measure;
			bool enabled = false;
			Int32 i;
			CView.T_VIEW_Signal view_signal;

			if ((xml = new XMLViewConfiguration(xml_file)) != null)//, IsSectionFunction, IsElementFunction)) != null)
			{
				if (subsection == null || subsection == "") 
					subsection = orthogonal_data_format_orientation_ ? Constants.sASCAN_VERTICAL_CONFIG : Constants.sASCAN_HORIZONTAL_CONFIG;

				name = Constants.img_CURSOR_1;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED, GetMeasureCursorEnabled(1) ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, GetMeasureCursorColor(1).ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, GetMeasureCursorSizePen(1).ToString()));
				xml.SetElement(section, subsection, name, Constants.eGRAPH_LINE, attribute);

				name = Constants.img_CURSOR_2;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED, GetMeasureCursorEnabled(2) ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, GetMeasureCursorColor(2).ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, GetMeasureCursorSizePen(2).ToString()));
				xml.SetElement(section, subsection, name, Constants.eGRAPH_LINE, attribute);

				name = Constants.img_MEASURE_SAMPLE_RAW;
				font = GetSampleRawMeasureFont();
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, GetSignalSampleRawMeasureEnabled(1) ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, GetSignalSampleRawMeasureEnabled(2) ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_DIFF, "0"));
				attribute.Add(new T_XMLAttribute(Constants.aFONT, font.Name.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, font.Size.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, font.Style.ToString()));
				xml.SetElement(section, subsection, name, Constants.eMEASURE, attribute);

				name = Constants.img_MEASURE_AMPLITUDE_RAW;
				font = GetAmplitudeRawMeasureFont();
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, GetSignalAmplitudeRawMeasureEnabled(1) ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, GetSignalAmplitudeRawMeasureEnabled(2) ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_DIFF, "0"));
				attribute.Add(new T_XMLAttribute(Constants.aFONT, font.Name.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, font.Size.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, font.Style.ToString()));
				xml.SetElement(section, subsection, name, Constants.eMEASURE, attribute);

				if ((measure = GetAmplitudeMeasures()) != null)
				{
					foreach (CMeasure item in measure)
					{
						attribute.Clear();
						attribute.Add(new T_XMLAttribute(Constants.aNAME, item.Name));
						
						if (GetAmplitudeMeasureEnabled(item.Name, out enabled, 1))
							attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, enabled ? "1" : "0"));
						else if (GetSampleMeasureEnabled(item.Name, out enabled, 1))
							attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, enabled ? "1" : "0"));
						else attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, "0"));

						if (GetAmplitudeMeasureEnabled(item.Name, out enabled, 2))
							attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, enabled ? "1" : "0"));
						else if (GetSampleMeasureEnabled(item.Name, out enabled, 2))
							attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, enabled ? "1" : "0"));
						else attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, "0"));

						attribute.Add(new T_XMLAttribute(Constants.aENABLED_DIFF, "0"));
						attribute.Add(new T_XMLAttribute(Constants.aFONT, item.Label.Font.Name.ToString()));
						attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, item.Label.Font.Size.ToString()));
						attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, item.Label.Font.Style.ToString()));
						xml.SetElement(section, subsection, item.Name, Constants.eMEASURE, attribute);
					}
				}

				if ((measure = GetSampleMeasures()) != null)
				{
					foreach (CMeasure item in measure)
					{
						attribute.Clear();
						attribute.Add(new T_XMLAttribute(Constants.aNAME, item.Name));
						if (GetAmplitudeMeasureEnabled(item.Name, out enabled, 1))
							attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, enabled ? "1" : "0"));
						else if (GetSampleMeasureEnabled(item.Name, out enabled, 1))
							attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, enabled ? "1" : "0"));
						else attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, "0"));

						if (GetAmplitudeMeasureEnabled(item.Name, out enabled, 2))
							attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, enabled ? "1" : "0"));
						else if (GetSampleMeasureEnabled(item.Name, out enabled, 2))
							attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, enabled ? "1" : "0"));
						else attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, "0"));

						attribute.Add(new T_XMLAttribute(Constants.aFONT, item.Label.Font.Name.ToString()));
						attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, item.Label.Font.Size.ToString()));
						attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, item.Label.Font.Style.ToString()));
						xml.SetElement(section, subsection, item.Name, Constants.eMEASURE, attribute);
					}
				}

				if (view_ != null)
				{
					view_signal = orthogonal_data_format_orientation_ ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;

					if (view_signal.hw_gate != null)
					{
						for (i = 0; i < view_signal.hw_gate.Length; i++)
						{
							name = String.Format("{0} {1}", Constants.app_HW_GATE, i);
							attribute.Clear();
							attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
							attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, view_signal.hw_gate[i].view_line.color.ToArgb().ToString("X")));
							attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, view_signal.hw_gate[i].view_line.size_pen.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT, view_signal.hw_gate[i].font.Name.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, view_signal.hw_gate[i].font.Size.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, view_signal.hw_gate[i].font.Style.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aPRECISION_AMPLITUDE, view_signal.hw_gate[i].decimal_places_amplitude.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aPRECISION_POSITION, view_signal.hw_gate[i].decimal_places_position.ToString()));
							xml.SetElement(section, subsection, name, Constants.eGATE, attribute);
						}
					}

					if (view_signal.sw_gate != null)
					{ 
						for (i = 0; i < view_signal.sw_gate.Length; i++)
						{
							name = String.Format("{0} {1}", Constants.app_SW_GATE, i);
							attribute.Clear();
							attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
							attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, view_signal.sw_gate[i].view_line.color.ToArgb().ToString("X")));
							attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, view_signal.sw_gate[i].view_line.size_pen.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT, view_signal.sw_gate[i].font.Name.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, view_signal.sw_gate[i].font.Size.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, view_signal.sw_gate[i].font.Style.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aPRECISION_AMPLITUDE, view_signal.sw_gate[i].decimal_places_amplitude.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aPRECISION_POSITION, view_signal.sw_gate[i].decimal_places_position.ToString()));
							xml.SetElement(section, subsection, name, Constants.eGATE, attribute);
						}
					}
				}

				name = Constants.app_TGCPoints;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, tgc_.color_point.ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, tgc_.pen_width_point.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePEN, attribute);

				name = Constants.app_TGCCurve;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, tgc_.color_curve.ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, tgc_.pen_width_curve.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePEN, attribute);

				name = Constants.img_SIGNAL;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED, GetSignalEnabled() ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, GetSignalColor().ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aBACK_COLOR, GetSignalBackColor().ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, GetSignalSizePen().ToString()));
				xml.SetElement(section, subsection, name, Constants.eGRAPH_SIGNAL, attribute);

				name = Constants.img_GRID;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED, GetGridEnabled() ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, GetGridColor().ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, GetGridSizePen().ToString()));
				xml.SetElement(section, subsection, name, Constants.eGRAPH_LINE, attribute);

				xml.CreateFile(xml_file);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LoadXML(String xml_file, Func<String, bool> IsSectionFunction, Func<String, bool> IsElementFunction, String section, String subsection = null)
		public void LoadXML(String xml_file, String section, String subsection = null)
		{
			String str, name;
			Int32 i, a, r, g, b, data_int;
			Color color = Color.AliceBlue;
			List<T_XMLAttribute> attribute = new List<T_XMLAttribute>();
			List<T_XMLElement> element = null;
			String m_name, m_font;
			float data_float, m_font_size;
			bool m_enabled_1, m_enabled_2, m_enabled_diff;
			FontStyle m_font_style;
			char sepdec;
			XMLViewConfiguration xml;
			CView.T_VIEW_Signal view_signal;

			if (subsection == null || subsection == "") subsection = orthogonal_data_format_orientation_ ? Constants.sASCAN_VERTICAL_CONFIG : Constants.sASCAN_HORIZONTAL_CONFIG;

			if ((xml = new XMLViewConfiguration(xml_file)) != null)//, IsSectionFunction, IsElementFunction)) != null)
			{
				if ((str = xml.Get(Constants.sIMAGE_CONFIG, Constants.img_MEASURE_RAW_ENABLED, Constants.aVALUE)) != null)
					RawDataMeasureEnabled(str == "1" ? true : false);
				else RawDataMeasureEnabled(false);

				if (view_ != null)
				{
					view_signal = orthogonal_data_format_orientation_ ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;
					if (view_signal.hw_gate != null)
					{
						for (i = 0; i < view_signal.hw_gate.Length; i++)
						{
							name = String.Format("{0} {1}", Constants.app_HW_GATE, i);
							view_signal.hw_gate[i].decimal_places_amplitude = 1;
							view_signal.hw_gate[i].decimal_places_position = 1;
							if ((str = xml.Get(section, subsection, name, Constants.aPRECISION_AMPLITUDE)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.hw_gate[i].decimal_places_amplitude = data_int;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPRECISION_POSITION)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.hw_gate[i].decimal_places_position = data_int;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
							{
								if (xml.ColorToARGB(str, out a, out r, out g, out b)) color = Color.FromArgb(a, r, g, b);
								else color = Color.FromName(str);
								view_signal.hw_gate[i].view_line.color = color;
								view_signal.hw_gate[i].view_ascan_point.color = color;
								view_signal.hw_gate[i].view_bscan_point.color = color;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.hw_gate[i].view_line.size_pen = data_int;
							}
							m_font = "Microsoft Sans Serif";
							m_font_size = 8;
							m_font_style = FontStyle.Regular;
							if ((str = xml.Get(section, subsection, name, Constants.aFONT)) != null) m_font = str;
							if ((str = xml.Get(section, subsection, name, Constants.aFONT_SIZE)) != null)
							{
								sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
								if (float.TryParse(str.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out data_float))
									m_font_size = data_float;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aFONT_STYLE)) != null)
								m_font_style = xml.ConvertToFontStyle(str);
							view_signal.hw_gate[i].font = new Font(m_font, m_font_size, m_font_style);
						}
					}

					if (view_signal.sw_gate != null)
					{
						for (i = 0; i < view_signal.sw_gate.Length; i++)
						{
							name = String.Format("{0} {1}", Constants.app_SW_GATE, i);
							view_signal.sw_gate[i].decimal_places_amplitude = 1;
							view_signal.sw_gate[i].decimal_places_position = 1;
							if ((str = xml.Get(section, subsection, name, Constants.aPRECISION_AMPLITUDE)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.sw_gate[i].decimal_places_amplitude = data_int;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPRECISION_POSITION)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.sw_gate[i].decimal_places_position = data_int;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
							{
								if (xml.ColorToARGB(str, out a, out r, out g, out b)) color = Color.FromArgb(a, r, g, b);
								else color = Color.FromName(str);
								view_signal.sw_gate[i].view_line.color = color;
								view_signal.sw_gate[i].view_ascan_point.color = color;
								view_signal.sw_gate[i].view_bscan_point.color = color;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.sw_gate[i].view_line.size_pen = data_int;
							}
							m_font = "Microsoft Sans Serif";
							m_font_size = 8;
							m_font_style = FontStyle.Regular;
							if ((str = xml.Get(section, subsection, name, Constants.aFONT)) != null) m_font = str;
							if ((str = xml.Get(section, subsection, name, Constants.aFONT_SIZE)) != null)
							{
								sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
								if (float.TryParse(str.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out data_float))
									m_font_size = data_float;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aFONT_STYLE)) != null)
								m_font_style = xml.ConvertToFontStyle(str);
							view_signal.sw_gate[i].font = new Font(m_font, m_font_size, m_font_style);
						}
					}
				}
				Config_HWGates(hw_gate_);
				Config_SWGates(sw_gate_);

				name = Constants.app_TGCPoints;
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b)) tgc_.color_point = Color.FromArgb(a, r, g, b);
					else tgc_.color_point = Color.FromName(str);
				}
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						tgc_.pen_width_point = data_int;
				}

				name = Constants.app_TGCCurve;
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b)) tgc_.color_curve = Color.FromArgb(a, r, g, b);
					else tgc_.color_curve = Color.FromName(str);
				}
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						tgc_.pen_width_curve = data_int;
				}
				Config_TGC(tgc_);

				name = Constants.img_CURSOR_1;
				if ((str = xml.Get(section, subsection, name, Constants.aENABLED)) != null)
					SetMeasureCursorEnabled(str == "1" ? true : false, 1);
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b))
						SetMeasureCursorColor(Color.FromArgb(a, r, g, b), 1);
					else SetMeasureCursorColor(Color.FromName(str), 1);
				}
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						SetMeasureCursorSizePen(data_int, 1);
				}				

				name = Constants.img_CURSOR_2;
				if ((str = xml.Get(section, subsection, name, Constants.aENABLED)) != null)
					SetMeasureCursorEnabled(str == "1" ? true : false, 2);
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b))
						SetMeasureCursorColor(Color.FromArgb(a, r, g, b), 2);
					else SetMeasureCursorColor(Color.FromName(str), 2);
				}
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						SetMeasureCursorSizePen(data_int, 2);
				}

				m_name = "Distance";
				m_font = "Microsoft Sans Serif";
				m_font_size =8;
				m_font_style = FontStyle.Regular;
				m_enabled_1 = m_enabled_2 = m_enabled_diff =  false;
				if ((element = xml.GetElementsType(section, subsection, Constants.eMEASURE)) != null)
				{
					foreach (T_XMLElement elem in element)
					{
						foreach (T_XMLAttribute attr in elem.attribute)
						{
							if (attr.name == Constants.aNAME) { m_name = attr.value; }
							else if (attr.name == Constants.aENABLED_CURSOR_1) { m_enabled_1 = attr.value == "1" ? true : false; }
							else if (attr.name == Constants.aENABLED_CURSOR_2) { m_enabled_2 = attr.value == "1" ? true : false; }
							else if (attr.name == Constants.aENABLED_DIFF) { m_enabled_diff = attr.value == "1" ? true : false; }
							else if (attr.name == Constants.aFONT) { m_font = attr.value; }
							else if (attr.name == Constants.aFONT_SIZE) 
							{
								sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
								if (float.TryParse(attr.value.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out data_float))
									m_font_size = data_float;
								else m_font_size = 8;
							}
							else if (attr.name == Constants.aFONT_STYLE)
								m_font_style = xml.ConvertToFontStyle(attr.value);
						}
						if (!SetAmplitudeMeasureEnabled(m_name, m_enabled_1, 1)) SetSampleMeasureEnabled(m_name, m_enabled_1, 1);
						if (!SetAmplitudeMeasureEnabled(m_name, m_enabled_2, 2)) SetSampleMeasureEnabled(m_name, m_enabled_2, 2);
						if (!SetAmplitudeMeasureFont(m_name, new Font(m_font, m_font_size, m_font_style)))
							SetSampleMeasureFont(m_name, new Font(m_font, m_font_size, m_font_style));
					}
				}

				name = Constants.img_SIGNAL;
				if ((str = xml.Get(section, subsection, name, Constants.aENABLED)) != null)
					SetSignalEnabled(str == "1" ? true : false);
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b))
						SetSignalColor(Color.FromArgb(a, r, g, b));
					else SetSignalColor(Color.FromName(str));
				}
				if ((str = xml.Get(section, subsection, name, Constants.aBACK_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b))
						SetSignalBackColor(Color.FromArgb(a, r, g, b));
					else SetSignalBackColor(Color.FromName(str));
				}
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						SetSignalSizePen(data_int);
				}

				name = Constants.img_GRID;
				if ((str = xml.Get(section, subsection, name, Constants.aENABLED)) != null)
					SetGridEnabled(str == "1" ? true : false);
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b))
						SetGridColor(Color.FromArgb(a, r, g, b));
					else SetGridColor(Color.FromName(str));
				}
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						SetGridSizePen(data_int);
				}

				UpdateMeasurePosition();
			}
		}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods
	}
}

