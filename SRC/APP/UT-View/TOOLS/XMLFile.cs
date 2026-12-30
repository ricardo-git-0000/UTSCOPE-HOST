using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Xml;

namespace UTView.TOOLS
{
	#region Interfaces

	public interface IXMLFile
	{
		void Set(String section, String element, String attribute, String value);
		String Get(String section, String element, String attribute);
	}

	#endregion

	public class XMLFile : IXMLFile
	{
		#region Data Types

		public struct T_XMLAttribute
		{
			public String name { get; set; }
			public String value { get; set; }

			public T_XMLAttribute(String name_data, String value_data)
			{
				name = name_data;
				value = value_data;
			}
		}

		public struct T_XMLElement
		{
			public String type;
			public String name;
			public List<T_XMLAttribute> attribute;
			public T_XMLElement(String name_data, String type_data, List<T_XMLAttribute> attribute_data)
			{
				type = type_data;
				name = name_data;
				attribute = attribute_data;
			}
		}

		public struct T_XMLSection
		{
			public String name;
			public List<T_XMLElement> element;
			public List<T_XMLSection> subsection;
			public T_XMLSection(String name_data, List<T_XMLSection> subsection_data, List<T_XMLElement> element_data)
			{
				name = name_data;
				subsection = subsection_data;
				element = element_data;
			}
			public T_XMLSection(String name_data, T_XMLSection subsection_data, T_XMLElement element_data)
			{
				name = name_data;
				subsection = new List<T_XMLSection>();
				subsection.Add(subsection_data);
				element = new List<T_XMLElement>();
				element.Add(element_data);
			}
			public T_XMLSection(String name_data, T_XMLSection subsection_data)
			{
				name = name_data;
				subsection = new List<T_XMLSection>();
				subsection.Add(subsection_data);
				element = null;
			}
			public T_XMLSection(String name_data, T_XMLElement element_data)
			{
				name = name_data;
				subsection = null;
				element = new List<T_XMLElement>();
				element.Add(element_data);
			}
		}

		#endregion

		#region Fields

		public List<T_XMLSection> section_ = new List<T_XMLSection>();

		#endregion

