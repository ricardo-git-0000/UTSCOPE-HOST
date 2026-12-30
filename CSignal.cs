using System;
using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Imaging;
using System.IO;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Security.RightsManagement;
using System.Windows.Forms;
using UTGraph.TOOLS;
using static UTGraph.CCursor;

namespace UTGraph
{
	public class CSignal
	{
		#region Data Types

		public struct T_CursorMeasureDiff
		{
			public bool enabled;
			public String name;
			public Label label;
			public Int32 label_size_max;
			public T_CursorMeasure measure_1;
			public T_CursorMeasure measure_2;
		}

		#endregion Data Types

		#region Fields

		private bool enabled_ = true;
		private Int32 start_paint_sample_ = 0;
		private Int32 end_paint_sample_ = 9;
		private Int32 n_paint_samples_ = 10;
		private Int32 max_amplitude_data_ = 9;
		private Int32 min_amplitude_data_ = 0;
		private Int32 n_amplitude_data_ = 10;
		private float max_amplitude_value_ = 0;
		private float min_amplitude_value_ = 10;
		private bool unit_time_ = false;

        private float acq_start_time_ = 0;
        private float acq_start_distance_ = 0;
        private float acq_end_time_ = 10;
        private float acq_end_distance_ = 10;

  //      private float max_range_value_ = 0;
		//private float min_range_value_ = 10;
		private bool signed_data_ = true;
		private float sw_gain_ = 1;
		private Int32 n_samples_ = 10;
		private bool orthogonal_data_format_orientation_ = false;
		private float[] coordinate_samples_time_ = null;
        private float[] coordinate_samples_distance_ = null;
        private List<Point> points_ = new List<Point>();

		private CCircleList circles_ = new CCircleList();
		private CLineList lines_ = new CLineList();
		private CCurveList curves_ = new CCurveList();

		private Font title_font_ = new Font("Arial", 14, FontStyle.Bold, GraphicsUnit.Pixel);

		PictureBox picture_box_;

		private float zoomed_factor_ = 0;

		private CAxis axis_x_ = null;
		private CAxis axis_y_ = null;

		private CCursor measure_cursor_1_ = null;
		private CCursor measure_cursor_2_ = null;
		private CCursor selector_cursor_ = null;

		private CSignalMeasure measure_dif_ = null;

		private Panel panel_measures_ = null;
		//private ContextMenuStrip menu_measures_ = null;
		private Panel panel_measures_cursor_1_ = null;
		//private ContextMenuStrip menu_measures_cursor_1_ = null;
		private Panel panel_measures_cursor_2_ = null;
		//private ContextMenuStrip menu_measures_cursor_2_ = null;
		private Panel panel_measures_diff_cursors_ = null;
		private ContextMenuStrip menu_measures_diff_cursors_ = null;

		private CGraph_Image image_associated_vertical_ = null;

		private List<CMeasure> measure_diff_ = new List<CMeasure>();
		
		private bool grid_visible_ = true;
		private Color grid_color_ = Color.Gray;
		private Int32 grid_width_ = 1;

		private Color signal_color_ = Color.Black;
		private Int32 signal_width_ = 1;

		private Color back_color_ = Color.White;

		private Int16[] data_ = null;

		#endregion Fields

		#region Properties

		//public float MaxRangeValue { get => max_range_value_; }
		//public float MinRangeValue { get => min_range_value_; }
		public float MinAmplitudeValue { get => min_amplitude_value_; }
		public float MaxAmplitudeValue { get => max_amplitude_value_; }
		public float MaxAmplitudeData { get => max_amplitude_data_; }
		public float MinAmplitudeData { get => min_amplitude_data_; }
		public float SamplesNumber { get => n_samples_; }
		public bool OrthogonalDataFormatOrientation { get => orthogonal_data_format_orientation_; }

		public CCursor MeasureCursor_1 { get => measure_cursor_1_; }
		public CCursor MeasureCursor_2 { get => measure_cursor_2_; }

		public CSignalMeasure MeasureDiff { get => measure_dif_; }
		public CCursor SelectorCursor { get => selector_cursor_; }
		public Panel PanelMeasures { get => panel_measures_; }

		public Int32 StartPaintSample { get => start_paint_sample_; set => start_paint_sample_ = value; }
		public Int32 EndPaintSample { get => end_paint_sample_; set => end_paint_sample_ = value; }

		public Int32 GridSizePen { get => grid_width_; set => grid_width_ = value; }
		public Color GridColor { get => grid_color_; set => grid_color_ = value; }
		public bool GridVisible { get => grid_visible_; set => grid_visible_ = value; }

		public Color SignalColor { get => signal_color_; set => signal_color_ = value; }
		public Int32 SignalWidth { get => signal_width_; set => signal_width_ = value; }
		public bool SignalEnabled { get => enabled_; set => enabled_ = value; }

		public Color BackColor { get => back_color_; set => back_color_ = value; }

		public bool UnitTime { get => unit_time_; }

		public float MinRange { get => unit_time_ ? acq_start_time_ : acq_start_distance_; }
        public float MaxRange { get => unit_time_ ? acq_end_time_ : acq_end_distance_; }


        #endregion Properties

        #region Public Methods

        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public CSignal(bool orthogonal_data_format_orientation, PictureBox picture_box)
		{
			Int32 i;

			picture_box_ = picture_box;
			curves_.SetPictureBox(picture_box);
			lines_.SetPictureBox(picture_box);
			circles_.SetPictureBox(picture_box);

			n_samples_ = 10;
            coordinate_samples_time_ = new float[n_samples_];
			for (i = 0; i < coordinate_samples_time_.Length; i++) coordinate_samples_time_[i] = i;

            coordinate_samples_distance_ = new float[n_samples_];
            for (i = 0; i < coordinate_samples_distance_.Length; i++) coordinate_samples_distance_[i] = i;
            
			orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;

			measure_cursor_1_ = new CCursor(Constants.CURSOR_SIGNAL, Constants.GRAPH_SIGNAL, orthogonal_data_format_orientation_, PixelToPosition, PositionToPixel);
			measure_cursor_1_.SetColor(Color.Blue);
			measure_cursor_1_.EnableMeasure_X = false;
			measure_cursor_1_.EnableMeasure_Y = false;
			measure_cursor_1_.EnableMeasure_DataValue = false;
			measure_cursor_1_.EnableMeasure_DataSample = false;
			measure_cursor_1_.EnableMeasure_DataLine = false;
			measure_cursor_1_.OrthogonalDataFormatOrientation = orthogonal_data_format_orientation_;
			measure_cursor_1_.UpdateSignalMeasureDifferenceFunction(UpdateMeasureDifference);
			measure_cursor_1_.EventCursorMove += EventUpdateCursors;

			measure_cursor_2_ = new CCursor(Constants.CURSOR_SIGNAL, Constants.GRAPH_SIGNAL, orthogonal_data_format_orientation_, PixelToPosition, PositionToPixel);
			measure_cursor_2_.SetColor(Color.Red);
			measure_cursor_2_.EnableMeasure_X = false;
			measure_cursor_2_.EnableMeasure_Y = false;
			measure_cursor_2_.EnableMeasure_DataValue = false;
			measure_cursor_2_.EnableMeasure_DataSample = false;
			measure_cursor_2_.EnableMeasure_DataLine = false;
			measure_cursor_2_.OrthogonalDataFormatOrientation = orthogonal_data_format_orientation_;
			measure_cursor_2_.UpdateSignalMeasureDifferenceFunction(UpdateMeasureDifference);
			measure_cursor_2_.EventCursorMove += EventUpdateCursors;

			measure_dif_ = new CSignalMeasure();

			panel_measures_ = new Panel
			{
				Dock = DockStyle.Top,
				Name = "panel_measures_",
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};

			panel_measures_cursor_1_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_measures_cursor_1_",
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};
			panel_measures_.Controls.Add(panel_measures_cursor_1_);

