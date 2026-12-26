#include "DrIniManager.h"

#include "DrFilterLutManager.h"
#include "DrManager.h"
#include "File.h"
#include "Scene.h"
#include "SceneObjCamera.h"
#include "WorkUtil.h"

#include "grlib/Texture.h"

static constexpr const char* IniTable[] =
{
	"tonemap",
	"ssao",
	"bloom",
	"AntiAliasing",
	"tmaa",
	"ColReduction",
	"godray",
	"dof",
	"lensFlare",
	"lut",
	"luttex1",
	"luttex2",
	"lutnum",
	"cube",
	"tonemax",
	"tonemin",
	"tonescale",
	"toneHistogramLow",
	"toneHistogramHigh",
	"toneUpSpeed",
	"toneDownSpeed",
	"toneBlmmax",
	"toneBlmmin",
	"toneBlmmul",
	"godray_inival",
	"godray_decay",
	"godray_scale",
	"blm_border_sub",
	"blm_border_mul",
	"blm_border_sub2",
	"blm_border_mul2",
	"blm_border_max",
	"blm_str1",
	"blm_str2",
	"blm_str3",
	"blm_gauss1",
	"blm_gauss2",
	"blm_gauss3",
	"blm_deviation1",
	"blm_deviation2",
	"blm_deviation3",
	"blm_deviation4",
	"blm_deviation5",
	"blm_weight1",
	"blm_weight2",
	"blm_weight3",
	"blm_weight4",
	"blm_weight5",
	"blm_saturation1",
	"blm_saturation2",
	"blm_saturation3",
	"blm_saturation4",
	"blm_saturation5",
	"blm_emissive_str",
	"blm_tone_scale",
	"blm_emissive_max",
	"blm_emissive_min",
	"lens_max",
	"lens_rot",
	"lens_sub",
	"lens_mul",
	"lens_weight",
	"lens_decay",
	"lens_str",
	"lens_paMax",
	"lens_UVDecay",
	"AA_Sharpness",
	"AA_Range",
	"AA_Threshold",
	"AA_ThresholdMin",
	"red_sclX",
	"red_sclY",
	"red_hdsclX",
	"red_hdsclY",
	"red_Auto",
	"red_AtMaxX",
	"red_AtMaxY",
	"red_AtMinX",
	"red_AtMinY",
	"red_AtRate",
	"ao_blurScale",
	"blur",
	"blurStr",
	"blurAlpha",
	"blurSub",
	"blurBlurRange",
	"shadowStr",
	"shadowHalf",
	"shadowColor",
	"simShwStr",
	"simShwIn",
	"simShwMin",
	"sRGBMode",
	"gamma",
	"ao_av_CenterWeight",
	"ao_av_MaxDistance",
	"ao_av_MaxRadius",
	"ao_av_FadeOutStart",
	"ao_av_FadeOutDistance",
	"ao_av_BlurFallOff",
	"ao_av_BlurScale",
	"ao_av_Shwstr",
	"cam_far",
	"cam_near",
	"avmp01",
	"avmp02",
	"avmp03",
	"avmp04",
	"avmp05",
	"avmp06",
	"avmp07",
	"avmp08",
	"avmp09",
	"avmp10",
	"avmp11",
	"avmp12",
	"avmp13",
	"avmp14",
	"avmp15",
	"avmp16",
	"cloud_h_min",
	"cloud_h_max",
	"cloud_color",
	"toonDirType",
	"toonDirBackBright",
	"toonDirElevation",
	"toonDirInOutMin",
	"toonDirPntSptRatio",
	"toonDirLightScaleOn",
	"toonDirLightScaleVal",
	"toonIBLScaleVal",
	"toonShadowAlpha",
	"toonCharShadowAlpha",
	"toonCharShadowMin",
	"toonOutlineWidth",
	"toonOutlineMaxWidthPixelCoverage",
	"toonOutlineDispOffPixelCoverage",
	"toonAmbientType",
	"toonRimDirAngleX",
	"toonRimDirAngleY",
	"rim_color",
	"rim_intensity",
	"iblDirectLightIntensity",
	"iblSkyIntensity",
	"iblBlendBetweenFrame",
	"skyToneDirLightIntensity",
	"skyToneAmbientIntensity",
	"tssao",
	"tssaoRadius",
	"tssaoIntensityMul",
	"tssaoIntensityPow",
	"tssaoOutputAO",
	"tssaoPostBlurSharpness",
	"tssaoLuminanceCorrection",
	"tssaoWeakenRatio",
	"ssr",
	"ssrIntensity",
	"ssrGroundness",
	"ssrFadeSec",
	"shadowCloud",
	"shadowCloudStr",
	"shadowCloudSize",
	"shadowCloudScrollDir",
	"shadowCloudScrollSpeed",
	"shadowRaytrace",
	"shadowRaytracePitch",
	"shadowRaytraceDistance",
	"tmaaSharpness",
	"tmaaBlendDefault",
	"tmaaBlendPBR",
	"tmaaBlendMPF",
	"tmaaBlendToon",
	"tmaaSharpness_0",
	"tmaaSharpness_1",
	"tmaaSharpness_2",
	"tmaaSharpness_3",
	"tmaaSharpness_4",
	"tmaaSharpness_5",
	"tmaaSharpness_Hnd_0",
	"tmaaSharpness_Hnd_1",
	"tmaaSharpness_Hnd_2",
	"tmaaSharpness_Hnd_3",
	"tmaaSharpness_Hnd_4",
	"tmaaSharpness_Hnd_5",
	"tmaaNewUpScale",
	"aoskip",
	"gpucount",
	"shwCharParm",
	"shwHalfLamParm",
	"wetMaxShiness",
	"wetDarkness",
	"wetShinessScale",
	"wetToInsideFrame",
	"wetToOutsideFrame",
	"TransReduction",
	"trans_red_sclX",
	"trans_red_sclY",
	"blur2",
	"blur2Str",
	"blur2Sub",
	"blur2ObjScale",
	"blur2CameraScale",
	"blur2BlurRange",
	"blur2PixelRange",
	"blur2HLV",
	"leafSpecColMinShiness",
	"leafSpecColMaxShiness",
	"leafSpecColRatio",
};

