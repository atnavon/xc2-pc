namespace BuildSetup
{
	public abstract class SourceGenerator(SetupContext context, string name, string prefix) : SetupStep(context)
	{
		private const string PROJECT_DIR = "gf";

		private readonly Dictionary<string, string> _files = new(StringComparer.OrdinalIgnoreCase);

		public override SetupProgress Progress => new("Generating", 0, 0);

		protected abstract void Generate();

		protected void AddFile(string fileName, string text)
		{
			if (!fileName.StartsWith(prefix) || !_files.TryAdd(fileName, text))
			{
				throw new InvalidOperationException($"{fileName} can't be generated");
			}
		}

		protected override void Execute()
		{
			Generate();

			var dir = Context.GetSourcePath(PROJECT_DIR);
			var changedCount = 0;

			Directory.CreateDirectory(dir);

			foreach (var path in Directory.GetFiles(dir, $"{prefix}*"))
			{
				if (!_files.ContainsKey(Path.GetFileName(path)))
				{
					File.Delete(path);
					++changedCount;
				}
			}

			foreach (var (fileName, text) in _files)
			{
				var path = Path.Combine(dir, fileName);

				if (!File.Exists(path) || File.ReadAllText(path) != text)
				{
					File.WriteAllText(path, text);
					++changedCount;
				}
			}

			Context.Log(SetupMessageType.Info, $"Generated {name}: {_files.Count} files, {changedCount} changed");
		}
	}
}
