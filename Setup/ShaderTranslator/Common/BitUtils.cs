using System.Numerics;

namespace ShaderTranslator
{
    public static class BitUtils
    {
        public static T DivRoundUp<T>(T value, T dividend)
            where T : IBinaryInteger<T>
        {
            return (value + (dividend - T.One)) / dividend;
        }
    }
}