enum IniFileKey : uint32
{
	IniFileKey_tonemap,
	IniFileKey_ssao,
	IniFileKey_bloom,
	IniFileKey_AntiAliasing,
	IniFileKey_tmaa,
	IniFileKey_ColReduction,
	IniFileKey_godray,
	IniFileKey_dof,
	IniFileKey_lensFlare,
	IniFileKey_lut,
	IniFileKey_luttex1,
	IniFileKey_luttex2,
	IniFileKey_lutnum,
	IniFileKey_cube,
	IniFileKey_tonemax,
	IniFileKey_tonemin,
	IniFileKey_tonescale,
	IniFileKey_toneHistogramLow,
	IniFileKey_toneHistogramHigh,
	IniFileKey_toneUpSpeed,
	IniFileKey_toneDownSpeed,
	IniFileKey_toneBlmmax,
	IniFileKey_toneBlmmin,
	IniFileKey_toneBlmmul,
	IniFileKey_godray_inival,
	IniFileKey_godray_decay,
	IniFileKey_godray_scale,
	IniFileKey_blm_border_sub,
	IniFileKey_blm_border_mul,
	IniFileKey_blm_border_sub2,
	IniFileKey_blm_border_mul2,
	IniFileKey_blm_border_max,
	IniFileKey_blm_str1,
	IniFileKey_blm_str2,
	IniFileKey_blm_str3,
	IniFileKey_blm_gauss1,
	IniFileKey_blm_gauss2,
	IniFileKey_blm_gauss3,
	IniFileKey_blm_deviation1,
	IniFileKey_blm_deviation2,
	IniFileKey_blm_deviation3,
	IniFileKey_blm_deviation4,
	IniFileKey_blm_deviation5,
	IniFileKey_blm_weight1,
	IniFileKey_blm_weight2,
	IniFileKey_blm_weight3,
	IniFileKey_blm_weight4,
	IniFileKey_blm_weight5,
	IniFileKey_blm_saturation1,
	IniFileKey_blm_saturation2,
	IniFileKey_blm_saturation3,
	IniFileKey_blm_saturation4,
	IniFileKey_blm_saturation5,
	IniFileKey_blm_emissive_str,
	IniFileKey_blm_tone_scale,
	IniFileKey_blm_emissive_max,
	IniFileKey_blm_emissive_min,
	IniFileKey_lens_max,
	IniFileKey_lens_rot,
	IniFileKey_lens_sub,
	IniFileKey_lens_mul,
	IniFileKey_lens_weight,
	IniFileKey_lens_decay,
	IniFileKey_lens_str,
	IniFileKey_lens_paMax,
	IniFileKey_lens_UVDecay,
	IniFileKey_AA_Sharpness,
	IniFileKey_AA_Range,
	IniFileKey_AA_Threshold,
	IniFileKey_AA_ThresholdMin,
	IniFileKey_red_sclX,
	IniFileKey_red_sclY,
	IniFileKey_red_hdsclX,
	IniFileKey_red_hdsclY,
	IniFileKey_red_Auto,
	IniFileKey_red_AtMaxX,
	IniFileKey_red_AtMaxY,
	IniFileKey_red_AtMinX,
	IniFileKey_red_AtMinY,
	IniFileKey_red_AtRate,
	IniFileKey_ao_blurScale,
	IniFileKey_blur,
	IniFileKey_blurStr,
	IniFileKey_blurAlpha,
	IniFileKey_blurSub,
	IniFileKey_blurBlurRange,
	IniFileKey_shadowStr,
	IniFileKey_shadowHalf,
	IniFileKey_shadowColor,
	IniFileKey_simShwStr,
	IniFileKey_simShwIn,
	IniFileKey_simShwMin,
	IniFileKey_sRGBMode,
	IniFileKey_gamma,
	IniFileKey_ao_av_CenterWeight,
	IniFileKey_ao_av_MaxDistance,
	IniFileKey_ao_av_MaxRadius,
	IniFileKey_ao_av_FadeOutStart,
	IniFileKey_ao_av_FadeOutDistance,
	IniFileKey_ao_av_BlurFallOff,
	IniFileKey_ao_av_BlurScale,
	IniFileKey_ao_av_Shwstr,
	IniFileKey_cam_far,
	IniFileKey_cam_near,
	IniFileKey_avmp01,
	IniFileKey_avmp02,
	IniFileKey_avmp03,
	IniFileKey_avmp04,
	IniFileKey_avmp05,
	IniFileKey_avmp06,
	IniFileKey_avmp07,
	IniFileKey_avmp08,
	IniFileKey_avmp09,
	IniFileKey_avmp10,
	IniFileKey_avmp11,
	IniFileKey_avmp12,
	IniFileKey_avmp13,
	IniFileKey_avmp14,
	IniFileKey_avmp15,
	IniFileKey_avmp16,
	IniFileKey_cloud_h_min,
	IniFileKey_cloud_h_max,
	IniFileKey_cloud_color,
	IniFileKey_toonDirType,
	IniFileKey_toonDirBackBright,
	IniFileKey_toonDirElevation,
	IniFileKey_toonDirInOutMin,
	IniFileKey_toonDirPntSptRatio,
	IniFileKey_toonDirLightScaleOn,
	IniFileKey_toonDirLightScaleVal,
	IniFileKey_toonIBLScaleVal,
	IniFileKey_toonShadowAlpha,
	IniFileKey_toonCharShadowAlpha,
	IniFileKey_toonCharShadowMin,
	IniFileKey_toonOutlineWidth,
	IniFileKey_toonOutlineMaxWidthPixelCoverage,
	IniFileKey_toonOutlineDispOffPixelCoverage,
	IniFileKey_toonAmbientType,
	IniFileKey_toonRimDirAngleX,
	IniFileKey_toonRimDirAngleY,
	IniFileKey_rim_color,
	IniFileKey_rim_intensity,
	IniFileKey_iblDirectLightIntensity,
	IniFileKey_iblSkyIntensity,
	IniFileKey_iblBlendBetweenFrame,
	IniFileKey_skyToneDirLightIntensity,
	IniFileKey_skyToneAmbientIntensity,
	IniFileKey_tssao,
	IniFileKey_tssaoRadius,
	IniFileKey_tssaoIntensityMul,
	IniFileKey_tssaoIntensityPow,
	IniFileKey_tssaoOutputAO,
	IniFileKey_tssaoPostBlurSharpness,
	IniFileKey_tssaoLuminanceCorrection,
	IniFileKey_tssaoWeakenRatio,
	IniFileKey_ssr,
	IniFileKey_ssrIntensity,
	IniFileKey_ssrGroundness,
	IniFileKey_ssrFadeSec,
	IniFileKey_shadowCloud,
	IniFileKey_shadowCloudStr,
	IniFileKey_shadowCloudSize,
	IniFileKey_shadowCloudScrollDir,
	IniFileKey_shadowCloudScrollSpeed,
	IniFileKey_shadowRaytrace,
	IniFileKey_shadowRaytracePitch,
	IniFileKey_shadowRaytraceDistance,
	IniFileKey_tmaaSharpness,
	IniFileKey_tmaaBlendDefault,
	IniFileKey_tmaaBlendPBR,
	IniFileKey_tmaaBlendMPF,
	IniFileKey_tmaaBlendToon,
	IniFileKey_tmaaSharpness_0,
	IniFileKey_tmaaSharpness_1,
	IniFileKey_tmaaSharpness_2,
	IniFileKey_tmaaSharpness_3,
	IniFileKey_tmaaSharpness_4,
	IniFileKey_tmaaSharpness_5,
	IniFileKey_tmaaSharpness_Hnd_0,
	IniFileKey_tmaaSharpness_Hnd_1,
	IniFileKey_tmaaSharpness_Hnd_2,
	IniFileKey_tmaaSharpness_Hnd_3,
	IniFileKey_tmaaSharpness_Hnd_4,
	IniFileKey_tmaaSharpness_Hnd_5,
	IniFileKey_tmaaNewUpScale,
	IniFileKey_aoskip,
	IniFileKey_gpucount,
	IniFileKey_shwCharParm,
	IniFileKey_shwHalfLamParm,
	IniFileKey_wetMaxShiness,
	IniFileKey_wetDarkness,
	IniFileKey_wetShinessScale,
	IniFileKey_wetToInsideFrame,
	IniFileKey_wetToOutsideFrame,
	IniFileKey_TransReduction,
	IniFileKey_trans_red_sclX,
	IniFileKey_trans_red_sclY,
	IniFileKey_blur2,
	IniFileKey_blur2Str,
	IniFileKey_blur2Sub,
	IniFileKey_blur2ObjScale,
	IniFileKey_blur2CameraScale,
	IniFileKey_blur2BlurRange,
	IniFileKey_blur2PixelRange,
	IniFileKey_blur2HLV,
	IniFileKey_leafSpecColMinShiness,
	IniFileKey_leafSpecColMaxShiness,
	IniFileKey_leafSpecColRatio,
	IniFileKey_COUNT,
};

