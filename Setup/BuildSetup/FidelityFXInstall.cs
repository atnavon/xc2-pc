namespace BuildSetup
{
	public class FidelityFXInstall(SetupContext context) : ExternalInstall(context, "FidelityFX", "External/FidelityFX", VERSION)
	{
		private const string VERSION = "2.4.0";
		private const string URL = $"https://raw.githubusercontent.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/v{VERSION}/Kits/FidelityFX";

		private static readonly (string Path, DownloadFile File)[] _files =
		[
			("include/FidelityFX/api/include/ffx_api.h", new($"{URL}/api/include/ffx_api.h", "4D9DCF243EF5EFBF03340A02F16B51A22053243A22E8A9A0B3CE91C26982B4BF")),
			("include/FidelityFX/api/include/ffx_api.hpp", new($"{URL}/api/include/ffx_api.hpp", "AF441486342ABFEB189C5672F3216A28446B582AD314EC4E754B81E20BB8A840")),
			("include/FidelityFX/api/include/ffx_api_types.h", new($"{URL}/api/include/ffx_api_types.h", "53F07C113A9BA493F297656E4481B6539AED0AFC9F3CC8DA682AA477D270C46C")),
			("include/FidelityFX/api/include/vk/ffx_api_vk.h", new($"{URL}/api/include/vk/ffx_api_vk.h", "09AC1855BC4C2F711243D6982909385072CA3F8D30DB44D1A82EE5BD637832AD")),
			("include/FidelityFX/api/include/vk/ffx_api_vk.hpp", new($"{URL}/api/include/vk/ffx_api_vk.hpp", "7757C3FFA6B1E189BCA5EEC3B8C93AA8F802386642648A0DFEB8C2C52502E5BA")),
			("include/FidelityFX/framegeneration/include/ffx_framegeneration.h", new($"{URL}/framegeneration/include/ffx_framegeneration.h", "BC78A18AA95F5157B4699B0602700592B624788C5BC55D1762CB46A1B6557CA1")),
			("include/FidelityFX/framegeneration/include/ffx_framegeneration.hpp", new($"{URL}/framegeneration/include/ffx_framegeneration.hpp", "43854713E6E95F28A1DAB783C20879F3C6CC465281EF8AD1C1A55D81C91A4A8D")),
			("include/FidelityFX/framegeneration/include/ffx_framegeneration_api_types.h", new($"{URL}/framegeneration/include/ffx_framegeneration_api_types.h", "396596AF3DF63310674E8036ABD2AD0FCD061E61334E7A2C76653A2BE3C686B4")),
			("include/FidelityFX/framegeneration/include/vk/ffx_api_framegeneration_vk.h", new($"{URL}/framegeneration/include/vk/ffx_api_framegeneration_vk.h", "321D3138005757759D9EE05281D3DCD4CC2C3608BC1D524F9B1D0A6DADD49F61")),
			("include/FidelityFX/framegeneration/include/vk/ffx_api_framegeneration_vk.hpp", new($"{URL}/framegeneration/include/vk/ffx_api_framegeneration_vk.hpp", "418B481F9128ED79205C602B0BB6804B3F495258D82A5B887D36DB5C04BF7239")),
			("include/FidelityFX/upscalers/include/ffx_upscale.h", new($"{URL}/upscalers/include/ffx_upscale.h", "13091E7FE5FD9C82B1FB7C044B9F08F664D9653F599D2EA500738709236FCA4D")),
			("include/FidelityFX/upscalers/include/ffx_upscale.hpp", new($"{URL}/upscalers/include/ffx_upscale.hpp", "52066379FD629080ED5C9A2821627CD7A3B972E6592565C7F3FA54A95404BAC0")),
			("bin/amd_fidelityfx_framegeneration_vk.dll", new($"{URL}/signedbin/amd_fidelityfx_framegeneration_vk.dll", "D002DABFF8C5E71EAA715FC99438CD4DC81230262A7897B16BC402EFEC3498B4")),
			("bin/amd_fidelityfx_loader_vk.dll", new($"{URL}/signedbin/amd_fidelityfx_loader_vk.dll", "38A56A01FB3565C0757D9F5C1E4E69DE4B65E5F2E5769B323B200DC1F142BAB9")),
			("bin/amd_fidelityfx_upscaler_vk.dll", new($"{URL}/signedbin/amd_fidelityfx_upscaler_vk.dll", "4A7E895AF6E0B615D40A84D59EB8C2B1054AD91CDD0C739567940270D51BDAB7")),
			("lib/amd_fidelityfx_loader_vk.lib", new($"{URL}/signedbin/amd_fidelityfx_loader_vk.lib", "7F0B0186C7C207779BEE56F44EE6A7881B9C6EBB32038A95E8B960CCCE9B3689")),
		];

		protected override void Install(string outputDir)
		{
			foreach (var (path, file) in _files)
			{
				WriteFile(Path.Combine(outputDir, path), DownloadFile(file));
			}
		}
	}
}
