// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <io.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "cxml.h"
#include "log.h"
#include "xml_err.h"

// _____________________________________________________________________________
// ------ CXML class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML::CXML()
{
    LoadFile(file_name_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML::CXML(string file_name)
{
	LoadFile(file_name);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML::~CXML()
{
    file_name_ = "";
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML::ReLoadFile(void)
{
    return LoadFile(file_name_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML::LoadFile(string file_name)
{
FILE *f = NULL;
char *buffer = NULL;
size_t size_file, read_size;

    msg_err_ = "";
    if (file_name == "") return ELOG(charEXML_FILE, EXML_FILE);

    // Check for existence.  
    if (_access((char*)file_name.c_str(), 0) == 0)
    {
        // Check for read-write permission.  
        if (_access((char*)file_name.c_str(), 6) == 0)
        {
            if ((f = fopen(file_name.c_str(), "rt")) != NULL)
            {
                fseek(f, 0, SEEK_END);
                size_file = ftell(f);
                fseek(f, 0, SEEK_SET);
                if (size_file > 0)
                {
                    if ((buffer = (char*)malloc(size_file + 100)) != NULL)
                    {
                        //if ((read_size = fread(buffer, 1, size_file, f)) == size_file)
                        //{
                        read_size = fread(buffer, 1, size_file, f);
                        xml_result_ = doc_.load_buffer(buffer, read_size);
                        //}
                        free(buffer);
                    }
                }
                fclose(f);
            }
            else xml_result_ = doc_.load_file(file_name_.c_str());
            file_name_ = file_name;
        }
    }
    return GetError();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML::GetError(void)
{
   if (!(xml_result_))
   {
      CXML::msg_err_ = "XML File '" + CXML::file_name_ + "' Error description: " + CXML::xml_result_.description();
      return (int)ELOG((char *)CXML::msg_err_.c_str(), (int)EXML_FILE);
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML::GetAttribute_Float (pugi::xml_attribute *attribute, char *name, CXMLParameter<float> *parameter)
{
bool result = false, flag_end = false;
pugi::xml_attribute next_attribute;
float data;
string str;
int i;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XML_tFloat) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         //if (update || !parameter->Update())
         {
            str = string(next_attribute.value());
#if defined(_MSC_VER)
//            str = next_attribute.value();
            for (i=1, flag_end=false; !flag_end && i<=str.length(); i++)
            {
               if (str[i] == ',')
               {
                  str[i] = '.';
                  flag_end = true;
               }
            }
            data = std::stof(str);
#else
//            str = next_attribute.value();
            for (i=1, flag_end=false; !flag_end && i<=str.Length(); i++)
            {
               if (str[i] == ',')
               {
                  str[i] = '.';
                  flag_end = true;
               }
            }
            data = StrToFloat(str);
#endif
            parameter->Set(data);
            result = true;
         }
//         next_attribute = next_attribute.next_attribute();
//         if (strcmp(next_attribute.name(), XMLCFG_pValue) == 0)
//         {
//#if defined(_MSC_VER)
//            *parameter = std::stof(string(next_attribute.value()));
//#else
//            *parameter = StrToFloat(string(next_attribute.value()));
//#endif
//            result = true;
//         }
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//bool CXML::GetAttribute_Float (pugi::xml_attribute *attribute, char *name, float *parameter)
//{
//bool result = false;
//pugi::xml_attribute next_attribute;
//
//   if (strcmp(attribute->value(), name) == 0)
//   {
//      next_attribute = attribute->next_attribute();
//      if (strcmp(next_attribute.value(), XML_tFloat) == 0)
//      {
//         next_attribute = next_attribute.next_attribute();
//         if (strcmp(next_attribute.name(), XML_pValue) == 0)
//         {
//#if defined(_MSC_VER)
//            *parameter = std::stof(string(next_attribute.value()));
//#else
//            *parameter = StrToFloat(string(next_attribute.value()));
//#endif
//            result = true;
//         }
//      }
//   }
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//bool CXML::GetAttribute_String (pugi::xml_attribute *attribute, char *name, string *parameter)
//{
//bool result = false;
//pugi::xml_attribute next_attribute;
//
//   if (strcmp(attribute->value(), name) == 0)
//   {
//      next_attribute = attribute->next_attribute();
//      if (strcmp(next_attribute.value(), XML_tString) == 0)
//      {
//         next_attribute = next_attribute.next_attribute();
//         if (strcmp(next_attribute.name(), XML_pValue) == 0)
//         {
//            *parameter = string(next_attribute.value());
//            result = true;
//         }
//      }
//   }
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML::GetAttribute_String (pugi::xml_attribute *attribute, char *name, CXMLParameter<string> *parameter)
{
bool result = false, flag_end = false;
pugi::xml_attribute next_attribute;
string str;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XML_tString) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         str = next_attribute.value();
         parameter->Set(str);
         result = true;
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML::GetAttribute_Int32 (pugi::xml_attribute *attribute, char *name, CXMLParameter<int> *parameter)
{
bool result = false;
pugi::xml_attribute next_attribute;
int data;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XML_tInt32) == 0)
      {
         next_attribute = next_attribute.next_attribute();
#if defined(_MSC_VER)
         data = std::stoi(string(next_attribute.value()));
#else
         data = StrToInt(string(next_attribute.value()));
#endif
         parameter->Set(data);
         result = true;
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML::GetAttribute_Bool(pugi::xml_attribute* attribute, char* name, CXMLParameter<bool>* parameter)
{
    bool result = false;
    pugi::xml_attribute next_attribute;
    int data;

    if (strcmp(attribute->value(), name) == 0)
    {
        next_attribute = attribute->next_attribute();
        if (strcmp(next_attribute.value(), XML_tInt32) == 0)
        {
            next_attribute = next_attribute.next_attribute();
            data = std::stoi(string(next_attribute.value()));
            parameter->Set(data == 0 ? false : true);
            result = true;
        }
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML::GetAttribute_ArrayFloat (pugi::xml_attribute *attribute, char *name, CXMLParameter<vector<float> > *parameter)
{
bool result = false;
pugi::xml_attribute next_attribute;
int i, start_element;
string str, str_value;
bool fin;
vector<float> data;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XML_tArrayFloat) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         if (strcmp(next_attribute.name(), XML_pStartArrayElement) == 0)
         {
#if defined(_MSC_VER)
            start_element = std::stoi(string(next_attribute.value()));
#else
            start_element = StrToInt(string(next_attribute.value()));
#endif
            next_attribute = next_attribute.next_attribute();
            if (strcmp(next_attribute.name(), XML_pValue) == 0)
            {
               if (data.size() < start_element) data.resize(start_element);
               str = string(next_attribute.value());
#if defined(_MSC_VER)
               for (i=1, fin=false; !fin && i<=str.length(); i++)
#else
               for (i=1, fin=false; !fin && i<=str.Length(); i++)
#endif
               {
                  if (str[i] == ']')
                  {
#if defined(_MSC_VER)
                     data.push_back((float)std::stof(str_value));
#else
                     data.push_back((float)StrToFloat(str_value));
#endif
                     parameter->Set(data);
                     fin = true;
                  }
                  else if (str[i] == ',')
                  {
#if defined(_MSC_VER)
                     data.push_back((float)std::stoi(str_value));
#else
                     data.push_back((float)StrToInt(str_value));
#endif
                     str_value = "";
                  }
                  else if (str[i] >= '0' && str[i] <= '9')
                  {
#if defined(_MSC_VER)
                     //str_int.insert(str_int.length(), i, str[i]);
                     str_value.insert(str_value.length(), 1, str[i]);
#else
                     str_value.Insert(str[i], str_value.Length()+1);
#endif
                  }
               }
               result = true;
            }
         }
         else if (strcmp(next_attribute.name(), XML_pValue) == 0)
         {
            start_element = 0;
            if (data.size() < start_element) data.resize(start_element);
            str = string(next_attribute.value());
#if defined(_MSC_VER)
            for (i=1, fin=false; !fin && i<=str.length(); i++)
#else
            for (i=1, fin=false; !fin && i<=str.Length(); i++)
#endif
            {
               if (str[i] == ']')
               {
                  if (str_value.size() > 0)
                  {
#if defined(_MSC_VER)
                     data.push_back((float)std::stoi(str_value));
#else
                     data.push_back((float)StrToInt(str_value));
#endif
                  }
                  parameter->Set(data);
                  fin = true;
               }
               else if ((str[i] == ',' || str[i] == ' ') && str_value.size() > 0)
               {
#if defined(_MSC_VER)
                  data.push_back((float)std::stof(str_value));
#else
                  data.push_back((float)StrToFloat(str_value));
#endif
                  str_value = "";
               }
               else if ((str[i] >= '0' && str[i] <= '9') || str[i] == '-')
               {
#if defined(_MSC_VER)
                  //str_int.insert(str_int.length(), i, str[i]);
                  str_value.insert(str_value.length(), 1, str[i]);
#else
                  str_value.Insert(str[i], str_value.Length()+1);
#endif
               }
               else if (str[i] == '.')
               {
#if defined(_MSC_VER)
                  //str_int.insert(str_int.length(), i, str[i]);
                  str_value.insert(str_value.length(), 1, ',');
#else
                  str_value.Insert(",", str_value.Length()+1);
#endif
               }
            }
            result = true;
         }
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML::GetAttribute_ArrayFloat (pugi::xml_attribute *attribute, char *name, vector<float> &parameter)
{
bool result = false;
pugi::xml_attribute next_attribute;
int i, start_element;
string str, str_data;
bool fin;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XML_tArrayFloat) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         if (strcmp(next_attribute.name(), XML_pStartArrayElement) == 0)
         {
            start_element = std::stoi(string(next_attribute.value()));
            next_attribute = next_attribute.next_attribute();
            if (strcmp(next_attribute.name(), XML_pValue) == 0)
            {
               if (parameter.size() < start_element) parameter.resize(start_element);
               str = string(next_attribute.value());
               for (i=1, fin=false; !fin && i<=str.length(); i++)
               {
                  if (str[i] == ']')
                  {
                     parameter.push_back((float)std::stof(str_data));
                     fin = true;
                  }
                  else if (str[i] == ',')
                  {
                     parameter.push_back((float)std::stof(str_data));
                     str_data = "";
                  }
                  else if (str[i] >= '0' && str[i] <= '9' || str[i] == '.' || str[i] == '-')
                  {
                     //str_int.insert(str_int.length(), i, str[i]);
                      str_data.insert(str_data.length(), 1, str[i]);
                  }
               }
               result = true;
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
bool CXML::GetAttribute_ArrayDouble(pugi::xml_attribute* attribute, char* name, vector<double>& parameter)
{
    bool result = false;
    pugi::xml_attribute next_attribute;
    int i, start_element;
    string str, str_data;
    bool fin;

    if (strcmp(attribute->value(), name) == 0)
    {
        next_attribute = attribute->next_attribute();
        if (strcmp(next_attribute.value(), XML_tArrayDouble) == 0)
        {
            next_attribute = next_attribute.next_attribute();
            if (strcmp(next_attribute.name(), XML_pStartArrayElement) == 0)
            {
                start_element = std::stoi(string(next_attribute.value()));
                next_attribute = next_attribute.next_attribute();
                if (strcmp(next_attribute.name(), XML_pValue) == 0)
                {
                    if (parameter.size() < start_element) parameter.resize(start_element);
                    str = string(next_attribute.value());
                    for (i = 1, fin = false; !fin && i <= str.length(); i++)
                    {
                        if (str[i] == ']')
                        {
                            parameter.push_back((float)std::stof(str_data));
                            fin = true;
                        }
                        else if (str[i] == ',')
                        {
                            parameter.push_back((double)std::stod(str_data));
                            str_data = "";
                        }
                        else if (str[i] >= '0' && str[i] <= '9' || str[i] == '.' || str[i] == '-')
                        {
                            //str_int.insert(str_int.length(), i, str[i]);
                            str_data.insert(str_data.length(), 1, str[i]);
                        }
                    }
                    result = true;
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
bool CXML::GetAttribute_ArrayUShort (pugi::xml_attribute *attribute, char *name, vector<unsigned short> &parameter)
{
bool result = false;
pugi::xml_attribute next_attribute;
int i, start_element;
string str, str_int;
bool fin;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XML_tArrayUInt16) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         if (strcmp(next_attribute.name(), XML_pStartArrayElement) == 0)
         {
#if defined(_MSC_VER)
            start_element = std::stoi(string(next_attribute.value()));
#else
            start_element = StrToInt(string(next_attribute.value()));
#endif
            next_attribute = next_attribute.next_attribute();
            if (strcmp(next_attribute.name(), XML_pValue) == 0)
            {
               if (parameter.size() < start_element) parameter.resize(start_element);
               str = string(next_attribute.value());
#if defined(_MSC_VER)
               for (i=1, fin=false; !fin && i<=str.length(); i++)
#else
               for (i=1, fin=false; !fin && i<=str.Length(); i++)
#endif
               {
                  if (str[i] == ']')
                  {
#if defined(_MSC_VER)
                     parameter.push_back((unsigned short)std::stoi(str_int));
#else
                     parameter.push_back((unsigned short)StrToInt(str_int));
#endif
                     fin = true;
                  }
                  else if (str[i] == ',')
                  {
#if defined(_MSC_VER)
                     parameter.push_back((unsigned short)std::stoi(str_int));
#else
                     parameter.push_back((unsigned short)StrToInt(str_int));
#endif
                     str_int = "";
                  }
                  else if (str[i] >= '0' && str[i] <= '9')
                  {
#if defined(_MSC_VER)
                     str_int.insert(str_int.length(), 1, str[i]);
#else
                     str_int.Insert(str[i], str_int.Length()+1);
#endif
                  }
               }
               result = true;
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
bool CXML::GetAttribute_Boolean (pugi::xml_attribute *attribute, char *name, CXMLParameter<bool> *parameter)
{
bool data, result = false;
pugi::xml_attribute next_attribute;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XML_tBoolean) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         if (strcmp(next_attribute.name(), XML_pValue) == 0)
         {
            strcmp(next_attribute.value(), XML_tfalse) == 0 ? data = false : data = true;
            parameter->Set(data);
            result = true;
         }
      }
   }
   return result;
}



