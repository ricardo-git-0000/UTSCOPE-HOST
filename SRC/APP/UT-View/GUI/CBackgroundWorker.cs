using System;
using System.ComponentModel;
using System.Threading;

namespace UTView.GUI
{
    class CBackgroundWorker : IDisposable
    {
        private bool isDisposed = false;
        private BackgroundWorker back_ground_worker_ = null;
        private string text_ = "";
        private SynchronizationContext uiContext;
        private FormProgress form_progress_;

        public CBackgroundWorker(string text)
        {
            text_ = text;
            uiContext = SynchronizationContext.Current ?? throw new InvalidOperationException("CBackgroundWorker must be created on the UI thread.");
            back_ground_worker_ = new BackgroundWorker();
            back_ground_worker_.WorkerReportsProgress = true;
            back_ground_worker_.WorkerSupportsCancellation = true;
            back_ground_worker_.DoWork += backgroundWorker_DoWork;
            back_ground_worker_.ProgressChanged += Back_ground_worker__ProgressChanged;
            back_ground_worker_.RunWorkerCompleted += Back_ground_worker__RunWorkerCompleted;

            // Create and show the form on the UI thread
            uiContext.Post(_ =>
            {
                form_progress_ = new FormProgress(text_);
                form_progress_.Show();
            }, null);

            back_ground_worker_.RunWorkerAsync();
        }

        public void Close()
        {
            if (back_ground_worker_ != null) back_ground_worker_.CancelAsync();
        }

        public void Dispose()
        {
            Dispose(true);
            GC.SuppressFinalize(this);
        }

        protected virtual void Dispose(bool disposing)
        {
            if (!isDisposed)
            {
                if (disposing)
                {
                    if (back_ground_worker_ != null)
                    {
                        back_ground_worker_.Dispose();
                        back_ground_worker_ = null;
                    }
                    // Ensure form closed on UI thread
                    if (uiContext != null && form_progress_ != null)
                    {
                        uiContext.Post(_ =>
                        {
                            try { form_progress_.Close(); form_progress_.Dispose(); }
                            catch { }
                            form_progress_ = null;
                        }, null);
                    }
                }
                isDisposed = true;
            }
        }

        private void Back_ground_worker__ProgressChanged(object sender, ProgressChangedEventArgs e)
        {
            form_progress_?.ProgressInc();
        }

        private void Back_ground_worker__RunWorkerCompleted(object sender, RunWorkerCompletedEventArgs e)
        {
            // Close form on UI thread
            uiContext.Post(_ =>
            {
                try { form_progress_?.Close(); form_progress_?.Dispose(); }
                catch { }
                form_progress_ = null;
            }, null);
        }

        private void backgroundWorker_DoWork(object sender, DoWorkEventArgs e)
        {
            BackgroundWorker worker = sender as BackgroundWorker;
            while (!worker.CancellationPending)
            {
                Thread.Sleep(100);
                // Inform UI to increment
                worker.ReportProgress(0);
            }
            e.Cancel = true;
        }
    }
}