using System;

namespace UTView.JSON
{
    [AttributeUsage(AttributeTargets.Property)]
    public class DecimalPrecisionAttribute : Attribute
    {
        public int Decimals { get; }

        public DecimalPrecisionAttribute(int decimals)
        {
            Decimals = decimals;
        }
    }
}
