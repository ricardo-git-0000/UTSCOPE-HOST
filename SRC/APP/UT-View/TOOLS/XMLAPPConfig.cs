using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Xml;

namespace UTView.TOOLS
{
	public class XMLAPPConfig : XMLFile
	{

        #region Data Types

        #endregion

        #region Fields

        private String file_name_ = null;

        #endregion

        #region Properties

        #endregion Properties

        #region Public Members

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public XMLAPPConfig()
        {
			ResetData_ControlConfig();
			ResetData_ViewConfig();
			ResetData_APPConfig();
			ResetData_APPOptions();
		}
		// -----------------------------------------------------------------------------
		/**
				 
		*/
		// -----------------------------------------------------------------------------
		public XMLAPPConfig(String file_name)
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
                    file_name_ = file_name;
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
		public void Set_ViewConfig(String name, Int32 data)
		{
			Set(Constants.sVIEW_CONFIG, name, Constants.aVALUE, Convert.ToString(data));
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Set_ControlConfig(String name, Int32 data)
		{
			Set(Constants.sCONTROL_CONFIG, name, Constants.aVALUE, Convert.ToString(data));
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void Set_APPOptions(String name, String data)
		//{
		//	Set(Constants.sAPP_OPTIONS, name, Constants.aPEN_COLOR, data);
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool Get_ControlIndex(String element, out Int32 data)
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
		public bool Get_ControlSteps(String element, List<float> array_float)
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
		public bool Get_ControlSteps(String file_name, String element, List<float> array_float)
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
		public bool Get_ControlPrecision(String element, out Int32 data)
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
		public bool Get_ViewConfig(String element, out Int32 data)
		{
			bool find_attribute = false;
			String value = "";

			data = 0;
			value = Get(Constants.sVIEW_CONFIG, element, Constants.aVALUE);
			if (value != null && Int32.TryParse(value, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
				find_attribute = true;
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool Get_ControlConfig(String element, out Int32 data)
		{
			bool find_attribute = false;
			String value = "";

			data = 0;
			value = Get(Constants.sCONTROL_CONFIG, element, Constants.aVALUE);
			if (value != null && Int32.TryParse(value, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
				find_attribute = true;
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool Get_APPConfig(String element, out String data)
		{
			data = "";
			data = Get(Constants.sAPP_CONFIG, element, Constants.aVALUE);
			return data != null && data != "";
		}       
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool Get_APPConfig(String element, out Int32 data)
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
		public bool Get_ControlPrecision(String file_name, String element, out Int32 data)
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
				case Constants.sVIEW_CONFIG: result = true; break;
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
				//case Constants.ePEN:
				//case Constants.eSIGNAL:
				//case Constants.eIMAGE:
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
					//case Constants.ePEN:
					//	element.name = reader.Name;
					//	element.attribute = new List<T_XMLAttribute>();

					//	attribute = new T_XMLAttribute();
					//	attribute.name = Constants.aNAME;
					//	attribute.value = reader.GetAttribute(attribute.name);
					//	element.attribute.Add(attribute);

					//	attribute = new T_XMLAttribute();
					//	attribute.name = Constants.aPEN_COLOR;
					//	attribute.value = reader.GetAttribute(attribute.name);
					//	element.attribute.Add(attribute);

					//	attribute = new T_XMLAttribute();
					//	attribute.name = Constants.aPEN_WIDTH;
					//	attribute.value = reader.GetAttribute(attribute.name);
					//	element.attribute.Add(attribute);
					//	break;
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
			Int32 n_gates = 3;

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
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[5, 10, 50, 100, 500]"));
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
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10, 50, 100, 500]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TRIGGER_LEVEL));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_DYNAMIC_RANGE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10, 50]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_SCAN_SW_PRF));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10, 50 ,100]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);			

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PROBE_FREQUENCY));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "3"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 0.5, 1, 5]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PROBE_AUTO_PULSE));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_PROBE_AUTO_SAMPLING_FREQUENCY));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_RF_FILTER_LOW_KHZ));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10, 100]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_RF_FILTER_LOW_MHZ));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_RF_FILTER_LOW_BROADBAND_MHZ));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "3"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.001, 0.01, 0.1, 0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_RF_FILTER_HIGH_KHZ));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "0"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[1, 5, 10, 100]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_RF_FILTER_HIGH_MHZ));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_RF_FILTER_HIGH_BROADBAND_MHZ));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "3"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.001, 0.01, 0.1, 0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_SAMPLING_FREQUENCY));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "6"));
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
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_EMA_FACTOR));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "3"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.05, 0.1, 0.5]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_SMA_KERNEL));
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

			for (int i = 0; i < n_gates; i++)
			{
				element = new T_XMLElement();
				element.name = Constants.eCONTROL;
				element.attribute = new List<T_XMLAttribute>();
				element.attribute.Add(new T_XMLAttribute(Constants.aNAME, "(" + i.ToString() + ") " + Constants.gui_HW_GATE_START));
				element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
				element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 1, 5, 10]"));
				element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
				section.element.Add(element);

				element = new T_XMLElement();
				element.name = Constants.eCONTROL;
				element.attribute = new List<T_XMLAttribute>();
				element.attribute.Add(new T_XMLAttribute(Constants.aNAME, "(" + i.ToString() + ") " + Constants.gui_HW_GATE_WIDTH));
				element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
				element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 1, 5, 10]"));
				element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
				section.element.Add(element);

				element = new T_XMLElement();
				element.name = Constants.eCONTROL;
				element.attribute = new List<T_XMLAttribute>();
				element.attribute.Add(new T_XMLAttribute(Constants.aNAME, "(" + i.ToString() + ") " + Constants.gui_HW_GATE_THRESHOLD));
				element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
				element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 0.5, 1, 5, 10]"));
				element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
				section.element.Add(element);
			}

			for (int i = 0; i < n_gates; i++)
			{
				element = new T_XMLElement();
				element.name = Constants.eCONTROL;
				element.attribute = new List<T_XMLAttribute>();
				element.attribute.Add(new T_XMLAttribute(Constants.aNAME, "(" + i.ToString() + ") " + Constants.gui_SW_GATE_START));
				element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
				element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 1, 5, 10]"));
				element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
				section.element.Add(element);

				element = new T_XMLElement();
				element.name = Constants.eCONTROL;
				element.attribute = new List<T_XMLAttribute>();
				element.attribute.Add(new T_XMLAttribute(Constants.aNAME, "(" + i.ToString() + ") " + Constants.gui_SW_GATE_WIDTH));
				element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "2"));
				element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.01, 0.1, 1, 5, 10]"));
				element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
				section.element.Add(element);

				element = new T_XMLElement();
				element.name = Constants.eCONTROL;
				element.attribute = new List<T_XMLAttribute>();
				element.attribute.Add(new T_XMLAttribute(Constants.aNAME, "(" + i.ToString() + ") " + Constants.gui_SW_GATE_THRESHOLD));
				element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
				element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.1, 0.5, 1, 5, 10]"));
				element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
				section.element.Add(element);
			}

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TGC_ECHO_START_DISTANCE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();	
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TGC_PTO_DISTANCE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TGC_PTO_GAIN));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TGC_SLP_START_DISTANCE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TGC_SLP_WIDTH_DISTANCE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TGC_SLP_START_GAIN));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TGC_SLP_END_GAIN));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "1"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.5, 1, 5, 10]"));
			element.attribute.Add(new T_XMLAttribute(Constants.aINDEX, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.eCONTROL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TGC_SLOPE));
			element.attribute.Add(new T_XMLAttribute(Constants.aPRECISION, "3"));
			element.attribute.Add(new T_XMLAttribute(Constants.aSTEPS, "[0.001, 0.01, 0.5, 1]"));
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
		private void ResetData_ViewConfig()
		{
		T_XMLSection section;
		T_XMLElement element;

			section = new T_XMLSection();
			section.name = Constants.sVIEW_CONFIG;
			section.element = new List<T_XMLElement>();

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.gui_TAB_ACTIVE));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.view_ASCAN_ENABLED));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.view_BSCAN_ENABLED));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.view_CSCAN_ENABLED));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

            element = new T_XMLElement();
            element.name = Constants.ePARAMETER;
            element.attribute = new List<T_XMLAttribute>();
            element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.view_ASCAN_MULTIPLE_ROWS));
            element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
            element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
            section.element.Add(element);

            element = new T_XMLElement();
            element.name = Constants.ePARAMETER;
            element.attribute = new List<T_XMLAttribute>();
            element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.view_ASCAN_IN_BSCAN));
            element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
            element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
            section.element.Add(element);

            element = new T_XMLElement();
            element.name = Constants.ePARAMETER;
            element.attribute = new List<T_XMLAttribute>();
            element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.view_CSCAN_PARALLEL));
            element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
            element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
            section.element.Add(element);

            element = new T_XMLElement();
            element.name = Constants.ePARAMETER;
            element.attribute = new List<T_XMLAttribute>();
            element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.view_TRIGGER_ERRORS));
            element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
            element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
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

			section = new T_XMLSection();
			section.name = Constants.sAPP_CONFIG;
			section.element = new List<T_XMLElement>();

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_ADVANCED_MENU));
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

			section = new T_XMLSection();
			section.name = Constants.sAPP_OPTIONS;
			section.element = new List<T_XMLElement>();

			section_.Add(section);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CreateFile()
		{
			CreateFile(file_name_);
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
