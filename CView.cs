using System;
using System.Collections.Generic;
using System.Drawing;

namespace UTGraph
{
	public class CView
	{
		#region Data Types

		public struct T_VIEW_Measure
		{
			public bool enabled;
			public Font font;
			public String name;
		}
		public struct T_VIEW_Cursor
		{
			public T_VIEW_Line view;
			public bool enabled;
			public T_VIEW_Measure measure_sample_raw;
			public T_VIEW_Measure measure_amplitude_raw;
			public List<T_VIEW_Measure> measure_amplitude;
			public List<T_VIEW_Measure> measure_sample;
		}
		public struct T_VIEW_Gate
		{
			public T_VIEW_Line view_line;
			public T_VIEW_Point view_ascan_point;
			public T_VIEW_Point view_bscan_point;
			public bool enabled;
			public Font font;
			public Int32 decimal_places_amplitude;
			public Int32 decimal_places_position;
		}
		public struct T_VIEW_Line
		{
			public Color color;
			public Int32 size_pen;
		}
		public struct T_VIEW_Point
		{
			public Color color;
			public Int32 size_pen;
			public Int32 radius;
			public Int32 type;
		}

		public struct T_VIEW_Signal
		{
			public T_VIEW_Cursor cursor_1;
			public T_VIEW_Cursor cursor_2;
			public T_VIEW_Cursor cursor_diff;
			public T_VIEW_Gate[] hw_gate;
			public T_VIEW_Gate[] sw_gate;
			public T_VIEW_Line tgc_curve;
			public T_VIEW_Point tgc_points;
		}
		public struct T_VIEW_Image
		{
			public T_VIEW_Cursor cursor_1;
			public T_VIEW_Cursor cursor_2;
			public T_VIEW_Cursor cursor_diff;
			public T_VIEW_Gate[] hw_gate;
			public T_VIEW_Gate[] sw_gate;
		}

		#endregion Data Types

		#region Fields

