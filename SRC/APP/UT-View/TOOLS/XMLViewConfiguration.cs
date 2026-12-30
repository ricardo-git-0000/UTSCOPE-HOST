using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Xml;

namespace UTView.TOOLS
{
	public class XMLViewConfiguration : XMLFile
	{

		#region Data Types

		#endregion

		#region Fields

		private String file_name_ = null;

		#endregion


		#region Properties

		public String FileName { get => file_name_; }

		#endregion Properties

		#region Members Public

		// -----------------------------------------------------------------------------
		/**
				 
		*/
		// -----------------------------------------------------------------------------
		public XMLViewConfiguration(String file_name = null, Int32 n_vch = 1)
		{
			XmlReader reader = null;
			T_XMLSection section;

			ResetData_ScanConfig();
			ResetData_VCHConfig(n_vch);

			if (file_name != null && File.Exists(file_name))
			{
				using (reader = XmlReader.Create(file_name))
				{
					//if (reader != "None")
					{
						while (reader.Read())
						{
							if (reader.NodeType == XmlNodeType.Element && IsSection(reader.Name))
							{
								section = new T_XMLSection();
								ReadSection(reader, ref section);
								AddSection(section);
							}
						}
						file_name_ = file_name;
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool AddSection(T_XMLSection section)
		{
			Int32 i, j;
			bool flg_found;
			T_XMLSection section_change = section;

			for (i=0, flg_found = false; !flg_found && i < section_.Count; i++)
			{
				if (section.name == section_[i].name)
				{
					for (j = 0; section.element != null && j < section.element.Count; j++) AddElement(section.element[j], ref section);
					for (j = 0; section.subsection != null && j < section.subsection.Count; j++) AddSubSection(section.subsection[j], ref section);
					section_[i] = section_change;
					flg_found = true;
				}				
			}
			if (!flg_found) section_.Add(section);
			return flg_found;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool AddSubSection(T_XMLSection subsection, ref T_XMLSection section)
		{
			Int32 i, j;
			bool flg_found = false;

			//if (id_section < section_.Count && section.name != null)
			{
				for (i = 0, flg_found = false; !flg_found && section.subsection != null && i < section.subsection.Count; i++)
				{
					if (subsection.name == section.subsection[i].name)
					{
						for (j = 0; j < subsection.element.Count; j++) AddElement(subsection.element[j], ref section);
						flg_found = true;
					}
				}
				if (!flg_found) section.subsection.Add(section);
			}
			return flg_found;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool AddElement(T_XMLElement element, ref T_XMLSection section)
		{
			Int32 i, j;
			bool flg_found = false;
			T_XMLElement element_change = element;

			if (element.name != null)
			{
				for (i = 0; !flg_found && section.element != null && i < section.element.Count; i++)
				{
					if (element.name == section.element[i].name)
					{
						for (j = 0; j < element.attribute.Count; j++) AddAttribute(element.attribute[j], ref element_change);
						flg_found = true;
						section.element[i] = element_change;
					}
				}
				if (!flg_found)
				{
					if (section.element == null) section.element = new List<T_XMLElement>();
					section.element.Add(element);
				}
			}
			return flg_found;
		}
		//public bool AddElement(T_XMLElement element, Int32 id_section)
		//{
		//	Int32 i, j;
		//	bool flg_found = false;

		//	if (id_section < section_.Count && element.name != null)
		//	{
		//		for (i = 0; !flg_found && i < section_[id_section].element.Count; i++)
		//		{
		//			if (element.name == section_[id_section].element[i].name)
		//			{
		//				for (j = 0; j < element.attribute.Count; j++) AddAttribute(element.attribute[j], id_section, i);
		//				flg_found = true;
		//			}
		//		}
		//		if (!flg_found) section_[id_section].element.Add(element);
		//	}
		//	return flg_found;
		//}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool AddAttribute(T_XMLAttribute attribute, ref T_XMLElement element)
		{
			Int32 i;
			bool flg_found = false;

			for (i = 0; !flg_found && i < element.attribute.Count; i++)
			{
				if (attribute.name == element.attribute[i].name)
				{
					element.attribute[i] = attribute;
					flg_found = true;
				}
			}
			if (!flg_found) element.attribute.Add(attribute);
			return flg_found;
		}
		//public bool AddAttribute(T_XMLAttribute attribute, Int32 id_section, Int32 id_element)
		//{
		//	Int32 i;
		//	bool flg_found = false;

		//	if (id_section < section_.Count && id_element < section_[id_section].element.Count)
		//	{
		//		for (i = 0; !flg_found && i < section_[id_section].element[id_element].attribute.Count; i++)
		//		{
		//			if (attribute.name == section_[id_section].element[id_element].attribute[i].name)
		//			{
		//				section_[id_section].element[id_element].attribute[i] = attribute;
		//				flg_found = true;
		//			}
		//		}
		//		if (!flg_found) section_[id_section].element[id_element].attribute.Add(attribute);
		//	}
		//	return flg_found;
		//}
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
		public void SetVCH(String section, String name, String type, String value, Int32 id_vch = 0)
		{
			List<T_XMLAttribute> attribute = new List<T_XMLAttribute>();

			attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
			attribute.Add(new T_XMLAttribute(Constants.aTYPE, type));
			attribute.Add(new T_XMLAttribute(Constants.aVALUE, value));

			SetElement(Constants.sVCH_VIEW_CONFIG + id_vch.ToString(), section, name, Constants.ePARAMETER, attribute);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public String GetVCH(String section, String element, Int32 id_vch = 0)
		{
			return Get(Constants.sVCH_VIEW_CONFIG + id_vch.ToString(), section, element, Constants.aVALUE);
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
		public bool GetControl_AppConfig(String element, out Int32 data)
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
		public void SetAppOptions_Color(String name, String data)
		{
			Set(Constants.sAPP_OPTIONS, name, Constants.aPEN_COLOR, data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetAppOptions_PenWidth(String element, out Int32 data)
		{
			bool find_attribute = false;
			string str;

			data = 1;
			if ((str = Get(Constants.sAPP_OPTIONS, element, Constants.aPEN_WIDTH)) != null)
			{
				if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
					find_attribute = true;
			}
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetAppOptions_PointRadius(String element, out Int32 data)
		{
			bool find_attribute = false;
			string str;

			data = 1;
			if ((str = Get(Constants.sAPP_OPTIONS, element, Constants.aPOINT_RADIUS)) != null)
			{
				if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
					find_attribute = true;
			}
			return find_attribute;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetAppOptions_PenColor(String element, out Color pen_color)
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
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool IsSection(String data)
		{
			bool result = false;

			switch (data)
			{
				case Constants.sCONTROL_CONFIG:
				case Constants.sAPP_CONFIG:
				case Constants.sAPP_OPTIONS:
				case Constants.sFORM_CONFIG:
				case Constants.sIMAGE_CONFIG:
				case Constants.sVCH_VIEW_CONFIG:
				case Constants.sASCAN_CONFIG:
				//case Constants.sESCAN_CONFIG:
				case Constants.sBSCAN_CONFIG:
				case Constants.sCSCAN_AMPLITUDE_CONFIG:
				case Constants.sCSCAN_POSITION_CONFIG: result = true; break;
			}
			result = result ? result : data.Contains(Constants.sVCH_VIEW_CONFIG);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool IsElement(String data)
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

		#endregion

		#region Members Private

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
						element.type = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						element.name = attribute.value = reader.GetAttribute(attribute.name);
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
						element.type = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						element.name = attribute.value = reader.GetAttribute(attribute.name);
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
						element.type = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						element.name = attribute.value = reader.GetAttribute(attribute.name);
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
			T_XMLSection subsection;
			Int32 result = -1;
			bool end_subsection, end_section = false;

			section.name = reader.Name;
			section.element = null;
			while (reader.Read() && !end_section)
			{
				if (reader.NodeType == XmlNodeType.EndElement) end_section = true;
				else if (reader.NodeType == XmlNodeType.Element && IsElement(reader.Name))
				{
					element = new T_XMLElement();
					ReadAttribute(reader, ref element);
					if (section.element == null) section.element = new List<T_XMLElement>();
					section.element.Add(element);
				}
				else if (IsSection(reader.Name))
				{
					if (section.subsection == null) section.subsection = new List<T_XMLSection>();
					subsection = new T_XMLSection();
					subsection.element = new List<T_XMLElement>();
					subsection.name = reader.Name;
					end_subsection = false;
					while (reader.Read() && !end_subsection)
					{
						if (reader.NodeType == XmlNodeType.EndElement) end_subsection = true;
						else if (reader.NodeType == XmlNodeType.Element && IsElement(reader.Name))
						{
							element = new T_XMLElement();
							ReadAttribute(reader, ref element);
							subsection.element.Add(element);
						}
					}
					section.subsection.Add(subsection);
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResetData_ScanConfig()
		{
			T_XMLSection section;
			T_XMLElement element;

			// Image Config
			section = new T_XMLSection();
			section.name = Constants.sIMAGE_CONFIG;
			section.element = new List<T_XMLElement>();

			// A-Scan Config
			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_ASCAN_HORIZONTAL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			// B-Scan Config
			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_BSCAN_ASCAN;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			// C-Scan Config
			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_CSCAN_PARALLEL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			section_.Add(section);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResetData_ImageConfig(ref T_XMLSection section)
		{
			T_XMLElement element;

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_INTERPOLATED;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.img_INTERPOLATED));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_PALETTE;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tSTRING));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "arco iris"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_PALETTE_COLORS;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "256"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_PALETTE_LOW;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_PALETTE_HIGH;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "256"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_MEAN_FILTER_ENABLED;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_MEAN_FILTER_KERNEL_X;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "2"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_MEAN_FILTER_KERNEL_Y;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "2"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_MEDIAN_FILTER_ENABLED;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_MEDIAN_FILTER_KERNEL_X;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "2"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_MEDIAN_FILTER_KERNEL_Y;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "2"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_ASPECT_RATIO;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_HORIZONTAL_MIRROR;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_VERTICAL_MIRROR;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.type = Constants.ePARAMETER;
			element.name = Constants.img_ORTHOGONAL;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, element.name));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
			section.element.Add(element);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResetData_VCHConfig(Int32 n_vch)
		{
			T_XMLSection section, section_vch;
			//T_XMLElement element;
			Int32 i;

			// Virtual Channel View Config
			for (i=0; i<n_vch; i++)
			{
				section_vch = new T_XMLSection();
				section_vch.name = Constants.sVCH_VIEW_CONFIG + i.ToString();
				section_vch.element = null;// new List<T_XMLElement>();
				section_vch.subsection = new List<T_XMLSection>();

				//section = new T_XMLSection();
				//section.name = Constants.sESCAN_CONFIG;
				//section.element = new List<T_XMLElement>();

				//ResetData_ImageConfig(ref section);

				//section_vch.subsection.Add(section);

				section = new T_XMLSection();
				section.name = Constants.sBSCAN_CONFIG;
				section.element = new List<T_XMLElement>();

				ResetData_ImageConfig(ref section);

				section_vch.subsection.Add(section);

				section = new T_XMLSection();
				section.name = Constants.sCSCAN_AMPLITUDE_CONFIG;
				section.element = new List<T_XMLElement>();

				ResetData_ImageConfig(ref section);

				section_vch.subsection.Add(section);

				section = new T_XMLSection();
				section.name = Constants.sCSCAN_POSITION_CONFIG;
				section.element = new List<T_XMLElement>();

				ResetData_ImageConfig(ref section);

				section_vch.subsection.Add(section);

				section_.Add(section_vch);
			}

		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void CreateFile(String file_name)
		{
			XmlWriterSettings settings = new XmlWriterSettings();
			XmlWriter xml_writer = null;
			Int32 s, ss, e, a;

			if (file_name == null || file_name == "") return;
			settings.Indent = true;
			settings.IndentChars = ("   ");
			xml_writer = XmlWriter.Create(file_name, settings);

			// Write a Comment node.
			xml_writer.WriteComment("ScanView Config View File");

			// ROOT start
			xml_writer.WriteStartElement("ScanView");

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
				for (e = 0; section_[s].element != null && e < section_[s].element.Count; e++)
				{
					xml_writer.WriteStartElement(section_[s].element[e].type);
					for (a = 0; a < section_[s].element[e].attribute.Count; a++)
						xml_writer.WriteAttributeString(section_[s].element[e].attribute[a].name, section_[s].element[e].attribute[a].value);
					xml_writer.WriteEndElement();
				}
				if (section_[s].subsection != null)
				{
					for (ss = 0; ss < section_[s].subsection.Count; ss++)
					{
						xml_writer.WriteStartElement(section_[s].subsection[ss].name);
						for (e = 0; section_[s].subsection[ss].element != null && e < section_[s].subsection[ss].element.Count; e++)
						{
							xml_writer.WriteStartElement(section_[s].subsection[ss].element[e].type);
							for (a = 0; a < section_[s].subsection[ss].element[e].attribute.Count; a++)
								xml_writer.WriteAttributeString(section_[s].subsection[ss].element[e].attribute[a].name, section_[s].subsection[ss].element[e].attribute[a].value);
							xml_writer.WriteEndElement();
						}
						xml_writer.WriteEndElement();
					}
				}
				xml_writer.WriteEndElement();
			}

			xml_writer.WriteEndElement();

			xml_writer.Flush();
			xml_writer.Close();
			file_name_ = file_name;
		}

        #endregion
    }
}
