using System.Collections.Generic;

namespace UTView.JSON
{
    public class T_JSONGateRangeList
    {
        #region Constants

        #endregion Constants

        #region Data Types

        #endregion Data Types

        #region Data

        public int IdGate { get; set; } = 0;

        #endregion Data

        #region Properties

        public List<T_JSONGateRange> GateRange { get; set; } = new List<T_JSONGateRange>();

        #endregion Properties

        #region Members Public

        public T_JSONGateRangeList(int idGate)
        {
            IdGate = idGate;
            GateRange.Add(new T_JSONGateRange());
            GateRange.Add(new T_JSONGateRange());
            GateRange.Add(new T_JSONGateRange());
            GateRange.Add(new T_JSONGateRange());
            GateRange.Add(new T_JSONGateRange());
            GateRange.Add(new T_JSONGateRange());
        }

        #endregion Members Public
    }
}
