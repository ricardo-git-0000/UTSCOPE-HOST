using INTERP_Wrapper;
using System;
using System.Windows.Forms;

namespace UTGraph
{
    public partial class FormFiltering : Form
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		CGraph_Image image_ = null;

		#endregion Fields

		#region Properties

		#endregion Properties

		public FormFiltering(CGraph_Image image)
		{
			image_ = image;
			InitializeComponent();
			UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
		{
			Int32 kernel_x=0, kernel_y=0;

			checkBox_MeanFilter.Checked = INTERP.GetImageFilterMean(image_.IdInterpolator);
			checkBox_MedianFilter.Checked = INTERP.GetImageFilterMedian(image_.IdInterpolator);
			if (INTERP.GetImageFilterMeanKernel(ref kernel_x, ref kernel_y, image_.IdInterpolator) >= 0)
			{
				numericUpDown_KernelX_Mean.Value = kernel_x;
				numericUpDown_KernelY_Mean.Value = kernel_y;
			}
			if (INTERP.GetImageFilterMedianKernel(ref kernel_x, ref kernel_y, image_.IdInterpolator) >= 0)
			{
				numericUpDown_KernelX_Median.Value = kernel_x;
				numericUpDown_KernelY_Median.Value = kernel_y;
			}
			numericUpDown_KernelX_Mean.Enabled = checkBox_MeanFilter.Checked;
			numericUpDown_KernelY_Mean.Enabled = checkBox_MeanFilter.Checked;
			numericUpDown_KernelX_Median.Enabled = checkBox_MedianFilter.Checked;
			numericUpDown_KernelY_Median.Enabled = checkBox_MedianFilter.Checked;
			label_KernelMean.Text = String.Format("Kernel {0}x{1}", numericUpDown_KernelX_Mean.Value, numericUpDown_KernelY_Mean.Value);
			label_KernelMedian.Text = String.Format("Kernel {0}x{1}", numericUpDown_KernelX_Median.Value, numericUpDown_KernelY_Median.Value);
		}
        private void Set()
        {
            if (checkBox_MeanFilter.Checked) INTERP.EnableImageFilterMean(Convert.ToInt32(numericUpDown_KernelX_Mean.Value), Convert.ToInt32(numericUpDown_KernelY_Mean.Value), image_.IdInterpolator);
            else INTERP.DisableImageFilterMean(image_.IdInterpolator);

            if (checkBox_MedianFilter.Checked) INTERP.EnableImageFilterMedian(Convert.ToInt32(numericUpDown_KernelX_Median.Value), Convert.ToInt32(numericUpDown_KernelY_Median.Value), image_.IdInterpolator);
            else INTERP.DisableImageFilterMedian(image_.IdInterpolator);

			if (image_ != null) image_.CanvasSizeChanged();
        }


        #region Event Handlers

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Form_Shown(object sender, EventArgs e)
		{
			UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		#endregion Event Handlers

        private void checkBox_MeanFilter_CheckedChanged(object sender, EventArgs e)
		{
			numericUpDown_KernelX_Mean.Enabled = checkBox_MeanFilter.Checked;
			numericUpDown_KernelY_Mean.Enabled = checkBox_MeanFilter.Checked;
            Set();
        }

        private void checkBox_MedianFilter_CheckedChanged(object sender, EventArgs e)
		{
			numericUpDown_KernelX_Median.Enabled = checkBox_MedianFilter.Checked;
			numericUpDown_KernelY_Median.Enabled = checkBox_MedianFilter.Checked;
            Set();
        }

        private void numericUpDown_Mean_ValueChanged(object sender, EventArgs e)
		{
			label_KernelMean.Text = String.Format("Kernel {0}x{1}", numericUpDown_KernelX_Mean.Value, numericUpDown_KernelY_Mean.Value);
            Set();
        }

        private void numericUpDown_Median_ValueChanged(object sender, EventArgs e)
		{
			label_KernelMedian.Text = String.Format("Kernel {0}x{1}", numericUpDown_KernelX_Median.Value, numericUpDown_KernelY_Median.Value);
            Set();
        }

        private void numericUpDown_Mean_KeyUp(object sender, KeyEventArgs e)
        {
            if (e.KeyValue >= '0' || e.KeyValue <= '9' || e.KeyValue == 46 || e.KeyValue == 8)
            {
                numericUpDown_Mean_ValueChanged(sender, null);
            }
        }
        private void numericUpDown_Median_KeyUp(object sender, KeyEventArgs e)
        {
            if (e.KeyValue >= '0' || e.KeyValue <= '9' || e.KeyValue == 46 || e.KeyValue == 8)
            {
                numericUpDown_Median_ValueChanged(sender, null);
            }
        }
    }
}
