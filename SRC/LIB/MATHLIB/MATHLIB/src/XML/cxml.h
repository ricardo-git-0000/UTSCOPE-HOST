#ifndef cxmlH
#define cxmlH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <vector>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "pugixml.hpp"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define XML_tArrayFloat               "tArrayFloat"
#define XML_tArrayDouble              "tArrayDouble"
#define XML_tString                    "tString"
#define XML_tInt16                     "tInt16"
#define XML_tInt32                     "tInt32"
#define XML_tUInt32                    "tUInt32"
#define XML_tFloat                     "tFloat"
#define XML_tBoolean                   "tBoolean"
#define XML_tArrayUInt16               "tArrayUInt16"

#define XML_tfalse                     "false"
#define XML_ttrue                      "true"

#define XML_pStartArrayElement       "pStartArrayElement"
#define XML_pName                    "pName"
#define XML_pType                    "pType"
#define XML_pValue                   "pValue"

// _____________________________________________________________________________
// ------ CXMLParameter class
// _____________________________________________________________________________
// =============================================================================
template <typename T>
class CXMLParameter
{
private:
   T value_;
   bool update_;

public:

   CXMLParameter()  {update_ = false;}

	~CXMLParameter() {}

   void Set (T value) {value_ = value; update_ = true;}

   void Resize(int n_data) {value_.resize(n_data);}

   void PushBack_UInt16(int value) {value_.push_back(value);}

   void PushBack_UInt8(unsigned char value) {value_.push_back(value);}

   int Size(void) {return (int)value_.size();}

   void Clear(void) {value_.clear();}

   void Assign_UInt16(vector<unsigned short> &data) {data.assign(value_.begin(), value_.end());}

   void Assign_UInt8(vector<unsigned char> &data) {data.assign(value_.begin(), value_.end());}

   T Value (bool *update=NULL) {if (update != NULL) *update = update_; return value_;}

   bool Update (void) {return update_;}
};

// _____________________________________________________________________________
// ------ CXML class
// _____________________________________________________________________________
// =============================================================================
class CXML
{
private:

protected:
   pugi::xml_document doc_;
   pugi::xml_parse_result xml_result_;
   string msg_err_;
   string file_name_;

public:

	CXML();

	CXML(string file_name);// {};

	~CXML();// {destroy};

	int ReLoadFile(void);

   int LoadFile(string file_name);

   int GetError(void);

   bool GetAttribute_Float (pugi::xml_attribute *attribute, char *name, CXMLParameter<float> *parameter);

//   bool GetAttribute_Float (pugi::xml_attribute *attribute, char *name, float *parameter);

   bool GetAttribute_String (pugi::xml_attribute *attribute, char *name, CXMLParameter<string> *parameter);

//   bool GetAttribute_String (pugi::xml_attribute *attribute, char *name, AnsiString *parameter);

   bool GetAttribute_Int32 (pugi::xml_attribute *attribute, char *name, CXMLParameter<int> *parameter);

   bool GetAttribute_Bool(pugi::xml_attribute* attribute, char* name, CXMLParameter<bool>* parameter);
	   
	bool GetAttribute_ArrayFloat (pugi::xml_attribute *attribute, char *name, CXMLParameter<vector<float> > *parameter);

   bool GetAttribute_ArrayFloat (pugi::xml_attribute *attribute, char *name, vector<float> &parameter);

   bool GetAttribute_ArrayDouble(pugi::xml_attribute* attribute, char* name, vector<double>& parameter);

   bool GetAttribute_ArrayUShort (pugi::xml_attribute *attribute, char *name, vector<unsigned short> &parameter);

   bool GetAttribute_Boolean (pugi::xml_attribute *attribute, char *name, CXMLParameter<bool> *parameter);

};

#endif
