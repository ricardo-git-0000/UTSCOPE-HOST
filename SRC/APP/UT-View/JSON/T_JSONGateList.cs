using System.Collections.Generic;

namespace UTView.JSON
{
    public class T_JSONGateList
    {
        #region Constants

        #endregion Constants

        #region Data Types

        #endregion Data Types

        #region Data

        #endregion Data

        #region Properties

        public List<T_JSONGateRangeList> Gate { get; set; } = new List<T_JSONGateRangeList>();

        #endregion Properties

        #region Members Public

        public T_JSONGateList()
        {
            Gate.Add(new T_JSONGateRangeList(0));
        }

        #endregion Members Public
    }
}
