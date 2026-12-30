using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.Windows.Forms;
using UTGraph.TOOLS;
using static UTGraph.TOOLS.XMLFile;
using Color = System.Drawing.Color;
using FontStyle = System.Drawing.FontStyle;
using Point = System.Drawing.Point;

namespace UTGraph
{
    public class CGraph_BScan : CGraph_Image
	{
		#region Data Types

		public struct T_GatePeak
		{
			public Int16 start_gate;
			public Int16 position;
			public Int16 amplitude;
			public bool alarm;
		}

		public struct T_Gate
		{
			public String name;
			public Int32 id_gate;
			public bool enabled;
			public Point[] start_pixel;
			public Point[] end_pixel;
			public UInt16[] start_sample;
			public UInt16[] end_sample;

			public Int16[] position_sample;
			public Int16[] alarm;
			public T_GatePeak[] peaks;

			public Int32 id_curve_start;
			public Int32 id_curve_end;
			public Int32[] id_circle;
		}

		#endregion Data Types

		#region Fields

		private T_Gate[] sw_gate_ = null;
		private T_Gate[] hw_gate_ = null;
		private bool gate_lines_enabled_ = false;
		private bool gate_points_enabled_ = false;

		#endregion Fields

		#region Properties

		public new String PaletteName { get => base.PaletteName; }

