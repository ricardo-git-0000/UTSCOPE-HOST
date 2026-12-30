using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Xml;

namespace UTView.TOOLS
{
	public class XMLINIConfig : XMLFile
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
		public XMLINIConfig()
        {
			ResetData_APPConfig();
		}
		// -----------------------------------------------------------------------------
		/**
				 
		*/
		// -----------------------------------------------------------------------------
		public XMLINIConfig(String file_name)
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
			//else ResetData_ControlConfig();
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
		public void Set_APPConfig(String element, String data)
		{
			Set(Constants.sAPP_CONFIG, element, Constants.aVALUE, data);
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
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_LOG_FILES_PATH));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tSTRING));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, ""));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_LOG_FILES_ENABLED));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
			section.element.Add(element);

            element = new T_XMLElement();
            element.name = Constants.ePARAMETER;
            element.attribute = new List<T_XMLAttribute>();
            element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_ACQ_FILE_SCANNING_ENABLED));
            element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
            element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "1"));
            section.element.Add(element);
            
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
            element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_CONTROL_SERVER_ENABLED));
            element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
            element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "0"));
            section.element.Add(element);            

            element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_IP_ADDRESS));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tSTRING));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "192.168.2.10"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_TCP_PORT));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "5001"));
			section.element.Add(element);

			element = new T_XMLElement();
			element.name = Constants.ePARAMETER;
			element.attribute = new List<T_XMLAttribute>();
			element.attribute.Add(new T_XMLAttribute(Constants.aNAME, Constants.app_UDP_PORT));
			element.attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
			element.attribute.Add(new T_XMLAttribute(Constants.aVALUE, "6008"));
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

		#endregion Public Methods

	}
}
