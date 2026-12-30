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
using System.Windows.Forms.DataVisualization.Charting;
using UTSCOPE_Wrapper;

namespace UTView.GUI
{
	public partial class Form_SWGateScanMeasure : Form
	{
		#region Data Types

		private struct T_ScanData
		{
			public float amplitude;
			public float value;
			public bool alarm;
			public float encoder;
			public bool valid;
		}

		#endregion Data Types
		
		#region Fields

		private Int32 id_encoder_ = 1;
		private Int32 encoder_steps_ = 0;
		private float encoder_distance_ = 0;
		private Int32 step_mm_ = 1;
		private Int32 index_trg_ = 0;
		private Int32 index_aux_ = 0;
		private Int32 id_gate_1 = 0;
		private Int32 id_gate_2 = 1;
		private Func<Int32, Int32> get_ascan_idx_ = null;
		private T_ScanData[,] scan_data_ = null;
		private String date_name_ = "20220601";
		private String pipe_name_ = "PIPE";
		private String part_name_ = "PART";
		private String line_name_ = "TOP12";
		private String file_name_;
		private String file_name_bin_, file_name_txt_, file_name_cfg_utc_, file_name_cfg_txt_;
		private String file_path_ = Directory.GetCurrentDirectory() + "\\";
		private String hyflier_path_ = Directory.GetCurrentDirectory() + "\\PIPE\\PART\\";
		private String file_name_full_;
		private Int32 index_pipe_ = 1;
		private Int32 index_part_ = 1;
		private Int32 index_acq_ = 1;
		private bool index_file_saved_ = false;
		private Int32 sma_filter_kernel_ = 5;
		private bool sma_filter_enabled_ = false;
		private float ema_filter_factor_ = (float)0.8;
		private bool ema_filter_enabled_ = false;
		private Int16[] multiple_peak_ad_value_ = null;
		private float[] multiple_peak_value_ = null;
		private Int16[] multiple_position_ = null;
		private float[] multiple_position_time_ = null;
		private float[] multiple_position_distance_ = null;
		private Int32 n_peaks_ = 10;

		#endregion Fields

		#region Properties

		public Int32 IndexTrigger { set => index_trg_ = value; }
		public Int32 IndexAuxiliary { set => index_aux_ = value; }

		public Func<Int32, Int32> GetAScanIndex { set => get_ascan_idx_ = value; }

		#endregion Properties

