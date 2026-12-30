using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Globalization;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Windows.Forms.DataVisualization.Charting;

namespace UTGraph
{
	public partial class FormHistogram : Form
	{

		internal class NumericUpDownUnit : NumericUpDown
		{
			#region Constants

			protected const String UpKey = "{UP}";
			protected const String DownKey = "{DOWN}";

			#endregion Constants

			#region Fields

			private bool debounce_ = false;
			private bool update_edit_text_enabled_ = true;
			private bool external_event_enabled_ = true;
			private bool esc_key_pressed_ = false;

			private Color color_value_font_changing_ = Color.Red;
			private Color color_value_font_;// = WindowsText;

			private string format_ = "{0:0.}";

			private System.EventHandler external_event_handle_ = null;
			private Func<decimal> value_to_view_ = null;
			private Func<decimal, decimal> value_to_view_p_ = null;

			private decimal value_backup_ = 0;
			private bool mouse_wheel_activate_ = false;

			private decimal value_view_ = 0;

			private Int32 maximum_width_ = 0;

			#endregion Fields

			#region Properties

			public string Unit { get; set; }
			public string Header { get; set; }
			public string Format { get => format_; }
			public Func<decimal> GetValueToView { get => value_to_view_; }
			public Func<decimal, decimal> GetValueToView_P { get => value_to_view_p_; }
			public decimal ValueView { get => value_view_; }
			public Int32 MaximumWidth { get => maximum_width_; }

			#endregion Properties

