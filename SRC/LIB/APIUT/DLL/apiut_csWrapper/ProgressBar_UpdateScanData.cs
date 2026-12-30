using APIUT_Wrapper;
using System;
using System.ComponentModel;
using System.Drawing;
using System.Text;
using System.Windows.Forms;

namespace UTSCOPE_Wrapper
{
	// -----------------------------------------------------------------------------
	/**
     @file FormStatusProgress_UpdateScanData.cs

     @brief Este archivo contiene la implementación de la clase 'FormStatusProgress_UpdateScanData'
     
     @author (rg) Ricardo González

     <pre>
     MODIFICATION HISTORY:

     Ver   Who  Date     Changes
     ----- ---- -------- -----------------------------------------------------------
     1.00a (rg) 09/24/18 First release
     </pre>
    */

	public partial class FormStatusProgress_UpdateScanData : Form
	{
		#region Fields

		private Int32 id_vch_ = 0;
		private CustomProgressBar progress_bar_trigger_ = null;
		private CustomProgressBar progress_bar_auxiliar_ = null;
		private CustomProgressBar progress_bar_ = null;
        private BackgroundWorker back_ground_worker_ = null;
		private Func<Int32, Int32> end_function_ = null;
		private Int32 scanType_ = 0;
        private bool bothBar = false;

        #endregion Fields

        #region Properties

        #endregion Properties

        #region Public Methods

        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        public FormStatusProgress_UpdateScanData(String caption, Int32 scanType, Func<Int32, Int32> end_function, int id_vch = -1)
        {
            InitializeComponent();

			Text = caption;
			id_vch_ = id_vch;
			end_function_ = end_function;
            scanType_ = scanType;

            progress_bar_ = new CustomProgressBar
            {
                Name = "progress_bar_",
                Location = new Point(5, 5),
                Width = 600,
                Height = 50,
                Step = 1,
                Minimum = 0,
                Maximum = 100,
            };
            this.Controls.Add(progress_bar_);

            if (bothBar)
            {
                progress_bar_trigger_ = new CustomProgressBar
                {
                    Name = "progress_bar_trigger_",
                    Location = new Point(5, 5),
                    Width = 600,
                    Height = 20,
                    Step = 1,
                    Minimum = 0,
                    Maximum = 100,
                };
                this.Controls.Add(progress_bar_trigger_);

                progress_bar_auxiliar_ = new CustomProgressBar
                {
                    Name = "progress_bar_auxiliar_",
                    Location = new Point(progress_bar_trigger_.Left, progress_bar_trigger_.Bottom + 3),
                    Width = progress_bar_trigger_.Width,
                    Height = progress_bar_trigger_.Height,
                    Step = 1,
                    Minimum = 0,
                    Maximum = 100,
                };
                this.Controls.Add(progress_bar_auxiliar_);

                label_Progress.Location = new Point(progress_bar_auxiliar_.Left, progress_bar_auxiliar_.Bottom + 3);
                button_Cancel.Top = progress_bar_trigger_.Top;
                button_Cancel.Left = progress_bar_auxiliar_.Right + 3;
                button_Cancel.Height = progress_bar_auxiliar_.Bottom - progress_bar_trigger_.Top;
            }
            else
            {
                label_Progress.Location = new Point(progress_bar_.Left, progress_bar_.Bottom + 3);
                button_Cancel.Top = progress_bar_.Top;
                button_Cancel.Left = progress_bar_.Right + 3;
                button_Cancel.Height = progress_bar_.Height;
            }

            this.Height = label_Progress.Bottom + 45;
			this.Width = button_Cancel.Right + 25;

			back_ground_worker_ = new BackgroundWorker();
			back_ground_worker_.DoWork += new DoWorkEventHandler(backgroundWorker_DoWork);
			back_ground_worker_.RunWorkerCompleted += new RunWorkerCompletedEventHandler(backgroundWorker_RunWorkerCompleted);
			back_ground_worker_.WorkerReportsProgress = true;
			back_ground_worker_.WorkerSupportsCancellation = true;
			back_ground_worker_.RunWorkerAsync();
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		private void SetProgress(int progress_trigger, int progress_auxiliar, string str)
		{
            if (progress_bar_trigger_ != null)
            {
                if (progress_trigger > progress_bar_trigger_.Maximum) progress_trigger = progress_bar_trigger_.Maximum;
                if (progress_trigger < progress_bar_trigger_.Minimum) progress_trigger = progress_bar_trigger_.Minimum;
                progress_bar_trigger_.Value = progress_trigger;
            }
            if (progress_bar_trigger_ != null)
            {
                if (progress_auxiliar > progress_bar_auxiliar_.Maximum) progress_auxiliar = progress_bar_auxiliar_.Maximum;
                if (progress_auxiliar < progress_bar_auxiliar_.Minimum) progress_auxiliar = progress_bar_auxiliar_.Minimum;
                progress_bar_auxiliar_.Value = progress_auxiliar;
            }
            label_Progress.Text = str;
		}
        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        private void SetProgress(int progress, string str)
        {
            if (progress_bar_ != null)
            {
                if (progress > progress_bar_.Maximum) progress = progress_bar_.Maximum;
                if (progress < progress_bar_.Minimum) progress = progress_bar_.Minimum;
                progress_bar_.Value = progress;
            }
            label_Progress.Text = str;
        }
        
		#endregion Private Methods

        #region  Event Handlers

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void backgroundWorker_DoWork(object sender, DoWorkEventArgs e)
		{
			switch(scanType_)
			{
				case 0: e.Result = APIUT.UT_UpdateScanData(id_vch_); break;
                case 1: e.Result = APIUT.UT_UpdateScanData_SWGate(id_vch_); break;
				default: e.Result = -1; break;
            }
		}
		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		private void backgroundWorker_RunWorkerCompleted(object sender, RunWorkerCompletedEventArgs e)
		{
			StringBuilder str = new StringBuilder(255);

			if (e.Error != null)
			{
				MessageBox.Show(e.Error.Message);
			}
			if ((Int32)e.Result < 0)
			{
				if (APIUT.UT_GetError((Int32)e.Result, str) == 1)
				{
					TopMostMessageBox.Show(str.ToString(), "UT_UpdateScanData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
				}
			}
			if (end_function_ != null) end_function_(id_vch_);
			Close();
		}
		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		private void button_Cancel_Click(object sender, EventArgs e)
        {
            if (MessageBox.Show("Do you want to cancel the progress?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
            {
				if (back_ground_worker_ != null) back_ground_worker_.CancelAsync();
				this.Close();
            }
        }
		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		private void timer_Tick(object sender, EventArgs e)
		{
			Int32 error = 0, trigger_line = 0, auxiliar_line = 0;
			StringBuilder str = new StringBuilder(255);
			String progress_message;

			error = APIUT.UT_UpdateScanData_Progress(str, ref auxiliar_line, ref trigger_line);
			progress_message = str.ToString();
			SetProgress(auxiliar_line, progress_message);
		}

		#endregion  Event Handlers
	}
}
