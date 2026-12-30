using UTView.TOOLS;
using UTSCOPE_Wrapper;
//using WinControl;
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Windows.Forms;
using UTView.IMAGE;
using WinControl;

namespace UTView.GUI
{
    public class FormUTConfig_1_Range : FormBase
    {
		#region Fields

		private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
		private Color color_checkbox_ = Color.CadetBlue; 
		private GUIControl acq_delay_ = null;
		private GUIControl acq_range_ = null;
        private GUIControl material_velocity_ = null;
		private Panel panel_1_ = null;
		private FormUTConfig_1 form_config_ = null;
		private Utils utils_ = new Utils();
		private String unit_ = "mm";

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormUTConfig_1_Range(Control.ControlCollection control_main, Rectangle display_rectangle, FormUTConfig_1 form_config, FormMain form_main) :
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
		public void ResizeControlMain(Rectangle rectangle)//Int32 left, Int32 top,  Int32 right, Int32 bottom)
		{
			Int32 data_int, width = rectangle.Right - rectangle.Left, height = rectangle.Bottom - rectangle.Top;

			//if (panel_1_.Width < width)
			//{
			//	PanelMain.Width = width;
			//	PanelMain.Left = rectangle.Left;
			//	data_int = (width - panel_1_.Width) / 2;
			//	panel_1_.Left = rectangle.Left > data_int ? rectangle.Left : data_int;
			//}
			//else PanelMain.Left = panel_1_.Left = 0;
			//if (panel_1_.Height < height)
			//{
			//	PanelMain.Height = height;
			//	PanelMain.Top = rectangle.Top;
			//	data_int = (height - panel_1_.Height) / 2;
			//	panel_1_.Top = rectangle.Top > data_int ? rectangle.Top : data_int;
			//}
			//else PanelMain.Top = panel_1_.Top = 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnitTime()
		{
			bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;
			unit_ = "μs";
			acq_delay_.SetUnit(unit_);
			acq_range_.SetUnit(unit_);
			UpdateValue();
			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnitDistance()
		{
			bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;
			unit_ = "mm";
			acq_delay_.SetUnit(unit_);
			acq_range_.SetUnit(unit_);
			UpdateValue();
			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
        {
		bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;
			if (acq_delay_.Unit == "mm")
			{
				acq_delay_.SetRange(Convert.ToDecimal(UTSCOPE.RangeMinAcqDelayDistance()), Convert.ToDecimal(UTSCOPE.RangeMaxAcqDelayDistance()));
				acq_delay_.SetValue(Convert.ToDecimal(UTSCOPE.GetAcqDelayDistance()));
			}
			else
			{
				acq_delay_.SetRange(Convert.ToDecimal(UTSCOPE.RangeMinAcqDelayTime()), Convert.ToDecimal(UTSCOPE.RangeMaxAcqDelayTime()));
				acq_delay_.SetValue(Convert.ToDecimal(UTSCOPE.GetAcqDelayTime()));
			}

			if (acq_range_.Unit == "mm")
			{
				acq_range_.SetRange(Convert.ToDecimal(UTSCOPE.RangeMinAcqDistance()), Convert.ToDecimal(UTSCOPE.RangeMaxAcqDistance()));
				acq_range_.SetValue(Convert.ToDecimal(UTSCOPE.GetAcqDistance()));
			}
			else
			{
				acq_range_.SetRange(Convert.ToDecimal(UTSCOPE.RangeMinAcqTime()), Convert.ToDecimal(UTSCOPE.RangeMaxAcqTime()));
				acq_range_.SetValue(Convert.ToDecimal(UTSCOPE.GetAcqTime()));
			}

			material_velocity_.SetValue(Convert.ToDecimal(UTSCOPE.GetMaterialVelocity()));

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
				xml.SetControl_Index(Constants.gui_ACQ_DELAY, acq_delay_.StepIndex);
				xml.SetControl_Index(Constants.gui_ACQ_RANGE, acq_range_.StepIndex);
				xml.SetControl_Index(Constants.gui_MATERIAL_VELOCITY, material_velocity_.StepIndex);
			}
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_1()
		{
			Int32 data_int;
			List<float> array_float = new List<float>();

			panel_1_ = new Panel { Name = "panel_1_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, BorderStyle = BorderStyle.None };
			PanelMain.Controls.Add(panel_1_);

			// Delay
			acq_delay_ = new GUIControl(panel_1_.Controls, "Delay", "us", 0, 0, 0, 2000, 1);
			acq_delay_.OnChangeEvent(this.AcqDelay_ValueChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_ACQ_DELAY, out data_int))
				acq_delay_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_ACQ_DELAY, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			acq_delay_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_ACQ_DELAY, out data_int)) acq_delay_.SetStepIndex(data_int);

			// Acq. Range
			acq_range_ = new GUIControl(panel_1_.Controls, "Range", "mm", acq_delay_.Right + 3, acq_delay_.Top(), 0, 2000, 1);
			acq_range_.OnChangeEvent(this.AcqRange_ValueChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_ACQ_RANGE, out data_int))
				acq_range_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_ACQ_RANGE, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			acq_range_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_ACQ_RANGE, out data_int)) acq_range_.SetStepIndex(data_int);

