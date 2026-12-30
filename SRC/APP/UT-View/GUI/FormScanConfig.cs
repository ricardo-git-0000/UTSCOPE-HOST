using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using UTSCOPE_Wrapper;
using UTView.TOOLS;
using WinControl;

namespace UTView.GUI
{
	public partial class FormScanConfig : Form
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		private FormMain form_main_ = null;
		private FormScanPlanningConfig form_scan_planning_config_ = null;
		private FormEncoderCalibration form_encoder_calibration_ = null;
		private bool gui_control_enabled_ = true;

		private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
		private Font font_radiobutton_ = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);//, GraphicsUnit.Pixel);
		private Font font_combobox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);//, GraphicsUnit.Pixel);
		private Color color_checkbox_ = Color.Brown;

		private GUIControl sw_prf_ = null;

		private GroupBox groupbox_bscan_ = null;
		private GUIControl length_trigger_ = null;
		private GUIControl resolution_trigger_ = null;

		private GroupBox groupbox_cscan_ = null;
		private CheckBox checkbox_cscan_enabled_ = null;
		private GUIControl length_auxiliar_ = null;
		private GUIControl resolution_auxiliar_ = null;

		private GroupBox groupbox_trigger_source_ = null;
		private CheckBox checkbox_ext_trg_mask_ = null;
		private RadioButton radiobutton_trg_free_ = null;
		private RadioButton radiobutton_trg_prf_ = null;
		private RadioButton radiobutton_trg_enc_ = null;
		private RadioButton radiobutton_trg_ext_ = null;

		private GroupBox groupbox_enc_trigger_ = null;
        private Panel panel_enc_trg_ = null;
        private RadioButton radiobutton_enc_trg_x_ = null;
		private RadioButton radiobutton_enc_trg_y_ = null;

		private GroupBox groupbox_enc_auxiliar_ = null;
		private CheckBox checkbox_enc_aux_enabled_ = null;
		private Panel panel_enc_aux_ = null;
		private RadioButton radiobutton_enc_aux_x_ = null;
		private RadioButton radiobutton_enc_aux_y_ = null;
        private Panel panel_enc_aux_index_ = null; 
		private RadioButton radiobutton_enc_aux_index_x_ = null;
		private RadioButton radiobutton_enc_aux_index_y_ = null;

		private Button button_encoder_calibration_ = null;
		private Button button_ok_ = null;

		private FormUTConfig form_config_ = null;

		private Int32 offset_header_form_ = 20;
		private Int32 offset_footer_form_ = 25;
		private Int32 offset_width_ = 21;

		#endregion Fields

		#region Properties

		public FormMain Form_Main { get => form_main_; }
		public FormScanPlanningConfig FormScanPlanningConfig { get => form_scan_planning_config_; }
		public FormEncoderCalibration FormEncoderCalibration { get => form_encoder_calibration_; }
		public bool GUIControlEnabled { get => gui_control_enabled_; set => gui_control_enabled_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormScanConfig(FormMain form_main, FormScanPlanningConfig form_scan_planning_config, FormEncoderCalibration form_encoder_calibration)
		{
			Int32 data_int, left, bottom, width = 0;
			List<float> array_float = new List<float>();
			XMLAPPConfig xml = null;

			form_scan_planning_config_ = form_scan_planning_config;
			form_encoder_calibration_ = form_encoder_calibration;
			form_main_ = form_main;
			GUIControlEnabled = false;
			InitializeComponent();
			if (Form_Main != null) xml = new XMLAPPConfig(Form_Main.XMLFile_APP);

			// SW PRF

			sw_prf_ = new GUIControl(this.Controls, "SW PRF", "Hz", 7, 5, 1, 50000, 0);

			if (xml != null && xml.Get_ControlPrecision(Constants.gui_SCAN_SW_PRF, out data_int))
				sw_prf_.SetPrecision(data_int);
			array_float.Clear();
			if (xml != null) xml.Get_ControlSteps(Constants.gui_SCAN_SW_PRF, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			sw_prf_.Steps(array_float);
			if (xml != null && xml.Get_ControlIndex(Constants.gui_SCAN_SW_PRF, out data_int)) sw_prf_.SetStepIndex(data_int);

			bottom = sw_prf_.Bottom;
			left = sw_prf_.Left();

#if (_BScan || _CScan)
			// B-Scan

			// Image Scan planning

			panel_ImagePlan.Top = 0;
			//panel_ImagePlan.Height = sw_prf_.Top() * 2 + sw_prf_.Height - panel_ImagePlan.Top;
			panel_ImagePlan.Width = Screen.PrimaryScreen.Bounds.Width / Screen.PrimaryScreen.Bounds.Height * panel_ImagePlan.Height;
			panel_ImagePlan.Left = sw_prf_.Right + 30;
			bottom = panel_ImagePlan.Bottom;

			groupbox_bscan_ = new GroupBox
			{
				Name = "groupbox_bscan_",
				Location = new Point(5, panel_ImagePlan.Bottom + 5),
				Text = "B-Scan",
				AutoSize = false,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				ForeColor = Color.Brown,
			};
			this.Controls.Add(groupbox_bscan_);
			panel_ImagePlan.Height = groupbox_bscan_.Top - panel_ImagePlan.Top;

			// Scan Trigger Length 
			length_trigger_ = new GUIControl(groupbox_bscan_.Controls, "Length Trg", "mm", 5, 20, 1, 50000, 0);
			//length_trigger_.OnChangeEvent(Set_PRF);

			if (xml != null && xml.Get_ControlPrecision(Constants.gui_SCAN_TRIGGER_LENGTH, out data_int))
				length_trigger_.SetPrecision(data_int);
			array_float.Clear();
			if (xml != null) xml.Get_ControlSteps(Constants.gui_SCAN_TRIGGER_LENGTH, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			length_trigger_.Steps(array_float);
			if (xml != null && xml.Get_ControlIndex(Constants.gui_SCAN_TRIGGER_LENGTH, out data_int)) length_trigger_.SetStepIndex(data_int);

			// Scan Trigger Resolution 
			resolution_trigger_ = new GUIControl(groupbox_bscan_.Controls, "Resolution Trg", "mm", length_trigger_.Right + 3, length_trigger_.Top(), (float)0.1, 5000, 1);
			//resolution_trigger_.OnChangeEvent(Set_PRF);

			if (xml != null && xml.Get_ControlPrecision(Constants.gui_SCAN_TRIGGER_RESOLUTION, out data_int))
				resolution_trigger_.SetPrecision(data_int);
			array_float.Clear();
			if (xml != null) xml.Get_ControlSteps(Constants.gui_SCAN_TRIGGER_RESOLUTION, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			resolution_trigger_.Steps(array_float);
			if (xml != null && xml.Get_ControlIndex(Constants.gui_SCAN_TRIGGER_RESOLUTION, out data_int)) resolution_trigger_.SetStepIndex(data_int);

			groupbox_bscan_.Width = resolution_trigger_.Right + 5;
			groupbox_bscan_.Height = resolution_trigger_.Bottom + 5;

			left = groupbox_bscan_.Left;
			bottom = groupbox_bscan_.Bottom;
			width = groupbox_bscan_.Width;
#else
			panel_ImagePlan.Visible = false;
#endif

#if (_CScan)
			// C-Scan

			groupbox_cscan_ = new GroupBox
			{
				Name = "groupbox_cscan_",
				Location = new Point(left, bottom + 5),
				Text = "C-Scan",
				AutoSize = false,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				ForeColor = Color.Brown
			};
			this.Controls.Add(groupbox_cscan_);

			// C-Scan Enabled
			checkbox_cscan_enabled_ = new CheckBox
			{
				Name = "checkbox_cscan_enabled_",
				Text = "Enabled",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(5, 20)
			};
			groupbox_cscan_.Controls.Add(checkbox_cscan_enabled_);
			checkbox_cscan_enabled_.CheckedChanged += new EventHandler(OnChange);

			// Scan Auxiliar Length 
			length_auxiliar_ = new GUIControl(groupbox_cscan_.Controls, "Length Aux", "mm", checkbox_cscan_enabled_.Left, checkbox_cscan_enabled_.Bottom + 5, 1, 50000, 0);
			//length_auxiliar_.OnChangeEvent(Set_PRF);

			if (xml != null && xml.Get_ControlPrecision(Constants.gui_SCAN_AUXILIAR_LENGTH, out data_int))
				length_auxiliar_.SetPrecision(data_int);
			array_float.Clear();
			if (xml != null) xml.Get_ControlSteps(Constants.gui_SCAN_AUXILIAR_LENGTH, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			length_auxiliar_.Steps(array_float);
			if (xml != null && xml.Get_ControlIndex(Constants.gui_SCAN_AUXILIAR_LENGTH, out data_int)) length_auxiliar_.SetStepIndex(data_int);

			// Scan Auxiliar Resolution 
			resolution_auxiliar_ = new GUIControl(groupbox_cscan_.Controls, "Resolution Aux", "mm", length_auxiliar_.Right + 3, length_auxiliar_.Top(), (float)0.1, 50000, 1);
			//resolution_auxiliar_.OnChangeEvent(Set_PRF);

			if (xml != null && xml.Get_ControlPrecision(Constants.gui_SCAN_AUXILIAR_RESOLUTION, out data_int))
				resolution_auxiliar_.SetPrecision(data_int);
			array_float.Clear();
			if (xml != null) xml.Get_ControlSteps(Constants.gui_SCAN_AUXILIAR_RESOLUTION, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			resolution_auxiliar_.Steps(array_float);
			if (xml != null && xml.Get_ControlIndex(Constants.gui_SCAN_AUXILIAR_RESOLUTION, out data_int)) resolution_auxiliar_.SetStepIndex(data_int);

			if (groupbox_bscan_ != null) groupbox_cscan_.Width = groupbox_bscan_.Width;
			else groupbox_cscan_.Width = resolution_auxiliar_.Right + 5;
			groupbox_cscan_.Height = resolution_auxiliar_.Bottom + 5;

			left = groupbox_cscan_.Left;
			bottom = groupbox_cscan_.Bottom;
			width = groupbox_cscan_.Width;
#endif

			// Trigger Source
			groupbox_trigger_source_ = new GroupBox
			{
				Name = "groupbox_trigger_source_",
				Location = new Point(left, bottom + 5),
				Text = "Trigger Source",
				AutoSize = false,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				ForeColor = Color.Brown,
			};
			this.Controls.Add(groupbox_trigger_source_);

			checkbox_ext_trg_mask_ = new CheckBox
			{
				Name = "checkbox_ext_trg_mask_",
				Text = "External Trigger Mask",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(5, 20)
			};
			checkbox_ext_trg_mask_.CheckedChanged += new EventHandler(OnChange);
			groupbox_trigger_source_.Controls.Add(checkbox_ext_trg_mask_);

			radiobutton_trg_free_ = new RadioButton
			{
				Name = "radiobutton_trg_free_",
				Text = "Free (SW Trigger)",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(checkbox_ext_trg_mask_.Left, checkbox_ext_trg_mask_.Bottom + 3)
			};
			radiobutton_trg_free_.CheckedChanged += new EventHandler(OnChange);
			groupbox_trigger_source_.Controls.Add(radiobutton_trg_free_);

			radiobutton_trg_enc_ = new RadioButton
			{
				Name = "radiobutton_trg_enc_",
				Text = "Encoder Trigger",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(radiobutton_trg_free_.Left, radiobutton_trg_free_.Bottom + 3)
			};
			radiobutton_trg_enc_.CheckedChanged += new EventHandler(OnChange);
			groupbox_trigger_source_.Controls.Add(radiobutton_trg_enc_);

			radiobutton_trg_prf_ = new RadioButton
			{
				Name = "radiobutton_trg_prf_",
				Text = "Int. Trigger (PRF)",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(radiobutton_trg_free_.Right + 5, radiobutton_trg_free_.Top)
			};
			radiobutton_trg_prf_.CheckedChanged += new EventHandler(OnChange);
			groupbox_trigger_source_.Controls.Add(radiobutton_trg_prf_);

			radiobutton_trg_ext_ = new RadioButton
			{
				Name = "radiobutton_trg_ext_",
				Text = "External Trigger",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(radiobutton_trg_prf_.Left, radiobutton_trg_prf_.Bottom + 3)
			};
			radiobutton_trg_ext_.CheckedChanged += new EventHandler(OnChange);
			groupbox_trigger_source_.Controls.Add(radiobutton_trg_ext_);

			if (width == 0)
			{
				groupbox_trigger_source_.Width = radiobutton_trg_ext_.Width > radiobutton_trg_prf_.Width ? radiobutton_trg_ext_.Right : radiobutton_trg_prf_.Right;
				groupbox_trigger_source_.Width += 5;
			}
			else groupbox_trigger_source_.Width = width;
			groupbox_trigger_source_.Height = radiobutton_trg_ext_.Bottom + 5;

#if (_CScan)
			// Encoder Auxiliar
			groupbox_enc_auxiliar_ = new GroupBox
			{
				Name = "groupbox_enc_auxiliar_",
				//Location = new Point(groupbox_enc_trigger_.Right + 5, groupbox_enc_trigger_.Top),
				Text = "Enc. Auxiliary",
				AutoSize = false,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				ForeColor = Color.Brown,
			};
			this.Controls.Add(groupbox_enc_auxiliar_);

			checkbox_enc_aux_enabled_ = new CheckBox
			{
				Name = "checkbox_enc_aux_enabled_",
				Text = "Enabled",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(5, 20)
			};
			checkbox_enc_aux_enabled_.CheckedChanged += new EventHandler(OnChange);
			groupbox_enc_auxiliar_.Controls.Add(checkbox_enc_aux_enabled_);


			//panel_enc_aux_ = new Panel
			//{
   //             Location = new Point(checkbox_enc_aux_enabled_.Left, checkbox_enc_aux_enabled_.Bottom + 5)
   //         };
   //         groupbox_enc_auxiliar_.Controls.Add(panel_enc_aux_);

            radiobutton_enc_aux_x_ = new RadioButton
			{
				Name = "radiobutton_enc_aux_x_",
				Text = "X",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(checkbox_enc_aux_enabled_.Left, checkbox_enc_aux_enabled_.Bottom + 5)
			};
			radiobutton_enc_aux_x_.CheckedChanged += new EventHandler(OnChange_EncoderAuxiliary);
			groupbox_enc_auxiliar_.Controls.Add(radiobutton_enc_aux_x_);

			radiobutton_enc_aux_y_ = new RadioButton
			{
				Name = "radiobutton_enc_aux_y_",
				Text = "Y",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(radiobutton_enc_aux_x_.Left, radiobutton_enc_aux_x_.Bottom + 3)
			};
			radiobutton_enc_aux_y_.CheckedChanged += new EventHandler(OnChange_EncoderAuxiliary);
			groupbox_enc_auxiliar_.Controls.Add(radiobutton_enc_aux_y_);

			radiobutton_enc_aux_index_x_ = new RadioButton
			{
				Name = "radiobutton_enc_aux_index_x_",
				Text = "Index X",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(radiobutton_enc_aux_x_.Right + 3, radiobutton_enc_aux_x_.Top)
			};
			groupbox_enc_auxiliar_.Controls.Add(radiobutton_enc_aux_index_x_);

			radiobutton_enc_aux_index_y_ = new RadioButton
			{
				Name = "radiobutton_enc_aux_index_y_",
				Text = "Index Y",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(radiobutton_enc_aux_index_x_.Left, radiobutton_enc_aux_index_x_.Bottom + 3)
			};
			groupbox_enc_auxiliar_.Controls.Add(radiobutton_enc_aux_index_y_);
			
			groupbox_enc_auxiliar_.Height = radiobutton_enc_aux_index_y_.Bottom + 5;
#endif
			// Encoder Trigger
			groupbox_enc_trigger_ = new GroupBox
			{
				Name = "groupbox_enc_trigger_",
				Location = new Point(groupbox_trigger_source_.Left, groupbox_trigger_source_.Bottom + 3),
				Text = "Enc. Trigger",
				AutoSize = false,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				ForeColor = Color.Brown,
			};
			this.Controls.Add(groupbox_enc_trigger_);

			radiobutton_enc_trg_x_ = new RadioButton
			{
				Name = "radiobutton_enc_trg_x_",
				Text = "X",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
#if (_CScan)
				Location = new Point(15, radiobutton_enc_aux_x_.Top)
#else
				Location = new Point(15, groupbox_enc_trigger_.DisplayRectangle.Top)
#endif
			};
			radiobutton_enc_trg_x_.CheckedChanged += new EventHandler(OnChange_EncoderTrigger);
			groupbox_enc_trigger_.Controls.Add(radiobutton_enc_trg_x_);

			radiobutton_enc_trg_y_ = new RadioButton
			{
				Name = "radiobutton_enc_trg_y_",
				Text = "Y",
				AutoSize = true,
				ForeColor = Color.CadetBlue,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(radiobutton_enc_trg_x_.Left, radiobutton_enc_trg_x_.Bottom + 3)
			};
			radiobutton_enc_trg_x_.CheckedChanged += new EventHandler(OnChange_EncoderTrigger);
			groupbox_enc_trigger_.Controls.Add(radiobutton_enc_trg_y_);

#if (_CScan)
			groupbox_enc_trigger_.Width = groupbox_trigger_source_.Width / 2;
#else
			if (width == 0) groupbox_enc_trigger_.Width = groupbox_trigger_source_.Width;
			else groupbox_enc_trigger_.Width = width;
#endif
			groupbox_enc_trigger_.Height = radiobutton_enc_trg_y_.Bottom + 5;

			if (groupbox_enc_auxiliar_ != null)
			{
				groupbox_enc_auxiliar_.Location = new Point(groupbox_enc_trigger_.Right + 5, groupbox_enc_trigger_.Top);
				groupbox_enc_auxiliar_.Width = groupbox_trigger_source_.Right - groupbox_enc_auxiliar_.Left;
			}
	
			// Encoder Config
			button_encoder_calibration_ = new Button
			{
				Name = "button_enc_config_",
				Text = "Encoder Config",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
#if (_CScan)
				Width = groupbox_enc_auxiliar_.Width,
#else
				Width = width,
#endif
				Location = new Point(groupbox_enc_trigger_.Left, groupbox_enc_trigger_.Bottom + 5),
			};
			button_encoder_calibration_.Click += new EventHandler(button_encoder_calibration_Click);
			this.Controls.Add(button_encoder_calibration_);
			button_encoder_calibration_.Width = groupbox_trigger_source_.Width;

			left = button_encoder_calibration_.Left;
			bottom = button_encoder_calibration_.Bottom;
			width = button_encoder_calibration_.Width;

			// OK
			button_ok_ = new Button
			{
				Name = "button_ok_",
				Text = "OK",
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Width = width,
				Location = new Point(left, bottom+ 5),
			};
			button_ok_.Click += new EventHandler(button_ok_Click);
			this.Controls.Add(button_ok_);

			button_ok_.Width = button_encoder_calibration_.Width;

			// Panel Main Resize
			this.Width = button_ok_.Right + offset_width_;
			this.Height = button_ok_.Bottom + offset_footer_form_ + offset_header_form_;

			UpdateValue();
			GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormScanConfig()
		{
			InitializeComponent();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
		{
			bool gui_control_enabled = GUIControlEnabled;

			Update_ScanPlanning();
				
			GUIControlEnabled = false;

			sw_prf_.SetValue(Convert.ToDecimal(UTSCOPE.GetSwPRF()));

			if (length_trigger_ != null) length_trigger_.SetValue(Convert.ToDecimal(UTSCOPE.GetScanLengthTrigger()));
			if (length_auxiliar_ != null) length_auxiliar_.SetValue(Convert.ToDecimal(UTSCOPE.GetScanLengthAuxiliar()));
			if (resolution_trigger_ != null) resolution_trigger_.SetValue(Convert.ToDecimal(UTSCOPE.GetScanResolutionTrigger()));
			if (resolution_auxiliar_ != null) resolution_auxiliar_.SetValue(Convert.ToDecimal(UTSCOPE.GetScanResolutionAuxiliar()));

			switch (UTSCOPE.GetTriggerSource())
			{
				case 1: radiobutton_trg_ext_.Checked = true; break;
				case 2: radiobutton_trg_prf_.Checked = true; break;
				case 3: radiobutton_trg_enc_.Checked = true; break;
				default: radiobutton_trg_free_.Checked = true; break;
			}

			if (checkbox_cscan_enabled_ != null) checkbox_cscan_enabled_.Checked = UTSCOPE.GetAuxiliarAxisEnabled();// UTSCOPE.GetAuxiliarEncoderEnabled();// == 1 ? true : false;

            radiobutton_enc_trg_x_.Checked = UTSCOPE.GetEncoderTrigger() == 0 ? true : false;
			radiobutton_enc_trg_y_.Checked = !radiobutton_enc_trg_x_.Checked;

			if (UTSCOPE.GetEncoderAuxiliarType() == 1)
			{
				if (radiobutton_enc_aux_index_x_ != null) radiobutton_enc_aux_index_x_.Checked = UTSCOPE.GetEncoderIndexAuxiliar() == 0 ? true : false;
				if (radiobutton_enc_aux_index_y_ != null) radiobutton_enc_aux_index_y_.Checked = !radiobutton_enc_aux_index_x_.Checked;
			}
			else if (radiobutton_enc_aux_x_ != null)
			{
				radiobutton_enc_aux_x_.Checked = UTSCOPE.GetEncoderValueAuxiliar() == 0 ? true : false;
				if (radiobutton_enc_aux_y_ != null) radiobutton_enc_aux_y_.Checked = !radiobutton_enc_aux_x_.Checked;
			}

			if (radiobutton_enc_aux_x_ != null && radiobutton_trg_enc_.Checked) radiobutton_enc_aux_x_.Checked = !radiobutton_enc_trg_x_.Checked;
			radiobutton_enc_trg_y_.Checked = !radiobutton_enc_trg_x_.Checked;

			if (checkbox_enc_aux_enabled_ != null) checkbox_enc_aux_enabled_.Checked = UTSCOPE.GetAuxiliarEncoderEnabled();

			UpdateGUI();

			if (form_config_ != null) form_config_.UpdateStatus();

			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateGUI()
		{
			if (length_auxiliar_ != null && checkbox_cscan_enabled_ != null) length_auxiliar_.Enabled(checkbox_cscan_enabled_.Checked);
			if (resolution_auxiliar_ != null && checkbox_cscan_enabled_ != null) resolution_auxiliar_.Enabled(checkbox_cscan_enabled_.Checked);
			sw_prf_.Enabled(radiobutton_trg_free_.Checked);
			radiobutton_enc_trg_x_.Enabled = radiobutton_trg_enc_.Checked;
			radiobutton_enc_trg_y_.Enabled = radiobutton_trg_enc_.Checked;
			if (checkbox_enc_aux_enabled_ != null)
			{
				if (radiobutton_enc_aux_x_ != null) radiobutton_enc_aux_x_.Enabled = checkbox_enc_aux_enabled_.Checked;
				if (radiobutton_enc_aux_y_ != null) radiobutton_enc_aux_y_.Enabled = checkbox_enc_aux_enabled_.Checked;
				if (radiobutton_enc_aux_index_x_ != null) radiobutton_enc_aux_index_x_.Enabled = checkbox_enc_aux_enabled_.Checked;
				if (radiobutton_enc_aux_index_y_ != null) radiobutton_enc_aux_index_y_.Enabled = checkbox_enc_aux_enabled_.Checked;

				if (radiobutton_trg_enc_.Checked)
				{
					radiobutton_enc_trg_x_.Checked = !radiobutton_enc_aux_x_.Checked;
					radiobutton_enc_trg_y_.Checked = !radiobutton_enc_trg_x_.Checked;
				}
				//checkbox_enc_aux_enabled_.Enabled = radiobutton_trg_enc_.Checked;
				//if (radiobutton_enc_aux_x_ != null) radiobutton_enc_aux_x_.Enabled = radiobutton_trg_enc_.Checked && checkbox_enc_aux_enabled_.Checked;
				//if (radiobutton_enc_aux_y_ != null) radiobutton_enc_aux_y_.Enabled = radiobutton_trg_enc_.Checked && checkbox_enc_aux_enabled_.Checked;
				//if (radiobutton_enc_aux_index_x_ != null) radiobutton_enc_aux_index_x_.Enabled = radiobutton_trg_enc_.Checked && checkbox_enc_aux_enabled_.Checked;
				//if (radiobutton_enc_aux_index_y_ != null) radiobutton_enc_aux_index_y_.Enabled = radiobutton_trg_enc_.Checked && checkbox_enc_aux_enabled_.Checked;
			}
			button_encoder_calibration_.Enabled = radiobutton_trg_enc_.Checked || checkbox_enc_aux_enabled_.Checked;
			if (checkbox_ext_trg_mask_ != null) checkbox_ext_trg_mask_.Enabled = !radiobutton_trg_ext_.Checked;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLAPPConfig xml)
		{
			if (xml != null)
			{
				if (length_trigger_ != null) xml.SetControl_Index(Constants.gui_SCAN_TRIGGER_LENGTH, length_trigger_.StepIndex);
				if (length_auxiliar_ != null) xml.SetControl_Index(Constants.gui_SCAN_AUXILIAR_LENGTH, length_auxiliar_.StepIndex);
				if (resolution_trigger_ != null) xml.SetControl_Index(Constants.gui_SCAN_TRIGGER_RESOLUTION, resolution_trigger_.StepIndex);
				if (resolution_auxiliar_ != null) xml.SetControl_Index(Constants.gui_SCAN_AUXILIAR_RESOLUTION, resolution_auxiliar_.StepIndex);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Setup()
		{			
			using (var back_ground_worker = new CBackgroundWorker("Starting..."))
			{
				if (Form_Main != null) Form_Main.Stop();

				UTSCOPE.SetSwPRF(Convert.ToInt32(sw_prf_.Value));

				if (checkbox_cscan_enabled_ != null)
				{
					UTSCOPE.SetAuxiliarAxisEnabled(checkbox_cscan_enabled_.Checked);
					if (form_main_ != null) form_main_.EnabledCScanView(checkbox_cscan_enabled_.Checked);
				}
                if (checkbox_enc_aux_enabled_ != null) UTSCOPE.SetAuxiliarEncoderEnabled(checkbox_enc_aux_enabled_.Checked);

                // Internal Trigger (PRF)
                if (radiobutton_trg_prf_.Checked) UTSCOPE.SetTriggerSource(2);
				// Encoder Trigger
				else if (radiobutton_trg_enc_.Checked) UTSCOPE.SetTriggerSource(3);
				// External Trigger
				else if (radiobutton_trg_ext_.Checked) UTSCOPE.SetTriggerSource(1);
				// Free (SW Trigger)
				else UTSCOPE.SetTriggerSource(0);

				if (radiobutton_enc_aux_index_x_ != null && radiobutton_enc_aux_index_x_.Checked) UTSCOPE.SetEncoderIndexAuxiliar(0);
				else if (radiobutton_enc_aux_index_y_ != null && radiobutton_enc_aux_index_y_.Checked) UTSCOPE.SetEncoderIndexAuxiliar(1);
				else if (radiobutton_enc_aux_x_ != null) UTSCOPE.SetEncoderValueAuxiliar(radiobutton_enc_aux_x_.Checked ? 0 : 1);

				UTSCOPE.SetEncoderTrigger(radiobutton_enc_trg_x_.Checked ? 0 : 1);

				//if (checkbox_cscan_enabled_ != null && checkbox_enc_aux_enabled_ != null)
				//	UTSCOPE.SetAuxiliarEncoderEnabled(checkbox_enc_aux_enabled_.Checked && checkbox_cscan_enabled_.Checked ? 1 : 0);

				//if (checkbox_enc_aux_enabled_ != null) UTSCOPE.SetAuxiliarEncoderEnabled(checkbox_enc_aux_enabled_.Checked);

                if (length_trigger_ != null) UTSCOPE.SetScanLengthTrigger(Convert.ToSingle(length_trigger_.Value));
				if (resolution_trigger_ != null) UTSCOPE.SetScanResolutionTrigger(Convert.ToSingle(resolution_trigger_.Value));

				if (length_auxiliar_ != null) UTSCOPE.SetScanLengthAuxiliar(Convert.ToSingle(length_auxiliar_.Value));
				if (resolution_auxiliar_ != null) UTSCOPE.SetScanResolutionAuxiliar(Convert.ToSingle(resolution_auxiliar_.Value));

				if (checkbox_ext_trg_mask_ != null) UTSCOPE.SetExternalTriggerMask(checkbox_ext_trg_mask_.Checked);

				if (Form_Main != null)
				{
                    Form_Main.Start(false);
                    //FormMain.UpdatePaint();
                }
                back_ground_worker.Close();
			}
		}

#endregion Public Methods

#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Update_ScanPlanning()
		{
		bool scan_carriage_return, scan_start_left, scan_start_up;

			scan_carriage_return = UTSCOPE.GetScanCarriageReturn() == 1;
			scan_start_left = UTSCOPE.GetScanStartLeft() == 1;
			scan_start_up = UTSCOPE.GetScanStartUp() == 1;

			pictureBox_O_DU_LR.Visible = false;
			pictureBox_B_DU_LR.Visible = false;
			pictureBox_O_DU_RL.Visible = false;
			pictureBox_B_DU_RL.Visible = false;
			pictureBox_O_UD_LR.Visible = false;
			pictureBox_B_UD_LR.Visible = false;
			pictureBox_O_UD_RL.Visible = false;
			pictureBox_B_UD_RL.Visible = false;

			if (scan_start_left)
			{
				if (scan_start_up)
				{
					if (scan_carriage_return) pictureBox_B_UD_LR.Visible = true;
					else pictureBox_O_UD_LR.Visible = true;
				}
				else
				{
					if (scan_carriage_return) pictureBox_B_DU_LR.Visible = true;
					else pictureBox_O_DU_LR.Visible = true;
				}
			}
			else
			{
				if (scan_start_up)
				{
					if (scan_carriage_return) pictureBox_B_UD_RL.Visible = true;
					else pictureBox_O_UD_RL.Visible = true;
				}
				else
				{
					if (scan_carriage_return) pictureBox_B_DU_RL.Visible = true;
					else pictureBox_O_DU_RL.Visible = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormScanConfig_Shown(object sender, EventArgs e)
		{
			UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormScanConfig_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormScanConfig_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

#endregion Private Methods

#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void button_ok_Click(object sender, EventArgs e)
		{
			Visible = false;
			Setup();
			Close();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void button_encoder_calibration_Click(object sender, EventArgs e)
		{
			FormEncoderCalibration.Show();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ScanPlanning(object sender, EventArgs e)
		{
			FormScanPlanningConfig.ShowDialog();
			Update_ScanPlanning();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void OnChange(object sender, EventArgs e)
		{
			UpdateGUI();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void OnChange_EncoderAuxiliary(object sender, EventArgs e)
		{
			if (radiobutton_trg_enc_.Checked)
            {
				if (radiobutton_enc_aux_x_.Checked && radiobutton_enc_trg_x_.Checked)
				{
					radiobutton_enc_trg_x_.Checked = false;
                    radiobutton_enc_trg_y_.Checked = true;
                }
                if (radiobutton_enc_trg_y_.Checked && radiobutton_enc_trg_x_.Checked)
                {
                    radiobutton_enc_trg_x_.Checked = true;
                    radiobutton_enc_trg_y_.Checked = false;
                }
            }
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void OnChange_EncoderTrigger(object sender, EventArgs e)
		{
			if (radiobutton_trg_enc_.Checked)
			{
                if (radiobutton_enc_aux_x_.Checked && radiobutton_enc_trg_x_.Checked)
				{
					radiobutton_enc_aux_x_.Checked = false;
                    radiobutton_enc_aux_y_.Checked = true;
                }
                if (radiobutton_enc_aux_y_.Checked && radiobutton_enc_aux_x_.Checked)
                {
                    radiobutton_enc_aux_x_.Checked = true;
                    radiobutton_enc_aux_y_.Checked = false;
                }
            }
		}


		#endregion Event Handlers

		private void FormScanConfig_VisibleChanged(object sender, EventArgs e)
        {
			if (Visible) UpdateValue();
        }
    }
}
