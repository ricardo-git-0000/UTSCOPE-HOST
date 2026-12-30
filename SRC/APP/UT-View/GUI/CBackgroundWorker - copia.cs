using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace UTView.GUI
{
	class CBackgroundWorker : IDisposable
	{
		#region Fields

		private bool isDisposed = false;
		private BackgroundWorker back_ground_worker_ = null;
		private String text_ = "";

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CBackgroundWorker(String text)
		{
			text_ = text;
			back_ground_worker_ = new BackgroundWorker();
			back_ground_worker_.DoWork += new DoWorkEventHandler(backgroundWorker_DoWork);
			back_ground_worker_.WorkerReportsProgress = true;
			back_ground_worker_.WorkerSupportsCancellation = true;
			back_ground_worker_.RunWorkerAsync();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Close()
		{
			if (back_ground_worker_ != null) back_ground_worker_.CancelAsync();
		}		

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Dispose() 
		{ 
			Dispose(true); 
			GC.SuppressFinalize(this); 
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		protected virtual void Dispose(bool disposing)
		{
			if (!isDisposed)
			{
				if (disposing)
				{
					if (back_ground_worker_ != null) back_ground_worker_.Dispose();
				}
			}
			isDisposed = true;
		}       
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void backgroundWorker_DoWork(object sender, System.ComponentModel.DoWorkEventArgs e)
		{
			BackgroundWorker worker = sender as BackgroundWorker;

            using (var form_progress = new FormProgress(text_))
			{
				form_progress.Show();
				while (!worker.CancellationPending)
				{
					System.Threading.Thread.Sleep(100);
					form_progress.ProgressInc();
				}
				form_progress.Close();
				e.Cancel = true;
			}
		}

		#endregion Private Methods
	}
}
