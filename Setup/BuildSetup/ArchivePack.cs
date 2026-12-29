namespace BuildSetup
{
	public class ArchivePack(SetupContext context) : SetupStep(context)
	{
		private const long BATCH_SIZE = 1L << 29;
		private const string TEMP_DIR = "Pack";
		private const string SOUND_PACKAGE_EXTENSION = ".pck";

		private static readonly HashSet<string> _uncompressedExtensions = new(StringComparer.OrdinalIgnoreCase)
		{
			".bnvib", ".csvb", ".dprm", ".mi", ".motstm_data", ".rimb", ".seg", ".uip", ".vpr", ".wilgt", ".winvda", ".wismda", ".wismt", ".xsp",
		};

		private long _size;
		private long _packedSize;

		public override SetupProgress Progress => new("Packing", (int)(Interlocked.Read(ref _packedSize) >> 20), (int)(_size >> 20), "MB");

		protected override void Execute()
		{
			var changedFiles = Directory.GetFiles(Context.WorkDir, "*", SearchOption.AllDirectories).ToDictionary(file => Path.GetRelativePath(Context.WorkDir, file).Replace('\\', '/'), StringComparer.OrdinalIgnoreCase);

			var files = Context.GameFiles.Find().Concat(changedFiles.Keys)
				.Where(path => !path.StartsWith($"{StreamCopy.STREAM_DIR}/", StringComparison.OrdinalIgnoreCase) && !path.EndsWith(SOUND_PACKAGE_EXTENSION, StringComparison.OrdinalIgnoreCase))
				.Select(path => path.ToLowerInvariant())
				.Distinct()
				.Order(StringComparer.Ordinal)
				.Select(path => (Path: path, Size: changedFiles.TryGetValue(path, out var changedFile) ? new FileInfo(changedFile).Length : Context.GameFiles.GetStoredSize(path)))
				.ToArray();

			_size = files.Sum(file => file.Size);

			var headerPath = Context.GetOutputPath(GameFiles.ARCHIVE_HEADER_NAME);
			var dataPath = Context.GetOutputPath(GameFiles.ARCHIVE_DATA_NAME);
			var tempDir = Context.GetTempPath(TEMP_DIR);
			var tempHeaderPath = Path.Combine(tempDir, GameFiles.ARCHIVE_HEADER_NAME);
			var tempDataPath = Path.Combine(tempDir, GameFiles.ARCHIVE_DATA_NAME);

			Directory.CreateDirectory(tempDir);

			try
			{
				using (var writer = new ArchiveWriter(tempDataPath))
				{
					foreach (var batch in GetBatches(files))
					{
						var storedFiles = new (string Path, StoredFile File)[batch.Count];

						Parallel.For(0, batch.Count, i => storedFiles[i] = (batch[i].Path, ReadFile(batch[i].Path, changedFiles.GetValueOrDefault(batch[i].Path))));

						writer.Add(storedFiles);

						Interlocked.Add(ref _packedSize, batch.Sum(file => file.Size));
					}

					writer.SaveHeader(tempHeaderPath);
				}

				File.Move(tempDataPath, dataPath, true);
				File.Move(tempHeaderPath, headerPath, true);
			}
			finally
			{
				Directory.Delete(tempDir, true);
			}

			Context.Log(SetupMessageType.Info, $"Packed files: {files.Length}, changed or new: {changedFiles.Count}, size: {new FileInfo(dataPath).Length >> 20} MB");
		}

		private static IEnumerable<List<(string Path, long Size)>> GetBatches((string Path, long Size)[] files)
		{
			var batch = new List<(string Path, long Size)>();
			var batchSize = 0L;

			foreach (var file in files)
			{
				if (batch.Count > 0 && batchSize + file.Size > BATCH_SIZE)
				{
					yield return batch;

					batch = [];
					batchSize = 0;
				}

				batch.Add(file);
				batchSize += file.Size;
			}

			yield return batch;
		}

		private StoredFile ReadFile(string path, string? changedFile)
		{
			if (changedFile == null && Context.GameFiles.TryReadStored(path, out var storedFile) && (storedFile.UncompressedSize == 0 || CompressedBlock.IsZlib(storedFile.Data)))
			{
				return storedFile;
			}

			var data = changedFile != null ? File.ReadAllBytes(changedFile) : Context.GameFiles.Read(path);

			if (!_uncompressedExtensions.Contains(Path.GetExtension(path)))
			{
				var block = CompressedBlock.Compress(data, Path.GetFileName(path));

				if (block.Length < data.Length)
				{
					return new StoredFile(block, data.Length);
				}
			}

			return new StoredFile(data, 0);
		}
	}
}
