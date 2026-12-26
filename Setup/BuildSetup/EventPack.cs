using System.Buffers.Binary;

namespace BuildSetup
{
	public class EventPackFile
	{
		public required string Path { get; init; }
		public required byte[] Data { get; set; }

		public int Frame { get; init; }
	}

	public class EventPack
	{
		private const uint EVPA_MAGIC = 0x41505645;
		private const uint MOTSTM_MAGIC = 0x4B434150;
		private const int BLOCK_SIZE = 4096;
		private const int HEADER_SIZE = 16;
		private const int EVPA_ENTRY_SIZE = 0x90;
		private const int MOTSTM_ENTRY_SIZE = 0x120;

		private readonly byte[] _index;
		private readonly bool _isStream;

		public EventPackFile[] Files { get; }

		private EventPack(byte[] index, bool isStream, EventPackFile[] files)
		{
			_index = index;
			_isStream = isStream;
			Files = files;
		}

		private int EntrySize => _isStream ? MOTSTM_ENTRY_SIZE : EVPA_ENTRY_SIZE;

		private int GetOffsetPosition(int index)
		{
			return HEADER_SIZE + (index * EntrySize) + (_isStream ? 0x100 : 0);
		}

		public static EventPack Read(string path, byte[] data)
		{
			var count = BinaryPrimitives.ReadInt32LittleEndian(data.AsSpan(4));

			if (BinaryPrimitives.ReadUInt32LittleEndian(data) != EVPA_MAGIC)
			{
				throw new InvalidDataException($"{path} is not an event pack");
			}

			var files = new EventPackFile[count];

			for (int i = 0; i < count; ++i)
			{
				var entry = data.AsSpan(HEADER_SIZE + (i * EVPA_ENTRY_SIZE), EVPA_ENTRY_SIZE);
				var offset = BinaryPrimitives.ReadInt32LittleEndian(entry);
				var size = BinaryPrimitives.ReadInt32LittleEndian(entry[4..]);

				files[i] = new EventPackFile
				{
					Path = Utils.ReadString(entry[0x10..]),
					Data = data.AsSpan(offset, size).ToArray(),
				};
			}

			return new EventPack(data[..(HEADER_SIZE + (count * EVPA_ENTRY_SIZE))], false, files);
		}

		public static EventPack ReadStream(string path, byte[] index, byte[] data)
		{
			var count = BinaryPrimitives.ReadInt32LittleEndian(index.AsSpan(4));

			if (BinaryPrimitives.ReadUInt32LittleEndian(index) != MOTSTM_MAGIC)
			{
				throw new InvalidDataException($"{path} is not an event stream pack");
			}

			var files = new EventPackFile[count];

			for (int i = 0; i < count; ++i)
			{
				var entry = index.AsSpan(HEADER_SIZE + (i * MOTSTM_ENTRY_SIZE), MOTSTM_ENTRY_SIZE);
				var offset = BinaryPrimitives.ReadInt32LittleEndian(entry[0x100..]);
				var size = BinaryPrimitives.ReadInt32LittleEndian(entry[0x104..]);

				if ((long)offset + size > data.Length)
				{
					throw new InvalidDataException($"{path} doesn't match its data");
				}

				files[i] = new EventPackFile
				{
					Path = Utils.ReadString(entry[..0x100]),
					Data = data.AsSpan(offset, size).ToArray(),
					Frame = BinaryPrimitives.ReadInt32LittleEndian(entry[0x108..]),
				};
			}

			return new EventPack(index, true, files);
		}

		public void Write(string path)
		{
			var index = (byte[])_index.Clone();
			var dataStart = _isStream ? 0 : Utils.AlignUp(index.Length, BLOCK_SIZE);
			var cursor = dataStart;

			for (int i = 0; i < Files.Length; ++i)
			{
				BinaryPrimitives.WriteInt32LittleEndian(index.AsSpan(GetOffsetPosition(i)), cursor);
				BinaryPrimitives.WriteInt32LittleEndian(index.AsSpan(GetOffsetPosition(i) + 4), Files[i].Data.Length);

				cursor = Utils.AlignUp(cursor + Files[i].Data.Length, BLOCK_SIZE);
			}

			var data = new byte[cursor];

			for (int i = 0; i < Files.Length; ++i)
			{
				Files[i].Data.CopyTo(data, BinaryPrimitives.ReadInt32LittleEndian(index.AsSpan(GetOffsetPosition(i))));
			}

			Directory.CreateDirectory(Path.GetDirectoryName(path)!);

			if (_isStream)
			{
				File.WriteAllBytes(path, index);
				File.WriteAllBytes($"{path}_data", data);
			}
			else
			{
				index.CopyTo(data, 0);
				File.WriteAllBytes(path, data);
			}
		}
	}
}