		public T_VIEW_Signal view_signal_horizontal_;
		public T_VIEW_Signal view_signal_vertical_;

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public CView(Int32 n_hw_gates, Int32 n_sw_gates)
		{
			Int32 i;
			Color color;

			view_signal_horizontal_.cursor_1.enabled = true;
			view_signal_horizontal_.cursor_1.view.color = Color.Blue;
			view_signal_horizontal_.cursor_1.view.size_pen = 1;

			view_signal_horizontal_.cursor_2.enabled = true;
			view_signal_horizontal_.cursor_2.view.color = Color.Red;
			view_signal_horizontal_.cursor_2.view.size_pen = 1;

			if (n_hw_gates > 0)
			{
				view_signal_horizontal_.hw_gate = new T_VIEW_Gate[n_hw_gates];
				for (i = 0; i < view_signal_horizontal_.hw_gate.Length; i++)
				{
					view_signal_horizontal_.hw_gate[i].font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
					view_signal_horizontal_.hw_gate[i].enabled = true;
					switch (i)
					{
						case 0: color = Color.Blue; break;
						case 1: color = Color.Red; break;
						case 2: color = Color.Fuchsia; break;
						default: color = Color.Olive; break;
					}
					view_signal_horizontal_.hw_gate[i].view_line.color = color;
					view_signal_horizontal_.hw_gate[i].view_ascan_point.color = color;
					view_signal_horizontal_.hw_gate[i].view_bscan_point.color = color;
					view_signal_horizontal_.hw_gate[i].view_line.size_pen = 2;
					view_signal_horizontal_.hw_gate[i].view_ascan_point.size_pen = 2;
					view_signal_horizontal_.hw_gate[i].view_bscan_point.size_pen = 2;
					view_signal_horizontal_.hw_gate[i].view_ascan_point.type = 1;
					view_signal_horizontal_.hw_gate[i].view_bscan_point.type = 1;
					view_signal_horizontal_.hw_gate[i].view_ascan_point.radius = 5;
					view_signal_horizontal_.hw_gate[i].view_bscan_point.radius = 5;
					view_signal_horizontal_.hw_gate[i].decimal_places_amplitude = 1;
					view_signal_horizontal_.hw_gate[i].decimal_places_position = 1;
				}
			}
			if (n_sw_gates > 0)
			{
				view_signal_horizontal_.sw_gate = new T_VIEW_Gate[n_sw_gates];
				for (i = 0; i < view_signal_horizontal_.sw_gate.Length; i++)
				{
					view_signal_horizontal_.sw_gate[i].font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
					view_signal_horizontal_.sw_gate[i].enabled = true;
					switch (i)
					{
						case 0: color = Color.Blue; break;
						case 1: color = Color.Red; break;
						case 2: color = Color.Fuchsia; break;
						default: color = Color.Olive; break;
					}
					view_signal_horizontal_.sw_gate[i].view_line.color = color;
					view_signal_horizontal_.sw_gate[i].view_ascan_point.color = color;
					view_signal_horizontal_.sw_gate[i].view_bscan_point.color = color;
					view_signal_horizontal_.sw_gate[i].view_line.size_pen = 2;
					view_signal_horizontal_.sw_gate[i].view_ascan_point.size_pen = 2;
					view_signal_horizontal_.sw_gate[i].view_bscan_point.size_pen = 2;
					view_signal_horizontal_.sw_gate[i].view_ascan_point.type = 1;
					view_signal_horizontal_.sw_gate[i].view_bscan_point.type = 1;
					view_signal_horizontal_.sw_gate[i].view_ascan_point.radius = 5;
					view_signal_horizontal_.sw_gate[i].view_bscan_point.radius = 5;
					view_signal_horizontal_.sw_gate[i].decimal_places_amplitude = 1;
					view_signal_horizontal_.sw_gate[i].decimal_places_position = 1;
				}
			}

			view_signal_vertical_.cursor_1.enabled = true;
			view_signal_vertical_.cursor_1.view.color = Color.Blue;
			view_signal_vertical_.cursor_1.view.size_pen = 1;

			view_signal_vertical_.cursor_2.enabled = true;
			view_signal_vertical_.cursor_2.view.color = Color.Red;
			view_signal_vertical_.cursor_2.view.size_pen = 1;

			if (n_hw_gates > 0)
			{
				view_signal_vertical_.hw_gate = new T_VIEW_Gate[n_hw_gates];
				for (i = 0; i < view_signal_vertical_.hw_gate.Length; i++)
				{
					view_signal_vertical_.hw_gate[i].font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
					view_signal_vertical_.hw_gate[i].enabled = true;
					switch (i)
					{
						case 0: color = Color.Blue; break;
						case 1: color = Color.Red; break;
						case 2: color = Color.Fuchsia; break;
						default: color = Color.Olive; break;
					}
					view_signal_vertical_.hw_gate[i].view_line.color = color;
					view_signal_vertical_.hw_gate[i].view_ascan_point.color = color;
					view_signal_vertical_.hw_gate[i].view_bscan_point.color = color;
					view_signal_vertical_.hw_gate[i].view_line.size_pen = 2;
					view_signal_vertical_.hw_gate[i].view_ascan_point.size_pen = 2;
					view_signal_vertical_.hw_gate[i].view_bscan_point.size_pen = 2;
					view_signal_vertical_.hw_gate[i].view_ascan_point.type = 1;
					view_signal_vertical_.hw_gate[i].view_bscan_point.type = 1;
					view_signal_vertical_.hw_gate[i].view_ascan_point.radius = 5;
					view_signal_vertical_.hw_gate[i].view_bscan_point.radius = 5;
					view_signal_vertical_.hw_gate[i].decimal_places_amplitude = 1;
					view_signal_vertical_.hw_gate[i].decimal_places_position = 1;
				}
			}
			if (n_sw_gates > 0)
			{
				view_signal_vertical_.sw_gate = new T_VIEW_Gate[n_sw_gates];
				for (i = 0; i < view_signal_vertical_.sw_gate.Length; i++)
				{
					view_signal_vertical_.sw_gate[i].font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
					view_signal_vertical_.sw_gate[i].enabled = true;
					switch (i)
					{
						case 0: color = Color.Blue; break;
						case 1: color = Color.Red; break;
						case 2: color = Color.Fuchsia; break;
						default: color = Color.Olive; break;
					}
					view_signal_vertical_.sw_gate[i].view_line.color = color;
					view_signal_vertical_.sw_gate[i].view_ascan_point.color = color;
					view_signal_vertical_.sw_gate[i].view_bscan_point.color = color;
					view_signal_vertical_.sw_gate[i].view_line.size_pen = 2;
					view_signal_vertical_.sw_gate[i].view_ascan_point.size_pen = 2;
					view_signal_vertical_.sw_gate[i].view_bscan_point.size_pen = 2;
					view_signal_vertical_.sw_gate[i].view_ascan_point.type = 1;
					view_signal_vertical_.sw_gate[i].view_bscan_point.type = 1;
					view_signal_vertical_.sw_gate[i].view_ascan_point.radius = 5;
					view_signal_vertical_.sw_gate[i].view_bscan_point.radius = 5;
					view_signal_vertical_.sw_gate[i].decimal_places_amplitude = 1;
					view_signal_vertical_.sw_gate[i].decimal_places_position = 1;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void TGCCurve(Color color, Int32 size_pen)
		{
			view_signal_horizontal_.tgc_curve.color = color;
			view_signal_horizontal_.tgc_curve.size_pen = size_pen;
			view_signal_vertical_.tgc_curve.color = color;
			view_signal_vertical_.tgc_curve.size_pen = size_pen;
			UpdateView();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void TGCPoints(Color color, Int32 size_pen)
		{
			view_signal_horizontal_.tgc_points.color = color;
			view_signal_horizontal_.tgc_points.size_pen = size_pen;
			view_signal_vertical_.tgc_points.color = color;
			view_signal_vertical_.tgc_points.size_pen = size_pen;
			UpdateView();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_1_Enabled(bool data)
		{
			view_signal_horizontal_.cursor_1.enabled = data;
			view_signal_vertical_.cursor_1.enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_1_Color(Color data)
		{
			view_signal_horizontal_.cursor_1.view.color = data;
			view_signal_vertical_.cursor_1.view.color = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_1_SizePen(Int32 data)
		{
			view_signal_horizontal_.cursor_1.view.size_pen = data;
			view_signal_vertical_.cursor_1.view.size_pen = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_1_SampleRawFont(Font data, bool orthogonal_data_format_orientation)
		{			
			if (orthogonal_data_format_orientation) view_signal_vertical_.cursor_1.measure_sample_raw.font = data;
			else view_signal_horizontal_.cursor_1.measure_sample_raw.font = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_1_SampleRawEnabled(bool data, bool orthogonal_data_format_orientation)
		{
			if (orthogonal_data_format_orientation) view_signal_vertical_.cursor_1.measure_sample_raw.enabled = data;
			else view_signal_horizontal_.cursor_1.measure_sample_raw.enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_1_AmplitudeRawFont(Font data, bool orthogonal_data_format_orientation)
		{			
			if (orthogonal_data_format_orientation) view_signal_vertical_.cursor_1.measure_amplitude_raw.font = data;
			else view_signal_horizontal_.cursor_1.measure_amplitude_raw.font = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_1_AmplitudeRawEnabled(bool data, bool orthogonal_data_format_orientation)
		{
			if (orthogonal_data_format_orientation) view_signal_vertical_.cursor_1.measure_amplitude_raw.enabled = data;
			else view_signal_horizontal_.cursor_1.measure_amplitude_raw.enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_2_Enabled(bool data)
		{
			view_signal_horizontal_.cursor_2.enabled = data;
			view_signal_vertical_.cursor_2.enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_2_Color(Color data)
		{
			view_signal_horizontal_.cursor_2.view.color = data;
			view_signal_vertical_.cursor_2.view.color = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_2_SizePen(Int32 data)
		{
			view_signal_horizontal_.cursor_2.view.size_pen = data;
			view_signal_vertical_.cursor_2.view.size_pen = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_2_SampleRawFont(Font data, bool orthogonal_data_format_orientation)
		{		
			if (orthogonal_data_format_orientation) view_signal_vertical_.cursor_2.measure_sample_raw.font = data;
			else view_signal_horizontal_.cursor_2.measure_sample_raw.font = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_2_SampleRawEnabled(bool data, bool orthogonal_data_format_orientation)
		{
			if (orthogonal_data_format_orientation) view_signal_vertical_.cursor_2.measure_sample_raw.enabled = data;
			else view_signal_horizontal_.cursor_2.measure_sample_raw.enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_2_AmplitudeRawFont(Font data, bool orthogonal_data_format_orientation)
		{			
			if (orthogonal_data_format_orientation) view_signal_vertical_.cursor_2.measure_amplitude_raw.font = data;
			else view_signal_horizontal_.cursor_2.measure_amplitude_raw.font = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void MeasureCursor_2_AmplitudeRawEnabled(bool data, bool orthogonal_data_format_orientation)
		{
			if (orthogonal_data_format_orientation) view_signal_vertical_.cursor_2.measure_amplitude_raw.enabled = data;
			else view_signal_horizontal_.cursor_2.measure_amplitude_raw.enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void ClearAmplitudeMeasure()
		{
			if (view_signal_horizontal_.cursor_1.measure_amplitude == null) view_signal_horizontal_.cursor_1.measure_amplitude = new List<CView.T_VIEW_Measure>();
			view_signal_horizontal_.cursor_1.measure_amplitude.Clear();
			if (view_signal_horizontal_.cursor_2.measure_amplitude == null) view_signal_horizontal_.cursor_2.measure_amplitude = new List<CView.T_VIEW_Measure>();
			view_signal_horizontal_.cursor_2.measure_amplitude.Clear();

			if (view_signal_vertical_.cursor_1.measure_amplitude == null) view_signal_vertical_.cursor_1.measure_amplitude = new List<CView.T_VIEW_Measure>();
			view_signal_vertical_.cursor_1.measure_amplitude.Clear();
			if (view_signal_vertical_.cursor_2.measure_amplitude == null) view_signal_vertical_.cursor_2.measure_amplitude = new List<CView.T_VIEW_Measure>();
			view_signal_vertical_.cursor_2.measure_amplitude.Clear();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void AddAmplitudeMeasure(T_VIEW_Measure data)
		{
			if (view_signal_horizontal_.cursor_1.measure_amplitude == null) view_signal_horizontal_.cursor_2.measure_amplitude = new List<CView.T_VIEW_Measure>();
			view_signal_horizontal_.cursor_1.measure_amplitude.Add(data);
			if (view_signal_horizontal_.cursor_2.measure_amplitude == null) view_signal_horizontal_.cursor_2.measure_amplitude = new List<CView.T_VIEW_Measure>();
			view_signal_horizontal_.cursor_2.measure_amplitude.Add(data);

			if (view_signal_vertical_.cursor_1.measure_amplitude == null) view_signal_vertical_.cursor_2.measure_amplitude = new List<CView.T_VIEW_Measure>();
			view_signal_vertical_.cursor_1.measure_amplitude.Add(data);
			if (view_signal_vertical_.cursor_2.measure_amplitude == null) view_signal_vertical_.cursor_2.measure_amplitude = new List<CView.T_VIEW_Measure>();
			view_signal_vertical_.cursor_2.measure_amplitude.Add(data);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void ClearSampleMeasure()
		{
			if (view_signal_horizontal_.cursor_1.measure_sample == null) view_signal_horizontal_.cursor_1.measure_sample = new List<CView.T_VIEW_Measure>();
			view_signal_horizontal_.cursor_1.measure_sample.Clear();
			if (view_signal_horizontal_.cursor_2.measure_sample == null) view_signal_horizontal_.cursor_2.measure_sample = new List<CView.T_VIEW_Measure>();
			view_signal_horizontal_.cursor_2.measure_sample.Clear();

			if (view_signal_vertical_.cursor_1.measure_sample == null) view_signal_vertical_.cursor_1.measure_sample = new List<CView.T_VIEW_Measure>();
			view_signal_vertical_.cursor_1.measure_sample.Clear();
			if (view_signal_vertical_.cursor_2.measure_sample == null) view_signal_vertical_.cursor_2.measure_sample = new List<CView.T_VIEW_Measure>();
			view_signal_vertical_.cursor_2.measure_sample.Clear();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void AddSampleMeasure(T_VIEW_Measure data)
		{
			if (view_signal_horizontal_.cursor_1.measure_sample == null) view_signal_horizontal_.cursor_2.measure_sample = new List<CView.T_VIEW_Measure>();
			view_signal_horizontal_.cursor_1.measure_sample.Add(data);
			if (view_signal_horizontal_.cursor_2.measure_sample == null) view_signal_horizontal_.cursor_2.measure_sample = new List<CView.T_VIEW_Measure>();
			view_signal_horizontal_.cursor_2.measure_sample.Add(data);

			if (view_signal_vertical_.cursor_1.measure_sample == null) view_signal_vertical_.cursor_2.measure_sample = new List<CView.T_VIEW_Measure>();
			view_signal_vertical_.cursor_1.measure_sample.Add(data);
			if (view_signal_vertical_.cursor_2.measure_sample == null) view_signal_vertical_.cursor_2.measure_sample = new List<CView.T_VIEW_Measure>();
			view_signal_vertical_.cursor_2.measure_sample.Add(data);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void HWGate_Color(Color data, Int32 id_gate)
		{
			bool update = false;

			if (view_signal_horizontal_.hw_gate != null && id_gate >= 0 && id_gate < view_signal_horizontal_.hw_gate.Length)
			{
				view_signal_horizontal_.hw_gate[id_gate].view_line.color = data;
				view_signal_horizontal_.hw_gate[id_gate].view_ascan_point.color = data;
				view_signal_horizontal_.hw_gate[id_gate].view_bscan_point.color = data;
				update = true;
			}
			if (view_signal_vertical_.hw_gate != null && id_gate >= 0 && id_gate < view_signal_vertical_.hw_gate.Length)
			{
				view_signal_vertical_.hw_gate[id_gate].view_line.color = data;
				view_signal_vertical_.hw_gate[id_gate].view_ascan_point.color = data;
				view_signal_vertical_.hw_gate[id_gate].view_bscan_point.color = data;
				update = true;
			}
			if (update) Update_HWGates();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void HWGate_SizePen(Int32 data, Int32 id_gate)
		{
			bool update = false;

			if (view_signal_horizontal_.hw_gate != null && id_gate >= 0 && id_gate < view_signal_horizontal_.hw_gate.Length)
			{
				view_signal_horizontal_.hw_gate[id_gate].view_line.size_pen = data;
				view_signal_horizontal_.hw_gate[id_gate].view_ascan_point.size_pen = data;
				view_signal_horizontal_.hw_gate[id_gate].view_bscan_point.size_pen = data;
				update = true;
			}
			if (view_signal_vertical_.hw_gate != null && id_gate >= 0 && id_gate < view_signal_vertical_.hw_gate.Length)
			{
				view_signal_vertical_.hw_gate[id_gate].view_line.size_pen = data;
				view_signal_vertical_.hw_gate[id_gate].view_ascan_point.size_pen = data;
				view_signal_vertical_.hw_gate[id_gate].view_bscan_point.size_pen = data;
				update = true;
			}
			if (update) Update_HWGates();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void HWGate_SizePen(Int32 data, bool orthogonal_data_format_orientation)
		{
			Int32 i;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.hw_gate != null)
				for (i = 0; i<view_signal.hw_gate.Length; i++) view_signal.hw_gate[i].view_line.size_pen = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 HWGate_SizePen(bool orthogonal_data_format_orientation)
		{
			Int32 result = 1;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.hw_gate != null && view_signal.hw_gate.Length > 0) result = view_signal.hw_gate[0].view_line.size_pen;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void SWGate_Enabled(bool data, Int32 id_gate, bool orthogonal_data_format_orientation)
		{
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.sw_gate != null && id_gate >= 0 && id_gate < view_signal.sw_gate.Length)
				view_signal.sw_gate[id_gate].enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void SWGate_Enabled(bool data, bool orthogonal_data_format_orientation)
		{
			Int32 i;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.sw_gate != null)
				for (i = 0; i < view_signal.sw_gate.Length; i++) view_signal.sw_gate[i].enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public bool SWGate_Enabled(bool orthogonal_data_format_orientation)
		{
			bool result = false;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.sw_gate != null)
				foreach (T_VIEW_Gate item in view_signal.sw_gate) result = result ? true : item.enabled;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void SWGate_Color(Color data, Int32 id_gate)
		{
			bool update = true;

			if (id_gate >= 0 && id_gate < view_signal_horizontal_.sw_gate.Length)
			{
				view_signal_horizontal_.sw_gate[id_gate].view_line.color = data;
				view_signal_horizontal_.sw_gate[id_gate].view_ascan_point.color = data;
				view_signal_horizontal_.sw_gate[id_gate].view_bscan_point.color = data;
				update = true;
			}
			if (id_gate >= 0 && id_gate < view_signal_vertical_.sw_gate.Length)
			{
				view_signal_vertical_.sw_gate[id_gate].view_line.color = data;
				view_signal_vertical_.sw_gate[id_gate].view_ascan_point.color = data;
				view_signal_vertical_.sw_gate[id_gate].view_bscan_point.color = data;
				update = true;
			}
			if (update) Update_SWGates();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void SWGate_SizePen(Int32 data, Int32 id_gate)
		{
			bool update = true;

			if (id_gate >= 0 && id_gate < view_signal_horizontal_.sw_gate.Length)
			{
				view_signal_horizontal_.sw_gate[id_gate].view_line.size_pen = data;
				update = true;
			}
			if (id_gate >= 0 && id_gate < view_signal_vertical_.sw_gate.Length)
			{
				view_signal_vertical_.sw_gate[id_gate].view_line.size_pen = data;
				update = true;
			}
			if (update) Update_SWGates();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 SWGate_SizePen(bool orthogonal_data_format_orientation)
		{
			Int32 result = 1;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.sw_gate != null && view_signal.sw_gate.Length > 0) result = view_signal.sw_gate[0].view_line.size_pen;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void SWGate_SizePen(Int32 data, bool orthogonal_data_format_orientation)
		{
			Int32 i;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.sw_gate != null)  
				for (i = 0; i < view_signal.sw_gate.Length; i++) view_signal.sw_gate[i].view_line.size_pen = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void SWGate_Font(Font data, Int32 id_gate, bool orthogonal_data_format_orientation)
		{
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.sw_gate != null && id_gate >= 0 && id_gate < view_signal.sw_gate.Length)
			{
				view_signal.sw_gate[id_gate].font = data;
				//UpdateView();
				Update_SWGates();
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Font SWGate_Font(bool orthogonal_data_format_orientation)
		{
			Font result = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.sw_gate != null && view_signal.sw_gate.Length > 0) result = view_signal.sw_gate[0].font;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void SWGate_Font(Font data, bool orthogonal_data_format_orientation)
		{
			Int32 i;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.sw_gate != null)
				for (i = 0; i < view_signal.sw_gate.Length; i++) view_signal.sw_gate[i].font = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void HWGate_Font(Font data, Int32 id_gate, bool orthogonal_data_format_orientation)
		{
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.sw_gate != null && id_gate >= 0 && id_gate < view_signal.sw_gate.Length)
			{
				view_signal.hw_gate[id_gate].font = data;
				//UpdateView();
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void HWGate_Font(Font data, bool orthogonal_data_format_orientation)
		{
			Int32 i;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.hw_gate != null)
				for (i = 0; i < view_signal.hw_gate.Length; i++) view_signal.hw_gate[i].font = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Font HWGate_Font(bool orthogonal_data_format_orientation)
		{
			Font result = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.hw_gate != null && view_signal.hw_gate.Length > 0) result = view_signal.hw_gate[0].font;
			return result;
		}       
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void HWGate_Enabled(bool data, Int32 id_gate, bool orthogonal_data_format_orientation)
		{
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.hw_gate != null && id_gate >= 0 && id_gate < view_signal.hw_gate.Length)
			{
				view_signal.hw_gate[id_gate].enabled = data;
				//UpdateView();
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void HWGate_Enabled(bool data, bool orthogonal_data_format_orientation)
		{
			Int32 i;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.hw_gate != null)
				for (i = 0; i < view_signal.hw_gate.Length; i++) view_signal.hw_gate[i].enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public bool HWGate_Enabled(bool orthogonal_data_format_orientation)
		{
			bool result = false;
			T_VIEW_Signal view_signal = orthogonal_data_format_orientation ? view_signal_vertical_ : view_signal_horizontal_;

			if (view_signal.hw_gate != null)
				foreach (T_VIEW_Gate item in view_signal.hw_gate) result = result ? true : item.enabled;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Color HWGate_Color(Int32 id_gate)
		{
			Color result = Color.Blue;

			if (view_signal_horizontal_.hw_gate != null && id_gate >= 0 && id_gate < view_signal_horizontal_.hw_gate.Length)
				result = view_signal_horizontal_.hw_gate[id_gate].view_line.color;
			if (view_signal_vertical_.hw_gate != null && id_gate >= 0 && id_gate < view_signal_vertical_.hw_gate.Length)
				result = view_signal_vertical_.hw_gate[id_gate].view_line.color;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Color SWGate_Color(Int32 id_gate)
		{
			Color result = Color.Blue;

			if (view_signal_horizontal_.sw_gate != null && id_gate >= 0 && id_gate < view_signal_horizontal_.sw_gate.Length)
				result = view_signal_horizontal_.sw_gate[id_gate].view_line.color;
			if (view_signal_vertical_.sw_gate != null && id_gate >= 0 && id_gate < view_signal_vertical_.sw_gate.Length)
				result = view_signal_vertical_.sw_gate[id_gate].view_line.color;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void UpdateView()
		{
			EventHandler handler = EventUpdateView;
			if (null != handler) handler(this, EventArgs.Empty);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Update_MeasureCursor_1()
		{
			EventHandler handler = EventUpdateMeasureCursor_1;
			if (null != handler) handler(this, EventArgs.Empty);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Update_MeasureCursor_2()
		{
			EventHandler handler = EventUpdateMeasureCursor_2;
			if (null != handler) handler(this, EventArgs.Empty);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Update_HWGates()
		{
			EventHandler handler = EventUpdateHWGates;
			if (null != handler) handler(this, EventArgs.Empty);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Update_SWGates()
		{
			EventHandler handler = EventUpdateSWGates;
			if (null != handler) handler(this, EventArgs.Empty);
		}

		#endregion Public Methods

		#region Public Event

		public event EventHandler EventUpdateView;
		public event EventHandler EventUpdateMeasureCursor_1;
		public event EventHandler EventUpdateMeasureCursor_2;
		public event EventHandler EventUpdateHWGates;
		public event EventHandler EventUpdateSWGates;

		#endregion Public Event
	}
}
