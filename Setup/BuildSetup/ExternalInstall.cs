namespace BuildSetup
{
	public abstract class ExternalInstall(SetupContext context, string name, string dir, string version) : SetupStep(context)
	{
		private const string VERSION_FILE = "version.txt";

		private volatile SetupProgress _progress = new("Checking", 0, 0);

		public bool IsWanted { get; init; } = true;

		public override SetupProgress Progress => _progress;

		protected abstract void Install(string outputDir);

		protected override void Execute()
		{
			var outputDir = Context.GetSourcePath(dir);

			if (!IsWanted)
			{
				if (Directory.Exists(outputDir))
				{
					Directory.Delete(outputDir, true);
					Context.Log(SetupMessageType.Info, $"{name} was deleted");
				}

				return;
			}

			var tempDir = Context.GetTempPath(dir);
			var versionPath = Path.Combine(outputDir, VERSION_FILE);

			if (File.Exists(versionPath) && File.ReadAllText(versionPath) == version)
			{
				Context.Log(SetupMessageType.Info, $"{name} is already there: {version}");

				return;
			}

			Directory.CreateDirectory(tempDir);

			try
			{
				Install(tempDir);

				File.WriteAllText(Path.Combine(tempDir, VERSION_FILE), version);

				DeleteDirectory(outputDir);
				Directory.CreateDirectory(Path.GetDirectoryName(outputDir)!);
				Directory.Move(tempDir, outputDir);
			}
			finally
			{
				DeleteDirectory(tempDir);
			}

			Context.Log(SetupMessageType.Info, $"{name}: {version}");
		}

		protected byte[] DownloadFile(DownloadFile file)
		{
			return Download.Get(file, (size, totalSize) => _progress = new("Downloading", (int)(size >> 20), (int)(totalSize >> 20), "MB"));
		}

		protected void SetUnpacking()
		{
			_progress = new("Unpacking", 0, 0);
		}

		protected static void WriteFile(string path, byte[] data)
		{
			Directory.CreateDirectory(Path.GetDirectoryName(path)!);
			File.WriteAllBytes(path, data);
		}

		protected void CheckFiles(string outputDir, IEnumerable<string> paths)
		{
			foreach (var path in paths)
			{
				if (!File.Exists(Path.Combine(outputDir, path)))
				{
					throw new InvalidDataException($"The download of {name} has no {path}");
				}
			}
		}

		private static void DeleteDirectory(string path)
		{
			if (Directory.Exists(path))
			{
				Directory.Delete(path, true);
			}
		}
	}
}
