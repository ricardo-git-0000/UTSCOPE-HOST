using UTSCOPE_Wrapper;
using System;
using System.Windows.Forms;
using INTERP_Wrapper;

namespace UTView.GUI
{
	public partial class FormVersion : Form
	{
		#region Fields

		private FormMain form_main_ = null;

		#endregion

		public FormVersion(FormMain form_main)
		{
			InitializeComponent();
			form_main_ = form_main;
		}

		private void Form_Version_Shown(object sender, EventArgs e)
		{
			String str = null;
			Int32 data_int;

#if (_LOGARTITHMIC)
			label_Description.Text = "UT-View Logarithmic ";
#else
			label_Description.Text = "UT-View ";
#endif

#if (_BScan) && (_CScan)
			label_Description.Text += "Full Edition";
#else

#if (_BScan)
			label_Description.Text += "B-Scan Edition";
#elif (_CScan)
			label_Description.Text += "C-Scan Edition";
#else
			label_Description.Text += "A-Scan Calibration Edition";
#endif
#endif
			str = "v" + Version.MAJOR + "." + Version.MINOR + "." + Version.RELEASE + "." + Version.BUILD + " " + Version.DATE;
			label_Description.Text += (" " + str);

			dataGridView.Rows.Clear();
			dataGridView.Rows.Add("UT-View", str, System.AppDomain.CurrentDomain.FriendlyName);
			if (Environment.Is64BitProcess) dataGridView.Rows.Add("APIUT Library", "v" + UTSCOPE.InfoLibraryVersion(), "apiut_x64.dll");
			else dataGridView.Rows.Add("APIUT Library", "v" + UTSCOPE.InfoLibraryVersion(), "apiut_x86.dll");
			dataGridView.Rows.Add("APIUT Wrapper Library", "v" + UTSCOPE_Wrapper.Version.MAJOR + "." + UTSCOPE_Wrapper.Version.MINOR + "." + UTSCOPE_Wrapper.Version.RELEASE + "." + UTSCOPE_Wrapper.Version.BUILD + " " + UTSCOPE_Wrapper.Version.DATE, "apiut_csWrapper.dll");
			if (Environment.Is64BitProcess) dataGridView.Rows.Add("Interpolator Library", "v" + INTERP.InfoLibraryVersion(), "interplib_x64.dll");
			dataGridView.Rows.Add("Interpolator Library", "v" + INTERP.InfoLibraryVersion(), "interplib_x86.dll");
			dataGridView.Rows.Add("Interpolator Wrapper Library", "v" + INTERPLIB_Wrapper.Version.MAJOR + "." + INTERPLIB_Wrapper.Version.MINOR + "." + INTERPLIB_Wrapper.Version.RELEASE + "." + INTERPLIB_Wrapper.Version.BUILD + " " + INTERPLIB_Wrapper.Version.DATE, "interplib_csWrapper.dll");
			dataGridView.Rows.Add("WinControl Library", "v" + WinControl.Version.MAJOR + "." + WinControl.Version.MINOR + "." + WinControl.Version.RELEASE + "." + WinControl.Version.BUILD + " " + WinControl.Version.DATE, "WinControl.dll");
			dataGridView.Rows.Add("WinGraph Library", "v" + UTGraph.Version.MAJOR + "." + UTGraph.Version.MINOR + "." + UTGraph.Version.RELEASE + "." + UTGraph.Version.BUILD + " " + UTGraph.Version.DATE, "WinGraph.dll");
			dataGridView.Rows.Add("Fimware Hardware", "v" + UTSCOPE.GetDSC_HWVersion(), "-");
			dataGridView.Rows.Add("Fimware Software", "v" + UTSCOPE.GetDSC_SWVersion(), "-");
			dataGridView.RowsDefaultCellStyle.SelectionBackColor = dataGridView.RowsDefaultCellStyle.BackColor.IsEmpty ? System.Drawing.Color.White : dataGridView.RowsDefaultCellStyle.BackColor;
			dataGridView.RowsDefaultCellStyle.SelectionForeColor = dataGridView.RowsDefaultCellStyle.ForeColor.IsEmpty ? System.Drawing.Color.Black : dataGridView.RowsDefaultCellStyle.ForeColor;

			label_Description.Left = (Width - label_Description.Width) / 2;

			data_int = dataGridView.ColumnHeadersHeight;
			foreach (DataGridViewRow dr in dataGridView.Rows)
			{
				data_int += dr.Height;
			}
			dataGridView.Height = data_int;
			Height = dataGridView.Bottom + 40;
		}

#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormVersion_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormVersion_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

#endregion Private Methods

		private void dataGridView_SW_CellContentClick(object sender, DataGridViewCellEventArgs e)
		{

		}

		private void FormVersion_Resize(object sender, EventArgs e)
		{
			label_Description.Left = (Width - label_Description.Width) / 2;
		}
	}
}
