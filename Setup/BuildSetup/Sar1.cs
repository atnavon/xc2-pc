using System.Buffers.Binary;

namespace BuildSetup
{
	public static class Sar1
	{
		private const uint SAR1_MAGIC = 0x53415231;
		private const int FILE_STRIDE = 0x40;
		private const int FILE_ALIGNMENT = 0x40;
		private const int FILE_NAME_OFFSET = 0xC;
		private const int FILE_NAME_SIZE = 0x20;
		private const int ARCHIVE_ALIGNMENT = 0x800;

		public static byte[] Repack(byte[] data, Func<string, byte[], byte[]> replaceFile)
		{
			if (BinaryPrimitives.ReadUInt32LittleEndian(data) != SAR1_MAGIC || BinaryPrimitives.ReadUInt32LittleEndian(data.AsSpan(0x8)) >= 0x200)
			{
				throw new InvalidDataException("Not a supported archive");
			}

			var files = new byte[BinaryPrimitives.ReadInt32LittleEndian(data.AsSpan(0xC))][];
			var filesOffset = BinaryPrimitives.ReadInt32LittleEndian(data.AsSpan(0x10));
			var dataOffset = BinaryPrimitives.ReadInt32LittleEndian(data.AsSpan(0x14));
			var cursor = dataOffset;

			for (int i = 0; i < files.Length; ++i)
			{
				var entry = data.AsSpan(filesOffset + (i * FILE_STRIDE), FILE_STRIDE);
				var offset = BinaryPrimitives.ReadInt32LittleEndian(entry);
				var size = BinaryPrimitives.ReadInt32LittleEndian(entry[4..]);

				files[i] = replaceFile(Utils.ReadString(entry.Slice(FILE_NAME_OFFSET, FILE_NAME_SIZE)), data.AsSpan(offset, size).ToArray());
				cursor += Utils.AlignUp(files[i].Length, FILE_ALIGNMENT);
			}

			var output = new byte[Utils.AlignUp(cursor, ARCHIVE_ALIGNMENT)];

			data.AsSpan(0, dataOffset).CopyTo(output);
			BinaryPrimitives.WriteInt32LittleEndian(output.AsSpan(0x4), output.Length);

			cursor = dataOffset;

			for (int i = 0; i < files.Length; ++i)
			{
				var size = Utils.AlignUp(files[i].Length, FILE_ALIGNMENT);
				var entry = output.AsSpan(filesOffset + (i * FILE_STRIDE));

				BinaryPrimitives.WriteInt32LittleEndian(entry, cursor);
				BinaryPrimitives.WriteInt32LittleEndian(entry[4..], size);
				files[i].CopyTo(output, cursor);

				cursor += size;
			}

			return output;
		}
	}
}
