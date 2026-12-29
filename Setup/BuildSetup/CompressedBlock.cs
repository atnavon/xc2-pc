using SharpCompress.Compressors.ZStandard;
using System.IO.Compression;
using System.Runtime.InteropServices;

namespace BuildSetup
{
	public static class CompressedBlock
	{
		public const int HEADER_SIZE = 0x30;

		private const uint XBC1_MAGIC = 0x31636278;
		private const uint ZLIB_VERSION = 1;
		private const uint ZSTD_VERSION = 3;
		private const int NAME_OFFSET = 0x14;
		private const int NAME_SIZE = 28;

		[StructLayout(LayoutKind.Explicit, Size = HEADER_SIZE)]
		private struct Header
		{
			[FieldOffset(0x0)] public uint Magic;
			[FieldOffset(0x4)] public uint Version;
			[FieldOffset(0x8)] public int UncompressedSize;
			[FieldOffset(0xC)] public int CompressedSize;
			[FieldOffset(0x10)] public uint Hash;
		}

		private static Header ReadHeader(ReadOnlySpan<byte> data)
		{
			var header = Utils.Read<Header>(data, 0);

			if (header.Magic != XBC1_MAGIC || header.Version is not (ZLIB_VERSION or ZSTD_VERSION))
			{
				throw new NotSupportedException("Unknown compression");
			}

			return header;
		}

		public static int GetSize(ReadOnlySpan<byte> data)
		{
			return HEADER_SIZE + ReadHeader(data).CompressedSize;
		}

		public static bool IsZlib(ReadOnlySpan<byte> data)
		{
			return ReadHeader(data).Version == ZLIB_VERSION;
		}

		public static byte[] Compress(byte[] data, string name)
		{
			using var output = new MemoryStream();

			output.Write(new byte[HEADER_SIZE]);

			using (var stream = new ZLibStream(output, CompressionLevel.Optimal, true))
			{
				stream.Write(data);
			}

			var block = output.ToArray();

			MemoryMarshal.Write(block, new Header
			{
				Magic = XBC1_MAGIC,
				Version = ZLIB_VERSION,
				UncompressedSize = data.Length,
				CompressedSize = block.Length - HEADER_SIZE,
			});

			Utils.StringEncoding.GetBytes(name.Length < NAME_SIZE ? name : name[..(NAME_SIZE - 1)], block.AsSpan(NAME_OFFSET, NAME_SIZE));

			return block;
		}

		public static byte[] Decompress(byte[] data)
		{
			var header = ReadHeader(data);

			var input = new MemoryStream(data, HEADER_SIZE, header.CompressedSize);

			using Stream stream = header.Version == ZSTD_VERSION ? new DecompressionStream(input) : new ZLibStream(input, CompressionMode.Decompress);

			var output = new byte[header.UncompressedSize];

			stream.ReadExactly(output);

			return output;
		}
	}
}
