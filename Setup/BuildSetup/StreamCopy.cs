namespace BuildSetup
{
	public class StreamCopy(SetupContext context) : SetupStep(context)
	{
		public const string STREAM_DIR = "stream";

		private int _fileCount;
		private int _copiedFileCount;

		public override SetupProgress Progress => new("Copying", _copiedFileCount, _fileCount);

		protected override void Execute()
		{
			var files = Context.GameFiles.Find(dir: STREAM_DIR);

			_fileCount = files.Length;

			if (files.Length == 0)
			{
				throw new DirectoryNotFoundException("The game files have no stream directory");
			}

			foreach (var dir in files.Select(file => Path.GetDirectoryName(Context.GetOutputPath(file))!).Distinct(StringComparer.OrdinalIgnoreCase))
			{
				Directory.CreateDirectory(dir);
			}

			Parallel.ForEach(files, file =>
			{
				Context.GameFiles.Copy(file, Context.GetOutputPath(file));

				Interlocked.Increment(ref _copiedFileCount);
			});

			Context.Log(SetupMessageType.Info, $"Streaming files: {files.Length}");
		}
	}
}
