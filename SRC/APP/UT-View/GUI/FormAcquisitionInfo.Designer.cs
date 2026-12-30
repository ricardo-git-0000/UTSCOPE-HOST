
namespace UTView.GUI
{
	partial class FormAcquisitionInfo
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
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle1 = new System.Windows.Forms.DataGridViewCellStyle();
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle4 = new System.Windows.Forms.DataGridViewCellStyle();
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle6 = new System.Windows.Forms.DataGridViewCellStyle();
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle5 = new System.Windows.Forms.DataGridViewCellStyle();
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle2 = new System.Windows.Forms.DataGridViewCellStyle();
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle3 = new System.Windows.Forms.DataGridViewCellStyle();
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle7 = new System.Windows.Forms.DataGridViewCellStyle();
            System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle8 = new System.Windows.Forms.DataGridViewCellStyle();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormAcquisitionInfo));
            this.timer = new System.Windows.Forms.Timer(this.components);
            this.panel_SW = new System.Windows.Forms.Panel();
            this.dataGridView_SW = new System.Windows.Forms.DataGridView();
            this.textBox_SW = new System.Windows.Forms.TextBox();
            this.panel_HW = new System.Windows.Forms.Panel();
            this.dataGridView_HW = new System.Windows.Forms.DataGridView();
            this.textBox_HW = new System.Windows.Forms.TextBox();
            this.panel_TriggerError = new System.Windows.Forms.Panel();
            this.dataGridView_TriggerError = new System.Windows.Forms.DataGridView();
            this.textBox_TriggerError = new System.Windows.Forms.TextBox();
            this.dataGridViewTextBoxColumn1 = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.Description = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.Memory = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.dataGridViewTextBoxColumn2 = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.Value = new System.Windows.Forms.DataGridViewTextBoxColumn();
            this.panel_SW.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView_SW)).BeginInit();
            this.panel_HW.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView_HW)).BeginInit();
            this.panel_TriggerError.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView_TriggerError)).BeginInit();
            this.SuspendLayout();
            // 
            // timer
            // 
            this.timer.Tick += new System.EventHandler(this.timer_Tick);
            // 
            // panel_SW
            // 
            this.panel_SW.Controls.Add(this.dataGridView_SW);
            this.panel_SW.Controls.Add(this.textBox_SW);
            this.panel_SW.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel_SW.Location = new System.Drawing.Point(0, 0);
            this.panel_SW.Name = "panel_SW";
            this.panel_SW.Size = new System.Drawing.Size(523, 306);
            this.panel_SW.TabIndex = 23;
            // 
            // dataGridView_SW
            // 
            this.dataGridView_SW.AllowUserToAddRows = false;
            this.dataGridView_SW.AllowUserToDeleteRows = false;
            this.dataGridView_SW.AllowUserToResizeColumns = false;
            this.dataGridView_SW.AllowUserToResizeRows = false;
            this.dataGridView_SW.AutoSizeColumnsMode = System.Windows.Forms.DataGridViewAutoSizeColumnsMode.Fill;
            dataGridViewCellStyle1.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
            dataGridViewCellStyle1.BackColor = System.Drawing.SystemColors.Control;
            dataGridViewCellStyle1.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            dataGridViewCellStyle1.ForeColor = System.Drawing.SystemColors.WindowText;
            dataGridViewCellStyle1.SelectionBackColor = System.Drawing.SystemColors.Highlight;
            dataGridViewCellStyle1.SelectionForeColor = System.Drawing.SystemColors.HighlightText;
            dataGridViewCellStyle1.WrapMode = System.Windows.Forms.DataGridViewTriState.True;
            this.dataGridView_SW.ColumnHeadersDefaultCellStyle = dataGridViewCellStyle1;
            this.dataGridView_SW.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.AutoSize;
            this.dataGridView_SW.ColumnHeadersVisible = false;
            this.dataGridView_SW.Columns.AddRange(new System.Windows.Forms.DataGridViewColumn[] {
            this.Description,
            this.Memory});
            this.dataGridView_SW.Dock = System.Windows.Forms.DockStyle.Fill;
            this.dataGridView_SW.Enabled = false;
            this.dataGridView_SW.Location = new System.Drawing.Point(0, 30);
            this.dataGridView_SW.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.dataGridView_SW.Name = "dataGridView_SW";
            this.dataGridView_SW.ReadOnly = true;
            this.dataGridView_SW.RowHeadersVisible = false;
            this.dataGridView_SW.RowHeadersWidth = 25;
            this.dataGridView_SW.RowTemplate.Height = 24;
            this.dataGridView_SW.Size = new System.Drawing.Size(523, 276);
            this.dataGridView_SW.TabIndex = 25;
            // 
            // textBox_SW
            // 
            this.textBox_SW.BackColor = System.Drawing.SystemColors.InactiveCaption;
            this.textBox_SW.Dock = System.Windows.Forms.DockStyle.Top;
            this.textBox_SW.Enabled = false;
            this.textBox_SW.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_SW.Location = new System.Drawing.Point(0, 0);
            this.textBox_SW.Name = "textBox_SW";
            this.textBox_SW.ReadOnly = true;
            this.textBox_SW.Size = new System.Drawing.Size(523, 30);
            this.textBox_SW.TabIndex = 24;
            this.textBox_SW.Text = "Software";
            this.textBox_SW.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // panel_HW
            // 
            this.panel_HW.Controls.Add(this.dataGridView_HW);
            this.panel_HW.Controls.Add(this.textBox_HW);
            this.panel_HW.Dock = System.Windows.Forms.DockStyle.Bottom;
            this.panel_HW.Location = new System.Drawing.Point(0, 546);
            this.panel_HW.Name = "panel_HW";
            this.panel_HW.Size = new System.Drawing.Size(523, 149);
            this.panel_HW.TabIndex = 30;
            // 
            // dataGridView_HW
            // 
            this.dataGridView_HW.AllowUserToAddRows = false;
            this.dataGridView_HW.AllowUserToDeleteRows = false;
            this.dataGridView_HW.AllowUserToResizeColumns = false;
            this.dataGridView_HW.AllowUserToResizeRows = false;
            this.dataGridView_HW.AutoSizeColumnsMode = System.Windows.Forms.DataGridViewAutoSizeColumnsMode.Fill;
            dataGridViewCellStyle4.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
            dataGridViewCellStyle4.BackColor = System.Drawing.SystemColors.Control;
            dataGridViewCellStyle4.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            dataGridViewCellStyle4.ForeColor = System.Drawing.SystemColors.WindowText;
            dataGridViewCellStyle4.SelectionBackColor = System.Drawing.SystemColors.Highlight;
            dataGridViewCellStyle4.SelectionForeColor = System.Drawing.SystemColors.HighlightText;
            dataGridViewCellStyle4.WrapMode = System.Windows.Forms.DataGridViewTriState.True;
            this.dataGridView_HW.ColumnHeadersDefaultCellStyle = dataGridViewCellStyle4;
            this.dataGridView_HW.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.AutoSize;
            this.dataGridView_HW.Columns.AddRange(new System.Windows.Forms.DataGridViewColumn[] {
            this.dataGridViewTextBoxColumn1});
            this.dataGridView_HW.Dock = System.Windows.Forms.DockStyle.Fill;
            this.dataGridView_HW.Enabled = false;
            this.dataGridView_HW.Location = new System.Drawing.Point(0, 30);
            this.dataGridView_HW.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.dataGridView_HW.Name = "dataGridView_HW";
            this.dataGridView_HW.ReadOnly = true;
            this.dataGridView_HW.RowHeadersVisible = false;
            this.dataGridView_HW.RowHeadersWidth = 25;
            this.dataGridView_HW.RowTemplate.Height = 24;
            this.dataGridView_HW.Size = new System.Drawing.Size(523, 119);
            this.dataGridView_HW.TabIndex = 25;
            // 
            // textBox_HW
            // 
            this.textBox_HW.BackColor = System.Drawing.SystemColors.InactiveCaption;
            this.textBox_HW.Dock = System.Windows.Forms.DockStyle.Top;
            this.textBox_HW.Enabled = false;
            this.textBox_HW.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_HW.Location = new System.Drawing.Point(0, 0);
            this.textBox_HW.Name = "textBox_HW";
            this.textBox_HW.ReadOnly = true;
            this.textBox_HW.Size = new System.Drawing.Size(523, 30);
            this.textBox_HW.TabIndex = 24;
            this.textBox_HW.Text = "Hardware";
            this.textBox_HW.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // panel_TriggerError
            // 
            this.panel_TriggerError.Controls.Add(this.dataGridView_TriggerError);
            this.panel_TriggerError.Controls.Add(this.textBox_TriggerError);
            this.panel_TriggerError.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel_TriggerError.Location = new System.Drawing.Point(0, 306);
            this.panel_TriggerError.Name = "panel_TriggerError";
            this.panel_TriggerError.Size = new System.Drawing.Size(523, 240);
            this.panel_TriggerError.TabIndex = 31;
            // 
            // dataGridView_TriggerError
            // 
            this.dataGridView_TriggerError.AllowUserToAddRows = false;
            this.dataGridView_TriggerError.AllowUserToDeleteRows = false;
            this.dataGridView_TriggerError.AllowUserToResizeColumns = false;
            this.dataGridView_TriggerError.AllowUserToResizeRows = false;
            this.dataGridView_TriggerError.AutoSizeColumnsMode = System.Windows.Forms.DataGridViewAutoSizeColumnsMode.Fill;
            dataGridViewCellStyle6.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
            dataGridViewCellStyle6.BackColor = System.Drawing.SystemColors.Control;
            dataGridViewCellStyle6.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            dataGridViewCellStyle6.ForeColor = System.Drawing.SystemColors.WindowText;
            dataGridViewCellStyle6.SelectionBackColor = System.Drawing.SystemColors.Highlight;
            dataGridViewCellStyle6.SelectionForeColor = System.Drawing.SystemColors.HighlightText;
            dataGridViewCellStyle6.WrapMode = System.Windows.Forms.DataGridViewTriState.True;
            this.dataGridView_TriggerError.ColumnHeadersDefaultCellStyle = dataGridViewCellStyle6;
            this.dataGridView_TriggerError.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.AutoSize;
            this.dataGridView_TriggerError.ColumnHeadersVisible = false;
            this.dataGridView_TriggerError.Columns.AddRange(new System.Windows.Forms.DataGridViewColumn[] {
            this.dataGridViewTextBoxColumn2,
            this.Value});
            this.dataGridView_TriggerError.Dock = System.Windows.Forms.DockStyle.Fill;
            this.dataGridView_TriggerError.Enabled = false;
            this.dataGridView_TriggerError.Location = new System.Drawing.Point(0, 30);
            this.dataGridView_TriggerError.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.dataGridView_TriggerError.Name = "dataGridView_TriggerError";
            this.dataGridView_TriggerError.ReadOnly = true;
            this.dataGridView_TriggerError.RowHeadersVisible = false;
            this.dataGridView_TriggerError.RowHeadersWidth = 25;
            this.dataGridView_TriggerError.RowTemplate.Height = 24;
            this.dataGridView_TriggerError.Size = new System.Drawing.Size(523, 210);
            this.dataGridView_TriggerError.TabIndex = 25;
            // 
            // textBox_TriggerError
            // 
            this.textBox_TriggerError.BackColor = System.Drawing.SystemColors.InactiveCaption;
            this.textBox_TriggerError.Dock = System.Windows.Forms.DockStyle.Top;
            this.textBox_TriggerError.Enabled = false;
            this.textBox_TriggerError.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_TriggerError.Location = new System.Drawing.Point(0, 0);
            this.textBox_TriggerError.Name = "textBox_TriggerError";
            this.textBox_TriggerError.ReadOnly = true;
            this.textBox_TriggerError.Size = new System.Drawing.Size(523, 30);
            this.textBox_TriggerError.TabIndex = 24;
            this.textBox_TriggerError.Text = "Trigger Error";
            this.textBox_TriggerError.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // dataGridViewTextBoxColumn1
            // 
            this.dataGridViewTextBoxColumn1.AutoSizeMode = System.Windows.Forms.DataGridViewAutoSizeColumnMode.None;
            dataGridViewCellStyle5.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
            this.dataGridViewTextBoxColumn1.DefaultCellStyle = dataGridViewCellStyle5;
            this.dataGridViewTextBoxColumn1.FillWeight = 79.54546F;
            this.dataGridViewTextBoxColumn1.HeaderText = "";
            this.dataGridViewTextBoxColumn1.MinimumWidth = 6;
            this.dataGridViewTextBoxColumn1.Name = "dataGridViewTextBoxColumn1";
            this.dataGridViewTextBoxColumn1.ReadOnly = true;
            this.dataGridViewTextBoxColumn1.Resizable = System.Windows.Forms.DataGridViewTriState.False;
            this.dataGridViewTextBoxColumn1.Width = 250;
            // 
            // Description
            // 
            this.Description.AutoSizeMode = System.Windows.Forms.DataGridViewAutoSizeColumnMode.None;
            dataGridViewCellStyle2.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleLeft;
            this.Description.DefaultCellStyle = dataGridViewCellStyle2;
            this.Description.FillWeight = 79.54546F;
            this.Description.HeaderText = "Description";
            this.Description.MinimumWidth = 6;
            this.Description.Name = "Description";
            this.Description.ReadOnly = true;
            this.Description.Resizable = System.Windows.Forms.DataGridViewTriState.False;
            this.Description.Width = 150;
            // 
            // Memory
            // 
            dataGridViewCellStyle3.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleLeft;
            this.Memory.DefaultCellStyle = dataGridViewCellStyle3;
            this.Memory.FillWeight = 60.45455F;
            this.Memory.HeaderText = "Memory";
            this.Memory.MinimumWidth = 6;
            this.Memory.Name = "Memory";
            this.Memory.ReadOnly = true;
            // 
            // dataGridViewTextBoxColumn2
            // 
            this.dataGridViewTextBoxColumn2.AutoSizeMode = System.Windows.Forms.DataGridViewAutoSizeColumnMode.None;
            dataGridViewCellStyle7.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleLeft;
            this.dataGridViewTextBoxColumn2.DefaultCellStyle = dataGridViewCellStyle7;
            this.dataGridViewTextBoxColumn2.FillWeight = 79.54546F;
            this.dataGridViewTextBoxColumn2.HeaderText = "Description";
            this.dataGridViewTextBoxColumn2.MinimumWidth = 6;
            this.dataGridViewTextBoxColumn2.Name = "dataGridViewTextBoxColumn2";
            this.dataGridViewTextBoxColumn2.ReadOnly = true;
            this.dataGridViewTextBoxColumn2.Resizable = System.Windows.Forms.DataGridViewTriState.False;
            this.dataGridViewTextBoxColumn2.Width = 150;
            // 
            // Value
            // 
            dataGridViewCellStyle8.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleLeft;
            this.Value.DefaultCellStyle = dataGridViewCellStyle8;
            this.Value.FillWeight = 60.45455F;
            this.Value.HeaderText = "Value";
            this.Value.MinimumWidth = 6;
            this.Value.Name = "Value";
            this.Value.ReadOnly = true;
            // 
            // FormAcquisitionInfo
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(9F, 20F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(523, 695);
            this.Controls.Add(this.panel_TriggerError);
            this.Controls.Add(this.panel_HW);
            this.Controls.Add(this.panel_SW);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.SizableToolWindow;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.Name = "FormAcquisitionInfo";
            this.Text = "Acquisition Info";
            this.TopMost = true;
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form_FormClosing);
            this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_FormClosed);
            this.VisibleChanged += new System.EventHandler(this.FormStatistics_VisibleChanged);
            this.panel_SW.ResumeLayout(false);
            this.panel_SW.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView_SW)).EndInit();
            this.panel_HW.ResumeLayout(false);
            this.panel_HW.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView_HW)).EndInit();
            this.panel_TriggerError.ResumeLayout(false);
            this.panel_TriggerError.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.dataGridView_TriggerError)).EndInit();
            this.ResumeLayout(false);

		}

		#endregion
		private System.Windows.Forms.Timer timer;
        private System.Windows.Forms.Panel panel_SW;
        private System.Windows.Forms.DataGridView dataGridView_SW;
        private System.Windows.Forms.TextBox textBox_SW;
        private System.Windows.Forms.Panel panel_HW;
        private System.Windows.Forms.DataGridView dataGridView_HW;
        private System.Windows.Forms.TextBox textBox_HW;
        private System.Windows.Forms.Panel panel_TriggerError;
        private System.Windows.Forms.DataGridView dataGridView_TriggerError;
        private System.Windows.Forms.TextBox textBox_TriggerError;
        private System.Windows.Forms.DataGridViewTextBoxColumn dataGridViewTextBoxColumn1;
        private System.Windows.Forms.DataGridViewTextBoxColumn Description;
        private System.Windows.Forms.DataGridViewTextBoxColumn Memory;
        private System.Windows.Forms.DataGridViewTextBoxColumn dataGridViewTextBoxColumn2;
        private System.Windows.Forms.DataGridViewTextBoxColumn Value;
    }
}