			panel_measures_cursor_2_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_measures_cursor_2_",
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};
			panel_measures_.Controls.Add(panel_measures_cursor_2_);

			panel_measures_diff_cursors_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_measures_diff_cursors_",
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};

			menu_measures_diff_cursors_ = CreateMeasuresDiffCursorsContextMenu();
			menu_measures_diff_cursors_.Name = Constants.MEASURE_Diff_Cursors;
			panel_measures_diff_cursors_.ContextMenuStrip = menu_measures_diff_cursors_;
			panel_measures_.Controls.Add(panel_measures_diff_cursors_);

			//menu_measures_ = CreateMeasuresContextMenu();
			picture_box_.ContextMenu = CreateMeasuresContextMenu();

			Config(min_amplitude_data_, max_amplitude_data_, min_amplitude_value_, max_amplitude_value_, acq_start_time_, acq_start_distance_, acq_end_time_, acq_end_distance_, coordinate_samples_time_, coordinate_samples_distance_, true, false);

			circles_.SetStartTop(orthogonal_data_format_orientation_);
			curves_.SetStartTop(orthogonal_data_format_orientation_);
			lines_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
			curves_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
			UpdateMeasureDifference();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private ContextMenu CreateMeasuresContextMenu()
		{
			ContextMenu result;

			result = new ContextMenu();
			result.MenuItems.Add("Save");
			result.MenuItems[result.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuSave);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LoadView(CView view)
		{
			List<CMeasure> measure = null;
			CView.T_VIEW_Signal view_signal;

			if (view != null)
			{
				view_signal = orthogonal_data_format_orientation_ ? view.view_signal_vertical_ : view.view_signal_horizontal_;
				if (measure_cursor_1_ != null)
				{
					view_signal.cursor_1.enabled = measure_cursor_1_.Enabled;
					view_signal.cursor_1.view.color = measure_cursor_1_.Color;
					view_signal.cursor_1.view.size_pen = measure_cursor_1_.SizePen;

					view_signal.cursor_1.measure_sample_raw.font = GetSignalSampleRawMeasureFont();
					view_signal.cursor_1.measure_amplitude_raw.font = GetSignalAmplitudeRawMeasureFont();

					if (view_signal.cursor_1.measure_sample == null) view_signal.cursor_1.measure_sample = new List<CView.T_VIEW_Measure>();
					view_signal.cursor_1.measure_sample.Clear();
					measure = measure_cursor_1_.SignalSampleValue();
					foreach (CMeasure item in measure) view_signal.cursor_1.measure_sample.Add(new CView.T_VIEW_Measure { name = item.Name, font = item.Label.Font });

					if (view_signal.cursor_1.measure_amplitude == null) view_signal.cursor_1.measure_amplitude = new List<CView.T_VIEW_Measure>();
					view_signal.cursor_1.measure_amplitude.Clear();
					measure = measure_cursor_1_.SignalAmplitudeValue();
					foreach (CMeasure item in measure) view_signal.cursor_1.measure_amplitude.Add(new CView.T_VIEW_Measure { name = item.Name, font = item.Label.Font });
				}

				if (measure_cursor_2_ != null)
				{
					view_signal.cursor_2.enabled = measure_cursor_1_.Enabled;
					view_signal.cursor_2.view.color = measure_cursor_1_.Color;
					view_signal.cursor_2.view.size_pen = measure_cursor_1_.SizePen;

					view_signal.cursor_2.measure_sample_raw.font = GetSignalSampleRawMeasureFont();
					view_signal.cursor_2.measure_amplitude_raw.font = GetSignalAmplitudeRawMeasureFont();

					if (view_signal.cursor_2.measure_sample == null) view_signal.cursor_2.measure_sample = new List<CView.T_VIEW_Measure>();
					view_signal.cursor_2.measure_sample.Clear();
					measure = measure_cursor_2_.SignalSampleValue();
					foreach (CMeasure item in measure) view_signal.cursor_2.measure_sample.Add(new CView.T_VIEW_Measure { name = item.Name, font = item.Label.Font });

					if (view_signal.cursor_2.measure_amplitude == null) view_signal.cursor_2.measure_amplitude = new List<CView.T_VIEW_Measure>();
					view_signal.cursor_2.measure_amplitude.Clear();
					measure = measure_cursor_1_.SignalAmplitudeValue();
					foreach (CMeasure item in measure) view_signal.cursor_2.measure_amplitude.Add(new CView.T_VIEW_Measure { name = item.Name, font = item.Label.Font });
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView(CView view)
		{
			UpdateView_MeasureCursor_1(view);
			UpdateView_MeasureCursor_2(view);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_MeasureCursor_1(CView view)
		{
			CView.T_VIEW_Signal view_signal;

			if (view == null || measure_cursor_1_ == null) return;

			view_signal = orthogonal_data_format_orientation_ ? view.view_signal_vertical_ : view.view_signal_horizontal_;

			measure_cursor_1_.Enabled = view_signal.cursor_1.enabled;
			measure_cursor_1_.SetColor(view_signal.cursor_1.view.color);
			measure_cursor_1_.SizePen = view_signal.cursor_1.view.size_pen;

			SetSignalSampleRawMeasureFont(view_signal.cursor_1.measure_sample_raw.font);
			SetSignalAmplitudeRawMeasureFont(view_signal.cursor_1.measure_amplitude_raw.font);
			SetSignalSampleRawMeasureEnabled(view_signal.cursor_1.measure_sample_raw.enabled, 1);
			SetSignalAmplitudeRawMeasureEnabled(view_signal.cursor_1.measure_amplitude_raw.enabled, 1);

			if (view_signal.cursor_1.measure_sample != null)
				foreach (CView.T_VIEW_Measure item in view_signal.cursor_1.measure_sample) SetSignalSampleMeasureFont(item.name, item.font);

			if (view_signal.cursor_1.measure_amplitude != null)
				foreach (CView.T_VIEW_Measure item in view_signal.cursor_1.measure_amplitude) SetSignalAmplitudeMeasureFont(item.name, item.font);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_MeasureCursor_2(CView view)
		{
			CView.T_VIEW_Signal view_signal; 
			
			if (view == null || measure_cursor_2_ == null) return;
			{
				view_signal = orthogonal_data_format_orientation_ ? view.view_signal_vertical_ : view.view_signal_horizontal_;

				measure_cursor_2_.Enabled = view_signal.cursor_2.enabled;
				measure_cursor_2_.SetColor(view_signal.cursor_2.view.color);
				measure_cursor_2_.SizePen = view_signal.cursor_2.view.size_pen;

				SetSignalSampleRawMeasureFont(view_signal.cursor_2.measure_sample_raw.font);
				SetSignalAmplitudeRawMeasureFont(view_signal.cursor_2.measure_amplitude_raw.font);
				SetSignalSampleRawMeasureEnabled(view_signal.cursor_2.measure_sample_raw.enabled, 2);
				SetSignalAmplitudeRawMeasureEnabled(view_signal.cursor_2.measure_amplitude_raw.enabled, 2);

				if (view_signal.cursor_2.measure_sample != null)
					foreach (CView.T_VIEW_Measure item in view_signal.cursor_2.measure_sample) SetSignalSampleMeasureFont(item.name, item.font);

				if (view_signal.cursor_2.measure_amplitude != null)
					foreach (CView.T_VIEW_Measure item in view_signal.cursor_2.measure_amplitude) SetSignalAmplitudeMeasureFont(item.name, item.font);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void RawDataMeasureEnabled(bool data)
		{
			if (measure_cursor_2_ != null) measure_cursor_2_.SetRawDataMeasureEnabled(data);
			if (measure_cursor_1_ != null) measure_cursor_1_.SetRawDataMeasureEnabled(data);
			if (measure_dif_ != null) measure_dif_.SetRawDataMeasure(data);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font GetSignalSampleRawMeasureFont(Int32 id_cursor=0)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) return measure_cursor_2_.SignalSampleRawMeasureFont();
				return null;
			}
			else
			{
				if (measure_cursor_1_ != null) return measure_cursor_1_.SignalSampleRawMeasureFont();
				return null;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font GetSignalAmplitudeRawMeasureFont(Int32 id_cursor=0)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) return measure_cursor_2_.SignalAmplitudeRawMeasureFont();
				return null;
			}
			else
			{
				if (measure_cursor_1_ != null) return measure_cursor_1_.SignalAmplitudeRawMeasureFont();
				return null;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public List<CMeasure> GetSignalAmplitudeMeasure(Int32 id_cursor = 0)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) return measure_cursor_2_.SignalAmplitudeValue();
				return null;
			}
			else
			{
				if (measure_cursor_1_ != null) return measure_cursor_1_.SignalAmplitudeValue();
				return null;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public List<CMeasure> GetSignalSampleMeasure(Int32 id_cursor = 0)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) return measure_cursor_2_.SignalSampleValue();
				return null;
			}
			else
			{
				if (measure_cursor_1_ != null) return measure_cursor_1_.SignalSampleValue();
				return null;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font GetSignalSampleMeasureFont(String name, Int32 id_cursor=0)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) return measure_cursor_2_.SignalSampleMeasureFont(name);
				return null;
			}
			else
			{
				if (measure_cursor_1_ != null) return measure_cursor_1_.SignalSampleMeasureFont(name);
				return null;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font GetSignalAmplitudeMeasureFont(String name, Int32 id_cursor=0)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) return measure_cursor_2_.SignalAmplitudeMeasureFont(name);
				return null;
			}
			else
			{
				if (measure_cursor_1_ != null) return measure_cursor_1_.SignalAmplitudeMeasureFont(name);
				return null;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetSignalSampleRawMeasureFont(Font font)
		{
			if (font == null) return;
			if (measure_cursor_1_ != null) measure_cursor_1_.SignalSampleRawMeasureFont(font);
			if (measure_cursor_2_ != null) measure_cursor_2_.SignalSampleRawMeasureFont(font);
			if (measure_dif_ != null) measure_dif_.SampleRawMeasureFont(font);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetSignalAmplitudeRawMeasureFont(Font font)
		{
			if (font == null) return;
			if (measure_cursor_1_ != null) measure_cursor_1_.SignalAmplitudeRawMeasureFont(font);
			if (measure_cursor_2_ != null) measure_cursor_2_.SignalAmplitudeRawMeasureFont(font);
			if (measure_dif_ != null) measure_dif_.AmplitudeRawMeasureFont(font);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SetSignalSampleMeasureFont(String name, Font font)
		{
			bool result = false;

			if (font == null || name == null) return false;
			if (measure_cursor_1_ != null) result = measure_cursor_1_.SignalSampleMeasureFont(name, font) ? true : result;
			if (measure_cursor_2_ != null) result = measure_cursor_2_.SignalSampleMeasureFont(name, font) ? true : result;
			if (measure_dif_ != null) result = measure_dif_.SampleMeasureFont(name, font) ? true : result;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SetSignalAmplitudeMeasureFont(String name, Font font)
		{
			bool result = false;

			if (font == null || name == null) return false;
			if (measure_cursor_1_ != null) result = measure_cursor_1_.SignalAmplitudeMeasureFont(name, font) ? true : result;
			if (measure_cursor_2_ != null) result = measure_cursor_2_.SignalAmplitudeMeasureFont(name, font) ? true : result;
			if (measure_dif_ != null) result = measure_dif_.AmplitudeMeasureFont(name,font) ? true : result;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool GetSignalSampleRawMeasureEnabled(Int32 id_cursor)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) return measure_cursor_2_.SignalSampleRawMeasureEnabled();
				return false;
			}
			else
			{
				if (measure_cursor_1_ != null) return measure_cursor_1_.SignalSampleRawMeasureEnabled();
				return false;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool GetSignalAmplitudeRawMeasureEnabled(Int32 id_cursor)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) return measure_cursor_2_.SignalAmplitudeRawMeasureEnabled();
				return false;
			}
			else
			{
				if (measure_cursor_1_ != null) return measure_cursor_1_.SignalAmplitudeRawMeasureEnabled();
				return false;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool GetSignalSampleMeasureEnabled(String name, out bool data, Int32 id_cursor)
		{
			bool result = false;

			data = false;
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) result =  measure_cursor_2_.SignalSampleMeasureEnabled(name, out data);
			}
			else
			{
				if (measure_cursor_1_ != null) result = measure_cursor_1_.SignalSampleMeasureEnabled(name, out data);
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool GetSignalAmplitudeMeasureEnabled(String name, out bool data, Int32 id_cursor)
		{
			bool result = false;

			data = false;
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) result = measure_cursor_2_.SignalAmplitudeMeasureEnabled(name, out data);
			}
			else
			{
				if (measure_cursor_1_ != null) result = measure_cursor_1_.SignalAmplitudeMeasureEnabled(name, out data);
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetSignalSampleRawMeasureEnabled(bool data, Int32 id_cursor)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) measure_cursor_2_.SignalSampleRawMeasureEnabled(data);
			}
			else
			{
				if (measure_cursor_1_ != null) measure_cursor_1_.SignalSampleRawMeasureEnabled(data);
			}
			if (data) measure_dif_.SampleRawMeasureEnabled(measure_cursor_1_.SignalSampleRawMeasureEnabled() && measure_cursor_2_.SignalSampleRawMeasureEnabled());
			else measure_dif_.SampleRawMeasureEnabled(false);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetSignalAmplitudeRawMeasureEnabled(bool data, Int32 id_cursor)
		{
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) measure_cursor_2_.SignalAmplitudeRawMeasureEnabled(data);
			}
			else
			{
				if (measure_cursor_1_ != null) measure_cursor_1_.SignalAmplitudeRawMeasureEnabled(data);
			}
			if (data) measure_dif_.AmplitudeRawMeasureEnabled(measure_cursor_1_.SignalAmplitudeRawMeasureEnabled() && measure_cursor_2_.SignalAmplitudeRawMeasureEnabled());
			else measure_dif_.AmplitudeRawMeasureEnabled(false);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SetSignalSampleMeasureEnabled(String name, bool data, Int32 id_cursor)
		{
			bool measure_1, measure_2, result = false;
			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) result = measure_cursor_2_.SignalSampleMeasureEnabled(name, data);
			}
			else
			{
				if (measure_cursor_1_ != null) result = measure_cursor_1_.SignalSampleMeasureEnabled(name, data);
			}
			if (data)
			{
				measure_cursor_1_.SignalSampleMeasureEnabled(name, out measure_1);
				measure_cursor_2_.SignalSampleMeasureEnabled(name, out measure_2);
				measure_dif_.SampleMeasureEnabled(name, measure_1 && measure_2);
			}
			else measure_dif_.SampleMeasureEnabled(name, false);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SetSignalAmplitudeMeasureEnabled(String name, bool data, Int32 id_cursor)
		{
			bool measure_1, measure_2, result = false;

			if (id_cursor == 2)
			{
				if (measure_cursor_2_ != null) result = measure_cursor_2_.SignalAmplitudeMeasureEnabled(name, data);
			}
			else
			{
				if (measure_cursor_1_ != null) result = measure_cursor_1_.SignalAmplitudeMeasureEnabled(name, data);
			}
			if (data)
			{
				measure_cursor_1_.SignalAmplitudeMeasureEnabled(name, out measure_1);
				measure_cursor_2_.SignalAmplitudeMeasureEnabled(name, out measure_2);
				measure_dif_.AmplitudeMeasureEnabled(name, measure_1 && measure_2);
			}
			else measure_dif_.AmplitudeMeasureEnabled(name, false);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdateMeasurePosition()
		{
			Int32 panel_height, left = 0;
			Panel panel;

			if (MeasureCursor_1 != null)
			{
				while (panel_measures_cursor_1_.Controls.Count > 0) panel_measures_cursor_1_.Controls.RemoveAt(0);
				if (measure_cursor_1_.Enabled && (panel = measure_cursor_1_.GetPanelSignalMeasure()) != null)
				{
					panel_measures_cursor_1_.Controls.Add(panel);
					panel_measures_cursor_1_.Width = panel.Width;
					panel_measures_cursor_1_.Height = panel.Height;
					panel_measures_cursor_1_.Left = left;
					panel_measures_cursor_1_.Visible = true;
					left += panel.Width;
				}
				else panel_measures_cursor_1_.Visible = false;
			}
			if (MeasureCursor_2 != null)
			{
				while (panel_measures_cursor_2_.Controls.Count > 0) panel_measures_cursor_2_.Controls.RemoveAt(0);
				if (measure_cursor_2_.Enabled && (panel = measure_cursor_2_.GetPanelSignalMeasure()) != null)
				{
					panel_measures_cursor_2_.Controls.Add(panel);
					panel_measures_cursor_2_.Width = panel.Width;
					panel_measures_cursor_2_.Height = panel.Height;
					panel_measures_cursor_2_.Left = left + 3;
					panel_measures_cursor_2_.Visible = true;
					left += panel.Width;
				}
				else panel_measures_cursor_2_.Visible = false;
			}

			if (measure_dif_ != null)
			{
				while (panel_measures_diff_cursors_.Controls.Count > 0) panel_measures_diff_cursors_.Controls.RemoveAt(0);
				if (panel_measures_diff_cursors_.Enabled && (panel = measure_dif_.PanelMeasure) != null)
				{
					panel_measures_diff_cursors_.Controls.Add(panel);
					panel_measures_diff_cursors_.Width = panel.Width;
					panel_measures_diff_cursors_.Height = panel.Height;
					panel_measures_diff_cursors_.Left = left + 3;
					panel_measures_diff_cursors_.Visible = true;
					left += panel.Width;
				}
				else panel_measures_diff_cursors_.Visible = false;
			}

			//UpdateMeasureDiffCursor();

			panel_height = 0;
			if (panel_measures_cursor_1_ != null)
				panel_height = panel_measures_cursor_1_.Height > panel_height ? panel_measures_cursor_1_.Height : panel_height;
			if (panel_measures_cursor_2_ != null)
				panel_height = panel_measures_cursor_2_.Height > panel_height ? panel_measures_cursor_2_.Height : panel_height;
			if (panel_measures_diff_cursors_ != null)
				panel_height = panel_measures_diff_cursors_.Height > panel_height ? panel_measures_diff_cursors_.Height : panel_height;

			//panel_measures_cursor_1_.Left = panel_axis_y_.Width;
			//panel_measures_cursor_2_.Left = panel_measures_cursor_1_.Right + 2;
			//panel_measures_diff_cursors_.Left = panel_measures_cursor_2_.Right + 2;
			//UpdatePanelMeasurePosition();

			if (panel_height > 0)
			{
				panel_measures_.Height = panel_height + 2;
				panel_measures_.Visible = true;
			}
			else panel_measures_.Visible = false;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdatePanelMeasurePosition()
		{
			Int32 offset = 0;

			panel_measures_cursor_1_.Left = offset;
			if (measure_cursor_1_.Enabled) panel_measures_cursor_2_.Left = panel_measures_cursor_1_.Right + 2;
			else panel_measures_cursor_2_.Left = offset;
			panel_measures_diff_cursors_.Left = panel_measures_cursor_2_.Right + 2;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private ContextMenuStrip CreateMeasuresDiffCursorsContextMenu()
		{
			ContextMenuStrip result;

			result = new ContextMenuStrip();
			foreach (CMeasure item in measure_diff_)
			{
				result.Items.Add(item.Name, (Image)null, ToolStripDiff_OnCheckedChanged);
				(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UpdateCursorMeasureDiffMenu(ContextMenuStrip menu, List<T_CursorMeasureDiff> measure)
		{
			Int32 i;
			bool flag = false;

			foreach (ToolStripMenuItem item in menu.Items)
			{
				for (i = 0, flag = false; !flag && i < measure.Count; i++)
				{
					if (item.Text == measure[i].name)
					{
						item.Checked = measure[i].enabled;
						flag = true;
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public List<Panel> GetPanelMeasures()
		{
		List<Panel> result = new List<Panel>(); 
		Panel panel_measure;

			if (measure_cursor_1_ != null && (panel_measure = measure_cursor_1_.GetPanelSignalMeasure()) != null)
				result.Add(panel_measure);
			if (measure_cursor_2_ != null && (panel_measure = measure_cursor_2_.GetPanelSignalMeasure()) != null)
				result.Add(panel_measure);
			if (measure_dif_ != null && (panel_measure = measure_dif_.PanelMeasure) != null)
				result.Add(panel_measure);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void CanvasResize()
		{
			if (axis_x_ != null) axis_x_.Resize();
			if (axis_y_ != null) axis_y_.Resize();
			if (measure_cursor_1_ != null) measure_cursor_1_.SetPositionOnPixel();
			if (measure_cursor_2_ != null) measure_cursor_2_.SetPositionOnPixel();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void ImageAssociated_Vertical(CGraph_Image image)
		{
			image_associated_vertical_ = image;
			if (image_associated_vertical_ != null)
			{
				if (measure_cursor_1_ != null) 
					measure_cursor_1_.AddAssociatedCursor_YY(image_associated_vertical_.MeasureCursor_1);
				if (measure_cursor_2_ != null)
					measure_cursor_2_.AddAssociatedCursor_YY(image_associated_vertical_.MeasureCursor_2);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void AxisConfig(Panel panel_axis_x, Panel panel_axis_y)
		{
			if (OrthogonalDataFormatOrientation)
			{
				axis_x_ = new CAxis(panel_axis_x, UTGraph.Constants.AXIS_HORIZONTAL);
				axis_x_.SetDecimalPlaces(0);
				axis_x_.SetUnit("%");

				axis_y_ = new CAxis(panel_axis_y, UTGraph.Constants.AXIS_VERTICAL);
				axis_y_.SetDecimalPlaces(1);
				axis_y_.SetUnit("mm");
				axis_y_.LegendStartUp = true;
			}
			else
			{
				axis_y_ = new CAxis(panel_axis_x, UTGraph.Constants.AXIS_VERTICAL);
				axis_y_.SetDecimalPlaces(0);
				axis_y_.SetUnit("%");
				axis_y_.LegendStartUp = true;

				axis_x_ = new CAxis(panel_axis_y, UTGraph.Constants.AXIS_HORIZONTAL);
				axis_x_.SetDecimalPlaces(1);
				axis_x_.SetUnit("mm");
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void AxisConfig_X (String unit, Int32 decimal_places)
		{
			if (axis_x_ != null)
			{
				axis_x_.SetDecimalPlaces(decimal_places);
				axis_x_.SetUnit(unit);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void AxisConfig_Y(String unit, Int32 decimal_places)
		{
			if (axis_y_ != null)
			{
				axis_y_.SetDecimalPlaces(decimal_places);
				axis_y_.SetUnit(unit);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateAxis()
		{
			if (OrthogonalDataFormatOrientation)
			{
				//Grid(5, 4);
				if (axis_y_ != null) axis_y_.Config(MinValue(), MaxValue());
				if (axis_x_ != null) axis_x_.Config(MinAmplitudeValue, MaxAmplitudeValue);
				if (axis_x_ != null && axis_y_ != null) axis_x_.SetOffsetStart(axis_y_.Width);
			}
			else
			{
				//Grid(4, 5);
				if (axis_y_ != null) axis_y_.Config(MinAmplitudeValue, MaxAmplitudeValue);
				if (axis_x_ != null) axis_x_.Config(MinValue(), MaxValue());
				if (axis_x_ != null && axis_y_ != null) axis_x_.SetOffsetStart(axis_y_.Width);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config (Int32 min_amplitude_data, Int32 max_amplitude_data, float min_amplitude_value, float max_amplitude_value, float acq_start_time, float acq_start_distance, float acq_end_time, float acq_end_distance, float[] coordinate_samples_time, float[] coordinate_samples_distance, bool update, bool unit_time)
		{
			unit_time_ = unit_time;
			if (coordinate_samples_time == null) return E.Log(E.PARAMETER);
            if (coordinate_samples_distance == null) return E.Log(E.PARAMETER);
            min_amplitude_data_ = min_amplitude_data;
			max_amplitude_data_ = max_amplitude_data;
			min_amplitude_value_ = min_amplitude_value;
			max_amplitude_value_ = max_amplitude_value;

			acq_start_time_ = acq_start_time;
			acq_start_distance_ = acq_start_distance;
			acq_end_time_ = acq_end_time;
			acq_end_distance_ = acq_end_distance;

   //         min_range_value_ = min_range_value;
			//max_range_value_ = max_range_value;
			n_amplitude_data_ = max_amplitude_data_ - min_amplitude_data_;

			if (coordinate_samples_time.Length > 0)
			{
                coordinate_samples_time_ = new float[coordinate_samples_time.Length];
                coordinate_samples_time.CopyTo(coordinate_samples_time_, 0);
                n_samples_ = coordinate_samples_time_.Length;
            }

			if (coordinate_samples_distance.Length > 0)
			{
				coordinate_samples_distance_ = new float[coordinate_samples_distance.Length];
				coordinate_samples_distance.CopyTo(coordinate_samples_distance_, 0);
				if (coordinate_samples_time_.Length > 0 && coordinate_samples_time_.Length != coordinate_samples_distance_.Length)
                    return E.Log(E.PARAMETER);
            }

			start_paint_sample_ = 0;
			end_paint_sample_ = n_samples_ - 1;
			n_paint_samples_ = n_samples_;

			lines_.Config_ImageRange(min_amplitude_data_, max_amplitude_data_, n_samples_, orthogonal_data_format_orientation_);
			
			if (OrthogonalDataFormatOrientation)
			{
				circles_.RangeValue_Y(MinRange, MaxRange);
				circles_.RangeValue_X(min_amplitude_value_, max_amplitude_value_);
				circles_.RangeData_Y(0, n_samples_);
				circles_.RangeData_X(min_amplitude_data_, max_amplitude_data_);
			}
			else
			{
				circles_.RangeValue_X(MinRange, MaxRange);
				circles_.RangeValue_Y(min_amplitude_value_, max_amplitude_value_);
				circles_.RangeData_X(0, n_samples_);
				circles_.RangeData_Y(min_amplitude_data_, max_amplitude_data_);
			}

			curves_.RangeValue_X(MinRange, MaxRange);
			curves_.RangeValue_Y(min_amplitude_value_, max_amplitude_value_);

			UpdateAxis();

			if (measure_cursor_1_ != null)
			{
				measure_cursor_1_.SetMeasureRawLabelSize(min_amplitude_data_, max_amplitude_data_, 0, n_paint_samples_);
				//if (orthogonal_data_format_orientation_) measure_cursor_1_.SetPositionOnPixel(min_amplitude_data_ + n_amplitude_data_ / 3, n_paint_samples_ / 3);
				//else measure_cursor_1_.SetPositionOnPixel(n_paint_samples_ / 3, min_amplitude_data_ + n_amplitude_data_ / 3);
			}
			if (measure_cursor_2_ != null)
			{
				measure_cursor_2_.SetMeasureRawLabelSize(min_amplitude_data_, max_amplitude_data_, 0, n_paint_samples_);
				//if (orthogonal_data_format_orientation_) measure_cursor_2_.SetPositionOnPixel(min_amplitude_data_ + 2 * n_amplitude_data_ / 3, 2 * n_paint_samples_ / 3);
				//else measure_cursor_2_.SetPositionOnPixel(2 * n_paint_samples_ / 3, min_amplitude_data_ + 2 * n_amplitude_data_ / 3); 
			}
			if (measure_dif_ != null) measure_dif_.SetRangeRaw(min_amplitude_data_, max_amplitude_data_, 0, n_paint_samples_);
			UpdateMeasureDifference();
			UpdateMeasurePosition();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void AddSampleValue(String name, String unit, Int32 decimal_places, float min_value, float max_value)
		{
			if (name == Constants.MEASURE_Time)
			{
                if (coordinate_samples_time_.Length > 0)
                {
                    if (end_paint_sample_ < coordinate_samples_time_.Length) max_value = coordinate_samples_time_.Last() + acq_start_time_;
                    if (start_paint_sample_ < coordinate_samples_time_.Length) min_value = coordinate_samples_time_.First() + acq_start_time_;
                }
            }
            else
			{
                if (coordinate_samples_distance_.Length > 0)
                {
                    if (end_paint_sample_ < coordinate_samples_distance_.Length) max_value = coordinate_samples_distance_.Last() + acq_start_distance_;
                    if (start_paint_sample_ < coordinate_samples_distance_.Length) min_value = coordinate_samples_distance_.First() + acq_start_distance_;
                }
            }
            if (measure_cursor_1_ != null)
				measure_cursor_1_.AddSignalSampleMeasure(name, unit, decimal_places, min_value, max_value);
			if (measure_cursor_2_ != null)
				measure_cursor_2_.AddSignalSampleMeasure(name, unit, decimal_places, min_value, max_value);
			if (measure_dif_ != null)
				measure_dif_.AddSampleMeasure(name, unit, decimal_places, min_value, max_value);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void AddAmplitudeValue(String name, String unit, Int32 decimal_places, float min_value, float max_value)
		{
			if (measure_cursor_1_ != null)
				measure_cursor_1_.AddSignalAmplitudeMeasure(name, unit, decimal_places, min_value, max_value);
			if (measure_cursor_2_ != null)
				measure_cursor_2_.AddSignalAmplitudeMeasure(name, unit, decimal_places, min_value, max_value);
			if (measure_dif_ != null)
				measure_dif_.AddAmplitudeMeasure(name, unit, decimal_places, min_value, max_value);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetAmplitudeUnit(String name, String unit)
		{
			if (measure_cursor_1_ != null) measure_cursor_1_.SetSignalAmplitudeMeasureUnit(name, unit);
			if (measure_cursor_2_ != null) measure_cursor_2_.SetSignalAmplitudeMeasureUnit(name, unit);
			if (measure_dif_ != null) measure_dif_.SetAmplitudeMeasureUnit(name, unit);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void RangeConfig(float min_range_value, float max_range_value, String unit)
		{
			if (unit != "mm")
			{
				if (OrthogonalDataFormatOrientation)
				{
					circles_.RangeValue_Y(acq_start_distance_, acq_end_distance_);
					axis_y_.Config(acq_start_distance_, acq_end_distance_);
					axis_y_.SetUnit(unit);
				}
				else
				{
					circles_.RangeValue_X(acq_start_distance_, acq_end_distance_);
					axis_x_.Config(acq_start_distance_, acq_end_distance_);
					axis_x_.SetUnit(unit);
				}
				curves_.RangeValue_X(acq_start_distance_, acq_end_distance_);
			}
            else
			{
                if (OrthogonalDataFormatOrientation)
                {
                    circles_.RangeValue_Y(acq_start_time_, acq_end_time_);
                    axis_y_.Config(acq_start_time_, acq_end_time_);
                    axis_y_.SetUnit(unit);
                }
                else
                {
                    circles_.RangeValue_X(acq_start_time_, acq_end_time_);
                    axis_x_.Config(acq_start_time_, acq_end_time_);
                    axis_x_.SetUnit(unit);
                }
                curves_.RangeValue_X(acq_start_time_, acq_end_time_);
            }
            //min_range_value_ = min_range_value;
            //max_range_value_ = max_range_value;

            //if (OrthogonalDataFormatOrientation)
            //{
            //	circles_.RangeValue_Y(min_range_value_, max_range_value_);
            //	axis_y_.Config(min_range_value_, max_range_value_);
            //	axis_y_.SetUnit(unit);
            //}
            //else
            //{
            //	circles_.RangeValue_X(min_range_value_, max_range_value_);
            //	axis_x_.Config(min_range_value_, max_range_value_);
            //	axis_x_.SetUnit(unit);
            //}
            //curves_.RangeValue_X(min_range_value_, max_range_value_);			
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetOrthogonalDataFormatOrientation(bool data)
		{
			orthogonal_data_format_orientation_ = data;
			if (measure_cursor_1_ != null) measure_cursor_1_.OrthogonalDataFormatOrientation = data;
			if (measure_cursor_2_ != null) measure_cursor_2_.OrthogonalDataFormatOrientation = data;
			lines_.SetOrthogonalDataFormatOrientation(data);
			circles_.SetStartTop(data);
			curves_.SetStartTop(data);
			curves_.SetOrthogonalDataFormatOrientation(data);
			if (!data) axis_y_.LegendStartUp = false;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ClearLines()
		{
			lines_.Clear();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ClearCircles()
		{
			circles_.Clear();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LineDelete(String name)
		{
			lines_.Delete(name);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleDelete(String name)
		{
			circles_.Delete(name);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleDeleteGroup(String group)
		{
			circles_.DeleteGroup(group);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleDelete(Int32 id)
		{
			circles_.Delete(id);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CurveConfig(String name, Color color, Int32 pen_width)//, List<PointF> points)
		{
			return curves_.Config(name, color, pen_width);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 LineConfig(String name, Color color, Int32 pen_width, CLine.T_Line_Type start_type, CLine.T_Line_Type end_type, Point start_point, Point end_point, bool is_gate)
		{
			return lines_.Config(name, color, pen_width, start_type, end_type, start_point, end_point, is_gate);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleConfig(String name, String group, Color color, Int32 pen_width, CCircle.T_Circle_Type type, Int32 radius)
		{
		Int32 id_circle, result = 0;

			if ((id_circle = circles_.Config(name, group, color, pen_width, type, radius)) < 0) return E.Log(id_circle);
			if (OrthogonalDataFormatOrientation)
			{
				if ((result = circles_.RangeData_Y(0, n_samples_)) < 0) return E.Log(result);
				if ((result = circles_.RangeData_X(min_amplitude_data_, max_amplitude_data_)) < 0) return E.Log(result);
			}
			else
			{
				if ((result = circles_.RangeData_X(0, n_samples_)) < 0) return E.Log(result);
				if ((result = circles_.RangeData_Y(min_amplitude_data_, max_amplitude_data_)) < 0) return E.Log(result);
			}
			return id_circle;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleUpdateRangeData()
		{
			Int32 result = 0;

			if ((result = circles_.RangeData_X(min_amplitude_data_, max_amplitude_data_)) < 0) return E.Log(result);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleRangeValue_Y(float min, float max)
		{
			return circles_.RangeValue_Y(min, max);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleRangeValue_X(float min, float max)
		{
			return circles_.RangeValue_X(min, max);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleValue(Int32 id, PointF data)
		{
			return circles_.Value(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleValue(Int32 id, Int16 x, Int16 y)
		{
			return circles_.Value(id, x, y);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CirclePosition(String name, PointF data)
		{
			return circles_.Value(name, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 LineConfig_Range(String name, Point start_point, Point end_point)
		{
			lines_.Config_Range(name, start_point, end_point);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 LineConfig_Range(Int32 id, Point start_point, Point end_point)
		{
			lines_.Config_Range(id, start_point, end_point);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CirclePosition(Int32 id, Point center)
		{
			circles_.Value(id, center);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CirclePosition(String name, Point center)
		{
			circles_.Value(name, center);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LineConfig_Style(String name, Color color, Int32 pen_width, CLine.T_Line_Type start_type, CLine.T_Line_Type end_type)
		{
			lines_.Config_Style(name, color, pen_width, start_type, end_type);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleConfig_Style(String name, String group, Color color, Int32 pen_width, CCircle.T_Circle_Type type, Int32 radius)
		{
			circles_.Config_Style(name, group, color, pen_width, type, radius);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CurveRangeValue_Y(float min, float max)
		{
			return curves_.RangeValue_Y(min, max);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CurveRangeValue_X(float min, float max)
		{
			return curves_.RangeValue_X(min, max);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CircleVisible(String name, bool data)
		{
			circles_.Visible(name, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CircleVisible(Int32 id, bool data)
		{
			circles_.Visible(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CurveValue(Int32 id, List<PointF> data)
		{
			curves_.Value(id, data);			
		}

		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CurveVisible(String name, bool data)
		{
			curves_.Visible(name, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CurveVisible(Int32 id, bool data)
		{
			curves_.Visible(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void LineVisible(String name, bool data)
		{
			lines_.Visible(name, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void LineVisible(Int32 id, bool data)
		{
			lines_.Visible(id, data);
		}      
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render_int16(Int16[] data)
		{
			Int32 value, x, y, i, idx;

			if (points_ == null) return;
			if (n_amplitude_data_ == 0) return;

			if (data != null && picture_box_ != null)
			{
				points_.Clear();
				for (idx = 0, i = start_paint_sample_; idx < n_paint_samples_ && i < n_samples_ && i < data.Length && i <= end_paint_sample_; i++, idx++)
				{
					if (signed_data_) value = Convert.ToInt32(data[i] * sw_gain_);
					else
						value = Convert.ToInt32((ushort)data[i] * sw_gain_);

					if (orthogonal_data_format_orientation_)
					{
						y = Convert.ToInt32(picture_box_.Height * idx / n_paint_samples_);
						x = Convert.ToInt32(picture_box_.Width * (value - min_amplitude_data_) / n_amplitude_data_);
					}
					else
					{
						x = Convert.ToInt32(picture_box_.Width * idx / n_paint_samples_);
						y = picture_box_.Height - Convert.ToInt32(picture_box_.Height * (value - min_amplitude_data_) / n_amplitude_data_);
					}
					points_.Add(new Point(x, y));
				}
				data_ = data.Clone() as Int16[];
			}
			picture_box_.Refresh();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void RenderLines()
		{
			lines_.Render(picture_box_);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void RenderCircles()
		{
			circles_.Render(picture_box_);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void RenderCurves()
		{
			curves_.Render(picture_box_);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render_int16()
		{
			Render_int16(data_);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render_int8(SByte[] data)
		{
			Int32 value, x, y, i, idx;

			if (points_ == null) return;
			if (n_amplitude_data_ == 0) return;

			if (data != null && picture_box_ != null)
			{
				points_.Clear();
				for (idx = 0, i = start_paint_sample_; idx < n_paint_samples_ && i < n_samples_ && i < data.Length && i < end_paint_sample_; i++, idx++)
				{
					if (signed_data_)
					{
						//SByte kk = Convert.ToSByte(data[i]);
						value = Convert.ToInt32(Convert.ToSByte(data[i]) * sw_gain_);
					}						
					else
						value = Convert.ToInt32((ushort)data[i] * sw_gain_);

					if (orthogonal_data_format_orientation_)
					{
						y = Convert.ToInt32(picture_box_.Height * idx / (n_paint_samples_ - 1));
						x = Convert.ToInt32(picture_box_.Width * (value - min_amplitude_data_) / n_amplitude_data_);
					}
					else
					{
						x = Convert.ToInt32(picture_box_.Width * idx / (n_paint_samples_ - 1));
						y = picture_box_.Height - Convert.ToInt32(picture_box_.Height * (value - min_amplitude_data_) / n_amplitude_data_);
					}
					points_.Add(new Point(x, y));
				}
			}
			lines_.Render(picture_box_);
			circles_.Render(picture_box_);
			curves_.Render(picture_box_);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public void PaintEvent(object sender, PaintEventArgs e)
		{
			Pen pen;

			if (picture_box_ != null)
			{
				picture_box_.BackColor = back_color_;
				// Selector Cursor
				if (selector_cursor_ != null) selector_cursor_.Paint(e.Graphics, new Rectangle(0, 0, picture_box_.Width, picture_box_.Height));

				// Measure Cursor
				if (measure_cursor_1_ != null) measure_cursor_1_.Paint(e.Graphics, new Rectangle(0, 0, picture_box_.Width, picture_box_.Height));
				if (measure_cursor_2_ != null) measure_cursor_2_.Paint(e.Graphics, new Rectangle(0, 0, picture_box_.Width, picture_box_.Height));
			}

			if (points_.Count > 1) e.Graphics.DrawLines(new Pen(signal_color_, signal_width_), points_.ToArray());

			if (grid_visible_)
			{				
				pen = new Pen(grid_color_, grid_width_);
				pen.DashPattern = new float[] { 3.0F, 2.0F };
				foreach (Int32 item in axis_y_.LabelPosition)
				{
					e.Graphics.DrawLine(pen, 0, item, picture_box_.Width, item);
				}
				foreach (Int32 item in axis_x_.LabelPosition)
				{
					e.Graphics.DrawLine(pen, item - axis_y_.Width - 1, 0, item - axis_y_.Width - 1, picture_box_.Height);
				}
			}

			lines_.Paint(sender, e);
			circles_.Paint(sender, e);
			curves_.Paint(sender, e);

			if (axis_x_ != null) axis_x_.Paint();
			if (axis_y_ != null) axis_y_.Paint();
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public Int32 PaintRange (Int32 start_paint_sample, Int32 end_paint_sample)
		{
			if (start_paint_sample < end_paint_sample && end_paint_sample - start_paint_sample <= n_samples_)
			{
				start_paint_sample_ = start_paint_sample;
				end_paint_sample_ = end_paint_sample;
				n_paint_samples_ = end_paint_sample_ - start_paint_sample_;
				lines_.PaintRange(start_paint_sample, end_paint_sample);
				circles_.PaintRange(start_paint_sample, end_paint_sample);
				UpdateAxis();
				//Render_int16(data_);
				//picture_box_.Refresh();
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public float MinValue()
		{
			if (UnitTime)
			{
				if (start_paint_sample_ < coordinate_samples_time_.Length)
				{
					return coordinate_samples_time_[start_paint_sample_] + acq_start_time_;
				}
				else return 0;
			}
			else
			{
				if (start_paint_sample_ < coordinate_samples_distance_.Length)
				{
					return coordinate_samples_distance_[start_paint_sample_] + acq_start_distance_;
				}
				else return 0;
			}
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public float MaxValue()
		{
			if (UnitTime)
			{
				if (end_paint_sample_ < coordinate_samples_time_.Length)
				{
					return coordinate_samples_time_[end_paint_sample_] + acq_start_time_;
				}
				else return 0;
			}
			else
			{
				if (end_paint_sample_ < coordinate_samples_distance_.Length)
				{
					return coordinate_samples_distance_[end_paint_sample_] + acq_start_distance_;
				}
				else return 0;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void ZoomIn(Int32 x_center = -1, Int32 y_center = -1)
		{
			Int32 result;

			zoomed_factor_--;
			if ((result = Zoom(x_center, y_center)) < 0) zoomed_factor_ -= 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void ZoomOut(Int32 x_center = -1, Int32 y_center = -1)
		{
			Int32 result;

			if (zoomed_factor_ == 0) return;
			zoomed_factor_++;
			if ((result = Zoom(x_center, y_center)) < 0) zoomed_factor_ = 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void ZoomReset()
		{
			zoomed_factor_ = 0;
			Zoom();
			circles_.ZoomReset();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool PictureBox_MouseMove(object sender, MouseEventArgs e)
		{
			bool result = false;

			if (measure_cursor_1_ != null && (result = measure_cursor_1_.OnMouseMove(e.X, e.Y)))
			{
				picture_box_.Cursor = Cursors.Hand;
				UpdateMeasureDifference();
			}
			else if (measure_cursor_2_ != null && (result = measure_cursor_2_.OnMouseMove(e.X, e.Y)))
			{
				picture_box_.Cursor = Cursors.Hand;
				UpdateMeasureDifference();
			}
			else if (selector_cursor_ != null && (result = selector_cursor_.OnMouseMove(e.X, e.Y))) picture_box_.Cursor = Cursors.Hand;
			//else if (lines_.OnMouseMove(e.X, e.Y)) picture_box_.Cursor = Cursors.Hand;
			else picture_box_.Cursor = Cursors.Default;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool PictureBox_MouseDown(object sender, MouseEventArgs e)
		{
			bool result = false;

			if (measure_cursor_1_ != null && (result = measure_cursor_1_.OnMouseDown(e.X, e.Y))) picture_box_.Cursor = Cursors.Hand;
			else if (measure_cursor_2_ != null && (result = measure_cursor_2_.OnMouseDown(e.X, e.Y))) picture_box_.Cursor = Cursors.Hand;
			else if (selector_cursor_ != null && (result = selector_cursor_.OnMouseDown(e.X, e.Y))) picture_box_.Cursor = Cursors.Hand;
			else if (lines_.OnMouseDown(e.X, e.Y)) picture_box_.Cursor = Cursors.Hand;
			else picture_box_.Cursor = Cursors.Default;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool PictureBox_MouseUp(object sender, MouseEventArgs e)
		{
			bool result = false;

			if (measure_cursor_1_ != null) measure_cursor_1_.OnMouseUp();
			if (measure_cursor_2_ != null) measure_cursor_2_.OnMouseUp();
			if (selector_cursor_ != null) selector_cursor_.OnMouseUp();
			lines_.OnMouseUp();
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetSignedData(bool data)
		{
			signed_data_ = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 UpdateMeasureDifference()
		{
			float sample_1, sample_2, amplitude_1, amplitude_2;

			sample_1 = measure_cursor_1_.SignalMeasures.SampleRaw.Value;
			sample_2 = measure_cursor_2_.SignalMeasures.SampleRaw.Value;
			amplitude_1 = measure_cursor_1_.SignalMeasures.AmplitudeRaw.Value;
			amplitude_2 = measure_cursor_2_.SignalMeasures.AmplitudeRaw.Value;

			measure_dif_.SetSampleRaw(Math.Abs(Convert.ToInt32(sample_1 - sample_2)));
			measure_dif_.SetAmplitudeRaw(Math.Abs(Convert.ToInt32(amplitude_1 - amplitude_2)));

			return 0;
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void ToolStripDiff_OnCheckedChanged(object sender, EventArgs e)
		{
			ContextMenuStrip menu = null;
			Int32 i;
			bool flag = false;

			menu = menu_measures_diff_cursors_;
			if (menu != null)
			{
				for (i = 0; !flag && i < measure_diff_.Count; i++)
				{
					if (((ToolStripMenuItem)sender).Text == measure_diff_[i].Name)
						measure_diff_[i].Enabled = ((ToolStripMenuItem)sender).Checked;

				}
			}
			//UpdateCursorMeasureMenu();
			//UpdateMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Point PixelToPosition(Point pixel)
		{
			Point result = new Point(-1, -1);

			if (pixel.Y < 0) pixel.Y = 0;
			if (pixel.X < 0) pixel.X = 0;
			if (pixel.Y > picture_box_.Height) pixel.Y = picture_box_.Height;// - 1;
			if (pixel.X > picture_box_.Width) pixel.X = picture_box_.Width;// - 1;

			if (picture_box_ != null)
			{
				if (orthogonal_data_format_orientation_)
				{
					result.Y = Convert.ToInt32(pixel.Y * (n_paint_samples_ - 1) / picture_box_.Height);
					result.X = Convert.ToInt32(pixel.X * n_amplitude_data_ / picture_box_.Width + min_amplitude_data_);
				}
				else
				{
					result.X = Convert.ToInt32(pixel.X * (n_paint_samples_ - 1) / picture_box_.Width);
					result.Y = Convert.ToInt32((picture_box_.Height - pixel.Y) * n_amplitude_data_ / picture_box_.Height + min_amplitude_data_);
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Point PositionToPixel(Point position, bool position_zoom)
		{
			Point result = new Point(-1, -1);

			if (n_amplitude_data_ == 0) return result;

			if (picture_box_ != null)
			{
				if (orthogonal_data_format_orientation_)
				{
					if (position.Y >= n_paint_samples_) position.Y = n_paint_samples_ - 1;
					if (position.X >= n_amplitude_data_) position.X = n_amplitude_data_ - 1;
					//result.Y = Convert.ToInt32(picture_box_.Height * position.Y / (n_paint_samples_ - 1));
					result.Y = Convert.ToInt32(picture_box_.Height * position.Y / n_paint_samples_);
					result.X = Convert.ToInt32(picture_box_.Width * (position.X - min_amplitude_data_) / n_amplitude_data_);
				}
				else
				{
					if (position.X >= n_paint_samples_) position.X = n_paint_samples_ - 1;
					if (position.Y >= n_amplitude_data_) position.Y = n_amplitude_data_ - 1;
					//result.X = Convert.ToInt32(picture_box_.Width * position.Y / (n_paint_samples_ - 1));
					result.X = Convert.ToInt32(picture_box_.Width * position.X / n_paint_samples_);
					result.Y = picture_box_.Height - Convert.ToInt32(picture_box_.Height * (position.Y - min_amplitude_data_) / n_amplitude_data_);
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public int Zoom(Int32 start_sample = -1, Int32 end_sample = -1)
		{
			start_paint_sample_ = start_sample > 0 ? start_sample : 0;
			end_paint_sample_ = end_sample > 0 ? end_sample : n_samples_;
			if (end_paint_sample_ == start_paint_sample_) end_paint_sample_ = start_paint_sample_ + 1;
			n_paint_samples_ = end_paint_sample_ - start_paint_sample_;
			//Render_int16(data_);
			//picture_box_.Refresh();
			UpdateAxis();
            return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuSave(object sender, EventArgs e)
		{
			SaveFileDialog save_file_dialog = new SaveFileDialog();

			save_file_dialog.Filter = "bmp file (*.bmp)|*.bmp|txt files (*.txt)|*.txt";
			save_file_dialog.FilterIndex = 2;
			save_file_dialog.RestoreDirectory = true;
			save_file_dialog.OverwritePrompt = false;

			if (save_file_dialog.ShowDialog() == DialogResult.OK)
			{
				save_file_dialog.FileName = Path.ChangeExtension(save_file_dialog.FileName, "txt");
				if (File.Exists(save_file_dialog.FileName))
				{
					if (MessageBox.Show(String.Format("File '{0}' already exists, do you want to replace it?", save_file_dialog.FileName), "Confirm", MessageBoxButtons.YesNo) == DialogResult.No)
						return;
				}
				using (StreamWriter file = new StreamWriter(save_file_dialog.FileName))
				{
					if (signed_data_)
					{
                        foreach (Int16 item in data_)
                            file.Write(String.Format("{0} ", item));
                    }
					else
					{
						foreach (UInt16 item in data_)
							file.Write(String.Format("{0} ", item));
					}
                }

                if (picture_box_ != null)
				{
					save_file_dialog.FileName = Path.ChangeExtension(save_file_dialog.FileName, "bmp");
					if (File.Exists(save_file_dialog.FileName))
					{
						if (MessageBox.Show(String.Format("File '{0}' already exists, do you want to replace it?", save_file_dialog.FileName), "Confirm", MessageBoxButtons.YesNo) == DialogResult.No)
							return;
					}

					using (var bitmap = new Bitmap(picture_box_.Parent.Parent.Width, picture_box_.Parent.Parent.Height))
					{
						picture_box_.Parent.Parent.DrawToBitmap(bitmap, picture_box_.Parent.Parent.ClientRectangle);
						bitmap.Save(save_file_dialog.FileName, ImageFormat.Bmp);
					}
				}
			}
		}

		#endregion Private Methods

		#region Events Handle

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void EventUpdateCursors(object s, EventArgs e)
		{
			picture_box_.Refresh();
		}

		#endregion Events Handle

	}
}
