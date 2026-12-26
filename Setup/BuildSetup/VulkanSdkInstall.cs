namespace BuildSetup
{
	public class VulkanSdkInstall(SetupContext context) : ExternalInstall(context, "Vulkan", VulkanSdk.DIR, VERSION)
	{
		private const string SDK_VERSION = "1.4.363.1";
		private const string TAG_VERSION = "vulkan-sdk-1.4.363.0";
		private const string VMA_VERSION = "v3.4.0";
		private const string VERSION = $"SDK {SDK_VERSION}, volk {TAG_VERSION}, VMA {VMA_VERSION}";

		private const string VOLK_URL = $"https://raw.githubusercontent.com/zeux/volk/{TAG_VERSION}";
		private const string VMA_URL = $"https://raw.githubusercontent.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator/{VMA_VERSION}";

		private static readonly DownloadFile _sdk = new($"https://sdk.lunarg.com/sdk/download/{SDK_VERSION}/windows/vulkansdk-windows-X64-{SDK_VERSION}.exe", "C02932BD9A968B22D404536108ADAACAC908C081CD6B0113F5BFEFC523DD0A6A");

		private static readonly (string Path, DownloadFile File)[] _files =
		[
			("include/Volk/volk.c", new($"{VOLK_URL}/volk.c", "64159146B843E1B3D9F5DC14035B2716E16868B9E5EC4D7AEF8F57F6B674A875")),
			("include/Volk/volk.h", new($"{VOLK_URL}/volk.h", "458079EB76BA20EC5CB97BB696E82E94C6662B67DBBC5150CB13E691AEAB7E06")),
			("include/vma/vk_mem_alloc.h", new($"{VMA_URL}/include/vk_mem_alloc.h", "8487B7995AD3B263EB73BC5B9A77D71AA69B6BEF5D58A715C02D2663AFD81F1A")),
		];

		protected override void Install(string outputDir)
		{
			var sdk = DownloadFile(_sdk);

			SetUnpacking();

			InstallerArchive.Extract(sdk, path => GetOutputPath(path) is string outputPath ? Path.Combine(outputDir, outputPath) : null);

			foreach (var (path, file) in _files)
			{
				WriteFile(Path.Combine(outputDir, path), DownloadFile(file));
			}

			CheckFiles(outputDir, ["include/vulkan/vulkan_core.h", "include/vk_video/vulkan_video_codecs_common.h", $"bin/{VulkanSdk.OPTIMIZER_NAME}", $"bin/{VulkanSdk.COMPILER_NAME}"]);
		}

		private static string? GetOutputPath(string path)
		{
			if (path.StartsWith("Include/vulkan/", StringComparison.OrdinalIgnoreCase) || path.StartsWith("Include/vk_video/", StringComparison.OrdinalIgnoreCase))
			{
				return $"include/{path["Include/".Length..]}";
			}

			return path.ToLowerInvariant() switch
			{
				"bin/spirv-opt.exe" => $"bin/{VulkanSdk.OPTIMIZER_NAME}",
				"bin/glslangvalidator.exe" => $"bin/{VulkanSdk.COMPILER_NAME}",
				_ => null,
			};
		}
	}
}
