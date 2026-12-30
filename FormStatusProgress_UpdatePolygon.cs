using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using UTGraph.TOOLS;

namespace WinGraph
{
	public partial class FormStatusProgress_UpdatePolygon : Form
	{
		#region Fields

		CustomProgressBar progress_bar_x_ = null;
		CustomProgressBar progress_bar_y_ = null;
		CustomProgressBar progress_bar_steps_ = null;

		#endregion

		#region Properties

		//public Int32 ProgressBar_Maximum { set => progress_bar_x_.Maximum = value; }
		//public Int32 ProgressBarX_Maximum { set => progress_bar_x_.Maximum = value; }
		//public Int32 ProgressBarY_Maximum { set => progress_bar_y_.Maximum = value; }
		//public Int32 ProgressBarSteps_Maximum { set => progress_bar_steps_.Maximum = value; }
		//public Int32 ProgressBar_Value { set => progress_bar_x_.Value = value; }
		//public Int32 ProgressBarX_Value { set => progress_bar_x_.Value = value; }
		//public Int32 ProgressBarY_Value { set => progress_bar_y_.Value = value; }
		//public Int32 ProgressBarSteps_Value { set => progress_bar_steps_.Value = value; }

		#endregion Properties

		public FormStatusProgress_UpdatePolygon()
		{
			InitializeComponent();
			progress_bar_x_ = new CustomProgressBar
			{
				Name = "progress_bar_x_",
				Location = new Point(5, 5),
				Width = 600,
				Height = 20,
				Step = 1,
				Minimum = 0,
				//Maximum = maximum_value_trigger,
			};
			this.Controls.Add(progress_bar_x_);

			progress_bar_y_ = new CustomProgressBar
			{
				Name = "progress_bar_y_",
				Location = new Point(progress_bar_x_.Left, progress_bar_x_.Bottom + 3),
				Width = progress_bar_x_.Width,
				Height = progress_bar_x_.Height,
				Step = 1,
				Minimum = 0,
				//Maximum = maximum_value_auxiliar,
			};
			this.Controls.Add(progress_bar_y_);

			progress_bar_steps_ = new CustomProgressBar
			{
				Name = "progress_bar_steps_",
				Location = new Point(progress_bar_x_.Left, progress_bar_x_.Bottom + 3),
				Width = progress_bar_x_.Width,
				Height = progress_bar_x_.Height,
				Step = 1,
				Minimum = 0,
				//Maximum = maximum_value_auxiliar,
			};
			this.Controls.Add(progress_bar_y_);

			label_Progress.Location = new Point(progress_bar_y_.Left, progress_bar_y_.Bottom + 3);
			button_Cancel.Top = progress_bar_x_.Top;
			button_Cancel.Left = progress_bar_y_.Right + 3;
			button_Cancel.Height = progress_bar_y_.Bottom - progress_bar_x_.Top;

			this.Height = label_Progress.Bottom + 45;
			this.Width = button_Cancel.Right + 25;
		}
		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		public void SetProgress(Int32 data, Int32 maximum)
		{
			if (progress_bar_x_ != null)
			{
				progress_bar_x_.Maximum = maximum;
				progress_bar_x_.Value = data;
				Update();
			}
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

		private void button_Cancel_Click(object sender, EventArgs e)
		{
			if (MessageBox.Show("Do you want to cancel the progress?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
			{
				this.Close();
			}
		}
	}
}