		#region Members Public

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public XMLFile()
		{
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Set(String section, String element, String attribute, String value)
		{
			Int32 i, j, k;
			bool find_node = false, find_attribute = false; ;

			for (i = 0; i < section_.Count && !find_attribute; i++)
			{
				if (section_[i].name == section)
				{
					for (j = 0; j < section_[i].element.Count && !find_attribute; j++)
					{
						for (k = 0; k < section_[i].element[j].attribute.Count && !find_attribute; k++)
						{
							if (section_[i].element[j].attribute[k].value == element) find_node = true;
							else if (find_node && section_[i].element[j].attribute[k].name == attribute)
							{
								section_[i].element[j].attribute[k] = new T_XMLAttribute(attribute, value);
								find_attribute = true;
							}
						}
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetElement(String section, String subsection, String name, String type, List<T_XMLAttribute> attribute)
		{
			Int32 i, j, k, s;
			bool find_section = false, find_subsection = false, find_element = false, find_attribute = false;

			for (i = 0; i < section_.Count && !find_attribute; i++)
			{
				if (section_[i].name == section)
				{
					find_section = true;
					for (s = 0; section_[i].subsection != null && s < section_[i].subsection.Count && !find_attribute; s++)
					{
						if (section_[i].subsection[s].name == subsection)
						{
							find_subsection = true;
							for (j = 0; section_[i].subsection[s].element != null && j < section_[i].subsection[s].element.Count && !find_element; j++)
							{
								if (find_element = section_[i].subsection[s].element[j].name == name)
								{
									foreach (T_XMLAttribute item in attribute)
									{
										find_attribute = item.name == Constants.aNAME;
										for (k = 0; k < section_[i].subsection[s].element[j].attribute.Count && !find_attribute; k++)
										{
											if (find_attribute = section_[i].subsection[s].element[j].attribute[k].name == item.name)
											{
												section_[i].subsection[s].element[j].attribute[k] = new T_XMLAttribute(item.name, item.value);
											}
										}
										if (!find_attribute)
										{
											find_attribute = true;
											section_[i].subsection[s].element[j].attribute.Add(new T_XMLAttribute(item.name, item.value));
										}
									}
								}
							}
							if (!find_element && section_[i].subsection[s].element != null)
							{
								find_element = true;
								section_[i].subsection[s].element.Add(new T_XMLElement(name, type, new List<T_XMLAttribute>(attribute)));
							}
						}
					}
					if (!find_subsection && section_[i].subsection != null)
					{
						find_subsection = true;
						section_[i].subsection.Add(new T_XMLSection(subsection, new T_XMLElement(name, type, new List<T_XMLAttribute>(attribute))));
					}
				}
			}
			if (!find_section)
			{
				find_section = true;
				section_.Add(new T_XMLSection(section, new T_XMLSection(subsection, new T_XMLElement(name, type, new List<T_XMLAttribute>(attribute)))));
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool Set(String section, String subsection, String element, String attribute, String value)
		{
			Int32 i, j, k, s;
			bool find_element = false, find_attribute = false;

			for (i = 0; i < section_.Count && !find_attribute; i++)
			{
				if (section_[i].name == section)
				{
					for (s = 0; section_[i].subsection != null && s < section_[i].subsection.Count && !find_attribute; s++)
					{
						if (section_[i].subsection[s].name == subsection)
						{
							for (j = 0; section_[i].subsection[s].element != null && j < section_[i].subsection[s].element.Count && !find_attribute; j++)
							{
								for (k = 0; k < section_[i].subsection[s].element[j].attribute.Count && !find_attribute; k++)
								{
									if (section_[i].subsection[s].element[j].attribute[k].value == element) find_element = true;
									else if (find_element && section_[i].subsection[s].element[j].attribute[k].name == attribute)
									{
										section_[i].subsection[s].element[j].attribute[k] = new T_XMLAttribute(attribute, value);
										find_attribute = true;
									}
								}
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
		public String Get(String section, String element, String attribute)
		{
		Int32 i, j, k;
		bool find_node = false, find_attribute = false;
		String result = null;

			for (i = 0; i < section_.Count && !find_attribute; i++)
			{
				if (section_[i].name == section)
				{
					for (j = 0; j < section_[i].element.Count && !find_attribute; j++)
					{
						for (k = 0; k < section_[i].element[j].attribute.Count && !find_attribute; k++)
						{
							if (section_[i].element[j].attribute[k].value == element) find_node = true;
							else if (find_node && section_[i].element[j].attribute[k].name == attribute)
							{
								result = section_[i].element[j].attribute[k].value;
								find_attribute = true;
							}
						}
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public String Get(String section, String subsection, String element, String attribute)
		{
			Int32 i, j, k, s;
			bool find_node = false, find_attribute = false;
			String result = null;

			for (i = 0; i < section_.Count && !find_attribute; i++)
			{
				if (section_[i].name == section)
				{
					for (s = 0; section_[i].subsection != null && s < section_[i].subsection.Count && !find_attribute; s++)
					{
						if (section_[i].subsection[s].name == subsection)
						{
							for (j = 0; j < section_[i].subsection[s].element.Count && !find_attribute; j++)
							{
								for (k = 0; k < section_[i].subsection[s].element[j].attribute.Count && !find_attribute; k++)
								{
									if (section_[i].subsection[s].element[j].attribute[k].value == element) find_node = true;
									else if (find_node && section_[i].subsection[s].element[j].attribute[k].name == attribute)
									{
										result = section_[i].subsection[s].element[j].attribute[k].value;
										find_attribute = true;
									}
								}
							}
						}
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void GetArrayFloat(String file_name, String node, String element, List<float> array_float)
		{
			XmlReader reader = null;
			bool find_attribute = false, find_node = false;
			String type = "", value = "";

			array_float.Clear();
			if (File.Exists(file_name))
			{
				using (reader = XmlReader.Create(file_name))
				{
					while (reader.Read() && !find_node)
					{
						if (reader.NodeType == XmlNodeType.Element && reader.Name == node)
							find_node = true;
					}

					while (find_node && reader.Read() && !find_attribute)
					{
						if (reader.NodeType == XmlNodeType.Element && reader.Name == Constants.ePARAMETER)
						{
							if (reader.GetAttribute(Constants.aNAME) == element)
							{
								type = reader.GetAttribute(Constants.aTYPE);
								value = reader.GetAttribute(Constants.aVALUE);
								if (value != null && type == Constants.tARRAY_FLOAT && ToFloatArray(value, array_float))
									find_attribute = true;
							}
						}
					}

				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetInt32(String file_name, String node, String element, out Int32 data_int)
		{
			XmlReader reader = null;
			bool find_attribute = false, find_node = false;
			String type = "", value = "";

			data_int = 0;
			if (File.Exists(file_name))
			{
				using (reader = XmlReader.Create(file_name))
				{
					while (reader.Read() && !find_node)
					{
						if (reader.NodeType == XmlNodeType.Element && reader.Name == node)
							find_node = true;
					}

					while (find_node && reader.Read() && !find_attribute)
					{
						if (reader.NodeType == XmlNodeType.Element && reader.Name == Constants.ePARAMETER)
						{
							if (reader.GetAttribute(Constants.aNAME) == element)
							{
								type = reader.GetAttribute(Constants.aTYPE);
								value = reader.GetAttribute(Constants.aVALUE);
								if (type == Constants.tINT32 &&
										Int32.TryParse(value, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
									find_attribute = true;
							}
						}
					}

				}
			}
			return find_attribute;
		}

		#endregion

		#region Members Private

		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public bool ToFloatArray(String str, List<float> array)
		{
			Int32 i;
			float value;
			bool flag_end, result = false;
			String str_float = "";
			char sepdec;

			array.Clear();
			for (i = 0, flag_end = false; !flag_end && i <= str.Length; i++)
			{
				if (str[i] == ']')
				{
					sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
					if (float.TryParse(str_float.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out value))
						//if (float.TryParse(str_float, NumberStyles.Any, CultureInfo.InvariantCulture, out value))
					{
						array.Add(value);
						result = true;
					}
					flag_end = true;
				}
				else if (str[i] == ',')
				{
					sepdec = Convert.ToChar(CultureInfo.CurrentCulture.NumberFormat.NumberDecimalSeparator);
					if (float.TryParse(str_float.Replace(",", sepdec.ToString()).Replace(".", sepdec.ToString()), out value))
						//if (float.TryParse(str_float, NumberStyles.Any, CultureInfo.InvariantCulture, out value))
						array.Add(value);
					str_float = "";
				}
				else if ((str[i] >= '0' && str[i] <= '9') || str[i] == '.')
				{
					str_float += str[i];
				}
			}
			return result;
		}

		#endregion
	}	
}
