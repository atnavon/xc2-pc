using System.Runtime.InteropServices;

namespace BuildSetup
{
	public class StructWriter
	{
		private readonly MemoryStream _stream = new();

		public int Size => (int)_stream.Length;

		public byte[] ToArray()
		{
			return _stream.ToArray();
		}

		public int Align(int alignment)
		{
			_stream.Write(new byte[Utils.AlignUp(Size, alignment) - Size]);

			return Size;
		}

		public int Skip<T>(int count) where T : unmanaged
		{
			return Write<T>(new T[count]);
		}

		public int Write<T>(ReadOnlySpan<T> values) where T : unmanaged
		{
			var offset = Size;

			_stream.Write(MemoryMarshal.AsBytes(values));

			return values.Length > 0 ? offset : 0;
		}

		public int WriteString(string value)
		{
			return Write<byte>([.. Utils.StringEncoding.GetBytes(value), 0]);
		}

		public void WriteAt<T>(ReadOnlySpan<T> values, int offset) where T : unmanaged
		{
			MemoryMarshal.AsBytes(values).CopyTo(_stream.GetBuffer().AsSpan(offset));
		}
	}
}
