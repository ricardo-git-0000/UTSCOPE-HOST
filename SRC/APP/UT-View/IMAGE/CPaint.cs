using UTSCOPE_Wrapper;
using UTGraph;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using UTView.TOOLS;
using System.Drawing;
using System.Globalization;
using UTGraph.TOOLS;
using System.Security.Policy;

namespace UTView.IMAGE
{
	public class CPaint
	{
		#region Constants

		public const Int32 VERTICAL_ASCAN = 0;
		public const Int32 HORIZONTAL_ASCAN = 1;
		public const Int32 BSCAN = 2;
		public const Int32 CSCAN_AMPLITUDE = 3;
		public const Int32 CSCAN_POSITION = 4;

		#endregion Constants

		#region Fields

		private Panel panel_ascan_h_ = null;
		private Panel panel_ascan_v_ = null;
		private Panel panel_bscan_ = null;
		private Panel panel_cscan_ = null;
		private Panel panel_bscan_ascan_ = null;
		private Splitter splitter_bscan_vl_ = null;
		private Panel panel_cscan_top_ = null;
		private Panel panel_cscan_position_ = null;
		private Panel panel_cscan_amplitude_ = null;
		private Panel panel_cscan_attenuation_ = null;
		private TabControl tabcontrol_cscan_ = null;
		private CGraph_AScan ascan_v_ = null;
		private CGraph_AScan ascan_h_ = null;
		private CGraph_BScan bscan_ = null;
		private CGraph_CScan cscan_position_ = null;
		private CGraph_CScan cscan_amplitude_ = null;
		private CGraph_CScan cscan_attenuation_ = null;
		private bool data_format_rows_ = false;

		private Int32 idx_ascan_paint_ = 0;
		private Int32 idx_bscan_paint_ = 0;

		private Int32 n_samples_ = 0;
		private Int32 n_ascan_ = 0;
		private Int32 n_lines_aux_ = 0;
		private Int32 n_bscan_lines_ = 0;
		private Int16[] ascan_data_int16_ = null;
		private SByte[] ascan_data_int8_ = null;
		private Int16[] bscan_data_int16_ = null;
		private SByte[] bscan_data_int8_ = null;
		private Int16[] cscan_position_data_ = null;
		private Int16[] cscan_amplitude_data_int16_ = null;
		private SByte[] cscan_amplitude_data_int8_ = null;
		private bool bscan_data_int16_updated_ = false;
		private float[] tgc_time_ = null;
		private float[] tgc_gain_ = null;
		private Int32 ascan_data_format_ = 0;
		private Int32 hw_gate_data_format_ = 0;
		private bool view_bscan_enabled_ = true;
		private bool bscan_ascan_v_enabled_ = true;
		private bool bscan_ascan_h_enabled_ = true;
		private bool bscan_enabled_ = true;
		private bool view_ascan_vertical_enabled_ = true;

		private float distance_resolution_ = 0;
		private Int32 id_vch_;

        CGate.T_HWGate[] hw_gates_ascan_ = null;
        CGate.T_SWGate[] sw_gates_ascan_ = null;
		CGraph_CScan.T_ConfigGate[] hw_gates_cscan_ = null;
		CGraph_CScan.T_ConfigGate[] sw_gates_cscan_ = null;
		private CGraph_AScan.T_TGC tgc_;

		private bool acquiring_ = false;
		private bool no_paint_ = false;

		private String xml_app_file_ = null;
		private String xml_img_file_ = null;

		private CGraph_CScan.T_SelectedGate cscan_gate_amplitude_;
		private CGraph_CScan.T_SelectedGate cscan_gate_position_;

		private CView view_ = null;

		private UInt32 last_counter_ = 0;

		private Int16[] multiple_peak_ad_value_ = null;
		private float[] multiple_peak_value_ = null;
		private Int16[] multiple_position_ = null;
		private float[] multiple_position_time_ = null;
		private float[] multiple_position_distance_ = null;
		private Int32 n_peaks_ = 10;

        private Func<Int32, Int32, Int32, Int32> app_update_acquisition_data_ = null;

        #endregion Fields

        #region Properties

        public bool Acquiring { get => acquiring_; }
		public bool NoPaint { get => no_paint_; set => no_paint_ = value; }
		public Panel PanelAScan { get => panel_ascan_h_; }
		public Panel PanelBScan { get => panel_bscan_ascan_; }
		public Panel PanelCScan { get => panel_cscan_; }
		public CView View { get => view_; set => view_ = value; }
		public Int32 IdVCH { get => id_vch_; }

        public CGraph_BScan BScan { get => bscan_; }
        public CGraph_CScan CScan_Position { get => cscan_position_; }
        public CGraph_CScan CScan_Amplitude { get => cscan_amplitude_; }

        #endregion Properties

        #region Public Methods

        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public CPaint(String xml_app_file, String xml_img_file, Int32 id_vch, CView view)
		{

            //string archivoPal = @".\PALETTE\arco iris.pal";
            //string archivoXml = @".\PALETTE\arco iris.xml";
            //PalToXmlConverter.Convert(archivoPal,archivoXml);



            Int32 n_hw_gates, n_sw_gates;
            XMLAPPConfig xml = null;
			CSignal signal;

			id_vch_ = id_vch;
			xml_app_file_ = xml_app_file;
			xml_img_file_ = xml_img_file;
			view_ = view;

			if ((n_hw_gates = UTSCOPE.RangeSWGatesNumber()) > 0)
			{
				sw_gates_ascan_ = new CGate.T_SWGate[n_hw_gates];
				sw_gates_cscan_ = new CGraph_CScan.T_ConfigGate[n_hw_gates];
			}
			if ((n_sw_gates = UTSCOPE.RangeHWGatesNumber()) > 0)
			{
				hw_gates_ascan_ = new CGate.T_HWGate[n_sw_gates];
				hw_gates_cscan_ = new CGraph_CScan.T_ConfigGate[n_sw_gates];
			}

			panel_ascan_h_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_ascan_h_",
				TabIndex = 0,
				BorderStyle = BorderStyle.FixedSingle,
				TabStop = false
			};
			ascan_h_ = new CGraph_AScan(panel_ascan_h_, id_vch_, view_);
			ascan_h_.Horizontal(true);

#if (_BScan)
			panel_bscan_ascan_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_bscan_ascan_",
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};

			panel_bscan_ = new Panel
			{
				Dock = DockStyle.Fill,
				Name = "panel_bscan_",
				TabIndex = 0,
				BorderStyle = BorderStyle.FixedSingle,
				TabStop = false
			};
			panel_bscan_ascan_.Controls.Add(panel_bscan_);

			splitter_bscan_vl_ = new Splitter
			{
				Dock = DockStyle.Left,
				BackColor = SystemColors.ControlDarkDark,
				//Cursor = new Cursor(,

			};
			panel_bscan_ascan_.Controls.Add(splitter_bscan_vl_);

			panel_ascan_v_ = new Panel
			{
				Dock = DockStyle.Left,
				Name = "panel_ascan_v_",
				TabIndex = 0,
				BorderStyle = BorderStyle.FixedSingle,
				TabStop = false
			};
			panel_bscan_ascan_.Controls.Add(panel_ascan_v_);

			ascan_v_ = new CGraph_AScan(panel_ascan_v_, id_vch_, view_);
			bscan_ = new CGraph_BScan(panel_bscan_, id_vch_);
			bscan_.AddSignalAssociated_YY(ascan_v_.GetSignal(0));
			bscan_.AddSignalAssociated_XX(ascan_h_.GetSignal(0));
			if ((signal = ascan_v_.GetSignal(0)) != null) signal.ImageAssociated_Vertical(bscan_);
			bscan_.InterpolatorSelectVisible(true);
			bscan_.SetDataFormatRows(data_format_rows_);
			bscan_.SetAspectRatio(false);
			bscan_.SetPaletteRangeValue(UTSCOPE.RangeMinSignalAmplitude_FSH(), UTSCOPE.RangeMaxSignalAmplitude_FSH());
			bscan_.TrackBar_Y_Visible(false);
			bscan_.Title = "B-Scan";
			bscan_.SetUpdateAppPaintFunction(UpdatePaint_AScan);
#endif

#if (_CScan)
			panel_cscan_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_cscan_",
				//BackColor = Color.AliceBlue,
				//Height = title_font_.Height + 4,
				//Width = panel_cscan.Width / 2,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};

			tabcontrol_cscan_ = new TabControl
			{
				Appearance = TabAppearance.Buttons,
				Dock = DockStyle.Fill,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
			};
			tabcontrol_cscan_.TabPages.Clear();
			tabcontrol_cscan_.TabPages.Add(new TabPage("Amplitude"));
			tabcontrol_cscan_.TabPages.Add(new TabPage("Position"));
			//panel_cscan_.Controls.Add(tabcontrol_cscan_);

			panel_cscan_position_ = new Panel
			{
				Dock = DockStyle.Fill,
				Name = "panel_cscan_position_",
				//BackColor = Color.AliceBlue,
				//Height = title_font_.Height + 4,
				//Width = panel_cscan.Width / 2,
				TabIndex = 0,
				BorderStyle = BorderStyle.FixedSingle,
				TabStop = false
			};
			//panel_cscan_position_.Dock = DockStyle.Fill;
			//tabcontrol_cscan_.TabPages[1].Controls.Add(panel_cscan_position_);
			//panel_cscan_.Controls.Add(panel_cscan_position_);

			panel_cscan_amplitude_ = new Panel
			{
				Dock = DockStyle.Left,
				Name = "panel_cscan_amplitude_",
				//BackColor = Color.AliceBlue,
				//Height = title_font_.Height + 4,
				Width = panel_cscan_.Width / 2,
				TabIndex = 0,
				BorderStyle = BorderStyle.FixedSingle,
				TabStop = false
			};
			//panel_cscan_amplitude_.Dock = DockStyle.Fill;
			//tabcontrol_cscan_.TabPages[0].Controls.Add(panel_cscan_amplitude_);
			//panel_cscan_.Controls.Add(panel_cscan_amplitude_);

			cscan_position_ = new CGraph_CScan(panel_cscan_position_, id_vch_, SelectedGateEvent, true, UTGraph.Constants.CSCAN_POSITION);
			cscan_position_.Title = "C-Scan Position";
			cscan_position_.SetUpdateAppPaintFunction(UpdatePaint_BScan);
			//cscan_position_.SetAspectRatio(true);

