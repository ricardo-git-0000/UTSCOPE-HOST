namespace UTSCOPE_Wrapper
{
	partial class FormStatusProgress_OpenSys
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
			this.components = new System.ComponentModel.Container();
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormStatusProgress_OpenSys));
			this.button_Cancel = new System.Windows.Forms.Button();
			this.progress_bar = new System.Windows.Forms.ProgressBar();
			this.label_Progress = new System.Windows.Forms.Label();
			this.timer = new System.Windows.Forms.Timer(this.components);
			this.SuspendLayout();
			// 
			// button_Cancel
			// 
			this.button_Cancel.DialogResult = System.Windows.Forms.DialogResult.Cancel;
			this.button_Cancel.Location = new System.Drawing.Point(585, 45);
			this.button_Cancel.Margin = new System.Windows.Forms.Padding(4);
			this.button_Cancel.Name = "button_Cancel";
			this.button_Cancel.Size = new System.Drawing.Size(81, 28);
			this.button_Cancel.TabIndex = 3;
			this.button_Cancel.Text = "Cancel";
			this.button_Cancel.UseVisualStyleBackColor = true;
			this.button_Cancel.UseWaitCursor = true;
			this.button_Cancel.Visible = false;
			this.button_Cancel.Click += new System.EventHandler(this.Button_Cancel_Click);
			// 
			// progress_bar
			// 
			this.progress_bar.Location = new System.Drawing.Point(8, 13);
			this.progress_bar.Margin = new System.Windows.Forms.Padding(4);
			this.progress_bar.Name = "progress_bar";
			this.progress_bar.Size = new System.Drawing.Size(658, 28);
			this.progress_bar.Step = 100;
			this.progress_bar.Style = System.Windows.Forms.ProgressBarStyle.Continuous;
			this.progress_bar.TabIndex = 4;
			this.progress_bar.UseWaitCursor = true;
			// 
			// label_Progress
			// 
			this.label_Progress.AutoSize = true;
			this.label_Progress.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, ((System.Drawing.FontStyle)((System.Drawing.FontStyle.Bold | System.Drawing.FontStyle.Italic))), System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_Progress.Location = new System.Drawing.Point(4, 45);
			this.label_Progress.Name = "label_Progress";
			this.label_Progress.Size = new System.Drawing.Size(100, 20);
			this.label_Progress.TabIndex = 5;
			this.label_Progress.Text = "Progress...";
			this.label_Progress.UseWaitCursor = true;
			// 
			// timer
			// 
			this.timer.Enabled = true;
			this.timer.Tick += new System.EventHandler(this.timer_Tick);
			// 
			// FormStatusProgress_OpenSys
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.CancelButton = this.button_Cancel;
			this.ClientSize = new System.Drawing.Size(674, 70);
			this.ControlBox = false;
			this.Controls.Add(this.label_Progress);
			this.Controls.Add(this.progress_bar);
			this.Controls.Add(this.button_Cancel);
			this.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Margin = new System.Windows.Forms.Padding(4);
			this.MaximizeBox = false;
			this.MinimizeBox = false;
			this.Name = "FormStatusProgress_OpenSys";
			this.ShowIcon = false;
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
			this.Text = "Progress";
			this.TopMost = true;
			this.UseWaitCursor = true;
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.FormStatusProgress_OpenSys_FormClosed);
			this.ResumeLayout(false);
			this.PerformLayout();

		}

		#endregion
		private System.Windows.Forms.Button button_Cancel;
		private System.Windows.Forms.ProgressBar progress_bar;
		private System.Windows.Forms.Label label_Progress;
		private System.Windows.Forms.Timer timer;
	}
}