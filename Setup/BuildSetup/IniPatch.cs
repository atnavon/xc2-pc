using System.Text;

namespace BuildSetup
{
	public class IniPatch(SetupContext context) : SetupStep(context)
	{
		private const string INI_FILE = "monolib/shader/lib_nx.ini";

		private static readonly (string Name, string Value)[] _values =
		[
			("gpucount", "160"),
		];

		public override SetupProgress Progress => new("Patching", 0, 0);

		protected override void Execute()
		{
			var lines = Encoding.Latin1.GetString(Context.GameFiles.Read(INI_FILE)).Split('\n');

			foreach (var (name, value) in _values)
			{
				var index = Array.FindIndex(lines, line => line.Split('=')[0].Trim() == name);

				if (index == -1)
				{
					throw new InvalidDataException($"{INI_FILE} has no entry {name}");
				}

				lines[index] = $"{name}={value}{(lines[index].EndsWith('\r') ? "\r" : "")}";
			}

			var outputPath = Context.GetWorkPath(INI_FILE);

			Directory.CreateDirectory(Path.GetDirectoryName(outputPath)!);
			File.WriteAllBytes(outputPath, Encoding.Latin1.GetBytes(string.Join('\n', lines)));

			Context.Log(SetupMessageType.Info, $"Patched settings: {string.Join(", ", _values.Select(entry => $"{entry.Name}={entry.Value}"))}");
		}
	}
}
