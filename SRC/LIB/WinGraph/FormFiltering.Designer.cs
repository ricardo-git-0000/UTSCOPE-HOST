namespace UTGraph
{
	partial class FormFiltering
	{
		/// <summary>
		/// Required designer variable.
		/// </summary>
		private System.ComponentModel.IContainer components = null;

		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		protected override void Dispose(bool disposing)
		{
			if (disposing && (components != null))
			{
				components.Dispose();
			}
			base.Dispose(disposing);
		}

		#region Windows Form Designer generated code

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		private void InitializeComponent()
		{
            this.checkBox_MeanFilter = new System.Windows.Forms.CheckBox();
            this.numericUpDown_KernelX_Mean = new System.Windows.Forms.NumericUpDown();
            this.numericUpDown_KernelX_Median = new System.Windows.Forms.NumericUpDown();
            this.checkBox_MedianFilter = new System.Windows.Forms.CheckBox();
            this.label_KernelMean = new System.Windows.Forms.Label();
            this.label_KernelMedian = new System.Windows.Forms.Label();
            this.numericUpDown_KernelY_Median = new System.Windows.Forms.NumericUpDown();
            this.numericUpDown_KernelY_Mean = new System.Windows.Forms.NumericUpDown();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_KernelX_Mean)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_KernelX_Median)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_KernelY_Median)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_KernelY_Mean)).BeginInit();
            this.SuspendLayout();
            // 
            // checkBox_MeanFilter
            // 
            this.checkBox_MeanFilter.AutoSize = true;
            this.checkBox_MeanFilter.Location = new System.Drawing.Point(14, 15);
            this.checkBox_MeanFilter.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.checkBox_MeanFilter.Name = "checkBox_MeanFilter";
            this.checkBox_MeanFilter.Size = new System.Drawing.Size(163, 24);
            this.checkBox_MeanFilter.TabIndex = 0;
            this.checkBox_MeanFilter.Text = "Image Mean Filter";
            this.checkBox_MeanFilter.UseVisualStyleBackColor = true;
            this.checkBox_MeanFilter.CheckedChanged += new System.EventHandler(this.checkBox_MeanFilter_CheckedChanged);
            // 
            // numericUpDown_KernelX_Mean
            // 
            this.numericUpDown_KernelX_Mean.Location = new System.Drawing.Point(202, 14);
            this.numericUpDown_KernelX_Mean.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.numericUpDown_KernelX_Mean.Name = "numericUpDown_KernelX_Mean";
            this.numericUpDown_KernelX_Mean.Size = new System.Drawing.Size(53, 26);
            this.numericUpDown_KernelX_Mean.TabIndex = 1;
            this.numericUpDown_KernelX_Mean.ValueChanged += new System.EventHandler(this.numericUpDown_Mean_ValueChanged);
            this.numericUpDown_KernelX_Mean.KeyUp += new System.Windows.Forms.KeyEventHandler(this.numericUpDown_Mean_KeyUp);
            // 
            // numericUpDown_KernelX_Median
            // 
            this.numericUpDown_KernelX_Median.Location = new System.Drawing.Point(202, 48);
            this.numericUpDown_KernelX_Median.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.numericUpDown_KernelX_Median.Name = "numericUpDown_KernelX_Median";
            this.numericUpDown_KernelX_Median.Size = new System.Drawing.Size(53, 26);
            this.numericUpDown_KernelX_Median.TabIndex = 3;
            this.numericUpDown_KernelX_Median.ValueChanged += new System.EventHandler(this.numericUpDown_Median_ValueChanged);
            this.numericUpDown_KernelX_Median.KeyUp += new System.Windows.Forms.KeyEventHandler(this.numericUpDown_Median_KeyUp);
            // 
            // checkBox_MedianFilter
            // 
            this.checkBox_MedianFilter.AutoSize = true;
            this.checkBox_MedianFilter.Location = new System.Drawing.Point(14, 49);
            this.checkBox_MedianFilter.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.checkBox_MedianFilter.Name = "checkBox_MedianFilter";
            this.checkBox_MedianFilter.Size = new System.Drawing.Size(175, 24);
            this.checkBox_MedianFilter.TabIndex = 2;
            this.checkBox_MedianFilter.Text = "Image Median Filter";
            this.checkBox_MedianFilter.UseVisualStyleBackColor = true;
            this.checkBox_MedianFilter.CheckedChanged += new System.EventHandler(this.checkBox_MedianFilter_CheckedChanged);
            // 
            // label_KernelMean
            // 
            this.label_KernelMean.AutoSize = true;
            this.label_KernelMean.Location = new System.Drawing.Point(322, 16);
            this.label_KernelMean.Name = "label_KernelMean";
            this.label_KernelMean.Size = new System.Drawing.Size(51, 20);
            this.label_KernelMean.TabIndex = 5;
            this.label_KernelMean.Text = "label1";
            // 
            // label_KernelMedian
            // 
            this.label_KernelMedian.AutoSize = true;
            this.label_KernelMedian.Location = new System.Drawing.Point(322, 49);
            this.label_KernelMedian.Name = "label_KernelMedian";
            this.label_KernelMedian.Size = new System.Drawing.Size(51, 20);
            this.label_KernelMedian.TabIndex = 5;
            this.label_KernelMedian.Text = "label1";
            // 
            // numericUpDown_KernelY_Median
            // 
            this.numericUpDown_KernelY_Median.Location = new System.Drawing.Point(262, 48);
            this.numericUpDown_KernelY_Median.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.numericUpDown_KernelY_Median.Name = "numericUpDown_KernelY_Median";
            this.numericUpDown_KernelY_Median.Size = new System.Drawing.Size(53, 26);
            this.numericUpDown_KernelY_Median.TabIndex = 7;
            this.numericUpDown_KernelY_Median.ValueChanged += new System.EventHandler(this.numericUpDown_Median_ValueChanged);
            this.numericUpDown_KernelY_Median.KeyUp += new System.Windows.Forms.KeyEventHandler(this.numericUpDown_Median_KeyUp);
            // numericUpDown_KernelY_Mean;
            // 
            // 
            this.numericUpDown_KernelY_Mean.Location = new System.Drawing.Point(262, 14);
            this.numericUpDown_KernelY_Mean.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.numericUpDown_KernelY_Mean.Name = "numericUpDown_KernelY_Mean";
            this.numericUpDown_KernelY_Mean.Size = new System.Drawing.Size(53, 26);
            this.numericUpDown_KernelY_Mean.TabIndex = 6;
            this.numericUpDown_KernelY_Mean.ValueChanged += new System.EventHandler(this.numericUpDown_Mean_ValueChanged);
            this.numericUpDown_KernelY_Mean.KeyUp += new System.Windows.Forms.KeyEventHandler(this.numericUpDown_Mean_KeyUp);
            // 
            // FormFiltering
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(9F, 20F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(434, 86);
            this.Controls.Add(this.numericUpDown_KernelY_Median);
            this.Controls.Add(this.numericUpDown_KernelY_Mean);
            this.Controls.Add(this.label_KernelMedian);
            this.Controls.Add(this.label_KernelMean);
            this.Controls.Add(this.numericUpDown_KernelX_Median);
            this.Controls.Add(this.checkBox_MedianFilter);
            this.Controls.Add(this.numericUpDown_KernelX_Mean);
            this.Controls.Add(this.checkBox_MeanFilter);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
            this.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.Name = "FormFiltering";
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
            this.Text = "Image Filtering";
            this.TopMost = true;
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_KernelX_Mean)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_KernelX_Median)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_KernelY_Median)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_KernelY_Mean)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

		}

		#endregion

		private System.Windows.Forms.CheckBox checkBox_MeanFilter;
		private System.Windows.Forms.NumericUpDown numericUpDown_KernelX_Mean;
		private System.Windows.Forms.NumericUpDown numericUpDown_KernelX_Median;
		private System.Windows.Forms.CheckBox checkBox_MedianFilter;
		private System.Windows.Forms.Label label_KernelMean;
		private System.Windows.Forms.Label label_KernelMedian;
		private System.Windows.Forms.NumericUpDown numericUpDown_KernelY_Median;
		private System.Windows.Forms.NumericUpDown numericUpDown_KernelY_Mean;
	}
}