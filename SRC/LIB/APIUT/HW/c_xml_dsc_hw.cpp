// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_xml_dsc_hw.h"
#include "log.h"
#include "xml_err.h"
#include "fileformat.h"
#include "tad.h"
#include "ut_error_code.h"
#include "ut_calc.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CXML_DSC_HW class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_DSC_HW::CXML_DSC_HW()
	   : CXML()
{
#if defined(_DBG)
   sprintf(str, "CXML_DSC_HW");
   ELOG(str, -1);
#endif
   selected_connector_ = 0;
   XMLHW_ResetData(&xml_);
#if defined(_DBG)
   sprintf(str, "CXML_DSC_HW fin");
   ELOG(str, -1);
#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_DSC_HW::CXML_DSC_HW(AnsiString file_name)
	   : CXML()
{
int result;

   error_ = true;
   selected_connector_ = 0;
   XMLHW_ResetData(&xml_);
#if !defined(_MSC_VER)
   if (FileExists(file_name))
#else
   if (FS_FileReadWriteAccess((char *)file_name.c_str()))
#endif
   {
      if ((result = CXML::LoadFile(file_name)) >= 0)
      {
         GetData_EquipmentInformation();
         GetData_HardwareConfiguration();
      }
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_DSC_HW::CXML_DSC_HW(TXML_HW *cfg)
	   : CXML()
{
   error_ = true;
   selected_connector_ = 0;
   Copy(cfg);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::Copy(TXML_HW *cfg)
{
vector<float> ad, db;
int i, j;

   error_ = true;
   xml_.equipment_information.serial_number.Set(cfg->equipment_information.serial_number.Value());
   xml_.equipment_information.model.Set(cfg->equipment_information.model.Value());
   xml_.equipment_information.manufacture_date.Set(cfg->equipment_information.manufacture_date.Value());
   xml_.equipment_information.calibration_date.Set(cfg->equipment_information.calibration_date.Value());

   xml_.hw.bandwidth.Set(cfg->hw.bandwidth.Value());
   xml_.hw.high_voltage_max.Set(cfg->hw.high_voltage_max.Value());
   xml_.hw.high_voltage_max_code.Set(UT_CalPulseAmplitudeCode(xml_.hw.high_voltage_max.Value()));
   if (cfg->hw.encoder.size() > 0)
   {
      xml_.hw.encoder.resize(cfg->hw.encoder.size());
      for (i=0; i<xml_.hw.encoder.size() && i<cfg->hw.encoder.size(); i++)
      {
         xml_.hw.encoder[i].id.Set(cfg->hw.encoder[i].id.Value());
         xml_.hw.encoder[i].name.Set(cfg->hw.encoder[i].name.Value());
      }
   }
   if (cfg->hw.connector.size() > 0)
   {
      xml_.hw.connector.resize(cfg->hw.connector.size());
      for (i=0; i<xml_.hw.connector.size() && i<cfg->hw.connector.size(); i++)
      {
         xml_.hw.connector[i].name.Set(cfg->hw.connector[i].name.Value());
         xml_.hw.connector[i].type.Set(cfg->hw.connector[i].type.Value());
         xml_.hw.connector[i].amplifier_type.Set(cfg->hw.connector[i].amplifier_type.Value());
         xml_.hw.connector[i].id_emitter.Set(cfg->hw.connector[i].id_emitter.Value());
         xml_.hw.connector[i].id_lin_receiver.Set(cfg->hw.connector[i].id_lin_receiver.Value());
         xml_.hw.connector[i].id_log_receiver.Set(cfg->hw.connector[i].id_log_receiver.Value());
         if (cfg->hw.connector[i].alog.size() > 0)
         {
            xml_.hw.connector[i].alog.resize(cfg->hw.connector[i].alog.size());
            for (j=0; j<xml_.hw.connector[i].alog.size() && j<cfg->hw.connector[i].alog.size(); j++)
            {
               db = cfg->hw.connector[i].alog[j].db_calibration.Value();
               ad = cfg->hw.connector[i].alog[j].ad_calibration.Value();
               if (db.size() > 0 && ad.size() > 0)
               {
                  xml_.hw.connector[i].alog[j].name.Set(cfg->hw.connector[i].alog[j].name.Value());
                  xml_.hw.connector[i].alog[j].dynamic_range.Set(cfg->hw.connector[i].alog[j].dynamic_range.Value());
//               if (xml_.hw.connector[i].alog[j].coefficients.size() > 0)
//                  xml_.hw.connector[i].alog[j].coefficients.assign ( cfg->hw.connector[i].alog[j].coefficients.begin(),
//                                                                     cfg->hw.connector[i].alog[j].coefficients.end());
                  xml_.hw.connector[i].alog[j].db_calibration.Set(db);
                  xml_.hw.connector[i].alog[j].ad_calibration.Set(ad);
                  xml_.hw.connector[i].alog[j].degree.Set(cfg->hw.connector[i].alog[j].degree.Value());
                  xml_.hw.connector[i].alog[j].decimate_factor.Set(cfg->hw.connector[i].alog[j].decimate_factor.Value());
                  xml_.hw.connector[i].alog[j].fir_low_frequency.Set(cfg->hw.connector[i].alog[j].fir_low_frequency.Value());
                  xml_.hw.connector[i].alog[j].fir_high_frequency.Set(cfg->hw.connector[i].alog[j].fir_high_frequency.Value());
                  xml_.hw.connector[i].alog[j].fir_enabled.Set(cfg->hw.connector[i].alog[j].fir_enabled.Value());
               }
            }
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::GetData_EquipmentInformation (void)
{
pugi::xml_node node, nodes;

   if ((nodes = CXML::doc_.child(XMLHW_eUTSCOPE).child(XMLHW_eEquipmentInformation)) != NULL)
   {
      for (node = nodes.first_child(); node; node = node.next_sibling())
      {
         if (GetAttribute_String(&node.first_attribute(), XMLHW_pNameEquipmentInformation_SerialNumber, &xml_.equipment_information.serial_number)) {}
         else if (GetAttribute_String(&node.first_attribute(), XMLHW_pNameEquipmentInformation_Model, &xml_.equipment_information.model)) {}
         else if (GetAttribute_String(&node.first_attribute(), XMLHW_pNameEquipmentInformation_ManufactureDate, &xml_.equipment_information.manufacture_date)) {}
         else if (GetAttribute_String(&node.first_attribute(), XMLHW_pNameEquipmentInformation_CalibrationDate, &xml_.equipment_information.calibration_date)) {}
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::GetData_HardwareConfiguration(void)
{
pugi::xml_node node, nodes;

//   xml_.hw.bandwidth.Set("");
   if ((nodes = CXML::doc_.child(XMLHW_eUTSCOPE).child(XMLHW_eHardwareConfiguration)) != NULL)
   {
      for (node = nodes.first_child(); node; node = node.next_sibling())
      {
         if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameBandwidth, &xml_.hw.bandwidth)) {}
         else if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameHighVoltageMax, &xml_.hw.high_voltage_max))
         {
             xml_.hw.high_voltage_max_code.Set(UT_CalPulseAmplitudeCode(xml_.hw.high_voltage_max.Value()));
         }
      }
      GetData_Connectors(nodes, xml_.hw.connector);
      GetData_Encoders(nodes);
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::GetData_Logarithmic (pugi::xml_node nodes, vector<TXML_HW_LogCalibration> &log)
{
pugi::xml_node node, node_connector;
TXML_HW_LogCalibration item;
int id_item = 0;

   log.clear();
   for (node_connector = nodes.child(XMLHW_eLogCalibration); node_connector != NULL; node_connector = node_connector.next_sibling())
   {
      if (strcmp(node_connector.name(), XMLHW_eLogCalibration) == 0)
      {
//         XMLHW_ResetData_LogConfig(&item);
         for (node = node_connector.first_child(); node; node = node.next_sibling())
         {
            if (GetAttribute_String(&node.first_attribute(), XMLHW_pNameLogCalibration_Name, &item.name)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLHW_pNameLogCalibration_DynamicRange, &item.dynamic_range)) {}
            else if (GetAttribute_ArrayFloat(&node.first_attribute(), XMLHW_pNameLogCalibration_dbCalibration, &item.db_calibration)) {}
            else if (GetAttribute_ArrayFloat(&node.first_attribute(), XMLHW_pNameLogCalibration_ADCalibration, &item.ad_calibration)) {}
            else if (GetAttribute_Boolean(&node.first_attribute(), XMLHW_pNameLogCalibration_FIREnabled, &item.fir_enabled)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLHW_pNameLogCalibration_FIRLow, &item.fir_low_frequency)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLHW_pNameLogCalibration_FIRHigh, &item.fir_high_frequency)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameLogCalibration_DecimateFactor, &item.decimate_factor)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameLogCalibration_Degree, &item.degree)) {}
         }
         log.push_back(item);
         id_item++;
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::GetData_Connectors (pugi::xml_node nodes, vector<TXML_HW_Connector> &connector)
{
pugi::xml_node node, node_connector;
TXML_HW_Connector item;
int id_connector = 0;

   connector.clear();
   for (node_connector = nodes.child(XMLHW_eConnector); node_connector != NULL; node_connector = node_connector.next_sibling())
   {
      if (strcmp(node_connector.name(), XMLHW_eConnector) == 0)
      {
         XMLHW_ResetData_Connector(&item, id_connector);
         for (node = node_connector.first_child(); node; node = node.next_sibling())
         {
            if (GetAttribute_String(&node.first_attribute(), XMLHW_pNameConnector_Name, &item.name)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameConnector_Type, &item.type)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameConnector_AmplifierType, &item.amplifier_type)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameConnector_IdEmitter, &item.id_emitter)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameConnector_IdLinReceiver, &item.id_lin_receiver)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameConnector_IdLogReceiver, &item.id_log_receiver)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLHW_pNameConnector_SelectedAmplifierType, &item.selected_amplifier_type)) {}
         }
         GetData_Logarithmic(node_connector, item.alog);

         connector.push_back(item);
         id_connector++;
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CXML_DSC_HW::GetData_Conectors (pugi::xml_node nodes)
//{
//pugi::xml_node node, node_asignment;
//int result;
//
//   for (node_asignment = nodes.child(XMLHW_eConnector); node_asignment != NULL; node_asignment = node_asignment.next_sibling())
//   {
//      if (strcmp(node_asignment.name(), XMLHW_eConnector) == 0)
//      {
//         if ((result = GetData_Connector(node_asignment, xml_.hw.connector)) < 0) return RLOG(result);
//      }
//   }
//   return EXML_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::GetData_Encoder (pugi::xml_node nodes, vector<TXML_HW_Encoder> &encoder)
{
pugi::xml_node node, node_encoder;
TXML_HW_Encoder item;
int id_encoder = 0;

   encoder.clear();
   for (node_encoder = nodes.child(XMLHW_eENCODER); node_encoder != NULL; node_encoder = node_encoder.next_sibling())
   {
      if (strcmp(node_encoder.name(), XMLHW_eENCODER) == 0)
      {
         XMLHW_ResetData_Encoder(&item, id_encoder);
         for (node = node_encoder.first_child(); node; node = node.next_sibling())
         {
            if (GetAttribute_Int32(&node.first_attribute(), pNameId, &item.id)) {}
            else if (GetAttribute_String(&node.first_attribute(), pNameName, &item.name)) {}
         }
         encoder.push_back(item);
         id_encoder++;
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::GetData_Encoders (pugi::xml_node nodes)
{
pugi::xml_node node, node_encoders;
int result;

   for (node_encoders = nodes.child(XMLHW_eEncoder); node_encoders != NULL; node_encoders = node_encoders.next_sibling())
   {
      if (strcmp(node_encoders.name(), XMLHW_eEncoder) == 0)
      {
         if ((result = GetData_Encoder(node_encoders, xml_.hw.encoder)) < 0) return RLOG(result);
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::CreateXMLFile(AnsiString file_name)
{
pugi::xml_node node, node_axis, node_root, node_vch, node_base;
AnsiString ansi_str;
char str[250];
time_t t;

   CXML::doc_.reset();

   // UTSCOPE
   node_root = CXML::doc_.append_child(XMLHW_eUTSCOPE);
   //node_root = CXML::doc_;

   // Date - Time
	t = time(NULL);
	sprintf(str, "%s", ctime(&t));
   node = node_root.append_child(XMLHW_eDateTime);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameDateTime;
   node.append_attribute(XMLHW_pType) = XMLHW_tString;
   node.append_attribute(XMLHW_pValue) = str;

   // Version
   Create_Version(node_root);

   // Equipment Information
   Create_EquipmentInformation(node_root, &xml_.equipment_information);

   // Hardware Configuration
   Create_HW(node_root, &xml_.hw);

//   // Virtual Channels
//   node_vch = node_root.append_child(XMLHW_eVirtualChannel);
//
//   for (i=0; i<xml_.vch.size(); i++)
//   {
//      Create_Pulser(node_vch.append_child(XMLHW_ePulserParameters), &xml_.vch[i].pulser);
//      Create_Acquisition(node_vch.append_child(XMLHW_eAcquisitionParameters), &xml_.vch[i].acquisition);
//      Create_DSP(node_vch.append_child(XMLHW_eDSPParameters), &xml_.vch[i].dsp);
//      Create_Probe(node_vch.append_child(XMLHW_eProbeParameters), &xml_.vch[i].probe);
//      Create_HWGate(node_vch, xml_.vch[i].hw_gate);
//      Create_SWGate(node_vch, xml_.vch[i].sw_gate);
//
//      // PA Focal Law
//      //Create_PAFocalLaw(node_vch.append_child(XMLHW_ePAFocalLaw), &xml_.vch[i].pa_focal_law);
//
//      //for (b=0; b<xml_.vch[i].base.size(); b++)
//      //{
//      //   node_base = node_vch.append_child(XMLHW_eBASERegisters);
//      //}
//   }
//
//   Create_ScanPlanning(node_root, &xml_.scan_planning);
//
//   Create_Encoder(node_root, &xml_.encoder);

   CXML::doc_.save_file(file_name.c_str());
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::Create_Version (pugi::xml_node node_root)
{
pugi::xml_node node, node_version;

   node_version = node_root.append_child(XMLHW_eVersion);

   // XML File Version
   node = node_version.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameVersionXML;
   node.append_attribute(XMLHW_pType) = XMLHW_tString;
   node.append_attribute(XMLHW_pValue) = XMLHW_VERSION;

   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::Create_EquipmentInformation(pugi::xml_node node_root, TXML_HW_EquipmentInformation *data)
{
pugi::xml_node node, node_aux, node_aux2;

   if (data == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
   node_aux = node_root.append_child(XMLHW_eEquipmentInformation);

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameEquipmentInformation_SerialNumber;
   node.append_attribute(XMLHW_pType) = XMLHW_tString;
   node.append_attribute(XMLHW_pValue) = data->serial_number.Value().c_str();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameEquipmentInformation_Model;
   node.append_attribute(XMLHW_pType) = XMLHW_tString;
   node.append_attribute(XMLHW_pValue) = data->model.Value().c_str();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameEquipmentInformation_ManufactureDate;
   node.append_attribute(XMLHW_pType) = XMLHW_tString;
   node.append_attribute(XMLHW_pValue) = data->manufacture_date.Value().c_str();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameEquipmentInformation_CalibrationDate;
   node.append_attribute(XMLHW_pType) = XMLHW_tString;
   node.append_attribute(XMLHW_pValue) = data->calibration_date.Value().c_str();

   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::Create_HW(pugi::xml_node node_root, TXML_HW_Config *data)
{
int i, result;;
pugi::xml_node node, node_aux, node_aux2;

   if (data == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
   node_aux = node_root.append_child(XMLHW_eHardwareConfiguration);

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameBandwidth;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->bandwidth.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameHighVoltageMax;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->high_voltage_max.Value();

   for (i=0; i<xml_.hw.connector.size(); i++)
   {
      if ((result = Create_Connector(node_aux, &xml_.hw.connector[i])) < 0) return RLOG(result);
   }

   for (i=0; i<xml_.hw.encoder.size(); i++)
   {
      if ((result = Create_Encoder(node_aux, &xml_.hw.encoder[i])) < 0) return RLOG(result);
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::Create_Encoder(pugi::xml_node node_root, TXML_HW_Encoder *data)
{
pugi::xml_node node, node_aux;

   if (data == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
   node_aux = node_root.append_child(XMLHW_eEncoder);

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameEncoder_Id;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->id.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameEncoder_Name;
   node.append_attribute(XMLHW_pType) = XMLHW_tString;
   node.append_attribute(XMLHW_pValue) = data->name.Value().c_str();
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::Create_Connector(pugi::xml_node node_root, TXML_HW_Connector *data)
{
int i, result;
pugi::xml_node node, node_aux;

   if (data == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
   node_aux = node_root.append_child(XMLHW_eConnector);

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameConnector_Name;
   node.append_attribute(XMLHW_pType) = XMLHW_tString;
   node.append_attribute(XMLHW_pValue) = data->name.Value().c_str();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameConnector_Type;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->type.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameConnector_AmplifierType;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->amplifier_type.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameConnector_IdEmitter;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->id_emitter.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameConnector_IdLinReceiver;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->id_lin_receiver.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameConnector_SelectedAmplifierType;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->selected_amplifier_type.Value();

   if (data->amplifier_type.Value() != 0)
   {
      node = node_aux.append_child(XMLHW_eParameter);
      node.append_attribute(XMLHW_pName) = XMLHW_pNameConnector_IdLogReceiver;
      node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
      node.append_attribute(XMLHW_pValue) = data->id_log_receiver.Value();

      for (i=0; i<data->alog.size(); i++)
      {
         if ((result = Create_Logarithmic(node_aux, &data->alog[i])) < 0) return RLOG(result);
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::Create_Logarithmic(pugi::xml_node node_root, TXML_HW_LogCalibration *data)
{
int i;
AnsiString str, value;
char str_float[255];
vector<float> v_float;
pugi::xml_node node, node_aux;

   if (data == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
   node_aux = node_root.append_child(XMLHW_eLogCalibration);

//   node = node_aux.append_child(XMLHW_eParameter);
//   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_MaxSignal;
//   node.append_attribute(XMLHW_pType) = XMLHW_tInt16;
//   node.append_attribute(XMLHW_pValue) = data->max_signal.Value();

//   node = node_aux.append_child(XMLHW_eParameter);
//   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_MinSignal;
//   node.append_attribute(XMLHW_pType) = XMLHW_tInt16;
//   node.append_attribute(XMLHW_pValue) = data->min_signal.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_Name;
   node.append_attribute(XMLHW_pType) = XMLHW_tString;
   node.append_attribute(XMLHW_pValue) = data->name.Value().c_str();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_DynamicRange;
   node.append_attribute(XMLHW_pType) = XMLHW_tFloat;
   node.append_attribute(XMLHW_pValue) = data->dynamic_range.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_FIREnabled;
   node.append_attribute(XMLHW_pType) = XMLHW_tBoolean;
   node.append_attribute(XMLHW_pValue) = data->fir_enabled.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_FIRLow;
   node.append_attribute(XMLHW_pType) = XMLHW_tFloat;
   node.append_attribute(XMLHW_pValue) = data->fir_low_frequency.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_FIRHigh;
   node.append_attribute(XMLHW_pType) = XMLHW_tFloat;
   node.append_attribute(XMLHW_pValue) = data->fir_high_frequency.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_DecimateFactor;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->decimate_factor.Value();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_Degree;
   node.append_attribute(XMLHW_pType) = XMLHW_tInt32;
   node.append_attribute(XMLHW_pValue) = data->degree.Value();
//   node = node_aux.append_child(XMLHW_eParameter);
//   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_Coefficients;
//   node.append_attribute(XMLHW_pType) = XML_tArrayFloat;
//   v_float = data->coefficients.Value();
//   value = "[ ";
//   for (i=0; i<v_float.size(); i++)
//   {
//      sprintf(str_float, "%f ", v_float[i]);
//      value += AnsiString(str_float);
//   }
//   value += "]";
//   node.append_attribute(XMLHW_pValue) = value.c_str();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_dbCalibration;
   node.append_attribute(XMLHW_pType) = XML_tArrayFloat;
   v_float = data->db_calibration.Value();
   value = "[ ";
   for (i=0; i<v_float.size(); i++)
   {
      sprintf(str_float, "%.1f ", v_float[i]);
      value += AnsiString(str_float);
   }
   value += "]";
   node.append_attribute(XMLHW_pValue) = value.c_str();

   node = node_aux.append_child(XMLHW_eParameter);
   node.append_attribute(XMLHW_pName) = XMLHW_pNameLogCalibration_ADCalibration;
   node.append_attribute(XMLHW_pType) = XML_tArrayFloat;
   v_float = data->ad_calibration.Value();
   value = "[ ";
   for (i=0; i<v_float.size(); i++)
   {
      sprintf(str_float, "%.1f ", v_float[i]);
      value += AnsiString(str_float);
   }
   value += "]";
   node.append_attribute(XMLHW_pValue) = value.c_str();

   return EXML_NONE;

}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_DSC_HW::AddLogarithmicAmplifierCalibrate ( char *name,
                  float *db,
                  float *ad_value,
                  int n_points,
                  vector<float> &coefficients,
//                  short int min_signal,
                  float dynamic_range,
                  bool fir_enabled,
                  float fir_low_frequency,
                  float fir_high_frequency,
                  int decimate_factor,
                  int id_connector)
{
int i;
TXML_HW_LogCalibration item;
vector<float> v_float;
short int max_signal = -32000;

   if (id_connector >= 0 && id_connector < xml_.hw.connector.size())
   {
      item.name.Set(AnsiString(name));
      for (i=0; i<n_points; i++)
      {
         if (max_signal < ad_value[i]) max_signal = ad_value[i];
      }
//      item.max_signal.Set(max_signal);
//      item.min_signal.Set(min_signal);
      item.dynamic_range.Set(dynamic_range);
      item.fir_enabled.Set(fir_enabled);
      item.fir_low_frequency.Set(fir_low_frequency);
      item.fir_high_frequency.Set(fir_high_frequency);
      item.decimate_factor.Set(decimate_factor);

      v_float.clear();
      for (i=0; i<n_points; i++) v_float.push_back(db[i]);
      item.db_calibration.Set(v_float);

      v_float.clear();
      for (i=0; i<n_points; i++) v_float.push_back(ad_value[i]);
      item.ad_calibration.Set(v_float);

      xml_.hw.connector[id_connector].alog.push_back(item);
   }
   return EXML_NONE;
}





// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLHW_ResetData_LogConfig_Log0_1MHz(vector<TXML_HW_LogCalibration> &alog)
{
vector<float> v_float;
TXML_HW_LogCalibration item;

   alog.clear();

   item.name.Set("1 MHz (Smoothing Off)");
   item.fir_enabled.Set(false);
   item.fir_low_frequency.Set(0);
   item.fir_high_frequency.Set(30);
   item.decimate_factor.Set(1);
   item.dynamic_range.Set(-96);
   item.degree.Set(5);

   v_float.clear();
   v_float.push_back(0);
   v_float.push_back(-10);
   v_float.push_back(-20);
   v_float.push_back(-30);
   v_float.push_back(-40);
   v_float.push_back(-50);
   v_float.push_back(-60);
   v_float.push_back(-70);
   v_float.push_back(-80);
   v_float.push_back(-95);
   item.db_calibration.Set(v_float);

   v_float.clear();
   v_float.push_back(4434);
   v_float.push_back(3735);
   v_float.push_back(2840);
   v_float.push_back(1945);
   v_float.push_back(963);
   v_float.push_back(14);
   v_float.push_back(-829);
   v_float.push_back(-1792);
   v_float.push_back(-2722);
   v_float.push_back(-3727);
   item.ad_calibration.Set(v_float);

   alog.push_back(item);

   item.name.Set("1 MHz (Smoothing On)");
   item.fir_enabled.Set(true);
   item.fir_low_frequency.Set(0);
   item.fir_high_frequency.Set(0.5);
   item.decimate_factor.Set(5);
   item.dynamic_range.Set(-96);
   item.degree.Set(6);

   v_float.clear();
   v_float.push_back(0);
   v_float.push_back(-10);
   v_float.push_back(-20);
   v_float.push_back(-30);
   v_float.push_back(-40);
   v_float.push_back(-50);
   v_float.push_back(-60);
   v_float.push_back(-70);
   v_float.push_back(-80);
   v_float.push_back(-95);
   item.db_calibration.Set(v_float);

   v_float.clear();
   v_float.push_back(3836);
   v_float.push_back(3148);
   v_float.push_back(2239);
   v_float.push_back(1338);
   v_float.push_back(390);
   v_float.push_back(-578);
   v_float.push_back(-1460);
   v_float.push_back(-2369);
   v_float.push_back(-3319);
   v_float.push_back(-3762);
   item.ad_calibration.Set(v_float);

   alog.push_back(item);
}
//void XMLHW_ResetData_LogConfig_Log0_1MHz(vector<TXML_HW_LogCalibration> &alog)
//{
//vector<float> v_float;
//TXML_HW_LogCalibration item;
//
//   alog.clear();
//
//   item.name.Set("1 MHz (Filter Off)");
//   item.fir_enabled.Set(false);
//   item.fir_low_frequency.Set(0);
//   item.fir_high_frequency.Set(30);
//   item.decimate_factor.Set(1);
//   item.dynamic_range.Set(-96);
//   item.degree.Set(3);
//
//   v_float.clear();
//   v_float.push_back(0);
//   v_float.push_back(-10);
//   v_float.push_back(-20);
//   v_float.push_back(-30);
//   v_float.push_back(-40);
//   v_float.push_back(-50);
//   v_float.push_back(-60);
//   v_float.push_back(-95);
//   item.db_calibration.Set(v_float);
//
///*
//   3712
//*/
//   v_float.clear();
//   v_float.push_back(4919);
//   v_float.push_back(4136);
//   v_float.push_back(3235);
//   v_float.push_back(2299);
//   v_float.push_back(1307);
//   v_float.push_back(343);
//   v_float.push_back(-522);
//   v_float.push_back(-3717);
//   item.ad_calibration.Set(v_float);
//
//   alog.push_back(item);
//
//   item.name.Set("1 MHz (Filter On)");
//   item.fir_enabled.Set(true);
//   item.fir_low_frequency.Set(0);
//   item.fir_high_frequency.Set(0.5);
//   item.decimate_factor.Set(4);
//   item.dynamic_range.Set(-96);
//   item.degree.Set(3);
//
//   v_float.clear();
//   v_float.push_back(0);
//   v_float.push_back(-10);
//   v_float.push_back(-20);
//   v_float.push_back(-30);
//   v_float.push_back(-40);
//   v_float.push_back(-50);
//   v_float.push_back(-60);
//   v_float.push_back(-95);
//   item.db_calibration.Set(v_float);
//
//   v_float.clear();
//   v_float.push_back(4313);
//   v_float.push_back(3551);
//   v_float.push_back(2627);
//   v_float.push_back(1706);
//   v_float.push_back(743);
//   v_float.push_back(-235);
//   v_float.push_back(-1133);
//   v_float.push_back(-3763);
//   item.ad_calibration.Set(v_float);
//
//   alog.push_back(item);
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLHW_ResetData_LogConfig_Log1_5MHz(vector<TXML_HW_LogCalibration> &alog)
{
vector<float> v_float;
TXML_HW_LogCalibration item;

   alog.clear();


   item.name.Set("5 MHz (Smoothing Off)");
   item.fir_enabled.Set(false);
   item.fir_low_frequency.Set(0);
   item.fir_high_frequency.Set(30);
   item.decimate_factor.Set(1);
   item.dynamic_range.Set(-96);
   item.degree.Set(5);

   v_float.clear();
   v_float.push_back(0);
   v_float.push_back(-10);
   v_float.push_back(-20);
   v_float.push_back(-30);
   v_float.push_back(-40);
   v_float.push_back(-50);
   v_float.push_back(-60);
   v_float.push_back(-70);
   v_float.push_back(-80);
   v_float.push_back(-95);
   item.db_calibration.Set(v_float);

   v_float.clear();
   v_float.push_back(4560);
   v_float.push_back(3652);
   v_float.push_back(2711);
   v_float.push_back(1782);
   v_float.push_back(800);
   v_float.push_back(-159);
   v_float.push_back(-1026);
   v_float.push_back(-1941);
   v_float.push_back(-2862);
   v_float.push_back(-3720);
   item.ad_calibration.Set(v_float);

   alog.push_back(item);

   item.name.Set("5 MHz (Smoothing On)");
   item.fir_enabled.Set(true);
   item.fir_low_frequency.Set(0);
   item.fir_high_frequency.Set(2.5);
   item.decimate_factor.Set(1);
   item.dynamic_range.Set(-96);
   item.degree.Set(6);

   v_float.clear();
   v_float.push_back(0);
   v_float.push_back(-10);
   v_float.push_back(-20);
   v_float.push_back(-30);
   v_float.push_back(-40);
   v_float.push_back(-50);
   v_float.push_back(-60);
   v_float.push_back(-70);
   v_float.push_back(-80);
   v_float.push_back(-95);
   item.db_calibration.Set(v_float);

   v_float.clear();
   v_float.push_back(4243);
   v_float.push_back(3354);
   v_float.push_back(2407);
   v_float.push_back(1477);
   v_float.push_back(514);
   v_float.push_back(-457);
   v_float.push_back(-1345);
   v_float.push_back(-2259);
   v_float.push_back(-3163);
   v_float.push_back(-3750);
   item.ad_calibration.Set(v_float);

   alog.push_back(item);
}
//void XMLHW_ResetData_LogConfig_Log1_5MHz(vector<TXML_HW_LogCalibration> &alog)
//{
//vector<float> v_float;
//TXML_HW_LogCalibration item;
//
//   alog.clear();
//
//   item.name.Set("5 MHz (Filter Off)");
//   item.fir_enabled.Set(false);
//   item.fir_low_frequency.Set(0);
//   item.fir_high_frequency.Set(30);
//   item.decimate_factor.Set(1);
//   item.dynamic_range.Set(-96);
//   item.degree.Set(3);
//
//   v_float.clear();
//   v_float.push_back(0);
//   v_float.push_back(-10);
//   v_float.push_back(-20);
//   v_float.push_back(-30);
//   v_float.push_back(-40);
//   v_float.push_back(-50);
//   v_float.push_back(-60);
//   v_float.push_back(-95);
//   item.db_calibration.Set(v_float);
//
//   v_float.clear();
//   v_float.push_back(4927);
//   v_float.push_back(4033);
//   v_float.push_back(3078);
//   v_float.push_back(2118);
//   v_float.push_back(1109);
//   v_float.push_back(151);
//   v_float.push_back(-744);
//   v_float.push_back(-3736);
//   item.ad_calibration.Set(v_float);
//
//   alog.push_back(item);
//
//   item.name.Set("5 MHz (Filter On)");
//   item.fir_enabled.Set(true);
//   item.fir_low_frequency.Set(0);
//   item.fir_high_frequency.Set(2.5);
//   item.decimate_factor.Set(1);
//   item.dynamic_range.Set(-96);
//   item.degree.Set(3);
//
//   v_float.clear();
//   v_float.push_back(0);
//   v_float.push_back(-10);
//   v_float.push_back(-20);
//   v_float.push_back(-30);
//   v_float.push_back(-40);
//   v_float.push_back(-50);
//   v_float.push_back(-60);
//   v_float.push_back(-95);
//   item.db_calibration.Set(v_float);
//
//   v_float.clear();
//   v_float.push_back(4633);
//   v_float.push_back(3745);
//   v_float.push_back(2792);
//   v_float.push_back(1836);
//   v_float.push_back(846);
//   v_float.push_back(-122);
//   v_float.push_back(-1026);
//   v_float.push_back(-3771);
//   item.ad_calibration.Set(v_float);
//
//   alog.push_back(item);
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLHW_ResetData_LogConfig_Log2_WideBand(vector<TXML_HW_LogCalibration> &alog)
{
vector<float> v_float;
TXML_HW_LogCalibration item;

   alog.clear();

   item.name.Set("Wide-Band (Smoothing Off)");
   item.fir_enabled.Set(false);
   item.fir_low_frequency.Set(0);
   item.fir_high_frequency.Set(30);
   item.decimate_factor.Set(1);
   item.dynamic_range.Set(-96);
   item.degree.Set(5);

   v_float.clear();
   v_float.push_back(0);
   v_float.push_back(-10);
   v_float.push_back(-20);
   v_float.push_back(-30);
   v_float.push_back(-40);
   v_float.push_back(-50);
   v_float.push_back(-60);
   v_float.push_back(-70);
   v_float.push_back(-80);
   v_float.push_back(-95);
   item.db_calibration.Set(v_float);

   v_float.clear();
   v_float.push_back(4925);
   v_float.push_back(3960);
   v_float.push_back(3014);
   v_float.push_back(2084);
   v_float.push_back(1108);
   v_float.push_back(183);
   v_float.push_back(-664);
   v_float.push_back(-1606);
   v_float.push_back(-2470);
   v_float.push_back(-3710);
   item.ad_calibration.Set(v_float);

   alog.push_back(item);

   item.name.Set("Wide-Band (Smoothing On)");
   item.fir_enabled.Set(true);
   item.fir_low_frequency.Set(0);
   item.fir_high_frequency.Set(1);
   item.decimate_factor.Set(1);
   item.dynamic_range.Set(-96);
   item.degree.Set(6);

   v_float.clear();
   v_float.push_back(0);
   v_float.push_back(-10);
   v_float.push_back(-20);
   v_float.push_back(-30);
   v_float.push_back(-40);
   v_float.push_back(-50);
   v_float.push_back(-60);
   v_float.push_back(-70);
   v_float.push_back(-80);
   v_float.push_back(-95);
   item.db_calibration.Set(v_float);

   v_float.clear();
   v_float.push_back(4426);
   v_float.push_back(3472);
   v_float.push_back(2504);
   v_float.push_back(1574);
   v_float.push_back(627);
   v_float.push_back(-313);
   v_float.push_back(-1173);
   v_float.push_back(-2082);
   v_float.push_back(-2946);
   v_float.push_back(-3755);
   item.ad_calibration.Set(v_float);

   alog.push_back(item);
}
//void XMLHW_ResetData_LogConfig_Log2_WideBand(vector<TXML_HW_LogCalibration> &alog)
//{
//vector<float> v_float;
//TXML_HW_LogCalibration item;
//
//   alog.clear();
//
//   item.name.Set("Wide-Band (Filter Off)");
//   item.fir_enabled.Set(false);
//   item.fir_low_frequency.Set(0);
//   item.fir_high_frequency.Set(30);
//   item.decimate_factor.Set(1);
//   item.dynamic_range.Set(-100);
//   item.degree.Set(3);
//
//   v_float.clear();
//   v_float.push_back(0);
//   v_float.push_back(-10);
//   v_float.push_back(-20);
//   v_float.push_back(-30);
//   v_float.push_back(-40);
//   v_float.push_back(-50);
//   v_float.push_back(-60);
//   v_float.push_back(-95);
//   item.db_calibration.Set(v_float);
//
//   v_float.clear();
//   v_float.push_back(5333);
//   v_float.push_back(4414);
//   v_float.push_back(3474);
//   v_float.push_back(2477);
//   v_float.push_back(1527);
//   v_float.push_back(-20);
//   v_float.push_back(-294);
//   v_float.push_back(-3717);
//   item.ad_calibration.Set(v_float);
//
//   alog.push_back(item);
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLHW_ResetData_Connector(TXML_HW_Connector *xml, int id_connector)
{
vector<float> v_float;
char str[255];
TXML_HW_LogCalibration item;

#if defined(_DBG)
   sprintf(str, "XMLHW_ResetData_Connector");
   ELOG(str, -1);
#endif

   if (xml != NULL)
   {
      sprintf(str, "Ch %d",id_connector+1);
      xml->name.Set(AnsiString(str));
      xml->type.Set(0);
//      if (id_connector < 3) xml->amplifier_type.Set(2);
//      else xml->amplifier_type.Set(0);
      xml->id_emitter.Set(id_connector);
      xml->id_lin_receiver.Set(id_connector);
//      xml->id_log_receiver.Set((id_connector + 1) * 8);
      xml->selected_amplifier_type.Set(0);
      xml->id_smoothing = 0;

      switch(id_connector)
      {
      case 0:
         xml->amplifier_type.Set(2);
         xml->id_log_receiver.Set((id_connector + 1) * 8);
         XMLHW_ResetData_LogConfig_Log0_1MHz(xml->alog);
         break;
      case 1:
         xml->amplifier_type.Set(2);
         xml->id_log_receiver.Set((id_connector + 1) * 8);
         XMLHW_ResetData_LogConfig_Log1_5MHz(xml->alog);
         break;
      case 2:
         xml->amplifier_type.Set(2);
         xml->id_log_receiver.Set((id_connector + 1) * 8);
         XMLHW_ResetData_LogConfig_Log2_WideBand(xml->alog);
         break;
      default:
         xml->amplifier_type.Set(0);
         xml->id_log_receiver.Set(-1);
         break;
      }
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLHW_ResetData_Encoder(TXML_HW_Encoder *xml, int id_encoder)
{
char str[255];

#if defined(_DBG)
   sprintf(str, "XMLHW_ResetData_Encoder");
   ELOG(str, -1);
#endif

   if (xml != NULL)
   {
      xml->id.Set(id_encoder);
      sprintf(str, "Enc %d",id_encoder);
      xml->name.Set(AnsiString(str));
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLHW_ResetData(TXML_HW *xml)
{
int i;
vector<float> v_float;
TXML_HW_LogCalibration item;
#if defined(_DBG)
char str[255];

   sprintf(str, "XMLHW_ResetData");
   ELOG(str, -1);
#endif
   if (xml != NULL)
   {
      xml->equipment_information.serial_number.Set("----------");
      xml->equipment_information.model.Set("DifraScope");
      xml->equipment_information.manufacture_date.Set("--/--/----");
      xml->equipment_information.calibration_date.Set("--/--/----");

      xml->hw.bandwidth.Set(0);
      xml->hw.high_voltage_max.Set(400);
      xml->hw.high_voltage_max_code.Set(UT_CalPulseAmplitudeCode(xml->hw.high_voltage_max.Value()));
      xml->hw.connector.resize(8);
      for (i=0; i<xml->hw.connector.size(); i++)
         XMLHW_ResetData_Connector(&xml->hw.connector[i], i);

      xml->hw.encoder.resize(2);
      for (i=0; i<xml->hw.encoder.size(); i++)
         XMLHW_ResetData_Encoder(&xml->hw.encoder[i], i);
   }
}