static_assert(mm::CountOf(IniTable) == IniFileKey_COUNT);

ml::DrIniManager::DrIniManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;
}

ml::DrIniManager::~DrIniManager()
{
	mm::Release(CameraLightFile);
	mm::Release(FilterLutFile);
	mm::Release(GlassBreakFile);
	mm::Delete(DrawManager->GetDataMem(), WetnessData);
}

void ml::DrIniManager::Initialize()
{
	ReadIniFile();

	ReadTextureFile(AmbientBRDFTexture, "ambientbrdf");
	ReadTextureFile(IBLEnvTexture, "dummy_cube");
	ReadTextureFile(OrientationTexture, "orientation");
	ReadTextureFile(ToonLightGradTexture, "toon_grad");
	ReadTextureFile(ToonDarkGradTexture, "toon_grad_night");
	ReadTextureFile(ToonRimTexture, "toon_rim");
	ReadTextureFile(RainTexture, "rain_drop");
	ReadTextureFile(RainDepthTexture, "rain_drop_depth");

	for (uint32 i = 0; i < DITHER_TEXTURE_COUNT; ++i)
	{
		ReadTextureFile(DitherTextures[i], mm::Str16::Format("dither%d", i + 1));
	}

	for (uint32 i = 0; i < FLAG_WAVE_TEXTURE_COUNT; ++i)
	{
		ReadTextureFile(FlagWaveTextures[i], mm::Str16::Format("flag_wave_%d", i));
	}

	for (uint32 i = 0; i < VOLUME_TEXTURE_COUNT; ++i)
	{
		ReadTextureFile(VolumeTextures[i], mm::Str16::Format("volume%d", i));
	}

	ReadCameraLight();
	ReadGlassBreak();
	ReadWetnessData();
	ReadFilterLut();
}

