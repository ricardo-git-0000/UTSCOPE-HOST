using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.CompilerServices;
using System.Windows.Forms;
using UTGraph.TOOLS;
using static UTGraph.CSignal;

namespace UTGraph
{
	public class CGraph_Signal
	{
		#region Fields

		FormSignalConfig form_config_ = null;
		public List<CSignal> signals_ = new List<CSignal>();
		public PictureBox picture_box_ = null;
		public Bitmap image_ = null;
        private bool unit_time_ = false;

		private Panel panel_main_ = null;

		public Int32 line_x_values_ = 0;

		private Int32 x_grid_ = 5;
		private Int32 y_grid_ = 5;

		private Button button_config_ = null;
		private Panel panel_image_ = null;
		private Panel panel_axis_x_ = null;
		private Panel panel_axis_y_ = null;
		private Panel panel_top_ = null;
		private Panel panel_title_ = null;
		private Panel panel_top_user_1_ = null;
		private Panel panel_top_user_2_ = null;
		private Panel panel_measures_ = null;
		private Panel panel_measures_cursor_1_ = null;
		private Panel panel_measures_cursor_2_ = null;
		private Panel panel_measures_diff_cursors_ = null;
		private Label label_title_ = null;

		private Font title_font_ = new Font("Arial", 14, FontStyle.Bold, GraphicsUnit.Pixel);

		protected bool orthogonal_data_format_orientation_ = false;

		private Int32 id_vch_ = -1;

		private bool raw_data_enabled_ = false;

		public CView view_ = null;

		#endregion Fields

		#region Properties

		public String Title { set => label_title_.Text = value; }

		public CCursor MeasureCursor_1 { get => signals_[0].MeasureCursor_1; }
		public CCursor MeasureCursor_2 { get => signals_[0].MeasureCursor_2; }
		public CCursor SelectorCursor { get => signals_[0].SelectorCursor; }
		public Int32 IdVch { get => id_vch_; }

		public Panel PanelMain { get => panel_main_; }
		public Panel PanelMeasures { get => panel_measures_; }
		public Panel PanelTop { get => panel_top_; }

		public Panel PanelTopUser_1 { get => panel_top_user_1_; }
		public Panel PanelTopUser_2 { get => panel_top_user_2_; }
		public FormSignalConfig FormConfig { get => form_config_; }
		public CView View { get => view_; set => view_ = value; }


		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CGraph_Signal(Panel panel_main, Int32 id_vch, bool orthogonal_data_format_orientation, CView view)
        {
			List<Panel> panel_measures = new List<Panel>();

			id_vch_ = id_vch;
			view_ = view;
			//points_ = new List<Point>();
			//line_points_ = new List<Point>();

			panel_axis_x_ = new Panel
            {
                Dock = DockStyle.Bottom,
                Name = "panel_axis_x_",
				BorderStyle = BorderStyle.None,
				Height = 50,
                TabIndex = 0,
                TabStop = false
            };

            panel_axis_y_ = new Panel
            {
                Dock = DockStyle.Left,
				BorderStyle = BorderStyle.None,
				Name = "panel_axis_y_",
                Width = 50,
                TabIndex = 0,
                TabStop = false
            };

            panel_image_ = new Panel
            {
                Dock = DockStyle.Fill,
                Name = "panel_image_",
                TabIndex = 0,
                TabStop = false
            };

			panel_top_ = new Panel
			{
				Dock = DockStyle.Top,
				Name = "panel_top_",
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};

			panel_title_ = new Panel
			{
				Dock = DockStyle.Top,
				Name = "panel_title_",
				BackColor = Color.AliceBlue,
				Height = title_font_.Height + 10,
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};
            panel_title_.Resize += new EventHandler(PanelTitleResized);
            panel_top_.Controls.Add(panel_title_);

			button_config_ = new Button
			{
				Dock = DockStyle.Right,
				Name = "button_config_",
				TabIndex = 0,
				Text = "...",
				Width = 30,
				TabStop = false
			};
			button_config_.Click += new EventHandler(buttonConfig_Click);
			panel_top_.Controls.Add(button_config_);

			panel_top_user_1_ = new Panel
			{
				Dock = DockStyle.Top,
				Name = "panel_top_user_1_",
				//BackColor = Color.Black,
				Height = 20,//title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false,
				//Visible = false,
			};

			panel_top_user_2_ = new Panel
			{
				Dock = DockStyle.Top,
				Name = "panel_top_user_2_",
				//BackColor = Color.Black,
				Height = 20,//title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false,
				//Visible = false,
			};

			panel_measures_ = new Panel
			{
				Dock = DockStyle.Top,
				Name = "panel_measures_",
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};

			panel_measures_diff_cursors_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_measures_diff_cursors_",
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};

