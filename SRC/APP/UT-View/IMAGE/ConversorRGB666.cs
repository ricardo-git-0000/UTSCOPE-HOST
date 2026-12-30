using System;
using System.Globalization;
using System.IO;
using System.Text;
using System.Xml;

namespace UTView.IMAGE
{
    public static class PalToXmlConverter
    {
        public static void Convert(string palFile, string xmlFile)
        {
            // Abrir archivo PAL
            using (StreamReader reader = new StreamReader(
                palFile,
                Encoding.UTF8))
            {
                // Configuración del XML
                XmlWriterSettings settings = new XmlWriterSettings();

                settings.Indent = true;
                settings.Encoding = new UTF8Encoding(false);

                // Crear archivo XML
                using (XmlWriter writer = XmlWriter.Create(
                    xmlFile,
                    settings))
                {
                    // =========================================
                    // Declaración XML
                    // =========================================

                    writer.WriteStartDocument(true);

                    // =========================================
                    // <palette>
                    // =========================================

                    writer.WriteStartElement("palette");

                    writer.WriteAttributeString(
                        "type",
                        "normal");

                    writer.WriteAttributeString(
                        "valueMin",
                        "0.0");

                    writer.WriteAttributeString(
                        "valueMax",
                        "0.0");

                    writer.WriteAttributeString(
                        "version",
                        "2.6");

                    // =========================================
                    // <allColors>
                    // =========================================

                    writer.WriteStartElement("allColors");

                    string line;

                    while ((line = reader.ReadLine()) != null)
                    {
                        line = line.Trim();

                        // Ignorar líneas vacías
                        if (string.IsNullOrWhiteSpace(line))
                        {
                            continue;
                        }

                        // =====================================
                        // Quitar prefijo 0x
                        // =====================================

                        if (line.StartsWith(
                            "0x",
                            StringComparison.OrdinalIgnoreCase))
                        {
                            line = line.Substring(2);
                        }

                        // =====================================
                        // Convertir hexadecimal a entero
                        // =====================================

                        int value;

                        if (!int.TryParse(
                            line,
                            NumberStyles.HexNumber,
                            CultureInfo.InvariantCulture,
                            out value))
                        {
                            // Línea no válida
                            continue;
                        }

                        // =====================================
                        // Extraer componentes RGB666
                        // =====================================

                        int r6 = (value & 0x3F000) >> 12;
                        int g6 = (value & 0x0FC0) >> 6;
                        int b6 = value & 0x3F;

                        // =====================================
                        // Convertir de 6 bits a 8 bits
                        // =====================================

                        int r = (r6 * 255) / 63;
                        int g = (g6 * 255) / 63;
                        int b = (b6 * 255) / 63;

                        // =====================================
                        // Crear <color>
                        // =====================================

                        writer.WriteStartElement("color");

                        writer.WriteAttributeString(
                            "red",
                            r.ToString(
                                CultureInfo.InvariantCulture));

                        writer.WriteAttributeString(
                            "green",
                            g.ToString(
                                CultureInfo.InvariantCulture));

                        writer.WriteAttributeString(
                            "blue",
                            b.ToString(
                                CultureInfo.InvariantCulture));

                        writer.WriteEndElement();
                    }

                    // =========================================
                    // </allColors>
                    // =========================================

                    writer.WriteEndElement();

                    // =========================================
                    // <allMinColors>
                    // =========================================

                    writer.WriteStartElement("allMinColors");

                    writer.WriteStartElement("color");

                    writer.WriteAttributeString(
                        "red",
                        "0");

                    writer.WriteAttributeString(
                        "green",
                        "0");

                    writer.WriteAttributeString(
                        "blue",
                        "0");

                    writer.WriteEndElement();

                    writer.WriteEndElement();

                    // =========================================
                    // <allMaxColors>
                    // =========================================

                    writer.WriteStartElement("allMaxColors");

                    writer.WriteStartElement("color");

                    writer.WriteAttributeString(
                        "red",
                        "255");

                    writer.WriteAttributeString(
                        "green",
                        "255");

                    writer.WriteAttributeString(
                        "blue",
                        "255");

                    writer.WriteEndElement();

                    writer.WriteEndElement();

                    // =========================================
                    // </palette>
                    // =========================================

                    writer.WriteEndElement();

                    // Finalizar XML
                    writer.WriteEndDocument();
                }
            }
        }
    }
}


