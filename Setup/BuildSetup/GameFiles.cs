namespace BuildSetup
{
	public enum GameVersion
	{
		Switch,
		Switch2,
	}

	public static class GameVersionExtensions
	{
		public static string GetName(this GameVersion version)
		{
			return version == GameVersion.Switch2 ? "NS2" : "NS1";
		}

		public static string GetGameName(this GameVersion version)
		{
			return version == GameVersion.Switch2 ? "Xenoblade Chronicles 2 NS2" : "Xenoblade Chronicles 2";
		}

		public static string GetProgramName(this GameVersion version)
		{
			return version == GameVersion.Switch2 ? "XC2_NS2.exe" : "XC2.exe";
		}
	}

	public sealed class GameFiles : IDisposable
	{
		public const string ARCHIVE_HEADER_NAME = "bf2.arh";
		public const string ARCHIVE_DATA_NAME = "bf2.ard";
		private const string EXTRACTED_DIR_NAME = "monolib";

		private const string COMMON_FILE = "bdat/common.bdat";
		private const string SWITCH2_FILE = "menu/font/ascii_large.wifnt";

		private readonly string _rootDir;
		private readonly Archive? _archive;

		public GameFiles(string rootDir)
		{
			_rootDir = rootDir;

			var headerPath = Path.Combine(rootDir, ARCHIVE_HEADER_NAME);

			if (File.Exists(headerPath))
			{
				_archive = new Archive(headerPath, Path.Combine(rootDir, ARCHIVE_DATA_NAME));
			}
			else if (!Directory.Exists(Path.Combine(rootDir, EXTRACTED_DIR_NAME)))
			{
				throw new DirectoryNotFoundException($"{rootDir} has neither {ARCHIVE_HEADER_NAME} nor the extracted files of the game");
			}
		}

		public static GameVersion? FindVersion(string rootDir)
		{
			if (!Path.IsPathFullyQualified(rootDir))
			{
				return null;
			}

			try
			{
				using var files = new GameFiles(rootDir);

				return files.FindVersion();
			}
			catch (Exception)
			{
				return null;
			}
		}

		public GameVersion? FindVersion()
		{
			if (!Exists(COMMON_FILE) || !Directory.Exists(Path.Combine(_rootDir, StreamCopy.STREAM_DIR)))
			{
				return null;
			}

			return Exists(SWITCH2_FILE) ? GameVersion.Switch2 : GameVersion.Switch;
		}

		public void Dispose()
		{
			_archive?.Dispose();
		}

		public string[] Find(string extension = "", string dir = "")
		{
			var paths = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
			var looseDir = Path.Combine(_rootDir, dir);

			if (_archive != null)
			{
				var prefix = dir == "" ? "" : $"{dir}/";

				paths.UnionWith(_archive.Paths.Where(path => path.StartsWith(prefix, StringComparison.OrdinalIgnoreCase) && path.EndsWith(extension, StringComparison.OrdinalIgnoreCase)));
			}

			if (Directory.Exists(looseDir))
			{
				paths.UnionWith(Directory.GetFiles(looseDir, $"*{extension}", SearchOption.AllDirectories).Select(path => Path.GetRelativePath(_rootDir, path).Replace('\\', '/')));
			}

			paths.Remove(ARCHIVE_HEADER_NAME);
			paths.Remove(ARCHIVE_DATA_NAME);

			return [.. paths];
		}

		public bool Exists(string path)
		{
			return IsArchived(path) || File.Exists(Path.Combine(_rootDir, path));
		}

		private bool IsArchived(string path)
		{
			return _archive != null && _archive.HasFile(path);
		}

		public byte[] Read(string path)
		{
			return IsArchived(path) ? _archive!.Read(path) : File.ReadAllBytes(Path.Combine(_rootDir, path));
		}

		public Stream OpenRead(string path)
		{
			return IsArchived(path) ? new MemoryStream(_archive!.Read(path)) : File.OpenRead(Path.Combine(_rootDir, path));
		}

		public long GetStoredSize(string path)
		{
			return IsArchived(path) ? _archive!.GetStoredSize(path) : new FileInfo(Path.Combine(_rootDir, path)).Length;
		}

		public bool TryReadStored(string path, out StoredFile file)
		{
			var isArchived = IsArchived(path);

			file = isArchived ? _archive!.ReadStored(path) : default;

			return isArchived;
		}

		public void Copy(string path, string outputPath)
		{
			if (IsArchived(path))
			{
				File.WriteAllBytes(outputPath, _archive!.Read(path));
			}
			else
			{
				File.Copy(Path.Combine(_rootDir, path), outputPath, true);
			}
		}

		private byte[] Read(string path, int offset, int size)
		{
			if (IsArchived(path))
			{
				return _archive!.Read(path, offset, size);
			}

			using var stream = File.OpenRead(Path.Combine(_rootDir, path));

			var data = new byte[size];

			stream.Position = offset;
			stream.ReadExactly(data);

			return data;
		}

		public byte[] ReadCompressedBlock(string path, int offset)
		{
			var size = CompressedBlock.GetSize(Read(path, offset, CompressedBlock.HEADER_SIZE));

			return CompressedBlock.Decompress(Read(path, offset, size));
		}
	}
}