			label_title_ = new Label
            {
                Dock = DockStyle.None,
                Name = "panel_title_",
                Font = title_font_,
                AutoSize = false,
                Margin = new Padding(0, 0, 0, 0),
                Padding = new Padding(0, 0, 0, 0),
                TextAlign = ContentAlignment.TopCenter,
                BackColor = Color.Transparent,
                BorderStyle = BorderStyle.None,
                TabIndex = 0,
                TabStop = false,
                Location = new Point(0, 0),
            };
            panel_title_.Controls.Add(label_title_);

            picture_box_ = new PictureBox
            {
                SizeMode = PictureBoxSizeMode.AutoSize,
                Dock = DockStyle.Fill,
                Name = "picture_box_",
                BackColor = Color.White,
                TabIndex = 0,
                TabStop = false
            };
            ((ISupportInitialize)(picture_box_)).BeginInit();
            ((ISupportInitialize)(picture_box_)).EndInit();
			picture_box_.Paint += new PaintEventHandler(PictureBox_Paint);
			//picture_box_.MouseWheel += new MouseEventHandler(PictureBox_MouseWheel);
			picture_box_.SizeChanged += new EventHandler(PictureBox_SizeChanged);
			picture_box_.MouseMove += new MouseEventHandler(PictureBox_MouseMove);
			picture_box_.MouseDown += new MouseEventHandler(PictureBox_MouseDown);
			picture_box_.MouseUp += new MouseEventHandler(PictureBox_MouseUp);
            picture_box_.VisibleChanged += new EventHandler(PictureBox_VisibleChanged);

            panel_image_.Controls.Add(picture_box_);

			panel_main_ = panel_main;
			if (panel_main_ != null)
			{
				panel_main_.Controls.Add(panel_image_);
				panel_main_.Controls.Add(panel_axis_y_);
				panel_main_.Controls.Add(panel_axis_x_);
				//panel_main_.Controls.Add(panel_title_);
				panel_main_.Controls.Add(panel_measures_);
				panel_main_.Controls.Add(panel_top_user_1_);
				panel_main_.Controls.Add(panel_top_user_2_);
				panel_main_.Controls.Add(panel_top_);
			}

			orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;
		
			signals_.Add(new CSignal(orthogonal_data_format_orientation_, picture_box_));

			signals_[0].AxisConfig(panel_axis_x_, panel_axis_y_);

			UpdateMeasurePosition();

			panel_measures_.Controls.Add(signals_[0].PanelMeasures);
			panel_measures_.Width = signals_[0].PanelMeasures.Width;
			panel_measures_.Height = signals_[0].PanelMeasures.Height;

			ZoomReset();

