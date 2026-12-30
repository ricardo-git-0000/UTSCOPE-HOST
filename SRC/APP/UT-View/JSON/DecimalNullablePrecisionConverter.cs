using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Text.Json.Serialization;
using System.Threading.Tasks;

namespace UTView.JSON
{
    public class DecimalNullablePrecisionConverter : JsonConverter<decimal?>
    {
        private readonly int _decimals;

        public DecimalNullablePrecisionConverter(int decimals)
        {
            _decimals = decimals;
        }

        public override decimal? Read(ref Utf8JsonReader reader, Type typeToConvert, JsonSerializerOptions options)
        {
            if (reader.TokenType == JsonTokenType.Null)
                return null;
            return reader.GetDecimal();
        }

        public override void Write(Utf8JsonWriter writer, decimal? value, JsonSerializerOptions options)
        {
            if (value is null)
            {
                writer.WriteNullValue();
                return;
            }

            var rounded = Math.Round(value.Value, _decimals);
            writer.WriteNumberValue(rounded);
        }
    }
}
