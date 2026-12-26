namespace BuildSetup
{
	public enum SetupMessageType
	{
		Info,
		Warning,
		Error,
	}

	public record SetupDirectories(string Repository, string Root, string? Switch2Root, string? Work, string UserShaderCache)
	{
		public string Source => Path.Combine(Repository, "Source");

		public string Game => Path.Combine(Repository, "Game");

		public string Temp => Path.Combine(Repository, "Temp", "Setup");
	}

	public sealed class SetupContext : IDisposable
	{
		private readonly string _sourceDir;
		private readonly string _outputDir;
		private readonly string _tempDir;
		private readonly Action<SetupMessageType, string> _log;

		public GameFiles GameFiles { get; }
		public GameFiles? Switch2Files { get; }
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
			var switch2Dir = directories.Switch2Root != null ? Path.GetFullPath(directories.Switch2Root) : null;

			_outputDir = Path.GetFullPath(directories.Game);
			_tempDir = Path.GetFullPath(directories.Temp);
			_log = log;

			WorkDir = Path.GetFullPath(directories.Work ?? GetTempPath("Work"));
			UserShaderCacheDir = directories.UserShaderCache;

			foreach (var sourceDir in new[] { rootDir, switch2Dir }.OfType<string>())
			{
				if (new[] { _outputDir, _tempDir, WorkDir }.Any(dir => IsInside(dir, sourceDir) || IsInside(sourceDir, dir)))
				{
					throw new ArgumentException($"{sourceDir} is the source, and can't be used for the output");
				}
			}

			GameFiles = new GameFiles(rootDir);
			Switch2Files = switch2Dir != null ? new GameFiles(switch2Dir) : null;

			if (GameFiles.FindVersion() != GameVersion.Switch)
			{
				throw new ArgumentException($"{rootDir} doesn't have the files of the Switch version");
			}

			if (Switch2Files != null && Switch2Files.FindVersion() != GameVersion.Switch2)
			{
				throw new ArgumentException($"{switch2Dir} doesn't have the files of the Switch 2 version");
			}

			DeleteTemporaryDirectory();
			Directory.CreateDirectory(_outputDir);
			Directory.CreateDirectory(_tempDir);
			Directory.CreateDirectory(WorkDir);
		}

		public void Dispose()
		{
			GameFiles.Dispose();
			Switch2Files?.Dispose();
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
