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

namespace UTView.GUI
{
	public partial class FormScanPlanningConfig : Form
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		private bool gui_control_enabled_ = false;

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Public Methods
		
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormScanPlanningConfig()
		{
			InitializeComponent();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
		{
		bool scan_carriage_return, scan_start_left, scan_start_up;
		bool gui_control_enabled = gui_control_enabled_;

			gui_control_enabled_ = false;
			scan_carriage_return = UTSCOPE.GetScanCarriageReturn() == 1;
			scan_start_left = UTSCOPE.GetScanStartLeft() == 1;
			scan_start_up = UTSCOPE.GetScanStartUp() == 1;
			if (scan_start_left)
			{
				radioButton_Left.Checked = true;
				if (scan_start_up)
				{
					radioButton_Up.Checked = true;
					if (scan_carriage_return) radioButton_BothDirection.Checked = true;
					else radioButton_OneDirection.Checked = true;
				}
				else
				{
					radioButton_Down.Checked = true;
					if (scan_carriage_return) radioButton_BothDirection.Checked = true;
					else radioButton_OneDirection.Checked = true;
				}
			}
			else
			{
				radioButton_Right.Checked = true;
				if (scan_start_up)
				{
					radioButton_Up.Checked = true;
					if (scan_carriage_return) radioButton_BothDirection.Checked = true;
					else radioButton_OneDirection.Checked = true;
				}
				else
				{
					radioButton_Down.Checked = true;
					if (scan_carriage_return) radioButton_BothDirection.Checked = true;
					else radioButton_OneDirection.Checked = true;
				}
			}
			gui_control_enabled_ = gui_control_enabled;
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void UpdateGUI()
		{
			pictureBox_O_DU_LR.Visible = false;
			pictureBox_B_DU_LR.Visible = false;
			pictureBox_O_DU_RL.Visible = false;
			pictureBox_B_DU_RL.Visible = false;
			pictureBox_O_UD_LR.Visible = false;
			pictureBox_B_UD_LR.Visible = false;
			pictureBox_O_UD_RL.Visible = false;
			pictureBox_B_UD_RL.Visible = false;

			if (radioButton_Right.Checked)
			{
				if (radioButton_Down.Checked)
				{
					if (radioButton_BothDirection.Checked) pictureBox_B_DU_RL.Visible = true;
					else pictureBox_O_DU_RL.Visible = true;
				}
				else
				{
					if (radioButton_BothDirection.Checked) pictureBox_B_UD_RL.Visible = true;
					else pictureBox_O_UD_RL.Visible = true;
				}
			}
			else
			{
				if (radioButton_Down.Checked)
				{
					if (radioButton_BothDirection.Checked) pictureBox_B_DU_LR.Visible = true;
					else pictureBox_O_DU_LR.Visible = true;
				}
				else
				{
					if (radioButton_BothDirection.Checked) pictureBox_B_UD_LR.Visible = true;
					else pictureBox_O_UD_LR.Visible = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormScanPlanningConfig_Shown(object sender, EventArgs e)
		{
			UpdateValue();
			UpdateGUI();
			gui_control_enabled_ = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormScanPlanningConfig_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormScanPlanningConfig_FormClosing(object sender, FormClosingEventArgs e)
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
		private void OnChange(object sender, EventArgs e)
		{			
		int scan_carriage_return=0, scan_start_left = 0, scan_start_up = 0;

			if (!gui_control_enabled_) return;

			UpdateGUI();
			if (radioButton_Right.Checked)
			{
				scan_start_left = 0;
				if (radioButton_Down.Checked)
				{
					scan_start_up = 0;
					if (radioButton_BothDirection.Checked) scan_carriage_return = 1;
					else scan_carriage_return = 0;
				}
				else
				{
					scan_start_up = 1;
					if (radioButton_BothDirection.Checked) scan_carriage_return = 1;
					else scan_carriage_return = 0;
				}
			}
			else
			{
				scan_start_left = 1;
				if (radioButton_Down.Checked)
				{
					scan_start_up = 0;
					if (radioButton_BothDirection.Checked) scan_carriage_return = 1;
					else scan_carriage_return = 0;
				}
				else
				{
					scan_start_up = 1;
					if (radioButton_BothDirection.Checked) scan_carriage_return = 1;
					else scan_carriage_return = 0;
				}
			}
			UTSCOPE.SetScanCarriageReturn(scan_carriage_return);
			UTSCOPE.SetScanStartLeft(scan_start_left);
			UTSCOPE.SetScanStartUp(scan_start_up);
		}

		#endregion Event Handlers

		private void radioButton_OneDirection_CheckedChanged(object sender, EventArgs e)
		{

		}

		private void pictureBox_DU_RL_Click(object sender, EventArgs e)
		{

		}
	}
}
