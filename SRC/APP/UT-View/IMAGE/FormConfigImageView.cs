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

namespace UTView.IMAGE
{
	public partial class FormConfigImageView : Form
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		private FormMain form_main_ = null;
		private bool gui_control_enabled_ = true;

		#endregion Fields

		#region Properties

		public FormMain FormMain { get => form_main_; }
		public bool GUIControlEnabled { get => gui_control_enabled_; set => gui_control_enabled_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormConfigImageView(FormMain form_main)
		{
			form_main_ = form_main;
			InitializeComponent();
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void ResizeControls()
		{
			Int32 n = 0, bottom = 0;

			if (panel_AScan.Visible) n++;
			if (panel_BScan.Visible) n++;
			if (panel_CScan.Visible) n++;

			switch (n)
			{
				case 0: groupBox_VCHImage.Visible = false; break;
				case 1:
					bottom = panel_AScan.Bottom;
					if (panel_AScan.Visible)
					{
						groupBox_VCHImage.Visible = false;
						groupBox_VCHImage.Height = panel_AScan.Bottom + 5;
						groupBox_BScanConfig.Visible = false;
						groupBox_CScanConfig.Visible = false;
					}
					else if (panel_BScan.Visible)
					{
						panel_BScan.Top = panel_AScan.Top;
						groupBox_AScanConfig.Visible = false;
						groupBox_CScanConfig.Visible = false;
					}
					else
					{
						panel_CScan.Top = panel_AScan.Top;
						groupBox_AScanConfig.Visible = false;
						groupBox_BScanConfig.Visible = false;
					}
					groupBox_VCHImage.Height = bottom + 5;
					break;
				case 2:
					bottom = panel_BScan.Bottom;
					if (!panel_AScan.Visible)
					{
						panel_CScan.Top = panel_BScan.Top;
						panel_BScan.Top = panel_AScan.Top;
						groupBox_AScanConfig.Visible = false;
					}
					else if (!panel_BScan.Visible)
					{
						panel_CScan.Top = panel_BScan.Top;
						groupBox_BScanConfig.Visible = false;
					}
					else groupBox_CScanConfig.Visible = false;
					groupBox_VCHImage.Height = bottom + 5;
					break;
			}

			switch (n)
			{
				case 0:
					groupBox_AScanConfig.Top = groupBox_VCHImage.Bottom + 5;
					groupBox_BScanConfig.Top = groupBox_AScanConfig.Bottom + 5;
					groupBox_CScanConfig.Top = groupBox_BScanConfig.Bottom + 5;
					break;
				case 1:
					if (panel_BScan.Visible)
					{
						groupBox_BScanConfig.Top = groupBox_VCHImage.Bottom + 5;
						Height = groupBox_BScanConfig.Bottom + Height - ClientRectangle.Height + 10;
					}
					else if (panel_CScan.Visible)
					{
						groupBox_CScanConfig.Top = groupBox_VCHImage.Bottom + 5;
						Height = groupBox_CScanConfig.Bottom + Height - ClientRectangle.Height + 10;
					}
					else
					{
						groupBox_AScanConfig.Top = groupBox_VCHImage.Top;
						Height = groupBox_AScanConfig.Bottom + Height - ClientRectangle.Height + 10;
					}
					break;
				case 2:
					if (!panel_AScan.Visible)
					{
						groupBox_BScanConfig.Top = groupBox_VCHImage.Bottom + 5;
						groupBox_CScanConfig.Top = groupBox_CScanConfig.Bottom + 5;
						Height = groupBox_CScanConfig.Bottom + Height - ClientRectangle.Height + 10;
					}
					else if (!panel_BScan.Visible)
					{
						groupBox_AScanConfig.Top = groupBox_VCHImage.Bottom + 5;
						groupBox_CScanConfig.Top = groupBox_AScanConfig.Bottom + 5;
						Height = groupBox_CScanConfig.Bottom + Height - ClientRectangle.Height + 10;
					}
					else
					{
						groupBox_AScanConfig.Top = groupBox_VCHImage.Bottom + 5;
						groupBox_BScanConfig.Top = groupBox_AScanConfig.Bottom + 5;
						Height = groupBox_BScanConfig.Bottom + Height - ClientRectangle.Height + 10;
					}
					break;
			}
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void LoadXML()
        {
			Int32 data;
			bool gui_control_enabled = GUIControlEnabled;

            if (form_main_ != null && form_main_.XMLAPP != null)
			{
				GUIControlEnabled = false;
				if (form_main_.XMLAPP.Get_ViewConfig(Constants.view_ASCAN_ENABLED, out data))
				{ 
					checkBox_AScan.Checked = data == 1;
					form_main_.EnabledAScanView(checkBox_AScan.Checked);
				}
				if (form_main_.XMLAPP.Get_ViewConfig(Constants.view_BSCAN_ENABLED, out data))
				{
					checkBox_BScan.Checked = data == 1;
                    form_main_.EnabledBScanView(checkBox_BScan.Checked);
                }
                if (form_main_.XMLAPP.Get_ViewConfig(Constants.view_CSCAN_ENABLED, out data))
				{
					checkBox_CScan.Checked = data == 1;
                    form_main_.EnabledCScanView(checkBox_CScan.Checked);
                }
                if (form_main_.XMLAPP.Get_ViewConfig(Constants.view_ASCAN_MULTIPLE_ROWS, out data))
				{
					radioButton_AScanMultiplesRows.Checked = data == 1;
                    form_main_.EnabledAScanMultipleRows(radioButton_AScanMultiplesRows.Checked);
                }
				if (form_main_.XMLAPP.Get_ViewConfig(Constants.view_ASCAN_IN_BSCAN, out data))
				{
					radioButton_BScanWithAScan.Checked = data == 1;
                    form_main_.EnabledVerticalAScan(radioButton_BScanWithAScan.Checked);
                }
				if (form_main_.XMLAPP.Get_ViewConfig(Constants.view_CSCAN_PARALLEL, out data))
				{
					radioButton_CScanVertical.Checked = data == 1;
					form_main_.EnabledCScanTabs(!radioButton_CScanVertical.Checked);
                }
                GUIControlEnabled = gui_control_enabled;
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void UpdateXML(ref XMLAPPConfig xml)
        {
            if (xml != null)
            {
                xml.Set_ViewConfig(Constants.view_ASCAN_ENABLED, checkBox_AScan.Checked ? 1 : 0);
                xml.Set_ViewConfig(Constants.view_BSCAN_ENABLED, checkBox_BScan.Checked ? 1 : 0);
                xml.Set_ViewConfig(Constants.view_CSCAN_ENABLED, checkBox_CScan.Checked ? 1 : 0);
                xml.Set_ViewConfig(Constants.view_ASCAN_MULTIPLE_ROWS, radioButton_AScanMultiplesRows.Checked ? 1 : 0);
                xml.Set_ViewConfig(Constants.view_ASCAN_IN_BSCAN, radioButton_BScanWithAScan.Checked ? 1 : 0);
                xml.Set_ViewConfig(Constants.view_CSCAN_PARALLEL, radioButton_CScanVertical.Checked ? 1 : 0);
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void UpdateValue()
		{
			bool auxiliar_lines = UTSCOPE.GetScanLinesAuxiliar() > 1;
			bool gui_controil_enabled = GUIControlEnabled;


			GUIControlEnabled = false;
			checkBox_BScan.Enabled = auxiliar_lines;
			checkBox_CScan.Enabled = auxiliar_lines;

			checkBox_AScan.Checked = form_main_.TabAScanVisible();
			checkBox_BScan.Checked = form_main_.TabBScanVisible();
			checkBox_CScan.Checked = form_main_.PanelCScan.Visible;
			checkBox_AScan.Enabled = checkBox_BScan.Checked || checkBox_CScan.Checked || (!checkBox_AScan.Checked && !checkBox_BScan.Checked && !checkBox_CScan.Checked);
			checkBox_BScan.Enabled = checkBox_AScan.Checked || checkBox_CScan.Checked || (!checkBox_AScan.Checked && !checkBox_BScan.Checked && !checkBox_CScan.Checked);
			checkBox_CScan.Enabled = checkBox_AScan.Checked || checkBox_BScan.Checked || (!checkBox_AScan.Checked && !checkBox_BScan.Checked && !checkBox_CScan.Checked);

			radioButton_CScanTab.Checked = form_main_.EnabledCScanTabs();
			radioButton_CScanVertical.Checked = !radioButton_CScanTab.Checked;

			radioButton_AScanMultiplesRows.Checked = form_main_.EnabledAScanMultipleRows();
			radioButton_AScanSingleRow.Checked = !radioButton_AScanMultiplesRows.Checked;

			radioButton_BScanWithAScan.Checked = form_main_.EnabledVerticalAScan();
			radioButton_BScan.Checked = !radioButton_BScanWithAScan.Checked;

			checkBox_CScan.Enabled = form_main_.ScanAuxiliarEnabled();
			radioButton_CScanTab.Enabled = checkBox_CScan.Enabled;
			radioButton_CScanVertical.Enabled = checkBox_CScan.Enabled;

			GUIControlEnabled = gui_controil_enabled;
		}

#endregion Public Methods

#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//private T_VCHImageView CreateVCHView(Int32 id_vch)
		//{
		//	T_VCHImageView result = new T_VCHImageView{ id_vch = 0, groupbox = null, radiobutton_ascan = null, radiobutton_bscan = null, radiobutton_cscan = null };

		//	result.id_vch = id_vch;
		//	result.groupbox = new GroupBox
		//	{
		//		Name = String.Format("groupbox_{0}", id_vch),
		//		Text = String.Format("Virtual Channel {0}", id_vch),
		//		Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
		//	};

		//	result.radiobutton_ascan = new RadioButton
		//	{
		//		Name = String.Format("radiobutton_ascan_{0}", id_vch),
		//		Text = "A-SCan Signal",
		//		Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
		//		Location = new Point(5, 25),
		//	};
		//	result.radiobutton_ascan.CheckedChanged += new EventHandler(VCHViewRadiobuttonChanged);
		//	result.groupbox.Controls.Add(result.radiobutton_ascan);

		//	result.radiobutton_bscan = new RadioButton
		//	{
		//		Name = String.Format("radiobutton_bscan_{0}", id_vch),
		//		Text = "B-SCan Image",
		//		Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
		//		Location = new Point(result.radiobutton_ascan.Right, result.radiobutton_ascan.Top),
		//	};
		//	result.radiobutton_bscan.CheckedChanged += new EventHandler(VCHViewRadiobuttonChanged);
		//	result.groupbox.Controls.Add(result.radiobutton_bscan);

		//	result.radiobutton_cscan = new RadioButton
		//	{
		//		Name = String.Format("radiobutton_cscan_{0}", id_vch),
		//		Text = "C-SCan Image",
		//		Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
		//		Location = new Point(result.radiobutton_bscan.Right, result.radiobutton_bscan.Top),
		//	};
		//	result.radiobutton_cscan.CheckedChanged += new EventHandler(VCHViewRadiobuttonChanged);
		//	result.groupbox.Controls.Add(result.radiobutton_cscan);
		//	result.groupbox.Width = result.radiobutton_cscan.Right + 3;
		//	result.groupbox.Height = result.radiobutton_cscan.Bottom + 3;

		//	return result;
		//}

#endregion Private Methods

#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormConfigImageView_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormConfigImageView_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void radioButton_CScanTab_CheckedChanged(object sender, EventArgs e)
		{
            if (!GUIControlEnabled) return;
            if (form_main_ != null) form_main_.EnabledCScanTabs(true);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void radioButton_CScanVertical_CheckedChanged(object sender, EventArgs e)
		{
            if (!GUIControlEnabled) return;
            if (form_main_ != null) form_main_.EnabledCScanTabs(false);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void radioButton4_CheckedChanged(object sender, EventArgs e)
		{
            if (!GUIControlEnabled) return;
            if (form_main_ != null) form_main_.EnabledAScanMultipleRows(true);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void radioButton3_CheckedChanged(object sender, EventArgs e)
		{
            if (!GUIControlEnabled) return;
            if (form_main_ != null) form_main_.EnabledAScanMultipleRows(false);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void radioButton2_CheckedChanged(object sender, EventArgs e)
		{
            if (!GUIControlEnabled) return;
            if (form_main_ != null) form_main_.EnabledVerticalAScan(false);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void radioButton1_CheckedChanged(object sender, EventArgs e)
		{
            if (!GUIControlEnabled) return;
            if (form_main_ != null) form_main_.EnabledVerticalAScan(true);
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void checkBox_BScan_CheckedChanged(object sender, EventArgs e)
        {
            if (!GUIControlEnabled) return;
            if (form_main_ != null) form_main_.EnabledBScanView(checkBox_BScan.Checked);
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void checkBox_CScan_CheckedChanged(object sender, EventArgs e)
        {
            if (!GUIControlEnabled) return;
            if (form_main_ != null) form_main_.EnabledCScanView(checkBox_CScan.Checked);
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void FormConfigImageView_VisibleChanged(object sender, EventArgs e)
        {
            UpdateValue();
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void checkBox_AScan_CheckedChanged(object sender, EventArgs e)
        {
            if (!GUIControlEnabled) return;
            if (form_main_ != null) form_main_.EnabledAScanView(checkBox_AScan.Checked);
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void FormConfigImageView_Load(object sender, EventArgs e)
        {
            GUIControlEnabled = false;
#if (!_BScan)
			checkBox_BScan.Checked = false;
			checkBox_BScan.Visible = false;
			panel_BScan.Visible = false;
#endif
#if (!_CScan)
			checkBox_CScan.Checked = false;
			checkBox_CScan.Visible = false;
			panel_CScan.Visible = false;
#endif
            ResizeControls();
            GUIControlEnabled = true;
        }

        #endregion Event Handlers

    }
}
