using Microsoft.Win32.SafeHandles;

namespace BuildSetup
{
	internal sealed class ArchiveWriter : IDisposable
	{
		private const int FILE_ALIGNMENT = 16;
		private const int SECTION_ALIGNMENT = 16;

		private readonly SafeFileHandle _dataFile;
		private readonly List<ArchiveFileEntry> _files = [];
		private readonly List<string> _paths = [];
		private long _dataSize;

		public ArchiveWriter(string dataPath)
		{
			_dataFile = File.OpenHandle(dataPath, FileMode.Create, FileAccess.Write);
		}

		public void Dispose()
		{
			_dataFile.Dispose();
		}

		public void Add(IReadOnlyList<(string Path, StoredFile File)> files)
		{
			var firstIndex = _files.Count;

			foreach (var (path, file) in files)
			{
				var isCompressed = file.UncompressedSize != 0;

				_files.Add(new ArchiveFileEntry
				{
					Offset = _dataSize,
					Size = file.Data.Length - (isCompressed ? CompressedBlock.HEADER_SIZE : 0),
					UncompressedSize = file.UncompressedSize,
					Flags = isCompressed ? ArchiveFileFlag.Compressed : ArchiveFileFlag.None,
					Index = _files.Count,
				});

				_paths.Add(path);
				_dataSize += Utils.AlignUp((long)file.Data.Length, FILE_ALIGNMENT);
			}

			Parallel.For(0, files.Count, i => RandomAccess.Write(_dataFile, files[i].File.Data, _files[firstIndex + i].Offset));
		}

		public void SaveHeader(string headerPath)
		{
			var tree = new ArchiveNameTree(_paths.Select(path => $"/{path}"));
			var nodes = tree.Nodes;
			var writer = new StructWriter();

			var header = new ArchiveHeader
			{
				Magic = ArchiveHeader.ARH_MAGIC,
				StringTableSize = tree.Strings.Length,
				NodeCount = nodes.Length,
				FileCount = _files.Count,
				ScrambleKey = ArchiveHeader.SCRAMBLE_KEY,
			};

			writer.Skip<ArchiveHeader>(1);

			header.StringSectionOffset = writer.Align(SECTION_ALIGNMENT);

			writer.Write<byte>(tree.Strings);

			header.StringSectionSize = writer.Align(sizeof(int)) - header.StringSectionOffset;
			header.NodeSectionOffset = writer.Align(SECTION_ALIGNMENT);

			writer.Write<ArchiveNode>(nodes);

			header.NodeSectionSize = writer.Size - header.NodeSectionOffset;
			header.FilesOffset = writer.Align(SECTION_ALIGNMENT);

			writer.Write<ArchiveFileEntry>(_files.ToArray());
			writer.WriteAt<ArchiveHeader>([header], 0);

			File.WriteAllBytes(headerPath, writer.ToArray());
		}
	}
}