			form_config_ = new FormSignalConfig(this, signals_[0], view_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void KeyPress(char key_char)
		{
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LoadView(CView view)
		{
			if (signals_.Count > 0) signals_[0].LoadView(view);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView(CView view)
		{
			view_ = view;
			foreach (CSignal item in signals_)
			{
				item.UpdateView(view);
			}
			UpdateMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_MeasureCursor_1(CView view)
		{
			view_ = view;
			foreach (CSignal item in signals_)
			{
				item.UpdateView_MeasureCursor_1(view);
			}
			UpdateMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_MeasureCursor_2(CView view)
		{
			view_ = view;
			foreach (CSignal item in signals_)
			{
				item.UpdateView_MeasureCursor_2(view);
			}
			UpdateMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void RawDataMeasureEnabled(bool data)
		{
			raw_data_enabled_ = data;
			foreach (CSignal item in signals_) item.RawDataMeasureEnabled(data);
			if (form_config_ != null && signals_.Count > 0) form_config_.RawDataMeasureEnabled(data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Color GetMeasureCursorColor(Int32 id_cursor, Int32 id_signal = 0)
		{
			Color result = Color.Black;
			if (id_signal < signals_.Count)
			{
				if (id_cursor == 2) result = signals_[id_signal].MeasureCursor_2.Color;
				else result = signals_[id_signal].MeasureCursor_1.Color;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool GetSignalEnabled(Int32 id_signal = 0)
		{
			bool result = false;
			if (id_signal < signals_.Count) result = signals_[id_signal].SignalEnabled;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Color GetSignalColor(Int32 id_signal = 0)
		{
			Color result = Color.Black;

			if (id_signal < signals_.Count) result = signals_[id_signal].SignalColor;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Color GetSignalBackColor(Int32 id_signal = 0)
		{
			Color result = Color.White;

			if (id_signal < signals_.Count) result = signals_[id_signal].BackColor;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 GetSignalSizePen(Int32 id_signal = 0)
		{
			Int32 result = 1;

			if (id_signal < signals_.Count) result = signals_[id_signal].SignalWidth;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetSignalSizePen(Int32  data, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count) signals_[id_signal].SignalWidth = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetSignalEnabled(bool data, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count) signals_[id_signal].SignalEnabled = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetSignalColor(Color data, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count) signals_[id_signal].SignalColor = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetSignalBackColor(Color data, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count) signals_[id_signal].BackColor = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetGridEnabled(bool data, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count) signals_[id_signal].GridVisible = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetGridColor(Color data, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count) signals_[id_signal].GridColor = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetGridSizePen(Int32 data, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count) signals_[id_signal].GridSizePen = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool GetGridEnabled(Int32 id_signal = 0)
		{
			bool result = false;

			if (id_signal < signals_.Count) result = signals_[id_signal].GridVisible;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Color GetGridColor(Int32 id_signal = 0)
		{
			Color result = Color.Gray;

			if (id_signal < signals_.Count) result = signals_[id_signal].GridColor;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 GetGridSizePen(Int32 id_signal = 0)
		{
			Int32 result = 1;

			if (id_signal < signals_.Count) result = signals_[id_signal].GridSizePen;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetMeasureCursorEnabled(bool data, Int32 id_cursor, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count)
			{
				if (id_cursor == 2) signals_[id_signal].MeasureCursor_2.Enabled = data;
				else signals_[id_signal].MeasureCursor_1.Enabled = data;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool GetMeasureCursorEnabled(Int32 id_cursor, Int32 id_signal = 0)
		{
			bool result = false;

			if (id_signal < signals_.Count)
			{
				if (id_cursor == 2) result = signals_[id_signal].MeasureCursor_2.Enabled;
				else result = signals_[id_signal].MeasureCursor_1.Enabled;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetMeasureCursorColor(Color color, Int32 id_cursor, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count)
			{
				if (id_cursor == 2) signals_[id_signal].MeasureCursor_2.SetColor(color);
				else signals_[id_signal].MeasureCursor_1.SetColor(color);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 GetMeasureCursorSizePen(Int32 id_cursor, Int32 id_signal = 0)
		{
			Int32 result = 1;
			if (id_signal < signals_.Count)
			{
				if (id_cursor == 2) result = signals_[id_signal].MeasureCursor_2.SizePen;
				else result = signals_[id_signal].MeasureCursor_1.SizePen;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetMeasureCursorSizePen(Int32 data, Int32 id_cursor, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count)
			{
				if (id_cursor == 2) signals_[id_signal].MeasureCursor_2.SizePen = data;
				else signals_[id_signal].MeasureCursor_1.SizePen = data;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Font GetSampleRawMeasureFont(Int32 id_signal = 0)
		{
			Font result = null;
			if (id_signal < signals_.Count) result = signals_[id_signal].GetSignalSampleRawMeasureFont();
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Font GetAmplitudeRawMeasureFont(Int32 id_signal = 0)
		{
			Font result = null;
			if (id_signal < signals_.Count) result = signals_[id_signal].GetSignalAmplitudeRawMeasureFont();
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool SetAmplitudeMeasureFont(String name, Font font, Int32 id_signal = 0)
		{
			bool result = false;

			if (id_signal < signals_.Count) result = signals_[id_signal].SetSignalAmplitudeMeasureFont(name, font);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool SetAmplitudeMeasureEnabled(String name, bool data, Int32 id_cursor, Int32 id_signal = 0)
		{
			bool result = false;

			if (id_signal < signals_.Count) result = signals_[id_signal].SetSignalAmplitudeMeasureEnabled(name, data, id_cursor);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool GetAmplitudeMeasureEnabled(String name, out bool data, Int32 id_cursor, Int32 id_signal = 0)
		{
			bool result = false;

			data = false;
			if (id_signal < signals_.Count) result = signals_[id_signal].GetSignalAmplitudeMeasureEnabled(name, out data, id_cursor);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool GetSampleMeasureEnabled(String name, out bool data, Int32 id_cursor, Int32 id_signal = 0)
		{
			bool result = false;

			data = false;
			if (id_signal < signals_.Count) result = signals_[id_signal].GetSignalSampleMeasureEnabled(name, out data, id_cursor);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool SetSampleMeasureFont(String name, Font font, Int32 id_signal = 0)
		{
			bool result = false;

			if (id_signal < signals_.Count) result = signals_[id_signal].SetSignalSampleMeasureFont(name, font);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool SetSampleMeasureEnabled(String name, bool data, Int32 id_cursor, Int32 id_signal = 0)
		{
			bool result = false;

			if (id_signal < signals_.Count) result = signals_[id_signal].SetSignalSampleMeasureEnabled(name, data, id_cursor);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public List<CMeasure> GetAmplitudeMeasures(Int32 id_signal = 0)
		{
			List<CMeasure> result = null;
			if (id_signal < signals_.Count) result = signals_[id_signal].GetSignalAmplitudeMeasure();
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public List<CMeasure> GetSampleMeasures(Int32 id_signal = 0)
		{
			List<CMeasure> result = null;
			if (id_signal < signals_.Count) result = signals_[id_signal].GetSignalSampleMeasure();
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool GetSignalSampleRawMeasureEnabled(Int32 id_cursor, Int32 id_signal = 0)
		{
			bool result = false;
			if (id_signal < signals_.Count) result = signals_[id_signal].GetSignalSampleRawMeasureEnabled(id_cursor);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool GetSignalAmplitudeRawMeasureEnabled(Int32 id_cursor, Int32 id_signal = 0)
		{
			bool result = false;
			if (id_signal < signals_.Count) result = signals_[id_signal].GetSignalAmplitudeRawMeasureEnabled(id_cursor);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public CSignal GetSignal(Int32 id_signal)
		{
			CSignal result = null;
			if (id_signal < signals_.Count) result = signals_[id_signal];
			return result;			
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void AxisConfig_X(String unit, Int32 decimal_places, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count) signals_[id_signal].AxisConfig_X(unit, decimal_places);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void AxisConfig_Y(String unit, Int32 decimal_places, Int32 id_signal = 0)
		{
			if (id_signal < signals_.Count) signals_[id_signal].AxisConfig_Y(unit, decimal_places);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config(Int32 min_amplitude_data, Int32 max_amplitude_data, float min_amplitude_value, float max_amplitude_value, float acq_start_time, float acq_start_distance, float acq_end_time, float acq_end_distance, float[] coordinate_samples_time, float[] coordinate_samples_distance, Int32 id_signal = 0, bool update = true, bool unit_time = false)
		{
			unit_time_ = unit_time;
			if (id_signal == 0 && signals_.Count == 0)
			{ 
				signals_.Add(new CSignal(orthogonal_data_format_orientation_, picture_box_));
				signals_[signals_.Count-1].Config(min_amplitude_data, max_amplitude_data, min_amplitude_value, max_amplitude_value, acq_start_time, acq_start_distance, acq_end_time, acq_end_distance, coordinate_samples_time, coordinate_samples_distance, update, unit_time_);
			}
			else if (id_signal < signals_.Count)
				signals_[id_signal].Config (min_amplitude_data, max_amplitude_data, min_amplitude_value, max_amplitude_value, acq_start_time, acq_start_distance, acq_end_time, acq_end_distance, coordinate_samples_time, coordinate_samples_distance, update, unit_time_);
			else return E.Log(E.ID_SIGNAL);
			return E.NONE;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Horizontal(bool data)
		{
			orthogonal_data_format_orientation_ = !data;
			foreach (CSignal signal in signals_)
			{
				signal.SetOrthogonalDataFormatOrientation(!data);
				if (data)
				{
					signal.AxisConfig_X("mm", 1);
					signal.AxisConfig_Y("%", 0);
				}
				else
				{
					signal.AxisConfig_X("%", 0);
					signal.AxisConfig_Y("mm", 1);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ClearLines(Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count)
				signals_[id_signal].ClearLines();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ClearCircles(Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count)
				signals_[id_signal].ClearCircles();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 CurveConfig(String name, Color color, Int32 pen_width, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) return signals_[id_signal].CurveConfig(name, color, pen_width);
			else return E.Log(E.ID_SIGNAL);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 LineConfig(String name, Color color, Int32 pen_width, CLine.T_Line_Type start_type, CLine.T_Line_Type end_type, Point start_line, Point end_line, Int32 id_signal, bool is_gate = false)
		{
			if (id_signal >= 0 && id_signal < signals_.Count)
				return signals_[id_signal].LineConfig(name, color, pen_width, start_type, end_type, start_line, end_line, is_gate);
			else return E.Log(E.ID_SIGNAL);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleConfig(String name, String group, Color color, Int32 pen_width, CCircle.T_Circle_Type type, Int32 radius, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count)
				return signals_[id_signal].CircleConfig(name, group, color, pen_width, type, radius);
			else return E.Log(E.ID_SIGNAL);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleRangeValue_Y(float min, float max, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) return signals_[id_signal].CircleRangeValue_Y(min, max);
			else return E.Log(E.ID_SIGNAL);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleRangeValue_X(float min, float max, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) return signals_[id_signal].CircleRangeValue_X(min, max);
			else return E.Log(E.ID_SIGNAL);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleValue(int id,  Int16 x, Int16 y, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) return signals_[id_signal].CircleValue(id, x, y);
			else return E.Log(E.ID_SIGNAL);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleValue(int id, PointF data, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) return signals_[id_signal].CircleValue(id, data);
			else return E.Log(E.ID_SIGNAL);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CirclePosition(String name, PointF center, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].CirclePosition(name, center);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleDelete(Int32 id, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].CircleDelete(id);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleDelete(String name, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].CircleDelete(name);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleDeleteGroup(String group, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].CircleDeleteGroup(group);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LineConfig_Style(String name, Color color, Int32 pen_width, CLine.T_Line_Type start_type, CLine.T_Line_Type end_type, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count)
				signals_[id_signal].LineConfig_Style (name, color, pen_width, start_type, end_type);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleConfig_Style(String name, String group, Color color, Int32 pen_width, CCircle.T_Circle_Type type, Int32 radius, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count)
				signals_[id_signal].CircleConfig_Style(name, group, color, pen_width, type, radius);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LineConfig_Range(String name, Point start_line, Point end_line, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count)
				signals_[id_signal].LineConfig_Range(name, start_line, end_line);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LineConfig_Range(Int32 id, Point start_line, Point end_line, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count)
				signals_[id_signal].LineConfig_Range(id, start_line, end_line);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 CurveRangeValue_Y(float min, float max, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) return signals_[id_signal].CurveRangeValue_Y(min, max);
			else return E.Log(E.ID_SIGNAL);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 CurveRangeValue_X(float min, float max, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) return signals_[id_signal].CurveRangeValue_X(min, max);
			else return E.Log(E.ID_SIGNAL);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CurveValue(int id, List<PointF> data, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].CurveValue(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CurveVisible(String name, bool data, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].CurveVisible(name, data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CurveVisible(int id, bool data, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].CurveVisible(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LineVisible(String name, bool data, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].LineVisible(name, data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LineVisible(int id, bool data, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].LineVisible(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleVisible(String name, bool data, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].CircleVisible(name, data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CircleVisible(int id, bool data, Int32 id_signal)
		{
			if (id_signal >= 0 && id_signal < signals_.Count) signals_[id_signal].CircleVisible(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool Visible()
		{
			bool result = false;

			if (picture_box_ != null && panel_main_ != null) result = picture_box_.Visible && panel_main_.Visible;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Visible(bool data)
		{
			if (picture_box_ != null) picture_box_.Visible = data;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 X_LineRange(float min_value, float max_value, Int32 n_values)
		{
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 Y_LineRange(float min_value, float max_value, Int32 n_values)
		{
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Grid(Int32 x_grid, Int32 y_grid)
        {
            x_grid_ = x_grid;
            y_grid_ = y_grid;
        }
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render_int16(Int16[] data, Int32 id_signal = 0)
		{
			if (picture_box_ != null && !picture_box_.Visible) return;
			if (panel_main_ != null && !panel_main_.Visible) return;

			if (data != null && id_signal < signals_.Count)
			{
				signals_[id_signal].Render_int16(data);
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render_int8(SByte[] data, Int32 id_signal = 0)
		{
			if (picture_box_ != null && !picture_box_.Visible) return;
			if (panel_main_ != null && !panel_main_.Visible) return;

			if (data != null && id_signal < signals_.Count)
			{
				signals_[id_signal].Render_int8(data);
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void PaintRange(Int32 start_paint_sample, Int32 end_paint_sample, Int32 id_signal)
		{
			if (id_signal < signals_.Count)
				signals_[id_signal].PaintRange(start_paint_sample, end_paint_sample);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void SetSignedData(bool data, Int32 id_signal)
		{
			if (id_signal < signals_.Count) signals_[id_signal].SetSignedData(data);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void RangeConfig(float min_range_value, float max_range_value, String unit, Int32 id_signal = 0)
		{
			if (signals_ != null && id_signal < signals_.Count)
				signals_[id_signal].RangeConfig(min_range_value, max_range_value, unit);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetAmplitudeUnit(String name, String unit, Int32 id_signal = 0)
		{
			if (signals_ != null && id_signal < signals_.Count)
				signals_[id_signal].SetAmplitudeUnit(name, unit);
			if (form_config_ != null && signals_.Count > 0) form_config_.UpdateMeasureControls(signals_[0]);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void AddAmplitudeValue(String name, String unit, Int32 decimal_places, float min_value, float max_value, Int32 id_signal = 0)
		{
			if (signals_ != null && id_signal < signals_.Count)
				signals_[id_signal].AddAmplitudeValue(name, unit, decimal_places, min_value, max_value);
			if (form_config_ != null && signals_.Count > 0) form_config_.UpdateMeasureControls(signals_[0]);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void AddSampleValue(String name, String unit, Int32 decimal_places, float min_value, float max_value, Int32 id_signal = 0)
		{
			if (signals_ != null && id_signal < signals_.Count)
				signals_[id_signal].AddSampleValue(name, unit, decimal_places, min_value, max_value);
			if (form_config_ != null && signals_.Count > 0) form_config_.UpdateMeasureControls(signals_[0]);
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void UpdatePanelMeasurePosition()
		{
			foreach (CSignal item in signals_) item.UpdatePanelMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdateMeasurePosition()
		{
			Int32 panel_height;

			if (signals_.Count > 0 && signals_[0] != null) signals_[0].UpdateMeasurePosition();
			//UpdateMeasureDiffCursor();

			panel_height = 0;
			if (panel_measures_cursor_1_ != null)
				panel_height = panel_measures_cursor_1_.Height > panel_height ? panel_measures_cursor_1_.Height : panel_height;
			if (panel_measures_cursor_2_ != null)
				panel_height = panel_measures_cursor_2_.Height > panel_height ? panel_measures_cursor_2_.Height : panel_height;
			if (panel_measures_diff_cursors_ != null)
				panel_height = panel_measures_diff_cursors_.Height > panel_height ? panel_measures_diff_cursors_.Height : panel_height;

			UpdatePanelMeasurePosition();

			if (panel_height > 0)
			{
				panel_measures_.Height = panel_height + 2;
				panel_measures_.Visible = true;
			}
			else panel_measures_.Visible = false;
			panel_measures_.Width = signals_[0].PanelMeasures.Width;
			panel_measures_.Height = signals_[0].PanelMeasures.Height;

			panel_measures_.Width = signals_[0].PanelMeasures.Width;
			panel_measures_.Height = signals_[0].PanelMeasures.Height;
		}
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        private void PictureBox_VisibleChanged(object sender, EventArgs e)
        {
            CanvasSizeChanged();
        }       
		// -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void CanvasSizeChanged()
		{
			if (picture_box_ != null && !picture_box_.Visible) return;
			if (panel_main_ != null && !panel_main_.Visible) return;

			if (picture_box_.Height > 0 && picture_box_.Width > 0)
			{
				foreach (CSignal item in signals_)
				{
					item.Render_int16();
					item.RenderCircles();
					item.RenderCurves();
					item.RenderLines();
                    item.CanvasResize();
                }
            }
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_SizeChanged(object sender, EventArgs e)
		{
			picture_box_.SizeChanged -= PictureBox_SizeChanged;
			CanvasSizeChanged();
			picture_box_.SizeChanged += new EventHandler(PictureBox_SizeChanged);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseMove(object sender, MouseEventArgs e)
		{
			bool flag_end = false;
			Int32 i;

			picture_box_.MouseMove -= PictureBox_MouseMove;
			for (i=0; !flag_end && i<signals_.Count; i++)
			{
				flag_end = signals_[i].PictureBox_MouseMove(sender, e);
			}
			picture_box_.MouseMove += new MouseEventHandler(PictureBox_MouseMove);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseDown(object sender, MouseEventArgs e)
		{
			bool flag_end = false;
			Int32 i;

			picture_box_.MouseDown -= PictureBox_MouseDown;
			for (i = 0; !flag_end && i < signals_.Count; i++)
			{
				flag_end = signals_[i].PictureBox_MouseDown(sender, e);
			}
			picture_box_.MouseDown += new MouseEventHandler(PictureBox_MouseDown);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseUp(object sender, MouseEventArgs e)
		{
			bool flag_end = false;
			Int32 i;

			picture_box_.MouseUp -= PictureBox_MouseUp;
			for (i = 0; !flag_end && i < signals_.Count; i++)
			{
				flag_end = signals_[i].PictureBox_MouseUp(sender, e);
			}
			picture_box_.MouseUp += new MouseEventHandler(PictureBox_MouseUp);

		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseWheel(object sender, MouseEventArgs e)
		{
			picture_box_.MouseWheel -= PictureBox_MouseWheel;
			if (e.Delta < 0)
			{
				ZoomIn(e.X, e.Y);
			}
			else
			{
				ZoomOut(e.X, e.Y);
			}
			picture_box_.MouseWheel += new MouseEventHandler(PictureBox_MouseWheel);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_Paint(object sender, PaintEventArgs e)
        {
			foreach (CSignal signal in signals_)
			{
				signal.PaintEvent(sender, e);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Zoom(Int32 start_sample = -1, Int32 end_sample = -1)
		{
			foreach (CSignal signal in signals_)
			{
				signal.Zoom(start_sample, end_sample);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void ZoomIn(Int32 x_center = -1, Int32 y_center = -1)
		{
			foreach (CSignal signal in signals_)
			{
				signal.ZoomIn(x_center, y_center);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void ZoomOut(Int32 x_center = -1, Int32 y_center = -1)
		{
			foreach (CSignal signal in signals_)
			{
				signal.ZoomOut(x_center, y_center);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void ZoomReset()
		{
			foreach (CSignal signal in signals_)
			{
				signal.ZoomReset();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuZoomReset(object sender, EventArgs e)
		{
			ZoomReset();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuZoomIn(object sender, EventArgs e)
		{
			ZoomIn();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void buttonConfig_Click(object sender, EventArgs e)
		{
			if (form_config_ != null)
			{
				form_config_.ShowDialog();
			}
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void PanelTitleResized(object s, EventArgs e)
        {
            if (panel_title_ != null && label_title_ != null)
            {
                label_title_.Width = panel_title_.Width;
                label_title_.Height = panel_title_.Height;
            }
        }

        #endregion Private Methods
    }
}
