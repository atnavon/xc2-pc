namespace BuildSetup
{
	public class MenuTextPatch(SetupContext context) : SetupStep(context)
	{
		private const string TEXT_DIR = "bdat";
		private const string TEXT_FILE_NAME = "common_ms.bdat";

		public override SetupProgress Progress => new("Patching", 0, 0);

		protected override void Execute()
		{
			var paths = Context.GameFiles.Find(TEXT_FILE_NAME, TEXT_DIR).Where(IsTextFile).Order(StringComparer.OrdinalIgnoreCase).ToArray();

			foreach (var path in paths)
			{
				var outputPath = Context.GetWorkPath(path);

				if (!MenuTextList.Languages.Contains(GetLanguage(path)))
				{
					Context.Log(SetupMessageType.Warning, $"{path} has no translation of the additional options, they will be in English");
				}

				Directory.CreateDirectory(Path.GetDirectoryName(outputPath)!);
				File.WriteAllBytes(outputPath, ReadPatched(Context.GameFiles, path));
			}

			Context.Log(SetupMessageType.Info, $"Patched menu texts: {string.Join(", ", paths)}");
		}

		public static byte[] ReadPatched(GameFiles gameFiles, string path)
		{
			var data = gameFiles.Read(path);

			if (!IsTextFile(path))
			{
				return data;
			}

			var language = GetLanguage(path);
			var rows = MenuTextList.Texts.Select(text => (text.Style, text.Get(language))).ToArray();

			var file = new BdatFile(data);

			if (file.HasSheet(MenuTextList.SHEET_NAME))
			{
				throw new InvalidDataException($"{path} already has the sheet {MenuTextList.SHEET_NAME}");
			}

			file.WriteTable(BdatTextSheet.Create(MenuTextList.SHEET_NAME, rows));

			return file.ToArray();
		}

		private static bool IsTextFile(string path)
		{
			return Path.GetFileName(path).Equals(TEXT_FILE_NAME, StringComparison.OrdinalIgnoreCase);
		}

		private static string GetLanguage(string path)
		{
			return Path.GetFileName(Path.GetDirectoryName(path)!).ToLowerInvariant();
		}
	}
}
