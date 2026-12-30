using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Imaging;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using UTGraph.TOOLS;

namespace UTGraph
{
	public class CSignalMeasure
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		private Color color_pen_ = Color.Black;
		private Panel panel_measure_ = null;
		private ContextMenuStrip menu_measure_ = null;

		private CMeasure sample_raw_ = null;
		private CMeasure amplitude_raw_ = null;
		private List<CMeasure> sample_value_ = new List<CMeasure>();
		private List<CMeasure> amplitude_value_ = new List<CMeasure>();

		private bool raw_data_measure_ = false;

		#endregion Fields

		#region Properties

		public Panel PanelMeasure { get => panel_measure_; }
		public CMeasure SampleRaw { get => sample_raw_; }
		public CMeasure AmplitudeRaw { get => amplitude_raw_; }
		public List<CMeasure> AmplitudeValue { get => amplitude_value_; }
		public List<CMeasure> SampleValue { get => sample_value_; }
		public bool RawDataMeasure { get => raw_data_measure_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CSignalMeasure()
        {
			sample_raw_ = new CMeasure("Sample", "", 0);
			amplitude_raw_ = new CMeasure("AD Value", "", 0);

			panel_measure_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_measure_",
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};
			UpdatePanelMeasure();
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetRawDataMeasure(bool data)
		{
			raw_data_measure_ = data;
			if (!data)
			{
				AmplitudeRawMeasureEnabled(false);
				SampleRawMeasureEnabled(false);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font SampleRawMeasureFont()
		{
			if (sample_raw_ != null) return sample_raw_.label_.Font;
			return null;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font AmplitudeRawMeasureFont()
		{
			if (amplitude_raw_ != null) return amplitude_raw_.label_.Font;
			return null;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font SampleMeasureFont(String name)
		{
			Int32 i;
			Font result = null;
			bool flag_find = false;

			if (sample_value_ != null)
			{
				for (i = 0; !flag_find && i < sample_value_.Count; i++)
				{
					if (sample_value_[i].name_ == name)
					{
						result = sample_value_[i].label_.Font;
						flag_find = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Font AmplitudeMeasureFont(String name)
		{
			Int32 i;
			Font result = null;
			bool flag_find = false;

			if (sample_value_ != null)
			{
				for (i = 0; !flag_find && i < amplitude_value_.Count; i++)
				{
					if (amplitude_value_[i].name_ == name)
					{
						result = amplitude_value_[i].label_.Font;
						flag_find = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SampleRawMeasureFont(Font font)
		{
			if (sample_raw_ != null && font != null)
			{ 
				sample_raw_.label_.Font = font;
				UpdatePanelMeasure();
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void AmplitudeRawMeasureFont(Font font)
		{
			if (amplitude_raw_ != null && font != null)
			{
				amplitude_raw_.label_.Font = font;
				UpdatePanelMeasure();
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SampleMeasureFont(String name, Font font)
		{
			Int32 i;
			bool flag_find = false;

			if (font == null || name == null) return false;
			if (sample_raw_ != null && sample_raw_.Name == name)
			{
				sample_raw_.label_.Font = font;
				flag_find = true;
			}

			if (!flag_find && sample_value_ != null && font != null)
			{
				for (i = 0; !flag_find && i < sample_value_.Count; i++)
				{
					if (sample_value_[i].Name == name)
					{
						sample_value_[i].label_.Font = font;
						flag_find = true;
					}
				}
				if (flag_find) UpdatePanelMeasure();
			}
			return flag_find;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool AmplitudeMeasureFont(String name, Font font)
		{
			Int32 i;
			bool flag_find = false;

			if (font == null || name == null) return false;
			if (amplitude_raw_ != null && amplitude_raw_.Name == name)
			{
				amplitude_raw_.label_.Font = font;
				flag_find = true;
			}

			if (!flag_find && amplitude_value_ != null && font != null)
			{
				for (i = 0; !flag_find && i < amplitude_value_.Count; i++)
				{
					if (amplitude_value_[i].name_ == name)
					{
						amplitude_value_[i].label_.Font = font;
						flag_find = true;
					}
				}
				if (flag_find) UpdatePanelMeasure();
			}
			return flag_find;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SampleRawMeasureEnabled()
		{
			if (sample_raw_ != null) return sample_raw_.enabled_;
			return false;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool AmplitudeRawMeasureEnabled()
		{
			if (amplitude_raw_ != null) return amplitude_raw_.enabled_;
			return false;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SampleMeasureEnabled(String name, out bool data)
		{
			Int32 i;
			bool flag_find = false;

			data = false;
			if (sample_raw_ != null)
			{
				if (sample_raw_.name_ == name)
				{
					data = sample_raw_.enabled_;
					flag_find = true;
				}
			}

			if (sample_value_ != null)
			{
				for (i = 0; !flag_find && i < sample_value_.Count; i++)
				{
					if (sample_value_[i].name_ == name)
					{
						data = sample_value_[i].enabled_;
						flag_find = true;
					}
				}
			}
			return flag_find;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool AmplitudeMeasureEnabled(String name, out bool data)
		{
			Int32 i;
			bool flag_find = false;

			data = false;
			if (sample_value_ != null)
			{
				for (i = 0; !flag_find && i < amplitude_value_.Count; i++)
				{
					if (amplitude_value_[i].name_ == name)
					{
						data = amplitude_value_[i].enabled_;
						flag_find = true;
					}
				}
			}
			return flag_find;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SampleRawMeasureEnabled(bool data)
		{
			if (sample_raw_ != null)
			{
				if (raw_data_measure_) sample_raw_.enabled_ = data;
				else sample_raw_.enabled_ = false;
				UpdatePanelMeasure();
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void AmplitudeRawMeasureEnabled(bool data)
		{
			if (amplitude_raw_ != null)
			{
				if (raw_data_measure_) amplitude_raw_.enabled_ = data;
				else amplitude_raw_.enabled_ = false;
				UpdatePanelMeasure();
			}
		}	
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool SampleMeasureEnabled(String name, bool data)
		{
			Int32 i;
			bool flag_find = false;

			if (sample_raw_ != null && sample_raw_.Name == name)
			{
				flag_find = true;
				if (raw_data_measure_) sample_raw_.enabled_ = data;
				else sample_raw_.enabled_ = false;
			}

			if (!flag_find && sample_value_ != null)
			{
				for (i = 0; !flag_find && i < sample_value_.Count; i++)
				{
					if (sample_value_[i].name_ == name)
					{
						sample_value_[i].enabled_ = data;
						flag_find = true;
					}
				}
				if (flag_find) UpdatePanelMeasure();
			}
			return flag_find;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool AmplitudeMeasureEnabled(String name, bool data)
		{
			Int32 i;
			bool flag_find = false;

			if (amplitude_raw_ != null && amplitude_raw_.Name == name)
			{
				flag_find = true;
				if (raw_data_measure_) amplitude_raw_.enabled_ = data;
				else amplitude_raw_.enabled_ = false;
			}

			if (!flag_find && sample_value_ != null)
			{
				for (i = 0; !flag_find && i < amplitude_value_.Count; i++)
				{
					if (amplitude_value_[i].name_ == name)
					{
						amplitude_value_[i].enabled_ = data;
						flag_find = true;
					}
				}
				if (flag_find) UpdatePanelMeasure();
			}
			return flag_find;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetColor(Color color)
		{
			color_pen_ = color;
			if (sample_raw_ != null) sample_raw_.Label.ForeColor = color;
			if (amplitude_raw_ != null) amplitude_raw_.Label.ForeColor = color;
			if (sample_value_ != null)
			{
				foreach (CMeasure item in sample_value_) item.Label.ForeColor = color;
			}
			if (amplitude_value_ != null)
			{
				foreach (CMeasure item in amplitude_value_) item.Label.ForeColor = color;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Int32 AddAmplitudeMeasure(String name, String unit, Int32 decimal_places, float min_value, float max_value)
		{
			Int32 i, result = -1;
			bool flag_find = false;

			if (amplitude_value_ != null)
			{
				for (i=0; !flag_find && i < amplitude_value_.Count; i++)
				{
					if (amplitude_value_[i].name_ == name)
					{
						amplitude_value_[i].unit_ = unit;// = new CMeasure(name, unit, decimal_places);
						amplitude_value_[i].decimal_places_ = decimal_places;
						amplitude_value_[i].format_ = String.Format("N{0}", decimal_places);
						amplitude_value_[i].Label.ForeColor = color_pen_;
						amplitude_value_[i].SetRange(min_value, max_value);
						result = i;
						flag_find = true;
					}
				}
				if (!flag_find)
				{
					amplitude_value_.Add(new CMeasure(name, unit, decimal_places));
					amplitude_value_[amplitude_value_.Count - 1].Label.ForeColor = color_pen_;
					amplitude_value_[amplitude_value_.Count - 1].SetRange(min_value, max_value);
					result = amplitude_value_.Count - 1;
				}
				UpdatePanelMeasure();
			}
			if (result < 0) return E.Log(E.INCONSISTENCY);
			else return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public Int32 AddSampleMeasure(String name, String unit, Int32 decimal_places, float min_value, float max_value)
		{
			Int32 i, result = -1;
			bool flag_find = false;

			if (sample_value_ != null)
			{
				for (i = 0; !flag_find && i < sample_value_.Count; i++)
				{
					if (sample_value_[i].name_ == name)
					{
						sample_value_[i].unit_ = unit;// = new CMeasure(name, unit, decimal_places);
						sample_value_[i].decimal_places_ = decimal_places;
						sample_value_[i].format_ = String.Format("N{0}", decimal_places);
						sample_value_[i].Label.ForeColor = color_pen_;
						sample_value_[i].SetRange(min_value, max_value);
						result = i;
						flag_find = true;
					}
				}
				if (!flag_find)
				{
					sample_value_.Add(new CMeasure(name, unit, decimal_places));
					sample_value_[sample_value_.Count - 1].Label.ForeColor = color_pen_;
					sample_value_[sample_value_.Count - 1].SetRange(min_value, max_value);
					result = sample_value_.Count - 1;
				}
				UpdatePanelMeasure();
			}
			if (result < 0) return E.Log(E.INCONSISTENCY);
			else return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetAmplitudeMeasureUnit(String name, String unit)
		{
			Int32 i;
			bool flag_find = false;

			if (amplitude_value_ != null)
			{
				for (i = 0; !flag_find && i < amplitude_value_.Count; i++)
				{
					if (amplitude_value_[i].name_ == name)
					{
						amplitude_value_[i].unit_ = unit;
						flag_find = true;
					}
				}
				UpdatePanelMeasure();
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetRangeRaw(Int32 x_data_min, Int32 x_data_max, Int32 y_data_min, Int32 y_data_max)
		{
			if (sample_raw_ != null) sample_raw_.SetRange(y_data_min, y_data_max);
			if (amplitude_raw_ != null) amplitude_raw_.SetRange(x_data_min, x_data_max);
			UpdatePanelMeasure();
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetSampleRaw(Int32 value)
		{
			if (sample_raw_ != null) sample_raw_.Set((float)value);
			foreach (CMeasure item in sample_value_)
			{
				if (sample_raw_.value_range_ > 0) item.Set((value - sample_raw_.value_min_) / (sample_raw_.value_range_ - 1) * item.value_range_ + item.value_min_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetAmplitudeRaw(Int32 value)
		{
			if (amplitude_raw_ != null)
			{
				amplitude_raw_.Set((float)value);
				foreach (CMeasure item in amplitude_value_)
				{
					if (amplitude_raw_.value_range_ > 0) item.Set((value - amplitude_raw_.value_min_) / amplitude_raw_.value_range_ * item.value_range_ + item.value_min_);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void UpdatePanelMeasure()
		{
		Int32 top_1 = 0, top_2 = 0, height_max_1 = 0, height_max_2 = 0, font_height = 0, left_1 = 0, left_2 = 0;

			if (panel_measure_ == null) return;

			while (panel_measure_.Controls.Count > 0) panel_measure_.Controls.RemoveAt(0);

			if (sample_raw_ != null)
			{
				if (!raw_data_measure_) sample_raw_.Enabled = false;
				if (sample_raw_.Enabled) panel_measure_.Controls.Add(sample_raw_.Label);
			}
			if (amplitude_raw_ != null)
			{
				if (!raw_data_measure_) amplitude_raw_.Enabled = false;
				if (amplitude_raw_.Enabled) panel_measure_.Controls.Add(amplitude_raw_.Label);
			}

			if (sample_value_ != null)
			{
				foreach (CMeasure item in sample_value_)
				{
					if (item.Enabled) panel_measure_.Controls.Add(item.Label);
				}
			}
			if (amplitude_value_ != null)
			{
				foreach (CMeasure item in amplitude_value_)
				{
					if (item.Enabled) panel_measure_.Controls.Add(item.Label);
				}
			}

			if (sample_raw_ != null)
			{
				height_max_1 = Convert.ToInt32(TextRenderer.MeasureText(sample_raw_.Label.Text, sample_raw_.Label.Font).Height);
				if (sample_raw_.Enabled)
				{
					sample_raw_.Label.Left = left_1;
					sample_raw_.Label.Top = top_1;
					left_1 += sample_raw_.GetLabelSizeMax();
					font_height = Convert.ToInt32(TextRenderer.MeasureText(sample_raw_.Label.Text, sample_raw_.Label.Font).Height);
					height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
				}
			}
			if (amplitude_raw_ != null)
			{
				if (amplitude_raw_.Enabled)
				{
					amplitude_raw_.Label.Left = left_1;
					amplitude_raw_.Label.Top = top_1;
					left_1 += amplitude_raw_.GetLabelSizeMax();
					font_height = Convert.ToInt32(TextRenderer.MeasureText(amplitude_raw_.Label.Text, amplitude_raw_.Label.Font).Height);
					height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
				}
			}

			if (sample_value_ != null)
			{
				foreach (CMeasure item in sample_value_)
				{
					if (item.Enabled)
					{
						item.Label.Left = left_1;
						item.Label.Top = top_1;
						left_1 += item.GetLabelSizeMax();
						//font_height = Convert.ToInt32(item.Label.CreateGraphics().MeasureString(item.Label.Text, item.Label.Font).Height);
						font_height = Convert.ToInt32(TextRenderer.MeasureText(item.Label.Text, item.Label.Font).Height);
						height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
					}
				}
			}
			if (amplitude_value_ != null)
			{
				foreach (CMeasure item in amplitude_value_)
				{
					if (item.Enabled)
					{
						item.Label.Left = left_1;
						item.Label.Top = top_1;
						left_1 += item.GetLabelSizeMax();
						//font_height = Convert.ToInt32(item.Label.CreateGraphics().MeasureString(item.Label.Text, item.Label.Font).Height);
						font_height = Convert.ToInt32(TextRenderer.MeasureText(item.Label.Text, item.Label.Font).Height);
						height_max_1 = height_max_1 < font_height ? font_height : height_max_1;
					}
				}
			}

			if (sample_raw_ != null)
			{
				if (sample_raw_.Enabled && sample_raw_.Label.Height < height_max_1) sample_raw_.Label.Top = (height_max_1 - sample_raw_.Label.Height) / 2;
			}
			if (amplitude_raw_ != null)
			{
				if (amplitude_raw_.Enabled && amplitude_raw_.Label.Height < height_max_1) amplitude_raw_.Label.Top = (height_max_1 - amplitude_raw_.Label.Height) / 2;
			}

			if (sample_value_ != null)
			{
				foreach (CMeasure item in sample_value_)
				{
					if (item.Enabled && item.Label.Height < height_max_1) item.Label.Top = (height_max_1 - item.Label.Height) / 2;
				}
			}
			if (amplitude_value_ != null)
			{
				foreach (CMeasure item in amplitude_value_)
				{
					if (item.Enabled && item.Label.Height < height_max_1) item.Label.Top = (height_max_1 - item.Label.Height) / 2;
				}
			}

			if (top_2 > top_1) panel_measure_.Height = height_max_1 + height_max_2 + top_1 + 5;
			else
			{
				panel_measure_.Height = height_max_1 > height_max_2 ? height_max_1 : height_max_2;
				panel_measure_.Height += top_1 + 5;
			}
			panel_measure_.Width = left_1 > left_2 ? left_1 + 2 : left_2 + 2;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void CreateMeasuresCursorContextMenu()
		{
			if (menu_measure_ == null)
			{
				menu_measure_ = new ContextMenuStrip();
				//menu_measure_.Name = Constants.ITEMMENU_Cursor_1;
				panel_measure_.ContextMenuStrip = menu_measure_;
			}

			if (sample_raw_ != null)
			{
				menu_measure_.Items.Add(sample_raw_.Name, (Image)null, ToolStrip_OnCheckedChanged);
				(menu_measure_.Items[menu_measure_.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			}
			if (amplitude_raw_ != null)
			{
				menu_measure_.Items.Add(amplitude_raw_.Name, (Image)null, ToolStrip_OnCheckedChanged);
				(menu_measure_.Items[menu_measure_.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			}

			if (sample_value_ != null)
			{
				foreach (CMeasure item in sample_value_)
				{
					menu_measure_.Items.Add(item.Name, (Image)null, ToolStrip_OnCheckedChanged);
					(menu_measure_.Items[menu_measure_.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
				}
			}
			if (amplitude_value_ != null)
			{
				foreach (CMeasure item in amplitude_value_)
				{
					menu_measure_.Items.Add(item.Name, (Image)null, ToolStrip_OnCheckedChanged);
					(menu_measure_.Items[menu_measure_.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UpdateCursorMeasureMenu()
		{
			Int32 i;
			bool flag = false;

			foreach (ToolStripMenuItem item in menu_measure_.Items)
			{
				if (sample_raw_ != null && item.Text == sample_raw_.Name)
					item.Checked = sample_raw_.Enabled;

				if (amplitude_raw_ != null && item.Text == amplitude_raw_.Name)
					item.Checked = sample_raw_.Enabled;

				for (i = 0, flag = false; !flag && i < sample_value_.Count; i++)
				{
					if (item.Text == sample_value_[i].Name)
					{
						item.Checked = sample_value_[i].Enabled;
						flag = true;
					}
				}

				for (i = 0, flag = false; !flag && i < amplitude_value_.Count; i++)
				{
					if (item.Text == amplitude_value_[i].Name)
					{
						item.Checked = amplitude_value_[i].Enabled;
						flag = true;
					}
				}
			}
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void ToolStrip_OnCheckedChanged(object sender, EventArgs e)
		{
			Int32 i;
			bool flag;

			if (menu_measure_ != null)
			{
				if (sample_raw_ != null && ((ToolStripMenuItem)sender).Text == sample_raw_.Name)
					sample_raw_.Enabled = ((ToolStripMenuItem)sender).Checked;

				if (amplitude_raw_ != null && ((ToolStripMenuItem)sender).Text == amplitude_raw_.Name)
					amplitude_raw_.Enabled = ((ToolStripMenuItem)sender).Checked;

				for (i = 0, flag = false; !flag && i < sample_value_.Count; i++)
				{
					if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataValue)
					{
						sample_value_[i].Enabled = ((ToolStripMenuItem)sender).Checked;
						flag = true;
					}
				}

				for (i = 0, flag = false; !flag && i < amplitude_value_.Count; i++)
				{
					if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataValue)
					{
						amplitude_value_[i].Enabled = ((ToolStripMenuItem)sender).Checked;
						flag = true;
					}
				}
			}
			//UpdateCursorMeasureMenu();
			//UpdateMeasurePosition();
		}

		#endregion Private Methods

	}
}
