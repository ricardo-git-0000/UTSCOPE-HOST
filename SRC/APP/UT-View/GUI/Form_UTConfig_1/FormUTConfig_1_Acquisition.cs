using UTView.TOOLS;
using UTSCOPE_Wrapper;
using WinControl;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;
using System.Text;
using System.IO;
using System.Globalization;

namespace UTView.GUI
{
	public class FormUTConfig_1_Acquisition : FormBase
    {
		#region Data Types

		public struct T_MaterialVelocity
		{
			public StringBuilder material;
			public Int32 velocity_lw;
			public Int32 velocity_sw;
		}

		#endregion Data Types

		#region Fields

		private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
        private Font font_radiobutton_ = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);//, GraphicsUnit.Pixel);
        private Font font_combobox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);//, GraphicsUnit.Pixel);
        private Color color_checkbox_ = Color.CadetBlue;

		private GUIControl prf_ = null;
		private GUIControl gui_dynamic_range_ = null;
		private GUIControl sampling_frequency_ = null;
		private GUIControl reduction_factor_ = null;

		private Panel panel_3_ = null;
		private Panel panel_4_ = null;

		private FormUTConfig_1 form_config_  = null;

		private Utils utils_ = new Utils();

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormUTConfig_1_Acquisition(Control.ControlCollection control_main, Rectangle display_rectangle, FormUTConfig_1 form_config, FormMain form_main) : 
			base (control_main, display_rectangle, form_main)
        {
			GUIControlEnabled = false;

			form_config_ = form_config;

			CreatePanel_3();
			CreatePanel_4();
			ResizeControls();

			UpdateValue();
			GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
        {
		bool gui_control_enabled = GUIControlEnabled;
		Int32 i, result;
		String str;

			GUIControlEnabled = false;
            prf_.SetValue(Convert.ToDecimal(UTSCOPE.GetPRF()));
			gui_dynamic_range_.SetValue(Convert.ToDecimal(UTSCOPE.GetLogarithmicDynamicRange()));
			sampling_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetDownSamplingFactor()));
			reduction_factor_.SetValue(Convert.ToDecimal(UTSCOPE.GetReductionFactor()));

			if (form_config_ != null) form_config_.UpdateStatus();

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
				xml.SetControl_Index(Constants.gui_PRF, prf_.StepIndex);
				xml.SetControl_Index(Constants.gui_SAMPLING_FREQUENCY, sampling_frequency_.StepIndex);
				xml.SetControl_Index(Constants.gui_REDUCTION_FACTOR, reduction_factor_.StepIndex);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void GUIControls_Size(Int32 size_value, Int32 size_step, Int32 height_scroll)
		{
			prf_.SetSize(size_value, size_step, height_scroll);
			ResizeControls();
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_3()
		{
			Int32 data_int;
			List<float> array_float = new List<float>();

			panel_3_ = new Panel { Name = "panel_3_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };//BorderStyle = BorderStyle.FixedSingle };
			PanelMain.Controls.Add(panel_3_);

			// PRF
			prf_ = new GUIControl(panel_3_.Controls, "PRF", "Hz", 0, 0, 1, 50000, 1);
			prf_.OnChangeEvent(PRF_ValueChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_PRF, out data_int))
				prf_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_PRF, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			prf_.Steps(array_float);
			prf_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_PRF, out data_int)) prf_.SetStepIndex(data_int);

			// Dynamic Range
			gui_dynamic_range_ = new GUIControl(panel_3_.Controls, "Dynamic Range", "dB", prf_.Right + 3, prf_.Top(), -100, 0);
			gui_dynamic_range_.OnChangeEvent(DynamicRange_ValueChanged);
			gui_dynamic_range_.TitleFont = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);//, GraphicsUnit.Pixel);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_DYNAMIC_RANGE, out data_int))
				gui_dynamic_range_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_DYNAMIC_RANGE, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
				array_float.Add(100);
			}
			gui_dynamic_range_.Steps(array_float);
			gui_dynamic_range_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_DYNAMIC_RANGE, out data_int)) gui_dynamic_range_.SetStepIndex(data_int);

			return ResizePanel_3();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_3()
		{
			utils_.AlignHorizontalCenterControls(panel_3_);

			if (panel_3_ != null)
			{
				panel_3_.Width = gui_dynamic_range_.Right + 3;
				panel_3_.Height = gui_dynamic_range_.Height + 3;
			}
			return new Rectangle(panel_3_.Location, panel_3_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_3(Int32 panel_width)
		{
			if (panel_3_ != null) panel_3_.Width = panel_width;
			if (panel_3_ != null) utils_.AlignHorizontalCenterControls(panel_3_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_4()
		{
			Int32 data_int;
			List<float> array_float = new List<float>();

			panel_4_ = new Panel { Name = "panel_4_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };//BorderStyle = BorderStyle.FixedSingle };
			PanelMain.Controls.Add(panel_4_);

			// Reduction Factor
			reduction_factor_ = new GUIControl(panel_4_.Controls,
													"Reduction Factor",
													"",
													0,
													0,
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

			// Sampling Frequency
			sampling_frequency_ = new GUIControl(panel_4_.Controls,
													"Sampling Frequency",
													"MHz",
													reduction_factor_.Right + 3,
													reduction_factor_.Top(),
													UTSCOPE.RangeMinDecimationFactor(),
													UTSCOPE.RangeMaxDecimationFactor(),
													3,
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

			return ResizePanel_4();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_4()
		{

			if (panel_4_ != null)
			{
				panel_4_.Width = sampling_frequency_.Right;
				panel_4_.Height = sampling_frequency_.Height;
			}

			return new Rectangle(panel_4_.Location, panel_4_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_4(Int32 panel_width)
		{
			if (panel_4_ != null) panel_4_.Width = panel_width;
			if (panel_4_ != null) utils_.AlignHorizontalCenterControls(panel_4_);
		}       // -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResizeControls()
		{
			Int32 control_max_width = 0;

			ResizePanel_3();
			ResizePanel_4();

			if (panel_3_ != null) control_max_width = panel_3_.Width;
			if (panel_4_ != null)
			{
				if (panel_3_ != null) panel_4_.Top = panel_3_.Bottom;
				control_max_width = control_max_width > panel_4_.Width ? control_max_width : panel_4_.Width;
			}

			AlignPanel_3(control_max_width);
			AlignPanel_4(control_max_width);

			// Panel Main Resize
			PanelMain.Width = control_max_width + 5;
			PanelMain.Height = panel_4_.Bottom + 10;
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

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void DynamicRange_ValueChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				UTSCOPE.SetLogarithmicDynamicRange(Convert.ToSingle(gui_dynamic_range_.Value));
				UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PRF_ValueChanged(object sender, EventArgs e)
        {
            if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				UTSCOPE.SetPRF(Convert.ToSingle(prf_.Value));
				if (form_config_ != null) form_config_.UpdateStatus();
				//prf_.SetValue(Convert.ToDecimal(UTSCOPE.GetPRF()));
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

			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				if (FormMain != null)
				{
					stoped = FormMain.Stoped;
					FormMain.StopPaint();
				}
				UTSCOPE.SetSamplingFrequency(Convert.ToInt32(sampling_frequency_.Value));
				UpdateValue();
				if (FormMain != null)
				{
					FormMain.UpdatePaint();
					FormMain.StartPaint(stoped);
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
				if (FormMain != null)
				{
					stoped = FormMain.Stoped;
					FormMain.StopPaint();
				}
				UTSCOPE.SetReductionFactor(Convert.ToInt32(reduction_factor_.Value));
				UpdateValue();
				if (FormMain != null)
				{
					FormMain.UpdatePaint();
					FormMain.StartPaint(stoped);
				}
				GUIControlEnabled = true;
			}
		}

		#endregion Event Handlers
	}
}
