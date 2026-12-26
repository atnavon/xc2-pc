using System.IO.Compression;

namespace BuildSetup
{
	public class StreamlineInstall(SetupContext context) : ExternalInstall(context, "Streamline", "External/Streamline", VERSION)
	{
		private const string VERSION = "2.14.16";

		private static readonly DownloadFile _sdk = new($"https://github.com/NVIDIA-RTX/Streamline/releases/download/v{VERSION}/streamline-sdk-v{VERSION}.zip", "32041E51DB0CAB709A271B72A352281B690C2ABBD669A827809401A5DD23956B");

		private static readonly string[] _binaries =
		[
			"NvLowLatencyVk.dll",
			"nvngx_dlss.dll",
			"nvngx_dlssg.dll",
			"sl.common.dll",
			"sl.dlss.dll",
			"sl.dlss_g.dll",
			"sl.interposer.dll",
			"sl.pcl.dll",
			"sl.reflex.dll",
		];

		private static readonly string[] _unusedHeaders =
		[
			"sl_deepdvc.h",
			"sl_directsr.h",
			"sl_dlss_d.h",
			"sl_nis.h",
			"sl_nvperf.h",
		];

		protected override void Install(string outputDir)
		{
			var sdk = DownloadFile(_sdk);

			SetUnpacking();

			using var archive = new ZipArchive(new MemoryStream(sdk));

			foreach (var entry in archive.Entries)
			{
				if (GetOutputPath(entry) is not string outputPath)
				{
					continue;
				}

				var path = Path.Combine(outputDir, outputPath);

				Directory.CreateDirectory(Path.GetDirectoryName(path)!);
				entry.ExtractToFile(path);
			}

			CheckFiles(outputDir, [.. _binaries.SelectMany(name => (string[])[$"bin/Debug/{name}", $"bin/Release/{name}"]), "include/sl.h", "lib/sl.interposer.lib"]);
		}

		private static string? GetOutputPath(ZipArchiveEntry entry)
		{
			return entry.FullName[..^entry.Name.Length] switch
			{
				"include/" when entry.Name != "" && !_unusedHeaders.Contains(entry.Name) => $"include/{entry.Name}",
				"lib/x64/" when entry.Name == "sl.interposer.lib" => $"lib/{entry.Name}",
				"bin/x64/" when _binaries.Contains(entry.Name) => $"bin/Release/{entry.Name}",
				"bin/x64/development/" when _binaries.Contains(entry.Name) => $"bin/Debug/{entry.Name}",
				_ => null,
			};
		}
	}
}
