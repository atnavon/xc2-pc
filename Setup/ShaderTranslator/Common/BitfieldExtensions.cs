using System.Numerics;
using System.Runtime.CompilerServices;

namespace ShaderTranslator.Utilities
{
    public static class BitfieldExtensions
    {
        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static bool Extract<T>(this T value, int lsb) where T : IBinaryInteger<T>
        {
            int bitSize = Unsafe.SizeOf<T>() * 8;
            lsb &= bitSize - 1;

            return !T.IsZero((value >>> lsb) & T.One);
        }

        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static T Extract<T>(this T value, int lsb, int length) where T : IBinaryInteger<T>
        {
            int bitSize = Unsafe.SizeOf<T>() * 8;
            lsb &= bitSize - 1;

            return (value >>> lsb) & (~T.Zero >>> (bitSize - length));
        }
    }
}
