using APIUT_Wrapper;
using System;
using System.ComponentModel;
using System.Text;
using System.Threading;
using System.Windows.Forms;

namespace UTSCOPE_Wrapper
{
    // -----------------------------------------------------------------------------
    /**
     @file ProgressBar.cs

     @brief Este archivo contiene la implementación de la clase 'Form_StatusProgress'
     
     @author (rg) Ricardo González

     <pre>
     MODIFICATION HISTORY:

     Ver   Who  Date     Changes
     ----- ---- -------- -----------------------------------------------------------
     1.00a (rg) 09/24/18 First release
     </pre>
    */

    public partial class FormStatusProgress_OpenSys : Form
    {
        #region Fields

        private String ip_address_ = "192.168.2.10";
        private Int32 tcp_port_ = 5001;
        private Int32 udp_port_ = 6008;
        private Int32 error_ = 0;
        private BackgroundWorker back_ground_worker_ = null;
        private AutoResetEvent signal_ = null;

        #endregion Fields

        #region Properties

        public Int32 Error { get => error_; }

        #endregion Properties

        #region Public Methods 

        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        public FormStatusProgress_OpenSys(AutoResetEvent signal, String caption, String ip, Int32 tcp_port, Int32 udp_port)
        {
            InitializeComponent();
            signal_ = signal;
            Text = caption;
            ip_address_ = ip;
            tcp_port_ = tcp_port;
            udp_port_ = udp_port;
            progress_bar.Minimum = 0;
            progress_bar.Maximum = 100;
            label_Progress.Text = "Connecting UT Equipment...";

            back_ground_worker_ = new BackgroundWorker();
            back_ground_worker_.DoWork += new DoWorkEventHandler(backgroundWorker_DoWork);
            back_ground_worker_.RunWorkerCompleted += new RunWorkerCompletedEventHandler(backgroundWorker_RunWorkerCompleted);
            back_ground_worker_.WorkerReportsProgress = true;
            back_ground_worker_.WorkerSupportsCancellation = true;
            back_ground_worker_.RunWorkerAsync();
        }
        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        private void Button_Cancel_Click(object sender, EventArgs e)
        {
            if (MessageBox.Show("Do you want to cancel the progress?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
            {
                this.Close();
                this.Dispose();
            }
        }
		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		public void IncProgress()
		{
			if (progress_bar.Value == progress_bar.Maximum) progress_bar.Value = 0;
			else progress_bar.Value++;
			Update();
		}
		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		public void SetMessage(string str)
		{
			label_Progress.Text = str;
			Update();
		}

        #endregion Public Methods 

        #region Private Methods

        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        private void SetProgress(int progress, string str)
        {
            if (progress > progress_bar.Maximum) progress = progress_bar.Maximum;
            if (progress < progress_bar.Minimum) progress = progress_bar.Minimum;
            progress_bar.Value = progress;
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
            error_ = APIUT.UT_OpenSys(ip_address_, tcp_port_, udp_port_);
            e.Result = error_;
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
                    TopMostMessageBox.Show(str.ToString(), "UT_OpenSys() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                }
            }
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
            IncProgress();
        }

		#endregion  Event Handlers

		private void FormStatusProgress_OpenSys_FormClosed(object sender, FormClosedEventArgs e)
		{
            if (signal_ != null) signal_.Set();
        }
	}
}
