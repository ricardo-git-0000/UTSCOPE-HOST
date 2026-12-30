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
	public partial class FormProgress : Form
	{
		#region Fields

		BackgroundWorker back_ground_worker_ = null;

		#endregion Fields

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormProgress(String text)
		{
			InitializeComponent();
			Text = text;
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ProgressInc()
		{
			progressBar.PerformStep();
			if (progressBar.Value == progressBar.Maximum) progressBar.Value = progressBar.Minimum;
		}

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_FormClosed(object sender, FormClosedEventArgs e)
		{
			//timer.Enabled = false;
			back_ground_worker_.CancelAsync();
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_FormClosing(object sender, FormClosingEventArgs e)
		{
			timer.Enabled = false; 
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		#endregion Event Handlers
	}
}