bool ParseBool(const mm::Str32& Str)
{
	return Str.Equals("on");
}

int32 ParseInt(const mm::Str32& Str)
{
	return mm::String::ToInt(Str);
}

float ParseFloat(const mm::Str32& Str)
{
	return mm::String::ToFloat(Str);
}

mm::Col3 ParseColor(const mm::Str32& Str)
{
	mm::Str16 Buffers[3];
	uint32 BufferIndex = 0;

	for (uint32 i = 0; i < Str.GetLength(); ++i)
	{
		char Char = Str[i];

		if (Char == ',')
		{
			BufferIndex++;
		}
		else
		{
			Buffers[BufferIndex].Append(Char);
		}
	}

	return mm::Col3(ParseFloat(Buffers[0]), ParseFloat(Buffers[1]), ParseFloat(Buffers[2]));
}

void ml::DrIniManager::ReadIniFile()
{
	ml::File* IniFile = mm::New<ml::File>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()), ml::WorkUtil::GetWorkMem());

	IniFile->ReadSync(DrawManager->GetDataMem(), "/monolib/shader/lib_nx.ini");

	float CamNear = -1.0f;
	float CamFar = -1.0f;

	uint32 IniDataSize = IniFile->GetSize();
	const char* IniData = mm::Cast<char>(IniFile->GetData());
	mm::Str128 Key;
	mm::Str128 Value;
	bool bValue = false;

	for (uint32 i = 0; i < IniDataSize; ++i)
	{
		char Char = IniData[i];

		if (mm::OneOf(Char, '\n', '\r'))
		{
			if (bValue)
			{
				uint32 Index = NO_INDEX;

				for (int32 j = 0; j < IniFileKey_COUNT; ++j)
				{
					if (Key.Equals(IniTable[j]))
					{
						Index = j;

						break;
					}
				}

				switch (IniFileKey(Index))
				{
					case IniFileKey_tonemap:
					{
						DefaultPostParams.bTonemap = ParseBool(Value);

						break;
					}
					case IniFileKey_bloom:
					{
						DefaultPostParams.bBloom = ParseBool(Value);

						break;
					}
					case IniFileKey_tmaa:
					{
						DefaultPostParams.bTMAA = ParseBool(Value);

						break;
					}
					case IniFileKey_godray:
					{
						DefaultPostParams.bGodRay = ParseBool(Value);

						break;
					}
					case IniFileKey_lut:
					{
						DefaultPostParams.bColorFilter = ParseBool(Value);

						break;
					}
					case IniFileKey_tonemax:
					{
						DefaultPostParams.TonemapStrengthMax = ParseFloat(Value);

						break;
					}
					case IniFileKey_tonemin:
					{
						DefaultPostParams.TonemapStrengthMin = ParseFloat(Value);

						break;
					}
					case IniFileKey_tonescale:
					{
						DefaultPostParams.TonemapScale = ParseFloat(Value);

						break;
					}
					case IniFileKey_toneHistogramLow:
					{
						DefaultPostParams.TonemapHistogramLow = ParseFloat(Value);

						break;
					}
					case IniFileKey_toneHistogramHigh:
					{
						DefaultPostParams.TonemapHistogramHigh = ParseFloat(Value);

						break;
					}
					case IniFileKey_toneUpSpeed:
					{
						DefaultPostParams.TonemapRiseSpeed = ParseFloat(Value);

						break;
					}
					case IniFileKey_toneDownSpeed:
					{
						DefaultPostParams.TonemapFallSpeed = ParseFloat(Value);

						break;
					}
					case IniFileKey_toneBlmmax:
					{
						DefaultPostParams.TonemapBloomStrengthMax = ParseFloat(Value);

						break;
					}
					case IniFileKey_toneBlmmin:
					{
						DefaultPostParams.TonemapBloomStrengthMin = ParseFloat(Value);

						break;
					}
					case IniFileKey_toneBlmmul:
					{
						DefaultPostParams.TonemapBloomScale = ParseFloat(Value);

						break;
					}
					case IniFileKey_godray_inival:
					{
						DefaultPostParams.GodRayWeight = ParseFloat(Value);

						break;
					}
					case IniFileKey_godray_decay:
					{
						DefaultPostParams.GodRayDecay = ParseFloat(Value);

						break;
					}
					case IniFileKey_godray_scale:
					{
						DefaultPostParams.GodRayStrength = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_border_sub:
					{
						DefaultPostParams.BloomBorderThreshold = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_border_mul:
					{
						DefaultPostParams.BloomBorderStrength = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_border_sub2:
					{
						DefaultPostParams.BloomBorderThreshold2 = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_border_mul2:
					{
						DefaultPostParams.BloomBorderStrength2 = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_str1:
					{
						DefaultPostParams.BloomBlurStrength[0] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_str2:
					{
						DefaultPostParams.BloomBlurStrength[1] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_str3:
					{
						DefaultPostParams.BloomBlurStrength[2] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_gauss1:
					{
						DefaultPostParams.BloomBlurOffset[0] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_gauss2:
					{
						DefaultPostParams.BloomBlurOffset[1] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_gauss3:
					{
						DefaultPostParams.BloomBlurOffset[2] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_deviation1:
					{
						DefaultPostParams.BloomBlurDeviation[0] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_deviation2:
					{
						DefaultPostParams.BloomBlurDeviation[1] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_deviation3:
					{
						DefaultPostParams.BloomBlurDeviation[2] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_deviation4:
					{
						DefaultPostParams.BloomBlurDeviation[3] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_deviation5:
					{
						DefaultPostParams.BloomBlurDeviation[4] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_weight1:
					{
						DefaultPostParams.BloomWeight[0] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_weight2:
					{
						DefaultPostParams.BloomWeight[1] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_weight3:
					{
						DefaultPostParams.BloomWeight[2] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_weight4:
					{
						DefaultPostParams.BloomWeight[3] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_weight5:
					{
						DefaultPostParams.BloomWeight[4] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_saturation1:
					{
						DefaultPostParams.BloomSaturation[0] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_saturation2:
					{
						DefaultPostParams.BloomSaturation[1] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_saturation3:
					{
						DefaultPostParams.BloomSaturation[2] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_saturation4:
					{
						DefaultPostParams.BloomSaturation[3] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_saturation5:
					{
						DefaultPostParams.BloomSaturation[4] = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_emissive_str:
					{
						DefaultPostParams.BloomEmissiveStrength = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_tone_scale:
					{
						DefaultPostParams.BloomEmissiveTonemapScale = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_emissive_max:
					{
						DefaultPostParams.BloomEmissiveStrengthMax = ParseFloat(Value);

						break;
					}
					case IniFileKey_blm_emissive_min:
					{
						DefaultPostParams.BloomEmissiveStrengthMin = ParseFloat(Value);

						break;
					}
					case IniFileKey_shadowStr:
					{
						DefaultPostParams.SunShadowStrength = ParseFloat(Value);

						break;
					}
					case IniFileKey_shadowColor:
					{
						DefaultPostParams.SunShadowColor = ParseColor(Value);

						break;
					}
					case IniFileKey_sRGBMode:
					{
						DefaultPostParams.bSRGB = ParseBool(Value);

						break;
					}
					case IniFileKey_cam_far:
					{
						CamFar = ParseFloat(Value);

						break;
					}
					case IniFileKey_cam_near:
					{
						CamNear = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonDirType:
					{
						if (Value.Equals("Camera"))
						{
							DefaultPostParams.ToonDirType = 1;
						}
						else
						{
							DefaultPostParams.ToonDirType = 0;
						}

						break;
					}
					case IniFileKey_toonDirBackBright:
					{
						DefaultPostParams.ToonDirBackBrightness = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonDirElevation:
					{
						DefaultPostParams.ToonDirElevation = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonDirInOutMin:
					{
						DefaultPostParams.ToonDirIndoorMin = ParseFloat(Value);
						DefaultPostParams.ToonDirIndoor = mm::Math::Clamp(DefaultPostParams.ToonDirIndoor, DefaultPostParams.ToonDirIndoorMin, 1.0f);

						break;
					}
					case IniFileKey_toonDirPntSptRatio:
					{
						DefaultPostParams.ToonDirPointSpotRatio = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonDirLightScaleOn:
					{
						DefaultPostParams.bToonDirLightScale = ParseBool(Value);

						break;
					}
					case IniFileKey_toonDirLightScaleVal:
					{
						DefaultPostParams.ToonDirLightScale = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonIBLScaleVal:
					{
						DefaultPostParams.ToonIBLScale = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonShadowAlpha:
					{
						DefaultPostParams.ToonShadowAlpha = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonCharShadowAlpha:
					{
						DefaultPostParams.ToonCharShadowAlpha = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonCharShadowMin:
					{
						DefaultPostParams.ToonCharShadowMin = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonOutlineWidth:
					{
						DefaultPostParams.ToonOutlineWidth = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonOutlineMaxWidthPixelCoverage:
					{
						DefaultPostParams.ToonOutlineFullscreenShare = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonOutlineDispOffPixelCoverage:
					{
						DefaultPostParams.ToonOutlineOffScreenShare = ParseFloat(Value);

						break;
					}
					case IniFileKey_toonAmbientType:
					{
						DefaultPostParams.ToonAmbientType = ParseInt(Value);

						break;
					}
					case IniFileKey_tssaoRadius:
					{
						DefaultPostParams.TSSAORadius = ParseFloat(Value);

						break;
					}
					case IniFileKey_tssaoIntensityMul:
					{
						DefaultPostParams.TSSAOIntensityMul = ParseFloat(Value);

						break;
					}
					case IniFileKey_tssaoIntensityPow:
					{
						DefaultPostParams.TSSAOIntensityPow = ParseFloat(Value);

						break;
					}
					case IniFileKey_tssaoOutputAO:
					{
						DefaultPostParams.TSSAOOutputStrength = ParseFloat(Value);

						break;
					}
					case IniFileKey_tssaoPostBlurSharpness:
					{
						DefaultPostParams.TSSAOPostBlurStrength = ParseFloat(Value);

						break;
					}
					case IniFileKey_tssaoLuminanceCorrection:
					{
						break;
					}
					case IniFileKey_tssaoWeakenRatio:
					{
						DefaultPostParams.TSSAOWeakenRatio = ParseFloat(Value);

						break;
					}
					case IniFileKey_ssrIntensity:
					{
						DefaultPostParams.SSRStrength = ParseFloat(Value);

						break;
					}
					case IniFileKey_ssrGroundness:
					{
						DefaultPostParams.SSRGroundness = ParseFloat(Value);

						break;
					}
					case IniFileKey_ssrFadeSec:
					{
						DefaultPostParams.SSRFadeDuration = ParseFloat(Value);

						break;
					}
					case IniFileKey_shadowRaytrace:
					{
						DefaultPostParams.bShadowRaytrace = ParseBool(Value);

						break;
					}
					case IniFileKey_shadowRaytracePitch:
					{
						DefaultPostParams.ShadowRaytracePitch = ParseFloat(Value);

						break;
					}
					case IniFileKey_shadowRaytraceDistance:
					{
						DefaultPostParams.ShadowRaytraceDistance = ParseFloat(Value);

						break;
					}
					case IniFileKey_tmaaSharpness:
					{
						float Sharpness = ParseFloat(Value);

						for (uint32 i = 0; i < mm::CountOf(DefaultPostParams.TMAASharpness); ++i)
						{
							DefaultPostParams.TMAASharpness[i] = Sharpness;
						}

						break;
					}
					case IniFileKey_tmaaSharpness_0:
					{
						DefaultPostParams.TMAASharpness[4] = ParseFloat(Value);

						break;
					}
					case IniFileKey_tmaaSharpness_2:
					{
						DefaultPostParams.TMAASharpness[3] = ParseFloat(Value);

						break;
					}
					case IniFileKey_tmaaSharpness_3:
					{
						DefaultPostParams.TMAASharpness[2] = ParseFloat(Value);

						break;
					}
					case IniFileKey_tmaaSharpness_4:
					{
						DefaultPostParams.TMAASharpness[1] = ParseFloat(Value);

						break;
					}
					case IniFileKey_tmaaSharpness_5:
					{
						DefaultPostParams.TMAASharpness[0] = ParseFloat(Value);

						break;
					}
					case IniFileKey_tmaaNewUpScale:
					{
						DefaultPostParams.bTMAASharpenAwareUpscale = ParseBool(Value);

						break;
					}
					case IniFileKey_gpucount:
					{
						DefaultPostParams.GPURenderSampleCount = ParseInt(Value);

						break;
					}
					case IniFileKey_shwCharParm:
					{
						DefaultPostParams.ShadowCharacterParam = ParseFloat(Value);

						break;
					}
					case IniFileKey_shwHalfLamParm:
					{
						DefaultPostParams.ShadowHalfLambertParam = ParseFloat(Value);

						break;
					}
					case IniFileKey_wetMaxShiness:
					{
						DefaultPostParams.WetnessShininessMax = ParseFloat(Value);

						break;
					}
					case IniFileKey_wetDarkness:
					{
						DefaultPostParams.WetnessDarkness = ParseFloat(Value);

						break;
					}
					case IniFileKey_wetShinessScale:
					{
						DefaultPostParams.WetnessShininessScale = ParseFloat(Value);

						break;
					}
					case IniFileKey_wetToInsideFrame:
					{
						DefaultPostParams.WetnessIndoorFadeTime = ParseInt(Value);

						break;
					}
					case IniFileKey_wetToOutsideFrame:
					{
						DefaultPostParams.WetnessOutdoorFadeTime = ParseInt(Value);

						break;
					}
					case IniFileKey_blur2:
					{
						DefaultPostParams.bMotionBlur = ParseBool(Value);

						break;
					}
					case IniFileKey_blur2Str:
					{
						DefaultPostParams.MotionBlurStrength = ParseFloat(Value);

						break;
					}
					case IniFileKey_blur2Sub:
					{
						DefaultPostParams.MotionBlurThreshold = ParseFloat(Value);

						break;
					}
					case IniFileKey_blur2ObjScale:
					{
						DefaultPostParams.MotionBlurObjectScale = ParseFloat(Value);

						break;
					}
					case IniFileKey_blur2CameraScale:
					{
						DefaultPostParams.MotionBlurCameraScale = ParseFloat(Value);

						break;
					}
					case IniFileKey_blur2BlurRange:
					{
						DefaultPostParams.MotionBlurRange = ParseFloat(Value);

						break;
					}
					case IniFileKey_blur2PixelRange:
					{
						DefaultPostParams.MotionBlurPixelRange = ParseFloat(Value);

						break;
					}
					case IniFileKey_leafSpecColMinShiness:
					{
						DefaultPostParams.LeafSpecularShininessMin = ParseFloat(Value);

						break;
					}
					case IniFileKey_leafSpecColMaxShiness:
					{
						DefaultPostParams.LeafSpecularShininessMax = ParseFloat(Value);

						break;
					}
					case IniFileKey_leafSpecColRatio:
					{
						DefaultPostParams.LeafSpecularRatio = ParseFloat(Value);

						break;
					}
					case IniFileKey_AntiAliasing:
					case IniFileKey_ssao:
					case IniFileKey_ColReduction:
					case IniFileKey_dof:
					case IniFileKey_lensFlare:
					case IniFileKey_luttex1:
					case IniFileKey_luttex2:
					case IniFileKey_lutnum:
					case IniFileKey_cube:
					case IniFileKey_blm_border_max:
					case IniFileKey_lens_max:
					case IniFileKey_lens_rot:
					case IniFileKey_lens_sub:
					case IniFileKey_lens_mul:
					case IniFileKey_lens_weight:
					case IniFileKey_lens_decay:
					case IniFileKey_lens_str:
					case IniFileKey_lens_paMax:
					case IniFileKey_lens_UVDecay:
					case IniFileKey_AA_Sharpness:
					case IniFileKey_AA_Range:
					case IniFileKey_AA_Threshold:
					case IniFileKey_AA_ThresholdMin:
					case IniFileKey_red_sclX:
					case IniFileKey_red_sclY:
					case IniFileKey_red_hdsclX:
					case IniFileKey_red_hdsclY:
					case IniFileKey_red_Auto:
					case IniFileKey_red_AtMaxX:
					case IniFileKey_red_AtMaxY:
					case IniFileKey_red_AtMinX:
					case IniFileKey_red_AtMinY:
					case IniFileKey_red_AtRate:
					case IniFileKey_ao_blurScale:
					case IniFileKey_blur:
					case IniFileKey_blurStr:
					case IniFileKey_blurAlpha:
					case IniFileKey_blurSub:
					case IniFileKey_blurBlurRange:
					case IniFileKey_shadowHalf:
					case IniFileKey_simShwStr:
					case IniFileKey_simShwIn:
					case IniFileKey_simShwMin:
					case IniFileKey_gamma:
					case IniFileKey_ao_av_CenterWeight:
					case IniFileKey_ao_av_MaxDistance:
					case IniFileKey_ao_av_MaxRadius:
					case IniFileKey_ao_av_FadeOutStart:
					case IniFileKey_ao_av_FadeOutDistance:
					case IniFileKey_ao_av_BlurFallOff:
					case IniFileKey_ao_av_BlurScale:
					case IniFileKey_ao_av_Shwstr:
					case IniFileKey_toonRimDirAngleX:
					case IniFileKey_toonRimDirAngleY:
					case IniFileKey_rim_color:
					case IniFileKey_rim_intensity:
					case IniFileKey_iblDirectLightIntensity:
					case IniFileKey_iblSkyIntensity:
					case IniFileKey_iblBlendBetweenFrame:
					case IniFileKey_skyToneDirLightIntensity:
					case IniFileKey_skyToneAmbientIntensity:
					case IniFileKey_tssao:
					case IniFileKey_ssr:
					case IniFileKey_shadowCloud:
					case IniFileKey_shadowCloudStr:
					case IniFileKey_shadowCloudSize:
					case IniFileKey_shadowCloudScrollDir:
					case IniFileKey_shadowCloudScrollSpeed:
					case IniFileKey_tmaaBlendDefault:
					case IniFileKey_tmaaBlendPBR:
					case IniFileKey_tmaaBlendMPF:
					case IniFileKey_tmaaBlendToon:
					case IniFileKey_tmaaSharpness_1:
					case IniFileKey_tmaaSharpness_Hnd_0:
					case IniFileKey_tmaaSharpness_Hnd_1:
					case IniFileKey_tmaaSharpness_Hnd_2:
					case IniFileKey_tmaaSharpness_Hnd_3:
					case IniFileKey_tmaaSharpness_Hnd_4:
					case IniFileKey_tmaaSharpness_Hnd_5:
					case IniFileKey_aoskip:
					case IniFileKey_TransReduction:
					case IniFileKey_trans_red_sclX:
					case IniFileKey_trans_red_sclY:
					case IniFileKey_blur2HLV:
					case IniFileKey_avmp01:
					case IniFileKey_avmp02:
					case IniFileKey_avmp03:
					case IniFileKey_avmp04:
					case IniFileKey_avmp05:
					case IniFileKey_avmp06:
					case IniFileKey_avmp07:
					case IniFileKey_avmp08:
					case IniFileKey_avmp09:
					case IniFileKey_avmp10:
					case IniFileKey_avmp11:
					case IniFileKey_avmp12:
					case IniFileKey_avmp13:
					case IniFileKey_avmp14:
					case IniFileKey_avmp15:
					case IniFileKey_avmp16:
					case IniFileKey_cloud_h_min:
					case IniFileKey_cloud_h_max:
					case IniFileKey_cloud_color:
					{
						break;
					}
					default:
					{
						mm::Log::Warning("IniManager", "Unknown ini entry: %s=%s", Key, Value);

						break;
					}
				}

				Key.Clear();
				Value.Clear();
				bValue = false;
			}
		}
		else if (Char == '=')
		{
			MM_ASSERT(not bValue);

			bValue = true;
		}
		else if (not mm::OneOf(Char, '\t', ' '))
		{
			if (bValue)
			{
				Value.Append(Char);
			}
			else
			{
				Key.Append(Char);
			}
		}
	}

	if (CamNear != -1.0f and CamFar != -1.0f)
	{
		ml::SceneObjCamera* CameraObj = DrawManager->GetScene().GetCameraObj(0);

		CameraObj->SetNearFar(CamNear, CamFar);
	}

	IniFile->Release();
}

void ml::DrIniManager::ReadTextureFile(grlib::Texture& InTexture, const char* InName)
{
	mm::Str256 Path = mm::Str256::Format("/monolib/shader/%s.witex", InName);
	ml::File* File = mm::New<ml::File>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()), ml::WorkUtil::GetWorkMem());

	if (File->ReadSync(DrawManager->GetDataMem(), Path))
	{
		InTexture.Initialize(File->GetData(), File->GetSize(), grlib::TextureUsageFlag_Texture);
		InTexture.SetDebugName(InName);
	}

	File->Release();
}

void ml::DrIniManager::ReadCameraLight()
{
	mm::Str256 Path = mm::Str256::Format("/monolib/shader/night_light.wilgt");

	if (not CameraLightFile)
	{
		CameraLightFile = mm::New<ml::File>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()), ml::WorkUtil::GetWorkMem());
	}

	CameraLightFile->ReadSync(DrawManager->GetDataMem(), Path);
}

void ml::DrIniManager::ReadGlassBreak()
{
	mm::Str256 Path = mm::Str256::Format("/monolib/shader/glassbr.data");

	if (not GlassBreakFile)
	{
		GlassBreakFile = mm::New<ml::File>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()), ml::WorkUtil::GetWorkMem());
	}

	GlassBreakFile->ReadSync(DrawManager->GetDataMem(), Path);
}

void ml::DrIniManager::ReadWetnessData()
{
	mm::Str256 Path = mm::Str256::Format("/monolib/shader/wetness_param.bin");

	if (not WetnessData)
	{
		WetnessData = mm::New<csvb::Data>(MM_TAG_ALLOC(DrawManager->GetDataMem()));
	}

	WetnessData->Initialize(DrawManager->GetDataMem(), Path);
}

void ml::DrIniManager::ReadFilterLut()
{
	mm::Str256 Path = mm::Str256::Format("/monolib/shader/filterlut.wiltp");

	FilterLutFile = mm::New<ml::File>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()), ml::WorkUtil::GetWorkMem());
	FilterLutFile->ReadSync(DrawManager->GetDataMem(), Path);

	DrawManager->GetFilterLutManager().Initialize(FilterLutFile->GetData());
}

grlib::Texture* ml::DrIniManager::GetAmbientBRDFTexture()
{
	return &AmbientBRDFTexture;
}

grlib::Texture* ml::DrIniManager::GetIBLEnvTexture()
{
	return &IBLEnvTexture;
}

grlib::Texture* ml::DrIniManager::GetOrientationTexture()
{
	return &OrientationTexture;
}

grlib::Texture* ml::DrIniManager::GetToonLightGradTexture()
{
	return &ToonLightGradTexture;
}

grlib::Texture* ml::DrIniManager::GetToonDarkGradTexture()
{
	return &ToonDarkGradTexture;
}

grlib::Texture* ml::DrIniManager::GetToonRimTexture()
{
	return &ToonRimTexture;
}

grlib::Texture* ml::DrIniManager::GetRainTexture()
{
	return &RainTexture;
}

grlib::Texture* ml::DrIniManager::GetRainDepthTexture()
{
	return &RainDepthTexture;
}

grlib::Texture* ml::DrIniManager::GetDitherTexture(uint32 InIndex)
{
	return &DitherTextures[InIndex];
}

grlib::Texture* ml::DrIniManager::GetFlagWaveTexture(uint32 InIndex)
{
	return &FlagWaveTextures[InIndex];
}

grlib::Texture* ml::DrIniManager::GetVolumeTexture(uint32 InIndex)
{
	return &VolumeTextures[InIndex];
}

ml::File* ml::DrIniManager::GetCameraLightFile()
{
	return CameraLightFile;
}

ml::File* ml::DrIniManager::GetGlassBreakFile()
{
	return GlassBreakFile;
}

void ml::DrIniManager::GetWetnessParams(uint32 InWeather, bool& bOutWet, int32& OutFadeTime, int32& OutPuddlesFadeTime, float& OutShininessScale)
{
	if (not WetnessData->GetRowCount())
	{
		bOutWet = false;
		OutFadeTime = 0;
		OutPuddlesFadeTime = 0;
		OutShininessScale = DefaultPostParams.WetnessShininessScale;

		return;
	}

	uint32 RowIndex = mm::Math::Min(InWeather, WetnessData->GetRowCount() - 1);

	bOutWet = WetnessData->GetInt(RowIndex, 0) == 1;
	OutFadeTime = WetnessData->GetInt(RowIndex, 1);
	OutPuddlesFadeTime = WetnessData->GetInt(RowIndex, 2);

	if (WetnessData->GetColumnCount(RowIndex) < 4)
	{
		OutShininessScale = DefaultPostParams.WetnessShininessScale;
	}
	else
	{
		OutShininessScale = WetnessData->GetFloat(RowIndex, 3);
	}
}

ml::DrPostParams& ml::DrIniManager::GetDefaultPostParams()
{
	return DefaultPostParams;
}