			cscan_amplitude_ = new CGraph_CScan(panel_cscan_amplitude_, id_vch_, SelectedGateEvent, true, UTGraph.Constants.CSCAN_AMPLITUDE);
			cscan_amplitude_.Title = "C-Scan Amplitude";
			cscan_amplitude_.SetUpdateAppPaintFunction(UpdatePaint_BScan);
			//cscan_amplitude_.SetAspectRatio(true);
			//cscan_amplitude_.SetDataFormatRows(true);

			//if (cscan_amplitude_ != null && cscan_position_ != null)
			//{
			//	cscan_amplitude_.AddImageAssociated_YY(cscan_position_);
			//	cscan_position_.AddImageAssociated_YY(cscan_amplitude_);
			//	cscan_amplitude_.AddImageAssociated_XX(cscan_position_);
			//	cscan_position_.AddImageAssociated_XX(cscan_amplitude_);
			//}
			//if (bscan_ != null)
			//{
			//	if (cscan_amplitude_ != null)
			//	{
			//		bscan_.AddImageAssociated_XX(cscan_amplitude_);
			//		cscan_amplitude_.AddImageAssociated_XX(bscan_);
			//	}
			//	if (cscan_position_ != null)
			//	{
			//		bscan_.AddImageAssociated_XX(cscan_position_);
			//		cscan_position_.AddImageAssociated_XX(bscan_);
			//	}
			//}
#endif
			Update();
			Update_Gate();
			Update_GateStyle();
			Update_TGCStyle();

