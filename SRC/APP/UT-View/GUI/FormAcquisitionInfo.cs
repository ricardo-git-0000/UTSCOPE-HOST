using System;
using System.Drawing;
using System.Windows.Forms;
using UTSCOPE_Wrapper;
using UTView.TOOLS;

namespace UTView.GUI
{
    public partial class FormAcquisitionInfo : Form
	{
        #region Fields

        private Int32 width_;
        private FormMain form_main_ = null;
        private bool trigger_error_enabled_ = true;

        #endregion Fields

        public FormAcquisitionInfo(FormMain form_main)
		{
            Int32 h , w, data;

            form_main_ = form_main;

            InitializeComponent();

            if (form_main_ != null && form_main_.XMLAPP != null)
            {
                if (form_main_.XMLAPP.Get_ViewConfig(Constants.view_TRIGGER_ERRORS, out data)) trigger_error_enabled_ = data == 1;
            }

            if (dataGridView_SW.Columns.Count > 0)
            {
                dataGridView_SW.Columns[0].AutoSizeMode = DataGridViewAutoSizeColumnMode.None;
                dataGridView_SW.Columns[0].Width = 150;
            }
            dataGridView_SW.Rows.Clear();
			dataGridView_SW.Rows.Add("Buffer Ethernet", "0 MB");
			dataGridView_SW.Rows.Add("Buffer Frames", "0 MB");
			dataGridView_SW.Rows.Add("Buffer Acquisitions", "0 MB");
			dataGridView_SW.Rows.Add("Buffer Scan Acquisitions", "0 MB");

            h = w = 0;
            foreach (DataGridViewRow row in dataGridView_SW.Rows)
            {
                h += row.Height;
            }
            if (dataGridView_SW.ColumnHeadersVisible) h += dataGridView_SW.ColumnHeadersHeight;
            h += textBox_SW.Height;
            foreach (DataGridViewColumn col in dataGridView_SW.Columns)
            {
                w += col.Width;
            }
            w += dataGridView_SW.RowHeadersWidth;
            panel_SW.Height = h + 5;
            Width = Width < w ? w : Width;

            panel_TriggerError.Visible = trigger_error_enabled_; 
            if (trigger_error_enabled_)
            {
                if (dataGridView_TriggerError.Columns.Count > 0)
                {
                    dataGridView_TriggerError.Columns[0].AutoSizeMode = DataGridViewAutoSizeColumnMode.None;
                    dataGridView_TriggerError.Columns[0].Width = 150;
                }
                dataGridView_TriggerError.Rows.Clear();
                dataGridView_TriggerError.Rows.Add("Trigger Error PRF Counter", "0");
                dataGridView_TriggerError.Rows.Add("Trigger Error Process Counter", "0");
                dataGridView_TriggerError.Rows.Add("Trigger No Memory Counter", "0");
                h = w = 0;
                foreach (DataGridViewRow row in dataGridView_TriggerError.Rows)
                {
                    h += row.Height;
                }
                if (dataGridView_TriggerError.ColumnHeadersVisible) h += dataGridView_TriggerError.ColumnHeadersHeight;
                h += textBox_TriggerError.Height;
                foreach (DataGridViewColumn col in dataGridView_TriggerError.Columns)
                {
                    w += col.Width;
                }
                w += dataGridView_TriggerError.RowHeadersWidth;
            }            

            Height = panel_SW.Height + h + 5;
            width_ = Width = Width < w ? w : Width;
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void Create_HW()
        {
            Int32 h, w, i, n_vch =UTSCOPE.GetVirtualChannelsNumber();

            dataGridView_HW.Columns.Clear();
            dataGridView_HW.Columns.Add("Column", "");
            dataGridView_HW.Columns[dataGridView_HW.Columns.Count - 1].AutoSizeMode = DataGridViewAutoSizeColumnMode.None;
            dataGridView_HW.Columns[dataGridView_HW.Columns.Count - 1].Width = 150;
            for (i = 0; i < n_vch; i++)
            {
                dataGridView_HW.Columns.Add("Column", String.Format("VCH {0}", i));
                dataGridView_HW.Columns[dataGridView_HW.Columns.Count - 1].DefaultCellStyle.Alignment = DataGridViewContentAlignment.MiddleCenter;
            }

            dataGridView_HW.Rows.Clear();
            dataGridView_HW.Rows.Add("Time Stamp");
            dataGridView_HW.Rows.Add("Acquisition Counter");
            dataGridView_HW.Rows.Add("Trigger Counter");
            dataGridView_HW.Rows.Add("Encoder 0 Value");
            dataGridView_HW.Rows.Add("Encoder 0 Index");
            dataGridView_HW.Rows.Add("Encoder 1 Value");
            dataGridView_HW.Rows.Add("Encoder 1 Index");
            dataGridView_HW.Rows.Add("HW Free Memory");
            dataGridView_HW.Rows.Add("User Tag");
            if (trigger_error_enabled_)
            {
                dataGridView_HW.Rows.Add("Trigger Error (PRF)");
                dataGridView_HW.Rows.Add("Trigger Error (No Process)");
                dataGridView_HW.Rows.Add("Trigger Error (No Memory)");
            }

            h = 0;
            foreach (DataGridViewRow row in dataGridView_HW.Rows)
            {
                h += row.Height;
            }
            if (dataGridView_HW.ColumnHeadersVisible) h += dataGridView_HW.ColumnHeadersHeight;
            h += textBox_HW.Height;
            panel_HW.Height = h + 5;

            h = 0;
            foreach (DataGridViewRow row in dataGridView_TriggerError.Rows)
            {
                h += row.Height;
            }
            if (dataGridView_TriggerError.ColumnHeadersVisible) h += dataGridView_TriggerError.ColumnHeadersHeight;
            if (trigger_error_enabled_) h += textBox_TriggerError.Height;
            w = (dataGridView_HW.Columns.Count - 1) * 100 + 150;

            Width = width_ < w ? w : width_;
            Height = panel_SW.Height + panel_HW.Height + h + 5 + this.Height - this.ClientRectangle.Height;
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void Update_HW()
		{
            UInt16 error;
            Int32 i, n_vch = UTSCOPE.GetVirtualChannelsNumber();

            for (i = 0; i < n_vch; i++)
            {
                if (i + 1 < dataGridView_HW.Columns.Count)
                {
                    dataGridView_HW.Rows[0].Cells[i + 1].Value = String.Format("{0:0.00000} s", (float)UTSCOPE.GetBufferTimeStampLast(i) / (float)100000);
                    dataGridView_HW.Rows[1].Cells[i + 1].Value = String.Format("{0:D}", UTSCOPE.GetBufferAcqCounterLast(i));
                    dataGridView_HW.Rows[2].Cells[i + 1].Value = String.Format("{0:D}", UTSCOPE.GetBufferTrgCounterLast(i));
                    dataGridView_HW.Rows[3].Cells[i + 1].Value = String.Format("{0:D}", UTSCOPE.GetBufferEncoderValueLast(0,i));
                    dataGridView_HW.Rows[4].Cells[i + 1].Value = String.Format("{0:D}", UTSCOPE.GetBufferEncoderIndexLast(0, i));
                    dataGridView_HW.Rows[5].Cells[i + 1].Value = String.Format("{0:D}", UTSCOPE.GetBufferEncoderValueLast(1, i));
                    dataGridView_HW.Rows[6].Cells[i + 1].Value = String.Format("{0:D}", UTSCOPE.GetBufferEncoderIndexLast(1, i));
                    dataGridView_HW.Rows[7].Cells[i + 1].Value = String.Format("{0} KB", (float)UTSCOPE.GetBufferHWFreeMemoryLast(i));
                    dataGridView_HW.Rows[8].Cells[i + 1].Value = String.Format("{0}", (float)UTSCOPE.GetBufferUserTagLast(i));
                    if (trigger_error_enabled_)
                    {
                        error = UTSCOPE.GetBufferTriggerErrorLast(i);
                        dataGridView_HW.Rows[8].Cells[i + 1].Value = String.Format("{0}", (error & 0x0001) == 0x0001 ? 1 : 0);
                        dataGridView_HW.Rows[9].Cells[i + 1].Value = String.Format("{0}", (error & 0x0002) == 0x0002 ? 1 : 0);
                        dataGridView_HW.Rows[10].Cells[i + 1].Value = String.Format("{0}", (error & 0x0004) == 0x0004 ? 1 : 0);

                    }
                }
            }
            if (trigger_error_enabled_)
            {
                dataGridView_TriggerError.Rows[0].Cells["Value"].Value = String.Format("{0}", (float)UTSCOPE.GetTriggerErrorPRFCounter());
                dataGridView_TriggerError.Rows[1].Cells["Value"].Value = String.Format("{0}", (float)UTSCOPE.GetTriggerErrorNoArmedCounter());
                dataGridView_TriggerError.Rows[2].Cells["Value"].Value = String.Format("{0}", (float)UTSCOPE.GetTriggerErrorNoMemoryCounter());
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void UpdateValue()
        {
            if (trigger_error_enabled_)
            {
                dataGridView_TriggerError.Rows[0].Cells["Value"].Value = String.Format("{0}", (float)UTSCOPE.GetTriggerErrorPRFCounter());
                dataGridView_TriggerError.Rows[1].Cells["Value"].Value = String.Format("{0}", (float)UTSCOPE.GetTriggerErrorNoArmedCounter());
                dataGridView_TriggerError.Rows[2].Cells["Value"].Value = String.Format("{0}", (float)UTSCOPE.GetTriggerErrorNoMemoryCounter());
            }
            Update_SW();
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void UpdateValue(UInt32 index_trg, UInt32 index_aux, Int32 id_vch)
        {
            UInt16 error;
            bool error_flag;
            Int32 idx;

            if (id_vch + 1 < dataGridView_HW.Columns.Count)
            {
                if (UTSCOPE.GetBufferDataLost(index_trg, index_aux, id_vch))
                {
                    idx = 0;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0:0.00000} s", (float)UTSCOPE.GetBufferTimeStamp(index_trg, index_aux, id_vch) / (float)100000);
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0}", (float)UTSCOPE.GetBufferAcqCounter(index_trg, index_aux, id_vch));
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0}", (float)UTSCOPE.GetBufferTrgCounter(index_trg, index_aux, id_vch));
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0:D}", UTSCOPE.GetBufferEncoderValue(index_trg, index_aux, 0, id_vch));
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0}", (float)UTSCOPE.GetBufferEncoderIndex(index_trg, index_aux, 0, id_vch));
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0}", (float)UTSCOPE.GetBufferEncoderValue(index_trg, index_aux, 1, id_vch));
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0}", (float)UTSCOPE.GetBufferEncoderIndex(index_trg, index_aux, 1, id_vch));
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0} KB", (float)UTSCOPE.GetBufferHWFreeMemory(index_trg, index_aux, id_vch));
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0}", (float)UTSCOPE.GetBufferUserTag(index_trg, index_aux, id_vch));
                    idx++;

