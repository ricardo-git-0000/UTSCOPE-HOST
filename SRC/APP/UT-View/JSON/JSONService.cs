using System;
using System.IO;
using System.Linq;
using System.Text.Json;
using System.Text.Json.Serialization.Metadata;
using System.Threading;

namespace UTView.JSON
{
    public class JSONService<T> : IJSONService<T> where T : class, new()
    {
        private T _cache;
        private readonly string _filePath;
        private readonly object _lock = new object();
        private Timer _saveTimer;
        private const int SaveDelayMs = 500;
        public event EventHandler<T> SettingsChanged;
        private readonly JsonSerializerOptions _options;

        public T Settings
        {
            get
            {
                lock (_lock)
                {
                    return _cache;
                }
            }
            set
            {
                lock (_lock)
                {
                    _cache = value;
                }
            }
        }

        public JSONService(string fileName = "appsettings.json")
        {
            _options = CreateOptions();
            _filePath = Path.Combine(Directory.GetCurrentDirectory(), fileName);

            if (!File.Exists(_filePath))
            {
                _cache = new T();
                Save();
            }
            _cache = LoadFromFile();
        }

        private JsonSerializerOptions CreateOptions()
        {
            return new JsonSerializerOptions
            {
                TypeInfoResolver = CreateResolver(),
                WriteIndented = true
            };
        }

        private IJsonTypeInfoResolver CreateResolver()
        {
            return new DefaultJsonTypeInfoResolver
            {
                Modifiers =
            {
                ApplyDecimalPrecision
            }
            };
        }

        private void ApplyDecimalPrecision(JsonTypeInfo typeInfo)
        {
            foreach (var prop in typeInfo.Properties)
            {
                var attr = prop.AttributeProvider?
                    .GetCustomAttributes(typeof(DecimalPrecisionAttribute), true)
                    .FirstOrDefault() as DecimalPrecisionAttribute;

                if (attr == null)
                    continue;

                if (prop.PropertyType == typeof(decimal) || prop.PropertyType == typeof(decimal?))
                {
                    prop.CustomConverter = new DecimalPrecisionConverter(attr.Decimals);
                }
            }
        }

        private T LoadFromFile()
        {
            if (!File.Exists(_filePath))
                return new T();

            var json = File.ReadAllText(_filePath);

            if (string.IsNullOrWhiteSpace(json))
            {
                _cache = new T();
            }
            else
            {
                try
                {
                    _cache = JsonSerializer.Deserialize<T>(json, _options) ?? new T();
                    SettingsChanged?.Invoke(this, _cache);
                }
                catch (JsonException ex)
                {
                    _cache = new T();
                    //_logger.LogError(
                    //    ex,
                    //    "Error de formato JSON en la línea {Line}, posición {Position}",
                    //    ex.LineNumber,
                    //    ex.BytePositionInLine);

                    throw new InvalidOperationException(
                        $"El JSON tiene un formato incorrecto. Línea: {ex.LineNumber}, Posición: {ex.BytePositionInLine}",
                        ex);
                }
            }
            return _cache;
        }

        public void Save()
        {
            lock (_lock)
            {
                var json = JsonSerializer.Serialize(_cache, _options);
                File.WriteAllText(_filePath, json);
            }
        }

        public void Update(Action<T> updateAction)
        {
            lock (_lock)
            {
                updateAction(_cache);
            }

            SettingsChanged?.Invoke(this, _cache);

            ScheduleSave();
        }

        private void ScheduleSave()
        {
            _saveTimer?.Dispose();

            _saveTimer = new Timer(_ =>
            {
                Save();
            }, null, SaveDelayMs, Timeout.Infinite);
        }
    }

}
