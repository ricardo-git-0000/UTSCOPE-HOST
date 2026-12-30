using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Xml;

namespace UTGraph.TOOLS
{
	#region Interfaces

	#endregion Interfaces

	public class XMLFile// : IXMLFile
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
		public void Clear()
		{ 
			if (section_ != null) section_.Clear();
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
					if (subsection == null)
					{
						find_subsection = true;
						for (j = 0; section_[i].element != null && j < section_[i].element.Count && !find_element; j++)
						{
							if (find_element = section_[i].element[j].name == name)
							{
								foreach (T_XMLAttribute item in attribute)
								{
									find_attribute = item.name == Constants.aNAME;
									for (k = 0; k < section_[i].element[j].attribute.Count && !find_attribute; k++)
									{
										if (find_attribute = section_[i].element[j].attribute[k].name == item.name)
										{
											section_[i].element[j].attribute[k] = new T_XMLAttribute(item.name, item.value);
										}
									}
									if (!find_attribute)
									{
										find_attribute = true;
										section_[i].element[j].attribute.Add(new T_XMLAttribute(item.name, item.value));
									}
								}
							}
						}
						if (!find_element && section_[i].element != null)
						{
							find_element = true;
							section_[i].element.Add(new T_XMLElement(name, type, new List<T_XMLAttribute>(attribute)));
						}

						//section_.Add(new T_XMLSection(section, new T_XMLElement(name, type, new List<T_XMLAttribute>(attribute))));
						//find_attribute = true;
					}
					else
					{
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
				if (subsection == null) section_.Add(new T_XMLSection(section, new T_XMLElement(name, type, new List<T_XMLAttribute>(attribute))));
				else section_.Add(new T_XMLSection(section, new T_XMLSection(subsection, new T_XMLElement(name, type, new List<T_XMLAttribute>(attribute)))));
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Set(String section, String element, String attribute, String value)
		{
			Int32 i, j, k, s;
			bool find_node = false, find_attribute = false;

			for (i = 0; i < section_.Count && !find_attribute; i++)
			{
				if (section_[i].name == section)
				{
					for (j = 0; section_[i].element != null && j < section_[i].element.Count && !find_attribute; j++)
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
				else
				{
					for (s = 0; section_[i].subsection != null && s < section_[i].subsection.Count && !find_attribute; s++)
					{
						if (section_[i].subsection[s].name == section)
						{
							for (j = 0; section_[i].subsection[s].element != null && j < section_[i].subsection[s].element.Count && !find_attribute; j++)
							{
								for (k = 0; k < section_[i].subsection[s].element[j].attribute.Count && !find_attribute; k++)
								{
									if (section_[i].subsection[s].element[j].attribute[k].value == element) find_node = true;
									else if (find_node && section_[i].subsection[s].element[j].attribute[k].name == attribute)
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
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Set(String section, String subsection, String element, String attribute, String value)
		{
			Int32 i, j, k, s;
			bool find_node = false, find_attribute = false;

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
									if (section_[i].subsection[s].element[j].attribute[k].value == element) find_node = true;
									else if (find_node && section_[i].subsection[s].element[j].attribute[k].name == attribute)
									{
										section_[i].subsection[s].element[j].attribute[k] = new T_XMLAttribute(attribute, value);
										find_attribute = true;
									}
								}
							}
						}
					}
					//for (j = 0; section_[i].element != null && j < section_[i].element.Count && !find_attribute; j++)
					//{
					//	for (k = 0; k < section_[i].element[j].attribute.Count && !find_attribute; k++)
					//	{
					//		if (section_[i].element[j].attribute[k].value == element) find_node = true;
					//		else if (find_node && section_[i].element[j].attribute[k].name == attribute)
					//		{
					//			section_[i].element[j].attribute[k] = new T_XMLAttribute(attribute, value);
					//			find_attribute = true;
					//		}
					//	}
					//}
				}
			}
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
		public FontStyle ConvertToFontStyle(String str)
		{
			FontStyle result = FontStyle.Regular;
			bool flag = false;

			if (str.Contains("Regular"))
			{
				if (flag) result |= FontStyle.Regular;
				else result = FontStyle.Regular;
				flag = true;
			}
			if (str.Contains("Bold"))
			{
				if (flag) result |= FontStyle.Bold;
				else result = FontStyle.Bold;
				flag = true;
			}
			if (str.Contains("Italic"))
			{
				if (flag) result |= FontStyle.Italic;
				else result = FontStyle.Italic;
				flag = true;
			}
			if (str.Contains("Underline"))
			{
				if (flag) result |= FontStyle.Underline;
				else result = FontStyle.Underline;
				flag = true;
			}
			if (str.Contains("Strikeout"))
			{
				if (flag) result |= FontStyle.Strikeout;
				else result = FontStyle.Strikeout;
				flag = true;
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
								for (k = 0; section_[i].subsection[s].element[j].attribute != null && k < section_[i].subsection[s].element[j].attribute.Count && !find_attribute; k++)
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
		public List<T_XMLElement> GetElementsType(String section, String subsection, String type)
		{
			Int32 i, j, s;
			bool find_subsection = false;
			List<T_XMLElement> result = new List<T_XMLElement>();

			for (i = 0; i < section_.Count && !find_subsection; i++)
			{
				if (section_[i].name == section)
				{
					for (s = 0; section_[i].subsection != null && s < section_[i].subsection.Count && !find_subsection; s++)
					{
						if (section_[i].subsection[s].name == subsection)
						{
							find_subsection = true;
							for (j = 0; j < section_[i].subsection[s].element.Count; j++)
							{
								if (section_[i].subsection[s].element[j].type == type)
								{
									result.Add(section_[i].subsection[s].element[j]);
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

		#endregion
	}	
}
