using System.Text;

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

			var version = Context.Version.GetName();
			var changedCount = UpdateFiles(GetDirectory(version), _files);

			UpdateFiles(Context.GetSourcePath(PROJECT_DIR), CreateIncludeFiles());

			Context.Log(SetupMessageType.Info, $"Generated {name} for {version}: {_files.Count} files, {changedCount} changed");
		}

		private string GetDirectory(string version)
		{
			return Context.GetSourcePath(Path.Combine(PROJECT_DIR, version));
		}

		private Dictionary<string, string> CreateIncludeFiles()
		{
			var switchFiles = FindFiles(GameVersion.Switch);
			var switch2Files = FindFiles(GameVersion.Switch2);

			return switchFiles.Union(switch2Files, StringComparer.OrdinalIgnoreCase).ToDictionary(fileName => fileName, fileName =>
			{
				var text = new StringBuilder();

				if (Path.GetExtension(fileName) == ".h")
				{
					text.AppendLine("#pragma once");
					text.AppendLine();
				}

				text.AppendLine("#ifdef SWITCH2_EDITION");
				AppendInclude(text, GameVersion.Switch2, switch2Files, fileName);
				text.AppendLine("#else");
				AppendInclude(text, GameVersion.Switch, switchFiles, fileName);
				text.AppendLine("#endif");

				return text.ToString();
			}, StringComparer.OrdinalIgnoreCase);
		}

		private HashSet<string> FindFiles(GameVersion version)
		{
			var dir = GetDirectory(version.GetName());

			return Directory.Exists(dir) ? Directory.GetFiles(dir, $"{prefix}*").Select(path => Path.GetFileName(path)).ToHashSet(StringComparer.OrdinalIgnoreCase) : [];
		}

		private static void AppendInclude(StringBuilder text, GameVersion version, HashSet<string> files, string fileName)
		{
			if (files.Count == 0)
			{
				text.AppendLine($"#error The setup has to be run with the game files of {version.GetName()} first");
			}
			else if (files.Contains(fileName))
			{
				text.AppendLine($"#include \"{version.GetName()}/{fileName}\"");
			}
		}

		private int UpdateFiles(string dir, Dictionary<string, string> files)
		{
			var changedCount = 0;

			Directory.CreateDirectory(dir);

			foreach (var path in Directory.GetFiles(dir, $"{prefix}*"))
			{
				if (!files.ContainsKey(Path.GetFileName(path)))
				{
					File.Delete(path);
					++changedCount;
				}
			}

			foreach (var (fileName, text) in files)
			{
				var path = Path.Combine(dir, fileName);

				if (!File.Exists(path) || File.ReadAllText(path) != text)
				{
					File.WriteAllText(path, text);
					++changedCount;
				}
			}

			return changedCount;
		}
	}
}
