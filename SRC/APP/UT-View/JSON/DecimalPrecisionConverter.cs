using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Text.Json.Serialization;
using System.Threading.Tasks;

namespace UTView.JSON
{
    public class DecimalPrecisionConverter : JsonConverter<decimal>
    {
        private readonly int _decimals;

        public DecimalPrecisionConverter(int decimals)
        {
            _decimals = decimals;
        }

        public override decimal Read(ref Utf8JsonReader reader, Type typeToConvert, JsonSerializerOptions options)
        {
            if (reader.TokenType == JsonTokenType.Null)
                return 0m;
            return reader.GetDecimal();
        }

        public override void Write(Utf8JsonWriter writer, decimal value, JsonSerializerOptions options)
        {
            var rounded = Math.Round(value, _decimals);
            writer.WriteNumberValue(rounded);
        }
    }
}