		public Form_SWGateScanMeasure()
		{
			InitializeComponent();
			UpdateFileName();

			Array.Resize(ref multiple_peak_ad_value_, n_peaks_);
			Array.Resize(ref multiple_peak_value_, n_peaks_);
			Array.Resize(ref multiple_position_, n_peaks_);
			Array.Resize(ref multiple_position_time_, n_peaks_);
			Array.Resize(ref multiple_position_distance_, n_peaks_);

			chart.ChartAreas["ChartArea1"].AxisX.Title = "Distance (mm)";
			chart.ChartAreas["ChartArea1"].AxisX.TitleAlignment = StringAlignment.Center; // Chart X axis Text Alignment 
			chart.ChartAreas["ChartArea1"].AxisX.TextOrientation = TextOrientation.Horizontal; // Chart X Axis Text Orientation 
			chart.ChartAreas["ChartArea1"].AxisX.TitleFont = new Font("Arial", 10, FontStyle.Bold); // Chart X axis Title Font
			chart.ChartAreas["ChartArea1"].AxisX.IntervalAutoMode = IntervalAutoMode.VariableCount; // Chart X Axis Interval
			chart.ChartAreas["ChartArea1"].AxisX.LabelStyle.Format = "{0:0}";
			chart.ChartAreas["ChartArea1"].AxisX.RoundAxisValues();
			chart.ChartAreas["ChartArea1"].AxisX.MinorGrid.Enabled = false;
			chart.ChartAreas["ChartArea1"].AxisX.MajorGrid.Enabled = true;
			chart.ChartAreas["ChartArea1"].AxisX.MajorGrid.LineColor = Color.Gray;
			chart.ChartAreas["ChartArea1"].AxisX.MajorGrid.LineDashStyle = ChartDashStyle.Dot;

			chart.ChartAreas["ChartArea1"].AxisY.Title = "Thickness (mm)"; // Chart Y Axis Title 
			chart.ChartAreas["ChartArea1"].AxisY.TitleAlignment = StringAlignment.Center;  // Chart Y axis Text Alignment 
			chart.ChartAreas["ChartArea1"].AxisY.TextOrientation = TextOrientation.Rotated90; // Chart Y Axis Text Orientation
			chart.ChartAreas["ChartArea1"].AxisY.TitleFont = new Font("Arial", 10, FontStyle.Bold); // Chart Y axis Title Font
			chart.ChartAreas["ChartArea1"].AxisY.IntervalAutoMode = IntervalAutoMode.VariableCount; // Chart X Axis Interval
			chart.ChartAreas["ChartArea1"].AxisY.LabelStyle.Format = "{0:0.#}";
			chart.ChartAreas["ChartArea1"].AxisY.MinorGrid.Enabled = false;
			chart.ChartAreas["ChartArea1"].AxisY.RoundAxisValues();
			chart.ChartAreas["ChartArea1"].AxisY.MinorGrid.Enabled = false;
			chart.ChartAreas["ChartArea1"].AxisY.MajorGrid.Enabled = true;
			chart.ChartAreas["ChartArea1"].AxisY.MajorGrid.LineColor = Color.Gray;
			chart.ChartAreas["ChartArea1"].AxisY.MajorGrid.LineDashStyle = ChartDashStyle.Dot;

			numericUpDown_AVR.Value = sma_filter_kernel_;
			checkBox_SMA.Checked = sma_filter_enabled_;
			numericUpDown_AVR.Enabled = sma_filter_enabled_;
			numericUpDown_EMA.Value = Convert.ToDecimal(ema_filter_factor_);
			checkBox_EMA.Checked = ema_filter_enabled_;
			numericUpDown_EMA.Enabled = ema_filter_enabled_;
		}

