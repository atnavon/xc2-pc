namespace BuildSetup
{
	public class Switch2Movies(SetupContext context) : SetupStep(context)
	{
		private const string MOVIE_DIR = $"{StreamCopy.STREAM_DIR}/movie";
		private const string MOVIE_EXTENSION = ".webm";

		private int _fileCount;
		private int _copiedFileCount;

		public override SetupProgress Progress => new(Context.Switch2Files != null ? "Copying" : "Deleting", _copiedFileCount, _fileCount);

		protected override void Execute()
		{
			if (Context.Switch2Files is GameFiles switch2Files)
			{
				CopyMovies(switch2Files);
			}
			else
			{
				DeleteMovies();
			}
		}

		private void CopyMovies(GameFiles switch2Files)
		{
			var files = switch2Files.Find(MOVIE_EXTENSION, MOVIE_DIR);

			_fileCount = files.Length;

			if (files.Length == 0)
			{
				throw new DirectoryNotFoundException("The Switch 2 files have no movies");
			}

			Directory.CreateDirectory(Context.GetOutputPath(MOVIE_DIR));

			Parallel.ForEach(files, file =>
			{
				switch2Files.Copy(file, Context.GetOutputPath(file));

				Interlocked.Increment(ref _copiedFileCount);
			});

			Context.Log(SetupMessageType.Info, $"Switch 2 movies: {files.Length}");
		}

		private void DeleteMovies()
		{
			var outputDir = Context.GetOutputPath(MOVIE_DIR);

			if (!Directory.Exists(outputDir))
			{
				return;
			}

			foreach (var path in Directory.GetFiles(outputDir, $"*{MOVIE_EXTENSION}").Where(path => !Context.GameFiles.Exists($"{MOVIE_DIR}/{Path.GetFileName(path)}")))
			{
				File.Delete(path);
			}
		}
	}
}
