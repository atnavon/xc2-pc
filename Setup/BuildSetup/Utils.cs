using System.Runtime.InteropServices;
using System.Text;

namespace BuildSetup
{
	public static class Utils
	{
		public static Encoding StringEncoding { get; } = Encoding.Latin1;

		public static int AlignUp(int value, int alignment)
		{
			return (value + alignment - 1) / alignment * alignment;
		}

		public static long AlignUp(long value, int alignment)
		{
			return (value + alignment - 1) / alignment * alignment;
		}

		public static T Read<T>(ReadOnlySpan<byte> data, int offset) where T : unmanaged
		{
			return MemoryMarshal.Read<T>(data[offset..]);
		}

		public static T[] ReadArray<T>(ReadOnlySpan<byte> data, int offset, int count) where T : unmanaged
		{
			return count == 0 ? [] : MemoryMarshal.Cast<byte, T>(data[offset..])[..count].ToArray();
		}

		public static string ReadString(ReadOnlySpan<byte> bytes)
		{
			var length = bytes.IndexOf((byte)0);

			return StringEncoding.GetString(length < 0 ? bytes : bytes[..length]);
		}
	}
}
