using System;
using System.Windows.Forms;

namespace STLIBWrapper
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

    public partial class Form_StatusProgress : Form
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
        public Form_StatusProgress(int maximum_value)
        {
            InitializeComponent();
            progress_bar.Minimum = 0;
            progress_bar.Maximum = maximum_value;
        }
        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        private void button_Cancel_Click(object sender, EventArgs e)
        {
            if (MessageBox.Show("Do you want to cancel the progress?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
            {
                this.Close();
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

        #endregion
    }
}
