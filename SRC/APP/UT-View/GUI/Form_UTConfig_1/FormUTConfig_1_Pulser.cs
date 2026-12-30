using UTView.TOOLS;
using UTSCOPE_Wrapper;
using WinControl;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace UTView.GUI
{
	public class FormUTConfig_1_Pulser : FormBase
	{
		#region Fields

		private CheckBox checkbox_pulser_enabled_ = null;

        private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);
        private Color color_checkbox_ = Color.CadetBlue;
        private GUIControl pulse_amplitude_= null;
        private GUIControl probe_frequency_ = null;
        private FormUTConfig_1 form_config_ = null;

        private Utils utils_ = new Utils();

        private Panel panel_1_ = null;

        #endregion

        #region Properties

        #endregion

        #region Methods Public

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public FormUTConfig_1_Pulser(Control.ControlCollection control_main, Rectangle display_rectangle, FormUTConfig_1 form_config, FormMain form_main) :
			base (control_main, display_rectangle, form_main)
        {
            form_config_ = form_config;
            CreatePanel_1();

            ResizeControls();
			UpdateValue();
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
        {
		bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;
            pulse_amplitude_.SetValue(Convert.ToDecimal(UTSCOPE.GetPulseAmplitudeCode()));
            probe_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetProbeFrequency()));
            checkbox_pulser_enabled_.Checked = (UTSCOPE.GetPulserEnable() == 1);

            probe_frequency_.Enabled(checkbox_pulser_enabled_.Checked);
            pulse_amplitude_.Enabled(checkbox_pulser_enabled_.Checked);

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
				xml.SetControl_Index(Constants.gui_PROBE_FREQUENCY, probe_frequency_.StepIndex);
				xml.SetControl_Index(Constants.gui_PULSER_AMPLITUDE, pulse_amplitude_.StepIndex);
			}
		}

		#endregion

		#region Methods Private

		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public Rectangle CreatePanel_1()
		{
			List<float> array_float = new List<float>();
			Int32 data_int;

			panel_1_ = new Panel { Name = "panel_1_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };// BorderStyle = BorderStyle.FixedSingle, };
			PanelMain.Controls.Add(panel_1_);

            // Pulser Enabled
            checkbox_pulser_enabled_ = new CheckBox
            {
                Name = "checkbox_pulser_enabled_",
                Text = "Enabled",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = font_checkbox_,
                Location = new Point(0, 0)
            };
            checkbox_pulser_enabled_.CheckedChanged += PulserEnabled_ValueChanged;
            panel_1_.Controls.Add(checkbox_pulser_enabled_);

            // Pulse Amplitude
            if (panel_1_ != null) pulse_amplitude_ = new GUIControl(panel_1_.Controls, "Amplitude", "V", 5, checkbox_pulser_enabled_.Location.Y + checkbox_pulser_enabled_.Height + 3, 0, 9, 0, true, false, false, true);
            else pulse_amplitude_ = new GUIControl(PanelMain.Controls, "Amplitude", "V", 5, checkbox_pulser_enabled_.Location.Y + checkbox_pulser_enabled_.Height + 3, 0, 9, 0, true, false, false, true); 
            pulse_amplitude_.OnChangeEvent(PulseAmplitude_ValueChanged);
            pulse_amplitude_.ValueToView(View_PulseAmplitude);

            if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_PULSER_AMPLITUDE, out data_int))
                pulse_amplitude_.SetPrecision(data_int);
            array_float.Clear();
            if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_PULSER_AMPLITUDE, array_float);
            if (array_float.Count == 0)
            {
                array_float.Clear();
                array_float.Add(10);
                array_float.Add(50);
            }
            pulse_amplitude_.Steps(array_float);
            if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_PULSER_AMPLITUDE, out data_int)) pulse_amplitude_.SetStepIndex(data_int);

            // Pulse Width
            if (panel_1_ != null) probe_frequency_ = new GUIControl(panel_1_.Controls, "Frequency", "MHz", pulse_amplitude_.Right + 3, pulse_amplitude_.Top(), (float)0.5, 10, 1);
            else probe_frequency_ = new GUIControl(PanelMain.Controls, "Frequency", "MHz", pulse_amplitude_.Right + 3, pulse_amplitude_.Top(), (float)0.5, 10, 2);
            probe_frequency_.OnChangeEvent(this.ProbeFrequency_ValueChanged);

            if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_PROBE_FREQUENCY, out data_int))
                probe_frequency_.SetPrecision(data_int);
            array_float.Clear();
            if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_PROBE_FREQUENCY, array_float);
            if (array_float.Count == 0)
            {
                array_float.Clear();
                array_float.Add(5);
                array_float.Add(10);
                array_float.Add(50);
                array_float.Add(100);
            }
            probe_frequency_.Steps(array_float);
            probe_frequency_.AlignHorizontal();
            if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_PROBE_FREQUENCY, out data_int)) probe_frequency_.SetStepIndex(data_int);

            return ResizePanel_1();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_1()
		{
            Int32 data_int = pulse_amplitude_.Bottom;

            data_int = data_int > probe_frequency_.Bottom ? data_int : probe_frequency_.Bottom;

            checkbox_pulser_enabled_.Left = 0;
            checkbox_pulser_enabled_.Top = 0;

            pulse_amplitude_.Top(checkbox_pulser_enabled_.Bottom + 3);
			pulse_amplitude_.Left(0);

            probe_frequency_.Top(pulse_amplitude_.Top());
            probe_frequency_.Left(pulse_amplitude_.Right + 5);
            checkbox_pulser_enabled_.Top = 0;

			if (panel_1_ != null)
			{
				panel_1_.Width = probe_frequency_.Right;
				panel_1_.Height = data_int;
				return new Rectangle(panel_1_.Location, panel_1_.Size);
			}
			else return new Rectangle(pulse_amplitude_.Left(), pulse_amplitude_.Top(), probe_frequency_.Right, data_int);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_1(Int32 panel_width)
		{
			if (panel_1_ != null)
			{
				panel_1_.Width = panel_width;
				utils_.AlignHorizontalCenterControls(panel_1_);
                checkbox_pulser_enabled_.Left = pulse_amplitude_.Left();
            }
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResizeControls()
        {
            ResizePanel_1();

            PanelMain.Height = panel_1_.Bottom + 10;
            PanelMain.Width = panel_1_.Width;
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private decimal View_PulseAmplitude()
        {
            float value;

            value = UTSCOPE.GetPulseAmplitude();
            return Convert.ToDecimal(value);
        }

        #endregion Methods private

        #region Event Handlers

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void PulserEnabled_ValueChanged(object sender, EventArgs e)
        {
            if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
                //if (FormMain != null) FormMain.Stop();
                UTSCOPE.SetPulserEnable(checkbox_pulser_enabled_.Checked ? 1 : 0);
                UpdateValue();
                GUIControlEnabled = true;
            }
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void PulseAmplitude_ValueChanged(object sender, EventArgs e)
        {
            if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
                //if (FormMain != null) FormMain.Stop();
                UTSCOPE.SetPulseAmplitude(Convert.ToInt32(pulse_amplitude_.Value));
                UpdateValue();
                GUIControlEnabled = true;
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void ProbeFrequency_ValueChanged(object sender, EventArgs e)
        {
            if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
                UTSCOPE.SetAutoPulseWidth(1);
                UTSCOPE.SetProbeFrequency(Convert.ToSingle(probe_frequency_.Value));
                UpdateValue();
                GUIControlEnabled = true;
            }
        }

        #endregion Event Handlers

    }
}