			#region Base Class Overrides

			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void OnChangeEvent(EventHandler handle)
			{
				external_event_handle_ = handle;
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void ValueToView(Func<decimal> value_to_view)
			{
				value_to_view_ = value_to_view;
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void ValueToView(Func<decimal, decimal> value_to_view)
			{
				value_to_view_p_ = value_to_view;
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			protected override void OnMouseWheel(MouseEventArgs e)
			{
				if (Controls[0].Visible)
				{
					mouse_wheel_activate_ = true;
					String key = GetKey(e.Delta);
					SendKeys.Send(key);
				}
				else
				{
					HandledMouseEventArgs ee = (HandledMouseEventArgs)e;
					ee.Handled = true;
				}
			}

			#endregion Base Class Overrides

			#region Protected Methods

			protected static String GetKey(int delta_)
			{
				String key = (delta_ < 0) ? DownKey : UpKey;
				return key;
			}

			#endregion Protected Methods

			#region Public Methods

			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public NumericUpDownUnit()
			{
				color_value_font_ = this.ForeColor;
				SetPrecision(this.DecimalPlaces);
				value_backup_ = this.Value;
				esc_key_pressed_ = false;
				GetMaximumWidth();
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void ArrowWidth(Int32 data)
			{
				var field = typeof(NumericUpDown).GetField("defaultButtonsWidth", System.Reflection.BindingFlags.NonPublic | System.Reflection.BindingFlags.Instance);
				if (field != null) field.SetValue(this, data);
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public Int32 ArrowWidth()
			{
				Int32 result = 0;
				var field = typeof(NumericUpDown).GetField("defaultButtonsWidth", System.Reflection.BindingFlags.NonPublic | System.Reflection.BindingFlags.Instance);
				if (field != null) result = Convert.ToInt32(field.GetValue(this));
				return result;
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public bool GetValueFromText(ref decimal value)
			{
				bool flag_end, result = false;
				Int32 i;
				string str = "";

				for (flag_end = false, i = 0; !flag_end && i < this.Text.Length; i++)
				{
					if (this.Text[i] == ',' || this.Text[i] == '.' || this.Text[i] == '-') str += Convert.ToString(this.Text[i]);
					else if (this.Text[i] >= '0' && this.Text[i] <= '9') str += Convert.ToString(this.Text[i]);
					else flag_end = true;
				}
				if (str.Length > 0)
				{
					//if (decimal.TryParse(str, NumberStyles.AllowDecimalPoint, null, out value))
					if (decimal.TryParse(str, out value)) result = true;
					//value = Convert.ToDecimal(str);
				}
				return result;
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void UnitKeyDown(object sender, KeyEventArgs e)
			{
				if (!mouse_wheel_activate_ && color_value_font_changing_ != this.ForeColor)
				{
					color_value_font_ = this.ForeColor;
					this.ForeColor = color_value_font_changing_;
					value_backup_ = this.Value;
				}
				external_event_enabled_ = true;
				esc_key_pressed_ = false;
				mouse_wheel_activate_ = false;

			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void UnitKeyPress(object sender, KeyPressEventArgs e)
			{
				decimal value = 0;

				if (e.KeyChar == '\r') // Enter Key
				{
					external_event_enabled_ = true;
					esc_key_pressed_ = false;
					if (GetValueFromText(ref value))
					{
						if (value < this.Minimum) value = this.Minimum;
						if (value > this.Maximum) value = this.Maximum;
						this.Value = value_backup_ = value;
					}
					UpdateEditTextEnabled();
				}
				else if (e.KeyChar == 27) // ESC Key
				{
					esc_key_pressed_ = true;
					UpdateEditTextEnabled();
				}
				else
				{
					update_edit_text_enabled_ = false;
					esc_key_pressed_ = false;
					external_event_enabled_ = true;
				}
				//external_event_enabled_ = true;
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void UnitLeave(object sender, EventArgs e)
			{
				UpdateEditTextEnabled();
				external_event_enabled_ = true;
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void UnitValueChanged(object sender, EventArgs e)
			{
				if (!external_event_enabled_) return;
				if (esc_key_pressed_ && this.Value != value_backup_)
				{
					external_event_enabled_ = false;
					this.Value = value_backup_;
					UpdateEditTextEnabled();
					external_event_enabled_ = true;
				}
				else
				{
					if (external_event_handle_ != null)
					{
						external_event_handle_(sender, e);
					}
				}
				esc_key_pressed_ = false;
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void SetPrecision(Int32 data)
			{
				Int32 i;

				if (data < 0) data = 0;
				this.DecimalPlaces = data;

				if (this.DecimalPlaces == 0) format_ = "{0:0}";
				else
				{
					format_ = "{0:0.";
					for (i = 0; i < this.DecimalPlaces; i++) format_ += "0";
					format_ += "}";
				}
				UpdateText();
				GetMaximumWidth();
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void UpdateEditTextEnabled()
			{
				update_edit_text_enabled_ = true;
				this.ForeColor = color_value_font_;
				UpdateText();
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void UpdateText()
			{
				UpdateEditText();
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			public void GetMaximumWidth()
			{
				decimal value;
				NumberFormatInfo nfi;
				String str;
				Int32 result;
				if (value_to_view_ != null) value = value_to_view_();
				else if (value_to_view_p_ != null) value = value_to_view_p_(Maximum);
				else value = Maximum;

				nfi = new CultureInfo("es-ES").NumberFormat;
				nfi.CurrencyGroupSeparator = ".";
				nfi.NumberDecimalSeparator = ",";
				if (Unit == null || Unit == "") str = String.Format(nfi, format_, value);
				else str = String.Format(nfi, format_, value) + " " + Unit;

				if (Header != null && Header != "") str = Header + " " + str;

				result = Convert.ToInt32(TextRenderer.MeasureText(str, Font).Width);

				if (value_to_view_ != null) value = value_to_view_();
				else if (value_to_view_p_ != null) value = value_to_view_p_(Minimum);
				else value = Minimum;

				if (Unit == null || Unit == "") str = String.Format(nfi, format_, value);
				else str = String.Format(nfi, format_, value) + " " + Unit;

				if (Header != null && Header != "") str = Header + " " + str;

				str = str + "8888";
				result = result < Convert.ToInt32(TextRenderer.MeasureText(str, Font).Width) ? Convert.ToInt32(TextRenderer.MeasureText(str, Font).Width) : result;

				ArrowWidth(Height);

				maximum_width_ = result + ArrowWidth() + 5;
			}

			#endregion Public Methods

			#region Protected Methods

			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			protected override void ValidateEditText()
			{
				if (!Controls[0].Visible) return;
				if (!debounce_) //I had to use a debouncer because any time you update the 'this.Text' field it calls this method.
				{
					debounce_ = true; //Make sure we don't create a stack overflow.
					//ParseEditText(); //Carry on with the normal checks.
					UpdateEditText();
					debounce_ = false;
				}
			}
			// -----------------------------------------------------------------------------
			/**
			 
			*/
			// -----------------------------------------------------------------------------
			protected override void UpdateEditText()
			{
				decimal value_text;
				NumberFormatInfo nfi;
				String str;

				// Append the units to the end of the numeric value
				if (update_edit_text_enabled_)
				{
					if (value_to_view_ != null) value_view_ = value_to_view_();
					else if (value_to_view_p_ != null) value_view_ = value_to_view_p_(this.Value);
					else value_view_ = this.Value;

					external_event_enabled_ = false;

					nfi = new CultureInfo("es-ES").NumberFormat;
					nfi.CurrencyGroupSeparator = ".";
					nfi.NumberDecimalSeparator = ",";
					str = String.Format(nfi, format_, value_view_);
					if ((value_to_view_ == null && value_to_view_p_ == null) && decimal.TryParse(str, NumberStyles.Any, nfi, out value_text))
					{
						if (value_text > this.Minimum && value_text < this.Maximum) this.Value = value_text;
					}
					if (Header != null && Header != "")
					{
						if (Unit == null || Unit == "") this.Text = String.Format(nfi, format_, Math.Abs(value_view_));
						else this.Text = String.Format(nfi, format_, Math.Abs(value_view_)) + " " + Unit;

						if (Value >= 0) this.Text = Header + " + " + this.Text;
						else this.Text = Header + " - " + this.Text;
					}
					else
					{
						if (Unit == null || Unit == "") this.Text = String.Format(nfi, format_, value_view_);
						else this.Text = String.Format(nfi, format_, value_view_) + " " + Unit;
					}
					external_event_enabled_ = true;
				}

				//decimal value, value_text;

				//// Append the units to the end of the numeric value
				//if (update_edit_text_enabled_)
				//{
				//	if (value_to_view_ != null) value = value_to_view_();
				//	else value = this.Value;
				//	//external_event_enabled_ = false;

				//	NumberFormatInfo nfi = new CultureInfo("es-ES").NumberFormat;
				//	nfi.CurrencyGroupSeparator = ".";
				//	nfi.NumberDecimalSeparator = ",";
				//	this.Text = String.Format(nfi, format_, value);
				//	//if (value_to_view_ == null && decimal.TryParse(this.Text, NumberStyles.Any, nfi, out value_text))
				//	//{
				//	//	if (value_text > this.Minimum && value_text < this.Maximum) this.Value = value_text;
				//	//}
				//	if (Unit != null && Unit != "") this.Text = this.Text + " " + Unit;
				//	//external_event_enabled_ = true;
				//}
			}

			#endregion Protected Methods
		}

		#region Data Types

		//public struct T_Data
		//{
		//	public Int16 data_raw;
		//	public float data_value;
		//};

		#endregion Data Types

		#region Fields

		private CGraph_Image image_ = null;
		private CPolygon polygon_ = null;
		private List<CDataPolygon> sorted_points_ = null;
		private List<float> st_data_ = new List<float>();
		float st_min_;
		float st_max_;
		float st_mean_;
		float st_median_;
		float st_mode_;
		float st_variance_;
		float st_standard_deviation_;
		float st_ref_min_;
		float st_ref_max_;
		float st_ref_mean_;
		float st_ref_median_;
		float st_ref_mode_;
		float st_ref_variance_;
		float st_ref_standard_deviation_;
		float st_ref_;
		float bak_palette_max_ = 255;
		float bak_palette_min_ = 0;
		//private NumericUpDownUnit threshold_db_ = null;
		private NumericUpDownUnit threshold_ = null;
		private bool gui_control_enabled_ = true;
		private bool reference_copied_ = false;

		#endregion Fields

		#region Properties

		#endregion Properties

		public FormHistogram(CGraph_Image image)
		{
			image_ = image;
			InitializeComponent();

			threshold_ = new NumericUpDownUnit
			{
				Dock = DockStyle.None,
				Name = "threshold_",
				BorderStyle = BorderStyle.Fixed3D,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				TextAlign = HorizontalAlignment.Center,
				DecimalPlaces = 0,
				ThousandsSeparator = false,
				Location = new Point(label_Threshold.Right + 3, label_Threshold.Top - 3),
				Minimum = -50,
				Maximum = 50,
				Value = 0,
				TabIndex = 0,
				TabStop = false,
				ReadOnly = true,
				Increment = 1,
			};
			threshold_.Unit = image_.UnitValue;
			threshold_.SetPrecision(1);
			threshold_.Leave += threshold_.UnitLeave;
			threshold_.ValueChanged += threshold_.UnitValueChanged;
			threshold_.ArrowWidth(threshold_.Height);
			threshold_.UpdateText();
			threshold_.ValueChanged += new EventHandler(Threshold_Percent_Changed);
			threshold_.Width = panel_Threshold.Width - threshold_.Left - 3;
			panel_Threshold.Controls.Add(threshold_);
			
			dataGridView.Left = label_Threshold.Left;
			dataGridView.Top = threshold_.Bottom + 5;
		}

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateHistogram()
		{
			String area, max;
			float data_float;
			Int32 w=0, h=0;

			//UpdateHistogram(polygon_);

			if (polygon_ != null && image_ != null)
			{
				dataGridView.Rows.Clear();
				foreach (CArea item in polygon_.AreasData)
				{
					if (item.MaximumDistance.value <= 0) max = "-";
					else max = String.Format("{0:0.##} mm", item.MaximumDistance.value);

					data_float = item.DataNumber * image_.ResolutionSamplesAxis * image_.ResolutionLinesAxis;
					if (data_float <= 0) area = "-";
					else area = String.Format("{0:0.##} mm²", data_float);
					dataGridView.Rows.Add(item.Id.ToString(), item.DataNumber.ToString(), area, max);
				}
			}

			foreach (DataGridViewRow row in dataGridView.Rows)
			{
				h += row.Height;
			}
			h += dataGridView.ColumnHeadersHeight;

			foreach (DataGridViewColumn col in dataGridView.Columns)
			{
				w += col.Width;
			}
			w += dataGridView.RowHeadersWidth;

			//dataGridView.ClientSize = new Size(w + 5, h + 5);
			//Height = dataGridView.Bottom + 25;

		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateHistogram(CPolygon polygon)
		{
			Series series;
			Int32 n, n_max, i, pixel_x, pixel_y;
			DataPoint data_point;
			float data_value;
			//List<CDataPolygon> pixel_data_index = new List<CDataPolygon>();

			if (polygon == null)
			{
				chart.Visible = false;
				checkBox_MaxPalette.Enabled = false;
				checkBox_MinPalette.Enabled = false;
				button_CopyReference.Enabled = false;
				checkBox_EnableReference.Enabled = false;
				threshold_.Enabled = false;
				return;
			}
			chart.Visible = true;
			checkBox_MaxPalette.Enabled = true;
			checkBox_MinPalette.Enabled = true;
			button_CopyReference.Enabled = true;
			checkBox_EnableReference.Enabled = reference_copied_;
			threshold_.Enabled = true;
			polygon_ = polygon;

			chart.Series.Clear();
			if (image_.UnitValue == "%") series = chart.Series.Add("Amplitude");
			else series = chart.Series.Add("Attenuation");
			series.IsVisibleInLegend = false;
			series.IsXValueIndexed = true;

			//pixel_data_index = polygon.PixelsDataIndex();
			sorted_points_ = polygon.PixelsDataIndex().OrderBy(x => x.DataValue).ToList();
			st_data_.Clear();
			n_max = 0;
			for (i = 0; i < sorted_points_.Count;)
			{
				//data_value = Math.Abs(Convert.ToInt32(sorted_points_[i].data_value));
				data_value = Convert.ToInt32(sorted_points_[i].DataValue);
				pixel_x = sorted_points_[i].Pixel.X;
				pixel_y = sorted_points_[i].Pixel.Y;
				n = 1;
				i++;
				st_data_.Add(data_value);
				//while (i < sorted_points_.Count && Math.Abs(Convert.ToInt32(sorted_points_[i].data_value)) == data_value)
				while (i < sorted_points_.Count && Convert.ToInt32(sorted_points_[i].DataValue) == data_value)
				{
					n++;
					i++;
					st_data_.Add(data_value);
				}
				if (n_max < n)
				{
					st_mode_ = data_value;
					n_max = n;
				}
				data_point = new DataPoint(data_value, (float)n / sorted_points_.Count * 100);
				data_point.Color = image_.image_.GetPixel(pixel_x, pixel_y);
				data_point.BorderColor = Color.Black;
				if (data_value >= polygon_.Threshold) series.Points.Add(data_point);
			}




			////data_value_.Clear();
			////data_raw_.Clear();
			//data_.Clear();
			//foreach (CPolygon.T_PixelDataIndex item in polygon.PixelsDataIndex)
			//{
			//	//data_raw_.Add(item.data_raw);
			//	//data_value_.Add(Math.Abs(Convert.ToInt32(item.data_value)));
			//	//series.Points.Add(Convert.ToInt32(item.data_value));
			//	data_.Add(new T_Data { data_raw = item.data_raw, data_value = Math.Abs(Convert.ToInt32(item.data_value)) });
			//}
			//data_.OrderBy(x => x.data_value);
			////min = data_.Min();
			////max = data_.Max();
			////data_statistic = new Int32[max];

			//for (i=0; i< data_.Count;)
			//{
			//	data_value = data_[i].data_value;
			//	n = 0;
			//	while (i < data_value_.Count && data_[i].data_value == data_value)
			//	{
			//		n++;// data_statistic[data_int]++;
			//		i++;
			//	}
			//	data_point = new DataPoint(data_value, (float)n / polygon.PixelsDataIndex.Count * 100);
			//	data_point.Color = image_.image_.Palette.Entries[data_raw];
			//	series.Points.Add(data_point);
			//}




			//for (i = 0; i< data_statistic.Length; i++)
			//{
			//	if (data_statistic[i] > 0)
			//	{
			//		data_point = new DataPoint(i, (float)data_statistic[i] / polygon.PixelsDataIndex.Count * 100);
			//		data_point.Color = image_.image_.Palette.Entries[]
			//		series.Points.Add(data_point);
			//	}
			//}

			//chart.Titles.Add("Est OR Date " + " (" + Year + ")").Font = new Font("Arial", 10, FontStyle.Bold); // Chart Title
			// Chart X Axis Title
			if (image_.UnitValue == "%") chart.ChartAreas["ChartArea1"].AxisX.Title = "Amplitude (%)";
			else if (image_.UnitValue == "mm") chart.ChartAreas["ChartArea1"].AxisX.Title = "Distance (mm)";
			else if (image_.UnitValue == "us") chart.ChartAreas["ChartArea1"].AxisX.Title = "Time (us)";
			else chart.ChartAreas["ChartArea1"].AxisX.Title = "Attenuation (dB)";
			//chart.ChartAreas["ChartArea1"].AxisX.Title = "dB";  // Chart X Axis Title
			chart.ChartAreas["ChartArea1"].AxisX.TitleAlignment = StringAlignment.Center; // Chart X axis Text Alignment 
			chart.ChartAreas["ChartArea1"].AxisX.TextOrientation = TextOrientation.Horizontal; // Chart X Axis Text Orientation 
			chart.ChartAreas["ChartArea1"].AxisX.TitleFont = new Font("Arial", 10, FontStyle.Bold); // Chart X axis Title Font
			//chart.ChartAreas["ChartArea1"].AxisX.Interval = 1; // Chart X Axis Interval
			chart.ChartAreas["ChartArea1"].AxisX.IntervalAutoMode = IntervalAutoMode.VariableCount; // Chart X Axis Interval
			chart.ChartAreas["ChartArea1"].AxisY.Title = "%"; // Chart Y Axis Title 
			chart.ChartAreas["ChartArea1"].AxisY.TitleAlignment = StringAlignment.Center;  // Chart Y axis Text Alignment 
			chart.ChartAreas["ChartArea1"].AxisY.TextOrientation = TextOrientation.Horizontal; // Chart Y Axis Text Orientation
			chart.ChartAreas["ChartArea1"].AxisY.TitleFont = new Font("Arial", 10, FontStyle.Bold); // Chart Y axis Title Font
			chart.ChartAreas["ChartArea1"].AxisY.IntervalAutoMode = IntervalAutoMode.VariableCount; // Chart X Axis Interval
			chart.ChartAreas["ChartArea1"].AxisY.LabelStyle.Format = "{0:0.##}"; // Chart Y Axis lable format

			// Data arrays
			//string[] seriesArray = { "Cat", "Dog", "Bird", "Monkey" };
			//int[] pointsArray = { 2, 1, 7, 5 };

			// Set palette
			//chart.Palette = ChartColorPalette.EarthTones;

			// Set title
			//chart.Titles.Add("Attenuation");

			// Add series.
			//for (int i = 0; i < seriesArray.Length; i++)
			//{
			//	series = chart.Series.Add("Attenuation");
			//	series.IsVisibleInLegend = false;
			//	for (int i = 0; i < pointsArray.Length; i++)
			//	{
			//		series.Points.Add(pointsArray[i]);
			//	}
			//	series.Points[2].Color = Color.Green;
			//	series.Points[3].Color = Color.Red;
			//}

			if (st_data_.Count> 0)
			{
				st_min_ = st_data_.Min();
				st_max_ = st_data_.Max();
				st_mean_ = st_data_.Sum() / st_data_.Count;
				st_mean_ = st_data_.Average();
				st_median_ = st_data_.Count % 2 != 0 ? st_data_[st_data_.Count / 2] : (st_data_[(st_data_.Count - 1) / 2] + st_data_[st_data_.Count / 2]) / 2;
				st_variance_ = st_data_.Sum(v => (v - st_mean_) * (v - st_mean_)) / st_data_.Count;
				st_standard_deviation_ = (float)Math.Sqrt(st_variance_);

				textBox_Min.Text = String.Format("{0:0.#} {1}", st_min_, image_.UnitValue);
				textBox_Max.Text = String.Format("{0:0.#} {1}", st_max_, image_.UnitValue);
				textBox_Mean.Text = String.Format("{0:0.#} {1}", st_mean_, image_.UnitValue);
				textBox_Median.Text = String.Format("{0:0.#} {1}", st_median_, image_.UnitValue);
				textBox_Mode.Text = String.Format("{0:0.#} {1}", st_mode_, image_.UnitValue);
				textBox_StdDev.Text = String.Format("{0:0.#}", st_standard_deviation_);
			}

			UpdateHistogram();
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void UpdateReference()
		{
			if (!checkBox_EnableReference.Checked) threshold_.Header = "";
			else
			{
				if (radioButton_RefMin.Checked)
				{
					st_ref_ = st_ref_min_;
					threshold_.Header = String.Format("Min({0:0.#}{1})", st_ref_, threshold_.Unit);
				}
				else if (radioButton_RefMax.Checked)
				{
					st_ref_ = st_ref_max_;
					threshold_.Header = String.Format("Max({0:0.#}{1})", st_ref_, threshold_.Unit);
				}
				else if (radioButton_RefMean.Checked)
				{
					st_ref_ = st_ref_mean_;
					threshold_.Header = String.Format("Mean({0:0.#}{1})", st_ref_, threshold_.Unit);
				}
				else if (radioButton_RefMedian.Checked)
				{
					st_ref_ = st_ref_median_;
					threshold_.Header = String.Format("Median({0:0.#}{1})", st_ref_, threshold_.Unit);
				}
				else if (radioButton_RefMode.Checked)
				{
					st_ref_ = st_ref_mode_;
					threshold_.Header = String.Format("Mode({0:0.#}{1})", st_ref_, threshold_.Unit);
				}
			}
			threshold_.UpdateText();
		}

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_Shown(object sender, EventArgs e)
		{
			//UpdateHistogram();
			button_NewPolygon_Click(sender, e);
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
			if (image_ != null) image_.PolygonPaint = false;
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		private void PaletteMaxChange(object sender, EventArgs e)
		{
			if (image_ != null)
			{
				if (((RadioButton)sender).Name.Contains("Maximum")) image_.SetPaletteHighThreshold(st_max_);
				else if (((RadioButton)sender).Name.Contains("Mean")) image_.SetPaletteHighThreshold(st_mean_);
				else if (((RadioButton)sender).Name.Contains("Median")) image_.SetPaletteHighThreshold(st_median_);
				else if (((RadioButton)sender).Name.Contains("Mode")) image_.SetPaletteHighThreshold(st_mode_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		private void FormHistogram_KeyPress(object sender, KeyPressEventArgs e)
		{
			if (image_ != null && e.KeyChar == Convert.ToChar(Keys.Escape))
			{
				image_.SetPolygonEnabled(false);
			}
		}

		#endregion Event Handlers

		private void chart_Click(object sender, EventArgs e)
		{
			UpdateHistogram(polygon_);
		}

		private void checkBox_MaxPalette_CheckedChanged(object sender, EventArgs e)
		{
			radioButton_Max.Enabled = checkBox_MaxPalette.Checked;
			radioButton_Mean.Enabled = checkBox_MaxPalette.Checked;
			radioButton_Median.Enabled = checkBox_MaxPalette.Checked;
			radioButton_Mode.Enabled = checkBox_MaxPalette.Checked;
			if (image_ != null)
			{
				if (checkBox_MaxPalette.Checked)
				{
					bak_palette_max_ = image_.GetHighThreshold();
					if (radioButton_Max.Checked) image_.SetPaletteHighThreshold(st_max_);
					else if (radioButton_Mean.Checked) image_.SetPaletteHighThreshold(st_mean_);
					else if (radioButton_Median.Checked) image_.SetPaletteHighThreshold(st_median_);
					else if (radioButton_Mode.Checked) image_.SetPaletteHighThreshold(st_mode_);
				}
				else image_.SetPaletteHighThreshold(bak_palette_max_);
			}
		}

		private void checkBox_MinPalette_CheckedChanged(object sender, EventArgs e)
		{
			if (image_ != null)
			{
				if (checkBox_MinPalette.Checked)
				{
					bak_palette_min_ = image_.GetLowThreshold();
					image_.SetPaletteLowThreshold(st_min_);
				}
				else image_.SetPaletteLowThreshold(bak_palette_min_);
			}

		}
		//------------------------------------------------------------------------------
		/**

		*/
		//------------------------------------------------------------------------------
		private void Threshold_Percent_Changed(object sender, EventArgs e)
		{
			//bool gui_control_enabled = gui_control_enabled_;
			//bool threshold_enabled = threshold_.Enabled;

			//if (gui_control_enabled_)
			{
				//gui_control_enabled_ = false;
				//threshold_.Enabled = false;
				if (checkBox_EnableReference.Checked) image_.SetPolygonThreshold((float)threshold_.Value + st_ref_);
				else image_.SetPolygonThreshold((float)threshold_.Value);
				UpdateHistogram();
				//threshold_.Enabled = threshold_enabled;
				//gui_control_enabled_ = gui_control_enabled;
			}
		}

		private void button_NewPolygon_Click(object sender, EventArgs e)
		{
			if (image_ != null) image_.SetPolygonEnabled(true);
			MessageBox.Show("Please, select the area in the image with the 'Left Buttom' for each polygon point and 'Right Button' to end", "Select Image Area", MessageBoxButtons.OK, MessageBoxIcon.Information);
		}

		private void button_CopyReference_Click(object sender, EventArgs e)
		{
			st_ref_min_ = st_min_;
			st_ref_max_ = st_max_;
			st_ref_mean_ = st_mean_;
			st_ref_median_ = st_median_;
			st_ref_mode_ = st_mode_;
			st_ref_variance_ = st_variance_;
			st_ref_standard_deviation_ = st_standard_deviation_;
			textBox_RefMin.Text = String.Format("{0:0.#} {1}", st_ref_min_, image_.UnitValue);
			textBox_RefMax.Text = String.Format("{0:0.#} {1}", st_ref_max_, image_.UnitValue);
			textBox_RefMean.Text = String.Format("{0:0.#} {1}", st_ref_mean_, image_.UnitValue);
			textBox_RefMedian.Text = String.Format("{0:0.#} {1}", st_ref_median_, image_.UnitValue);
			textBox_RefMode.Text = String.Format("{0:0.#} {1}", st_ref_mode_, image_.UnitValue);
			textBox_RefStdDev.Text = String.Format("{0:0.#}", st_ref_standard_deviation_);

			reference_copied_ = checkBox_EnableReference.Enabled = true;
			if (checkBox_EnableReference.Checked)
			{
				UpdateReference();
				Threshold_Percent_Changed(sender, e);
			}
		}

		private void checkBox_EnableReference_CheckedChanged(object sender, EventArgs e)
		{
			bool gui_control_enabled = gui_control_enabled_;

			if (gui_control_enabled_)
			{
				gui_control_enabled_ = false;
				radioButton_RefMin.Enabled = ((CheckBox)sender).Checked;
				radioButton_RefMax.Enabled = ((CheckBox)sender).Checked;
				radioButton_RefMean.Enabled = ((CheckBox)sender).Checked;
				radioButton_RefMedian.Enabled = ((CheckBox)sender).Checked;
				radioButton_RefMode.Enabled = ((CheckBox)sender).Checked;
				threshold_.Value = 0;
				UpdateReference();
				Threshold_Percent_Changed(sender, e);
				gui_control_enabled_ = gui_control_enabled;
			}
		}
		private void radioButtonReference_Changed(object sender, EventArgs e)
		{
			UpdateReference();
			Threshold_Percent_Changed(sender, e);
		}

		private void dataGridView_CellContentClick(object sender, DataGridViewCellEventArgs e)
		{

		}

		private void dataGridView_SelectionChanged(object sender, EventArgs e)
		{
			if (dataGridView.SelectedRows.Count > 0)
			{
				polygon_.ResetSelectedArea();
				foreach (DataGridViewRow item in dataGridView.SelectedRows)
					polygon_.SelectedAreaPixel(true, item.Index);
			}
		}

		private void FormHistogram_Load(object sender, EventArgs e)
		{
			this.BringToFront();
			this.Focus();
			this.KeyPreview = true;
			//this.KeyDown += new KeyEventHandler(Form1_KeyDown);
		}
	}
}
