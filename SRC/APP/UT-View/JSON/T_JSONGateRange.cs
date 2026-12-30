namespace UTView.JSON
{
    public class T_JSONGateRange
    {
        #region Constants

        private const decimal DEFAULT_Start = 0M;
        private const decimal DEFAULT_End = 0M;
        private const decimal DEFAULT_TriggerStart = 0M;
        private const decimal DEFAULT_TriggerEnd = 0M;
        private const decimal DEFAULT_AuxiliaryStart = 0M;
        private const decimal DEFAULT_AuxiliaryEnd = 0M;

        #endregion Constants

        #region Data Types

        #endregion Data Types

        #region Data

        #endregion Data

        #region Properties

        [DecimalPrecision(2)]
        public decimal Start { get; set; } = DEFAULT_Start;

        [DecimalPrecision(3)]
        public decimal End { get; set; } = DEFAULT_End;

        [DecimalPrecision(2)]
        public decimal TriggerStart { get; set; } = DEFAULT_TriggerStart;

        [DecimalPrecision(2)]
        public decimal TriggerEnd { get; set; } = DEFAULT_TriggerEnd;
        
        [DecimalPrecision(2)]
        public decimal AuxiliaryStart { get; set; } = DEFAULT_AuxiliaryStart;

        [DecimalPrecision(2)]
        public decimal AuxiliaryEnd { get; set; } = DEFAULT_AuxiliaryEnd;

        #endregion Properties

        #region Members Public

        #endregion Members Public
    }
}