		private void timer_Tick(object sender, EventArgs e)
		{
			short peak_ad_value_1 = 0, position_sample_1 = 0, start_sample_1 = 0, end_sample_1 = 0, alarm_1 = 0;
			float peak_value_1 = 0, position_time_1 = 0, position_distance_1 = 0;
			short peak_ad_value_2 = 0, position_sample_2 = 0, start_sample_2 = 0, end_sample_2 = 0, alarm_2 = 0;
			float peak_value_2 = 0, position_time_2 = 0, position_distance_2 = 0;
			UInt32 idx_trg =0, idx_aux=0;

			if (UTSCOPE.Acquiring())
			{
				UTSCOPE.GetBufferLastIndex(ref idx_trg, ref idx_aux);
				index_trg_ = Convert.ToInt32(idx_trg);
				index_aux_ = Convert.ToInt32(idx_aux);
			}
			else index_trg_ = get_ascan_idx_ != null ? get_ascan_idx_(0) : 0;
			encoder_distance_ = UTSCOPE.GetBufferScanEncoderDistance(id_encoder_, index_trg_, index_aux_);
			textBox_EncoderValue.Text = String.Format("{0:0.#} mm", encoder_distance_);

			UTSCOPE.GetBufferSWGate(ref peak_ad_value_1, ref position_sample_1, ref start_sample_1, ref end_sample_1, ref peak_value_1, ref position_time_1, ref position_distance_1, ref alarm_1, index_trg_, index_aux_, id_gate_1);
			UTSCOPE.GetBufferSWGate(ref peak_ad_value_2, ref position_sample_2, ref start_sample_2, ref end_sample_2, ref peak_value_2, ref position_time_2, ref position_distance_2, ref alarm_2, index_trg_, index_aux_, id_gate_2);
			textBox_Value.Text = String.Format("{0:0.##} mm", Math.Abs(position_distance_2 - position_distance_1));
			UpdateScan();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void IncIndexFile()
		{
			//if (index_file_saved_)
			//{
			//	index_++;
			//	index_file_saved_ = false;
			//}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateFileName()
		{
			date_name_ = DateTime.Now.ToString("yyyyMMdd");
			pipe_name_ = textBox_PipeName.Text + String.Format("{0:000}", index_pipe_);
			part_name_ = textBox_PartName.Text + String.Format("{0:000}", index_part_);
			line_name_ = textBox_LineName.Text;
			if (radioButton_ELBOW.Checked) file_name_ = pipe_name_ + "_" + part_name_ + "_" + "ELBOW_" + line_name_;
			else file_name_ = pipe_name_ + "_" + part_name_ + "_" + "STRAIGHT_" + line_name_;
			file_name_bin_ = file_name_ + "_" + String.Format("{0}", index_acq_);
			file_name_txt_ = file_name_ + "_" + String.Format("{0}", index_acq_);
			file_name_cfg_utc_ = file_name_ + "_cfg_" + String.Format("{0}", index_acq_);
			file_name_cfg_txt_ = file_name_ + "_cfg_" + String.Format("{0}", index_acq_);
			hyflier_path_ = file_path_ + date_name_ + "\\" + pipe_name_ + "\\" + part_name_ + "\\";
			file_name_full_ = hyflier_path_ + file_name_ + "_" + String.Format("{0}", index_acq_);
			textBox_Path.Text = file_name_full_;
			//textBox_FleNameFull.Text = file_name_ + "_" + String.Format("{0}", index_acq_);
			//toolStripStatusLabel_File.Text = file_name_full_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateScan()
		{
			int i, j, k, t, n_peaks, start_data, end_data, counter=0, n_trg_lines, n_trg_aux;
			short peak_ad_value_1 = 0, position_sample_1 = 0, start_sample_1 = 0, end_sample_1 = 0, alarm_1 = 0;
			float peak_value_1 = 0, position_time_1 = 0, position_distance_1 = 0;
			short peak_ad_value_2 = 0, position_sample_2 = 0, start_sample_2 = 0, alarm_2 = 0;
			float data_float, value = 0, value_ant = 0, diff_value = 0, peak_value_2 = 0, position_time_2 = 0, position_distance_2 = 0;
			float avr = 0, max=0, min=100000000;
			Series series;
			DataPoint data_point;
			bool outlier, flag_end, flag_valid;
			float x_min, x_max, y_min, y_max;
			int kk, trigger_source = UTSCOPE.GetTriggerSource();

			n_trg_lines = UTSCOPE.GetScanLinesTrigger();
			n_trg_aux = UTSCOPE.GetScanLinesAuxiliar();
			scan_data_ = new T_ScanData[n_trg_lines, n_trg_aux];
			for (j = 0; j < n_trg_aux; j++)
			{
				start_data = 0;
				end_data = n_trg_lines - 1;
				for (flag_end = false, i = 0; !flag_end && i < n_trg_lines; i++)
				{
					alarm_1 = UTSCOPE.GetBufferSWGate_Alarm(i, j, id_gate_1) ? (Int16)1 : (Int16)0;
					alarm_2 = UTSCOPE.GetBufferSWGate_Alarm(i, j, id_gate_2) ? (Int16)1 : (Int16)0;
					if (alarm_1 > 0 && alarm_2 > 0)
					{
						start_data = i; 
						flag_end = true;
					}
				}
				for (flag_end = false, i = n_trg_lines-1; !flag_end && i > 0; i--)
				{
					alarm_1 = UTSCOPE.GetBufferSWGate_Alarm(i, j, id_gate_1) ? (Int16)1 : (Int16)0;
					alarm_2 = UTSCOPE.GetBufferSWGate_Alarm(i, j, id_gate_2) ? (Int16)1 : (Int16)0;
					if (alarm_1 > 0 && alarm_2 > 0)
					{
						end_data = i;
						flag_end = true;
					}
				}

				for (i = 0; i < start_data; i++) scan_data_[i,j].valid = false;
				for (; i <= end_data && i < n_trg_lines; i++)
				{
					scan_data_[i, j].valid = true;
					//if (trigger_source != 3) scan_data_[i, j].encoder = i;
					//else 
						scan_data_[i, j].encoder = UTSCOPE.GetBufferScanEncoderDistance(id_encoder_, i, j);
					UTSCOPE.GetBufferSWGate(ref peak_ad_value_1, ref position_sample_1, ref start_sample_1, ref end_sample_1, ref peak_value_1, ref position_time_1, ref position_distance_1, ref alarm_1, i, j, id_gate_1);
					n_peaks = UTSCOPE.GetBufferSWGate_MultiplePeaks(ref multiple_peak_ad_value_, ref multiple_position_, ref start_sample_2, ref multiple_peak_value_, ref multiple_position_time_, ref multiple_position_distance_, ref alarm_2, i, j, id_gate_2);
					position_distance_2 = 0;
					for (k = counter = 0; k<n_peaks && k< multiple_position_distance_.Length; k++)
					{
						if (multiple_position_distance_[k] >= 0)
						{
							position_distance_2 += multiple_position_distance_[k];
							counter++;
						}
					}
					if (counter > 1) position_distance_2 /= counter;

					scan_data_[i, j].value = Math.Abs(position_distance_2 - position_distance_1);
					scan_data_[i, j].amplitude = peak_value_1 > peak_value_2 ? peak_value_1 : peak_value_2;
					scan_data_[i, j].alarm = alarm_1 > 0 && alarm_2 > 0;
				}
				for (; i < n_trg_lines; i++) scan_data_[i, j].valid = false;

				// Elimina los outliers
				for (diff_value = (float)0.1, i = start_data; i < end_data && i < n_trg_lines; i++)
				{
					data_float = Math.Abs(scan_data_[i, j].value - scan_data_[i + 1, j].value) / scan_data_[i, j].value;
					if (data_float > diff_value)
					{
						value = scan_data_[i + 1, j].value;
						for (outlier = true, k = 2; outlier && k < 5 && i + k < n_trg_lines; k++)
						{
							data_float = Math.Abs(value - scan_data_[i + k, j].value) / value;
							if (data_float > diff_value) outlier = false;
						}
						if (outlier) scan_data_[i, j].value = value;
					}
				}

				// Filtro Media Movil
				if (sma_filter_enabled_)
				{
					for (i = start_data; i < end_data && i < n_trg_lines; i++)
					{
						if (i + sma_filter_kernel_ >= end_data) k = end_data - i - sma_filter_kernel_;
						else k = 0;
						if (i + k < 0)
							kk = 0;
						for (counter = 0, data_float = 0, t = 0; t < sma_filter_kernel_ && i + k < n_trg_lines; t++, k++)
						{
							if (i + k > 0 && scan_data_[i + k, j].alarm)
							{
								data_float += scan_data_[i + k, j].value;
								counter++;
							}
						}
						if (counter > 0)
						{
							data_float /= counter;
							scan_data_[i, j].value = data_float;
						}
					}
				}

				// Filtro Media Movil ponderada
				if (ema_filter_enabled_)
				{
					value_ant = scan_data_[start_data, j].value;
					for (i = start_data + 1; i < end_data && i < n_trg_lines; i++)
					{
						if (scan_data_[i, j].alarm)
						{
							data_float = scan_data_[i, j].value;
							scan_data_[i, j].value = ema_filter_factor_ * data_float + (1 - ema_filter_factor_) * value_ant;
							value_ant = data_float;
						}
					}						
				}

				for (avr = counter = 0, i = start_data; i < end_data && i < n_trg_lines; i++)
				{
					min = min < scan_data_[i, j].value ? min : scan_data_[i, j].value;
					max = max > scan_data_[i, j].value ? max : scan_data_[i, j].value;
					avr += scan_data_[i, j].value;
					counter++;
				}
				avr /= counter;

				textBox_Maximmum.Text = String.Format("{0:0.##} mm", max);
				textBox_Minimum.Text = String.Format("{0:0.##} mm", min);
				textBox_Average.Text = String.Format("{0:0.##} mm", avr);
			}

			chart.Series.Clear();
			series = chart.Series.Add("Thickness");
			series.IsVisibleInLegend = false;
			series.ChartType = SeriesChartType.Line;

			x_min = y_min = 10000000;
			x_max = y_max = -10000000;
			for (flag_valid=false,i = 0; i<scan_data_.GetLength(0) - 2; i++)
			{
				if (scan_data_[i,0].valid)
				{
					value_ant = scan_data_[i, 0].value < 0 || !scan_data_[i, 0].alarm ? value_ant : scan_data_[i, 0].value;
					data_point = new DataPoint(scan_data_[i, 0].encoder, value_ant);
					data_point.Color = Color.Red;
					series.Points.Add(data_point);
					x_min = x_min < scan_data_[i, 0].encoder ? x_min : scan_data_[i, 0].encoder;
					x_max = x_max > scan_data_[i, 0].encoder ? x_max : scan_data_[i, 0].encoder;
					y_min = y_min < value_ant ? y_min : value_ant;
					y_max = y_max > value_ant ? y_max : value_ant;
					flag_valid = true;
				}
			}
			if (flag_valid)
			{
				y_max++;
				x_max++;
				x_min--;
				y_min--;
			}
			else
			{
				x_min = y_min = 0;
				x_max = n_trg_lines;
				y_max = 1;
			}
			if (x_min < 0) x_min = 0;
			if (y_min < 0) y_min = 0;
			chart.ChartAreas["ChartArea1"].AxisX.Minimum = x_min;
			chart.ChartAreas["ChartArea1"].AxisX.Maximum = x_min < x_max ? x_max : x_min + 1;
			//chart.ChartAreas["ChartArea1"].AxisX.MajorGrid.Interval = (x_max - x_min) / 10;

			chart.ChartAreas["ChartArea1"].AxisY.Minimum = y_min;
			chart.ChartAreas["ChartArea1"].AxisY.Maximum = y_min < y_max ? y_max : y_min + 1;
			//chart.ChartAreas["ChartArea1"].AxisX.MajorGrid.Interval = (y_max - y_min) / 5;

			//SaveAcquisition();
		}
		// -----------------------------------------------------------------------------
		/**

*/
		// -----------------------------------------------------------------------------
		public void SaveTxtFileAcquisition(String file_name)
		{
			int i, j, result;
			float data_float;
			Int16[] ascan = null;
			UInt32 n_data = 0;
			Int32 max_signal = UTSCOPE.RangeMaxSignalAmplitude_AScan();
			Int32 min_signal = UTSCOPE.RangeMinSignalAmplitude_AScan();
			float max_signal_fsh = UTSCOPE.RangeMaxSignalAmplitude_FSH();
			float min_signal_fsh = UTSCOPE.RangeMinSignalAmplitude_FSH();
			Int32 n_samples = UTSCOPE.GetAScanDataNumber();

			if (n_samples > 0)
			{
				using (StreamWriter f = new StreamWriter(file_name))
				{
					Array.Resize(ref ascan, n_samples);
					for (i = 0; i < scan_data_.GetLength(0) - 2; i++)
					{
						if ((result = UTSCOPE.GetBufferAScanData(ref ascan, ref n_data, i, 0)) >= 0)
						{
							//f.Write(String.Format("{0} ", n_data));
							for (j = 0; j < n_data && j < n_samples; j++)
							{
								if (min_signal_fsh < 0)
								{
									if (ascan[j] < 0) data_float = (Int16)ascan[j] / (float)min_signal * min_signal_fsh;
									else data_float = (float)ascan[j] / (float)max_signal * max_signal_fsh;
								}
								else data_float = (UInt16)ascan[j] / (float)max_signal * max_signal_fsh;
								f.Write(String.Format(System.Globalization.CultureInfo.InvariantCulture, "{0:0.0} ", data_float));
							}
							f.Write(String.Format(System.Globalization.CultureInfo.InvariantCulture, "{0:0.0} ", scan_data_[i, 0].amplitude));
							f.Write(String.Format(System.Globalization.CultureInfo.InvariantCulture, "{0:0.0} ", scan_data_[i, 0].value));
							f.Write(String.Format(System.Globalization.CultureInfo.InvariantCulture, "{0:0.0} ", scan_data_[i, 0].encoder));
							f.Write(String.Format("\r"));
						}
					}
				}
			}
		}

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_Closed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_Closing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		#endregion Event Handlers

		private void Form_SWGateScanMeasure_VisibleChanged(object sender, EventArgs e)
		{
			timer.Enabled = this.Visible;
		}

		private void button_Statistics_Click(object sender, EventArgs e)
		{
			UpdateScan();
		}

		private void SaveAcquisition()
		{
			String file_bin, file_txt, file_cfg_utc, file_cfg_txt, str = "";

			if (!Directory.Exists(hyflier_path_)) Directory.CreateDirectory(hyflier_path_);
			file_bin = Path.ChangeExtension(hyflier_path_ + file_name_bin_, ".bin");
			if (File.Exists(file_bin)) str += "'" + file_bin + "' ";
			file_txt = Path.ChangeExtension(hyflier_path_ + file_name_txt_, ".txt");
			if (File.Exists(file_txt)) str += "'" + file_txt + "' ";
			file_cfg_utc = Path.ChangeExtension(hyflier_path_ + file_name_cfg_utc_, ".utc");
			if (File.Exists(file_cfg_utc)) str += "'" + file_cfg_utc + "' ";
			file_cfg_txt = Path.ChangeExtension(hyflier_path_ + file_name_cfg_txt_, ".txt");
			if (File.Exists(file_cfg_txt)) str += "'" + file_cfg_txt + "' ";
			if (str != "")
			{
				if (MessageBox.Show("File " + str + " already exsist, do you want to replace it?",
					"Save Acquisition File", MessageBoxButtons.YesNo) == DialogResult.No)
					return;
			}

			SaveTxtFileAcquisition(file_txt);

			UTSCOPE.SaveFileAcquisition(file_bin);			
			if (UTSCOPE.SaveFileConfig(file_cfg_utc) < 0)
				MessageBox.Show("Error saving Config file: " + file_cfg_utc, "Save Config File", MessageBoxButtons.OK, MessageBoxIcon.Error);
			UTSCOPE.PrintFileConfig(file_cfg_txt);

			MessageBox.Show("Files saved successfully:\r\n" + file_txt + "\r\n" + file_cfg_utc + "\r\n" + file_cfg_txt,
				"Save Acquisition File", MessageBoxButtons.OK, MessageBoxIcon.Information);
			index_file_saved_ = true;
		}

		private void numericUpDown_SMA_ValueChanged(object sender, EventArgs e)
		{
			sma_filter_kernel_ = Convert.ToInt32(numericUpDown_AVR.Value);
			UpdateScan();
		}

		private void numericUpDown_EMA_ValueChanged(object sender, EventArgs e)
		{
			ema_filter_factor_ = (float)numericUpDown_EMA.Value;
			UpdateScan();
		}

		private void checkBox_SMA_CheckedChanged(object sender, EventArgs e)
		{
			numericUpDown_AVR.Enabled = checkBox_SMA.Checked;
			sma_filter_enabled_ = checkBox_SMA.Checked;
			UpdateScan();
		}

		private void checkBox_EMA_CheckedChanged(object sender, EventArgs e)
		{
			numericUpDown_EMA.Enabled = checkBox_EMA.Checked;
			ema_filter_enabled_ = checkBox_EMA.Checked;
			UpdateScan();
		}

		private void button_NewPipe_Click(object sender, EventArgs e)
		{
			numericUpDown_IndexPipe.Value++;
			numericUpDown_IndexPart.Value = 1;
		}

		private void button_NewPart_Click(object sender, EventArgs e)
		{
			numericUpDown_IndexPart.Value++;
		}

		private void numericUpDown_IndexPipe_ValueChanged(object sender, EventArgs e)
		{
			index_pipe_ = Convert.ToInt32(numericUpDown_IndexPipe.Value);
			UpdateFileName();
		}

		private void numericUpDown_IndexAcq_ValueChanged(object sender, EventArgs e)
		{
			index_acq_ = Convert.ToInt32(numericUpDown_IndexAcq.Value);
			UpdateFileName();
		}

		private void textBox_PartName_TextChanged(object sender, EventArgs e)
		{
			UpdateFileName();
		}

		private void radioButton_ELBO_CheckedChanged(object sender, EventArgs e)
		{
			UpdateFileName();
		}

		private void radioButton_STRAIGHT_CheckedChanged(object sender, EventArgs e)
		{
			UpdateFileName();
		}

		private void numericUpDown_IndexPipe_ValueChanged_1(object sender, EventArgs e)
		{
			index_pipe_ = Convert.ToInt32(numericUpDown_IndexPipe.Value);
			UpdateFileName();
		}

		private void numericUpDown_IndexPart_ValueChanged(object sender, EventArgs e)
		{
			index_part_ = Convert.ToInt32(numericUpDown_IndexPart.Value);
			UpdateFileName();
		}

		private void textBox_PipeName_TextChanged(object sender, EventArgs e)
		{
			UpdateFileName();
		}

		private void textBox_LineName_TextChanged(object sender, EventArgs e)
		{
			UpdateFileName();
		}

		private void numericUpDown_IndexAcq_ValueChanged_1(object sender, EventArgs e)
		{
			index_acq_ = Convert.ToInt32(numericUpDown_IndexAcq.Value);
			UpdateFileName();
		}

		private void button_NewPipe_Click_1(object sender, EventArgs e)
		{
			numericUpDown_IndexPipe.Value++;
			UpdateFileName();
		}

		private void radioButton_Enc0_CheckedChanged(object sender, EventArgs e)
		{
			id_encoder_ = 0;
		}

		private void radioButton_Enc1_CheckedChanged(object sender, EventArgs e)
		{
			id_encoder_ = 1;
		}

		private void button_ResetEncoder_Click(object sender, EventArgs e)
		{
			UTSCOPE.SetEncoderZero(id_encoder_);
		}

		private void textBox_PipeName_KeyPress(object sender, KeyPressEventArgs e)
		{
			if (!Char.IsDigit(e.KeyChar) && !Char.IsLetter(e.KeyChar) && !e.KeyChar.Equals('.') && !e.KeyChar.Equals('-'))
				e.Handled = true;
		}

		private void textBox_PartName_KeyPress(object sender, KeyPressEventArgs e)
		{
			if (!Char.IsDigit(e.KeyChar) && !Char.IsLetter(e.KeyChar) && !e.KeyChar.Equals('.') && !e.KeyChar.Equals('-'))
				e.Handled = true;
		}

		private void textBox_LineName_KeyPress(object sender, KeyPressEventArgs e)
		{
			if (!Char.IsDigit(e.KeyChar) && !Char.IsLetter(e.KeyChar) && !e.KeyChar.Equals('.') && !e.KeyChar.Equals('-'))
				e.Handled = true;
		}

		private void button_Save_Click(object sender, EventArgs e)
		{
			SaveAcquisition();
			numericUpDown_IndexAcq.Value++;
			UpdateFileName();
		}

		private void button_NewPart_Click_1(object sender, EventArgs e)
		{
			numericUpDown_IndexPart.Value++;
			UpdateFileName();
		}

		private void textBox_Path_Click(object sender, EventArgs e)
		{
			folderBrowserDialog.Description = "Select the directory that you want to use for save explorations files.";
			if (folderBrowserDialog.ShowDialog() == DialogResult.OK)
				file_path_ = folderBrowserDialog.SelectedPath + "\\";
			UpdateFileName();
		}
	}
}
