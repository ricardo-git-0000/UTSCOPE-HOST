using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Xml;

namespace UTGraph.TOOLS
{
	public class XMLViewConfiguration : XMLFile
	{

		#region Data Types

		#endregion

		#region Fields

		private String file_name_ = null;

		#endregion

		#region Properties

		public String FileName { get => file_name_; set => file_name_ = value; }

        #endregion Properties

        #region Members Public

        // -----------------------------------------------------------------------------
        /**
				 
		*/
        // -----------------------------------------------------------------------------
        public XMLViewConfiguration(String file_name = null)//, Func<String, bool> IsSectionFunction, Func<String, bool> IsElementFunction)
		{
			XmlReader reader = null;
			T_XMLSection section;

			if (file_name != null && File.Exists(file_name))
			{
				using (reader = XmlReader.Create(file_name))
				{
					//if (reader.NodeType != XmlNodeType.None)
					{
						while (reader.Read())
						{
							if (reader.NodeType == XmlNodeType.Element && IsSection(reader.Name))
							//if (reader.NodeType == XmlNodeType.Element && ((IsSectionFunction != null && IsSectionFunction(reader.Name)) || IsSection(reader.Name)))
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
		public bool IsSection(String data)
		{
			bool result = false;

			switch (data)
			{
				case Constants.sIMAGE_CONFIG:
				//case Constants.sVCH_VIEW_CONFIG:
				case Constants.sASCAN_CONFIG:
				case Constants.sASCAN_HORIZONTAL_CONFIG:
				case Constants.sASCAN_VERTICAL_CONFIG:
				case Constants.sESCAN_CONFIG:
				case Constants.sESCAN_PCI_CONFIG:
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
				case Constants.eMEASURE:
				case Constants.eGATE:
				case Constants.eGRAPH_LINE:
				case Constants.eGRAPH_SIGNAL:
				case Constants.eCURSOR:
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
		//public void SetVCH(String section, String element, String data, Int32 id_vch = 0)
		//{
		//	Set(Constants.sVCH_VIEW_CONFIG + id_vch.ToString(), section, element, Constants.aVALUE, data);
		//}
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
		public bool GetColor(String section, String name, out Color color, Int32 id_vch = 0)
		{
			String str;
			Int32 a, r, g, b;
			bool result = false;

			color = Color.Blue;
			if ((str = Get(Constants.sVCH_VIEW_CONFIG + id_vch.ToString(), section, name, Constants.aPEN_COLOR)) != null)
			{
				if (ColorToARGB(str, out a, out r, out g, out b)) color = Color.FromArgb(a, r, g, b);
				else color = Color.FromName(str);
				result = true;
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
					case Constants.eGRAPH_LINE:
						element.type = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						element.name = attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aENABLED;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aCANVAS_SIZE_POINT;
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
					case Constants.eGRAPH_SIGNAL:
						element.type = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						element.name = attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aENABLED;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aPEN_COLOR;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aBACK_COLOR;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aPEN_WIDTH;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);
						break;
					case Constants.eCURSOR:
						element.type = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						element.name = attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aENABLED;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aCANVAS_POINT;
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
					case Constants.eMEASURE:
						element.type = reader.Name;
						element.attribute = new List<T_XMLAttribute>();

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aNAME;
						element.name = attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aENABLED_CURSOR_1;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aENABLED_CURSOR_2;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aENABLED_DIFF;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aFONT;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aFONT_SIZE;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aFONT_STYLE;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);
						break;
					case Constants.eGATE:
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

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aFONT;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aFONT_SIZE;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aFONT_STYLE;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aPRECISION_AMPLITUDE;
						attribute.value = reader.GetAttribute(attribute.name);
						element.attribute.Add(attribute);

						attribute = new T_XMLAttribute();
						attribute.name = Constants.aPRECISION_POSITION;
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
		private Int32 ReadSection(XmlReader reader, ref T_XMLSection section)//, Func<String, bool> IsElementFunction, ref T_XMLSection section)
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
				//else if (reader.NodeType == XmlNodeType.Element && ((IsElementFunction != null && IsElementFunction(reader.Name)) || IsElement(reader.Name)))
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
						//else if (reader.NodeType == XmlNodeType.Element && ((IsElementFunction != null && IsElementFunction(reader.Name)) || IsElement(reader.Name)))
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
        public void ClearFile()
        {
			Clear();
            CreateFile(file_name_);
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
			Int32 s, ss, e, a;

			if (file_name == null || file_name == "") return;
			settings.Indent = true;
			settings.IndentChars = ("   ");
			xml_writer = XmlWriter.Create(file_name, settings);

			// Write a Comment node.
			xml_writer.WriteComment("Config Image View File");

			// ROOT start
			xml_writer.WriteStartElement("ImageView");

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
						if (section_[s].subsection[ss].name == null || section_[s].subsection[ss].name == "")
							xml_writer.WriteStartElement("null");
						else xml_writer.WriteStartElement(section_[s].subsection[ss].name);
						for (e = 0; section_[s].subsection[ss].element != null && e < section_[s].subsection[ss].element.Count; e++)
						{
							if (section_[s].subsection[ss].element[e].type != null)
							{
								xml_writer.WriteStartElement(section_[s].subsection[ss].element[e].type);
								for (a = 0; a < section_[s].subsection[ss].element[e].attribute.Count; a++)
								{
									if (section_[s].subsection[ss].element[e].attribute[a].value != null)
										xml_writer.WriteAttributeString(section_[s].subsection[ss].element[e].attribute[a].name, section_[s].subsection[ss].element[e].attribute[a].value);
								}									
								xml_writer.WriteEndElement();
							}
						}
						xml_writer.WriteEndElement();
					}
				}
				xml_writer.WriteEndElement();
			}

			xml_writer.WriteEndElement();

			xml_writer.Flush();
			xml_writer.Close();
		}

        #endregion
    }
}