		public bool GateLinesEnabled { get => gate_lines_enabled_;  }
		public bool GatePointsEnabled { get => gate_points_enabled_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CGraph_BScan(Panel panel_image, Int32 id_vch, bool orthogonal_data_format_orientation = false) :
			base(panel_image, id_vch, orthogonal_data_format_orientation, true)
		{
			E.Open();
			base.SelectorCursor.SetType(Constants.CURSOR_VERTICAL);
			base.TrackBar_Y_Visible(false);
			base.HistogramEnabled(false);
			base.ImageFilterEnabled(false);
			base.CanvasResizeExternalFunction = CanvasSizeChangedFunction;
			base.GateLinesEnabledFunction(SetGateLinesEnabled, GetGateLinesEnabled);
			base.GatePointsEnabledFunction(SetGatePointsEnabled, GetGatePointsEnabled);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetSignalAmplitude(float range_min, float range_max)
		{
			base.SetPaletteSignalAmplitude(range_min, range_max);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(String xml_file, String section, String subsection = null)
		{
			bool data_bool;
			Int32 i, kernel_x = 0, kernel_y = 0;
			String name;
			List<T_XMLAttribute> attribute = new List<T_XMLAttribute>();
			XMLViewConfiguration xml;
			CView.T_VIEW_Signal view_signal;

			if (subsection == null || subsection == "") subsection = Constants.sBSCAN_CONFIG;

			if ((xml = new XMLViewConfiguration(xml_file)) != null)//, IsSectionFunction, IsElementFunction)) != null)
			{
				name = Constants.img_CURSOR_1;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED, MeasureCursor_1.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, MeasureCursor_1.Color.ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, MeasureCursor_1.SizePen.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aCANVAS_SIZE_POINT, MeasureCursor_1.CanvasSizePoint.ToString()));				
				xml.SetElement(section, subsection, name, Constants.eGRAPH_LINE, attribute);

				name = Constants.img_CURSOR_2;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED, MeasureCursor_2.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, MeasureCursor_2.Color.ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, MeasureCursor_2.SizePen.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aCANVAS_SIZE_POINT, MeasureCursor_2.CanvasSizePoint.ToString()));
				xml.SetElement(section, subsection, name, Constants.eGRAPH_LINE, attribute);

				name = Constants.img_CURSOR_DIFF;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED, MeasureCursor_Diff.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, MeasureCursor_Diff.Color.ToArgb().ToString("X")));
				attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, MeasureCursor_Diff.SizePen.ToString()));
				xml.SetElement(section, subsection, name, Constants.eGRAPH_LINE, attribute);

				name = MeasureCursor_1.Measure_CoordinatesValue.Name;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, MeasureCursor_1.Measure_CoordinatesValue.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, MeasureCursor_2.Measure_CoordinatesValue.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_DIFF, "0"));
				attribute.Add(new T_XMLAttribute(Constants.aFONT, MeasureCursor_1.Measure_CoordinatesValue.Label.Font.Name.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, MeasureCursor_1.Measure_CoordinatesValue.Label.Font.Size.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, MeasureCursor_1.Measure_CoordinatesValue.Label.Font.Style.ToString()));
				xml.SetElement(section, subsection, name, Constants.eMEASURE, attribute);

				name = MeasureCursor_1.Measure_DataValue.Name;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, MeasureCursor_1.Measure_DataValue.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, MeasureCursor_2.Measure_DataValue.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_DIFF, "0"));
				attribute.Add(new T_XMLAttribute(Constants.aFONT, MeasureCursor_1.Measure_DataValue.Label.Font.Name.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, MeasureCursor_1.Measure_DataValue.Label.Font.Size.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, MeasureCursor_1.Measure_DataValue.Label.Font.Style.ToString()));
				xml.SetElement(section, subsection, name, Constants.eMEASURE, attribute);

				name = MeasureCursor_1.Measure_CoordinatesPosition.Name;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, MeasureCursor_1.Measure_CoordinatesPosition.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, MeasureCursor_2.Measure_CoordinatesPosition.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_DIFF, "0"));
				attribute.Add(new T_XMLAttribute(Constants.aFONT, MeasureCursor_1.Measure_CoordinatesPosition.Label.Font.Name.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, MeasureCursor_1.Measure_CoordinatesPosition.Label.Font.Size.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, MeasureCursor_1.Measure_CoordinatesPosition.Label.Font.Style.ToString()));
				xml.SetElement(section, subsection, name, Constants.eMEASURE, attribute);

				name = MeasureCursor_1.Measure_DataRaw.Name;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_1, MeasureCursor_1.Measure_DataRaw.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_CURSOR_2, MeasureCursor_2.Measure_DataRaw.Enabled ? "1" : "0"));
				attribute.Add(new T_XMLAttribute(Constants.aENABLED_DIFF, "0"));
				attribute.Add(new T_XMLAttribute(Constants.aFONT, MeasureCursor_1.Measure_DataRaw.Label.Font.Name.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, MeasureCursor_1.Measure_DataRaw.Label.Font.Size.ToString()));
				attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, MeasureCursor_1.Measure_DataRaw.Label.Font.Style.ToString()));
				xml.SetElement(section, subsection, name, Constants.eMEASURE, attribute);

				name = Constants.img_INTERPOLATED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetInterpolate() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_VIEW;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, PaletteVisible() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tSTRING));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, PaletteFileName));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_COLORS;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetPaletteNColors().ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_HIGH;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetPaletteHighThreshold().ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_LOW;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetPaletteLowThreshold().ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				data_bool = GetImageFilterMeanKernel(ref kernel_x, ref kernel_y);
				
				name = Constants.img_MEAN_FILTER_ENABLED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, data_bool ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_MEAN_FILTER_KERNEL_X;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, kernel_x.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_MEAN_FILTER_KERNEL_Y;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, kernel_y.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				data_bool = GetImageFilterMedianKernel(ref kernel_x, ref kernel_y);
				name = Constants.img_MEDIAN_FILTER_ENABLED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, data_bool ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_MEDIAN_FILTER_KERNEL_X;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, kernel_x.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_MEDIAN_FILTER_KERNEL_Y;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, kernel_y.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_ASPECT_RATIO;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetAspectRatio() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_HORIZONTAL_MIRROR;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetHorizontalMirror() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_VERTICAL_MIRROR;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetVerticalMirror() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_ORTHOGONAL;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetOrthogonalDataOrientation() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_GATE_LINES_ENABLED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, gate_lines_enabled_ ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_GATE_POINTS_ENABLED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, gate_points_enabled_ ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				if (view_ != null)
				{
					view_signal = OrthogonalDataFormatOrientation ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;

					if (view_signal.hw_gate != null)
					{
						for (i = 0; i < view_signal.hw_gate.Length; i++)
						{
							name = String.Format("{0} {1}", Constants.app_HW_GATE, i);
							attribute.Clear();
							attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
							attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, view_signal.hw_gate[i].view_line.color.ToArgb().ToString("X")));
							attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, view_signal.hw_gate[i].view_line.size_pen.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT, view_signal.hw_gate[i].font.Name.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, view_signal.hw_gate[i].font.Size.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, view_signal.hw_gate[i].font.Style.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aPRECISION_AMPLITUDE, view_signal.hw_gate[i].decimal_places_amplitude.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aPRECISION_POSITION, view_signal.hw_gate[i].decimal_places_position.ToString()));
							xml.SetElement(section, subsection, name, Constants.eGATE, attribute);
						}
					}

					if (view_signal.sw_gate != null)
					{
						for (i = 0; i < view_signal.sw_gate.Length; i++)
						{
							name = String.Format("{0} {1}", Constants.app_SW_GATE, i);
							attribute.Clear();
							attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
							attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, view_signal.sw_gate[i].view_line.color.ToArgb().ToString("X")));
							attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, view_signal.sw_gate[i].view_line.size_pen.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT, view_signal.sw_gate[i].font.Name.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT_SIZE, view_signal.sw_gate[i].font.Size.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aFONT_STYLE, view_signal.sw_gate[i].font.Style.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aPRECISION_AMPLITUDE, view_signal.sw_gate[i].decimal_places_amplitude.ToString()));
							attribute.Add(new T_XMLAttribute(Constants.aPRECISION_POSITION, view_signal.sw_gate[i].decimal_places_position.ToString()));
							xml.SetElement(section, subsection, name, Constants.eGATE, attribute);
						}
					}
				}

				xml.CreateFile(xml_file);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LoadXML(String xml_file, String section, String subsection = null)
		{
			String str, name;
			Int32 i, data_int_1 = 0, data_int_2 = 0, data_int_3 = 0;
			Int32 a, r, g, b, data_int;
			List<T_XMLAttribute> attribute = new List<T_XMLAttribute>();
			List<T_XMLElement> element = null;
			XMLViewConfiguration xml;
			String m_name, m_font;
			float data_float, m_font_size;
			bool m_enabled_1, m_enabled_2, m_enabled_diff;
			FontStyle m_font_style;
			char sepdec;
			CView.T_VIEW_Signal view_signal;
			Color color = Color.AliceBlue;

			if (subsection == null || subsection == "") subsection = Constants.sBSCAN_CONFIG;

			if ((xml = new XMLViewConfiguration(xml_file)) != null)//, IsSectionFunction, IsElementFunction)) != null)
			{
				if ((str = xml.Get(Constants.sIMAGE_CONFIG, Constants.img_MEASURE_RAW_ENABLED, Constants.aVALUE)) != null)
					RawDataMeasureEnabled(str == "1" ? true : false);
				else RawDataMeasureEnabled(false);

				if (view_ != null)
				{
					view_signal = OrthogonalDataFormatOrientation ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;
					if (view_signal.hw_gate != null)
					{
						for (i = 0; i < view_signal.hw_gate.Length; i++)
						{
							name = String.Format("{0} {1}", Constants.app_HW_GATE, i);
							view_signal.hw_gate[i].decimal_places_amplitude = 1;
							view_signal.hw_gate[i].decimal_places_position = 1;
							if ((str = xml.Get(section, subsection, name, Constants.aPRECISION_AMPLITUDE)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.hw_gate[i].decimal_places_amplitude = data_int;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPRECISION_POSITION)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.hw_gate[i].decimal_places_position = data_int;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
							{
								if (xml.ColorToARGB(str, out a, out r, out g, out b)) color = Color.FromArgb(a, r, g, b);
								else color = Color.FromName(str);
								view_signal.hw_gate[i].view_line.color = color;
								view_signal.hw_gate[i].view_ascan_point.color = color;
								view_signal.hw_gate[i].view_bscan_point.color = color;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.hw_gate[i].view_line.size_pen = data_int;
							}
							m_font = "Microsoft Sans Serif";
							m_font_size = 8;
							m_font_style = FontStyle.Regular;
							if ((str = xml.Get(section, subsection, name, Constants.aFONT)) != null) m_font = str;
							if ((str = xml.Get(section, subsection, name, Constants.aFONT_SIZE)) != null)
							{
								sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
								if (float.TryParse(str.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out data_float))
									m_font_size = data_float;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aFONT_STYLE)) != null)
								m_font_style = xml.ConvertToFontStyle(str);
							view_signal.hw_gate[i].font = new Font(m_font, m_font_size, m_font_style);
						}
					}

					if (view_signal.sw_gate != null)
					{
						for (i = 0; i < view_signal.sw_gate.Length; i++)
						{
							name = String.Format("{0} {1}", Constants.app_SW_GATE, i);
							view_signal.sw_gate[i].decimal_places_amplitude = 1;
							view_signal.sw_gate[i].decimal_places_position = 1;
							if ((str = xml.Get(section, subsection, name, Constants.aPRECISION_AMPLITUDE)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.sw_gate[i].decimal_places_amplitude = data_int;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPRECISION_POSITION)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.sw_gate[i].decimal_places_position = data_int;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
							{
								if (xml.ColorToARGB(str, out a, out r, out g, out b)) color = Color.FromArgb(a, r, g, b);
								else color = Color.FromName(str);
								view_signal.sw_gate[i].view_line.color = color;
								view_signal.sw_gate[i].view_ascan_point.color = color;
								view_signal.sw_gate[i].view_bscan_point.color = color;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
							{
								if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									view_signal.sw_gate[i].view_line.size_pen = data_int;
							}
							m_font = "Microsoft Sans Serif";
							m_font_size = 8;
							m_font_style = FontStyle.Regular;
							if ((str = xml.Get(section, subsection, name, Constants.aFONT)) != null) m_font = str;
							if ((str = xml.Get(section, subsection, name, Constants.aFONT_SIZE)) != null)
							{
								sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
								if (float.TryParse(str.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out data_float))
									m_font_size = data_float;
							}
							if ((str = xml.Get(section, subsection, name, Constants.aFONT_STYLE)) != null)
								m_font_style = xml.ConvertToFontStyle(str);
							view_signal.sw_gate[i].font = new Font(m_font, m_font_size, m_font_style);
						}
					}
				}
				Update_HWGates();
				Update_SWGates();

				if ((str = xml.Get(section, subsection, Constants.img_INTERPOLATED, Constants.aVALUE)) != null)
					SetInterpolate(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE, Constants.aVALUE)) != null)
					LoadPalette(str);

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_VIEW, Constants.aVALUE)) != null)
					SetPaletteVisible(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_COLORS, Constants.aVALUE)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_1))
						SetPaletteColors(data_int_1);
				}

				SetPaletteHighColorEnabled(false);
				SetPaletteLowColorEnabled(false);

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_HIGH, Constants.aVALUE)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_1))
						SetPaletteHighThreshold(data_int_1);
				}

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_LOW, Constants.aVALUE)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_1))
						SetPaletteLowThreshold(data_int_1);
				}

				data_int_1 = GetImageFilterMean(ref data_int_2, ref data_int_3) ? 1 : 0;
				if ((str = xml.Get(section, subsection, Constants.img_MEAN_FILTER_ENABLED, Constants.aVALUE)) != null)
					data_int_1 = (str == "0") ? 0 : 1;
				if ((str = xml.Get(section, subsection, Constants.img_MEAN_FILTER_KERNEL_X, Constants.aVALUE)) != null)
					Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_2);
				if ((str = xml.Get(section, subsection, Constants.img_MEAN_FILTER_KERNEL_Y, Constants.aVALUE)) != null)
					Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_3);
				SetImageFilterMean(data_int_1 == 1, data_int_2, data_int_3);

				data_int_1 = GetImageFilterMedian(ref data_int_2, ref data_int_3) ? 1 : 0;
				if ((str = xml.Get(section, subsection, Constants.img_MEDIAN_FILTER_ENABLED, Constants.aVALUE)) != null)
					data_int_1 = (str == "0") ? 0 : 1;
				if ((str = xml.Get(section, subsection, Constants.img_MEDIAN_FILTER_KERNEL_X, Constants.aVALUE)) != null)
					Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_2);
				if ((str = xml.Get(section, subsection, Constants.img_MEDIAN_FILTER_KERNEL_Y, Constants.aVALUE)) != null)
					Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_3);
				SetImageFilterMedian(data_int_1 == 1, data_int_2, data_int_3);

				if ((str = xml.Get(section, subsection, Constants.img_ASPECT_RATIO, Constants.aVALUE)) != null)
					SetAspectRatio(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_HORIZONTAL_MIRROR, Constants.aVALUE)) != null)
					SetHorizontalMirror(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_VERTICAL_MIRROR, Constants.aVALUE)) != null)
					SetVerticalMirror(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_ORTHOGONAL, Constants.aVALUE)) != null)
					SetOrthogonalDataOrientation(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_GATE_LINES_ENABLED, Constants.aVALUE)) != null)
					SetGateLinesEnabled(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_GATE_POINTS_ENABLED, Constants.aVALUE)) != null)
					SetGatePointsEnabled(str != "0");

				name = Constants.img_CURSOR_1;
				if ((str = xml.Get(section, subsection, name, Constants.aENABLED)) != null)
					MeasureCursor_1.Enabled = str == "1" ? true : false;
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b))
						MeasureCursor_1.SetColor(Color.FromArgb(a, r, g, b));
					else MeasureCursor_1.SetColor(Color.FromName(str));
				}
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						MeasureCursor_1.SizePen = data_int;
				}
				if ((str = xml.Get(section, subsection, name, Constants.aCANVAS_SIZE_POINT)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						MeasureCursor_1.CanvasSizePoint = data_int;
				}

				name = Constants.img_CURSOR_2;
				if ((str = xml.Get(section, subsection, name, Constants.aENABLED)) != null)
					MeasureCursor_2.Enabled = str == "1" ? true : false;
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b))
						MeasureCursor_2.SetColor(Color.FromArgb(a, r, g, b));
					else MeasureCursor_2.SetColor(Color.FromName(str));
				}
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						MeasureCursor_2.SizePen = data_int;
				}
				if ((str = xml.Get(section, subsection, name, Constants.aCANVAS_SIZE_POINT)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						MeasureCursor_2.CanvasSizePoint = data_int;
				}

				name = Constants.img_CURSOR_DIFF;
				if ((str = xml.Get(section, subsection, name, Constants.aENABLED)) != null)
					MeasureCursor_Diff.Enabled = str == "1" ? true : false;
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_COLOR)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b))
						MeasureCursor_Diff.SetColor(Color.FromArgb(a, r, g, b));
					else MeasureCursor_Diff.SetColor(Color.FromName(str));
				}
				if ((str = xml.Get(section, subsection, name, Constants.aPEN_WIDTH)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
						MeasureCursor_Diff.SizePen = data_int;
				}

				m_name = "Distance";
				m_font = "Microsoft Sans Serif";
				m_font_size = 8;
				m_font_style = FontStyle.Regular;
				m_enabled_1 = m_enabled_2 = m_enabled_diff = false;
				if ((element = xml.GetElementsType(section, subsection, Constants.eMEASURE)) != null)
				{
					foreach (T_XMLElement elem in element)
					{
						foreach (T_XMLAttribute attr in elem.attribute)
						{
							if (attr.name == Constants.aNAME) { m_name = attr.value; }
							else if (attr.name == Constants.aENABLED_CURSOR_1) { m_enabled_1 = attr.value == "1" ? true : false; }
							else if (attr.name == Constants.aENABLED_CURSOR_2) { m_enabled_2 = attr.value == "1" ? true : false; }
							else if (attr.name == Constants.aENABLED_DIFF) { m_enabled_diff = attr.value == "1" ? true : false; }
							else if (attr.name == Constants.aFONT) { m_font = attr.value; }
							else if (attr.name == Constants.aFONT_SIZE)
							{
								sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
								if (float.TryParse(attr.value.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out data_float))
									m_font_size = data_float;
								else m_font_size = 8;
							}
							else if (attr.name == Constants.aFONT_STYLE)
								m_font_style = xml.ConvertToFontStyle(attr.value);
						}
						switch(m_name)
						{
							case Constants.img_MEASURE_COORDINATES_VALUE:
								MeasureCursor_1.EnableMeasure_CoordinatesValue = m_enabled_1;
								MeasureCursor_1.FontMeasure_CoordinatesValue = new Font(m_font, m_font_size, m_font_style);
								MeasureCursor_2.EnableMeasure_CoordinatesValue = m_enabled_2;
								MeasureCursor_2.FontMeasure_CoordinatesValue = new Font(m_font, m_font_size, m_font_style);
								MeasureCursor_Diff.EnableMeasure_CoordinatesValue = m_enabled_diff;
								MeasureCursor_Diff.FontMeasure_CoordinatesValue = new Font(m_font, m_font_size, m_font_style);
								break;
							case Constants.img_MEASURE_COORDINATES_RAW:
								MeasureCursor_1.EnableMeasure_CoordinatesPosition = m_enabled_1;
								MeasureCursor_1.FontMeasure_CoordinatesPosition = new Font(m_font, m_font_size, m_font_style);
								MeasureCursor_2.EnableMeasure_CoordinatesPosition = m_enabled_2;
								MeasureCursor_2.FontMeasure_CoordinatesPosition = new Font(m_font, m_font_size, m_font_style);
								MeasureCursor_Diff.EnableMeasure_CoordinatesPosition = m_enabled_diff;
								MeasureCursor_Diff.FontMeasure_CoordinatesPosition = new Font(m_font, m_font_size, m_font_style);
								break;
							case Constants.img_MEASURE_DATA_RAW:
								MeasureCursor_1.EnableMeasure_DataRaw = m_enabled_1;
								MeasureCursor_1.FontMeasure_DataRaw = new Font(m_font, m_font_size, m_font_style);
								MeasureCursor_2.EnableMeasure_DataRaw = m_enabled_2;
								MeasureCursor_2.FontMeasure_DataRaw = new Font(m_font, m_font_size, m_font_style);
								MeasureCursor_Diff.EnableMeasure_DataRaw = m_enabled_diff;
								MeasureCursor_Diff.FontMeasure_DataRaw = new Font(m_font, m_font_size, m_font_style);
								break;
							case Constants.img_MEASURE_DATA_VALUE:
								MeasureCursor_1.EnableMeasure_DataValue = m_enabled_1;
								MeasureCursor_1.FontMeasure_DataValue = new Font(m_font, m_font_size, m_font_style);
								MeasureCursor_2.EnableMeasure_DataValue = m_enabled_2;
								MeasureCursor_2.FontMeasure_DataValue = new Font(m_font, m_font_size, m_font_style);
								MeasureCursor_Diff.EnableMeasure_DataValue = m_enabled_diff;
								MeasureCursor_Diff.FontMeasure_DataValue = new Font(m_font, m_font_size, m_font_style);
								break;
						}
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 SetGatePointsEnabled(bool data)
		{
			gate_points_enabled_ = data;
			if (!gate_points_enabled_)
			{
				if (sw_gate_ != null)
				{
					foreach (T_Gate gate in sw_gate_)
					{
						foreach (int point in gate.id_circle) base.CircleVisible(point, false);
					}
				}
				if (hw_gate_ != null)
				{
					foreach (T_Gate gate in hw_gate_)
					{
						foreach (int point in gate.id_circle) base.CircleVisible(point, false);
					}
				}
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 SetGateLinesEnabled(bool data)
		{
			gate_lines_enabled_ = data;
			if (sw_gate_ != null)
			{
				foreach (T_Gate gate in sw_gate_)
				{
					base.CurveVisible(gate.id_curve_start, gate_lines_enabled_ && gate.enabled);
					base.CurveVisible(gate.id_curve_end, gate_lines_enabled_ && gate.enabled);
				}
			}
			if (hw_gate_ != null)
			{
				foreach (T_Gate gate in hw_gate_)
				{
					base.CurveVisible(gate.id_curve_start, gate_lines_enabled_ && gate.enabled);
					base.CurveVisible(gate.id_curve_end, gate_lines_enabled_ && gate.enabled);
				}
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool GetGatePointsEnabled()
		{
			return gate_points_enabled_;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public bool GetGateLinesEnabled()
		{
			return gate_lines_enabled_;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Create_SWGates(Int32 n_gates)
		{
			Int32 i;
			CView.T_VIEW_Signal view_signal;

			if (view_ != null) view_signal = OrthogonalDataFormatOrientation ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;
			sw_gate_ = new CGraph_BScan.T_Gate[n_gates];
			for (i = 0; i < sw_gate_.Length; i++)
			{
				sw_gate_[i].name = String.Format("SW Gate {0}", i);
				sw_gate_[i].id_gate = i;
				sw_gate_[i].enabled = false;
			}
			Update_SWGates();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Create_HWGates(Int32 n_gates)
		{
			Int32 i;
			CView.T_VIEW_Signal view_signal;

			if (view_ != null) view_signal = OrthogonalDataFormatOrientation ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;
			hw_gate_ = new CGraph_BScan.T_Gate[n_gates]; 
			for (i = 0; i < hw_gate_.Length; i++)
			{
				hw_gate_[i].name = String.Format("HW Gate {0}", i);
				hw_gate_[i].id_gate = i;
				hw_gate_[i].enabled = false;
			}
			Update_HWGates();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Config_SWGates(bool enabled, UInt16[] start_sample, UInt16[] end_sample, Int32 id_gate)
		{
			Int32 i, size_pen;
			CView.T_VIEW_Signal view_signal;
			Color color;

			if (view_ != null && sw_gate_ != null && id_gate >= 0 && id_gate < sw_gate_.Length)
			{
				view_signal = OrthogonalDataFormatOrientation ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;
				sw_gate_[id_gate].enabled = enabled;
				sw_gate_[id_gate].start_sample= start_sample;
				sw_gate_[id_gate].end_sample = end_sample;

				color = view_signal.sw_gate[id_gate].view_bscan_point.color;
				size_pen = view_signal.sw_gate[id_gate].view_bscan_point.size_pen;
				if (OrthogonalDataFormatOrientation) sw_gate_[id_gate].id_circle = new Int32[Y_DataMax];
				else sw_gate_[id_gate].id_circle = new Int32[X_DataMax];
				for (i = 0; i < sw_gate_[id_gate].id_circle.Length; i++)
				{
					sw_gate_[id_gate].id_circle[i] = base.CircleConfig(String.Format("{0} {1}", sw_gate_[id_gate].name, i), Constants.GATE, color, size_pen, CCircle.T_Circle_Type.FillCircle, 3);
					base.CircleVisible(sw_gate_[id_gate].id_circle[i], false);
					if (OrthogonalDataFormatOrientation)
					{
						base.CircleRangeData_X(Y_DataMin, Y_DataMax);
						base.CircleRangeData_Y(X_DataMin, X_DataMax);
					}
					else
					{
						base.CircleRangeData_X(X_DataMin, X_DataMax);
						base.CircleRangeData_Y(Y_DataMin, Y_DataMax);
					}
				}

				base.CurveVisible(sw_gate_[id_gate].id_curve_start, sw_gate_[id_gate].enabled);
				base.CurveVisible(sw_gate_[id_gate].id_curve_end, sw_gate_[id_gate].enabled);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_HWGates(bool enabled, UInt16[] start_sample, UInt16[] end_sample, Int32 id_gate)
		{
			Int32 i, size_pen;
			CView.T_VIEW_Signal view_signal;
			Color color;

			if (view_ != null && hw_gate_ != null && id_gate >= 0 && id_gate < hw_gate_.Length)
			{
				view_signal = OrthogonalDataFormatOrientation ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;
				hw_gate_[id_gate].enabled = enabled;
				hw_gate_[id_gate].start_sample= start_sample;
				hw_gate_[id_gate].end_sample = end_sample;

				color = view_signal.hw_gate[id_gate].view_bscan_point.color;
				size_pen = view_signal.hw_gate[id_gate].view_bscan_point.size_pen;
				if (OrthogonalDataFormatOrientation) hw_gate_[id_gate].id_circle = new Int32[Y_DataMax];
				else hw_gate_[id_gate].id_circle = new Int32[X_DataMax];
				for (i = 0; i < hw_gate_[id_gate].id_circle.Length; i++)
				{
					hw_gate_[id_gate].id_circle[i] = base.CircleConfig(String.Format("{0} {1}", hw_gate_[id_gate].name, i), Constants.GATE, color, size_pen, CCircle.T_Circle_Type.FillCircle, 3);
					base.CircleVisible(hw_gate_[id_gate].id_circle[i], false);
					if (OrthogonalDataFormatOrientation)
					{
						base.CircleRangeData_X(Y_DataMin, Y_DataMax);
						base.CircleRangeData_Y(X_DataMin, X_DataMax);
					}
					else
					{
						base.CircleRangeData_X(X_DataMin, X_DataMax);
						base.CircleRangeData_Y(Y_DataMin, Y_DataMax);
					}
				}

				base.CurveVisible(hw_gate_[id_gate].id_curve_start, hw_gate_[id_gate].enabled);
				base.CurveVisible(hw_gate_[id_gate].id_curve_end, hw_gate_[id_gate].enabled);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 GetIdSWGate(String name)
		{
			Int32 i, result = -1;

			if (sw_gate_ != null)
			{
				for (i = 0; result < 0 && i < sw_gate_.Length; i++)
				{
					if (sw_gate_[i].name == name) result = i;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 GetIdHWGate(String name)
		{
			Int32 i, result = -1;

			if (hw_gate_ != null)
			{
				for (i = 0; result < 0 && i < hw_gate_.Length; i++)
				{
					if (hw_gate_[i].name == name) result = i;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void LoadSWGateData(String gate, Int16[] alarm, Int16[] position_sample, UInt16[] start_sample, UInt16[] end_sample)
		{
			LoadSWGateData(GetIdSWGate(gate), alarm, position_sample, start_sample, end_sample);

			//Int32 n_ascan, id_gate = GetIdSWGate(gate);
			//Int16 i;

			//if (id_gate < 0) return;
			//if ((n_ascan = alarm.Length) != position_sample.Length) return;
			//if (n_ascan != start_sample.Length || n_ascan != end_sample.Length) return;
			//sw_gate_[id_gate].start_sample = start_sample.Clone() as UInt16[];
			//sw_gate_[id_gate].end_sample = end_sample.Clone() as UInt16[];
			//sw_gate_[id_gate].position_sample = position_sample.Clone() as Int16[];
			//sw_gate_[id_gate].alarm = alarm.Clone() as Int16[];

			//if (sw_gate_[id_gate].start_pixel == null || sw_gate_[id_gate].start_pixel.Length != n_ascan) sw_gate_[id_gate].start_pixel = new Point[n_ascan];
			//base.GetPixels(sw_gate_[id_gate].start_sample, ref sw_gate_[id_gate].start_pixel);
			//base.CurvePixels(sw_gate_[id_gate].id_curve_start, sw_gate_[id_gate].start_pixel);

			//if (sw_gate_[id_gate].end_pixel == null || sw_gate_[id_gate].end_pixel.Length != n_ascan) sw_gate_[id_gate].end_pixel = new Point[n_ascan];
			//base.GetPixels(sw_gate_[id_gate].end_sample, ref sw_gate_[id_gate].end_pixel);
			//base.CurvePixels(sw_gate_[id_gate].id_curve_end, sw_gate_[id_gate].end_pixel);
			//for (i = 0; sw_gate_[id_gate].id_circle != null && i < sw_gate_[id_gate].id_circle.Length && i < sw_gate_[id_gate].position_sample.Length && i< sw_gate_[id_gate].alarm.Length; i++)
			//{
			//	base.CircleVisible(sw_gate_[id_gate].id_circle[i], true); // sw_gate_[id_gate].alarm[i] == 1);
			//	base.CircleValue(sw_gate_[id_gate].id_circle[i], i, sw_gate_[id_gate].position_sample[i]);
			//}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void LoadSWGateData(Int32 id_gate, Int16[] alarm, Int16[] position_sample, UInt16[] start_sample, UInt16[] end_sample)
		{
			Int32 n_ascan;
			Int16 i;

			if (id_gate < 0 || id_gate >= sw_gate_.Length) return;
			if ((n_ascan = alarm.Length) != position_sample.Length) return;
			if (n_ascan != start_sample.Length || (end_sample != null && n_ascan != end_sample.Length)) return;
			sw_gate_[id_gate].start_sample = start_sample.Clone() as UInt16[];
			if (end_sample != null) sw_gate_[id_gate].end_sample = end_sample.Clone() as UInt16[];
			sw_gate_[id_gate].position_sample = position_sample.Clone() as Int16[];
			sw_gate_[id_gate].alarm = alarm.Clone() as Int16[];

			if (gate_lines_enabled_)
			{
				if (sw_gate_[id_gate].start_sample != null)
				{
					if (sw_gate_[id_gate].start_pixel == null || sw_gate_[id_gate].start_pixel.Length != n_ascan) sw_gate_[id_gate].start_pixel = new Point[n_ascan];
					base.GetPixels(sw_gate_[id_gate].start_sample, ref sw_gate_[id_gate].start_pixel);
					base.CurvePixels(sw_gate_[id_gate].id_curve_start, sw_gate_[id_gate].start_pixel);
				}
				if (sw_gate_[id_gate].end_sample != null)
				{
					if (sw_gate_[id_gate].end_pixel == null || sw_gate_[id_gate].end_pixel.Length != n_ascan) sw_gate_[id_gate].end_pixel = new Point[n_ascan];
					base.GetPixels(sw_gate_[id_gate].end_sample, ref sw_gate_[id_gate].end_pixel);
					base.CurvePixels(sw_gate_[id_gate].id_curve_end, sw_gate_[id_gate].end_pixel);
				}
			}

			if (gate_points_enabled_)
			{
				for (i = 0; sw_gate_[id_gate].id_circle != null && i < sw_gate_[id_gate].id_circle.Length && i < sw_gate_[id_gate].position_sample.Length && i < sw_gate_[id_gate].alarm.Length; i++)
				{
					if (sw_gate_[id_gate].alarm[i] == 1)
					{
						base.CircleVisible(sw_gate_[id_gate].id_circle[i], true);
						base.CircleValue(sw_gate_[id_gate].id_circle[i], i, sw_gate_[id_gate].position_sample[i]);
					}
					else base.CircleVisible(sw_gate_[id_gate].id_circle[i], false);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void LoadHWGateData(String gate, Int16[] alarm, Int16[] position_sample, UInt16[] start_sample)
		{
			LoadHWGateData(GetIdSWGate(gate), alarm, position_sample, start_sample);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void LoadHWGateData(Int32 id_gate, Int16[] alarm, Int16[] position_sample, UInt16[] start_sample)
		{
			Int32 n_ascan;
			Int16 i;

			if (id_gate < 0 || id_gate >= hw_gate_.Length) return;
			if ((n_ascan = alarm.Length) != position_sample.Length) return;
			hw_gate_[id_gate].start_sample = start_sample.Clone() as UInt16[];
			hw_gate_[id_gate].position_sample = position_sample.Clone() as Int16[];
			hw_gate_[id_gate].alarm = alarm.Clone() as Int16[];

			if (gate_lines_enabled_)
			{
				if (hw_gate_[id_gate].start_pixel == null || hw_gate_[id_gate].start_pixel.Length != n_ascan) hw_gate_[id_gate].start_pixel = new Point[n_ascan];
				base.GetPixels(hw_gate_[id_gate].start_sample, ref hw_gate_[id_gate].start_pixel);
				base.CurvePixels(hw_gate_[id_gate].id_curve_start, hw_gate_[id_gate].start_pixel);

				if (hw_gate_[id_gate].end_pixel == null || hw_gate_[id_gate].end_pixel.Length != n_ascan) hw_gate_[id_gate].end_pixel = new Point[n_ascan];
				base.GetPixels(hw_gate_[id_gate].end_sample, ref hw_gate_[id_gate].end_pixel);
				base.CurvePixels(hw_gate_[id_gate].id_curve_end, hw_gate_[id_gate].end_pixel);
			}
			if (gate_points_enabled_)
			{
				for (i = 0; hw_gate_[id_gate].id_circle != null && i < hw_gate_[id_gate].id_circle.Length && i < hw_gate_[id_gate].position_sample.Length && i < hw_gate_[id_gate].alarm.Length; i++)
				{
					if (hw_gate_[id_gate].alarm[i] == 1)
					{
						base.CircleVisible(hw_gate_[id_gate].id_circle[i], true);
						base.CircleValue(hw_gate_[id_gate].id_circle[i], i, hw_gate_[id_gate].position_sample[i]);
					}
					else base.CircleVisible(hw_gate_[id_gate].id_circle[i], false);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		//public void LoadSWGateData(String gate, T_GatePeak[] data)
		//{
		//	Int32 id_gate = GetIdSWGate(gate);

		//	if (id_gate < 0) return;
		//	sw_gate_[id_gate].peaks = data.Clone() as T_GatePeak[];
		//}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		//public void LoadSWGateData(Int32 id_gate, T_GatePeak[] data)
		//{
		//	if (id_gate < 0 || id_gate >= sw_gate_.Length) return;
		//	sw_gate_[id_gate].peaks = data.Clone() as T_GatePeak[];
		//}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		//public void LoadHWGateData(String gate, T_GatePeak[] data)
		//{
		//	Int32 id_gate = GetIdHWGate(gate);

		//	if (id_gate < 0) return;
		//	sw_gate_[id_gate].peaks = data.Clone() as T_GatePeak[];
		//}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		//public void LoadHWGateData(Int32 id_gate, T_GatePeak[] data)
		//{
		//	if (id_gate < 0 || id_gate >= sw_gate_.Length) return;
		//	hw_gate_[id_gate].peaks = data.Clone() as T_GatePeak[];
		//}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Update_SWGates()
		{
			Int32 i, j;
			CView.T_VIEW_Signal view_signal;

			if (view_ != null && sw_gate_ != null)
			{
				view_signal = OrthogonalDataFormatOrientation ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;

				for (i = 0; i < sw_gate_.Length && i < view_signal.sw_gate.Length; i++)
				{
					sw_gate_[i].id_curve_start = base.CurveConfig(String.Format("{0} Start", sw_gate_[i].name), view_signal.sw_gate[i].view_line.color, view_signal.sw_gate[i].view_line.size_pen);
					sw_gate_[i].id_curve_end = base.CurveConfig(String.Format("{0} End", sw_gate_[i].name), view_signal.sw_gate[i].view_line.color, view_signal.sw_gate[i].view_line.size_pen);

					base.CurveVisible(sw_gate_[i].id_curve_start, sw_gate_[i].enabled);
					base.CurveVisible(sw_gate_[i].id_curve_end, sw_gate_[i].enabled);

					if (OrthogonalDataFormatOrientation) sw_gate_[i].id_circle = new Int32[Y_DataMax];
					else sw_gate_[i].id_circle = new Int32[X_DataMax];
					for (j = 0; j < sw_gate_[i].id_circle.Length; j++)
					{
						sw_gate_[i].id_circle[j] = base.CircleConfig(String.Format("{0} {1}", sw_gate_[i].name, j),
											Constants.GATE,
											view_signal.sw_gate[i].view_bscan_point.color,
											view_signal.sw_gate[i].view_bscan_point.size_pen,
											CCircle.T_Circle_Type.FillCircle,
											3);
						base.CircleVisible(sw_gate_[i].id_circle[j], false);
						if (OrthogonalDataFormatOrientation)
						{
							base.CircleRangeData_X(Y_DataMin, Y_DataMax);
							base.CircleRangeData_Y(X_DataMin, X_DataMax);
						}
						else
						{
							base.CircleRangeData_X(X_DataMin, X_DataMax);
							base.CircleRangeData_Y(Y_DataMin, Y_DataMax);
						}
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Update_HWGates()
		{
			Int32 i, j;
			CView.T_VIEW_Signal view_signal;

			if (view_ != null && hw_gate_ != null)
			{
				view_signal = OrthogonalDataFormatOrientation ? view_.view_signal_vertical_ : view_.view_signal_horizontal_;

				for (i = 0; i < hw_gate_.Length && i < view_signal.hw_gate.Length; i++)
				{
					hw_gate_[i].id_curve_start = base.CurveConfig(String.Format("{0} Start", hw_gate_[i].name), view_signal.hw_gate[i].view_line.color, view_signal.hw_gate[i].view_line.size_pen);
					hw_gate_[i].id_curve_end = base.CurveConfig(String.Format("{0} End", hw_gate_[i].name), view_signal.hw_gate[i].view_line.color, view_signal.hw_gate[i].view_line.size_pen);

					if (OrthogonalDataFormatOrientation) hw_gate_[i].id_circle = new Int32[Y_DataMax];
					else hw_gate_[i].id_circle = new Int32[X_DataMax];
					for (j = 0; j < hw_gate_[i].id_circle.Length; j++)
					{
						hw_gate_[i].id_circle[j] = base.CircleConfig(String.Format("{0} {1}", hw_gate_[i].name, j),
											Constants.GATE,
											view_signal.hw_gate[i].view_bscan_point.color,
											view_signal.hw_gate[i].view_bscan_point.size_pen,
											CCircle.T_Circle_Type.FillCircle,
											3);
						base.CircleVisible(hw_gate_[i].id_circle[j], false);
						if (OrthogonalDataFormatOrientation)
						{
							base.CircleRangeData_X(Y_DataMin, Y_DataMax);
							base.CircleRangeData_Y(X_DataMin, X_DataMax);
						}
						else
						{
							base.CircleRangeData_X(X_DataMin, X_DataMax);
							base.CircleRangeData_Y(Y_DataMin, Y_DataMax);
						}
						base.LineVisible(hw_gate_[i].id_curve_start, hw_gate_[i].enabled);
						base.LineVisible(hw_gate_[i].id_curve_end, hw_gate_[i].enabled);
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_SWGates(CView view)
		{
			view_ = view;
			Update_SWGates();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_HWGates(CView view)
		{
			view_ = view;
			Update_HWGates();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 CanvasSizeChangedFunction()
		{
			short i, j;

			if (sw_gate_ != null)
			{
				for (j = 0; j < sw_gate_.Length; j++)
				{
					if (sw_gate_[j].start_pixel != null && sw_gate_[j].start_pixel.Length > 0)
					{
						base.GetPixels(sw_gate_[j].start_sample, ref sw_gate_[j].start_pixel);
						base.CurvePixels(sw_gate_[j].id_curve_start, sw_gate_[j].start_pixel);
					}

					if (sw_gate_[j].end_pixel != null && sw_gate_[j].end_pixel.Length > 0)
					{
						base.GetPixels(sw_gate_[j].end_sample, ref sw_gate_[j].end_pixel);
						base.CurvePixels(sw_gate_[j].id_curve_end, sw_gate_[j].end_pixel);
					}
					if (sw_gate_[j].position_sample != null)
					{
						for (i = 0; sw_gate_[j].id_circle != null && i < sw_gate_[j].id_circle.Length && i < sw_gate_[j].position_sample.Length; i++)
						{
							//base.CircleVisible(sw_gate_[j].id_circle[i], true);
							base.CircleValue(sw_gate_[j].id_circle[i], i, sw_gate_[j].position_sample[i]);
						}
					}
				}
			}
			return 0;
		}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

	}
}