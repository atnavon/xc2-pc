using System.Diagnostics;
using System.Text;

namespace BuildSetup
{
	internal static class VisualStudio
	{
		private const string TOOLSET = "v145";
		private const string COMPILER_COMPONENT = "Microsoft.VisualStudio.Component.VC.Tools.x86.x64";
		private const int MIN_DOTNET_VERSION = 9;

		public static string FindMSBuild()
		{
			var msBuildPath = FindInstallations().Where(HasToolset).Select(dir => Path.Combine(dir, "MSBuild/Current/Bin/amd64/MSBuild.exe")).FirstOrDefault(File.Exists)
				?? throw new FileNotFoundException("Visual Studio 2026 with C++ is needed to build the game. Install it, or only its Build Tools, with the workload \"Desktop development with C++\" from https://visualstudio.microsoft.com/downloads/ and start the setup again");

			if (!HasDotnetSdk())
			{
				throw new FileNotFoundException($"The .NET SDK {MIN_DOTNET_VERSION} or newer is needed to build the game. Install it from https://dotnet.microsoft.com/download and start the setup again");
			}

			return msBuildPath;
		}

		private static string GetProgramFilesPath(Environment.SpecialFolder folder, string path)
		{
			return Path.Combine(Environment.GetFolderPath(folder), path);
		}

		private static string[] FindInstallations()
		{
			var finderPath = GetProgramFilesPath(Environment.SpecialFolder.ProgramFilesX86, "Microsoft Visual Studio/Installer/vswhere.exe");

			if (!File.Exists(finderPath))
			{
				return [];
			}

			using var process = Process.Start(new ProcessStartInfo(finderPath, ["-products", "*", "-prerelease", "-sort", "-requires", COMPILER_COMPONENT, "-property", "installationPath", "-utf8"])
			{
				RedirectStandardOutput = true,
				StandardOutputEncoding = Encoding.UTF8,
				UseShellExecute = false,
				CreateNoWindow = true,
			})!;

			var output = process.StandardOutput.ReadToEnd();

			process.WaitForExit();

			return output.Split('\n', StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);
		}

		private static bool HasToolset(string dir)
		{
			var versionsDir = Path.Combine(dir, "MSBuild/Microsoft/VC");

			return Directory.Exists(versionsDir) && Directory.GetDirectories(versionsDir).Any(versionDir => Directory.Exists(Path.Combine(versionDir, "Platforms/x64/PlatformToolsets", TOOLSET)));
		}

		private static bool HasDotnetSdk()
		{
			var sdksDir = GetProgramFilesPath(Environment.SpecialFolder.ProgramFiles, "dotnet/sdk");

			return Directory.Exists(sdksDir) && Directory.GetDirectories(sdksDir).Any(dir => int.TryParse(Path.GetFileName(dir).Split('.')[0], out var version) && version >= MIN_DOTNET_VERSION);
		}
	}
}
