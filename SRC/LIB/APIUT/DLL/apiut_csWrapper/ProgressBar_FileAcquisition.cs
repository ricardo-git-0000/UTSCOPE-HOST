using APIUT_Wrapper;
using System;
using System.ComponentModel;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Text;
using System.Windows.Forms;

namespace UTSCOPE_Wrapper
{
	// -----------------------------------------------------------------------------
	/**
     @file ProgressBar.cs

     @brief Este archivo contiene la implementación de la clase 'Form_StatusProgress_LoadAcquisition'
     
     @author (rg) Ricardo González

     <pre>
     MODIFICATION HISTORY:

     Ver   Who  Date     Changes
     ----- ---- -------- -----------------------------------------------------------
     1.00a (rg) 09/24/18 First release
     </pre>
    */

	public partial class FormStatusProgress_FileAcquisition : Form
    {
		#region Fields

		private String file_ = "";
		private CustomProgressBar progress_bar_trigger_ = null;
		private bool progress_bar_updated_ = false;
		private BackgroundWorker back_ground_worker_ = null;
		private Func<String, Int32> end_function_ = null;
		private Int32 type_ = 0;
		private bool message_enabled_ = true;

        #endregion

        public bool ProgressBarUpdated { get => progress_bar_updated_; }

		#region Properties

		#endregion

		#region Public Methods 

		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		public FormStatusProgress_FileAcquisition(String caption, String file, Int32 type, Func<String, Int32> end_function, bool message_enabled = true)
        {
            InitializeComponent();

			Text = caption;
			file_ = file;
			end_function_ = end_function;
			type_ = type;
			message_enabled_ = message_enabled;

            progress_bar_trigger_ = new CustomProgressBar
			{
				Name = "progress_bar_trigger_",
				//Font = font_checkbox_,
				Location = new Point(5, 5),
				Width = 600,
				Height = 20,
				Step = 1,
				Minimum = 0,
				Maximum = 100,//maximum_value_trigger,
			};
			this.Controls.Add(progress_bar_trigger_);

			//progress_bar_auxiliar_ = new CustomProgressBar
			//{
			//	Name = "progress_bar_auxiliar_",
			//	//Font = font_checkbox_,
			//	Location = new Point(progress_bar_trigger_.Left, progress_bar_trigger_.Bottom + 3),
			//	Width = progress_bar_trigger_.Width,
			//	Height = progress_bar_trigger_.Height,
			//	Step = 1,
			//	Minimum = 0,
			//	Maximum = 100,//maximum_value_auxiliar,
			//};
			//this.Controls.Add(progress_bar_auxiliar_);

			//label_Progress.Location = new Point(progress_bar_auxiliar_.Left, progress_bar_auxiliar_.Bottom + 3);
			//button_Cancel.Top = progress_bar_trigger_.Top;
			//button_Cancel.Left = progress_bar_auxiliar_.Right + 3;
			//button_Cancel.Height = progress_bar_auxiliar_.Bottom - progress_bar_trigger_.Top;

            label_Progress.Location = new Point(progress_bar_trigger_.Left, progress_bar_trigger_.Bottom + 3);
            button_Cancel.Top = progress_bar_trigger_.Top;
            button_Cancel.Left = progress_bar_trigger_.Right + 3;
            button_Cancel.Height = progress_bar_trigger_.Bottom - progress_bar_trigger_.Top;
            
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
			if (progress_trigger > progress_bar_trigger_.Maximum) progress_trigger = progress_bar_trigger_.Maximum;
			if (progress_trigger < progress_bar_trigger_.Minimum) progress_trigger = progress_bar_trigger_.Minimum;
			progress_bar_trigger_.Value = progress_trigger;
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
			switch (type_)
			{
				case 0: 
					if (Path.GetExtension(file_).ToUpper() == ".ACQ") e.Result = APIUT.UT_LoadACQFileAcquisition(file_);
                    else e.Result = APIUT.UT_LoadFileAcquisition(file_); 
					break;
                case 1: e.Result = APIUT.UT_SaveFileAcquisition(file_); break;
            }			
        }
        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        private void backgroundWorker_RunWorkerCompleted(object sender, RunWorkerCompletedEventArgs e)
		{
			StringBuilder str = new StringBuilder(255);
			String error_msg = "";

            if (e.Error != null)
			{
				MessageBox.Show(e.Error.Message);
			}
			if ((Int32)e.Result < 0)
			{
				if (APIUT.UT_GetError((Int32)e.Result, str) == 1) error_msg = str.ToString();
				else error_msg = "Unknown error";
                switch (type_)
                {
                    case 0: TopMostMessageBox.Show(error_msg, "UT_LoadFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error); break;
                    case 1: TopMostMessageBox.Show(error_msg, "UT_SaveFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error); break;
                }
            }
            else
			{
                if (end_function_ != null) end_function_(file_);
                else if (type_ == 1) MessageBox.Show("Acquisition file " + String.Format("'{0}'", file_) + " saved succesfully", "Save Acquisition File", MessageBoxButtons.OK, MessageBoxIcon.Information);
                //form_utview_server_.SendCommand(Types.CMD_END_SAVE_ACQUISITION_FILE);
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
			Int32 error = 0, progress = 0;
			StringBuilder str = new StringBuilder(255);
			String progress_message;

			error = APIUT.UT_FileAcquisition_Progress(str, ref progress);
			progress_message = str.ToString();
			SetProgress(progress, 0, progress_message);
		}

		#endregion Event Handlers
	}
}
