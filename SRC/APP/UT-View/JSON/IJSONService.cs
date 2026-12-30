using System;

namespace UTView.JSON
{
    public interface IJSONService<T> where T : class, new()
    {
        T Settings { get; set; }

        void Save();
        void Update(Action<T> updateAction);

        event EventHandler<T> SettingsChanged;
    }
}
