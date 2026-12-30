using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace UTView.GUI
{
	public partial class FormComment : Form
	{
		public FormComment()
		{
			InitializeComponent();
		}

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormComment_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormComment_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		#endregion Private Methods
	}
}
