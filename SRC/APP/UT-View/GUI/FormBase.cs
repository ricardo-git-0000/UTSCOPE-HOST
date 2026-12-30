using System;
using System.Drawing;
using System.Windows.Forms;

namespace UTView.GUI
{
	#region Interface

	interface IFormBase
	{
		#region Properties

		Panel PanelMain { get; }
		FormMain FormMain { get; }
		bool GUIControlEnabled { get; set; }

		#endregion

		#region Methods Public

		Int32 Width();
		Int32 Height();

		#endregion
	}

	#endregion

	#region Delegate

	delegate void MouseMove_FocusDisabled(object sender, MouseEventArgs e);
	delegate void MouseLeave_FocusEnabled(object sender, EventArgs e);

	#endregion

	public class FormBase : IFormBase
	{
		#region Fields

		private FormMain form_main_ = null;
		private Control.ControlCollection control_main_ = null;
		Rectangle display_rectangle_ = new Rectangle(0, 0, 1000, 1000);
		private Panel panel_main_ = null;
		private bool gui_control_enabled_ = true;

        #endregion

        #region Properties

		public Panel PanelMain { get => panel_main_; }
		public FormMain FormMain { get => form_main_; }
		public bool GUIControlEnabled { get => gui_control_enabled_; set => gui_control_enabled_ = value; }

		#endregion

		#region Methods Public

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormBase(Control.ControlCollection control_main, Rectangle display_rectangle, FormMain form_main)
        {
			form_main_ = form_main;
			control_main_ = control_main;
			display_rectangle_ = display_rectangle;

			// Panel Main
			panel_main_ = new Panel
			{
				Location = new Point(display_rectangle_.X + 3, display_rectangle_.Y + 3),
				BorderStyle = BorderStyle.None,
			};

			if (control_main != null) control_main.Add(panel_main_);
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ResizeForm()
		{
			if (control_main_ != null) PanelMain.Left = Math.Abs(control_main_.Owner.Width / 2 - PanelMain.Width / 2);
			if (PanelMain.Left < 0) PanelMain.Left = 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 Width()
		{
		Int32 result = 0;

			if (panel_main_ != null) result = panel_main_.Width + panel_main_.Location.X;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 Height()
		{
		Int32 result = 0;

			if (panel_main_ != null) result = panel_main_.Height + panel_main_.Location.Y;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Enabled(bool data)
		{
			if (panel_main_ != null) panel_main_.Enabled = data;
		}

		#endregion

		#region Methods Private (Events)

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void MouseMove_FocusDisabled(object sender, MouseEventArgs e)
		{
			if (form_main_ != null) form_main_.FocusEnabled = false;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void MouseLeave_FocusEnabled(object sender, EventArgs e)
		{
			if (form_main_ != null) form_main_.FocusEnabled = true;
		}

		#endregion

		#endregion
	}
}
