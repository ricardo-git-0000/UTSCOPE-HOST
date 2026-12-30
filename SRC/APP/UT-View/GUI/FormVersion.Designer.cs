namespace UTView.GUI
{
	partial class FormVersion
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
			System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle1 = new System.Windows.Forms.DataGridViewCellStyle();
			System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle2 = new System.Windows.Forms.DataGridViewCellStyle();
			System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle3 = new System.Windows.Forms.DataGridViewCellStyle();
			System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle4 = new System.Windows.Forms.DataGridViewCellStyle();
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormVersion));
			this.panel1 = new System.Windows.Forms.Panel();
			this.label_Description = new System.Windows.Forms.Label();
			this.dataGridView = new System.Windows.Forms.DataGridView();
			this.Row_Module = new System.Windows.Forms.DataGridViewTextBoxColumn();
			this.Row_Version = new System.Windows.Forms.DataGridViewTextBoxColumn();
			this.Row_File = new System.Windows.Forms.DataGridViewTextBoxColumn();
			this.panel1.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.dataGridView)).BeginInit();
			this.SuspendLayout();
			// 
			// panel1
			// 
			this.panel1.Controls.Add(this.label_Description);
			this.panel1.Dock = System.Windows.Forms.DockStyle.Top;
			this.panel1.Location = new System.Drawing.Point(0, 0);
			this.panel1.Name = "panel1";
			this.panel1.Size = new System.Drawing.Size(712, 36);
			this.panel1.TabIndex = 23;
			// 
			// label_Description
			// 
			this.label_Description.AutoSize = true;
			this.label_Description.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_Description.Location = new System.Drawing.Point(269, 9);
			this.label_Description.Name = "label_Description";
			this.label_Description.Size = new System.Drawing.Size(262, 20);
			this.label_Description.TabIndex = 10;
			this.label_Description.Text = "UT-View v1.0.0.1 (01/08/2019)";
			// 
			// dataGridView
			// 
			this.dataGridView.AllowUserToAddRows = false;
			this.dataGridView.AllowUserToDeleteRows = false;
			this.dataGridView.AllowUserToResizeColumns = false;
			this.dataGridView.AllowUserToResizeRows = false;
			this.dataGridView.AutoSizeColumnsMode = System.Windows.Forms.DataGridViewAutoSizeColumnsMode.Fill;
			this.dataGridView.AutoSizeRowsMode = System.Windows.Forms.DataGridViewAutoSizeRowsMode.AllCells;
			this.dataGridView.BorderStyle = System.Windows.Forms.BorderStyle.None;
			dataGridViewCellStyle1.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
			dataGridViewCellStyle1.BackColor = System.Drawing.SystemColors.Control;
			dataGridViewCellStyle1.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			dataGridViewCellStyle1.ForeColor = System.Drawing.SystemColors.WindowText;
			dataGridViewCellStyle1.SelectionBackColor = System.Drawing.SystemColors.Highlight;
			dataGridViewCellStyle1.SelectionForeColor = System.Drawing.SystemColors.HighlightText;
			dataGridViewCellStyle1.WrapMode = System.Windows.Forms.DataGridViewTriState.True;
			this.dataGridView.ColumnHeadersDefaultCellStyle = dataGridViewCellStyle1;
			this.dataGridView.ColumnHeadersHeight = 30;
			this.dataGridView.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.DisableResizing;
			this.dataGridView.Columns.AddRange(new System.Windows.Forms.DataGridViewColumn[] {
            this.Row_Module,
            this.Row_Version,
            this.Row_File});
			this.dataGridView.Dock = System.Windows.Forms.DockStyle.Top;
			this.dataGridView.Enabled = false;
			this.dataGridView.EnableHeadersVisualStyles = false;
			this.dataGridView.Location = new System.Drawing.Point(0, 36);
			this.dataGridView.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.dataGridView.MultiSelect = false;
			this.dataGridView.Name = "dataGridView";
			this.dataGridView.ReadOnly = true;
			this.dataGridView.RightToLeft = System.Windows.Forms.RightToLeft.No;
			this.dataGridView.RowHeadersVisible = false;
			this.dataGridView.RowHeadersWidth = 25;
			this.dataGridView.RowHeadersWidthSizeMode = System.Windows.Forms.DataGridViewRowHeadersWidthSizeMode.DisableResizing;
			this.dataGridView.RowTemplate.Height = 24;
			this.dataGridView.Size = new System.Drawing.Size(712, 157);
			this.dataGridView.TabIndex = 24;
			this.dataGridView.TabStop = false;
			this.dataGridView.UseWaitCursor = true;
			// 
			// Row_Module
			// 
			dataGridViewCellStyle2.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
			this.Row_Module.DefaultCellStyle = dataGridViewCellStyle2;
			this.Row_Module.FillWeight = 19.01113F;
			this.Row_Module.HeaderText = "Module";
			this.Row_Module.MinimumWidth = 60;
			this.Row_Module.Name = "Row_Module";
			this.Row_Module.ReadOnly = true;
			this.Row_Module.SortMode = System.Windows.Forms.DataGridViewColumnSortMode.NotSortable;
			// 
			// Row_Version
			// 
			dataGridViewCellStyle3.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
			this.Row_Version.DefaultCellStyle = dataGridViewCellStyle3;
			this.Row_Version.FillWeight = 20.12011F;
			this.Row_Version.HeaderText = "Version";
			this.Row_Version.MinimumWidth = 60;
			this.Row_Version.Name = "Row_Version";
			this.Row_Version.ReadOnly = true;
			this.Row_Version.SortMode = System.Windows.Forms.DataGridViewColumnSortMode.NotSortable;
			// 
			// Row_File
			// 
			dataGridViewCellStyle4.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
			this.Row_File.DefaultCellStyle = dataGridViewCellStyle4;
			this.Row_File.FillWeight = 20.12011F;
			this.Row_File.HeaderText = "File";
			this.Row_File.MinimumWidth = 60;
			this.Row_File.Name = "Row_File";
			this.Row_File.ReadOnly = true;
			this.Row_File.SortMode = System.Windows.Forms.DataGridViewColumnSortMode.NotSortable;
			// 
			// FormVersion
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(712, 406);
			this.Controls.Add(this.dataGridView);
			this.Controls.Add(this.panel1);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Name = "FormVersion";
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
			this.Text = "Version";
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.FormVersion_FormClosing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.FormVersion_FormClosed);
			this.Shown += new System.EventHandler(this.Form_Version_Shown);
			this.Resize += new System.EventHandler(this.FormVersion_Resize);
			this.panel1.ResumeLayout(false);
			this.panel1.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.dataGridView)).EndInit();
			this.ResumeLayout(false);

		}

		#endregion

		private System.Windows.Forms.Panel panel1;
		private System.Windows.Forms.Label label_Description;
		private System.Windows.Forms.DataGridView dataGridView;
		private System.Windows.Forms.DataGridViewTextBoxColumn Row_Module;
		private System.Windows.Forms.DataGridViewTextBoxColumn Row_Version;
		private System.Windows.Forms.DataGridViewTextBoxColumn Row_File;
	}
}