			//SetEnabledCScanTabs(true);
			//SetEnabledCScanTabs(false);
			LoadXML(xml_img_file_);

#if !(_HISTOGRAM)
			if (cscan_amplitude_ != null) cscan_amplitude_.HistogramEnabled(false);
			if (cscan_position_ != null) cscan_position_.HistogramEnabled(false);
			if (cscan_attenuation_ != null) cscan_attenuation_.HistogramEnabled(false);
#endif
			Array.Resize(ref multiple_peak_ad_value_, n_peaks_);
			Array.Resize(ref multiple_peak_value_, n_peaks_);
			Array.Resize(ref multiple_position_, n_peaks_);
			Array.Resize(ref multiple_position_time_, n_peaks_);
			Array.Resize(ref multiple_position_distance_, n_peaks_);
        }
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void AddImageAssociated_YY(CPaint paint)
		{
            if (paint != null)
            {
                if (cscan_amplitude_ != null && paint.CScan_Amplitude != null)
                {
                    cscan_amplitude_.AddImageAssociated_YY(paint.CScan_Amplitude, true);
                    paint.CScan_Amplitude.AddImageAssociated_YY(cscan_amplitude_, true);
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void AddImageAssociated_XX(CPaint paint)
        {
			if (paint != null)
			{
				if (cscan_amplitude_ != null && paint.CScan_Amplitude != null)
				{
                    cscan_amplitude_.AddImageAssociated_XX(paint.CScan_Amplitude, true);
                    paint.CScan_Amplitude.AddImageAssociated_XX(cscan_amplitude_, true);
                }
                if (bscan_ != null && paint.BScan != null)
                {
                    bscan_.AddImageAssociated_XX(paint.BScan, true);
                    paint.BScan.AddImageAssociated_XX(bscan_, true);
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void RemoveImageAssociated_YY(CPaint paint)
        {
            if (paint != null)
            {
                if (cscan_amplitude_ != null && paint.CScan_Amplitude != null)
                {
                    cscan_amplitude_.RemoveImageAssociated_YY(paint.CScan_Amplitude, true);
                    paint.CScan_Amplitude.RemoveImageAssociated_YY(cscan_amplitude_, true);
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void RemoveImageAssociated_XX(CPaint paint)
        {
            if (paint != null)
            {
                if (cscan_amplitude_ != null && paint.CScan_Amplitude != null)
                {
                    cscan_amplitude_.RemoveImageAssociated_XX(paint.CScan_Amplitude, true);
                    paint.CScan_Amplitude.RemoveImageAssociated_XX(cscan_amplitude_, true);
                }
                if (bscan_ != null && paint.BScan != null)
                {
                    bscan_.RemoveImageAssociated_XX(paint.BScan, true);
                    paint.BScan.RemoveImageAssociated_XX(bscan_, true);
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void SetUpdateAppPaintFunctionEnabled(bool data)
		{
			cscan_position_.SetUpdateAppPaintFunctionEnabled(data);
			cscan_amplitude_.SetUpdateAppPaintFunctionEnabled(data);
		}
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public void APP_UpdateAcquisitionData(Func<Int32, Int32, Int32, Int32> app_func)
        {
			app_update_acquisition_data_ = app_func;
            if (app_update_acquisition_data_ != null) app_update_acquisition_data_(GetAScanIndex(), GetBScanIndex(), IdVCH);
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 UpdatePaint(Int32 id_vch = -1)
		{
			Acquire();
			Paint();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 UpdatePaint_BScan()
		{
			Acquire_BScan();
			Paint_BScan();
            if (app_update_acquisition_data_ != null) app_update_acquisition_data_(GetAScanIndex(), GetBScanIndex(), IdVCH);
            return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void BScanEnabled(bool data)
		{
			view_bscan_enabled_ = data;
			PanelBScan.Visible = data;
			bscan_enabled_ = data;
			bscan_ascan_v_enabled_ = data && view_ascan_vertical_enabled_;
			bscan_ascan_h_enabled_ = data && !view_ascan_vertical_enabled_;
			if (bscan_ != null) bscan_.Visible(view_bscan_enabled_);
			if (view_bscan_enabled_) Acquire_BScan();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LoadView(CView view)
		{
			if (ascan_v_ != null) ascan_v_.LoadView(view);
			else if (ascan_h_ != null) ascan_h_.LoadView(view);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetStopStartAction(Action stop, Action start)
		{
			if (cscan_amplitude_ != null)
			{
				cscan_amplitude_.Stop = stop;
				cscan_amplitude_.Start = start;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void KeyPress(char key_char)
		{
			if (ascan_v_ != null) ascan_v_.KeyPress(key_char);
			if (ascan_h_ != null) ascan_h_.KeyPress(key_char);
			if (bscan_ != null) bscan_.KeyPress(key_char);
			if (cscan_position_ != null) cscan_position_.KeyPress(key_char);
			if (cscan_amplitude_ != null) cscan_amplitude_.KeyPress(key_char);
			if (cscan_attenuation_ != null) cscan_attenuation_.KeyPress(key_char);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView(CView view)
		{
			if (ascan_v_ != null) ascan_v_.UpdateView(view);
			if (ascan_h_ != null) ascan_h_.UpdateView(view);
			//if (bscan_ = null)
			//if (cscan_position_ = null)
			//if (cscan_amplitude_ = null)
			//if (cscan_attenuation_ = null)
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public String GetSelecetedGate(ref Int32 id, ref bool hw)
		{
			id = cscan_gate_amplitude_.id;
			hw = cscan_gate_amplitude_.hw;
			return cscan_gate_amplitude_.name;
		}	
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_MeasureCursor_1(CView view)
		{
			if (ascan_v_ != null) ascan_v_.UpdateView_MeasureCursor_1(view);
			if (ascan_h_ != null) ascan_h_.UpdateView_MeasureCursor_1(view);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_MeasureCursor_2(CView view)
		{
			if (ascan_v_ != null) ascan_v_.UpdateView_MeasureCursor_2(view);
			if (ascan_h_ != null) ascan_h_.UpdateView_MeasureCursor_2(view);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_HWGates(CView view)
		{
			if (ascan_v_ != null) ascan_v_.UpdateView_HWGates(view);
			if (ascan_h_ != null) ascan_h_.UpdateView_HWGates(view);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_SWGates(CView view)
		{
			if (ascan_v_ != null) ascan_v_.UpdateView_SWGates(view);
			if (ascan_h_ != null) ascan_h_.UpdateView_SWGates(view);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Reset()
		{
			idx_ascan_paint_ = 0;
			//idx_acq_paint_ = 0;
			acquiring_ = false;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void EnabledVerticalAScan(bool data)
		{
			if (splitter_bscan_vl_ != null) splitter_bscan_vl_.Visible = data;
			if (panel_ascan_v_ != null) panel_ascan_v_.Visible = data;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void SetEnabledCScanTabs(bool data)
		{
			if (panel_cscan_ == null) return;
			while (panel_cscan_.Controls.Count > 0) panel_cscan_.Controls.RemoveAt(0);
			if (data)
			{
				panel_cscan_.Controls.Add(tabcontrol_cscan_);
				panel_cscan_position_.Dock = DockStyle.Fill;
				panel_cscan_amplitude_.Dock = DockStyle.Fill;
				tabcontrol_cscan_.TabPages[0].Controls.Add(panel_cscan_amplitude_);
				tabcontrol_cscan_.TabPages[1].Controls.Add(panel_cscan_position_);
				panel_cscan_.SizeChanged -= PanelCScan_SizeChanged;
			}
			else
			{
				panel_cscan_position_.Dock = DockStyle.Fill;
				panel_cscan_.Controls.Add(panel_cscan_position_);
				panel_cscan_amplitude_.Dock = DockStyle.Left;
				panel_cscan_.Controls.Add(panel_cscan_amplitude_);
				panel_cscan_amplitude_.Width = panel_cscan_.Width / 2;
				panel_cscan_.SizeChanged += new EventHandler(PanelCScan_SizeChanged);
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Clear()
		{
			if (ascan_data_int16_ != null) Array.Clear(ascan_data_int16_, 0, ascan_data_int16_.Length);
			if (ascan_data_int8_ != null) Array.Clear(ascan_data_int8_, 0, ascan_data_int8_.Length);
			if (bscan_data_int16_ != null) Array.Clear(bscan_data_int16_, 0, bscan_data_int16_.Length);
			if (bscan_data_int8_ != null) Array.Clear(bscan_data_int8_, 0, bscan_data_int8_.Length);
			if (cscan_amplitude_data_int16_ != null) Array.Clear(cscan_amplitude_data_int16_, 0, cscan_amplitude_data_int16_.Length);
			if (cscan_amplitude_data_int8_ != null) Array.Clear(cscan_amplitude_data_int8_, 0, cscan_amplitude_data_int8_.Length);
			if (cscan_position_data_ != null) Array.Clear(cscan_position_data_, 0, cscan_position_data_.Length);
			bscan_data_int16_updated_ = false;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update()
		{
		Int32 result, n_samples, acq_mode;
		float[] coordinate_samples_distance = null;
        float[] coordinate_samples_time = null;
        float[] x_coordinate_entry_point_line = null;
		float[] z_coordinate_entry_point_line = null;
		float[] angle_entry_point_line = null;
		float[] coordinate_auxiliar_line = null;
		float acq_time, acq_distance;
		bool log_representation;

			ImageInterpolatorEnabled(false);
			try
			{
				Clear();
				if ((acq_mode = UTSCOPE.GetAcqMode(id_vch_)) < 0) return -1;
				log_representation = UTSCOPE.GetLogarithmicRepresentation(id_vch_);
                if ((n_samples = UTSCOPE.GetAScanDataNumber(id_vch_)) <= 0) return -1;
				if ((n_ascan_ = UTSCOPE.GetScanLinesTrigger()) <= 0) return -1;
				if ((n_lines_aux_ = UTSCOPE.GetScanLinesAuxiliar()) <= 0) return -1;
				if ((acq_time = UTSCOPE.GetAcqTime(id_vch_)) <= 0) return -1;
				if ((acq_distance = UTSCOPE.GetAcqDistance(id_vch_)) <= 0) return -1;
				if ((hw_gate_data_format_ = UTSCOPE.GetHWGateDataFormat()) < 0) return -1;
				if ((ascan_data_format_ = UTSCOPE.GetAScanDataFormat()) < 0) return -1;

                coordinate_samples_distance = new float[n_samples];
                coordinate_samples_time = new float[n_samples];
                x_coordinate_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();
				z_coordinate_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();
				angle_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();
				coordinate_auxiliar_line = Enumerable.Repeat((float)0, n_lines_aux_).ToArray();

                if ((result = UTSCOPE.GetSamplesTime(ref coordinate_samples_time, id_vch_)) < 0) return result;
                if ((result = UTSCOPE.GetSamplesDistance(ref coordinate_samples_distance, id_vch_)) < 0) return result;
				if ((result = UTSCOPE.GetTriggerEntryPoint(ref x_coordinate_entry_point_line)) < 0) return result;
				if ((result = UTSCOPE.GetAuxiliarEntryPoint(ref coordinate_auxiliar_line)) < 0) return result;

				n_samples_ = coordinate_samples_distance.Length;
				n_bscan_lines_ = x_coordinate_entry_point_line.Length;

				if (ascan_v_ != null)
				{
					if (ascan_data_format_ == 0)
					{
						if (ascan_data_int16_ == null || ascan_data_int16_.Length != n_samples_) Array.Resize(ref ascan_data_int16_, n_samples_);
					}
					else if (ascan_data_int8_ == null || ascan_data_int8_.Length != n_samples_) Array.Resize(ref ascan_data_int8_, n_samples_);

					if (UTSCOPE.GetLogarithmicRepresentation(id_vch_) || UTSCOPE.ALOG_GetEnabled())
					{
						ascan_v_.SetSignedData(true, 0);
						ascan_v_.SetAmplitudeUnit("dB");
						ascan_v_.AxisConfig_X("dB", 0);
					}
					else
					{
						ascan_v_.SetSignedData(acq_mode == 0 || log_representation, 0);
						ascan_v_.SetAmplitudeUnit("%");
						ascan_v_.AxisConfig_X("%", 0);
					}
					if ((result = ascan_v_.Config(UTSCOPE.RangeMinSignalAmplitude_AScan(id_vch_),
												UTSCOPE.RangeMaxSignalAmplitude_AScan(id_vch_),
												UTSCOPE.RangeMinSignalAmplitude_FSH(id_vch_),
												UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_),
												0,
												0,
												acq_time,
												acq_distance,
                                                coordinate_samples_time,
                                                coordinate_samples_distance)) < 0)
						return result;
					if ((result = ascan_v_.LineConfig(0, 100, 0, UTSCOPE.GetAcqTime(id_vch_))) < 0) return result;
				}
				if (ascan_h_ != null)
				{
					if (ascan_data_format_ == 0)
					{
						if (ascan_data_int16_ == null || ascan_data_int16_.Length != n_samples_) Array.Resize(ref ascan_data_int16_, n_samples_);
					}
					else if (ascan_data_int8_ == null || ascan_data_int8_.Length != n_samples_) Array.Resize(ref ascan_data_int8_, n_samples_);

					if (UTSCOPE.GetLogarithmicRepresentation(id_vch_) || UTSCOPE.ALOG_GetEnabled())
					{
						ascan_h_.SetSignedData(true, 0);
						ascan_h_.SetAmplitudeUnit("dB");
						ascan_h_.AxisConfig_Y("dB", 0);
					}
					else
					{
						ascan_h_.SetSignedData(acq_mode == 0 || log_representation, 0);
						ascan_h_.SetAmplitudeUnit("%");
						ascan_h_.AxisConfig_Y("%", 0);
					}
					if ((result = ascan_h_.Config(UTSCOPE.RangeMinSignalAmplitude_AScan(id_vch_),
												UTSCOPE.RangeMaxSignalAmplitude_AScan(id_vch_),
												UTSCOPE.RangeMinSignalAmplitude_FSH(id_vch_),
												UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_),
												0,
												0,
												acq_time,
												acq_distance,
                                                coordinate_samples_time,
                                                coordinate_samples_distance)) < 0)
						return result;
					if ((result = ascan_h_.LineConfig(0, 100, 0, UTSCOPE.GetAcqTime(id_vch_))) < 0) return result;
				}

				if (bscan_ != null)
				{
					bscan_.DisabledPaint = true;

                    if (ascan_data_format_ == 0)
					{
						if (bscan_data_int16_ == null || bscan_data_int16_.Length != n_samples_ * n_bscan_lines_)
						{
							Array.Resize(ref bscan_data_int16_, n_samples_ * n_bscan_lines_);
							bscan_data_int16_updated_ = false;
						}
					}
					else if (bscan_data_int8_ == null || bscan_data_int8_.Length != n_samples_ * n_bscan_lines_) Array.Resize(ref bscan_data_int8_, n_samples_ * n_bscan_lines_);

					if ((result = bscan_.ResizeData(x_coordinate_entry_point_line,
													z_coordinate_entry_point_line,
													angle_entry_point_line,
                                                    coordinate_samples_distance,
													x_coordinate_entry_point_line.First(),
													x_coordinate_entry_point_line.Last(),
													0,
													UTSCOPE.GetAcqDistance(id_vch_),
													(int)UTGraph.Constants.SCAN_Square)) < 0)
						return result;

					bscan_.SetPaletteRangeValue(UTSCOPE.RangeMinSignalAmplitude_FSH(id_vch_), UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_));
					if (UTSCOPE.GetLogarithmicRepresentation()) bscan_.SetPaletteUnitValue("dB");
					else bscan_.SetPaletteUnitValue("%");
					bscan_.SetSignalAmplitude(UTSCOPE.RangeMinSignalAmplitude_AScan(id_vch_), UTSCOPE.RangeMaxSignalAmplitude_AScan(id_vch_));
					if (UTSCOPE.GetLogarithmicRepresentation()) bscan_.SetSignedData(true);
					else bscan_.SetSignedData(acq_mode == 0 || log_representation);                  
                }
                if (cscan_amplitude_ != null)
                {
                    cscan_amplitude_.ClearImageAssociated_YY();
                    cscan_amplitude_.ClearImageAssociated_XX();
                }
                if (cscan_position_ != null)
                {
                    cscan_position_.ClearImageAssociated_YY();
                    cscan_position_.ClearImageAssociated_XX();
                }
                if (bscan_ != null) bscan_.ClearImageAssociated_XX();

                if (UTSCOPE.GetAuxiliarAxisEnabled())
				{
                    if (cscan_position_ != null)
                    {
                        if (cscan_position_data_ == null || cscan_position_data_.Length != n_lines_aux_ * n_bscan_lines_) Array.Resize(ref cscan_position_data_, n_lines_aux_ * n_bscan_lines_);

                        //calculo de los puntos d eentrada
                        if ((result = cscan_position_.ResizeData(n_bscan_lines_, n_lines_aux_, 0, UTSCOPE.GetScanResolutionTrigger(), 0, UTSCOPE.GetScanResolutionAuxiliar())) < 0)
                            return result;
                        cscan_position_.SetPaletteRangeValue(0, UTSCOPE.GetAcqDistance(id_vch_));
                        cscan_position_.SetPaletteUnitValue("mm");
                        cscan_position_.SetSignalAmplitude(0, n_samples);
                        cscan_position_.SetSignedData(false);
                    }
                    if (cscan_amplitude_ != null)
                    {
                        if (hw_gate_data_format_ == 0)
                        {
                            if (cscan_amplitude_data_int16_ == null || cscan_amplitude_data_int16_.Length != n_lines_aux_ * n_bscan_lines_) Array.Resize(ref cscan_amplitude_data_int16_, n_lines_aux_ * n_bscan_lines_);
                        }
                        else if (cscan_amplitude_data_int8_ == null || cscan_amplitude_data_int8_.Length != n_lines_aux_ * n_bscan_lines_) Array.Resize(ref cscan_amplitude_data_int8_, n_lines_aux_ * n_bscan_lines_);

                        //calculo de los puntos d eentrada
                        //if ((result = cscan_amplitude_.ResizeData(n_bscan_lines_, n_lines_aux_, 0, 1, 0, 1)) < 0)
						if ((result = cscan_amplitude_.ResizeData(n_bscan_lines_, n_lines_aux_, 0, UTSCOPE.GetScanResolutionTrigger(), 0, UTSCOPE.GetScanResolutionAuxiliar())) < 0)
								return result;
                        if (UTSCOPE.GetLogarithmicRepresentation() || UTSCOPE.ALOG_GetEnabled())
                        {
                            cscan_amplitude_.SetPaletteUnitValue("dB");
                            cscan_amplitude_.SetPaletteRangeValue(UTSCOPE.RangeMinSignalAmplitude_FSH(id_vch_), UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_));
                            cscan_amplitude_.SetSignalAmplitude(UTSCOPE.RangeMinSignalAmplitude_HWGate(id_vch_), UTSCOPE.RangeMaxSignalAmplitude_HWGate(id_vch_));
                        }
                        else
                        {
                            cscan_amplitude_.SetPaletteUnitValue("%");
                            cscan_amplitude_.SetPaletteRangeValue(0, UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_));
                            cscan_amplitude_.SetSignalAmplitude(0, UTSCOPE.RangeMaxSignalAmplitude_HWGate(id_vch_));
                        }
                        cscan_amplitude_.SetSignedData(acq_mode == 0 || log_representation);
                    }
                    if (cscan_amplitude_ != null && cscan_position_ != null)
                    {
                        cscan_amplitude_.AddImageAssociated_YY(cscan_position_);
                        cscan_position_.AddImageAssociated_YY(cscan_amplitude_);
                        cscan_amplitude_.AddImageAssociated_XX(cscan_position_);
                        cscan_position_.AddImageAssociated_XX(cscan_amplitude_);
                    }
                    if (bscan_ != null)
                    {
                        if (cscan_amplitude_ != null)
                        {
                            bscan_.AddImageAssociated_XX(cscan_amplitude_);
                            cscan_amplitude_.AddImageAssociated_XX(bscan_);
                        }
                        if (cscan_position_ != null)
                        {
                            bscan_.AddImageAssociated_XX(cscan_position_);
                            cscan_position_.AddImageAssociated_XX(bscan_);
                        }
                    }
                }
                Clear();
				Update_TGC();
			}
			finally
			{
				ImageInterpolatorEnabled(true);
				if (bscan_ != null) bscan_.DisabledPaint = false;
            }
			return 0;
        }
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 UpdateScan()
		{
			Int32 result, n_samples, acq_mode;
			float[] x_coordinate_entry_point_line = null;

			ImageInterpolatorEnabled(false);
			try
			{
				if ((acq_mode = UTSCOPE.GetAcqMode(id_vch_)) < 0) return -1;
				if ((n_samples = UTSCOPE.GetAScanDataNumber(id_vch_)) <= 0) return -1;
				if ((n_lines_aux_ = UTSCOPE.GetScanLinesAuxiliar()) <= 0) return -1;

				x_coordinate_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();

				if ((result = UTSCOPE.GetTriggerEntryPoint(ref x_coordinate_entry_point_line)) < 0) return result;
				n_bscan_lines_ = x_coordinate_entry_point_line.Length;

				if (cscan_position_ != null)
				{
					if (cscan_position_data_ == null || cscan_position_data_.Length != n_lines_aux_ * n_bscan_lines_) Array.Resize(ref cscan_position_data_, n_lines_aux_ * n_bscan_lines_);

					//calculo de los puntos d eentrada
					if ((result = cscan_position_.ResizeData(n_bscan_lines_,
													n_lines_aux_,
													0,
													UTSCOPE.GetScanResolutionTrigger(),
													0,
													UTSCOPE.GetScanResolutionAuxiliar())) < 0)
						return result;
					cscan_position_.SetPaletteRangeValue(0, UTSCOPE.GetAcqDistance(id_vch_));
					cscan_position_.SetPaletteUnitValue("mm");
					cscan_position_.SetSignalAmplitude(0, n_samples);
					cscan_position_.SetSignedData(false);
				}
				if (cscan_amplitude_ != null)
				{
					if (hw_gate_data_format_ == 0)
					{
						if (cscan_amplitude_data_int16_ == null || cscan_amplitude_data_int16_.Length != n_lines_aux_ * n_bscan_lines_) Array.Resize(ref cscan_amplitude_data_int16_, n_lines_aux_ * n_bscan_lines_);
					}
					else if (cscan_amplitude_data_int8_ == null || cscan_amplitude_data_int8_.Length != n_lines_aux_ * n_bscan_lines_) Array.Resize(ref cscan_amplitude_data_int8_, n_lines_aux_ * n_bscan_lines_);

					//calculo de los puntos d eentrada
					if ((result = cscan_amplitude_.ResizeData(n_bscan_lines_,
													n_lines_aux_,
													0,
													UTSCOPE.GetScanResolutionTrigger(),
													0,
													UTSCOPE.GetScanResolutionAuxiliar())) < 0)
						return result;
					if (UTSCOPE.GetLogarithmicRepresentation())
					{
						cscan_amplitude_.SetPaletteUnitValue("dB");
						cscan_amplitude_.SetPaletteRangeValue(UTSCOPE.RangeMinSignalAmplitude_FSH(id_vch_), UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_));
						cscan_amplitude_.SetSignalAmplitude(UTSCOPE.RangeMinSignalAmplitude_HWGate(id_vch_), UTSCOPE.RangeMaxSignalAmplitude_HWGate(id_vch_));
					}
					else
					{
						cscan_amplitude_.SetPaletteUnitValue("%");
						cscan_amplitude_.SetPaletteRangeValue(0, UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_));
						cscan_amplitude_.SetSignalAmplitude(0, UTSCOPE.RangeMaxSignalAmplitude_HWGate(id_vch_));
					}
					cscan_amplitude_.SetSignedData(acq_mode == 0);
				}
				Clear();
			}
			finally
			{
				ImageInterpolatorEnabled(true);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 UpdateSignal()
		{
			Int32 result, n_samples, acq_mode;
			float[] coordinate_samples_distance = null;
            float[] coordinate_samples_time = null;
            float[] x_coordinate_entry_point_line = null;
			float[] z_coordinate_entry_point_line = null;
			float[] angle_entry_point_line = null;
			float[] coordinate_auxiliar_line = null;
			float acq_time, acq_distance;

			ImageInterpolatorEnabled(false);
			try
			{
				if ((acq_mode = UTSCOPE.GetAcqMode(id_vch_)) < 0) return -1;
				if ((n_samples = UTSCOPE.GetAScanDataNumber(id_vch_)) <= 0) return -1;
				if ((acq_time = UTSCOPE.GetAcqTime(id_vch_)) <= 0) return -1;
				if ((acq_distance = UTSCOPE.GetAcqDistance(id_vch_)) <= 0) return -1;
				if ((hw_gate_data_format_ = UTSCOPE.GetHWGateDataFormat()) < 0) return -1;
				if ((ascan_data_format_ = UTSCOPE.GetAScanDataFormat()) < 0) return -1;

                coordinate_samples_distance = new float[n_samples];
                coordinate_samples_time = new float[n_samples];
                x_coordinate_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();
				z_coordinate_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();
				angle_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();
				coordinate_auxiliar_line = Enumerable.Repeat((float)0, n_lines_aux_).ToArray();

                if ((result = UTSCOPE.GetSamplesTime(ref coordinate_samples_time, id_vch_)) < 0) return result;
                if ((result = UTSCOPE.GetSamplesDistance(ref coordinate_samples_distance, id_vch_)) < 0) return result;
				if ((result = UTSCOPE.GetTriggerEntryPoint(ref x_coordinate_entry_point_line)) < 0) return result;
				if ((result = UTSCOPE.GetAuxiliarEntryPoint(ref coordinate_auxiliar_line)) < 0) return result;

				n_samples_ = coordinate_samples_distance.Length;
				n_bscan_lines_ = x_coordinate_entry_point_line.Length;

				if (ascan_v_ != null)
				{
					if (ascan_data_format_ == 0)
					{
						if (ascan_data_int16_ == null || ascan_data_int16_.Length != n_samples_) Array.Resize(ref ascan_data_int16_, n_samples_);
					}
					else if (ascan_data_int8_ == null || ascan_data_int8_.Length != n_samples_) Array.Resize(ref ascan_data_int8_, n_samples_);

					if (UTSCOPE.GetLogarithmicRepresentation(id_vch_))
					{
						ascan_v_.SetSignedData(true, 0);
						ascan_v_.SetAmplitudeUnit("dB");
						ascan_v_.AxisConfig_X("dB", 0);
					}
					else
					{
						ascan_v_.SetSignedData(acq_mode == 0, 0);
						ascan_v_.SetAmplitudeUnit("%");
						ascan_v_.AxisConfig_X("%", 0);
					}
					if ((result = ascan_v_.Config(UTSCOPE.RangeMinSignalAmplitude_AScan(id_vch_),
												UTSCOPE.RangeMaxSignalAmplitude_AScan(id_vch_),
												UTSCOPE.RangeMinSignalAmplitude_FSH(id_vch_),
												UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_),
												0,
												0,
												acq_time,
												acq_distance,
                                                coordinate_samples_time,
                                                coordinate_samples_distance)) < 0)
						return result;
					if ((result = ascan_v_.LineConfig(0, 100, 0, UTSCOPE.GetAcqTime(id_vch_))) < 0) return result;
				}
				if (ascan_h_ != null)
				{
					if (ascan_data_format_ == 0)
					{
						if (ascan_data_int16_ == null || ascan_data_int16_.Length != n_samples_) Array.Resize(ref ascan_data_int16_, n_samples_);
					}
					else if (ascan_data_int8_ == null || ascan_data_int8_.Length != n_samples_) Array.Resize(ref ascan_data_int8_, n_samples_);

					if (UTSCOPE.GetLogarithmicRepresentation(id_vch_))
					{
						ascan_h_.SetSignedData(true, 0);
						ascan_h_.SetAmplitudeUnit("dB");
						ascan_h_.AxisConfig_Y("dB", 0);
					}
					else
					{
						ascan_h_.SetSignedData(acq_mode == 0, 0);
						ascan_h_.SetAmplitudeUnit("%");
						ascan_h_.AxisConfig_Y("%", 0);
					}
					if ((result = ascan_h_.Config(UTSCOPE.RangeMinSignalAmplitude_AScan(id_vch_),
												UTSCOPE.RangeMaxSignalAmplitude_AScan(id_vch_),
												UTSCOPE.RangeMinSignalAmplitude_FSH(id_vch_),
												UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_),
												0,
												0,
												acq_time,
												acq_distance,
                                                coordinate_samples_time,
                                                coordinate_samples_distance)) < 0)
						return result;
					if ((result = ascan_h_.LineConfig(0, 100, 0, UTSCOPE.GetAcqTime(id_vch_))) < 0) return result;
				}

				if (bscan_ != null)
				{

					if (ascan_data_format_ == 0)
					{
						if (bscan_data_int16_ == null || bscan_data_int16_.Length != n_samples_ * n_bscan_lines_)
						{
							Array.Resize(ref bscan_data_int16_, n_samples_ * n_bscan_lines_);
							bscan_data_int16_updated_ = false;
						}
					}
					else if (bscan_data_int8_ == null || bscan_data_int8_.Length != n_samples_ * n_bscan_lines_) Array.Resize(ref bscan_data_int8_, n_samples_ * n_bscan_lines_);

					if ((result = bscan_.ResizeData(x_coordinate_entry_point_line,
													z_coordinate_entry_point_line,
													angle_entry_point_line,
                                                    coordinate_samples_distance,
													x_coordinate_entry_point_line.First(),
													x_coordinate_entry_point_line.Last(),
													0,
													UTSCOPE.GetAcqDistance(id_vch_),
													(int)UTGraph.Constants.SCAN_Square)) < 0)
						return result;

					bscan_.SetPaletteRangeValue(UTSCOPE.RangeMinSignalAmplitude_FSH(id_vch_), UTSCOPE.RangeMaxSignalAmplitude_FSH(id_vch_));
					if (UTSCOPE.GetLogarithmicRepresentation()) bscan_.SetPaletteUnitValue("dB");
					else bscan_.SetPaletteUnitValue("%");
					bscan_.SetSignalAmplitude(UTSCOPE.RangeMinSignalAmplitude_AScan(id_vch_), UTSCOPE.RangeMaxSignalAmplitude_AScan(id_vch_));
					if (UTSCOPE.GetLogarithmicRepresentation()) bscan_.SetSignedData(true);
					else bscan_.SetSignedData(acq_mode == 0);
				}
				Clear();
				Update_TGC();
			}
			finally
			{
				ImageInterpolatorEnabled(true);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void ImageInterpolatorEnabled(bool data)
		{
			if (bscan_ != null) bscan_.SetInterpolatorEnabled(data);
			if (UTSCOPE.GetAuxiliarAxisEnabled())
			{
                if (cscan_position_ != null) cscan_position_.SetInterpolatorEnabled(data);
                if (cscan_amplitude_ != null) cscan_amplitude_.SetInterpolatorEnabled(data);
            }
        }
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetUnit(String data)
		{
			if (ascan_h_ != null) ascan_h_.SetRangeUnit(data);
			if (ascan_v_ != null) ascan_v_.SetRangeUnit(data);
			if (bscan_ != null)
			{
				if (data == "mm") bscan_.RangeConfig(UTSCOPE.GetAcqDelayDistance(), UTSCOPE.GetAcqDistance(), data);
				else bscan_.RangeConfig(UTSCOPE.GetAcqDelayTime(), UTSCOPE.GetAcqTime(), data);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update_GateStyle()
		{
		Int32 i;

			UTGraph.TOOLS.XMLViewConfiguration xml = new UTGraph.TOOLS.XMLViewConfiguration(xml_img_file_);

			if (ascan_v_ != null || ascan_h_ != null)
			{
				for (i = 0; i < hw_gates_ascan_.Length; i++)
				{
					hw_gates_ascan_[i].id_gate = i;
				}
				for (i = 0; i < sw_gates_ascan_.Length; i++)
				{
					sw_gates_ascan_[i].id_gate = i;
				}
				if (ascan_v_ != null)
				{
					ascan_v_.Config_HWGates(hw_gates_ascan_);
					ascan_v_.Config_SWGates(sw_gates_ascan_);
				}
				if (ascan_h_ != null)
				{
					ascan_h_.Config_HWGates(hw_gates_ascan_);
					ascan_h_.Config_SWGates(sw_gates_ascan_);
				}
				if (cscan_amplitude_ != null)
				{
					cscan_amplitude_.Config_HWGates(hw_gates_cscan_);
					cscan_amplitude_.Config_SWGates(sw_gates_cscan_);
				}
				if (cscan_position_ != null)
				{
					cscan_position_.Config_HWGates(hw_gates_cscan_);
					cscan_position_.Config_SWGates(sw_gates_cscan_);
				}
				if (cscan_attenuation_ != null)
				{
					cscan_attenuation_.Config_HWGates(hw_gates_cscan_);
					cscan_attenuation_.Config_SWGates(sw_gates_cscan_);
				}
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 UpdatePaint_AScan()
		{
			Acquire_AScan();
			Paint_AScan();
			if (view_bscan_enabled_)
			{
				Acquire_BScan();
				Paint_BScan();
			}
			if (app_update_acquisition_data_ != null) app_update_acquisition_data_(GetAScanIndex(), GetBScanIndex(), IdVCH);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update_Gate()
		{
			Int32 i;

			if (ascan_v_ != null || ascan_h_ != null)
			{
				for (i = 0; i < hw_gates_ascan_.Length; i++)
				{
					hw_gates_ascan_[i].id_gate = i;
					hw_gates_ascan_[i].enabled = UTSCOPE.GetHWGateEnable(i, id_vch_) == 1 ? true : false;
					hw_gates_ascan_[i].start_gate.X = UTSCOPE.GetHWGateStartSamples(i, id_vch_);
					hw_gates_ascan_[i].start_gate.Y = UTSCOPE.GetHWGateThresholdAD(i, id_vch_);
					hw_gates_ascan_[i].end_gate.X = UTSCOPE.GetHWGateStartSamples(i, id_vch_) + UTSCOPE.GetHWGateWidthSamples(i, id_vch_);
					hw_gates_ascan_[i].end_gate.Y = UTSCOPE.GetHWGateThresholdAD(i, id_vch_);
					hw_gates_ascan_[i].width = UTSCOPE.GetHWGateWidthSamples(i, id_vch_);
					if (i < hw_gates_cscan_.Length) hw_gates_cscan_[i].enabled = hw_gates_ascan_[i].enabled;
				}
				for (i = 0; i < sw_gates_ascan_.Length; i++)
				{
					sw_gates_ascan_[i].id_gate = i;
					sw_gates_ascan_[i].enabled = UTSCOPE.GetSWGateEnable(i, id_vch_) == 1 ? true : false;
					sw_gates_ascan_[i].start_gate.X = UTSCOPE.GetSWGateStartSamples(i, id_vch_);
					sw_gates_ascan_[i].start_gate.Y = UTSCOPE.GetSWGateThresholdAD(i, id_vch_);
					sw_gates_ascan_[i].start_gate_mm = UTSCOPE.GetSWGateStartDistance(i, id_vch_);
					sw_gates_ascan_[i].start_gate_us = UTSCOPE.GetSWGateStartTime(i, id_vch_);
					sw_gates_ascan_[i].end_gate.X = UTSCOPE.GetSWGateStartSamples(i, id_vch_) + UTSCOPE.GetSWGateWidthSamples(i, id_vch_);
					sw_gates_ascan_[i].end_gate.Y = UTSCOPE.GetSWGateThresholdAD(i, id_vch_);
					sw_gates_ascan_[i].end_gate_mm = UTSCOPE.GetSWGateStartDistance(i, id_vch_) + UTSCOPE.GetSWGateWidthDistance(i, id_vch_);
					sw_gates_ascan_[i].end_gate_us = UTSCOPE.GetSWGateStartTime(i, id_vch_) + UTSCOPE.GetSWGateWidthTime(i, id_vch_);
					sw_gates_ascan_[i].width = UTSCOPE.GetSWGateWidthSamples(i, id_vch_);
					if (i < sw_gates_cscan_.Length) sw_gates_cscan_[i].enabled = sw_gates_ascan_[i].enabled;
				}
				if (ascan_v_ != null)
				{
					ascan_v_.Config_HWGates(hw_gates_ascan_);
					ascan_v_.Config_SWGates(sw_gates_ascan_);
				}
				if (ascan_h_ != null)
				{
					ascan_h_.Config_HWGates(hw_gates_ascan_);
					ascan_h_.Config_SWGates(sw_gates_ascan_);
				}
				if (cscan_amplitude_ != null)
				{
					cscan_amplitude_.Config_HWGates(hw_gates_cscan_);
					cscan_amplitude_.Config_SWGates(sw_gates_cscan_);
				}
				if (cscan_position_ != null)
				{
					cscan_position_.Config_HWGates(hw_gates_cscan_);
					cscan_position_.Config_SWGates(sw_gates_cscan_);
				}
				if (cscan_attenuation_ != null)
				{
					cscan_attenuation_.Config_HWGates(hw_gates_cscan_);
					cscan_attenuation_.Config_SWGates(sw_gates_cscan_);
				}
            }
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update_TGC()
		{
			float[] tgc_distance = null, tgc_gain = null;
			float acq_end_distance;
			Int32 i, n_points;

			tgc_.enabled = UTSCOPE.GetTGCEnable(id_vch_);

			if (tgc_.points == null) tgc_.points = new List<PointF>();
			tgc_.points.Clear();
			if ((n_points = UTSCOPE.GetTGCPointsDistance(ref tgc_distance, ref tgc_gain, id_vch_)) > 0)
			{
				for (i = 0; i < n_points && i < tgc_distance.Length && i < tgc_gain.Length; i++)
				{
					if (i == 0 && tgc_distance[i] > 0) tgc_.points.Add(new PointF(0, tgc_gain[i]));
					tgc_.points.Add(new PointF(tgc_distance[i], tgc_gain[i]));
				}
				if ((acq_end_distance = UTSCOPE.GetAcqDistance(id_vch_)) > 0)
					tgc_.points.Add(new PointF(acq_end_distance, tgc_gain[tgc_gain.Count() - 1]));
			}

			if (tgc_.interpolated_points == null) tgc_.interpolated_points = new List<PointF>();
			tgc_.interpolated_points.Clear();
			if ((n_points = UTSCOPE.GetTGCInterpolatedPointsDistance(ref tgc_distance, ref tgc_gain, id_vch_)) > 0)
			{
				for (i = 0; i < n_points && i < tgc_distance.Length && i < tgc_gain.Length; i++)
					tgc_.interpolated_points.Add(new PointF(tgc_distance[i], tgc_gain[i]));
			}
			if (ascan_v_ != null) ascan_v_.Config_TGC(tgc_);
			if (ascan_h_ != null) ascan_h_.Config_TGC(tgc_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update_TGCStyle()
		{
			UTGraph.TOOLS.XMLViewConfiguration xml = new UTGraph.TOOLS.XMLViewConfiguration(xml_img_file_);

			if (ascan_v_ != null || ascan_h_ != null)
			{
				tgc_.color_point = Color.Red;
				tgc_.color_curve = Color.Red;
				tgc_.pen_width_point = 1;
				tgc_.point_radius = 3;

				if (ascan_v_ != null)
				{
					if (xml != null) xml.GetColor(UTGraph.Constants.sASCAN_VERTICAL_CONFIG, UTGraph.Constants.app_TGCCurve, out tgc_.color_curve);
					ascan_v_.Config_TGC(tgc_);
				}
				if (ascan_h_ != null)
				{
					if (xml != null) xml.GetColor(UTGraph.Constants.sASCAN_HORIZONTAL_CONFIG, UTGraph.Constants.app_TGCCurve, out tgc_.color_curve);
					ascan_h_.Config_TGC(tgc_);
				}
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 Paint()
        {
		CGraph_CScan.T_SelectedGate cscan_gate;
		Int32 idx_ascan_paint = 0, idx_bscan_paint = 0;
		bool acquiring;

			acquiring = UTSCOPE.Acquiring();

			if (!acquiring)
			{
				if (bscan_ != null) idx_ascan_paint = bscan_.GetPositionSelected_X();
				if (cscan_amplitude_ != null) idx_bscan_paint = cscan_amplitude_.GetPositionSelected_Y();
				if (idx_ascan_paint != idx_ascan_paint_ || idx_bscan_paint != idx_bscan_paint_) 
					Acquire();				
			}

			if (bscan_ != null && bscan_data_int16_ != null && bscan_data_int16_.Length > 0)
			{
				if (ascan_data_format_ == 0)
				{
					if (!bscan_data_int16_updated_)
					{
						bscan_.Render_int16(bscan_data_int16_, n_bscan_lines_, n_samples_);
						bscan_data_int16_updated_ = true;
					}
				}
				else bscan_.Render_int8(bscan_data_int8_, n_bscan_lines_, n_samples_);
                bscan_.Title = String.Format("B-Scan {0}/{1}", idx_bscan_paint_ + 1, UTSCOPE.GetScanLinesAuxiliar());
                bscan_.Paint();
			}

			if (ascan_v_ != null || ascan_h_ != null)
			{
				if (ascan_v_ != null && panel_ascan_v_ != null)
				{
					ascan_v_.Title = String.Format("A-Scan {0}/{1}", idx_ascan_paint_ + 1, UTSCOPE.GetScanLinesTrigger());
					if (acquiring)
					{
						if (ascan_data_format_ == 0)
						{
							if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0) ascan_v_.Render_int16(ascan_data_int16_);
						}
						else
						{
							if (ascan_data_int8_ != null && ascan_data_int8_.Length > 0) ascan_v_.Render_int8(ascan_data_int8_);
						}
					}
				}
				if (ascan_h_ != null && panel_ascan_h_ != null)
				{
#if (!_BScan && !_CScan)
					ascan_h_.Title = UTSCOPE.GetVirtualChannelName(id_vch_);
#else
					ascan_h_.Title = String.Format("A-Scan {0}/{1}", idx_ascan_paint_ + 1, UTSCOPE.GetScanLinesTrigger());
#endif

					UTSCOPE.GetVirtualChannelName();
					if (acquiring)
					{
						if (ascan_data_format_ == 0)
						{
							if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0) ascan_h_.Render_int16(ascan_data_int16_);
						}
						else
						{
							if (ascan_data_int8_ != null && ascan_data_int8_.Length > 0) ascan_h_.Render_int8(ascan_data_int8_);
						}
					}
				}
			}

			if (cscan_position_ != null && panel_cscan_position_ != null)
			{
				cscan_gate = cscan_position_.Get_CScanGate();
				if (!acquiring)
				{
					if (cscan_gate.id != cscan_gate_position_.id || cscan_gate.hw != cscan_gate_position_.hw) Acquire();
				}
				cscan_position_.Render_int16(cscan_position_data_, n_bscan_lines_, n_lines_aux_);
				cscan_position_.Paint();
			}
			if (cscan_amplitude_ != null && panel_cscan_amplitude_ != null)
			{
				cscan_gate = cscan_amplitude_.Get_CScanGate();
				if (!acquiring)
				{
					if (cscan_gate.id != cscan_gate_amplitude_.id || cscan_gate.hw != cscan_gate_amplitude_.hw) Acquire();
				}
				if (hw_gate_data_format_ == 0)
				{
					if (cscan_amplitude_data_int16_ != null && cscan_amplitude_data_int16_.Length > 0) cscan_amplitude_.Render_int16(cscan_amplitude_data_int16_, n_bscan_lines_, n_lines_aux_);
				}
				else
				{
					if (cscan_amplitude_data_int8_ != null && cscan_amplitude_data_int8_.Length > 0) cscan_amplitude_.Render_int8(cscan_amplitude_data_int8_, n_bscan_lines_, n_lines_aux_);
				}
				cscan_amplitude_.Paint();
			}

			return 0;
        }
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 Paint_BScan()
		{
			Int32 idx_ascan = bscan_ == null ? 0 : bscan_.GetPositionSelected_X(), trigger_lines = UTSCOPE.GetScanLinesTrigger();
			bool acquiring = UTSCOPE.Acquiring();

			if (bscan_ != null && bscan_data_int16_ != null && bscan_data_int16_.Length > 0)
			{
				if (ascan_data_format_ == 0)
				{
					if (!bscan_data_int16_updated_)
					{
						bscan_.Render_int16(bscan_data_int16_, n_bscan_lines_, n_samples_);
						bscan_data_int16_updated_ = true;
					}
				}
				else bscan_.Render_int8(bscan_data_int8_, n_bscan_lines_, n_samples_);
                bscan_.Title = String.Format("B-Scan {0}/{1}", idx_bscan_paint_ + 1, UTSCOPE.GetScanLinesAuxiliar());
                bscan_.Paint();
			}

			if (bscan_ascan_v_enabled_ || bscan_ascan_h_enabled_ || bscan_ascan_v_enabled_ || bscan_ascan_h_enabled_)
			{
				if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0 && (ascan_v_ != null || ascan_h_ != null) && idx_ascan >= 0)
				{
					if (bscan_ascan_v_enabled_ && ascan_v_ != null) ascan_v_.Title = String.Format("A-Scan {0}/{1}", idx_ascan + 1, trigger_lines);
					if (bscan_ascan_h_enabled_ && ascan_h_ != null) ascan_h_.Title = String.Format("A-Scan {0}/{1}", idx_ascan + 1, trigger_lines);
				}
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 Paint_AScan()
		{
			Int32 result, idx_ascan_paint = 0, idx_bscan_paint = 0;
			bool acquiring;

			acquiring = UTSCOPE.Acquiring();

			if (!acquiring)
			{
				if (bscan_ != null)
				{
					idx_ascan_paint = bscan_.GetPositionSelected_X();
					bscan_.Title = String.Format("B-Scan {0}/{1}", idx_bscan_paint_ + 1, UTSCOPE.GetScanLinesAuxiliar());
				}
                if (cscan_amplitude_ != null) idx_bscan_paint = cscan_amplitude_.GetPositionSelected_Y();
				//if (idx_ascan_paint != idx_ascan_paint_ || idx_bscan_paint != idx_bscan_paint_)
					Acquire();
			}

			if (ascan_v_ != null || ascan_h_ != null)
			{
				if (ascan_v_ != null && panel_ascan_v_ != null)
				{
					ascan_v_.Title = String.Format("A-Scan {0}/{1}", idx_ascan_paint_ + 1, UTSCOPE.GetScanLinesTrigger());
					if (acquiring)
					{
						if (ascan_data_format_ == 0)
						{
							if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0) ascan_v_.Render_int16(ascan_data_int16_);
						}
						else
						{
							if (ascan_data_int8_ != null && ascan_data_int8_.Length > 0) ascan_v_.Render_int8(ascan_data_int8_);
						}
					}
				}
				if (ascan_h_ != null && panel_ascan_h_ != null)
				{
#if (!_BScan && !_CScan)
							ascan_h_.Title = UTSCOPE.GetVirtualChannelName(id_vch_);
#else
					ascan_h_.Title = String.Format("A-Scan {0}/{1}", idx_ascan_paint_ + 1, UTSCOPE.GetScanLinesTrigger());
#endif

					UTSCOPE.GetVirtualChannelName();
					if (acquiring)
					{
						if (ascan_data_format_ == 0)
						{
							if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0) ascan_h_.Render_int16(ascan_data_int16_);
						}
						else
						{
							if (ascan_data_int8_ != null && ascan_data_int8_.Length > 0) ascan_h_.Render_int8(ascan_data_int8_);
						}
					}
				}
			}
			return 0;
		}
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 SelectedGateEvent()
        {
            Acquire();
            Paint();
            return 0;
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 Acquire()
		{
			Int32 i, result = 0;
			UInt32 n_data = 0, counter = 0, time_stamp = 0;
			UInt16 status = 0;
			Int16 peak_ad_value_int16 = 0, position_sample = 0, start_sample = 0, end_sample = 0, alarm = 0;
			float peak_value = 0, position_time = 0, position_distance = 0;
			SByte peak_ad_value_int8 = 0;

			if (UTSCOPE.ACQ_GetBufferAcquisitionNumber() > 0)
			{
				if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0)
				{
					Int16[] hw_gate_peak = null, hw_gate_peak_pos = null, hw_gate_alarm = null, sw_gate_peak = null, sw_gate_peak_pos = null, sw_gate_alarm = null;
					Array.Resize(ref hw_gate_peak, 3);
					Array.Resize(ref hw_gate_peak_pos, 3); 
					Array.Resize(ref hw_gate_alarm, 3); 
					Array.Resize(ref sw_gate_peak, 3);
					Array.Resize(ref sw_gate_peak_pos, 3);
					Array.Resize(ref sw_gate_alarm, 3);
					if ((result = UTSCOPE.ACQ_GetBuffer_2(ref ascan_data_int16_, ref counter, ref time_stamp, ref hw_gate_peak, ref hw_gate_peak_pos, ref hw_gate_alarm, ref sw_gate_peak, ref sw_gate_peak_pos, ref sw_gate_alarm, ref status, 2000, id_vch_)) < 0)
						return result;

					if (status != 0)
						result = 0;
					if (counter - last_counter_ != 1)
						result = 0;
					last_counter_ = counter;
				}
			}
			else
			{
				acquiring_ = UTSCOPE.Acquiring();
				if (!acquiring_)
				{
					if (bscan_ != null) idx_ascan_paint_ = bscan_.GetPositionSelected_X();
					if (cscan_amplitude_ != null && bscan_ != null)
					{
						if (cscan_amplitude_.GetOrthogonalDataOrientation()) idx_bscan_paint_ = cscan_amplitude_.GetPositionSelected_Y();
						else idx_bscan_paint_ = cscan_amplitude_.GetPositionSelected_X();
					}
				}

				if (ascan_v_ != null || ascan_h_ != null)
				{
					if (acquiring_)
					{
						if (ascan_data_format_ == 0)
						{
							if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferAScanLastData(ref ascan_data_int16_, ref n_data, ref idx_ascan_paint_, ref idx_bscan_paint_, id_vch_)) < 0)
									return result;
							}
						}
						else
						{
							if (ascan_data_int8_ != null && ascan_data_int8_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferAScanLastData_int8(ref ascan_data_int8_, ref n_data, ref idx_ascan_paint_, ref idx_bscan_paint_, id_vch_)) < 0)
									return result;
							}
						}
					}
					else
					{
						if (ascan_data_format_ == 0)
						{
							if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferAScanData(ref ascan_data_int16_, ref n_data, idx_ascan_paint_, idx_bscan_paint_, id_vch_)) < 0)
									return result;
							}
						}
						else
						{
							if (ascan_data_int8_ != null && ascan_data_int8_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferAScanData_int8(ref ascan_data_int8_, ref n_data, idx_ascan_paint_, idx_bscan_paint_, id_vch_)) < 0)
									return result;
							}
						}
					}

					for (i = 0; i < UTSCOPE.RangeHWGatesNumber(); i++)
					{
						if (UTSCOPE.GetHWGateEnable(i, id_vch_) == 1)
						{
							if (ascan_data_format_ == 0)
							{
								if ((result = UTSCOPE.GetBufferHWGate(ref peak_ad_value_int16, ref position_sample, ref start_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) < 0)
									return result;
							}
							else
							{
								if ((result = UTSCOPE.GetBufferHWGate_int8(ref peak_ad_value_int8, ref position_sample, ref start_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) < 0)
									return result;
								peak_ad_value_int16 = Convert.ToInt16(peak_ad_value_int8);
							}
							if (result > 0)
							{
								if (ascan_v_ != null) ascan_v_.LoadHWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample);
								if (ascan_h_ != null) ascan_h_.LoadHWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample);
							}
						}
					}

					for (i = 0; i < UTSCOPE.RangeSWGatesNumber(); i++)
					{
						if (UTSCOPE.GetSWGateEnable(i, id_vch_) == 1)
						{
							if (UTSCOPE.GetSWGateType(i, id_vch_) == 6)
							{
								if ((result = UTSCOPE.GetBufferSWGate_MultiplePeaks(ref multiple_peak_ad_value_, ref multiple_position_, ref start_sample, ref multiple_peak_value_, ref multiple_position_time_, ref multiple_position_distance_, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) > 0)
								{
									if (ascan_v_ != null) ascan_v_.LoadSWGateMultiplePeak(i, alarm == 1, multiple_peak_ad_value_, multiple_position_, multiple_peak_value_, multiple_position_time_, multiple_position_distance_, start_sample);
									if (ascan_h_ != null) ascan_h_.LoadSWGateMultiplePeak(i, alarm == 1, multiple_peak_ad_value_, multiple_position_, multiple_peak_value_, multiple_position_time_, multiple_position_distance_, start_sample);
								}
							}
							else
							{
								if ((result = UTSCOPE.GetBufferSWGate(ref peak_ad_value_int16, ref position_sample, ref start_sample, ref end_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) > 0)
								{
									if (ascan_v_ != null) ascan_v_.LoadSWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample, end_sample);
									if (ascan_h_ != null) ascan_h_.LoadSWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample, end_sample);
								}
							}
						}
					}
				}

				if (bscan_ != null && bscan_ != null)
				{
					if (ascan_data_format_ == 0)
					{
						if (bscan_data_int16_ != null && bscan_data_int16_.Length > 0)
						{
							if ((result = UTSCOPE.GetBufferBScanData(ref bscan_data_int16_, ref n_data, idx_bscan_paint_, id_vch_)) < 0)
								return result;
							bscan_data_int16_updated_ = false;
						}
					}
					else
					{
						if (bscan_data_int8_ != null && bscan_data_int8_.Length > 0)
						{
							if ((result = UTSCOPE.GetBufferBScanTriggerData_int8(ref bscan_data_int8_, ref n_data, idx_bscan_paint_, id_vch_)) < 0)
								return result;
						}
					}
				}

				if (cscan_amplitude_ != null && panel_cscan_amplitude_.Visible)
				{
					cscan_gate_amplitude_ = cscan_amplitude_.Get_CScanGate();
					if (cscan_gate_amplitude_.hw)
					{
						if (ascan_data_format_ == 0)
						{
							if (cscan_amplitude_data_int16_ != null && cscan_amplitude_data_int16_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferCScanHWGate_PeakADValue(ref cscan_amplitude_data_int16_, ref n_data, cscan_gate_amplitude_.id, id_vch_)) < 0)
									return result;
							}
						}
						else
						{
							if (cscan_amplitude_data_int8_ != null && cscan_amplitude_data_int8_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferCScanHWGate_PeakADValue_int8(ref cscan_amplitude_data_int8_, ref n_data, cscan_gate_amplitude_.id, id_vch_)) < 0)
									return result;
							}
						}
					}
					else
					{
						if (cscan_amplitude_data_int16_ != null && cscan_amplitude_data_int16_.Length > 0)
						{
							if ((result = UTSCOPE.GetBufferCScanSWGate_PeakADValue(ref cscan_amplitude_data_int16_, ref n_data, cscan_gate_amplitude_.id, id_vch_)) < 0)
								return result;
						}
					}
				}

				if (cscan_position_ != null && panel_cscan_position_.Visible)
				{
					if (cscan_position_data_ != null && cscan_position_data_.Length > 0)
					{
						cscan_gate_position_ = cscan_position_.Get_CScanGate();
						if (cscan_gate_position_.hw)
						{
							if ((result = UTSCOPE.GetBufferCScanHWGate_PositionSample(ref cscan_position_data_, ref n_data, cscan_gate_position_.id, id_vch_)) < 0)
								return result;
						}
						else
						{
							if ((result = UTSCOPE.GetBufferCScanSWGate_PositionSample(ref cscan_position_data_, ref n_data, cscan_gate_position_.id, id_vch_)) < 0)
								return result;
						}
					}
				}
			}
			return acquiring_ ? 1 : 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 Acquire_BScan()
		{
			Int32 i, result = 0, idx_bscan_last = idx_bscan_paint_;
			UInt32 n_data = 0, counter = 0, time_stamp = 0;
			UInt16 status = 0;
			Int16 peak_ad_value_int16 = 0, position_sample = 0, start_sample = 0, end_sample = 0, alarm = 0;
			float peak_value = 0, position_time = 0, position_distance = 0;
			SByte peak_ad_value_int8 = 0;

			if (UTSCOPE.ACQ_GetBufferAcquisitionNumber() > 0)
			{
				if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0)
				{
					Int16[] hw_gate_peak = null, hw_gate_peak_pos = null, hw_gate_alarm = null, sw_gate_peak = null, sw_gate_peak_pos = null, sw_gate_alarm = null;
					Array.Resize(ref hw_gate_peak, 3);
					Array.Resize(ref hw_gate_peak_pos, 3);
					Array.Resize(ref hw_gate_alarm, 3);
					Array.Resize(ref sw_gate_peak, 3);
					Array.Resize(ref sw_gate_peak_pos, 3);
					Array.Resize(ref sw_gate_alarm, 3);
					if ((result = UTSCOPE.ACQ_GetBuffer_2(ref ascan_data_int16_, ref counter, ref time_stamp, ref hw_gate_peak, ref hw_gate_peak_pos, ref hw_gate_alarm, ref sw_gate_peak, ref sw_gate_peak_pos, ref sw_gate_alarm, ref status, 2000, id_vch_)) < 0)
						return result;

					if (status != 0)
						result = 0;
					if (counter - last_counter_ != 1)
						result = 0;
					last_counter_ = counter;
				}
			}
			else
			{
				acquiring_ = UTSCOPE.Acquiring();// result == 1;

				if (!acquiring_)
				{
					if (bscan_ != null) idx_ascan_paint_ = bscan_.GetPositionSelected_X();
					if (cscan_amplitude_ != null && bscan_ != null)
					{
						if (cscan_amplitude_.GetOrthogonalDataOrientation()) idx_bscan_paint_ = cscan_amplitude_.GetPositionSelected_Y();
						else idx_bscan_paint_ = cscan_amplitude_.GetPositionSelected_X();
					}
				}

				if (ascan_v_ != null || ascan_h_ != null)
				{
					for (i = 0; i < UTSCOPE.RangeHWGatesNumber(); i++)
					{
						if (UTSCOPE.GetHWGateEnable(i, id_vch_) == 1)
						{
							if (ascan_data_format_ == 0)
							{
								if ((result = UTSCOPE.GetBufferHWGate(ref peak_ad_value_int16, ref position_sample, ref start_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) < 0)
									return result;
							}
							else
							{
								if ((result = UTSCOPE.GetBufferHWGate_int8(ref peak_ad_value_int8, ref position_sample, ref start_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) < 0)
									return result;
								peak_ad_value_int16 = Convert.ToInt16(peak_ad_value_int8);
							}
							if (result > 0)
							{
								if (ascan_v_ != null) ascan_v_.LoadHWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample);
								if (ascan_h_ != null) ascan_h_.LoadHWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample);
							}
						}
					}

					for (i = 0; i < UTSCOPE.RangeSWGatesNumber(); i++)
					{
						if (UTSCOPE.GetSWGateEnable(i, id_vch_) == 1)
						{
							if (UTSCOPE.GetSWGateType(i, id_vch_) == 6)
							{
								if ((result = UTSCOPE.GetBufferSWGate_MultiplePeaks(ref multiple_peak_ad_value_, ref multiple_position_, ref start_sample, ref multiple_peak_value_, ref multiple_position_time_, ref multiple_position_distance_, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) > 0)
								{
									if (ascan_v_ != null) ascan_v_.LoadSWGateMultiplePeak(i, alarm == 1, multiple_peak_ad_value_, multiple_position_, multiple_peak_value_, multiple_position_time_, multiple_position_distance_, start_sample);
									if (ascan_h_ != null) ascan_h_.LoadSWGateMultiplePeak(i, alarm == 1, multiple_peak_ad_value_, multiple_position_, multiple_peak_value_, multiple_position_time_, multiple_position_distance_, start_sample);
								}
							}
							else
							{
								if ((result = UTSCOPE.GetBufferSWGate(ref peak_ad_value_int16, ref position_sample, ref start_sample, ref end_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) > 0)
								{
									if (ascan_v_ != null) ascan_v_.LoadSWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample, end_sample);
									if (ascan_h_ != null) ascan_h_.LoadSWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample, end_sample);
								}
							}
						}
					}
				}

				if (bscan_ != null && bscan_ != null && (acquiring_ || idx_bscan_last != idx_bscan_paint_))
				{
					if (ascan_data_format_ == 0)
					{
						if (bscan_data_int16_ != null && bscan_data_int16_.Length > 0)
						{
							if ((result = UTSCOPE.GetBufferBScanData(ref bscan_data_int16_, ref n_data, idx_bscan_paint_, id_vch_)) < 0)
								return result;
							bscan_data_int16_updated_ = false;
						}
					}
					else
					{
						if (bscan_data_int8_ != null && bscan_data_int8_.Length > 0)
						{
							if ((result = UTSCOPE.GetBufferBScanTriggerData_int8(ref bscan_data_int8_, ref n_data, idx_bscan_paint_, id_vch_)) < 0)
								return result;
						}
					}
				}

			}
			return acquiring_ ? 1 : 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 Acquire_AScan()
		{
			Int32 i, result = 0;
			UInt32 n_data = 0, counter = 0, time_stamp = 0;
			UInt16 status = 0;
			Int16 peak_ad_value_int16 = 0, position_sample = 0, start_sample = 0, end_sample = 0, alarm = 0;
			float peak_value = 0, position_time = 0, position_distance = 0;
			SByte peak_ad_value_int8 = 0;

			if (UTSCOPE.ACQ_GetBufferAcquisitionNumber() > 0)
			{
				if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0)
				{
					Int16[] hw_gate_peak = null, hw_gate_peak_pos = null, hw_gate_alarm = null, sw_gate_peak = null, sw_gate_peak_pos = null, sw_gate_alarm = null;
					Array.Resize(ref hw_gate_peak, 3);
					Array.Resize(ref hw_gate_peak_pos, 3);
					Array.Resize(ref hw_gate_alarm, 3);
					Array.Resize(ref sw_gate_peak, 3);
					Array.Resize(ref sw_gate_peak_pos, 3);
					Array.Resize(ref sw_gate_alarm, 3);
					if ((result = UTSCOPE.ACQ_GetBuffer_2(ref ascan_data_int16_, ref counter, ref time_stamp, ref hw_gate_peak, ref hw_gate_peak_pos, ref hw_gate_alarm, ref sw_gate_peak, ref sw_gate_peak_pos, ref sw_gate_alarm, ref status, 2000, id_vch_)) < 0)
						return result;

					if (status != 0)
						result = 0;
					if (counter - last_counter_ != 1)
						result = 0;
					last_counter_ = counter;
				}
			}
			else
			{
				acquiring_ = UTSCOPE.Acquiring();// result == 1;

				if (!acquiring_)
				{
					if (bscan_ != null) idx_ascan_paint_ = bscan_.GetPositionSelected_X();
					if (cscan_amplitude_ != null && bscan_ != null)
					{
						if (cscan_amplitude_.GetOrthogonalDataOrientation()) idx_bscan_paint_ = cscan_amplitude_.GetPositionSelected_Y();
						else idx_bscan_paint_ = cscan_amplitude_.GetPositionSelected_X();
					}
				}

				if (ascan_v_ != null || ascan_h_ != null)
				{
					if (acquiring_)
					{
						if (ascan_data_format_ == 0)
						{
							if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferAScanLastData(ref ascan_data_int16_, ref n_data, ref idx_ascan_paint_, ref idx_bscan_paint_, id_vch_)) < 0)
									return result;
							}
						}
						else
						{
							if (ascan_data_int8_ != null && ascan_data_int8_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferAScanLastData_int8(ref ascan_data_int8_, ref n_data, ref idx_ascan_paint_, ref idx_bscan_paint_, id_vch_)) < 0)
									return result;
							}
						}
					}
					else
					{
						if (ascan_data_format_ == 0)
						{
							if (ascan_data_int16_ != null && ascan_data_int16_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferAScanData(ref ascan_data_int16_, ref n_data, idx_ascan_paint_, idx_bscan_paint_, id_vch_)) < 0)
									return result;
							}
						}
						else
						{
							if (ascan_data_int8_ != null && ascan_data_int8_.Length > 0)
							{
								if ((result = UTSCOPE.GetBufferAScanData_int8(ref ascan_data_int8_, ref n_data, idx_ascan_paint_, idx_bscan_paint_, id_vch_)) < 0)
									return result;
							}
						}
					}

					for (i = 0; i < UTSCOPE.RangeHWGatesNumber(); i++)
					{
						if (UTSCOPE.GetHWGateEnable(i, id_vch_) == 1)
						{
							if (ascan_data_format_ == 0)
							{
								if ((result = UTSCOPE.GetBufferHWGate(ref peak_ad_value_int16, ref position_sample, ref start_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) < 0)
									return result;
							}
							else
							{
								if ((result = UTSCOPE.GetBufferHWGate_int8(ref peak_ad_value_int8, ref position_sample, ref start_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) < 0)
									return result;
								peak_ad_value_int16 = Convert.ToInt16(peak_ad_value_int8);
							}
							if (result > 0)
							{
								if (ascan_v_ != null) ascan_v_.LoadHWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample);
								if (ascan_h_ != null) ascan_h_.LoadHWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample);
							}
						}
					}

					for (i = 0; i < UTSCOPE.RangeSWGatesNumber(); i++)
					{
						if (UTSCOPE.GetSWGateEnable(i, id_vch_) == 1)
						{
							if (UTSCOPE.GetSWGateType(i, id_vch_) == 6)
							{
								if ((result = UTSCOPE.GetBufferSWGate_MultiplePeaks(ref multiple_peak_ad_value_, ref multiple_position_, ref start_sample, ref multiple_peak_value_, ref multiple_position_time_, ref multiple_position_distance_, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) > 0)
								{
									if (ascan_v_ != null) ascan_v_.LoadSWGateMultiplePeak(i, alarm == 1, multiple_peak_ad_value_, multiple_position_, multiple_peak_value_, multiple_position_time_, multiple_position_distance_, start_sample);
									if (ascan_h_ != null) ascan_h_.LoadSWGateMultiplePeak(i, alarm == 1, multiple_peak_ad_value_, multiple_position_, multiple_peak_value_, multiple_position_time_, multiple_position_distance_, start_sample);
								}
							}
							else
							{
								if ((result = UTSCOPE.GetBufferSWGate(ref peak_ad_value_int16, ref position_sample, ref start_sample, ref end_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, idx_ascan_paint_, idx_bscan_paint_, i, id_vch_)) > 0)
								{
									if (ascan_v_ != null) ascan_v_.LoadSWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample, end_sample);
									if (ascan_h_ != null) ascan_h_.LoadSWGatePeak(i, alarm == 1, peak_ad_value_int16, position_sample, peak_value, position_time, position_distance, start_sample, end_sample);
								}
							}
						}
					}
				}
			}
			return acquiring_ ? 1 : 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLViewConfiguration xml)
		{
			if (xml != null)
			{
				// A-Scan
				if (ascan_v_ != null) 
					ascan_v_.UpdateXML(xml.FileName, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString(), UTGraph.Constants.sASCAN_VERTICAL_CONFIG);
				if (ascan_h_ != null) 
					ascan_h_.UpdateXML(xml.FileName, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString(), UTGraph.Constants.sASCAN_HORIZONTAL_CONFIG);

				// B-Scan
				if (bscan_ != null)
					bscan_.UpdateXML(xml.FileName, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString());

				if (cscan_amplitude_ != null)
				{
					// C-Scan Amplitude
					cscan_amplitude_.UpdateXML(xml.FileName, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString(), TOOLS.Constants.sCSCAN_AMPLITUDE_CONFIG);

					// C-Scan Position
					cscan_amplitude_.UpdateXML(xml.FileName, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString(), TOOLS.Constants.sCSCAN_POSITION_CONFIG);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LoadXML(String xml_file)//XMLViewConfiguration xml)
		{
			if (xml_file != null)
			{
				// A-Scan
				if (ascan_h_ != null) ascan_h_.LoadXML(xml_file, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString());
				if (ascan_v_ != null) ascan_v_.LoadXML(xml_file, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString());

				// B-Scan
				if (bscan_ != null)
					bscan_.LoadXML(xml_file, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString());

				// C-Scan Amplitude
				if (cscan_amplitude_ != null)
					cscan_amplitude_.LoadXML(xml_file, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString(), TOOLS.Constants.sCSCAN_AMPLITUDE_CONFIG);

				// C-Scan Position
				if (cscan_position_ != null)
					cscan_position_.LoadXML(xml_file, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString(), TOOLS.Constants.sCSCAN_POSITION_CONFIG);

				// C-Scan Atenuación
				if (cscan_attenuation_ != null)
					cscan_attenuation_.LoadXML(xml_file, UTGraph.Constants.sVCH_VIEW_CONFIG + id_vch_.ToString(), TOOLS.Constants.sCSCAN_POSITION_CONFIG);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetAScanIndex()
		{
			if (bscan_ != null) return bscan_.GetPositionSelected_X();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetBScanIndex()
		{
			if (cscan_amplitude_ != null) return cscan_amplitude_.GetPositionSelected_Y();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SelectCursos_Visible(bool data)
		{
			if (bscan_ != null)
			{
				bscan_.SelectorCursor.Enabled = data;
				bscan_.TrackBar_X_Visible(data);
			}
			if (cscan_position_ != null)
			{
				cscan_position_.SelectorCursor.Enabled = data;
				cscan_position_.TrackBar_X_Visible(data);
				if (n_lines_aux_ > 1) cscan_position_.TrackBar_Y_Visible(data);
				else cscan_position_.TrackBar_Y_Visible(false);
			}
			if (cscan_amplitude_ != null)
			{
				cscan_amplitude_.SelectorCursor.Enabled = data;
				cscan_amplitude_.TrackBar_X_Visible(data);
				if (n_lines_aux_ > 1) cscan_amplitude_.TrackBar_Y_Visible(data);
				else cscan_amplitude_.TrackBar_Y_Visible(false);
			}
			if (cscan_attenuation_ != null)
			{
				cscan_attenuation_.SelectorCursor.Enabled = data;
				cscan_attenuation_.TrackBar_X_Visible(data);
				if (n_lines_aux_ > 1) cscan_attenuation_.TrackBar_Y_Visible(data);
				else cscan_attenuation_.TrackBar_Y_Visible(false);
			}
		}

		#endregion public Methods

		#region private Methods

		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PanelCScan_SizeChanged(object sender, EventArgs e)
		{
			panel_cscan_amplitude_.Width = ((Panel)sender).Width / 2;
		}

#endregion private Methods
	}
}
