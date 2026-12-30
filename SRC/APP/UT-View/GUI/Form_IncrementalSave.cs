using UTSCOPE_Wrapper;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace UTView.GUI
{
	public partial class FormIncrementalSave : Form
	{
		#region Fields

		private FormMain form_main_ = null;
		private String file_path_ = Directory.GetCurrentDirectory() + "\\";
		private String date_name_ = "20220601";
		String file_name_;
		String full_file_name_;
		Int32 index_ = 0;

		#endregion

		public FormIncrementalSave(FormMain form_main)
		{
			form_main_ = form_main;
			InitializeComponent();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Save()
		{
			String originalFileName, newFileName, newFile;
			Int32 idx = 2;

			UpdateFileName();
            originalFileName = Path.GetFileNameWithoutExtension(file_name_);
            newFile = file_path_ + Path.ChangeExtension(originalFileName, ".bin");
            while (File.Exists(newFile))
			{
                newFileName = originalFileName + String.Format("_{0}", idx);
                newFile = file_path_ + Path.ChangeExtension(newFileName, ".bin");
				idx++;
			}
			UTSCOPE.SaveFileAcquisition(newFile);			
			numericUpDown_IndexAcq.Value++;
			UpdateFileName();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateFileName()
		{
			if (textBox_Path.Text == "") textBox_Path.Text = Directory.GetCurrentDirectory();
			file_name_ = String.Format("{0}_{1}", numericUpDown_IndexAcq.Value.ToString(), textBox_FileName.Text);
			if (checkBox_Date.Checked) file_name_ = file_name_ + String.Format("_{0}", DateTime.Now.ToString("yyyyMMdd"));
			if (checkBox_Time.Checked) file_name_ = file_name_ + String.Format("_{0}", DateTime.Now.ToString("HHmmss"));
			textBox_FullFileName.Text = file_name_;
		}
		private void UpdateFileNameEvent(object sender, EventArgs e)
		{
			UpdateFileName();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void toolStripButton_SaveAcquisition_Click(object sender, EventArgs e)
		{
			Save();
		}
		private void FormIncrementalSave_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();

		}

		private void FormIncrementalSave_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		private void FormIncrementalSave_VisibleChanged(object sender, EventArgs e)
		{
			UpdateFileName();
		}


        private void textBox_Path_Click(object sender, EventArgs e)
        {
			folderBrowserDialog.Description = "Select the directory that you want to use for save explorations files.";
			if (folderBrowserDialog.ShowDialog() == DialogResult.OK) textBox_Path.Text = folderBrowserDialog.SelectedPath + "\\";
			UpdateFileName();
		}
    }
}
