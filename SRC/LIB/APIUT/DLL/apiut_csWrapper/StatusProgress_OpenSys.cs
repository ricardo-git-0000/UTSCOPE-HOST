using System;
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

        #endregion

        #region Properties

        #endregion

        #region Members 

        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        public FormStatusProgress_OpenSys(int maximum_value)
        {
            InitializeComponent();
            progress_bar.Minimum = 0;
            progress_bar.Maximum = maximum_value;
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
        public void SetProgress(int value, string str)
        {
            if (value > progress_bar.Maximum) value = progress_bar.Maximum;
            if (value < progress_bar.Minimum) value = progress_bar.Minimum;
            progress_bar.Value = value;
            label_Progress.Text = str;
            Update();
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

		#endregion
	}
}
