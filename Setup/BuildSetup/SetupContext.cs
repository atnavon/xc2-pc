namespace BuildSetup
{
	public enum SetupMessageType
	{
		Info,
		Warning,
		Error,
	}

	public record SetupDirectories(string Repository, string Root, string? Work, string? UserShaderCache)
	{
		public string Source => Path.Combine(Repository, "Source");

		public string Temp => Path.Combine(Repository, "Temp", "Setup");

		public string GetGame(GameVersion version)
		{
			return Path.Combine(Repository, "Game", version.GetGameName());
		}
	}

	public sealed class SetupContext : IDisposable
	{
		private readonly string _sourceDir;
		private readonly string _outputDir;
		private readonly string _tempDir;
		private readonly Action<SetupMessageType, string> _log;

		public GameFiles GameFiles { get; }
		public GameVersion Version { get; }
		public string WorkDir { get; }
		public string UserShaderCacheDir { get; }

		public SetupContext(SetupDirectories directories, Action<SetupMessageType, string> log)
		{
			_sourceDir = Path.GetFullPath(directories.Source);

			if (!Directory.Exists(_sourceDir))
			{
				throw new DirectoryNotFoundException("The directory with the source code of the game was not found");
			}

			var rootDir = Path.GetFullPath(directories.Root);

			GameFiles = new GameFiles(rootDir);
			Version = GameFiles.FindVersion() ?? throw new ArgumentException($"{rootDir} doesn't have the files of the game");

			_outputDir = Path.GetFullPath(directories.GetGame(Version));
			_tempDir = Path.GetFullPath(directories.Temp);
			_log = log;

			WorkDir = Path.GetFullPath(directories.Work ?? GetTempPath("Work"));
			UserShaderCacheDir = directories.UserShaderCache ?? Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), Version.GetGameName(), "shadercache");

			if (new[] { _outputDir, _tempDir, WorkDir }.Any(dir => IsInside(dir, rootDir) || IsInside(rootDir, dir)))
			{
				throw new ArgumentException($"{rootDir} is the source, and can't be used for the output");
			}

			DeleteTemporaryDirectory();
			Directory.CreateDirectory(_outputDir);
			Directory.CreateDirectory(_tempDir);
			Directory.CreateDirectory(WorkDir);
		}

		public void Dispose()
		{
			GameFiles.Dispose();
			DeleteTemporaryDirectory();
		}

		private static bool IsInside(string path, string dir)
		{
			return $"{Path.TrimEndingDirectorySeparator(path)}\\".StartsWith($"{Path.TrimEndingDirectorySeparator(dir)}\\", StringComparison.OrdinalIgnoreCase);
		}

		private void DeleteTemporaryDirectory()
		{
			if (Directory.Exists(_tempDir))
			{
				Directory.Delete(_tempDir, true);
			}
		}

		public string GetSourcePath(string path)
		{
			return Path.GetFullPath(Path.Combine(_sourceDir, path));
		}

		public string GetTempPath(string path)
		{
			return Path.GetFullPath(Path.Combine(_tempDir, path));
		}

		public string GetWorkPath(string path)
		{
			return Path.GetFullPath(Path.Combine(WorkDir, path));
		}

		public string GetOutputPath(string path)
		{
			return Path.GetFullPath(Path.Combine(_outputDir, path));
		}

		public void Log(SetupMessageType type, string text)
		{
			_log(type, text);
		}
	}
}
