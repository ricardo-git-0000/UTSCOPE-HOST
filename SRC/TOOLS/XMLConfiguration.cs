using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Xml;

namespace UTView.TOOLS
{
	public class XMLConfiguration : XMLFile
	{

		#region Data Types

		#endregion

		#region Fields

		#endregion

		#region Public Members

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public XMLConfiguration()
        {
			ResetData_ControlConfig();
			ResetData_FormConfig();
			ResetData_APPConfig();
			ResetData_APPOptions();
		}
		// -----------------------------------------------------------------------------
		/**
				 
		*/
		// -----------------------------------------------------------------------------
		public XMLConfiguration(String file_name)
		{
			XmlReader reader = null;
			T_XMLSection section;

			if (File.Exists(file_name))
			{
				using (reader = XmlReader.Create(file_name))
				{
					section_.Clear();
					while (reader.Read())
					{
						if (reader.NodeType == XmlNodeType.Element && IsSection(reader.Name))
						{
							section = new T_XMLSection();
							ReadSection(reader, ref section);
							section_.Add(section);
						}
					}
				}
			}
			else ResetData_ControlConfig();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetControl_Index(String name, Int32 data)
		{
			Set(Constants.sCONTROL_CONFIG, name, Constants.aINDEX, Convert.ToString(data));
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Set_FormConfig(String name, Int32 data)
		{
			Set(Constants.sFORM_CONFIG, name, Constants.aVALUE, Convert.ToString(data));
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Set_APPOptions(String name, String data)
		{
			Set(Constants.sAPP_OPTIONS, name, Constants.aPEN_COLOR, data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_Index(String element, out Int32 data)
		{
			bool find_attribute = false;
			String value = "";

			data = 0;
			value = Get(Constants.sCONTROL_CONFIG, element, Constants.aINDEX);
			if (value != null && Int32.TryParse(value, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
				find_attribute = true;
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_Steps(String element, List<float> array_float)
		{
			bool find_attribute = false;
			String value = "";

			array_float.Clear();
			value = Get(Constants.sCONTROL_CONFIG, element, Constants.aSTEPS);
			if (value != null && ToFloatArray(value, array_float))
				find_attribute = true;
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_Steps(String file_name, String element, List<float> array_float)
		{
			XmlReader reader = null;
			bool find_attribute = false, find_node = false;
			String value = "";

			array_float.Clear();
			if (File.Exists(file_name))
			{
				using (reader = XmlReader.Create(file_name))
				{
					while (reader.Read() && !find_node)
					{
						if (reader.NodeType == XmlNodeType.Element && reader.Name == Constants.sCONTROL_CONFIG)
							find_node = true;
					}

					while (find_node && reader.Read() && !find_attribute)
					{
						if (reader.NodeType == XmlNodeType.Element && reader.Name == Constants.eCONTROL)
						{
							if (reader.GetAttribute(Constants.aNAME) == element)
							{
								value = reader.GetAttribute(Constants.aSTEPS);
								if (value != null && ToFloatArray(value, array_float))
									find_attribute = true;
							}
						}
					}

				}
			}
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_Precision(String element, out Int32 data)
		{
		bool find_attribute = false;
		String value = "";

			data = 0;
			value = Get(Constants.sCONTROL_CONFIG, element, Constants.aPRECISION);
			if (value != null && Int32.TryParse(value, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
				find_attribute = true;
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public bool GetControl_AppOptions(String element, out String pen_color, out Int32 pen_width)
		//{
		//	bool find_attribute = false;
		//	//String value = "";

		//	//data = Color.Black.ToString();
		//	data = Get(Constants.sAPP_OPTIONS, element, Constants.aPEN_COLOR);
		//	if (data != null) find_attribute = true;
		//	return find_attribute;
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_AppOptions(String element, out Color pen_color, out Int32 pen_width)
		{
		bool find_attribute = false;
		string str;
		Int32 a, r, g, b;

			pen_width = 1;
			pen_color = Color.AliceBlue;
			if ((str = Get(Constants.sAPP_OPTIONS, element, Constants.aPEN_COLOR)) != null)
			{
				if (ColorToARGB(str, out a, out r, out g, out b))
					pen_color = Color.FromArgb(a, r, g, b);
				else pen_color = Color.FromName(str);
				find_attribute = true;
			}
			if ((str = Get(Constants.sAPP_OPTIONS, element, Constants.aPEN_WIDTH)) != null)
				Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out pen_width);
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_AppOptions_PenWidth(String element, out Int32 pen_width)
		{
			bool find_attribute = false;
			string str;

			pen_width = 1;
			if ((str = Get(Constants.sAPP_OPTIONS, element, Constants.aPEN_WIDTH)) != null)
			{
				if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out pen_width))
					find_attribute = true;
			}				
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_AppOptions_PenColor(String element, out Color pen_color)
		{
			bool find_attribute = false;
			string str;
			Int32 a, r, g, b;

			pen_color = Color.AliceBlue;
			if ((str = Get(Constants.sAPP_OPTIONS, element, Constants.aPEN_COLOR)) != null)
			{
				if (ColorToARGB(str, out a, out r, out g, out b))
					pen_color = Color.FromArgb(a, r, g, b);
				else pen_color = Color.FromName(str);
				find_attribute = true;
			}
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_FormConfig(String element, out Int32 data)
		{
			bool find_attribute = false;
			String value = "";

			data = 0;
			value = Get(Constants.sFORM_CONFIG, element, Constants.aVALUE);
			if (value != null && Int32.TryParse(value, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
				find_attribute = true;
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_APPConfig(String element, out Int32 data)
		{
			bool find_attribute = false;
			String value = "";

			data = 0;
			value = Get(Constants.sAPP_CONFIG, element, Constants.aVALUE);
			if (value != null && Int32.TryParse(value, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
				find_attribute = true;
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetControl_Precision(String file_name, String element, out Int32 data)
		{
			XmlReader reader = null;
			bool find_attribute = false, find_node = false;
			String value = "";

			data = 0;
			if(File.Exists(file_name))
			{
				using (reader = XmlReader.Create(file_name))
				{
					while (reader.Read() && !find_node)
					{
						if (reader.NodeType == XmlNodeType.Element && reader.Name == Constants.sCONTROL_CONFIG)
							find_node = true;
					}

					while (find_node && reader.Read() && !find_attribute)
					{
						if (reader.NodeType == XmlNodeType.Element && reader.Name == Constants.eCONTROL)
						{
							if (reader.GetAttribute(Constants.aNAME) == element)
							{
								value = reader.GetAttribute(Constants.aPRECISION);
								if (	value != null &&
										Int32.TryParse(value, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
									find_attribute = true;
							}
						}
					}

				}
			}
			return find_attribute;
		}

		#endregion Public Members

		#region Private Members

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private bool IsSection(String data)
		{
			bool result = false;

			switch (data)
			{
				case Constants.sCONTROL_CONFIG:
				case Constants.sAPP_CONFIG:
				case Constants.sAPP_OPTIONS:
				case Constants.sFORM_CONFIG: result = true; break;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private bool IsElement(String data)
		{
			bool result = false;

			switch (data)
			{
				case Constants.eCONTROL:
				case Constants.ePEN:
				case Constants.eSIGNAL:
				case Constants.eIMAGE:
				case Constants.ePARAMETER: result = true; break;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Int32 ReadAttribute(XmlReader reader, ref T_XMLElement element)
		{
			T_XMLAttribute attribute;
			Int32 result = -1;

			if (reader.NodeType == XmlNodeType.Element)
			{
				switch (reader.Name)
				{
					case Constants.eCONTROL:
						element.name = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aPRECISION;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aSTEPS;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aINDEX;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);
						break;
					case Constants.ePARAMETER:
						element.name = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aTYPE;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aVALUE;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);
						break;
					case Constants.ePEN:
						element.name = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aPEN_COLOR;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aPEN_WIDTH;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);
						break;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Int32 ReadSection(XmlReader reader, ref T_XMLSection section)
		{
			T_XMLElement element;
			Int32 result = -1;
			bool end_section = false;

			section.name = reader.Name;
			section.element = new List<T_XMLElement>();
			while (reader.Read() && !end_section)
			{
				if (reader.NodeType == XmlNodeType.EndElement) end_section = true;
				else if (reader.NodeType == XmlNodeType.Element && IsElement(reader.Name))
				{
					element = new T_XMLElement();
					ReadAttribute(reader, ref element);
					section.element.Add(element);
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResetData_ControlConfig()
		{
			T_XMLSection section;
			T_XMLElement element;

			// GUI Controls
			section = new T_XMLSection();
			section.name = Constants.sCONTROL_CONFIG;
			section.element = new List<T_XMLElement>();

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PULSER_AMPLITUDE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[10, 50]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PULSER_WIDTH));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[5, 10, 50, 100]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PULSES_NUMBER));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_ACQ_DELAY));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10, 50]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_ACQ_RANGE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10, 50]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_GAIN));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_MATERIAL_VELOCITY));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10, 50 , 100]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PRF));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 1, 5, 10, 50 , 100]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_SCAN_SW_PRF));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10, 50 , 100]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);			

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_ATTENUATION_COEFFICIENT));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 0.2, 0.5, 1, 5]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PROBE_ELEMENTS_NUMBER));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PROBE_FREQUENCY));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 0.5, 1, 5]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PROBE_PITCH));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 0.5, 1]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_RF_FILTER_LOW));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_RF_FILTER_HIGH));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_SAMPLING_FREQUENCY));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_AVERAGE_NUMBER));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 2, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_EMI_NUMBER));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 2, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_REDUCTION_FACTOR));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 2, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_GATE_START));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_GATE_WIDTH));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_GATE_THRESHOLD));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PA_ANGULAR_START_ANGLE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PA_ANGULAR_END_ANGLE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_SCAN_TRIGGER_LENGTH));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10, 50, 100]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_SCAN_TRIGGER_RESOLUTION));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_SCAN_AUXILIAR_LENGTH));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10, 50, 100]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_SCAN_AUXILIAR_RESOLUTION));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			section_.Add(section);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResetData_FormConfig()
		{
		T_XMLSection section;
		T_XMLElement element;

			// GUI Form_Config

			section = new T_XMLSection();
			section.name = Constants.sFORM_CONFIG;
			section.element = new List<T_XMLElement>();

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TAB_ACTIVE));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);

			section_.Add(section);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResetData_APPConfig()
		{
			T_XMLSection section;
			T_XMLElement element;

			// APPP Config

			section = new T_XMLSection();
			section.name = Constants.sAPP_CONFIG;
			section.element = new List<T_XMLElement>();

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_HARDWARE_ENABLED));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_LOAD_FIRMWARE_UCI));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_SITAU_HARDWARE_ENABLED));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			section_.Add(section);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResetData_APPOptions()
		{
			Int32 i;
			T_XMLSection section;
			T_XMLElement element;

			// APPP Options

			section = new T_XMLSection();
			section.name = Constants.sAPP_OPTIONS;
			section.element = new List<T_XMLElement>();

			for (i= 0; i< 3; i++)
			{
				element = new T_XMLElement();
				element.name = Constants.ePEN;
				element.attribute = new List<T_XMLAttribute>();
				element.attribute.Add(new T_XMLAttribute(Constants.aNAME, String.Format("{0} {1}", Constants.app_HW_GATE, i)));
				switch(i)
				{
					case 0: element.attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, "FFFF00FF")); break;
					case 1: element.attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, "FF008000")); break;
					default: element.attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, "FFFF8000")); break;
				}				
				element.attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, "1"));
				section.element.Add(element);
			}

			for (i = 0; i < 3; i++)
			{
				element = new T_XMLElement();
				element.name = Constants.ePEN;
				element.attribute = new List<T_XMLAttribute>();
				element.attribute.Add(new T_XMLAttribute(Constants.aNAME, String.Format("{0} {1}", Constants.app_SW_GATE, i)));
				switch (i)
				{
					case 0: element.attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, "FFFF00FF")); break;
					case 1: element.attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, "FF008000")); break;
					default: element.attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, "FFFF8000")); break;
				}
				element.attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, "1"));
				section.element.Add(element);
			}

			element = new T_XMLElement();
			element.name = Constants.eSIGNAL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_ASCAN));
			element.attribute.Add(new T_XMLAttribute(Constants.aPEN_COLOR, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aPEN_WIDTH, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aBACK_COLOR, "1"));
			section.element.Add(element);

			section_.Add(section);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CreateFile(String file_name)
		{
			XmlWriterSettings settings = new XmlWriterSettings();
			XmlWriter xml_writer = null;
			Int32 s, e, a;

			if (file_name == null || file_name == "") return;
			settings.Indent = true;
			settings.IndentChars = ("   ");
			xml_writer = XmlWriter.Create(file_name, settings);

			// Write a Comment node.
			xml_writer.WriteComment("UT-View Config File");

			// ROOT start
			xml_writer.WriteStartElement("UT-View");

			// Version
			xml_writer.WriteStartElement("Version");

			xml_writer.WriteStartElement(Constants.ePARAMETER);
			xml_writer.WriteAttributeString(Constants.aNAME, "XML File Version");
			xml_writer.WriteAttributeString(Constants.aTYPE, Constants.tSTRING);
			xml_writer.WriteAttributeString(Constants.aVALUE, "1.0");
			xml_writer.WriteEndElement();

			xml_writer.WriteEndElement();

			// GUI Control Config

			for (s = 0; s < section_.Count; s++)
			{
				xml_writer.WriteStartElement(section_[s].name);
				for (e = 0; e < section_[s].element.Count; e++)
				{
					if (section_[s].element[e].name != null)
					{
						xml_writer.WriteStartElement(section_[s].element[e].name);
						for (a = 0; a < section_[s].element[e].attribute.Count; a++)
							xml_writer.WriteAttributeString(section_[s].element[e].attribute[a].name, section_[s].element[e].attribute[a].value);
						xml_writer.WriteEndElement();
					}
				}
				xml_writer.WriteEndElement();
			}

			xml_writer.WriteEndElement();

			xml_writer.Flush();
			xml_writer.Close();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool ColorToARGB(String color_argb, out Int32 a, out Int32 r, out Int32 g, out Int32 b)
		{
			Int32 argb;
			bool result = Int32.TryParse(color_argb, NumberStyles.HexNumber, null as IFormatProvider, out argb);

			a = r = g = b = 0;
			if (result)
			{
				a = (argb >> 24) & (0xFF);
				r = (argb >> 16) & (0xFF);
				g = (argb >> 8) & 0xFF;
				b = argb & 0xFF;
			}
			return result;

			//Int32 i, state;
			//String str_int = "";
			//bool result = false;

			//a = r = g = b = 0;
			//for (i=state=0; i<color_name.Length; i++)
			//{
			//	switch(state)
			//	{
			//		case 0: if (color_name[i] == 'A') state++; break;
			//		case 1: if (color_name[i] == '=') { str_int = ""; state++; } break;
			//		case 2:
			//			if (color_name[i] >= '0' && color_name[i] <= '9') str_int += color_name.Substring(i, 1);
			//			else
			//			{
			//				a = Convert.ToInt32(str_int);
			//				result = true;
			//				state++;
			//			}							
			//			break;
			//		case 3: if (color_name[i] == 'R') state++; break;
			//		case 4:	if (color_name[i] == '=') { str_int = ""; state++; } break;
			//		case 5:
			//			if (color_name[i] >= '0' && color_name[i] <= '9') str_int += color_name.Substring(i, 1);
			//			else
			//			{
			//				r = Convert.ToInt32(str_int);
			//				state++;
			//			}
			//			break;
			//		case 6: if (color_name[i] == 'G') state++; break;
			//		case 7: if (color_name[i] == '=') { str_int = ""; state++; } break;
			//		case 8:
			//			if (color_name[i] >= '0' && color_name[i] <= '9') str_int += color_name.Substring(i, 1);
			//			else
			//			{
			//				g = Convert.ToInt32(str_int);
			//				state++;
			//			}
			//			break;
			//		case 9: if (color_name[i] == 'B') state++; break;
			//		case 10: if (color_name[i] == '=') { str_int = ""; state++; } break;
			//		case 11:
			//			if (color_name[i] >= '0' && color_name[i] <= '9') str_int += color_name.Substring(i, 1);
			//			else
			//			{
			//				b = Convert.ToInt32(str_int);
			//				state++;
			//			}
			//			break;
			//	}
			//}
			//return result;
		}

		#endregion Public Methods

	}
}