			// Material Velocity
			material_velocity_ = new GUIControl(panel_1_.Controls, "Material Velocity", "m/s", acq_range_.Right + 3, acq_range_.Top(), 0, 7000);
			material_velocity_.OnChangeEvent(MaterialVelocity_ValueChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_MATERIAL_VELOCITY, out data_int))
				material_velocity_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_MATERIAL_VELOCITY, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
				array_float.Add(100);
			}
			material_velocity_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_MATERIAL_VELOCITY, out data_int)) material_velocity_.SetStepIndex(data_int);

			return ResizePanel_1();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_1()
		{
			Int32 data_int;

			panel_1_.Left = 0;
			acq_delay_.Top(0);
			acq_delay_.Left(0);
			acq_range_.Top(0);
			acq_range_.Left(acq_delay_.Right + 5);
			material_velocity_.Left(acq_range_.Right + 5);
			material_velocity_.Top(0);

			data_int = material_velocity_.Bottom;
			data_int = data_int > acq_delay_.Bottom ? data_int : acq_delay_.Bottom;
			data_int = data_int > acq_range_.Bottom ? data_int : acq_range_.Bottom;

			panel_1_.Width = material_velocity_.Right;
			panel_1_.Height = data_int;
			return new Rectangle(panel_1_.Location, panel_1_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_1(Int32 panel_width)
		{
			if (panel_1_ != null) panel_1_.Width = panel_width;
			if (panel_1_ != null) utils_.AlignHorizontalCenterControls(panel_1_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResizeControls()
		{
			Int32 control_max_width = 0;

			ResizePanel_1();

			if (panel_1_ != null) control_max_width = panel_1_.Width;

			AlignPanel_1(control_max_width);

			// Panel Main Resize
			PanelMain.Width = control_max_width + 5;
			if (panel_1_ != null) PanelMain.Height = panel_1_.Bottom + 5;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AcqDelay_ValueChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				if (acq_delay_.Unit == "mm") UTSCOPE.SetAcqDelayDistance(Convert.ToSingle(acq_delay_.Value));
				else UTSCOPE.SetAcqDelayTime(Convert.ToSingle(acq_delay_.Value));
				UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AcqRange_ValueChanged(object sender, EventArgs e)
        {
			if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				if (acq_range_.Unit == "mm") UTSCOPE.SetAcqDistance(Convert.ToSingle(Convert.ToSingle(acq_range_.Value)));
				else UTSCOPE.SetAcqTime(Convert.ToSingle(Convert.ToSingle(acq_range_.Value)));
				UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint();
				GUIControlEnabled = true;
            }
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void MaterialVelocity_ValueChanged(object sender, EventArgs e)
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
				UTSCOPE.SetMaterialVelocity(Convert.ToSingle(material_velocity_.Value));
				UpdateValue();
				if (FormMain != null)
				{
					FormMain.UpdatePaint();
					FormMain.StartPaint(stoped);
				}
				GUIControlEnabled = true;
			}
		}

		#endregion Private Methods
	}
}
