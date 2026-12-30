using UTView.TOOLS;
using UTSCOPE_Wrapper;
using WinControl;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace UTView.GUI
{
	public class FormUTConfig_DSP : FormBase
    {
		#region Data Types

		#endregion Data Types

		#region Fields

		private FormUTConfig form_config_ = null;

		private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
        private Color color_checkbox_ = Color.CadetBlue;

		private GroupBox groupbox_FIR_ = null;
		private CheckBox checkbox_FIREnabled_ = null;
		private GUIControl fir_low_frequency_ = null;
		private GUIControl fir_high_frequency_ = null;

        private GroupBox groupbox_AScanAlignment_ = null;
        private CheckBox checkbox_AScanAlignmentEnabled_ = null;
        private GUIControl ascan_alignment_start_ = null; 
		private GUIControl ascan_alignment_end_ = null;
        private GUIControl ascan_alignment_threshold_ = null;
        
		private GroupBox groupbox_DSP_ = null;
		private CheckBox checkbox_WAVELET_ = null;
        private Button button_WAVELET_ = null;
        private Panel panel_DSP_ = null;
		private GroupBox groupbox_DSPType_ = null;
		private RadioButton radiobutton_DSPNone_ = null;
		private RadioButton radiobutton_DSPAverage_ = null;
		private RadioButton radiobutton_DSPEMI_ = null;
		private GUIControl dsp_emi_signals_ = null;
		private GUIControl dsp_avr_signals_ = null;

		private GroupBox groupbox_EMA_ = null;
		private CheckBox checkbox_EMA_ = null;
		private GUIControl ema_factor_ = null;

		private GroupBox groupbox_SMA_ = null;
		private CheckBox checkbox_SMA_ = null;
		private GUIControl sma_kernel_ = null;

		private GroupBox groupbox_DSPImage_ = null;
		private GroupBox groupbox_DSPImageMean_ = null;
		private CheckBox checkbox_DSPImageMean_ = null;
		private Label label_DSPMeanKernel_Samples_ = null;
		private Label label_DSPMeanKernel_Signals_ = null;
		private NumericUpDown numericupdown_DSPMeanKernel_Samples_ = null;
		private NumericUpDown numericupdown_DSPMeanKernel_Signals_ = null;
		private GroupBox groupbox_DSPImageMedian_ = null;
		private CheckBox checkbox_DSPImageMedian_ = null;
		private Label label_DSPMedianKernel_Samples_ = null;
		private Label label_DSPMedianKernel_Signals_ = null;
		private NumericUpDown numericupdown_DSPMedianKernel_Samples_ = null;
		private NumericUpDown numericupdown_DSPMedianKernel_Signals_ = null;

		private GUIControl sampling_frequency_ = null;
		private GUIControl reduction_factor_ = null;

		private Utils utils_ = new Utils();

		private Panel panel_1_1_ = null;
        private Panel panel_AScanAlignment_ = null;
        private Panel panel_1_2_ = null;
		private Panel panel_1_3_ = null;
		private Panel panel_1_4_ = null;

		private String unit_ = "mm";

		#endregion

		#region Properties

		#endregion

		#region Methods Public

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormUTConfig_DSP(Control.ControlCollection control_main, Rectangle display_rectangle, FormUTConfig form_config, FormMain form_main) :
			base (control_main, display_rectangle, form_main)
        {
			form_config_ = form_config;

			CreatePanel_1_1();
			CreatePanel_AScanAlignment();
			CreatePanel_1_2();
			CreatePanel_1_3();
			CreatePanel_1_4();			

			ResizeControls();
			UpdateValue();
        }
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdateValue()
		{
			Int32 data_int = 0, kernel_samples = 0, kernel_signals = 0;
			float data_float = 0;
			bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;

			checkbox_WAVELET_.Checked = UTSCOPE.GetWaveletEnable();

            checkbox_EMA_.Checked = UTSCOPE.GetEMAFilter(ref data_float);
			ema_factor_.SetValue(Convert.ToDecimal(data_float));
			ema_factor_.Enabled(checkbox_EMA_.Checked);

			checkbox_SMA_.Checked = UTSCOPE.GetSMAFilter(ref data_int);
			sma_kernel_.SetValue(data_int);
			sma_kernel_.Enabled(checkbox_SMA_.Checked);

			checkbox_FIREnabled_.Checked = UTSCOPE.GetHWRFFilterEnable();

			if (fir_low_frequency_.Unit == "KHz") fir_low_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetHWRFFilterLow() * 1000));
			else fir_low_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetHWRFFilterLow()));

			if (fir_high_frequency_.Unit == "KHz") fir_high_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetHWRFFilterHigh() * 1000));
			else fir_high_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetHWRFFilterHigh()));
            fir_low_frequency_.Enabled(checkbox_FIREnabled_.Checked);
            fir_high_frequency_.Enabled(checkbox_FIREnabled_.Checked);

            checkbox_AScanAlignmentEnabled_.Checked = UTSCOPE.GetAScanAlignmentEnabled();
            ascan_alignment_start_.SetValue(Convert.ToDecimal(UTSCOPE.GetAScanAlignmentStartDistance()));
            ascan_alignment_end_.SetValue(Convert.ToDecimal(UTSCOPE.GetAScanAlignmentEndDistance()));
            ascan_alignment_threshold_.SetValue(Convert.ToDecimal(UTSCOPE.GetAScanAlignmentThreshold()));
            ascan_alignment_start_.Enabled(checkbox_AScanAlignmentEnabled_.Checked); 
			ascan_alignment_end_.Enabled(checkbox_AScanAlignmentEnabled_.Checked);
            ascan_alignment_threshold_.Enabled(checkbox_AScanAlignmentEnabled_.Checked);

            switch (UTSCOPE.GetProcessingType())
			{
				case 1: radiobutton_DSPAverage_.Checked = true; break;
				case 2: radiobutton_DSPEMI_.Checked = true; break;
				default: radiobutton_DSPNone_.Checked = true; break;
			}

			sampling_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetDownSamplingFactor()));
			reduction_factor_.SetValue(Convert.ToDecimal(UTSCOPE.GetReductionFactor()));

			dsp_avr_signals_.SetValue(Convert.ToDecimal(UTSCOPE.GetAverageNSignalsRegister()));
			dsp_emi_signals_.SetValue(Convert.ToDecimal(UTSCOPE.GetEMIFilterNSignalsRegister()));

			dsp_avr_signals_.Enabled(radiobutton_DSPAverage_.Checked);
			dsp_emi_signals_.Enabled(radiobutton_DSPEMI_.Checked);

			//checkbox_DSPImageMean_.Checked = UTSCOPE.GetDSPImageMean(ref kernel_samples, ref kernel_signals);
			numericupdown_DSPMeanKernel_Samples_.Value = kernel_samples > 0 ? kernel_samples : numericupdown_DSPMeanKernel_Samples_.Value;
			numericupdown_DSPMeanKernel_Signals_.Value = kernel_signals > 0 ? kernel_signals : numericupdown_DSPMeanKernel_Signals_.Value;

			//checkbox_DSPImageMedian_.Checked = UTSCOPE.GetDSPImageMedian(ref kernel_samples, ref kernel_signals);
			numericupdown_DSPMedianKernel_Samples_.Value = kernel_samples > 0 ? kernel_samples : numericupdown_DSPMedianKernel_Samples_.Value;
			numericupdown_DSPMedianKernel_Signals_.Value = kernel_signals > 0 ? kernel_signals : numericupdown_DSPMedianKernel_Signals_.Value;

			numericupdown_DSPMeanKernel_Samples_.Enabled = checkbox_DSPImageMean_.Checked;
			numericupdown_DSPMeanKernel_Signals_.Enabled = checkbox_DSPImageMean_.Checked;
			numericupdown_DSPMedianKernel_Samples_.Enabled = checkbox_DSPImageMedian_.Checked;
			numericupdown_DSPMedianKernel_Signals_.Enabled = checkbox_DSPImageMedian_.Checked;

			if (UTSCOPE.ALOG_GetAmplifierType() == 1)
			{
				//if (!Form_LogarithmicCalibration->Visible)
				//{
				//	ctrlGain->Activo(false);
				//	gui_dynamic_range_.Enabled(false);
				//	cbAttenuator->Enabled = false;
				//	cb_HWFIRFilterEnabled->Enabled = false;
				//	ctrlFIRLowFrequency->Activo(false);
				//	ctrlFIRHighFrequency->Activo(false);
				//}
			}
			else
			{
				checkbox_FIREnabled_.Enabled = true;
				fir_low_frequency_.Enabled(checkbox_FIREnabled_.Checked);
				fir_high_frequency_.Enabled(checkbox_FIREnabled_.Checked);
			}

			if (form_config_ != null) form_config_.FormResize();

			if (gui_control_enabled) GUIControlEnabled = true;
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLAPPConfig xml)
		{
			if (xml != null)
			{
				if (fir_low_frequency_.Unit == "KHz") xml.SetControl_Index(Constants.gui_RF_FILTER_LOW_KHZ, fir_low_frequency_.StepIndex);
				else xml.SetControl_Index(Constants.gui_RF_FILTER_LOW_MHZ, fir_low_frequency_.StepIndex);
				if (fir_high_frequency_.Unit == "KHz") xml.SetControl_Index(Constants.gui_RF_FILTER_HIGH_KHZ, fir_high_frequency_.StepIndex);
				else xml.SetControl_Index(Constants.gui_RF_FILTER_HIGH_MHZ, fir_high_frequency_.StepIndex);
				xml.SetControl_Index(Constants.gui_AVERAGE_NUMBER, dsp_avr_signals_.StepIndex);
				xml.SetControl_Index(Constants.gui_EMI_NUMBER, dsp_emi_signals_.StepIndex);
				xml.SetControl_Index(Constants.gui_SAMPLING_FREQUENCY, sampling_frequency_.StepIndex);
				xml.SetControl_Index(Constants.gui_REDUCTION_FACTOR, reduction_factor_.StepIndex);
				xml.SetControl_Index(Constants.gui_EMA_FACTOR, ema_factor_.StepIndex);
				xml.SetControl_Index(Constants.gui_SMA_KERNEL, sma_kernel_.StepIndex);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void GUIControls_Size(Int32 size_value, Int32 size_step, Int32 height_scroll)
		{
			sampling_frequency_.SetSize(size_value, size_step, height_scroll);
			ResizeControls();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnitTime()
		{
			unit_ = "μs";
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnitDistance()
		{
			unit_ = "mm";
		}

		#endregion Methods Public

		#region Methods Private

		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_1_1()
		{
			List<float> array_float = new List<float>();
			Int32 data_int, decimal_places;
			String str_1, str_2;
			float min_value, max_value;

			panel_1_1_ = new Panel { Name = "panel_1_1_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL };
			PanelMain.Controls.Add(panel_1_1_);

			groupbox_FIR_ = new GroupBox
			{
				Name = "groupbox_FIR_",
				//Location = new Point(0, 0),
				Text = "Band-Pass FIR Filter",
				AutoSize = false,
			};
			if (panel_1_1_ != null) panel_1_1_.Controls.Add(groupbox_FIR_);
			else PanelMain.Controls.Add(groupbox_FIR_);

			// FIR Enabled
			checkbox_FIREnabled_ = new CheckBox
			{
				Name = "checkbox_FIREnabled_",
				Text = "Enabled",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(5, 20)
			};
			checkbox_FIREnabled_.CheckedChanged += new EventHandler(FIRChanged);
			groupbox_FIR_.Controls.Add(checkbox_FIREnabled_);

			// FIR Low Frequency
			if (UTSCOPE.InfoBandwidthSystem() == 1)
			{
				str_1 = "KHz";
				decimal_places = 0;
				min_value = UTSCOPE.RangeMinRFFilter() * 1000;
				max_value = UTSCOPE.RangeMaxRFFilter() * 1000;
			}
			else
			{
				str_1 = "MHz";
				decimal_places = 2;
				min_value = UTSCOPE.RangeMinRFFilter();
				max_value = UTSCOPE.RangeMaxRFFilter();
			}
			if (UTSCOPE.InfoBandwidthSystem() == 0) str_2 = Constants.gui_RF_FILTER_LOW_BROADBAND_MHZ;
			else if (UTSCOPE.InfoBandwidthSystem() == 1) str_2 = Constants.gui_RF_FILTER_LOW_KHZ;
			else str_2 = Constants.gui_RF_FILTER_LOW_MHZ;

			fir_low_frequency_ = new GUIControl(groupbox_FIR_.Controls, "Low Frequency", str_1, 5, checkbox_FIREnabled_.Bottom + 3, min_value, max_value, decimal_places);
			fir_low_frequency_.OnChangeEvent(this.FIRChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(str_2, out data_int))
				fir_low_frequency_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(str_2, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			fir_low_frequency_.Steps(array_float);
			fir_low_frequency_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(str_2, out data_int)) fir_low_frequency_.SetStepIndex(data_int);

			// FIR High Frequency
			if (UTSCOPE.InfoBandwidthSystem() == 0) str_2 = Constants.gui_RF_FILTER_HIGH_BROADBAND_MHZ;
			else if (UTSCOPE.InfoBandwidthSystem() == 1) str_2 = Constants.gui_RF_FILTER_HIGH_KHZ;
			else str_2 = Constants.gui_RF_FILTER_HIGH_MHZ;

			fir_high_frequency_ = new GUIControl(groupbox_FIR_.Controls, "High Frequency", str_1, fir_low_frequency_.Right + 3, fir_low_frequency_.Top(), min_value, max_value, decimal_places);
			fir_high_frequency_.OnChangeEvent(this.FIRChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(str_2, out data_int))
				fir_high_frequency_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(str_2, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			fir_high_frequency_.Steps(array_float);
			fir_high_frequency_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(str_2, out data_int)) fir_high_frequency_.SetStepIndex(data_int);

			return ResizePanel_1_1();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_1_1()
		{
			groupbox_FIR_.Width = fir_high_frequency_.Right + fir_low_frequency_.Left();
			groupbox_FIR_.Height = fir_high_frequency_.Bottom + 5;

			if (panel_1_1_ != null) panel_1_1_.Size = groupbox_FIR_.Size;
			return new Rectangle(groupbox_FIR_.Location, groupbox_FIR_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_1_1(Int32 panel_width)
		{
			if (groupbox_FIR_ != null) groupbox_FIR_.Width = panel_width;
			if (panel_1_1_ != null) panel_1_1_.Width = panel_width;
			if (groupbox_FIR_ != null) utils_.AlignHorizontalCenterControls(groupbox_FIR_);
			if (panel_1_1_ != null) utils_.AlignHorizontalCenterControls(panel_1_1_);
		}
        // -----------------------------------------------------------------------------
        /**
		 
		*/
        // -----------------------------------------------------------------------------
        private Rectangle CreatePanel_AScanAlignment()
        {
            List<float> array_float = new List<float>();
            Int32 data_int, decimal_places;
            String str_1, str_2;
            float min_value, max_value;

            panel_AScanAlignment_ = new Panel { Name = "panel_AScanAlignment_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL };
            PanelMain.Controls.Add(panel_AScanAlignment_);

            groupbox_AScanAlignment_ = new GroupBox
            {
                Name = "groupbox_AScanAlignment_",
                //Location = new Point(0, 0),
                Text = "A-Scan Alignment",
                AutoSize = false,
            };
            if (panel_AScanAlignment_ != null) panel_AScanAlignment_.Controls.Add(groupbox_AScanAlignment_);
            else PanelMain.Controls.Add(groupbox_AScanAlignment_);

            // AScan Alignment Enabled
            checkbox_AScanAlignmentEnabled_ = new CheckBox
            {
                Name = "checkbox_AScanAlignmentEnabled_",
                Text = "Enabled",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = font_checkbox_,
                Location = new Point(5, 20)
            };
            checkbox_AScanAlignmentEnabled_.CheckedChanged += new EventHandler(AScanAlignmentChanged);
            groupbox_AScanAlignment_.Controls.Add(checkbox_AScanAlignmentEnabled_);

            // AScan Alignment Threshold
            if (UTSCOPE.InfoBandwidthSystem() == 0) str_2 = Constants.gui_RF_FILTER_LOW_BROADBAND_MHZ;
            else if (UTSCOPE.InfoBandwidthSystem() == 1) str_2 = Constants.gui_RF_FILTER_LOW_KHZ;
            else str_2 = Constants.gui_RF_FILTER_LOW_MHZ;

            ascan_alignment_threshold_ = new GUIControl(groupbox_AScanAlignment_.Controls, "Threshold", "%", 5, checkbox_AScanAlignmentEnabled_.Bottom + 3, 0, 100, 0);
            ascan_alignment_threshold_.OnChangeEvent(this.AScanAlignmentChanged);

            //if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(str_2, out data_int))
            //    ascan_alignment_threshold_.SetPrecision(data_int);
            array_float.Clear();
            //if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(str_2, array_float);
            if (array_float.Count == 0)
            {
                array_float.Clear();
                array_float.Add(1);
                array_float.Add(5);
                array_float.Add(10);
                //array_float.Add(50);
            }
            ascan_alignment_threshold_.Steps(array_float);
            ascan_alignment_threshold_.AlignHorizontal();
            if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(str_2, out data_int)) ascan_alignment_threshold_.SetStepIndex(data_int);

            // AScan Alignment Range
            if (UTSCOPE.InfoBandwidthSystem() == 0) str_2 = Constants.gui_RF_FILTER_HIGH_BROADBAND_MHZ;
            else if (UTSCOPE.InfoBandwidthSystem() == 1) str_2 = Constants.gui_RF_FILTER_HIGH_KHZ;
            else str_2 = Constants.gui_RF_FILTER_HIGH_MHZ;

            ascan_alignment_start_ = new GUIControl(groupbox_AScanAlignment_.Controls, "Gate Start", "mm", ascan_alignment_threshold_.Right + 3, ascan_alignment_threshold_.Top(), 0, 1000, 0);
            ascan_alignment_start_.OnChangeEvent(this.AScanAlignmentChanged);
            //if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(str_2, out data_int))
            //    ascan_alignment_end_.SetPrecision(data_int);
            array_float.Clear();
            //if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(str_2, array_float);
            if (array_float.Count == 0)
            {
                array_float.Clear();
                array_float.Add(1);
                array_float.Add(5);
                array_float.Add(10);
                //array_float.Add(50);
            }
            ascan_alignment_start_.Steps(array_float);
            ascan_alignment_start_.AlignHorizontal();
            if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(str_2, out data_int)) ascan_alignment_start_.SetStepIndex(data_int);

            ascan_alignment_end_ = new GUIControl(groupbox_AScanAlignment_.Controls, "Gate End", "mm", ascan_alignment_start_.Right + 3, ascan_alignment_start_.Top(), 0, 1000, 0);
            ascan_alignment_end_.OnChangeEvent(this.AScanAlignmentChanged);
            //if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(str_2, out data_int))
            //    ascan_alignment_end_.SetPrecision(data_int);
            array_float.Clear();
            //if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(str_2, array_float);
            if (array_float.Count == 0)
            {
                array_float.Clear();
                array_float.Add(1);
                array_float.Add(5);
                array_float.Add(10);
                //array_float.Add(50);
            }
            ascan_alignment_end_.Steps(array_float);
            ascan_alignment_end_.AlignHorizontal();
            if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(str_2, out data_int)) ascan_alignment_end_.SetStepIndex(data_int);

            return ResizePanel_AScanAlignment();
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private Rectangle ResizePanel_AScanAlignment()
        {
            groupbox_AScanAlignment_.Width = ascan_alignment_threshold_.Right + ascan_alignment_threshold_.Left();
            groupbox_AScanAlignment_.Height = ascan_alignment_end_.Bottom + 5;

            if (panel_AScanAlignment_ != null) panel_AScanAlignment_.Size = groupbox_AScanAlignment_.Size;
            return new Rectangle(groupbox_AScanAlignment_.Location, groupbox_AScanAlignment_.Size);
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void AlignPanel_AScanAlignment(Int32 panel_width)
        {
            if (groupbox_AScanAlignment_ != null) groupbox_AScanAlignment_.Width = panel_width;
            if (panel_AScanAlignment_ != null) panel_AScanAlignment_.Width = panel_width;
            if (groupbox_AScanAlignment_ != null) utils_.AlignHorizontalCenterControls(groupbox_AScanAlignment_);
            if (panel_AScanAlignment_ != null) utils_.AlignHorizontalCenterControls(panel_AScanAlignment_);
        }
        // -----------------------------------------------------------------------------
        /**
		 
		*/
        // -----------------------------------------------------------------------------
        private Rectangle CreatePanel_1_2()
		{
			List<float> array_float = new List<float>();
			Int32 data_int;

			panel_1_2_ = new Panel { Name = "panel_1_2_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL };
			PanelMain.Controls.Add(panel_1_2_);

			groupbox_DSP_ = new GroupBox
			{
				Name = "groupbox_DSP_",
				//Location = new Point(groupbox_FIR_.Left, groupbox_FIR_.Bottom + 3),
				Text = "Digital Signal Processing",
				AutoSize = false,
			};
			if (panel_1_2_ != null) panel_1_2_.Controls.Add(groupbox_DSP_);
			else PanelMain.Controls.Add(groupbox_DSP_);

            // WAVELET - Enabled
            checkbox_WAVELET_ = new CheckBox
            {
                Name = "checkbox_WAVELET_",
                Text = "Wavelet Enabled",
				TextAlign = ContentAlignment.MiddleLeft,
				CheckAlign = ContentAlignment.MiddleLeft,
                Location = new Point(groupbox_DSP_.DisplayRectangle.Left + 5, groupbox_DSP_.DisplayRectangle.Top + 5),
            };
            checkbox_WAVELET_.Click += new EventHandler(WAVELETChanged);
            //checkbox_WAVELET_.Visible = false;
            groupbox_DSP_.Controls.Add(checkbox_WAVELET_);

            // Start
            button_WAVELET_ = new Button
            {
                Name = String.Format("button_WAVELET_"),
                Text = "Reload Wavelet",
                AutoSize = true,
                ForeColor = Color.Black,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
                Location = new Point(checkbox_WAVELET_.Right + 5, checkbox_WAVELET_.Top),
                Width = 100,//(gui.label_length_unit.Right - gui.label_length.Left) / 2,
            };
            button_WAVELET_.Click += new EventHandler(WAVELETReload);
            //button_WAVELET_.Visible = false;
            groupbox_DSP_.Controls.Add(button_WAVELET_);

            panel_DSP_ = new Panel
            {
                Name = "panel_DSP_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL + TOOLS.Constants.gui_ALIGN_VERTICAL,
                Location = new Point(checkbox_WAVELET_.Left, checkbox_WAVELET_.Bottom + 5),
                //BackColor = Color.Red,
            };
            groupbox_DSP_.Controls.Add(panel_DSP_);

			// Digital Signal Processing Type
			groupbox_DSPType_ = new GroupBox
			{
				Name = "groupbox_DSPType_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL + TOOLS.Constants.gui_ALIGN_VERTICAL,
				Location = new Point(checkbox_WAVELET_.Left, checkbox_WAVELET_.Bottom + 5),
				Text = "Processing Type",
				AutoSize = false,
				//Dock = DockStyle.Top,
			};
			panel_DSP_.Controls.Add(groupbox_DSPType_);

			// DSP type: None
			radiobutton_DSPNone_ = new RadioButton
			{
				Name = "radiobutton_DSPNone_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "None",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(groupbox_DSPType_.DisplayRectangle.Left, groupbox_DSPType_.DisplayRectangle.Top)
			};
			radiobutton_DSPNone_.Click += new EventHandler(DSPChanged);
			groupbox_DSPType_.Controls.Add(radiobutton_DSPNone_);

			// DSP type: Average
			radiobutton_DSPAverage_ = new RadioButton
			{
				Name = "radiobutton_DSPAverage_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "Average",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(radiobutton_DSPNone_.Right, radiobutton_DSPNone_.Top)
			};
			radiobutton_DSPAverage_.Click += new EventHandler(DSPChanged);
			groupbox_DSPType_.Controls.Add(radiobutton_DSPAverage_);

			// DSP type: EMI
			radiobutton_DSPEMI_ = new RadioButton
			{
				Name = "radiobutton_DSPEMI_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "EMI",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(radiobutton_DSPAverage_.Right, radiobutton_DSPAverage_.Top)
			};
			radiobutton_DSPEMI_.Click += new EventHandler(DSPChanged);
			groupbox_DSPType_.Controls.Add(radiobutton_DSPEMI_);
			groupbox_DSPType_.Width = radiobutton_DSPEMI_.Right + 5;

			// DSP Average Signals
			dsp_avr_signals_ = new GUIControl(panel_DSP_.Controls,
													"Avr. Signals",
													"",
													panel_DSP_.DisplayRectangle.Left,
													panel_DSP_.DisplayRectangle.Top,
													0,
													7,
													0,
													true,
													false,
													false,
													true);
			dsp_avr_signals_.OnChangeEvent(DSPChanged);
			dsp_avr_signals_.ValueToView(View_Average);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_AVERAGE_NUMBER, out data_int))
				dsp_avr_signals_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_AVERAGE_NUMBER, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			dsp_avr_signals_.Steps(array_float);
			dsp_avr_signals_.AlignHorizontal();
			dsp_avr_signals_.AlignVertical();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_AVERAGE_NUMBER, out data_int)) dsp_avr_signals_.SetStepIndex(data_int);

			// DSP EMI Signals
			dsp_emi_signals_ = new GUIControl(panel_DSP_.Controls,
													"EMI Signals",
													"",
													dsp_avr_signals_.Right + 3,
													dsp_avr_signals_.Top(),
													0,
													3,
													0,
													true,
													false,
													false,
													true);
			dsp_emi_signals_.OnChangeEvent(DSPChanged);
			dsp_emi_signals_.ValueToView(View_EMI);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_EMI_NUMBER, out data_int))
				dsp_emi_signals_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_EMI_NUMBER, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			dsp_emi_signals_.Steps(array_float);
			dsp_emi_signals_.AlignHorizontal();
			dsp_emi_signals_.AlignVertical();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_EMI_NUMBER, out data_int)) dsp_emi_signals_.SetStepIndex(data_int);

			// EMA Filter
			groupbox_EMA_ = new GroupBox
			{
				Name = "groupbox_EMA_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL + TOOLS.Constants.gui_ALIGN_VERTICAL,
				Text = "EMA Filter",
				AutoSize = false,
				Location = new Point(groupbox_DSP_.DisplayRectangle.Left, groupbox_DSP_.DisplayRectangle.Top),
			};
			groupbox_DSP_.Controls.Add(groupbox_EMA_);

			// EMA Filter - Enabled
			checkbox_EMA_ = new CheckBox
			{
				Name = "checkbox_EMA_",
				Text = "Enabled",
				Location = new Point(groupbox_EMA_.DisplayRectangle.Left, groupbox_EMA_.DisplayRectangle.Top),
			};
			checkbox_EMA_.Click += new EventHandler(EMAChanged);
			groupbox_EMA_.Controls.Add(checkbox_EMA_);

			// EMA Filter - Factor
			ema_factor_ = new GUIControl(groupbox_EMA_.Controls, "EMA Factor", "", groupbox_EMA_.DisplayRectangle.Left, checkbox_EMA_.Bottom, 0, 1, 3);
			ema_factor_.OnChangeEvent(EMAChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_EMA_FACTOR, out data_int))
				ema_factor_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_EMA_FACTOR, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			ema_factor_.Steps(array_float);
			ema_factor_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_EMA_FACTOR, out data_int)) ema_factor_.SetStepIndex(data_int);

			groupbox_EMA_.Width = ema_factor_.Right;
			groupbox_EMA_.Height = ema_factor_.Bottom;

			// SMA Filter
			groupbox_SMA_ = new GroupBox
			{
				Name = "groupbox_SMA_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL + TOOLS.Constants.gui_ALIGN_VERTICAL,
				Text = "SMA Filter",
				AutoSize = false,
				Location = new Point(groupbox_DSP_.DisplayRectangle.Left, groupbox_DSP_.DisplayRectangle.Top),
			};
			groupbox_DSP_.Controls.Add(groupbox_SMA_);

			// SMA Filter - Enabled
			checkbox_SMA_ = new CheckBox
			{
				Name = "checkbox_SMA_",
				Text = "Enabled",
				Location = new Point(groupbox_EMA_.DisplayRectangle.Left, groupbox_EMA_.DisplayRectangle.Top),
			};
			checkbox_SMA_.Click += new EventHandler(SMAChanged);
			groupbox_SMA_.Controls.Add(checkbox_SMA_);

			// EMA Filter - Factor
			sma_kernel_ = new GUIControl(groupbox_SMA_.Controls,
													"SMA Kernel",
													"",
													groupbox_SMA_.DisplayRectangle.Left,
													checkbox_SMA_.Bottom,
													1,
													50,
													0,
													true,
													false,
													false,
													true);
			sma_kernel_.OnChangeEvent(SMAChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_SMA_KERNEL, out data_int))
				sma_kernel_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_SMA_KERNEL, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			sma_kernel_.Steps(array_float);
			sma_kernel_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_SMA_KERNEL, out data_int)) sma_kernel_.SetStepIndex(data_int);

			groupbox_SMA_.Width = sma_kernel_.Right;
			groupbox_SMA_.Height = sma_kernel_.Bottom;

			return ResizePanel_1_2();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_1_2()
		{
			groupbox_DSPType_.Height = radiobutton_DSPNone_.Bottom + 3;
			radiobutton_DSPNone_.Left = radiobutton_DSPNone_.Parent.DisplayRectangle.Left;
			radiobutton_DSPEMI_.Left = radiobutton_DSPNone_.Right + 3;
			radiobutton_DSPAverage_.Left = radiobutton_DSPEMI_.Right + 3;
			groupbox_DSPType_.Width = radiobutton_DSPAverage_.Right + 3;

			dsp_avr_signals_.Top(groupbox_DSPType_.Bottom + 5);
			dsp_emi_signals_.Top(dsp_avr_signals_.Top());
			if (groupbox_DSPType_.Right > dsp_emi_signals_.Right) panel_DSP_.Width = radiobutton_DSPEMI_.Right + radiobutton_DSPEMI_.Left + 50;
			else panel_DSP_.Width = dsp_emi_signals_.Right + dsp_avr_signals_.Left() + 50;
			panel_DSP_.Height = dsp_emi_signals_.Bottom + 30;

			groupbox_EMA_.Left = panel_DSP_.Right;
			groupbox_SMA_.Left = groupbox_EMA_.Right;

			groupbox_DSP_.Height = panel_DSP_.Height + 15;

			panel_DSP_.Width = dsp_avr_signals_.Width + dsp_emi_signals_.Width + 20;
			groupbox_DSP_.Width = panel_DSP_.Width + groupbox_EMA_.Width + groupbox_SMA_.Width + 30;

			if (panel_1_2_ != null) panel_1_2_.Size = groupbox_DSP_.Size;
			return new Rectangle(groupbox_DSP_.Location, groupbox_DSP_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_1_2(Int32 panel_width)
		{
			//return;
			if (groupbox_DSP_ != null) groupbox_DSP_.Width = panel_width;
			utils_.AlignCenterControls(panel_DSP_);
			utils_.AlignCenterControls(groupbox_DSP_);
			//utils_.AlignHorizontalCenterControls(panel_DSP_2_);
			//utils_.AlignVerticalCenterControls(panel_DSP_2_);
			//utils_.AlignHorizontalCenterControls(panel_DSP_1_);
			//utils_.AlignVerticalCenterControls(panel_DSP_1_);
			//if (groupbox_DSPType_ != null)
			//{
			//groupbox_DSPType_.Width = panel_width - 10;
			//groupbox_DSPType_.Left = (panel_width - groupbox_DSPType_.Width) / 2;
			//	utils_.AlignHorizontalCenterControls(groupbox_DSPType_);
			//}
			if (panel_1_2_ != null) panel_1_2_.Width = panel_width;
			if (panel_1_2_ != null) utils_.AlignHorizontalCenterControls(panel_1_2_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void CreatePanel_1_3()
		{
			List<float> array_float = new List<float>();
			Int32 data_int;

			panel_1_3_ = new Panel { Name = "panel_1_3_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL };
			PanelMain.Controls.Add(panel_1_3_);

			// Sampling Frequency
			sampling_frequency_ = new GUIControl(panel_1_3_.Controls,
													"Sampling Frequency",
													"MHz",
													0,//groupbox_DSP_.Left,
													0,//groupbox_DSP_.Bottom + 5,
													UTSCOPE.RangeMinDecimationFactor(),
													UTSCOPE.RangeMaxDecimationFactor(),
													6,
													true,
													false,
													false,
													true);
			sampling_frequency_.OnChangeEvent(SamplingFrequencyChanged);
			sampling_frequency_.ValueToView(View_SamplingFrequency);
			sampling_frequency_.Scroll_RightToLeft(true);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_SAMPLING_FREQUENCY, out data_int))
				sampling_frequency_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_SAMPLING_FREQUENCY, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			sampling_frequency_.Steps(array_float);
			sampling_frequency_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_SAMPLING_FREQUENCY, out data_int)) sampling_frequency_.SetStepIndex(data_int);

			// Reduction Factor
			reduction_factor_ = new GUIControl(panel_1_3_.Controls,
													"Reduction Factor",
													"",
													sampling_frequency_.Right + 3,
													sampling_frequency_.Top(),
													0,
													UTSCOPE.RangeMaxReductionFactor(),
													0,
													true,
													false,
													false,
													true);
			reduction_factor_.OnChangeEvent(ReductionFactorChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_REDUCTION_FACTOR, out data_int))
				reduction_factor_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_REDUCTION_FACTOR, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			reduction_factor_.Steps(array_float);
			reduction_factor_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_REDUCTION_FACTOR, out data_int)) reduction_factor_.SetStepIndex(data_int);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_1_3()
		{
			panel_1_3_.Width = reduction_factor_.Right;
			panel_1_3_.Height = reduction_factor_.Bottom;
			return new Rectangle(panel_1_3_.Location, panel_1_3_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_1_3(Int32 panel_width)
		{
			if (panel_1_3_ != null) panel_1_3_.Width = panel_width;
			if (panel_1_3_ != null) utils_.AlignHorizontalCenterControls(panel_1_3_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_1_4()
		{
			List<float> array_float = new List<float>();

			panel_1_4_ = new Panel { Name = "panel_1_4_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL };
			PanelMain.Controls.Add(panel_1_4_);

			groupbox_DSPImage_ = new GroupBox
			{
				Name = "groupbox_DSPImage_",
				//Location = new Point(groupbox_PCI_.Left, groupbox_PCI_.Bottom + 3),
				Text = "Digital Image Processing",
				AutoSize = false,
			};
			if (panel_1_4_ != null) panel_1_4_.Controls.Add(groupbox_DSPImage_);
			else PanelMain.Controls.Add(groupbox_DSPImage_);

			// Digital Image Processing Mean
			groupbox_DSPImageMean_ = new GroupBox
			{
				Name = "groupbox_DSPImageMean_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				ForeColor = Color.CornflowerBlue,
				Location = new Point(groupbox_DSPImage_.DisplayRectangle.Left, groupbox_DSPImage_.DisplayRectangle.Top),
				Text = "Mean",
				AutoSize = false,
			};
			groupbox_DSPImage_.Controls.Add(groupbox_DSPImageMean_);

			// Digital Image Processing Mean - Enable
			checkbox_DSPImageMean_ = new CheckBox
			{
				Name = "checkbox_DSPImageMean_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Location = new Point(5, 20),
				Text = "Enabled",
				AutoSize = false,
			};
			checkbox_DSPImageMean_.Click += new EventHandler(DSPImageChanged);
			groupbox_DSPImageMean_.Controls.Add(checkbox_DSPImageMean_);

			// Digital Image Processing Mean - Kernel Samples
			label_DSPMeanKernel_Samples_ = new Label
			{
				Name = "label_DSPMeanKernel_Samples_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Location = new Point(checkbox_DSPImageMean_.Left, checkbox_DSPImageMean_.Bottom + 3),
				Text = "Samples",
				AutoSize = true,
			};
			groupbox_DSPImageMean_.Controls.Add(label_DSPMeanKernel_Samples_);

			numericupdown_DSPMeanKernel_Samples_ = new NumericUpDown
			{
				Name = "numericupdown_DSPMeanKernel_Samples_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Width = 50,
				AutoSize = false,
				Minimum = 2,
				Location = new Point(label_DSPMeanKernel_Samples_.Right + 5, label_DSPMeanKernel_Samples_.Top - 2)
			};
			numericupdown_DSPMeanKernel_Samples_.Click += new EventHandler(DSPImageChanged);
			groupbox_DSPImageMean_.Controls.Add(numericupdown_DSPMeanKernel_Samples_);

			// Digital Image Processing Median - Kernel Samples
			label_DSPMeanKernel_Signals_ = new Label
			{
				Name = "label_DSPMeanKernel_Signals_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Location = new Point(label_DSPMeanKernel_Samples_.Left, label_DSPMeanKernel_Samples_.Bottom + 10),
				Text = "Signals",
				AutoSize = true,
			};
			groupbox_DSPImageMean_.Controls.Add(label_DSPMeanKernel_Signals_);

			numericupdown_DSPMeanKernel_Signals_ = new NumericUpDown
			{
				Name = "numericupdown_DSPMeanKernel_Signals_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Width = 50,
				AutoSize = false,
				Minimum = 2,
				Location = new Point(label_DSPMeanKernel_Signals_.Right + 5, label_DSPMeanKernel_Signals_.Top - 2)
			};
			numericupdown_DSPMeanKernel_Signals_.Click += new EventHandler(DSPImageChanged);
			groupbox_DSPImageMean_.Controls.Add(numericupdown_DSPMeanKernel_Signals_);

			// Digital Image Processing Median
			groupbox_DSPImageMedian_ = new GroupBox
			{
				Name = "groupbox_DSPImageMedian_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				ForeColor = Color.CornflowerBlue,
				Location = new Point(groupbox_DSPImageMean_.Right + 3, groupbox_DSPImageMean_.Top),
				Text = "Median",
				AutoSize = false,
			};
			groupbox_DSPImage_.Controls.Add(groupbox_DSPImageMedian_);

			// Digital Image Processing Median - Enable
			checkbox_DSPImageMedian_ = new CheckBox
			{
				Name = "checkbox_DSPImageMedian_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Location = new Point(5, 20),
				Text = "Enabled",
				AutoSize = false,
			};
			checkbox_DSPImageMedian_.Click += new EventHandler(DSPImageChanged);
			groupbox_DSPImageMedian_.Controls.Add(checkbox_DSPImageMedian_);

			// Digital Image Processing Median - Kernel Samples
			label_DSPMedianKernel_Samples_ = new Label
			{
				Name = "label_DSPMedianKernel_Samples_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Location = new Point(checkbox_DSPImageMedian_.Left, checkbox_DSPImageMedian_.Bottom + 3),
				Text = "Samples",
				AutoSize = true,
			};
			groupbox_DSPImageMedian_.Controls.Add(label_DSPMedianKernel_Samples_);

			numericupdown_DSPMedianKernel_Samples_ = new NumericUpDown
			{
				Name = "numericupdown_DSPMedianKernel_Samples_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Width = 50,
				AutoSize = false,
				Minimum = 2,
				Location = new Point(label_DSPMedianKernel_Samples_.Right + 5, label_DSPMedianKernel_Samples_.Top - 2)
			};
			numericupdown_DSPMedianKernel_Samples_.Click += new EventHandler(DSPImageChanged);
			groupbox_DSPImageMedian_.Controls.Add(numericupdown_DSPMedianKernel_Samples_);

			// Digital Image Processing Median - Kernel Samples
			label_DSPMedianKernel_Signals_ = new Label
			{
				Name = "label_DSPMedianKernel_Signals_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Location = new Point(label_DSPMedianKernel_Samples_.Left, label_DSPMedianKernel_Samples_.Bottom + 10),
				Text = "Signals",
				AutoSize = true,
			};
			groupbox_DSPImageMedian_.Controls.Add(label_DSPMedianKernel_Signals_);

			numericupdown_DSPMedianKernel_Signals_ = new NumericUpDown
			{
				Name = "numericupdown_DSPMedianKernel_Signals_",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				ForeColor = SystemColors.WindowText,
				Width = 50,
				AutoSize = false,
				Minimum = 2,
				Location = new Point(label_DSPMedianKernel_Signals_.Right + 5, label_DSPMedianKernel_Signals_.Top - 2)
			};
			numericupdown_DSPMedianKernel_Signals_.Click += new EventHandler(DSPImageChanged);
			groupbox_DSPImageMedian_.Controls.Add(numericupdown_DSPMedianKernel_Signals_);

			return ResizePanel_1_4();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_1_4()
		{
			numericupdown_DSPMeanKernel_Samples_.Left = label_DSPMeanKernel_Samples_.Right > label_DSPMeanKernel_Signals_.Right ? label_DSPMeanKernel_Samples_.Right : label_DSPMeanKernel_Signals_.Right;
			numericupdown_DSPMeanKernel_Signals_.Left = numericupdown_DSPMeanKernel_Samples_.Left;

			groupbox_DSPImageMean_.Width = numericupdown_DSPMeanKernel_Signals_.Right > numericupdown_DSPMeanKernel_Samples_.Right ? numericupdown_DSPMeanKernel_Signals_.Right : numericupdown_DSPMeanKernel_Samples_.Right;
			groupbox_DSPImageMean_.Width += 5;
			groupbox_DSPImageMean_.Height = numericupdown_DSPMeanKernel_Signals_.Bottom;
			groupbox_DSPImageMean_.Height += 5;

			numericupdown_DSPMedianKernel_Samples_.Left = label_DSPMedianKernel_Samples_.Right > label_DSPMedianKernel_Signals_.Right ? label_DSPMedianKernel_Samples_.Right : label_DSPMedianKernel_Signals_.Right;
			numericupdown_DSPMedianKernel_Signals_.Left = numericupdown_DSPMedianKernel_Samples_.Left;

			groupbox_DSPImageMedian_.Width = numericupdown_DSPMedianKernel_Signals_.Right > numericupdown_DSPMedianKernel_Samples_.Right ? numericupdown_DSPMedianKernel_Signals_.Right : numericupdown_DSPMedianKernel_Samples_.Right;
			groupbox_DSPImageMedian_.Width += 5;
			groupbox_DSPImageMedian_.Height = numericupdown_DSPMedianKernel_Signals_.Bottom;
			groupbox_DSPImageMedian_.Height += 5;

			groupbox_DSPImage_.Height = groupbox_DSPImageMedian_.Bottom > groupbox_DSPImageMean_.Bottom ? groupbox_DSPImageMedian_.Bottom : groupbox_DSPImageMean_.Bottom;
			groupbox_DSPImage_.Height += 5;

			groupbox_DSPImage_.Width = groupbox_DSPImageMedian_.Right + 5;

			panel_1_4_.Width = groupbox_DSPImage_.Right;
			panel_1_4_.Height = groupbox_DSPImage_.Bottom;
			return new Rectangle(panel_1_4_.Location, panel_1_4_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_1_4(Int32 panel_width)
		{
			if (panel_1_4_ != null) panel_1_4_.Width = panel_width;
			if (panel_1_4_ != null) utils_.AlignHorizontalCenterControls(panel_1_4_);
			utils_.AlignHorizontalCenterControls(groupbox_DSPImage_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private decimal View_SamplingFrequency()
		{
			float value;

			value = UTSCOPE.GetSamplingFrequency();
			return Convert.ToDecimal(value);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private decimal View_EMI()
		{
			Int32 value;

			value = UTSCOPE.GetProcessingNSignals(2);
			return Convert.ToDecimal(value);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private decimal View_Average()//decimal data)
		{
			Int32 value;

			value = UTSCOPE.GetProcessingNSignals(1);
			return Convert.ToDecimal(value);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResizeControls()
		{
			Int32 control_max_width = 0, control_1_right = 0;

			ResizePanel_1_1();
			ResizePanel_AScanAlignment();
            ResizePanel_1_2();
			ResizePanel_1_3();
			ResizePanel_1_4();

            if (panel_AScanAlignment_ != null && panel_1_1_ != null) panel_AScanAlignment_.Top = panel_1_1_.Bottom + 5;
            if (panel_1_2_ != null && panel_AScanAlignment_ != null) panel_1_2_.Top = panel_AScanAlignment_.Bottom + 5;
			if (panel_1_3_ != null && panel_1_2_ != null) panel_1_3_.Top = panel_1_2_.Bottom + 5;
			if (panel_1_4_ != null && panel_1_3_ != null) panel_1_4_.Top = panel_1_3_.Bottom + 5;

			if (panel_1_1_ != null)
			{
				control_max_width = panel_1_1_.Width;
				control_1_right = panel_1_1_.Right;
			}
			if (panel_1_2_ != null)
			{
				control_max_width = control_max_width > panel_1_2_.Width ? control_max_width : panel_1_2_.Width;
				control_1_right = control_1_right > panel_1_2_.Right ? control_1_right : panel_1_2_.Right;
			}
			if (panel_1_3_ != null)
			{
				control_max_width = control_max_width > panel_1_3_.Width ? control_max_width : panel_1_3_.Width;
				control_1_right = control_1_right > panel_1_3_.Right ? control_1_right : panel_1_3_.Right;
			}
			if (panel_1_4_ != null)
			{
				control_max_width = control_max_width > panel_1_4_.Width ? control_max_width : panel_1_4_.Width;
				control_1_right = control_1_right > panel_1_4_.Right ? control_1_right : panel_1_4_.Right;
			}

			AlignPanel_1_1(control_max_width);
			AlignPanel_AScanAlignment(control_max_width);
			AlignPanel_1_2(control_max_width);
			AlignPanel_1_3(control_max_width);
			AlignPanel_1_4(control_max_width);

			PanelMain.Width = control_max_width + 5;
			PanelMain.Height = panel_1_4_.Bottom;		
		}

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FIRChanged(object sender, EventArgs e)
		{
			decimal low = fir_low_frequency_.Value, high = fir_high_frequency_.Value;

			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				if (fir_low_frequency_.Unit == "KHz") low = fir_low_frequency_.Value / 1000;
				if (fir_high_frequency_.Unit == "KHz") high = fir_high_frequency_.Value / 1000;
				UTSCOPE.SetHWRFFilterEnable(checkbox_FIREnabled_.Checked);
				if (checkbox_FIREnabled_.Checked) UTSCOPE.SetHWRFFilter(Convert.ToSingle(low), Convert.ToSingle(high));
				UpdateValue();
				GUIControlEnabled = true;
			}
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void AScanAlignmentChanged(object sender, EventArgs e)
        {
            decimal low = fir_low_frequency_.Value, high = fir_high_frequency_.Value;

            if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
                UTSCOPE.SetAScanAlignmentEnabled(checkbox_AScanAlignmentEnabled_.Checked);
                UTSCOPE.SetAScanAlignmentThreshold(Convert.ToSingle(ascan_alignment_threshold_.Value));
                UTSCOPE.SetAScanAlignmentStartDistance(Convert.ToSingle(ascan_alignment_start_.Value));
                UTSCOPE.SetAScanAlignmentEndDistance(Convert.ToSingle(ascan_alignment_end_.Value));
                UpdateValue();
                if (!UTSCOPE.Acquiring() && FormMain != null) UTSCOPE.UpdateScanData(FormMain.UpdateDataPaint);
                GUIControlEnabled = true;
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void PCIChanged(object sender, EventArgs e)
        {
            if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
				UpdateValue();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void DSPImageChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				//UTSCOPE.SetDSPImageMean(checkbox_DSPImageMean_.Checked, Convert.ToInt32(numericupdown_DSPMeanKernel_Samples_.Value), Convert.ToInt32(numericupdown_DSPMeanKernel_Signals_.Value));
				//UTSCOPE.SetDSPImageMedian(checkbox_DSPImageMedian_.Checked, Convert.ToInt32(numericupdown_DSPMedianKernel_Samples_.Value), Convert.ToInt32(numericupdown_DSPMedianKernel_Signals_.Value));
				UpdateValue();
				GUIControlEnabled = true;
			}
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void WAVELETReload(object sender, EventArgs e)
        {
            UTSCOPE.SetWaveletEnable(true);
            UpdateValue();
            if (!UTSCOPE.Acquiring() && FormMain != null) UTSCOPE.UpdateScanData(FormMain.UpdateDataPaint);
            if (FormMain != null) FormMain.UpdatePaint();
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void WAVELETChanged(object sender, EventArgs e)
		{
			UTSCOPE.SetWaveletEnable(checkbox_WAVELET_.Checked);
            UpdateValue();
            if (!UTSCOPE.Acquiring() && FormMain != null) UTSCOPE.UpdateScanData(FormMain.UpdateDataPaint);
            if (FormMain != null) FormMain.UpdatePaint();
        }
        // -----------------------------------------------------------------------------
        /**
             
        */
        // -----------------------------------------------------------------------------
        private void DSPChanged(object sender, EventArgs e)
        {
			float range_max = 0;
			Int32 code = 0;
			bool stoped = false;

			if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
				if (radiobutton_DSPAverage_.Checked)
				{ 
					if (unit_ == "mm")
					{
						if (!UTSCOPE.CheckAcqDistance_Video(out code, out range_max))
						{
							if (MessageBox.Show(String.Format("Maximum Acquisition Distance is {0:0.0} mm\r\n", range_max) +
								"Do you want to change the Acquisition Distance?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
							{
								if (FormMain != null)
								{
									stoped = FormMain.Stoped;
									FormMain.StopPaint();
								}
								UTSCOPE.SetAcqDistance(range_max);
								UTSCOPE.SetProcessingType(1, Convert.ToInt32(dsp_avr_signals_.Value));
								if (FormMain != null)
								{
									//FormMain.UpdatePaint();
									FormMain.StartPaint(stoped, !stoped);
								}
							}
						}
						else UTSCOPE.SetProcessingType(1, Convert.ToInt32(dsp_avr_signals_.Value));
					}
					else
					{
						if (!UTSCOPE.CheckAcqTime_Video(out code, out range_max))
						{
							if (MessageBox.Show(String.Format("Maximum Acquisition Time is {0:0.0} us\r\n", range_max) +
								"Do you want to change the Acquisition Time?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
							{
								if (FormMain != null)
								{
									stoped = FormMain.Stoped;
									FormMain.StopPaint();
								}
								UTSCOPE.SetAcqTime(range_max);
								UTSCOPE.SetProcessingType(1, Convert.ToInt32(dsp_avr_signals_.Value));
								if (FormMain != null)
								{
									//FormMain.UpdatePaint();
									FormMain.StartPaint(stoped, !stoped);
								}
							}
						}
						else UTSCOPE.SetProcessingType(1, Convert.ToInt32(dsp_avr_signals_.Value));

					}
				}
				else if (radiobutton_DSPEMI_.Checked)
				{
					if (unit_ == "mm")
					{
						if (!UTSCOPE.CheckAcqDistance_Video(out code, out range_max))
						{
							if (MessageBox.Show(String.Format("Maximum Acquisition Distance is {0:0.0} mm\r\n", range_max) +
								"Do you want to change the Acquisition Distance?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
							{
								if (FormMain != null)
								{
									stoped = FormMain.Stoped;
									FormMain.StopPaint();
								}
								UTSCOPE.SetAcqDistance(range_max);
								UTSCOPE.SetProcessingType(2, Convert.ToInt32(dsp_emi_signals_.Value));
								if (FormMain != null)
								{
									//FormMain.UpdatePaint();
									FormMain.StartPaint(stoped, !stoped);
								}
							}
						}
						else UTSCOPE.SetProcessingType(2, Convert.ToInt32(dsp_emi_signals_.Value));
					}
					else
					{
						if (!UTSCOPE.CheckAcqTime_Video(out code, out range_max))
						{
							if (MessageBox.Show(String.Format("Maximum Acquisition Time is {0:0.0} us\r\n", range_max) +
								"Do you want to change the Acquisition Time?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
							{
								if (FormMain != null)
								{
									stoped = FormMain.Stoped;
									FormMain.StopPaint();
								}
								UTSCOPE.SetAcqTime(range_max);
								UTSCOPE.SetProcessingType(2, Convert.ToInt32(dsp_emi_signals_.Value));
								if (FormMain != null)
								{
									//FormMain.UpdatePaint();
									FormMain.StartPaint(stoped, !stoped);
								}
							}
						}
						else UTSCOPE.SetProcessingType(2, Convert.ToInt32(dsp_emi_signals_.Value));
					}
				}
				else UTSCOPE.SetProcessingType(0, 0);
				UpdateValue();
				if (form_config_ != null) form_config_.UpdateRange();
				GUIControlEnabled = true;
            }
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void EMAChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.SetEMAFilter(checkbox_EMA_.Checked, Convert.ToSingle(ema_factor_.Value));
				UpdateValue();
				if (!UTSCOPE.Acquiring() && FormMain != null) UTSCOPE.UpdateScanData(FormMain.UpdateDataPaint);
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void SMAChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.SetSMAFilter(checkbox_SMA_.Checked, Convert.ToInt32(sma_kernel_.Value));
				UpdateValue();
				if (!UTSCOPE.Acquiring() && FormMain != null) UTSCOPE.UpdateScanData(FormMain.UpdateDataPaint);
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void SamplingFrequencyChanged(object sender, EventArgs e)
		{
			bool stoped = false;
			float max_acq_time, max_acq_distance;

			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				if (!UTSCOPE.CheckDownSamplingFactor(Convert.ToInt32(sampling_frequency_.Value), out max_acq_time, out max_acq_distance))
				{
					MessageBox.Show(String.Format("The acquisition range is too long.\rMaximum acquisition range is {0} mm ({1} us)", max_acq_distance, max_acq_time), "Confirm", MessageBoxButtons.OK);
					sampling_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetDownSamplingFactor()));
					GUIControlEnabled = true;
					return;
				}
				using (var back_ground_worker = UTSCOPE.Acquiring() ? new CBackgroundWorker("Updating Scan Memory...") : null)
				{
					if (FormMain != null)
					{
						stoped = FormMain.Stoped;
						FormMain.StopPaint();
					}

					//if (sampling_frequency_.Value >= 25)
					//{
					//	if (unit_ == "mm")
					//	{
					//		if (!UTSCOPE.CheckAcqDistance_Video(out code, out range_max))
					//		{
					//			if (MessageBox.Show(String.Format("Maximum Acquisition Distance is {0:0.0} mm\r\n", range_max) +
					//				"Do you want to change the Acquisition Distance?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
					//			{
					//				UTSCOPE.SetAcqDistance(range_max);
					//				UTSCOPE.SetSamplingFrequency(Convert.ToInt32(sampling_frequency_.Value));
					//			}
					//		}
					//		else UTSCOPE.SetSamplingFrequency(Convert.ToInt32(sampling_frequency_.Value));
					//	}
					//	else
					//	{
					//		if (!UTSCOPE.CheckAcqTime_Video(out code, out range_max))
					//		{
					//			if (MessageBox.Show(String.Format("Maximum Acquisition Time is {0:0.0} us\r\n", range_max) +
					//				"Do you want to change the Acquisition Time?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
					//			{
					//				UTSCOPE.SetAcqTime(range_max);
					//				UTSCOPE.SetSamplingFrequency(Convert.ToInt32(sampling_frequency_.Value));
					//			}
					//		}
					//		else UTSCOPE.SetSamplingFrequency(Convert.ToInt32(sampling_frequency_.Value));

					//	}
					//}
					//else 
					UTSCOPE.SetSamplingFrequency(Convert.ToInt32(sampling_frequency_.Value));

					UpdateValue();
					//sampling_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetDownSamplingFactor()));
					if (form_config_ != null) form_config_.UpdateRange();
					if (FormMain != null)
					{
						//FormMain.UpdatePaintSignal();
						FormMain.StartPaint(stoped, !stoped);
					}
					if (back_ground_worker != null) back_ground_worker.Close();
				}
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ReductionFactorChanged(object sender, EventArgs e)
		{
			bool stoped = false;
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				using (var back_ground_worker = UTSCOPE.Acquiring() ? new CBackgroundWorker("Updating Scan Memory...") : null)
				{
					if (FormMain != null)
					{
						stoped = FormMain.Stoped;
						FormMain.StopPaint();
					}
					UTSCOPE.SetReductionFactor(Convert.ToInt32(reduction_factor_.Value));
					UpdateValue();
					if (form_config_ != null) form_config_.UpdateRange();
					if (FormMain != null)
					{
						//FormMain.UpdatePaintSignal();
						FormMain.StartPaint(stoped, !stoped);
					}
					if (back_ground_worker != null) back_ground_worker.Close();
				}
				GUIControlEnabled = true;
			}
		}

		#endregion Event Handlers
	}
}