                    if (trigger_error_enabled_)
                    {
                        error = UTSCOPE.GetBufferTriggerError(index_trg, index_aux, id_vch);
                        error_flag = (error & 0x0001) == 0x0001;
                        if (error_flag) dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                        else dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Green;
                        dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0}", error_flag ? 1 : 0);
                        idx++;

                        error_flag = (error & 0x0002) == 0x0002;
                        if (error_flag) dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                        else dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Green;
                        dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0}", error_flag ? 1 : 0);
                        idx++;

                        error_flag = (error & 0x0004) == 0x0004;
                        if (error_flag) dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                        else dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Green;
                        dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = String.Format("{0}", error_flag ? 1 : 0);
                    }
                }
                else if (trigger_error_enabled_)
                {
                    idx = 0;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                    idx++;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Style.ForeColor = Color.Red;
                    dataGridView_HW.Rows[idx].Cells[id_vch + 1].Value = "-";
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void Update_SW()
        {
            UInt32 size_mem, counter;
            String str;

            size_mem = UTSCOPE.GetMemoryUsed_BufferDifraScope();
            if (size_mem > 1048576)
                str = String.Format("{0:0.##} MBytes", (float)size_mem / 1048576);
            else if (size_mem > 1024)
                str = String.Format("{0:0.##} KBytes", (float)size_mem / 1024);
            else
                str = String.Format("{0} Bytes", (float)size_mem);
            dataGridView_SW.Rows[0].Cells["Memory"].Value = str;

            size_mem = UTSCOPE.GetMemoryUsed_BufferAcquisitions();
            counter = UTSCOPE.GetMemoryUsed_BufferAcquisitionsNumber();
            if (size_mem > 1048576)
                str = String.Format("{0:0.##} MBytes", (float)size_mem / 1048576);
            else if (size_mem > 1024)
                str = String.Format("{0:0.##} KBytes", (float)size_mem / 1024);
            else
                str = String.Format("{0} Bytes", (float)size_mem);
            str += String.Format("  {0} Frames", counter);
            dataGridView_SW.Rows[1].Cells["Memory"].Value = str;

            size_mem = UTSCOPE.GetMemoryUsed_BufferFrames(0);
            counter = UTSCOPE.GetMemoryUsed_BufferFramesNumber(0);
            if (size_mem > 1048576)
                str = String.Format("{0:0.##} MBytes", (float)size_mem / 1048576);
            else if (size_mem > 1024)
                str = String.Format("{0:0.##} KBytes", (float)size_mem / 1024);
            else
                str = String.Format("{0} Bytes", (float)size_mem);
            str += String.Format("  {0} Acquisitions", counter);
            dataGridView_SW.Rows[2].Cells["Memory"].Value = str;

            size_mem = UTSCOPE.GetMemory_AcquisitionDataChannel();
            if (size_mem > 1048576)
                str = String.Format("{0:0.##} MBytes", (float)size_mem / 1048576);
            else if (size_mem > 1024)
                str = String.Format("{0:0.##} KBytes", (float)size_mem / 1024);
            else
                str = String.Format("{0} Bytes", (float)size_mem);
            dataGridView_SW.Rows[3].Cells["Memory"].Value = str;
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void Start()
        {
            timer.Enabled = Visible && UTSCOPE.Acquiring();
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void Stop()
        {
            timer.Enabled = false;
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void timer_Tick(object sender, EventArgs e)
		{
            if (UTSCOPE.Acquiring())
            {
                Update_SW();
                Update_HW();
            }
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
			timer.Enabled = false;
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		private void FormStatistics_VisibleChanged(object sender, EventArgs e)
		{
			timer.Enabled = Visible && UTSCOPE.Acquiring();
		}
    }
}
