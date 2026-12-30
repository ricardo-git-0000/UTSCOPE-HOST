using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.Text.RegularExpressions;
using System.Windows.Forms;

namespace WinControl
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

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private decimal Constrain(decimal value)
		{
			if (value < Minimum)
			{
				value = Minimum;
			}

			if (value > Maximum)
			{
				value = Maximum;
			}

			return value;
		}

		#endregion Private Methods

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
		char sepdec;

			for (flag_end = false, i = 0; !flag_end && i < this.Text.Length; i++)
            {
                if (this.Text[i] == ',' || this.Text[i] == '.' || this.Text[i] == '-') str += Convert.ToString(this.Text[i]);
                else if (this.Text[i] >= '0' && this.Text[i] <= '9') str += Convert.ToString(this.Text[i]);
                else flag_end = true;
            }
            if (str.Length > 0)
            {
				sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
				if (decimal.TryParse(str.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out value)) result = true;
				//if (decimal.TryParse(str, out value)) result = true;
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

			//decimal value = 0;

			if (e.KeyCode == Keys.Delete) // Enter Key
			{
				//update_edit_text_enabled_ = false;
				esc_key_pressed_ = false;
				external_event_enabled_ = true;
			}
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
                //update_edit_text_enabled_ = false;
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
			ValueChanged -= UnitValueChanged;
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
					external_event_enabled_ = false;
					external_event_handle_(sender, e);
					external_event_enabled_ = true;
				}
			}
            esc_key_pressed_ = false;
			ValueChanged += UnitValueChanged;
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
            //update_edit_text_enabled_ = true;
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

			result = Convert.ToInt32(TextRenderer.MeasureText(str, Font).Width);

			if (value_to_view_ != null) value = value_to_view_();
			else if (value_to_view_p_ != null) value = value_to_view_p_(Minimum);
			else value = Minimum;

			if (Unit == null || Unit == "") str = String.Format(nfi, format_, value);
			else str = String.Format(nfi, format_, value) + " " + Unit;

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
		protected static String GetKey(int delta_)
		{
			String key = (delta_ < 0) ? DownKey : UpKey;
			return key;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		protected new void ParseEditText()
		{
			try
			{
				// The only difference of this methods to the base one is that text is replaced directly
				// with the property Text instead of using the regex.
				// We now that the only characters that may be on the textbox are from the unit we provide.
				// because the NumericUpDown handles invalid input from user for us.
				// This is where the magic happens. This regex will match all characters from the unit
				// (so your unit cannot have numbers). You can change this regex to fill your needs
				var regex = new Regex($@"[^(?!{Unit} )]+");
				var match = regex.Match(Text);

				if (match.Success)
				{
					var text = match.Value;

					// VSWhidbey 173332: Verify that the user is not starting the string with a "-"
					// before attempting to set the Value property since a "-" is a valid character with
					// which to start a string representing a negative number.
					if (!string.IsNullOrEmpty(text) && !(text.Length == 1 && text == "-"))
					{
						if (Hexadecimal)
						{
							Value = Constrain(Convert.ToDecimal(Convert.ToInt32(Text, 16)));
						}
						else
						{
							Value = Constrain(Decimal.Parse(text, CultureInfo.CurrentCulture));
						}
					}
				}
			}
			catch
			{
				// Leave value as it is
			}
			finally
			{
				UserEdit = false;
			}
		}       
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		protected override void ValidateEditText()
		{
			//try
			//{
			//	var txt = this.Text;
			//if (!Controls[0].Visible) return;
			//if (!string.IsNullOrEmpty(txt))
			//{
			//	if (txt.StartsWith("0x")) txt = txt.Substring(2);
			//	var value = Convert.ToDecimal(Convert.ToInt32(txt, 16));
			//	value = Math.Max(value, this.Minimum);
			//	value = Math.Min(value, this.Maximum);
			//	this.Value = value;
			//}
			//}
			//catch { }
			//base.UserEdit = false;
			//UpdateEditText();

			if (!Controls[0].Visible) return;
			if (!debounce_) //I had to use a debouncer because any time you update the 'this.Text' field it calls this method.
			{
				debounce_ = true; //Make sure we don't create a stack overflow.
				if (!string.IsNullOrEmpty(Text))
				{
					ParseEditText(); //Carry on with the normal checks.
					UpdateEditText();
				}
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
		char sepdec;

			// Append the units to the end of the numeric value
			if (update_edit_text_enabled_)
			{
				update_edit_text_enabled_ = false;
				if (value_to_view_ != null) value_view_ = value_to_view_();
				else if (value_to_view_p_ != null) value_view_ = value_to_view_p_(this.Value);
				else value_view_ = this.Value;

				external_event_enabled_ = false;

				nfi = new CultureInfo("es-ES").NumberFormat;
				nfi.CurrencyGroupSeparator = ".";
				nfi.NumberDecimalSeparator = ",";
				str = String.Format(nfi, format_, value_view_);

				sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
				//if ((value_to_view_ == null && value_to_view_p_ == null) && decimal.TryParse(str, NumberStyles.Any, nfi, out value_text))
				if ((value_to_view_ == null && value_to_view_p_ == null) && decimal.TryParse(str.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out value_text))
				{
					if (value_text > this.Minimum && value_text < this.Maximum) this.Value = value_text;
				}
				if (Unit == null || Unit == "") str = String.Format(nfi, format_, value_view_);
				else str = String.Format(nfi, format_, value_view_) + " " + Unit;
				//if (Unit == null || Unit == "") str = value_view_.ToString();
				//else str = value_view_.ToString();// + " " + Unit;
				this.Text = str;

				external_event_enabled_ = true;
				update_edit_text_enabled_ = true;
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

	public class GUIControl
	{
		#region Constants

		public const String MAIN_CONTROL_NAME = "control_main";
		public const String gui_ALIGN_HORIZONTAL = "/AlignHorizontal";
		public const String gui_ALIGN_VERTICAL = "/AlignVertical";

		#endregion Constants

		#region Fields

		private Int32 left_ = 0;
		private Int32 top_ = 0;
		private Int32 right_ = 0;
		private Int32 bottom_ = 0;
		private Int32 width_ = 0;
		private Int32 height_ = 0;
		private Int32 control_width_ = 110;
		private Int32 control_height_ = 65;
		private Int32 panel_value_left_ = 5;
		private Int32 panel_value_right_ = 5;
		private Int32 panel_value_up_ = 15;
		private Int32 step_margin_ = 5;

		private List<float> step_values_ = new List<float>();
		private Int32 step_index_ = 0;

		private String unit_ = "";
		private Int32 decimal_places_ = 0;
		private String format_ = String.Format("N{0}", 0);

		private GroupBox group_box_ = null;
		private Panel panel_control_ = null;
		private Label step_ = null;
		private Panel panel_value_ = null;
		private NumericUpDownUnit value_ = null;
		private TextBox value_text_ = null;

		private Font font_title_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
		private Color color_title_ = Color.CornflowerBlue;
		private Font font_value_ = new Font("Microsoft Sans Serif", 10, FontStyle.Bold);//, GraphicsUnit.Pixel);
		private Font font_step_ = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);//, GraphicsUnit.Pixel);
		private Color color_step_ = Color.SlateGray;
		private Color color_step_font_ = Color.Yellow;
		private Int32 scroll_height_ = 20;

		private HScrollBar h_scroll_bar_ = null;

		private bool external_event_enabled_ = true;

		private Int32 maximum_width_step_ = 0;
		private bool scroll_event_enabled_ = true;

		#endregion Fields

		#region Properties

		public String Unit { get => unit_; }
		public Int32 Right { get => right_; }
		public Int32 Bottom { get => bottom_; }
		public Int32 Width { get => width_; }
		public Int32 Height { get => height_; }
		public decimal Value { get => value_.Value; }
		public Int32 Precision { get => value_.DecimalPlaces; }
		public Font TitleFont { get => group_box_.Font; set => group_box_.Font = value; }
		public Color TitleColor { get => group_box_.ForeColor; set => group_box_.ForeColor = value; }
		public Int32 StepIndex { get => step_index_; }

		public decimal ValueView { get => value_.ValueView; }

		//public System.EventHandler OnChange { set => value_.ValueChanged += value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public GUIControl (	Control.ControlCollection main_control, 
                            String parameter_name, 
                            String unit, 
                            Int32 left, 
                            Int32 top, 
                            float minimum,
                            float maximum,
                            Int32 decimal_places=0,
                            bool group_box_enabled=true,
							bool updown_enabled = true,
							bool value_edit_enabled = true,
							bool scroll_bar_enabled = false,
							Int32 control_width=-1,
							Int32 control_height=-1)
        {
            unit_ = unit;
            decimal_places_ = decimal_places;
            left_ = left;
            top_ = top;
			if (control_width > 0) control_width_ = control_width;
			if (control_height > 0) control_height_ = control_height;

			if (group_box_enabled)
            {
                group_box_ = new GroupBox
                {
                    Dock = DockStyle.None,
                    Name = MAIN_CONTROL_NAME,
                    Font = font_title_,
                    ForeColor = color_title_,
                    Text = parameter_name,
                    Height = control_height_,
                    Width = control_width_,
                    Location = new Point(left_, top_),
                    TabIndex = 0,
                    TabStop = false
                };
                main_control.Add(group_box_);
            }
            else
            {
                panel_value_left_ = left_;
                panel_value_up_ = top_;
            }

            panel_control_ = new Panel
            {
                Dock = DockStyle.None,
                Name = "panel_control_",
                //BackColor = Color.Aqua,
                BorderStyle = BorderStyle.Fixed3D,
                Width = control_width_ - panel_value_left_ - panel_value_right_,
                //Width = group_box_.Width - panel_value_left_ - panel_value_right_,
                //Height = group_box_.Height - panel_value_up_ - panel_value_down_,
                Location = new Point(panel_value_left_, panel_value_up_),
                TabIndex = 0,
                TabStop = false
            };
			if (group_box_ != null) group_box_.Controls.Add(panel_control_);
			else
			{
				panel_control_.Name = MAIN_CONTROL_NAME;
				main_control.Add(panel_control_);
			}

			if (updown_enabled)
			{
				step_ = new Label
				{
					Dock = DockStyle.Fill,
					Name = "step_",
					Text = "step",
					Font = font_step_,
					//Height = font_step_.Height,
					BackColor = color_step_,
					ForeColor = color_step_font_,
					AutoSize = false,
					//Location = new Point(value_.Location.X, value_.Location.Y + value_.Height),
					//Width = value_.Width,               
					//Text = "Step 0,5 mm",
					TextAlign = ContentAlignment.MiddleCenter,
					BorderStyle = BorderStyle.None,
					TabIndex = 0,
					TabStop = false
				};
				step_.MouseDown += Step_MouseDown;
				panel_control_.Controls.Add(step_);
			}
			else step_ = null;

			//panel_value_ = new Panel
			//{
			//	Dock = DockStyle.Top,
			//	Name = "panel_value_",
			//	//BackColor = Color.Aqua,
			//	BorderStyle = BorderStyle.Fixed3D,
			//	//Width = control_width_ - panel_value_left_ - panel_value_right_,
			//	//Width = group_box_.Width - panel_value_left_ - panel_value_right_,
			//	//Height = group_box_.Height - panel_value_up_ - panel_value_down_,
			//	//Location = new Point(panel_value_left_, panel_value_up_),
			//	TabIndex = 0,
			//	TabStop = false
			//};
			//panel_control_.Controls.Add(panel_value_);

			value_ = new NumericUpDownUnit
            {
                Dock = DockStyle.Top,
                Name = "value_",
                BorderStyle = BorderStyle.None,
                Font = font_value_,
                TextAlign = HorizontalAlignment.Center,
                DecimalPlaces = decimal_places_,
                ThousandsSeparator = false,
                //BackColor = Color.AliceBlue,
                //Height = title_font_.Height + 4,
                //Location = new Point(2, 2),                
                //BorderStyle = BorderStyle.Fixed3D,
                Minimum = Convert.ToDecimal(minimum),
                Maximum = Convert.ToDecimal(maximum),
                TabIndex = 0,
                TabStop = false,
				ReadOnly = !value_edit_enabled,
				Width = 20, 
            };
            if (unit == null || unit == "") value_.Unit = "";
            else value_.Unit = " " + unit;
            value_.SetPrecision(value_.DecimalPlaces);

			if (value_edit_enabled)
			{
				value_.KeyPress += value_.UnitKeyPress;
				value_.KeyDown += value_.UnitKeyDown;
			}
			value_.Leave += value_.UnitLeave;
            value_.ValueChanged += value_.UnitValueChanged;
			value_.ArrowWidth(value_.Height);

            value_.Value = value_.Minimum;
            value_.UpdateText();
			panel_control_.Controls.Add(value_);

			//value_text_ = new TextBox
			//{
			//	Dock = DockStyle.Fill,
			//	Name = "value_text_",
			//	BorderStyle = BorderStyle.None,
			//	Font = font_value_,
			//	TextAlign = HorizontalAlignment.Center,
			//	TabIndex = 0,
			//	TabStop = false,
			//	ReadOnly = !value_edit_enabled,
			//};
			//panel_value_.Controls.Add(value_text_);

			if (!updown_enabled)
			{
				//value_.Enabled = false; no se
				value_.Dock = DockStyle.None;
				value_.Left = 0;
				value_.Top = 0;
				//value_.Width = panel_control_.Width + value_.Controls[0].Width;
				value_.Controls[0].Visible = false;
				//if (updown_enabled)
				//{
				//	step_.Dock = DockStyle.None;
				//	step_.Top = value_.Bottom;
				//	step_.Left = value_.Left;
				//	step_.Width = panel_control_.Width - 4;
				//	step_.Height = panel_control_.Height - value_.Height - 4;
				//}
			}

			if (scroll_bar_enabled)
			{
				h_scroll_bar_ = new HScrollBar
				{
					Name = "panel_title_",
					TabIndex = 0,
					TabStop = false,
					Height = scroll_height_,
					Minimum = Convert.ToInt32(minimum),
					Maximum = Convert.ToInt32(maximum),
				};
				h_scroll_bar_.ValueChanged += new EventHandler(ScrollBarChanged);
				//h_scroll_bar_.Validating += new System.ComponentModel.CancelEventHandler(ScrollBarChanged);
				panel_control_.Controls.Add(h_scroll_bar_);
				if (value_.Dock == DockStyle.Top) h_scroll_bar_.Dock = DockStyle.Fill;
				else
				{
					h_scroll_bar_.Dock = DockStyle.None;
					h_scroll_bar_.Top = value_.Bottom;
					h_scroll_bar_.Left = value_.Left;
					//h_scroll_bar_.Width = panel_control_.Width - 4;
					//h_scroll_bar_.Height = panel_control_.Height - value_.Height - 4;
				}
				h_scroll_bar_.Minimum = Convert.ToInt32(minimum);
				h_scroll_bar_.Maximum = Convert.ToInt32(maximum);
				h_scroll_bar_.SmallChange = 1;
				h_scroll_bar_.LargeChange = 1;
				//h_scroll_bar_.LargeChange = Convert.ToInt32((h_scroll_bar_.Maximum - h_scroll_bar_.Minimum) / 5);
				//if (h_scroll_bar_.LargeChange <= 0) h_scroll_bar_.LargeChange = 1;
			}
			else h_scroll_bar_ = null;

			Resize();

			//panel_control_.Height = value_.Height + font_step_.Height + 2 * step_margin_;
			//data_int = value_.MaximumWidth;
			//panel_control_.Width = data_int > panel_control_.Width ? data_int : panel_control_.Width;
			//if (group_box_ != null)
			//{
			//	height_ = panel_control_.Height + panel_value_up_ + panel_value_down_;
			//	group_box_.Height = height_;
			//	group_box_.Width = panel_control_.Width + panel_control_.Left + 2 > group_box_.Width ? panel_control_.Width + panel_control_.Left + 2 : group_box_.Width;
			//	width_ = group_box_.Width;
			//}
			//else
			//{
			//	height_ = panel_control_.Height;
			//	width_ = panel_control_.Width; 
			//}
			//right_ = left_ + width_;
			//bottom_ = top_ + height_;
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetSize(Int32 size_value, Int32 size_step, Int32 height_scroll)
		{
			if (size_value > 0 && value_ != null)
			{
				value_.Font = new Font(value_.Font.FontFamily, size_value);
				value_.GetMaximumWidth();
			}
			if (size_step > 0 && step_ != null) step_.Font = new Font(step_.Font.FontFamily, size_step);
			if (height_scroll > 0 && h_scroll_bar_ != null) h_scroll_bar_.Height = height_scroll;			
			Resize();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnit(String unit)
		{
			unit_ = unit;
			Resize();
			value_.Unit = unit;
			value_.UpdateText();
			if (step_ != null)
				step_.Text = "Step " + step_values_[step_index_].ToString(String.Format("N{0}", decimal_places_)) + " " + unit_;

		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void AlignHorizontal(bool data = true)
		{
			if (group_box_ != null)
			{
				if (group_box_.Name.Contains(gui_ALIGN_VERTICAL))
					group_box_.Name = data ? MAIN_CONTROL_NAME + gui_ALIGN_HORIZONTAL + gui_ALIGN_VERTICAL : MAIN_CONTROL_NAME + gui_ALIGN_VERTICAL;
				else group_box_.Name = data ? MAIN_CONTROL_NAME + gui_ALIGN_HORIZONTAL : MAIN_CONTROL_NAME;
			}
			else if (panel_control_ != null)
			{
				if (panel_control_.Name.Contains(gui_ALIGN_VERTICAL))
					panel_control_.Name = data ? MAIN_CONTROL_NAME + gui_ALIGN_HORIZONTAL + gui_ALIGN_VERTICAL : MAIN_CONTROL_NAME + gui_ALIGN_VERTICAL;
				else panel_control_.Name = data ? MAIN_CONTROL_NAME + gui_ALIGN_HORIZONTAL : MAIN_CONTROL_NAME;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void AlignVertical(bool data = true)
		{
			if (group_box_ != null)
			{
				if (group_box_.Name.Contains(gui_ALIGN_HORIZONTAL))
					group_box_.Name = data ? MAIN_CONTROL_NAME + gui_ALIGN_VERTICAL + gui_ALIGN_HORIZONTAL : MAIN_CONTROL_NAME + gui_ALIGN_HORIZONTAL;
				else group_box_.Name = data ? MAIN_CONTROL_NAME + gui_ALIGN_VERTICAL : MAIN_CONTROL_NAME;
			}
			else if (panel_control_ != null)
			{
				if (panel_control_.Name.Contains(gui_ALIGN_HORIZONTAL))
					panel_control_.Name = data ? MAIN_CONTROL_NAME + gui_ALIGN_VERTICAL + gui_ALIGN_HORIZONTAL : MAIN_CONTROL_NAME + gui_ALIGN_HORIZONTAL;
				else panel_control_.Name = data ? MAIN_CONTROL_NAME + gui_ALIGN_VERTICAL : MAIN_CONTROL_NAME;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Resize()
		{
			String str;
			Int32 data_int;

			if (step_ != null)
			{
				maximum_width_step_ = 0;
				foreach (float item in step_values_)
				{
					str = "Step " + item.ToString(String.Format("N{0}", decimal_places_)) + " " + unit_;
					data_int = Convert.ToInt32(TextRenderer.MeasureText(str, step_.Font).Width);
					maximum_width_step_ = data_int > maximum_width_step_ ? data_int : maximum_width_step_;
				}
				maximum_width_step_ += 5;
			}

			if (step_ == null && h_scroll_bar_ != null)
				panel_control_.Height = value_.Height + h_scroll_bar_.Height + 3;
			else panel_control_.Height = value_.Height + step_.Font.Height + 2 * step_margin_;
			panel_control_.Width = value_.MaximumWidth;// > panel_control_.Width ? value_.MaximumWidth : panel_control_.Width;
			panel_control_.Width = maximum_width_step_ > panel_control_.DisplayRectangle.Width ? maximum_width_step_ : panel_control_.DisplayRectangle.Width;
			panel_control_.Width -= panel_control_.Left;
			if (!value_.Controls[0].Visible) value_.Width = panel_control_.Width + value_.Controls[0].Width - panel_control_.Left;
			if (h_scroll_bar_ != null)
			{
				h_scroll_bar_.Width = panel_control_.Width - 4;
				if (h_scroll_bar_.Dock == DockStyle.None)
				{
					h_scroll_bar_.Top = value_.Bottom;
					h_scroll_bar_.Left = value_.Left;
				}
			}

			if (group_box_ != null)
			{
				panel_control_.Top = group_box_.DisplayRectangle.Top;
				height_ = panel_control_.Bottom + panel_control_.Left;// panel_control_.Height + panel_value_up_ + panel_value_down_;
				group_box_.Height = height_;
				group_box_.Width = panel_control_.Width + 2 * panel_control_.Left;// > group_box_.Width ? panel_control_.Width + panel_control_.Left + 2 : group_box_.Width;
				data_int = Convert.ToInt32(TextRenderer.MeasureText(group_box_.Text, group_box_.Font).Width) + 5 * group_box_.DisplayRectangle.Left;
				if (group_box_.DisplayRectangle.Width < data_int)
				{
					group_box_.Width = data_int + group_box_.DisplayRectangle.Left;
					panel_control_.Width = group_box_.Width - 2 * panel_control_.Left;// group_box_.DisplayRectangle.Width - panel_control_.Left;
					if (!value_.Controls[0].Visible) value_.Width = panel_control_.Width + value_.Controls[0].Width - panel_control_.Left;
					if (h_scroll_bar_ != null)
					{
						h_scroll_bar_.Width = panel_control_.Width - 4;
						if (h_scroll_bar_.Dock == DockStyle.None)
						{
							h_scroll_bar_.Top = value_.Bottom;
							h_scroll_bar_.Left = value_.Left;
						}
					}
				}
				width_ = group_box_.Width;
			}
			else
			{
				height_ = panel_control_.Height;
				width_ = panel_control_.Width;
			}
			right_ = left_ + width_;
			bottom_ = top_ + height_;
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public void Left(Int32 data)
		{
			if (group_box_ != null) group_box_.Left = data;
			else if (panel_control_ != null) panel_control_.Left = data;
			left_ = data;
			Resize();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 Left()
		{
			if (group_box_ != null) return group_box_.Left;
			else if (panel_control_ != null) return panel_control_.Left;
			else return 0;
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public void Top(Int32 data)
		{
			if (group_box_ != null) group_box_.Top = data;
			else if (panel_control_ != null) panel_control_.Top = data;
			top_ = data;
			Resize();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 Top()
		{
			if (group_box_ != null) return group_box_.Top;
			else if (panel_control_ != null) return panel_control_.Top;
			else return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Scroll_RightToLeft(bool data)
		{
			if (h_scroll_bar_ != null) h_scroll_bar_.RightToLeft = data ? RightToLeft.Yes : RightToLeft.No;
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void Steps(List<float> step_values)
        {
			//String str;
			//Int32 data_int;

            step_values_.Clear();
            step_values_.AddRange(step_values);
            step_index_ = 0;
			if (step_ != null)
				step_.Text = "Step " + step_values_[step_index_].ToString(String.Format("N{0}", decimal_places_)) + " " + unit_;
            value_.Increment = Convert.ToDecimal(step_values_[step_index_]);

			if (step_ != null)
			{
				//maximum_width_step_ = 0;
				//foreach (float item in step_values)
				//{
				//	str = "Step " + item.ToString(String.Format("N{0}", decimal_places_)) + " " + unit_;
				//	data_int = Convert.ToInt32(TextRenderer.MeasureText(str, step_.Font).Width);
				//	maximum_width_step_ = data_int > maximum_width_step_ ? data_int : maximum_width_step_;
				//}
				//maximum_width_step_ += 5;
				Resize();
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetValue(decimal data)
        {
		String str;
		decimal value_text;
		char sepdec;

			if (data < value_.Minimum) data = value_.Minimum;
            if (data > value_.Maximum) data = value_.Maximum;

			NumberFormatInfo nfi = new CultureInfo("es-ES").NumberFormat;
			nfi.CurrencyGroupSeparator = ".";
			nfi.NumberDecimalSeparator = ",";
			str = String.Format(nfi, value_.Format, data);
			sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
			if (value_.GetValueToView == null && decimal.TryParse(str.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out value_text))
			//if (value_.GetValueToView == null && decimal.TryParse(str, NumberStyles.Any, nfi, out value_text))
			{
				if (value_text > value_.Minimum && value_text < value_.Maximum) value_.Value = value_text;
				else value_.Value = data;
			}
			else value_.Value = data;

			value_.UpdateText();

			if (h_scroll_bar_ != null)
			{
				external_event_enabled_ = false;
				h_scroll_bar_.Value = Convert.ToInt32(value_.Value);
				external_event_enabled_ = true;
			}
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void SetPrecision(Int32 data)
        {
            if (data < 0) data = 0;
            decimal_places_ = data;
            //value_.DecimalPlaces = decimal_places_;
            value_.SetPrecision(decimal_places_);
            if (step_ != null && step_values_.Count > step_index_)
                step_.Text = "Step " + step_values_[step_index_].ToString(String.Format("N{0}", decimal_places_)) + " " + unit_;
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetRange(decimal minimum, decimal maximum)
		{
			value_.Minimum = minimum;
			value_.Maximum = maximum;
			if (value_.Value < value_.Minimum) value_.Value = value_.Minimum;
			if (value_.Value > value_.Maximum) value_.Value = value_.Maximum;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Enabled(bool data)
        {
            value_.Enabled = data;
			if (step_ != null) step_.Enabled = data;
			if (h_scroll_bar_ != null) h_scroll_bar_.Enabled = data;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetStepIndex(Int32 data)
		{
			if (data >= 0 && data < step_values_.Count) step_index_ = data;
			if (step_ != null) step_.Text = "Step " + step_values_[step_index_].ToString(String.Format("N{0}", decimal_places_)) + " " + unit_;
			value_.Increment = Convert.ToDecimal(step_values_[step_index_]);
		}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ScrollBarChanged(object sender, EventArgs e)
		{
			h_scroll_bar_.ValueChanged -= ScrollBarChanged;
			if (scroll_event_enabled_)
			{
				scroll_event_enabled_ = false;
				if (external_event_enabled_)
					SetValue(Convert.ToDecimal(h_scroll_bar_.Value));
				scroll_event_enabled_ = true;
			}
			h_scroll_bar_.ValueChanged += ScrollBarChanged;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void OnChangeEvent(EventHandler handle)
		{
			if (external_event_enabled_)
				value_.OnChangeEvent(handle);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void ValueToView(Func<decimal> value_to_view)//EventHandler handle)
		{
			value_.ValueToView(value_to_view);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void ValueToView(Func<decimal, decimal> value_to_view)//EventHandler handle)
		{
			value_.ValueToView(value_to_view);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void Step_MouseDown(object sender, MouseEventArgs e)
		{
			value_.UpdateEditTextEnabled();
			if (e.Button == MouseButtons.Left)
			{
				step_index_++;
				if (step_index_ >= step_values_.Count) step_index_ = 0;
			}
			else
			{
				step_index_--;
				if (step_index_ < 0) step_index_ = step_values_.Count - 1;
			}
			if (step_ != null) step_.Text = "Step " + step_values_[step_index_].ToString(String.Format("N{0}", decimal_places_)) + " " + unit_;
			value_.Increment = Convert.ToDecimal(step_values_[step_index_]);
		}

		#endregion Event Handlers

	}
}
