using System.Diagnostics;
using System.Text.RegularExpressions;

namespace BuildSetup
{
	public partial class GameBuild(SetupContext context) : SetupStep(context)
	{
		private const string SOLUTION_FILE = "XC2.slnx";
		private const int MAX_REPORTED_ERRORS = 20;

		private readonly Dictionary<string, int> _projectFileCounts = [];
		private readonly HashSet<string> _finishedProjects = [];
		private readonly HashSet<string> _errors = [];

		private string _msBuildPath = "";
		private int _fileCount;
		private int _compiledFileCount;
		private int _finishedFileCount;
		private volatile bool _isLinking;

		public override SetupProgress Progress => _isLinking ? new("Linking", 0, 0) : new("Building", Math.Min(Math.Max(_compiledFileCount, _finishedFileCount), _fileCount), _fileCount);

		[GeneratedRegex(@"<Project Path=""(?<Path>[^""]+\.vcxproj)""")]
		private static partial Regex ProjectRegex { get; }

		[GeneratedRegex(@"<ClCompile Include=")]
		private static partial Regex SourceFileRegex { get; }

		[GeneratedRegex(@"^\s+[^\\/:]+\.(cpp|c)$")]
		private static partial Regex CompiledFileRegex { get; }

		[GeneratedRegex(@"^\s*(?<Name>\S+\.vcxproj) -> ")]
		private static partial Regex FinishedProjectRegex { get; }

		[GeneratedRegex(@"^\s*(?<Text>.*\b(fatal )?error [A-Z]+\d+\s*:.*?)(\s\[[^\[\]]+\])?$")]
		private static partial Regex ErrorRegex { get; }

		protected override void CheckRequirements()
		{
			_msBuildPath = VisualStudio.FindMSBuild();
		}

		protected override void Execute()
		{
			var solutionPath = Context.GetSourcePath(SOLUTION_FILE);

			foreach (Match match in ProjectRegex.Matches(File.ReadAllText(solutionPath)))
			{
				var path = match.Groups["Path"].Value;

				_projectFileCounts.Add(Path.GetFileName(path), SourceFileRegex.Count(File.ReadAllText(Context.GetSourcePath(path))));
			}

			_fileCount = _projectFileCounts.Values.Sum();

			var startInfo = new ProcessStartInfo(_msBuildPath, [solutionPath, "-restore", "-target:Rebuild", "-maxCpuCount", "-nodeReuse:false", "-noLogo", "-verbosity:minimal", $"-property:Configuration=Release{Context.Version.GetName()}", "-property:Platform=x64"])
			{
				RedirectStandardOutput = true,
				UseShellExecute = false,
				CreateNoWindow = true,
			};

			foreach (var name in startInfo.Environment.Keys.Where(name => name.StartsWith("MSBuild", StringComparison.OrdinalIgnoreCase)).ToArray())
			{
				startInfo.Environment.Remove(name);
			}

			startInfo.Environment["VSLANG"] = "1033";

			using var process = Process.Start(startInfo)!;

			while (process.StandardOutput.ReadLine() is string line)
			{
				ReadOutput(line);
			}

			process.WaitForExit();

			if (_errors.Count > MAX_REPORTED_ERRORS)
			{
				ReportError($"There are {_errors.Count - MAX_REPORTED_ERRORS} more errors");
			}

			if (process.ExitCode != 0 && _errors.Count == 0)
			{
				throw new InvalidOperationException($"The game could not be built, MSBuild failed with code {process.ExitCode}");
			}

			if (process.ExitCode == 0)
			{
				Context.Log(SetupMessageType.Info, $"Built the game, compiled files: {_compiledFileCount}");
			}
		}

		private void ReadOutput(string line)
		{
			if (CompiledFileRegex.IsMatch(line))
			{
				_compiledFileCount++;
			}
			else if (FinishedProjectRegex.Match(line) is { Success: true } projectMatch)
			{
				var name = projectMatch.Groups["Name"].Value;

				if (_projectFileCounts.TryGetValue(name, out var fileCount) && _finishedProjects.Add(name))
				{
					_finishedFileCount += fileCount;
				}

				_isLinking = _finishedProjects.Count == _projectFileCounts.Count - 1;
			}
			else if (ErrorRegex.Match(line) is { Success: true } errorMatch && _errors.Add(errorMatch.Groups["Text"].Value) && _errors.Count <= MAX_REPORTED_ERRORS)
			{
				ReportError(errorMatch.Groups["Text"].Value);
			}
		}
	}
}
