using Microsoft.Win32.SafeHandles;
using System.Buffers.Binary;
using System.Runtime.InteropServices;
using System.Text;

namespace BuildSetup
{
	public readonly record struct StoredFile(byte[] Data, int UncompressedSize);

	public sealed class Archive : IDisposable
	{
		private readonly SafeFileHandle _dataFile;
		private readonly Dictionary<string, ArchiveFileEntry> _files = new(StringComparer.OrdinalIgnoreCase);

		public IEnumerable<string> Paths => _files.Keys;

		public Archive(string headerPath, string dataPath)
		{
			var data = File.ReadAllBytes(headerPath);
			var header = MemoryMarshal.Read<ArchiveHeader>(data);

			if (header.Magic != ArchiveHeader.ARH_MAGIC)
			{
				throw new InvalidDataException($"{headerPath} is not an archive");
			}

			var strings = data.AsSpan(header.StringSectionOffset, header.StringSectionSize);
			var nodes = MemoryMarshal.Cast<byte, ArchiveNode>(data.AsSpan(header.NodeSectionOffset, header.NodeSectionSize));
			var files = MemoryMarshal.Cast<byte, ArchiveFileEntry>(data.AsSpan(header.FilesOffset))[..header.FileCount];

			Unscramble(strings, header.ScrambleKey ^ ArchiveHeader.SCRAMBLE_KEY);
			Unscramble(MemoryMarshal.AsBytes(nodes), header.ScrambleKey ^ ArchiveHeader.SCRAMBLE_KEY);

			for (int i = 1; i < nodes.Length; ++i)
			{
				if (!TryResolveNode(nodes, strings, i, out var path, out var fileIndex))
				{
					continue;
				}

				if (files[fileIndex].Index != -1 && !files[fileIndex].Flags.HasFlag(ArchiveFileFlag.Disabled))
				{
					_files.Add(path.TrimStart('/'), files[fileIndex]);
				}
			}

			_dataFile = File.OpenHandle(dataPath, options: FileOptions.RandomAccess);
		}

		public void Dispose()
		{
			_dataFile.Dispose();
		}

		private static void Unscramble(Span<byte> bytes, uint key)
		{
			foreach (ref var value in MemoryMarshal.Cast<byte, uint>(bytes))
			{
				value ^= key;
			}
		}

		private static bool TryResolveNode(ReadOnlySpan<ArchiveNode> nodes, ReadOnlySpan<byte> strings, int index, out string path, out int fileIndex)
		{
			path = "";
			fileIndex = -1;

			var node = nodes[index];

			if (node.PrevIndex < 0)
			{
				return false;
			}

			var isNameEnd = nodes[node.PrevIndex].NextIndex == index;

			if (!isNameEnd && node.NextIndex >= 0)
			{
				return false;
			}

			var tail = "";

			if (isNameEnd)
			{
				fileIndex = node.NextIndex;
			}
			else
			{
				tail = Utils.ReadString(strings[-node.NextIndex..]);
				fileIndex = BinaryPrimitives.ReadInt32LittleEndian(strings[(-node.NextIndex + tail.Length + 1)..]);
			}

			var chars = new StringBuilder();

			for (int i = isNameEnd ? node.PrevIndex : index; i != 0; i = nodes[i].PrevIndex)
			{
				chars.Insert(0, (char)(nodes[nodes[i].PrevIndex].NextIndex ^ i));
			}

			path = chars.Append(tail).ToString();

			return true;
		}

		public bool HasFile(string path)
		{
			return _files.ContainsKey(path);
		}

		public byte[] Read(string path)
		{
			var file = _files[path];

			if (!file.Flags.HasFlag(ArchiveFileFlag.Compressed))
			{
				return ReadData(file.Offset, file.Size);
			}

			return CompressedBlock.Decompress(ReadData(file.Offset, CompressedBlock.HEADER_SIZE + file.Size));
		}

		public StoredFile ReadStored(string path)
		{
			var file = _files[path];
			var isCompressed = file.Flags.HasFlag(ArchiveFileFlag.Compressed);

			return new StoredFile(ReadData(file.Offset, file.Size + (isCompressed ? CompressedBlock.HEADER_SIZE : 0)), isCompressed ? file.UncompressedSize : 0);
		}

		public long GetStoredSize(string path)
		{
			return _files[path].Size;
		}

		public byte[] Read(string path, int offset, int size)
		{
			var file = _files[path];

			if (file.Flags.HasFlag(ArchiveFileFlag.Compressed))
			{
				return Read(path).AsSpan(offset, size).ToArray();
			}

			if ((long)offset + size > file.Size)
			{
				throw new EndOfStreamException($"{path} is too short");
			}

			return ReadData(file.Offset + offset, size);
		}

		private byte[] ReadData(long offset, int size)
		{
			var data = new byte[size];
			var cursor = 0;

			while (cursor < size)
			{
				var readSize = RandomAccess.Read(_dataFile, data.AsSpan(cursor), offset + cursor);

				if (readSize == 0)
				{
					throw new EndOfStreamException("The archive is incomplete");
				}

				cursor += readSize;
			}

			return data;
		}
	}
}
