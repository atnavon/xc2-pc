#include "GfMenuObjOptions.h"

#include "GfBdat_BTL_DifSetting.h"
#include "GfBdat_CAM_MaxLevel.h"
#include "GfBdat_MNU_CmnWindow.h"
#include "GfBdat_MNU_Msg_MenuDescription.h"
#include "GfBdat_MNU_Msg_OptList.h"
#include "GfBdat_MNU_Option_All.h"
#include "GfBdat_MNU_OptionCamera.h"
#include "GfBdat_MNU_OptionDisp.h"
#include "GfBdat_MNU_OptionGame.h"
#include "GfBdat_MNU_OptionGameDif.h"
#include "GfBdat_MNU_OptionGameDlc.h"
#include "GfBdat_MNU_OptionSound.h"
#include "GfBdat_MSG_menu_cmnwindow.h"
#include "GfBdat_MSG_menu_option_cap_ms.h"
#include "GfBdat_MSG_menu_option_name_ms.h"
#include "GfBdat_MSG_menu_pc_ms.h"
#include "GfBdat_MSG_menu_sub_contents_ms.h"
#include "GfDataDifficulty.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfManager.h"
#include "GfMenuFullscreen.h"
#include "GfMenuManager.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjFade.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"
#include "GfSaveDataUtil.h"
#include "UIO_mnu080_option.h"

#include "bdat/Sheet.h"

#include "fw/Language.h"

#include "grlib/Device.h"

#include "ml/Device.h"
#include "ml/DeviceGraphics.h"
#include "ml/SceneAccSystem.h"

#include "mm/InlineString.h"

#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"
#include "ui/Util.h"

static constexpr ui::Name CategoryLayoutNames[] =
{
	LAY_cam,
	LAY_snd,
	LAY_dis,
	LAY_gam,
	LAY_gam_dlc,
	LAY_dif,
	LAY_bri,
	LAY_hdr,
};

enum GfMenuOptionsDisplayItem : uint8
{
	GfMenuOptionsDisplayItem_HDR,
	GfMenuOptionsDisplayItem_WindowMode,
	GfMenuOptionsDisplayItem_FrameRate,
	GfMenuOptionsDisplayItem_UpscalingMethod,
	GfMenuOptionsDisplayItem_UpscalingQuality,
	GfMenuOptionsDisplayItem_FrameGeneration,
	GfMenuOptionsDisplayItem_ShadowQuality,
	GfMenuOptionsDisplayItem_ReflectionQuality,
	GfMenuOptionsDisplayItem_PostProcessingQuality,
	GfMenuOptionsDisplayItem_EnvironmentQuality,
	GfMenuOptionsDisplayItem_CloudQuality,
	GfMenuOptionsDisplayItem_HUDScale,
};

enum GfMenuOptionsHDRItem : uint8
{
	GfMenuOptionsHDRItem_Calibration,
	GfMenuOptionsHDRItem_HighlightIntensity,
	GfMenuOptionsHDRItem_PaperWhite,
	GfMenuOptionsHDRItem_PeakBrightness,
	GfMenuOptionsHDRItem_COUNT,
};

struct GfMenuOptionsListInfo
{
	uint16 NameId;
	uint16 CaptionId;
	uint8 DefaultLevel;
	uint8 MaxLevel;
	uint16 ValueIds[9];
};

struct GfMenuOptionsSliderInfo
{
	uint16 NameId;
	uint16 CaptionId;
	uint16 UnitId;
	uint8 DefaultLevel;
	uint8 MaxLevel;
	float MinValue;
	float LevelValue;
};

static constexpr GfMenuOptionsListInfo DisplayListInfos[] =
{
	{ GfMenuPcMsgId_HDR, GfMenuPcMsgId_HDRCaption, 1, 2, { GfMenuPcMsgId_Off, GfMenuPcMsgId_On } },
	{ GfMenuPcMsgId_WindowMode, GfMenuPcMsgId_WindowModeCaption, 2, 2, { GfMenuPcMsgId_Windowed, GfMenuPcMsgId_Borderless } },
	{ GfMenuPcMsgId_FrameRateLimit, GfMenuPcMsgId_FrameRateLimitCaption, 2, 5, { GfMenuPcMsgId_FrameRate30, GfMenuPcMsgId_FrameRate60, GfMenuPcMsgId_FrameRate120, GfMenuPcMsgId_FrameRate144, GfMenuPcMsgId_FrameRateUnlimited } },
	{ GfMenuPcMsgId_UpscalingMethod, GfMenuPcMsgId_UpscalingMethodCaption, 1, 4, { GfMenuPcMsgId_TAA, GfMenuPcMsgId_DLSS, GfMenuPcMsgId_FSR, GfMenuPcMsgId_Off } },
	{ GfMenuPcMsgId_UpscalingQuality, GfMenuPcMsgId_UpscalingQualityCaption, 3, 5, { GfMenuPcMsgId_UltraPerformance, GfMenuPcMsgId_Performance, GfMenuPcMsgId_Balanced, GfMenuPcMsgId_Quality, GfMenuPcMsgId_Native } },
	{ GfMenuPcMsgId_FrameGeneration, GfMenuPcMsgId_FrameGenerationCaption, 1, 3, { GfMenuPcMsgId_Off, GfMenuPcMsgId_DLSS, GfMenuPcMsgId_FSR } },
	{ GfMenuPcMsgId_ShadowQuality, GfMenuPcMsgId_ShadowQualityCaption, 2, 4, { GfMenuPcMsgId_Low, GfMenuPcMsgId_Medium, GfMenuPcMsgId_High, GfMenuPcMsgId_Ultra } },
	{ GfMenuPcMsgId_ReflectionQuality, GfMenuPcMsgId_ReflectionQualityCaption, 2, 4, { GfMenuPcMsgId_Low, GfMenuPcMsgId_Medium, GfMenuPcMsgId_High, GfMenuPcMsgId_Ultra } },
	{ GfMenuPcMsgId_PostProcessingQuality, GfMenuPcMsgId_PostProcessingQualityCaption, 2, 4, { GfMenuPcMsgId_Low, GfMenuPcMsgId_Medium, GfMenuPcMsgId_High, GfMenuPcMsgId_Ultra } },
	{ GfMenuPcMsgId_EnvironmentQuality, GfMenuPcMsgId_EnvironmentQualityCaption, 2, 4, { GfMenuPcMsgId_Low, GfMenuPcMsgId_Medium, GfMenuPcMsgId_High, GfMenuPcMsgId_Ultra } },
	{ GfMenuPcMsgId_CloudQuality, GfMenuPcMsgId_CloudQualityCaption, 2, 4, { GfMenuPcMsgId_Low, GfMenuPcMsgId_Medium, GfMenuPcMsgId_High, GfMenuPcMsgId_Ultra } },
};

static constexpr GfMenuOptionsListInfo HDRCalibrationInfo =
{
	GfMenuPcMsgId_Calibration, GfMenuPcMsgId_CalibrationCaption, 1, 2, { GfMenuPcMsgId_Auto, GfMenuPcMsgId_Manual }
};

static constexpr GfMenuOptionsListInfo LanguageInfo =
{
	GfMenuPcMsgId_Language, GfMenuPcMsgId_LanguageCaption, 1, 9, { GfMenuPcMsgId_LanguageEnglish, GfMenuPcMsgId_LanguageFrench, GfMenuPcMsgId_LanguageGerman, GfMenuPcMsgId_LanguageItalian, GfMenuPcMsgId_LanguageSpanish, GfMenuPcMsgId_LanguageJapanese, GfMenuPcMsgId_LanguageChineseSimplified, GfMenuPcMsgId_LanguageChineseTraditional, GfMenuPcMsgId_LanguageKorean }
};

static constexpr GfMenuOptionsSliderInfo HUDScaleInfo =
{
	GfMenuPcMsgId_HUDScale, GfMenuPcMsgId_HUDScaleCaption, GfMenuPcMsgId_UnitPercent, 4, 7, 70.0f, 5.0f
};

static constexpr GfMenuOptionsSliderInfo HDRSliderInfos[] =
{
	{ GfMenuPcMsgId_HighlightIntensity, GfMenuPcMsgId_HighlightIntensityCaption, GfMenuPcMsgId_UnitPercent, 11, 21, 0.0f, 10.0f },
	{ GfMenuPcMsgId_PaperWhite, GfMenuPcMsgId_PaperWhiteCaption, GfMenuPcMsgId_UnitNits, 13, 43, 80.0f, 10.0f },
	{ GfMenuPcMsgId_PeakBrightness, GfMenuPcMsgId_PeakBrightnessCaption, GfMenuPcMsgId_UnitNits, 9, 39, 200.0f, 100.0f },
};

static constexpr uint32 FrameRateValues[] = { 30, 60, 120, 144, 0 };

static constexpr grlib::FrameGenerationMethod FrameGenerationValues[] =
{
	grlib::FrameGenerationMethod_None,
	grlib::FrameGenerationMethod_DLSS,
	grlib::FrameGenerationMethod_FSR,
};

static constexpr fw::LanguageType LanguageValues[] =
{
	fw::LanguageType_US,
	fw::LanguageType_FR,
	fw::LanguageType_DE,
	fw::LanguageType_IT,
	fw::LanguageType_ES,
	fw::LanguageType_JP,
	fw::LanguageType_CN,
	fw::LanguageType_TW,
	fw::LanguageType_KO,
};

template <typename TType, uint32 TCount>
static const TType* GetLevelValue(const TType (&InValues)[TCount], uint8 InLevel)
{
	if (InLevel == 0 or InLevel > TCount)
	{
		return nullptr;
	}

	return &InValues[InLevel - 1];
}

static void SetValidLevel(GfMenuOptionsSettingInfo& OutSettingInfo, uint8 InLevel)
{
	if (InLevel >= OutSettingInfo.MinLevel and InLevel <= OutSettingInfo.MaxLevel)
	{
		OutSettingInfo.Level = InLevel;
	}
}

static uint32 GetLanguageIndex(GfMenuOptionsCategory InCategory)
{
	if (InCategory == GfMenuOptionsCategory_Game)
	{
		return GfGameManager::IsBattleChallengeInstalled() ? 2 : 1;
	}

	if (InCategory == GfMenuOptionsCategory_GameDLC)
	{
		return MNU_OptionGameDlc->GetRowCount();
	}

	return NO_INDEX;
}

static uint32 GetRestartItemIndex(GfMenuOptionsCategory InCategory)
{
	if (InCategory == GfMenuOptionsCategory_Display)
	{
		return GfMenuOptionsDisplayItem_FrameGeneration;
	}

	return GetLanguageIndex(InCategory);
}

static const GfMenuOptionsListInfo* GetListInfo(GfMenuOptionsCategory InCategory, uint32 InIndex)
{
	if (InCategory == GfMenuOptionsCategory_Display and InIndex != GfMenuOptionsDisplayItem_HUDScale)
	{
		return &DisplayListInfos[InIndex];
	}

	if (InCategory == GfMenuOptionsCategory_HDR and InIndex == GfMenuOptionsHDRItem_Calibration)
	{
		return &HDRCalibrationInfo;
	}

	if (InIndex != NO_INDEX and InIndex == GetLanguageIndex(InCategory))
	{
		return &LanguageInfo;
	}

	return nullptr;
}

static const GfMenuOptionsSliderInfo* GetSliderInfo(GfMenuOptionsCategory InCategory, uint32 InIndex)
{
	if (InCategory == GfMenuOptionsCategory_Display and InIndex == GfMenuOptionsDisplayItem_HUDScale)
	{
		return &HUDScaleInfo;
	}

	if (InCategory == GfMenuOptionsCategory_HDR and InIndex != GfMenuOptionsHDRItem_Calibration)
	{
		return &HDRSliderInfos[InIndex - 1];
	}

	return nullptr;
}

static void SetupListItem(ui::ObjAcc InSourceLayAcc, ui::ObjAcc InItemLayAcc, ui::ObjAcc InParamLayAcc, const GfMenuOptionsListInfo& InListInfo)
{
	ui::ObjAcc NameTxtAcc(InSourceLayAcc[TXT_gam_dlc_item_name$(0)].Duplicate(InItemLayAcc));

	NameTxtAcc.SetText(ui::Str(menu_pc_ms, InListInfo.NameId));

	InSourceLayAcc[TXT_gam_dlc_item_param_list$(0)].Duplicate(InParamLayAcc);
}

static void SetupSliderItem(ui::ObjAcc InSourceLayAcc, ui::ObjAcc InItemLayAcc, const GfMenuOptionsSliderInfo& InSliderInfo)
{
	ui::ObjAcc NameTxtAcc(InSourceLayAcc[TXT_gam_dlc_item_name$(0)].Duplicate(InItemLayAcc));

	NameTxtAcc.SetText(ui::Str(menu_pc_ms, InSliderInfo.NameId));
}

static void AddSliderSetting(mm::InlineVector<GfMenuOptionsSettingInfo, 32>& OutSettings, const GfMenuOptionsSliderInfo& InSliderInfo)
{
	GfMenuOptionsSettingInfo& SettingInfo = OutSettings.Add();

	SettingInfo.Level = InSliderInfo.DefaultLevel;
	SettingInfo.MinLevel = 1;
	SettingInfo.MaxLevel = InSliderInfo.MaxLevel;
	SettingInfo.Type = GfMenuOptionsSettingType_Slider;
}

static void AddLanguageSetting(mm::InlineVector<GfMenuOptionsSettingInfo, 32>& OutSettings)
{
	GfMenuOptionsSettingInfo& SettingInfo = OutSettings.Add();

	SettingInfo.Level = LanguageInfo.DefaultLevel;
	SettingInfo.MinLevel = 1;
	SettingInfo.MaxLevel = LanguageInfo.MaxLevel;
	SettingInfo.Type = GfMenuOptionsSettingType_List;

	for (uint32 i = 0; i < mm::CountOf(LanguageValues); ++i)
	{
		if (LanguageValues[i] == fw::Language::GetDefaultTextLanguage())
		{
			SettingInfo.Level = i + 1;
		}
	}
}

static float GetSliderValue(const GfMenuOptionsSliderInfo& InSliderInfo, uint8 InLevel)
{
	return InSliderInfo.MinValue + (InSliderInfo.LevelValue * (mm::Math::Clamp<uint8>(InLevel, 1, InSliderInfo.MaxLevel) - 1));
}

static float GetHDRSliderValue(GfMenuOptionsHDRItem InItem, uint8 InLevel)
{
	return GetSliderValue(HDRSliderInfos[InItem - 1], InLevel);
}

static uint8 GammaValueToLevel(uint8 InValue, uint8 InMaxLevel)
{
	if (InValue == UINT8_MAX)
	{
		return InMaxLevel;
	}

	return mm::Math::Round(InMaxLevel * (InValue / 255.0f));
}

static uint8 GammaLevelToValue(uint8 InLevel, uint8 InMaxLevel)
{
	if (InLevel == InMaxLevel)
	{
		return UINT8_MAX;
	}

	return mm::Math::Min(mm::Math::Trunc(mm::Math::FDiv(InLevel, InMaxLevel) * 256.0f), UINT8_MAX);
}

static uint8 VolumeValueToLevel(uint8 InValue, uint8 InMaxLevel)
{
	if (InValue == UINT8_MAX)
	{
		return InMaxLevel;
	}

	return mm::Math::Round(InValue / (255.0f / InMaxLevel));
}

static uint8 VolumeLevelToValue(uint8 InLevel, uint8 InMaxLevel)
{
	return mm::Math::Trunc(mm::Math::Min(mm::Math::FDiv(InLevel, InMaxLevel), 1.0f) * UINT8_MAX);
}

bool GfMenuObjOptions::Attach(GfMenuCallContext* InCallContext)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Options));

	if (MainLayAcc.IsTerm())
	{
		return false;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_Options, MainLayAcc);

	return true;
}

void GfMenuObjOptions::InitOptionsData(GfOptionsData& InOutOptionsData)
{
	GfSaveDataUtil::InitOptionsData(InOutOptionsData);

	mm::InlineVector<GfMenuOptionsSettingInfo, 32> Settings;

	GetDefaultSettings(GfMenuOptionsCategory_Camera, Settings, false);
	ConvertSettingsToSaveData(GfMenuOptionsCategory_Camera, Settings, InOutOptionsData);

	GetDefaultSettings(GfMenuOptionsCategory_Sound, Settings, false);
	ConvertSettingsToSaveData(GfMenuOptionsCategory_Sound, Settings, InOutOptionsData);

	GetDefaultSettings(GfMenuOptionsCategory_Brightness, Settings, false);
	ConvertSettingsToSaveData(GfMenuOptionsCategory_Brightness, Settings, InOutOptionsData);

	InitDisplayOptions(InOutOptionsData);

	GetDefaultSettings(GfMenuOptionsCategory_GameDLC, Settings, false);
	ConvertSettingsToSaveData(GfMenuOptionsCategory_GameDLC, Settings, InOutOptionsData);

	GetDefaultSettings(GfMenuOptionsCategory_Difficulty, Settings, true);
	ConvertSettingsToSaveData(GfMenuOptionsCategory_Difficulty, Settings, InOutOptionsData);
}

void GfMenuObjOptions::InitDisplayOptions(GfOptionsData& InOutOptionsData)
{
	mm::InlineVector<GfMenuOptionsSettingInfo, 32> Settings;

	GetDefaultSettings(GfMenuOptionsCategory_Display, Settings, false);
	ConvertSettingsToSaveData(GfMenuOptionsCategory_Display, Settings, InOutOptionsData);

	GetDefaultSettings(GfMenuOptionsCategory_HDR, Settings, false);
	ConvertSettingsToSaveData(GfMenuOptionsCategory_HDR, Settings, InOutOptionsData);
}

void GfMenuObjOptions::ApplyWindowOptions(const GfOptionsData& InOptionsData)
{
	if (mm::OneOf(InOptionsData.WindowMode, 1, 2))
	{
		ml::Device::Get().SetFullscreen(InOptionsData.WindowMode == 2);
	}
}

void GfMenuObjOptions::ApplyDisplayOptions(const GfOptionsData& InOptionsData)
{
	ml::SceneAccSystem SystemAcc;

	ml::DrUpscaleParams UpscaleParams = SystemAcc.GetUpscaleParams();

	if (mm::Math::IsWithin(InOptionsData.UpscalingMethod, 1, 4))
	{
		UpscaleParams.Method = ml::DrUpscaleMethod(InOptionsData.UpscalingMethod - 1);
	}

	if (mm::Math::IsWithin(InOptionsData.UpscalingQuality, 2, 6))
	{
		UpscaleParams.Quality = InOptionsData.UpscalingQuality - 1;
	}

	SystemAcc.SetUpscaleParams(UpscaleParams);

	if (grlib::Device::Get().GetFrameGenerationMethod() != grlib::FrameGenerationMethod_None)
	{
		ml::DeviceGraphics::SetMaxFrameRate(0);
	}
	else if (const uint32* FrameRate = GetLevelValue(FrameRateValues, InOptionsData.FrameRate))
	{
		ml::DeviceGraphics::SetMaxFrameRate(*FrameRate);
	}

	ml::DrHDRParams HDRParams = SystemAcc.GetHDRParams();

	if (mm::OneOf(InOptionsData.HDR, 1, 2))
	{
		HDRParams.bEnable = InOptionsData.HDR == 2;
	}

	if (mm::OneOf(InOptionsData.HDRCalibration, 1, 2))
	{
		HDRParams.bAuto = InOptionsData.HDRCalibration == 1;
	}

	if (InOptionsData.HDRPaperWhite != 0)
	{
		HDRParams.PaperWhite = GetHDRSliderValue(GfMenuOptionsHDRItem_PaperWhite, InOptionsData.HDRPaperWhite);
	}

	if (InOptionsData.HDRPeakBrightness != 0)
	{
		HDRParams.PeakLuminance = GetHDRSliderValue(GfMenuOptionsHDRItem_PeakBrightness, InOptionsData.HDRPeakBrightness);
	}

	if (InOptionsData.HDRHighlightIntensity != 0)
	{
		HDRParams.HighlightScale = GetHDRSliderValue(GfMenuOptionsHDRItem_HighlightIntensity, InOptionsData.HDRHighlightIntensity) * 0.01f;
	}

	SystemAcc.SetHDRParams(HDRParams);

	if (InOptionsData.HUDScale != 0)
	{
		ui::Util::SetHUDScale(GetSliderValue(HUDScaleInfo, InOptionsData.HUDScale) * 0.01f);
	}

	ApplyQualityOptions(InOptionsData);
}

void GfMenuObjOptions::ApplyQualityOptions(const GfOptionsData& InOptionsData)
{
	ml::SceneAccSystem SystemAcc;
	ml::DrQualityParams QualityParams;

	QualityParams.Shadow = (ml::DrQualityLevel)InOptionsData.ShadowQuality;
	QualityParams.Reflection = (ml::DrQualityLevel)InOptionsData.ReflectionQuality;
	QualityParams.PostProcessing = (ml::DrQualityLevel)InOptionsData.PostProcessingQuality;
	QualityParams.Environment = (ml::DrQualityLevel)InOptionsData.EnvironmentQuality;
	QualityParams.Cloud = (ml::DrQualityLevel)InOptionsData.CloudQuality;

	SystemAcc.SetQualityParams(QualityParams);
}

void GfMenuObjOptions::GetDefaultSettings(GfMenuOptionsCategory InCategory, mm::InlineVector<GfMenuOptionsSettingInfo, 32>& OutSettings, bool bInIgnoreCondition)
{
	OutSettings.Clear();

	switch (InCategory)
	{
		case GfMenuOptionsCategory_Camera:
		{
			const bdat::Sheet* MaxLevelSheet = CAM_MaxLevel;

			for (uint32 i = 0; i < MNU_OptionCamera->GetRowCount(); ++i)
			{
				uint8 DefaultLevel = MNU_OptionCamera_default_level(i + 1);
				uint8 MaxLevel;
				const char* SettingName = MNU_OptionCamera_setting_name(i + 1);

				if (const bdat::Property* Property = MaxLevelSheet->GetProperty(SettingName))
				{
					MaxLevel = MaxLevelSheet->GetUInt8(Property, 1);
				}
				else
				{
					MaxLevel = 2;
				}

				GfMenuOptionsSettingInfo& SettingInfo = OutSettings.Add();

				SettingInfo.Level = DefaultLevel;
				SettingInfo.MinLevel = 1;
				SettingInfo.MaxLevel = MaxLevel;

				if (MaxLevel == 2)
				{
					SettingInfo.Type = GfMenuOptionsSettingType_Toggle;
				}
				else
				{
					SettingInfo.Type = GfMenuOptionsSettingType_Slider;
				}
			}

			break;
		}
		case GfMenuOptionsCategory_Sound:
		{
			for (uint32 i = 0; i < MNU_OptionSound->GetRowCount(); ++i)
			{
				if (i == 8 and not GfMenuManager::IsEnableVoiceChange())
				{
					continue;
				}

				uint8 DefaultLevel = MNU_OptionSound_default_level(i + 1);
				uint8 MaxLevel = MNU_OptionSound_max_level(i + 1);

				GfMenuOptionsSettingInfo& SettingInfo = OutSettings.Add();

				SettingInfo.Level = DefaultLevel;
				SettingInfo.MaxLevel = MaxLevel;

				if (MaxLevel == 2)
				{
					SettingInfo.MinLevel = 1;
					SettingInfo.Type = GfMenuOptionsSettingType_Toggle;
				}
				else
				{
					SettingInfo.Type = GfMenuOptionsSettingType_Slider;
				}
			}

			break;
		}
		case GfMenuOptionsCategory_Display:
		{
			for (const GfMenuOptionsListInfo& ListInfo : DisplayListInfos)
			{
				GfMenuOptionsSettingInfo& SettingInfo = OutSettings.Add();

				SettingInfo.Level = ListInfo.DefaultLevel;
				SettingInfo.MinLevel = 1;
				SettingInfo.MaxLevel = ListInfo.MaxLevel;
				SettingInfo.Type = GfMenuOptionsSettingType_List;
			}

			AddSliderSetting(OutSettings, HUDScaleInfo);

			OutSettings[GfMenuOptionsDisplayItem_FrameGeneration].bEnable = grlib::Device::Get().IsSupportFrameGeneration(grlib::FrameGenerationMethod_DLSS) or grlib::Device::Get().IsSupportFrameGeneration(grlib::FrameGenerationMethod_FSR);

			break;
		}
		case GfMenuOptionsCategory_Brightness:
		{
			for (uint32 i = 0; i < MNU_OptionDisp->GetRowCount(); ++i)
			{
				uint8 DefaultLevel = MNU_OptionDisp_default_level(i + 1);
				uint8 MaxLevel = MNU_OptionDisp_max_level(i + 1);

				GfMenuOptionsSettingInfo& SettingInfo = OutSettings.Add();

				SettingInfo.Level = DefaultLevel;
				SettingInfo.MaxLevel = MaxLevel;
				SettingInfo.Type = GfMenuOptionsSettingType_Slider;
			}

			break;
		}
		case GfMenuOptionsCategory_HDR:
		{
			GfMenuOptionsSettingInfo& CalibrationInfo = OutSettings.Add();

			CalibrationInfo.Level = HDRCalibrationInfo.DefaultLevel;
			CalibrationInfo.MinLevel = 1;
			CalibrationInfo.MaxLevel = HDRCalibrationInfo.MaxLevel;
			CalibrationInfo.Type = GfMenuOptionsSettingType_List;

			for (const GfMenuOptionsSliderInfo& SliderInfo : HDRSliderInfos)
			{
				AddSliderSetting(OutSettings, SliderInfo);
			}

			break;
		}
		case GfMenuOptionsCategory_Game:
		{
			for (uint32 i = 0; i < MNU_OptionGame->GetRowCount(); ++i)
			{
				if (i == 1 and not GfGameManager::IsBattleChallengeInstalled())
				{
					continue;
				}

				uint8 DefaultLevel = MNU_OptionGame_default_level(i + 1);
				uint8 MaxLevel = MNU_OptionGame_max_level(i + 1);

				GfMenuOptionsSettingInfo& SettingInfo = OutSettings.Add();

				SettingInfo.Level = DefaultLevel;
				SettingInfo.MinLevel = 1;
				SettingInfo.MaxLevel = MaxLevel;

				if (i == 0)
				{
					SettingInfo.Type = GfMenuOptionsSettingType_List;
				}
				else if (MaxLevel == 2)
				{
					SettingInfo.Type = GfMenuOptionsSettingType_Toggle;
				}
				else
				{
					SettingInfo.Type = GfMenuOptionsSettingType_Slider;
				}
			}

			AddLanguageSetting(OutSettings);

			break;
		}
		case GfMenuOptionsCategory_GameDLC:
		{
			for (uint32 i = 0; i < MNU_OptionGameDlc->GetRowCount(); ++i)
			{
				uint8 DefaultLevel = MNU_OptionGameDlc_default_level(i + 1);
				uint8 MaxLevel = MNU_OptionGameDlc_max_level(i + 1);

				GfMenuOptionsSettingInfo& SettingInfo = OutSettings.Add();

				SettingInfo.Level = DefaultLevel;
				SettingInfo.MinLevel = 1;
				SettingInfo.MaxLevel = MaxLevel;

				if (i == 0)
				{
					SettingInfo.Type = GfMenuOptionsSettingType_List;
				}
				else if (MaxLevel == 2)
				{
					SettingInfo.Type = GfMenuOptionsSettingType_Toggle;
				}
				else
				{
					SettingInfo.Type = GfMenuOptionsSettingType_Slider;
				}
			}

			AddLanguageSetting(OutSettings);

			break;
		}
		case GfMenuOptionsCategory_Difficulty:
		{
			for (uint32 i = 1; i <= MNU_OptionGameDif->GetRowCount(); ++i)
			{
				if (not bInIgnoreCondition)
				{
					if (uint32 ConditionId = BTL_DifSetting_ConditionOri(i))
					{
						if (not GfGameCondition::IsCondition(ConditionId))
						{
							continue;
						}
					}
				}

				uint32 ParamMin = BTL_DifSetting_ParamMin(i);
				uint32 Interval = BTL_DifSetting_Interval(i);

				GfMenuOptionsSettingInfo& SettingInfo = OutSettings.Add();

				SettingInfo.Level = (BTL_DifSetting_Normal(i) - ParamMin) / Interval + 1;
				SettingInfo.MinLevel = 1;
				SettingInfo.MaxLevel = (BTL_DifSetting_ParamMax(i) - ParamMin) / Interval + 1;
				SettingInfo.Type = GfMenuOptionsSettingType_Slider;
			}

			break;
		}
	}
}

void GfMenuObjOptions::ConvertSettingsToSaveData(GfMenuOptionsCategory InCategory, const mm::InlineVector<GfMenuOptionsSettingInfo, 32>& InSettings, GfOptionsData& OutSaveData)
{
	switch (InCategory)
	{
		case GfMenuOptionsCategory_Camera:
		{
			OutSaveData.CameraInvertUpDown = InSettings[0].Level == 1;
			OutSaveData.CameraInvertLeftRight = InSettings[1].Level == 1;
			OutSaveData.AutoCameraResponseSpeed = mm::Math::Max(InSettings[2].Level, 1) - 1;
			OutSaveData.CameraResetResponseSpeed = mm::Math::Max(InSettings[3].Level, 1) - 1;
			OutSaveData.CameraTurnSpeed = mm::Math::Max(InSettings[4].Level, 1) - 1;
			OutSaveData.CameraZoomSpeed = mm::Math::Max(InSettings[5].Level, 1) - 1;
			OutSaveData.CameraGradientCorrection = InSettings[6].Level == 1;

			break;
		}
		case GfMenuOptionsCategory_Sound:
		{
			OutSaveData.Subtitles = InSettings[0].Level == 1;
			OutSaveData.VolumeEventCutscene = VolumeLevelToValue(InSettings[1].Level, InSettings[1].MaxLevel);
			OutSaveData.VolumeEventBgm = VolumeLevelToValue(InSettings[2].Level, InSettings[2].MaxLevel);
			OutSaveData.VolumeGameSe = VolumeLevelToValue(InSettings[3].Level, InSettings[3].MaxLevel);
			OutSaveData.VolumePlayerVoice = VolumeLevelToValue(InSettings[4].Level, InSettings[4].MaxLevel);
			OutSaveData.VolumeNarratorVoice = VolumeLevelToValue(InSettings[5].Level, InSettings[5].MaxLevel);
			OutSaveData.VolumeGameEnv = VolumeLevelToValue(InSettings[6].Level, InSettings[6].MaxLevel);
			OutSaveData.VolumeSystem = VolumeLevelToValue(InSettings[7].Level, InSettings[7].MaxLevel);

			if (GfMenuManager::IsEnableVoiceChange())
			{
				OutSaveData.VoiceLanguage = InSettings[8].Level == 2;
			}

			break;
		}
		case GfMenuOptionsCategory_Display:
		{
			OutSaveData.WindowMode = InSettings[GfMenuOptionsDisplayItem_WindowMode].Level;
			OutSaveData.FrameRate = InSettings[GfMenuOptionsDisplayItem_FrameRate].Level;
			OutSaveData.UpscalingMethod = InSettings[GfMenuOptionsDisplayItem_UpscalingMethod].Level;
			OutSaveData.UpscalingQuality = InSettings[GfMenuOptionsDisplayItem_UpscalingQuality].Level + 1;
			OutSaveData.HDR = InSettings[GfMenuOptionsDisplayItem_HDR].Level;
			OutSaveData.ShadowQuality = InSettings[GfMenuOptionsDisplayItem_ShadowQuality].Level;
			OutSaveData.ReflectionQuality = InSettings[GfMenuOptionsDisplayItem_ReflectionQuality].Level;
			OutSaveData.PostProcessingQuality = InSettings[GfMenuOptionsDisplayItem_PostProcessingQuality].Level;
			OutSaveData.EnvironmentQuality = InSettings[GfMenuOptionsDisplayItem_EnvironmentQuality].Level;
			OutSaveData.CloudQuality = InSettings[GfMenuOptionsDisplayItem_CloudQuality].Level;
			OutSaveData.HUDScale = InSettings[GfMenuOptionsDisplayItem_HUDScale].Level;

			if (InSettings[GfMenuOptionsDisplayItem_FrameGeneration].bEnable)
			{
				OutSaveData.FrameGeneration = InSettings[GfMenuOptionsDisplayItem_FrameGeneration].Level;
			}

			break;
		}
		case GfMenuOptionsCategory_HDR:
		{
			OutSaveData.HDRCalibration = InSettings[GfMenuOptionsHDRItem_Calibration].Level;
			OutSaveData.HDRHighlightIntensity = InSettings[GfMenuOptionsHDRItem_HighlightIntensity].Level;
			OutSaveData.HDRPaperWhite = InSettings[GfMenuOptionsHDRItem_PaperWhite].Level;
			OutSaveData.HDRPeakBrightness = InSettings[GfMenuOptionsHDRItem_PeakBrightness].Level;

			break;
		}
		case GfMenuOptionsCategory_Brightness:
		{
			OutSaveData.ScreenBrightness = GammaLevelToValue(InSettings[0].Level, InSettings[0].MaxLevel);

			break;
		}
		case GfMenuOptionsCategory_Game:
		{
			if (InSettings[0].Level <= GetDifficultyCount())
			{
				OutSaveData.Difficulty = GetDifficultyFromIndex(InSettings[0].Level - 1);
			}

			if (GfGameManager::IsBattleChallengeInstalled())
			{
				OutSaveData.SpecialBgm = InSettings[1].Level != 1;
			}

			OutSaveData.TextLanguageSetting = InSettings[GetLanguageIndex(InCategory)].Level;

			break;
		}
		case GfMenuOptionsCategory_GameDLC:
		{
			if (InSettings[0].Level <= GetDifficultyCount())
			{
				OutSaveData.Difficulty = GetDifficultyFromIndex(InSettings[0].Level - 1);
			}

			OutSaveData.AutoBattle = InSettings[1].Level == 1;
			OutSaveData.AutoButtonChallenges = InSettings[2].Level == 1;
			OutSaveData.EnemyAggression = InSettings[3].Level == 1;
			OutSaveData.SpecialBgm = InSettings[4].Level != 1;
			OutSaveData.TextLanguageSetting = InSettings[GetLanguageIndex(InCategory)].Level;

			break;
		}
		case GfMenuOptionsCategory_Difficulty:
		{
			for (uint32 i = 0; i < InSettings.GetSize(); ++i)
			{
				GfDataDifficulty::SetCustomDifficultyParam(OutSaveData, MNU_OptionGameDif->GetFirstRowId() + i, InSettings[i].Level - 1);
			}

			break;
		}
	}
}

void GfMenuObjOptions::ConvertSaveDataToSettings(GfMenuOptionsCategory InCategory, const GfOptionsData& InSaveData, mm::InlineVector<GfMenuOptionsSettingInfo, 32>& OutSettings)
{
	OutSettings.Clear();

	GetDefaultSettings(InCategory, OutSettings, false);

	switch (InCategory)
	{
		case GfMenuOptionsCategory_Camera:
		{
			OutSettings[0].Level = InSaveData.CameraInvertUpDown ? 1 : 2;
			OutSettings[1].Level = InSaveData.CameraInvertLeftRight ? 1 : 2;
			OutSettings[2].Level = InSaveData.AutoCameraResponseSpeed + 1;
			OutSettings[3].Level = InSaveData.CameraResetResponseSpeed + 1;
			OutSettings[4].Level = InSaveData.CameraTurnSpeed + 1;
			OutSettings[5].Level = InSaveData.CameraZoomSpeed + 1;
			OutSettings[6].Level = InSaveData.CameraGradientCorrection ? 1 : 2;

			break;
		}
		case GfMenuOptionsCategory_Sound:
		{
			OutSettings[0].Level = InSaveData.Subtitles ? 1 : 2;
			OutSettings[1].Level = VolumeValueToLevel(InSaveData.VolumeEventCutscene, OutSettings[1].MaxLevel);
			OutSettings[2].Level = VolumeValueToLevel(InSaveData.VolumeEventBgm, OutSettings[2].MaxLevel);
			OutSettings[3].Level = VolumeValueToLevel(InSaveData.VolumeGameSe, OutSettings[3].MaxLevel);
			OutSettings[4].Level = VolumeValueToLevel(InSaveData.VolumePlayerVoice, OutSettings[4].MaxLevel);
			OutSettings[5].Level = VolumeValueToLevel(InSaveData.VolumeNarratorVoice, OutSettings[5].MaxLevel);
			OutSettings[6].Level = VolumeValueToLevel(InSaveData.VolumeGameEnv, OutSettings[6].MaxLevel);
			OutSettings[7].Level = VolumeValueToLevel(InSaveData.VolumeSystem, OutSettings[7].MaxLevel);

			if (GfMenuManager::IsEnableVoiceChange())
			{
				OutSettings[8].Level = InSaveData.VoiceLanguage ? 2 : 1;
			}
			else if (OutSettings.GetSize() > 8)
			{
				OutSettings[8].Level = 0;
			}

			break;
		}
		case GfMenuOptionsCategory_Display:
		{
			ml::SceneAccSystem SystemAcc;

			OutSettings[GfMenuOptionsDisplayItem_WindowMode].Level = ml::Device::Get().IsFullscreen() ? 2 : 1;

			for (uint32 i = 0; i < mm::CountOf(FrameRateValues); ++i)
			{
				if (ml::DeviceGraphics::GetMaxFrameRate() == FrameRateValues[i])
				{
					OutSettings[GfMenuOptionsDisplayItem_FrameRate].Level = i + 1;
				}
			}

			SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_FrameRate], InSaveData.FrameRate);

			ml::DrUpscaleParams UpscaleParams = SystemAcc.GetUpscaleParams();

			SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_UpscalingMethod], UpscaleParams.Method + 1);
			SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_UpscalingQuality], UpscaleParams.Quality);

			if (grlib::Device::Get().IsSupportFrameGeneration(GetFrameGenerationMethod(InSaveData)))
			{
				SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_FrameGeneration], InSaveData.FrameGeneration);
			}

			OutSettings[GfMenuOptionsDisplayItem_HDR].Level = SystemAcc.GetHDRParams().bEnable ? 2 : 1;

			SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_ShadowQuality], InSaveData.ShadowQuality);
			SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_ReflectionQuality], InSaveData.ReflectionQuality);
			SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_PostProcessingQuality], InSaveData.PostProcessingQuality);
			SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_EnvironmentQuality], InSaveData.EnvironmentQuality);
			SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_CloudQuality], InSaveData.CloudQuality);
			SetValidLevel(OutSettings[GfMenuOptionsDisplayItem_HUDScale], InSaveData.HUDScale);

			break;
		}
		case GfMenuOptionsCategory_HDR:
		{
			ml::SceneAccSystem SystemAcc;

			OutSettings[GfMenuOptionsHDRItem_Calibration].Level = SystemAcc.GetHDRParams().bAuto ? 1 : 2;

			SetValidLevel(OutSettings[GfMenuOptionsHDRItem_HighlightIntensity], InSaveData.HDRHighlightIntensity);
			SetValidLevel(OutSettings[GfMenuOptionsHDRItem_PaperWhite], InSaveData.HDRPaperWhite);
			SetValidLevel(OutSettings[GfMenuOptionsHDRItem_PeakBrightness], InSaveData.HDRPeakBrightness);

			break;
		}
		case GfMenuOptionsCategory_Brightness:
		{
			OutSettings[0].Level = GammaValueToLevel(InSaveData.ScreenBrightness, OutSettings[0].MaxLevel);

			break;
		}
		case GfMenuOptionsCategory_Game:
		{
			OutSettings[0].Level = GetDifficultyIndex(GfGameDifficulty(InSaveData.Difficulty)) + 1;

			if (GfGameManager::IsBattleChallengeInstalled())
			{
				OutSettings[1].Level = InSaveData.SpecialBgm ? 2 : 1;
			}

			SetValidLevel(OutSettings[GetLanguageIndex(InCategory)], InSaveData.TextLanguageSetting);

			break;
		}
		case GfMenuOptionsCategory_GameDLC:
		{
			OutSettings[0].Level = GetDifficultyIndex(GfGameDifficulty(InSaveData.Difficulty)) + 1;
			OutSettings[1].Level = InSaveData.AutoBattle ? 1 : 2;
			OutSettings[2].Level = InSaveData.AutoButtonChallenges ? 1 : 2;
			OutSettings[3].Level = InSaveData.EnemyAggression ? 1 : 2;

			if (GfGameManager::IsBattleChallengeInstalled())
			{
				OutSettings[4].Level = InSaveData.SpecialBgm ? 2 : 1;
			}

			SetValidLevel(OutSettings[GetLanguageIndex(InCategory)], InSaveData.TextLanguageSetting);

			break;
		}
		case GfMenuOptionsCategory_Difficulty:
		{
			for (uint32 i = 0; i < OutSettings.GetSize(); ++i)
			{
				OutSettings[i].Level = GfDataDifficulty::GetBattleDifficultyStep(InSaveData, MNU_OptionGameDif->GetFirstRowId() + i) + 1;
			}

			break;
		}
	}
}

grlib::FrameGenerationMethod GfMenuObjOptions::GetFrameGenerationMethod(const GfOptionsData& InOptionsData)
{
	if (const grlib::FrameGenerationMethod* Method = GetLevelValue(FrameGenerationValues, InOptionsData.FrameGeneration))
	{
		return *Method;
	}

	return grlib::FrameGenerationMethod_None;
}

fw::LanguageType GfMenuObjOptions::GetTextLanguage(const GfOptionsData& InOptionsData)
{
	if (const fw::LanguageType* Language = GetLevelValue(LanguageValues, InOptionsData.TextLanguageSetting))
	{
		return *Language;
	}

	return fw::Language::GetDefaultTextLanguage();
}

static GfGameDifficulty DifficultyTable[] =
{
	GfGameDifficulty_Easy,
	GfGameDifficulty_Normal,
	GfGameDifficulty_Hard,
	GfGameDifficulty_Custom,
};

GfGameDifficulty GfMenuObjOptions::GetDifficultyFromIndex(uint32 InIndex)
{
	if (InIndex >= GetDifficultyCount())
	{
		return GfGameDifficulty_Normal;
	}

	return DifficultyTable[InIndex];
}

uint32 GfMenuObjOptions::GetDifficultyIndex(GfGameDifficulty InDifficulty)
{
	for (uint32 i = 0; i < GetDifficultyCount(); ++i)
	{
		if (DifficultyTable[i] == InDifficulty)
		{
			return i;
		}
	}

	return 0;
}

uint32 GfMenuObjOptions::GetDifficultyCount()
{
	if (GfGameUtil::IsAdvancedDifficulty())
	{
		return 4;
	}
	else
	{
		return 2;
	}
}

GfMenuObjOptions::GfMenuObjOptions(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	ResetDefaultCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjOptions::~GfMenuObjOptions()
{
}

void GfMenuObjOptions::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_Options, MainLayAcc);

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		if (GfGameUtil::IsAdvancedGameOption())
		{
			bAdvancedGameOption = true;
		}

		if (GfGameUtil::IsAdvancedDifficulty())
		{
			bAdvancedDifficulty = true;
		}
	}

	ui::ObjAcc SubMenuLayAcc = MainLayAcc[LAY_submenu];

	SubMenuObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	SubMenuObjList->PickupObj(SubMenuLayAcc, LAY_submenu_item$);

	mm::Recti16 PlaceRect1 = SubMenuLayAcc.GetLayoutRect("icon_2");
	mm::Recti16 PlaceRect2 = SubMenuLayAcc.GetLayoutRect("icon_3");

	GfMenuObjUtil::PlaceObjectsHorz(SubMenuObjList, mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Pos.X - PlaceRect1.Pos.X);

	CreateListener<SubMenuListener>(this, SubMenuLayAcc);
	SendEvent(SubMenuLayAcc, GfMenuObjEvent_Open());

	SettingObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	ui::ObjAcc CameraLayAcc = MainLayAcc[LAY_cam];
	uint32 CameraItemCount = CameraLayAcc.CountChildren(LAY_cam_item$);

	for (uint32 i = 0; i < CameraItemCount; ++i)
	{
		if (i >= MNU_OptionCamera->GetRowCount())
		{
			CameraLayAcc[LAY_cam_item$(i)].SetDisp(false);
		}
		else if (uint16 TextId = MNU_OptionCamera_name_id(i + 1))
		{
			CameraLayAcc[TXT_cam_item_name$(i)].SetText(ui::Str(menu_option_name_ms, TextId));
		}
	}

	CreateListener<ListListener>(this, CameraLayAcc);
	CreateListener<SettingsListener>(this, CameraLayAcc.SearchSibling(LAY_cam_setting));

	ui::ObjAcc SoundLayAcc = MainLayAcc[LAY_snd];
	uint32 SoundItemCount = SoundLayAcc.CountChildren(LAY_snd_item$);

	for (uint32 i = 0; i < SoundItemCount; ++i)
	{
		if (i >= MNU_OptionSound->GetRowCount())
		{
			SoundLayAcc[LAY_snd_item$(i)].SetDisp(false);
		}
		else if (uint16 TextId = MNU_OptionSound_name_id(i + 1))
		{
			SoundLayAcc[TXT_snd_item_name$(i)].SetText(ui::Str(menu_option_name_ms, TextId));
		}
	}

	CreateListener<ListListener>(this, SoundLayAcc);
	CreateListener<SettingsListener>(this, SoundLayAcc.SearchSibling(LAY_snd_setting));

	ui::ObjAcc DisplayLayAcc = MainLayAcc[LAY_dis];
	ui::ObjAcc GameDLCLayAcc = MainLayAcc[LAY_gam_dlc];
	uint32 DisplayItemCount = DisplayLayAcc.CountChildren(LAY_dis_item$);

	for (uint32 i = 0; i < DisplayItemCount; ++i)
	{
		if (i == GfMenuOptionsDisplayItem_HUDScale)
		{
			SetupSliderItem(GameDLCLayAcc, DisplayLayAcc[LAY_dis_item$(i)], HUDScaleInfo);
		}
		else
		{
			SetupListItem(GameDLCLayAcc, DisplayLayAcc[LAY_dis_item$(i)], DisplayLayAcc[LAY_dis_item_param$(i)], DisplayListInfos[i]);
		}
	}

	GameDLCLayAcc[TXT_gam_dlc_to_detail].Duplicate(DisplayLayAcc[LAY_dis_to_detail]);

	CreateListener<ListListener>(this, DisplayLayAcc);
	CreateListener<SettingsListener>(this, DisplayLayAcc.SearchSibling(LAY_dis_setting));

	ui::ObjAcc BrightnessLayAcc = MainLayAcc[LAY_bri];
	ui::ObjAcc BrightnessIndexTxtAcc(DisplayLayAcc[TXT_dis_index].Duplicate(BrightnessLayAcc[LAY_bri_index]));

	BrightnessIndexTxtAcc.SetText(ui::Str(menu_option_name_ms, MNU_OptionDisp_name_id(1)));

	DisplayLayAcc[TXT_dis_info].Duplicate(BrightnessLayAcc[LAY_bri_info]);

	CreateListener<ListListener>(this, BrightnessLayAcc);

	ui::ObjAcc HDRLayAcc = MainLayAcc[LAY_hdr];
	uint32 HDRItemCount = HDRLayAcc.CountChildren(LAY_hdr_item$);

	for (uint32 i = 0; i < HDRItemCount; ++i)
	{
		if (i == GfMenuOptionsHDRItem_Calibration)
		{
			SetupListItem(GameDLCLayAcc, HDRLayAcc[LAY_hdr_item$(i)], HDRLayAcc[LAY_hdr_item_param$(i)], HDRCalibrationInfo);
		}
		else
		{
			SetupSliderItem(GameDLCLayAcc, HDRLayAcc[LAY_hdr_item$(i)], HDRSliderInfos[i - 1]);
		}
	}

	ui::ObjAcc HDRIndexTxtAcc(DisplayLayAcc[TXT_dis_index].Duplicate(HDRLayAcc[LAY_hdr_index]));

	HDRIndexTxtAcc.SetText(ui::Str(menu_pc_ms, GfMenuPcMsgId_HDRCalibration));

	DisplayLayAcc[TXT_dis_info].Duplicate(HDRLayAcc[LAY_hdr_info]);

	CreateListener<ListListener>(this, HDRLayAcc);

	ui::ObjAcc GameLayAcc = MainLayAcc[LAY_gam];
	uint32 GameItemCount = GameLayAcc.CountChildren(LAY_gam_item$);

	for (uint32 i = 0; i < GameItemCount; ++i)
	{
		if (i >= MNU_OptionGame->GetRowCount())
		{
			SetupListItem(GameDLCLayAcc, GameLayAcc[LAY_gam_item$(i)], GameLayAcc[LAY_gam_item_param$(i)], LanguageInfo);
		}
		else if (uint16 TextId = MNU_OptionGame_name_id(i + 1))
		{
			GameLayAcc[TXT_gam_item_name$(i)].SetText(ui::Str(menu_option_name_ms, TextId));
		}
	}

	CreateListener<ListListener>(this, GameLayAcc);
	CreateListener<SettingsListener>(this, GameLayAcc.SearchSibling(LAY_gam_setting));

	uint32 GameDLCItemCount = GameDLCLayAcc.CountChildren(LAY_gam_dlc_item$);

	for (uint32 i = 0; i < GameDLCItemCount; ++i)
	{
		if (i >= MNU_OptionGameDlc->GetRowCount())
		{
			SetupListItem(GameDLCLayAcc, GameDLCLayAcc[LAY_gam_dlc_item$(i)], GameDLCLayAcc[LAY_gam_dlc_item_param$(i)], LanguageInfo);
		}
		else if (uint16 TextId = MNU_OptionGameDlc_name_id(i + 1))
		{
			GameDLCLayAcc[TXT_gam_dlc_item_name$(i)].SetText(ui::Str(menu_option_name_ms, TextId));
		}
	}

	CreateListener<ListListener>(this, GameDLCLayAcc);
	CreateListener<SettingsListener>(this, GameDLCLayAcc.SearchSibling(LAY_gam_setting));

	ui::ObjAcc DifficultyLayAcc(MainLayAcc[LAY_dif]);
	uint32 DifficultyItemCount = DifficultyLayAcc.CountChildren(LAY_dif_item$);

	for (uint32 i = 0; i < DifficultyItemCount; ++i)
	{
		if (i >= MNU_OptionGameDif->GetRowCount())
		{
			DifficultyLayAcc[LAY_dif_item$(i)].SetDisp(false);
		}
		else if (uint16 TextId = MNU_OptionGameDif_name_id(i + 1))
		{
			DifficultyLayAcc[TXT_dif_item_name$(i)].SetText(ui::Str(menu_option_name_ms, TextId));
		}
	}

	CreateListener<ListListener>(this, DifficultyLayAcc);
	CreateListener<SettingsListener>(this, DifficultyLayAcc.SearchSibling(LAY_gam_setting));

	NewOptionsData = GfSaveDataUtil::GetValidOptionsData();
	bTitle = GfManager::IsExecModeTitle();

	if (bTitle)
	{
		GfMenuObjOperationInfo::Open();
		GfMenuObjOperationInfo::SetGuideDisp(false);

		GuideType = GfMenuOperationInfoGuideType_Bottom;
	}
	else
	{
		GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_Options);

		GuideType = GfMenuOperationInfoGuideType_MainMenu;
	}

	GfMenuObj::Initialize();
}

void GfMenuObjOptions::Update()
{
	Sequence.Update();

	if (ActiveCategory == GfMenuOptionsCategory_Display)
	{
		uint8 WindowModeLevel = ml::Device::Get().IsFullscreen() ? 2 : 1;

		if (Settings[GfMenuOptionsDisplayItem_WindowMode].Level != WindowModeLevel)
		{
			Settings[GfMenuOptionsDisplayItem_WindowMode].Level = WindowModeLevel;

			UpdateSettings(ActiveCategory);
		}
	}
}

bool GfMenuObjOptions::IsRestartPending(GfMenuOptionsCategory InCategory) const
{
	if (InCategory == GfMenuOptionsCategory_Display)
	{
		return GetFrameGenerationMethod(NewOptionsData) != grlib::Device::Get().GetFrameGenerationMethod();
	}

	return GetTextLanguage(NewOptionsData) != fw::Language::GetTextLanguage();
}

void GfMenuObjOptions::ShowRestartNotice(GfMenuOptionsCategory InCategory)
{
	if (bRestartNotice)
	{
		return;
	}

	ConvertSettingsToSaveData(InCategory, Settings, NewOptionsData);

	if (IsRestartPending(InCategory))
	{
		bRestartNotice = true;

		Sequence.Clear();
		Sequence.Call(&GfMenuObjOptions::SeqRestartNotice);
	}
}

void GfMenuObjOptions::UpdateInfo(GfMenuOptionsCategory InCategory, uint32 InIndex)
{
	ui::ObjAcc InfoTxtAcc(InfoTxtHandle);

	if (const GfMenuOptionsListInfo* ListInfo = GetListInfo(InCategory, InIndex))
	{
		if (not bTitle and InIndex == GetRestartItemIndex(InCategory))
		{
			mm::Str256 InfoText = mm::Str256::Format("%s\n%s", menu_pc_ms_name(ListInfo->CaptionId), menu_pc_ms_name(GfMenuPcMsgId_TitleOnly));

			InfoTxtAcc.SetText(ui::Str(InfoText, true));
		}
		else
		{
			InfoTxtAcc.SetText(ui::Str(menu_pc_ms, ListInfo->CaptionId));
		}
	}
	else if (const GfMenuOptionsSliderInfo* SliderInfo = GetSliderInfo(InCategory, InIndex))
	{
		mm::Str128 InfoText = mm::Str128::Format("%s\n%.0f%s", menu_pc_ms_name(SliderInfo->CaptionId), GetSliderValue(*SliderInfo, Settings[InIndex].Level), menu_pc_ms_name(SliderInfo->UnitId));

		InfoTxtAcc.SetText(ui::Str(InfoText, true));
	}
	else
	{
		InfoTxtAcc.SetText(ui::Str(menu_option_cap_ms, MNU_Option_All_cap_id(InIndex + 1, InfoSheet)));
	}
}

void GfMenuObjOptions::UpdateSettings(GfMenuOptionsCategory InCategory)
{
	ui::ObjAcc ListLayAcc = RootAcc[CategoryLayoutNames[InCategory]];

	if (InCategory == GfMenuOptionsCategory_Display)
	{
		Settings[GfMenuOptionsDisplayItem_FrameRate].bEnable = Settings[GfMenuOptionsDisplayItem_FrameGeneration].Level == grlib::FrameGenerationMethod_None + 1;
		Settings[GfMenuOptionsDisplayItem_UpscalingQuality].bEnable = Settings[GfMenuOptionsDisplayItem_UpscalingMethod].Level != ml::DrUpscaleMethod_Off + 1;
	}
	else if (InCategory == GfMenuOptionsCategory_HDR)
	{
		UpdateHDRItems();
	}

	uint32 RestartItemIndex = GetRestartItemIndex(InCategory);

	if (not bTitle and RestartItemIndex != NO_INDEX)
	{
		Settings[RestartItemIndex].bEnable = false;
	}

	for (uint32 i = 0; i < Settings.GetSize(); ++i)
	{
		if (InCategory != GfMenuOptionsCategory_Brightness and i >= SettingObjList->GetSize())
		{
			break;
		}

		const GfMenuOptionsSettingInfo& SettingInfo = Settings[i];

		static constexpr ui::NameList Accessors[][5] =
		{
			{ IMG_cam_item_param_base$, IMG_cam_item_param_point$, TXT_cam_item_param_on$,     TXT_cam_item_param_off$,     nullptr },
			{ IMG_snd_item_param_base$, IMG_snd_item_param_point$, TXT_snd_item_param_on$,     TXT_snd_item_param_off$,     nullptr },
			{ IMG_dis_item_param_base$, IMG_dis_item_param_point$, nullptr,                    nullptr,                     nullptr },
			{ nullptr,                  nullptr,                   TXT_gam_item_param_on$,     TXT_gam_item_param_off$,     TXT_gam_item_param_list$ },
			{ nullptr,                  nullptr,                   TXT_gam_dlc_item_param_on$, TXT_gam_dlc_item_param_off$, TXT_gam_dlc_item_param_list$ },
			{ IMG_dif_item_param_base$, IMG_dif_item_param_point$, nullptr,                    nullptr,                     nullptr },
			{ IMG_bri_item_param_base$, IMG_bri_item_param_point$, nullptr,                    nullptr,                     nullptr },
			{ IMG_hdr_item_param_base$, IMG_hdr_item_param_point$, nullptr,                    nullptr,                     nullptr },
		};

		if (SettingInfo.Type == GfMenuOptionsSettingType_Slider)
		{
			ui::ObjAcc BaseImgAcc = ListLayAcc[Accessors[InCategory][0](i)];
			ui::ObjAcc PointImgAcc = ListLayAcc[Accessors[InCategory][1](i)];

			if (BaseImgAcc and PointImgAcc)
			{
				float Ratio;

				if (InCategory == GfMenuOptionsCategory_Brightness and i == 0)
				{
					Ratio = mm::Math::FDiv(GammaLevelToValue(SettingInfo.Level, SettingInfo.MaxLevel), UINT8_MAX);
				}
				else
				{
					Ratio = mm::Math::Sat(mm::Math::FDiv(SettingInfo.Level - SettingInfo.MinLevel, SettingInfo.MaxLevel - SettingInfo.MinLevel));
				}

				GfMenuObjUtil::PlaceObjectsHorzRatio(BaseImgAcc, PointImgAcc, Ratio, -4);

				if (InCategory == GfMenuOptionsCategory_Brightness and i == 0)
				{
					GfMenuManager::ApplyGammaCorrectValue(Ratio);
				}
			}
		}
		else if (SettingInfo.Type == GfMenuOptionsSettingType_Toggle)
		{
			ui::ObjAcc OnTxtAcc = ListLayAcc[Accessors[InCategory][2](i)];
			ui::ObjAcc OffTxtAcc = ListLayAcc[Accessors[InCategory][3](i)];

			OnTxtAcc.SetDisp(SettingInfo.Level == 1);
			OffTxtAcc.SetDisp(SettingInfo.Level == 2);
		}
		else if (SettingInfo.Type == GfMenuOptionsSettingType_List)
		{
			if (const GfMenuOptionsListInfo* ListInfo = GetListInfo(InCategory, i))
			{
				ui::ObjAcc ItemLayAcc(SettingObjList->GetObj(i));
				ui::ObjAcc ListTxtAcc = ItemLayAcc[TXT_gam_dlc_item_param_list$(0)];

				uint8 Level = SettingInfo.Level;

				if (InCategory == GfMenuOptionsCategory_Display and i == GfMenuOptionsDisplayItem_FrameRate and not SettingInfo.bEnable)
				{
					Level = mm::CountOf(FrameRateValues);
				}

				ListTxtAcc.SetText(ui::Str(menu_pc_ms, ListInfo->ValueIds[Level - 1]));
				ListTxtAcc.SetDisp(true);

				ui::ObjAcc ArrowLayAcc;

				switch (InCategory)
				{
					case GfMenuOptionsCategory_Display:
						ArrowLayAcc = ItemLayAcc[LAY_dis_item_arrow$(i)];
						break;
					case GfMenuOptionsCategory_Game:
						ArrowLayAcc = ItemLayAcc[LAY_gam_item_arrow$(MNU_OptionGame->GetRowCount())];
						break;
					case GfMenuOptionsCategory_GameDLC:
						ArrowLayAcc = ItemLayAcc[LAY_gam_dlc_item_arrow$(i)];
						break;
				}

				if (ArrowLayAcc)
				{
					const char* ColorName = SettingInfo.bEnable ? "txt_normal" : "txt_disable";

					ItemLayAcc[TXT_gam_dlc_item_name$(0)].SetColor(ColorName);
					ArrowLayAcc.SetDisp(SettingInfo.bEnable);

					ListTxtAcc.SetColor(ColorName);
				}

				continue;
			}

			ui::ObjAcc ListTxtAcc = ListLayAcc[Accessors[InCategory][4](i)];

			if (MNU_Msg_OptList->IsValidRowId(SettingInfo.Level))
			{
				ListTxtAcc.SetText(ui::Str(menu_option_name_ms, MNU_Msg_OptList_name(SettingInfo.Level)));
				ListTxtAcc.SetDisp(true);
			}
			else
			{
				ListTxtAcc.SetDisp(false);
			}
		}
	}

	if (InCategory == ActiveCategory and mm::OneOf(InCategory, GfMenuOptionsCategory_Display, GfMenuOptionsCategory_HDR))
	{
		ConvertSettingsToSaveData(InCategory, Settings, NewOptionsData);

		if (InCategory == GfMenuOptionsCategory_Display)
		{
			ApplyWindowOptions(NewOptionsData);
		}

		ApplyDisplayOptions(NewOptionsData);
		UpdateInfo(InCategory, SettingObjList->GetIndex());
	}

	UpdateAdvancedDifficultySetting();
	UpdateHDRDetail();
}

void GfMenuObjOptions::UpdateAdvancedDifficultySetting()
{
	bool bDisp = false;

	if (ActiveCategory == GfMenuOptionsCategory_Game)
	{
		if (not Cursor->GetSelectObjList()->GetIndex(true) and bAdvancedDifficulty)
		{
			bDisp = GetDifficultyFromIndex(Settings[0].Level - 1) == GfGameDifficulty_Custom;
		}

		RootAcc[LAY_gam_to_detail].SetDisp(bDisp);

		GfMenuObjOperationInfo::SetActionEnable(RootAcc[LAY_gam], ui::InputActionType_Action4, bDisp);
	}
	else if (ActiveCategory == GfMenuOptionsCategory_GameDLC)
	{
		if (not Cursor->GetSelectObjList()->GetIndex(true) and bAdvancedDifficulty)
		{
			bDisp = GetDifficultyFromIndex(Settings[0].Level - 1) == GfGameDifficulty_Custom;
		}

		RootAcc[LAY_gam_dlc_to_detail].SetDisp(bDisp);

		GfMenuObjOperationInfo::SetActionEnable(RootAcc[LAY_gam_dlc], ui::InputActionType_Action4, bDisp);
	}
}

void GfMenuObjOptions::UpdateHDRDetail()
{
	if (ActiveCategory != GfMenuOptionsCategory_Display)
	{
		return;
	}

	ui::ObjAcc DetailLayAcc = RootAcc[LAY_dis_to_detail];
	bool bDisp = SettingObjList->GetIndex() == GfMenuOptionsDisplayItem_HDR;

	if (bDisp)
	{
		bool bHDR = Settings[GfMenuOptionsDisplayItem_HDR].Level == 2;

		DetailLayAcc[TXT_gam_dlc_to_detail].SetText(ui::Str(menu_pc_ms, bHDR ? GfMenuPcMsgId_Calibrate : GfMenuPcMsgId_Brightness));
	}

	DetailLayAcc.SetDisp(bDisp);

	GfMenuObjOperationInfo::SetActionEnable(RootAcc[LAY_dis], ui::InputActionType_Action4, bDisp);
}

void GfMenuObjOptions::UpdateHDRItems()
{
	ui::ObjAcc HDRLayAcc = RootAcc[LAY_hdr];
	bool bManual = Settings[GfMenuOptionsHDRItem_Calibration].Level == 2;
	uint32 ItemCount = bManual ? GfMenuOptionsHDRItem_COUNT : GfMenuOptionsHDRItem_PaperWhite;

	if (SettingObjList->GetSize() == ItemCount)
	{
		return;
	}

	SettingObjList->Clear();

	for (uint32 i = 0; i < GfMenuOptionsHDRItem_COUNT; ++i)
	{
		ui::ObjAcc ItemLayAcc = HDRLayAcc[LAY_hdr_item$(i)];

		ItemLayAcc.SetDisp(i < ItemCount);

		if (i < ItemCount)
		{
			SettingObjList->AddObj(ItemLayAcc);
		}
	}

	if (ActiveCategory == GfMenuOptionsCategory_HDR)
	{
		SetupInputSelect(HDRLayAcc, SettingObjList);
	}
}

void GfMenuObjOptions::SetItemBaseDisp(GfMenuOptionsCategory InCategory, uint32 InIndex, bool bInEnable)
{
	ui::Name Name;

	switch (InCategory)
	{
		case GfMenuOptionsCategory_Camera:
			Name = IMG_cam_item_base$(InIndex);
			break;
		case GfMenuOptionsCategory_Sound:
			Name = IMG_snd_item_base$(InIndex);
			break;
		case GfMenuOptionsCategory_Display:
			Name = IMG_dis_item_base$(InIndex);
			break;
		case GfMenuOptionsCategory_Game:
			Name = IMG_gam_item_base$(InIndex);
			break;
		case GfMenuOptionsCategory_GameDLC:
			Name = IMG_gam_dlc_item_base$(InIndex);
			break;
		case GfMenuOptionsCategory_Difficulty:
			Name = IMG_dif_item_base$(InIndex);
			break;
		case GfMenuOptionsCategory_HDR:
			Name = IMG_hdr_item_base$(InIndex);
			break;
	}

	RootAcc[Name].SetAlpha(bInEnable ? 1.0f : 0.0f);
}

bool GfMenuObjOptions::SeqRestartNotice()
{
	if (ResetDefaultCallContext->IsActive())
	{
		return false;
	}

	GfMenuCommonTextWindowParams Params;

	Params.DialogType = GfMenuCommonTextDialogType_Ok;
	Params.Text = ui::Str(menu_pc_ms, GfMenuPcMsgId_RestartNotice);
	Params.OkText = ui::Str(menu_cmnwindow, MNU_CmnWindow_select_ok_txt(GfMenuCommonWindowId_AdvancedDifficultyUnable));

	GfMenuManager::OpenCommonWindow(Params);

	return true;
}

bool GfMenuObjOptions::SeqSave()
{
	DisableInput(RootAcc[LAY_submenu]);

	GfMenuObjMainMenu::SetCloseKeyEnable(false);

	SaveReqHandle = GfReqCommand::ReqSaveOptions();

	GfMenuObjFade::DispSaving(true, 0);

	return true;
}

bool GfMenuObjOptions::SeqSaveWait()
{
	if (GfReqManager::IsValid(SaveReqHandle))
	{
		return false;
	}

	SaveReqHandle = GfReqHandle();

	GfMenuObjFade::DispSaving(false, 0);

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	TermCallContext(MainLayAcc);

	MainLayAcc.SetTerm();

	GfMenuObjMainMenu::SetCloseKeyEnable(true);

	EnableInput(RootAcc[LAY_submenu]);

	return true;
}

void GfMenuObjOptions::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Terminate::EventType:
		{
			GfOptionsData& OptionsData = GfSaveDataUtil::GetValidOptionsData();

			if (This->ActiveCategory != GfMenuOptionsCategory(-1))
			{
				ConvertSettingsToSaveData(This->ActiveCategory, This->Settings, This->NewOptionsData);
			}

			This->NewOptionsData.WindowMode = ml::Device::Get().IsFullscreen() ? 2 : 1;
			This->NewOptionsData.VolumeEventVoice = mm::Math::Trunc(This->NewOptionsData.VolumeEventCutscene * 0.875f);
			This->NewOptionsData.VolumeEventSe = This->NewOptionsData.VolumeEventVoice;
			This->NewOptionsData.VolumeGameBgm = This->NewOptionsData.VolumeEventBgm;
			This->NewOptionsData.VolumeEnemyVoice = This->NewOptionsData.VolumePlayerVoice;
			This->NewOptionsData.VolumeGameWeather = This->NewOptionsData.VolumeGameEnv;
			This->NewOptionsData.VolumeMenuBgm = This->NewOptionsData.VolumeSystem;

			if (not mm::Mem::Equals(&OptionsData, &This->NewOptionsData, sizeof(GfOptionsData)))
			{
				OptionsData = This->NewOptionsData;

				GfSaveDataUtil::ApplyOptionsData();

				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjOptions::SeqSave);
				This->Sequence.Call(&GfMenuObjOptions::SeqSaveWait);

				SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 0);
			}
			else
			{
				SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 2);
			}

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				TermCallContext(MainLayAcc);

				MainLayAcc.SetTerm();
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjOptions::SubMenuListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SubMenuLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SubMenuLayAcc.SetDisp(false);

			DisableInput(SubMenuLayAcc);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(SubMenuLayAcc);
			}
			else if (Event.Param == 2)
			{
				SubMenuLayAcc.SetDisp(false);

				if (bOpen)
				{
					SubMenuLayAcc.SetTerm();
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index == NO_INDEX)
			{
				break;
			}

			if (Event.PrevIndex != NO_INDEX)
			{
				SubMenuLayAcc[IMG_submenu_item_sel$(Event.PrevIndex)].SetDisp(false);
			}

			SubMenuLayAcc[IMG_submenu_item_sel$(Event.Index)].SetDisp(true);

			This->SubMenuObjList->SetIndex(Event.Index);

			StartControl(This->SubMenuObjList->GetSelectObj(), GfMenuControlBuilder()
				.Motion("cmn_fade_emotion", "fade_in_select")
				.StartDefault());

			ui::ObjAcc CategoryIndexTxtAcc;
			uint32 DescriptionMsgId = 0;

			switch (GfMenuOptionsCategory(Event.Index))
			{
				case GfMenuOptionsCategory_Camera:
					CategoryIndexTxtAcc = This->RootAcc[TXT_cam_index];
					DescriptionMsgId = GfMenuDescMsgId_CameraSettings;
					break;
				case GfMenuOptionsCategory_Sound:
					CategoryIndexTxtAcc = This->RootAcc[TXT_snd_index];
					DescriptionMsgId = GfMenuDescMsgId_SoundSettings;
					break;
				case GfMenuOptionsCategory_Display:
					CategoryIndexTxtAcc = This->RootAcc[TXT_dis_index];
					DescriptionMsgId = GfMenuDescMsgId_DisplaySettings;
					break;
				case GfMenuOptionsCategory_Game:
					CategoryIndexTxtAcc = This->RootAcc[TXT_gam_index];
					DescriptionMsgId = GfMenuDescMsgId_GameSettings;
					break;
				case GfMenuOptionsCategory_GameDLC:
					CategoryIndexTxtAcc = This->RootAcc[TXT_gam_dlc_index];
					DescriptionMsgId = GfMenuDescMsgId_GameSettings;
					break;
				case GfMenuOptionsCategory_Difficulty:
					CategoryIndexTxtAcc = This->RootAcc[TXT_dif_index];
					DescriptionMsgId = GfMenuDescMsgId_GameSettings;
					break;
			}

			if (CategoryIndexTxtAcc)
			{
				SubMenuLayAcc[TXT_submenu_index].SetText(CategoryIndexTxtAcc.GetText());

				if (DescriptionMsgId)
				{
					SubMenuLayAcc[TXT_submenu_info].SetText(ui::Str(menu_sub_contents_ms, MNU_Msg_MenuDescription_name(DescriptionMsgId)));
				}
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (Event.SelectIndex != NO_INDEX and Event.SelectIndex < (int32)This->SubMenuObjList->GetSize())
				{
					GfMenuOptionsCategory Category = GfMenuOptionsCategory(Event.SelectIndex);

					if (Category == GfMenuOptionsCategory_Game and This->bAdvancedGameOption)
					{
						Category = GfMenuOptionsCategory_GameDLC;
					}

					if (ui::ObjHandle ListHandle = SubMenuLayAcc.SearchSibling(CategoryLayoutNames[Category]))
					{
						SendEvent(SubMenuLayAcc, GfMenuObjEvent_Close());
						SendEvent(ListHandle, GfMenuObjEvent_Open());
						DisableInput(SubMenuLayAcc);

						GfMenuObjOperationInfo::Remove(SubMenuLayAcc);
						GfMenuObjUtil::PlaySeConfirm();
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (This->bTitle)
				{
					GfMenuObjOperationInfo::Close();

					CloseFSLayer(SubMenuLayAcc, false, false);
				}
				else
				{
					ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
				}

				DisableInput(SubMenuLayAcc);

				GfMenuObjOperationInfo::Remove(SubMenuLayAcc);
				GfMenuObjUtil::PlaySeCancel();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SetCommonFadeIn(SubMenuLayAcc[LAY_submenu_base], GfMenuCommonFadeType_Alpha);
			SetCommonFadeIn(SubMenuLayAcc[LAY_submenu_main], GfMenuCommonFadeType_Right, 1, SubMenuLayAcc);
			ResetInputSelect(SubMenuLayAcc);
			SetupInputSelect(SubMenuLayAcc, This->SubMenuObjList);

			GfMenuObjOperationInfo::Add(SubMenuLayAcc);
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_ChooseOption, This->GuideType);

			SubMenuLayAcc.SetDisp(true);

			This->bRestartNotice = false;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(SubMenuLayAcc[LAY_submenu_base], GfMenuCommonFadeType_Alpha);
			SetCommonFadeOut(SubMenuLayAcc[LAY_submenu_main], GfMenuCommonFadeType_Right, 2, SubMenuLayAcc);
			DisableInput(SubMenuLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjOptions::ListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			for (uint32 i = 0; i < GfMenuOptionsCategory_COUNT; ++i)
			{
				if (ListLayAcc.GetNameHash() == CategoryLayoutNames[i].NameHash)
				{
					Category = GfMenuOptionsCategory(i);

					break;
				}
			}

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (not Event.Param)
			{
				break;
			}

			if (Event.Param == 1)
			{
				if (This->Cursor)
				{
					ResetInputSelect(ListLayAcc);
					SetupInputSelect(ListLayAcc, This->SettingObjList);

					if (Category == GfMenuOptionsCategory_Game and This->SettingObjList->GetSize() == 1)
					{
						SetInputPadHideSelect(ListLayAcc, true);
					}

					This->Cursor->SetDisp(true);
				}

				EnableInput(ListLayAcc);

				GfMenuObjOperationInfo::Add(ListLayAcc);
				GfMenuObjOperationInfo::SetActionEnable(ListLayAcc, ui::InputActionType_Action4, false);

				SendEvent(This->SettingsHandle, GfMenuObjEvent_Open());
			}
			else
			{
				ListLayAcc.SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Category == GfMenuOptionsCategory_Brightness)
			{
				This->UpdateInfo(Category, Event.Index);
			}
			else
			{
				if (Event.Index != NO_INDEX and This->SettingObjList->GetSize())
				{
					This->SettingObjList->SetIndex(Event.Index);

					if (Event.PrevIndex != NO_INDEX)
					{
						This->SetItemBaseDisp(Category, Event.PrevIndex, true);
					}

					This->SetItemBaseDisp(Category, Event.Index, false);
					This->UpdateInfo(Category, Event.Index);

					if (mm::OneOf(Category, GfMenuOptionsCategory_Game, GfMenuOptionsCategory_GameDLC))
					{
						This->UpdateAdvancedDifficultySetting();
					}
					else if (Category == GfMenuOptionsCategory_Display)
					{
						This->UpdateHDRDetail();
					}
				}
			}

			This->InvalidListSettingItems.Clear();

			if (mm::OneOf(Category, GfMenuOptionsCategory_Game, GfMenuOptionsCategory_GameDLC) and Event.Index == 0 and not This->bAdvancedDifficulty)
			{
				This->InvalidListSettingItems.Add(3);
				This->InvalidListSettingItems.Add(4);
			}
			else if (Event.Index != NO_INDEX and Event.Index == GetLanguageIndex(Category))
			{
				for (uint32 i = 0; i < mm::CountOf(LanguageValues); ++i)
				{
					if (not fw::Language::IsSupportTextLanguage(LanguageValues[i]))
					{
						This->InvalidListSettingItems.Add(i + 1);
					}
				}
			}
			else if (Category == GfMenuOptionsCategory_Display and Event.Index == GfMenuOptionsDisplayItem_UpscalingMethod)
			{
				ml::SceneAccSystem SystemAcc;

				if (not SystemAcc.IsSupportUpscaleMethod(ml::DrUpscaleMethod_DLSS))
				{
					This->InvalidListSettingItems.Add(ml::DrUpscaleMethod_DLSS + 1);
				}

				if (not SystemAcc.IsSupportUpscaleMethod(ml::DrUpscaleMethod_FSR))
				{
					This->InvalidListSettingItems.Add(ml::DrUpscaleMethod_FSR + 1);
				}
			}
			else if (Category == GfMenuOptionsCategory_Display and Event.Index == GfMenuOptionsDisplayItem_FrameGeneration)
			{
				if (not grlib::Device::Get().IsSupportFrameGeneration(grlib::FrameGenerationMethod_DLSS))
				{
					This->InvalidListSettingItems.Add(grlib::FrameGenerationMethod_DLSS + 1);
				}

				if (not grlib::Device::Get().IsSupportFrameGeneration(grlib::FrameGenerationMethod_FSR))
				{
					This->InvalidListSettingItems.Add(grlib::FrameGenerationMethod_FSR + 1);
				}
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				ConvertSettingsToSaveData(Category, This->Settings, This->NewOptionsData);

				This->ActiveCategory = GfMenuOptionsCategory(-1);

				SendEvent(ListLayAcc, GfMenuObjEvent_Close());

				ui::Name BackObjName;

				if (Category == GfMenuOptionsCategory_Difficulty)
				{
					BackObjName = This->bAdvancedGameOption ? LAY_gam_dlc : LAY_gam;
				}
				else if (mm::OneOf(Category, GfMenuOptionsCategory_Brightness, GfMenuOptionsCategory_HDR))
				{
					BackObjName = LAY_dis;
				}
				else
				{
					BackObjName = LAY_submenu;
				}

				SendEvent(ListLayAcc.SearchSibling(BackObjName), GfMenuObjEvent_Open());
				DisableInput(ListLayAcc);

				GfMenuObjOperationInfo::Remove(ListLayAcc);

				SendEvent(This->SettingsHandle, GfMenuObjEvent_Close());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				if (Event.SelectIndex != NO_INDEX and Event.SelectIndex < (int32)This->Settings.GetSize())
				{
					GfMenuOptionsSettingInfo& SettingInfo = This->Settings[Event.SelectIndex];
					uint8 NewLevel = SettingInfo.Level + 1;

					if (not SettingInfo.bEnable)
					{
						GfMenuObjUtil::PlaySeError();
					}
					else if (SettingInfo.Type == GfMenuOptionsSettingType_Slider)
					{
						if (NewLevel <= SettingInfo.MaxLevel)
						{
							SettingInfo.Level = NewLevel;

							This->UpdateSettings(Category);

							GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
						}
						else
						{
							SettingInfo.Level = SettingInfo.MaxLevel;

							This->UpdateSettings(Category);

							GfMenuObjUtil::PlaySeError();
						}
					}
					else if (SettingInfo.Type == GfMenuOptionsSettingType_Toggle)
					{
						if (NewLevel <= SettingInfo.MaxLevel)
						{
							SettingInfo.Level = NewLevel;
						}
						else
						{
							SettingInfo.Level = 1;
						}

						This->UpdateSettings(Category);

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
					else if (SettingInfo.Type == GfMenuOptionsSettingType_List)
					{
						while (true)
						{
							if (NewLevel > SettingInfo.MaxLevel)
							{
								NewLevel = 1;
							}

							if (This->InvalidListSettingItems.Contains(NewLevel))
							{
								NewLevel++;
							}
							else
							{
								break;
							}
						}

						SettingInfo.Level = NewLevel;

						This->UpdateSettings(Category);

						if (Event.SelectIndex == GetRestartItemIndex(Category))
						{
							This->ShowRestartNotice(Category);
						}

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				if (Event.SelectIndex != NO_INDEX and Event.SelectIndex < (int32)This->Settings.GetSize())
				{
					GfMenuOptionsSettingInfo& SettingInfo = This->Settings[Event.SelectIndex];
					uint8 NewLevel = SettingInfo.Level - 1;

					if (not SettingInfo.bEnable)
					{
						GfMenuObjUtil::PlaySeError();
					}
					else if (SettingInfo.Type == GfMenuOptionsSettingType_Slider)
					{
						if (SettingInfo.Level > SettingInfo.MinLevel)
						{
							SettingInfo.Level = NewLevel;

							This->UpdateSettings(Category);

							GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
						}
						else
						{
							SettingInfo.Level = SettingInfo.MinLevel;

							This->UpdateSettings(Category);

							GfMenuObjUtil::PlaySeError();
						}
					}
					else if (SettingInfo.Type == GfMenuOptionsSettingType_Toggle)
					{
						if (NewLevel > 0)
						{
							SettingInfo.Level = NewLevel;
						}
						else
						{
							SettingInfo.Level = SettingInfo.MaxLevel;
						}

						This->UpdateSettings(Category);

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
					else if (SettingInfo.Type == GfMenuOptionsSettingType_List)
					{
						while (true)
						{
							if (NewLevel <= 0)
							{
								NewLevel = SettingInfo.MaxLevel;
							}

							if (This->InvalidListSettingItems.Contains(NewLevel))
							{
								--NewLevel;
							}
							else
							{
								break;
							}
						}

						SettingInfo.Level = NewLevel;

						This->UpdateSettings(Category);

						if (Event.SelectIndex == GetRestartItemIndex(Category))
						{
							This->ShowRestartNotice(Category);
						}

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action3)
			{
				This->ResetDefaultCallContext->Reset();

				GfMenuObjCommonText::Open(This->ResetDefaultCallContext, GfMenuCommonWindowId_RestoreToDefault, false);

				SetCallContextEventHandler(This->ResetDefaultCallContext, ListLayAcc);
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				if (This->bAdvancedDifficulty and mm::OneOf(Category, GfMenuOptionsCategory_Game, GfMenuOptionsCategory_GameDLC))
				{
					if (This->bTitle)
					{
						GfMenuObjUtil::PlaySeError();
						GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_AdvancedDifficultyUnable);
					}
					else
					{
						ConvertSettingsToSaveData(Category, This->Settings, This->NewOptionsData);

						This->ActiveCategory = GfMenuOptionsCategory(-1);

						SendEvent(ListLayAcc, GfMenuObjEvent_Close());
						SendEvent(ListLayAcc.SearchSibling(LAY_dif), GfMenuObjEvent_Open());
						DisableInput(ListLayAcc);

						GfMenuObjOperationInfo::Remove(ListLayAcc);
						GfMenuObjUtil::PlaySeConfirm();
					}
				}
				else if (Category == GfMenuOptionsCategory_Display and Event.SelectIndex == GfMenuOptionsDisplayItem_HDR)
				{
					bool bHDR = This->Settings[GfMenuOptionsDisplayItem_HDR].Level == 2;

					ConvertSettingsToSaveData(Category, This->Settings, This->NewOptionsData);

					This->ActiveCategory = GfMenuOptionsCategory(-1);

					SendEvent(ListLayAcc, GfMenuObjEvent_Close());
					SendEvent(ListLayAcc.SearchSibling(bHDR ? LAY_hdr : LAY_bri), GfMenuObjEvent_Open());
					DisableInput(ListLayAcc);

					GfMenuObjOperationInfo::Remove(ListLayAcc);
					GfMenuObjUtil::PlaySeConfirm();
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SetCommonFadeIn(ListLayAcc, GfMenuCommonFadeType_Right, 1);

			if (Category == GfMenuOptionsCategory_Brightness)
			{
				SetCommonFadeIn(This->RootAcc[LAY_disp_preview], GfMenuCommonFadeType_Alpha, 0);
			}

			This->Cursor = nullptr;

			ConvertSaveDataToSettings(Category, This->NewOptionsData, This->Settings);

			ui::ObjHandle CursorHandle;

			switch (Category)
			{
				case GfMenuOptionsCategory_Camera:
				{
					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_CameraSettings, This->GuideType);

					CursorHandle = ListLayAcc[LAY_cam_item_cursor];

					This->SettingObjList->Clear();
					This->SettingObjList->PickupObj(ListLayAcc, LAY_cam_item$);
					This->InfoSheet = MNU_OptionCamera;
					This->InfoTxtHandle = ListLayAcc[TXT_cam_info];
					This->SettingsHandle = ListLayAcc.SearchSibling(LAY_cam_setting);

					break;
				}
				case GfMenuOptionsCategory_Sound:
				{
					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SoundSettings, This->GuideType);

					CursorHandle = ListLayAcc[LAY_snd_item_cursor];

					This->SettingObjList->Clear();
					This->SettingObjList->PickupObj(ListLayAcc, LAY_snd_item$);

					if (not GfMenuManager::IsEnableVoiceChange())
					{
						uint32 VoiceSettingIndex = This->SettingObjList->GetSize() - 1;
						ui::ObjAcc ItemLayAcc(This->SettingObjList->GetObj(VoiceSettingIndex));

						ItemLayAcc.SetDisp(false);

						This->SettingObjList->RemoveContents(VoiceSettingIndex);
					}

					This->InfoSheet = MNU_OptionSound;
					This->InfoTxtHandle = ListLayAcc[TXT_snd_info];
					This->SettingsHandle = ListLayAcc.SearchSibling(LAY_snd_setting);

					break;
				}
				case GfMenuOptionsCategory_Display:
				{
					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_DisplaySettings, This->GuideType);

					CursorHandle = ListLayAcc[LAY_dis_item_cursor];

					This->SettingObjList->Clear();
					This->SettingObjList->PickupObj(ListLayAcc, LAY_dis_item$);
					This->InfoSheet = nullptr;
					This->InfoTxtHandle = ListLayAcc[TXT_dis_info];
					This->SettingsHandle = ListLayAcc.SearchSibling(LAY_dis_setting);

					break;
				}
				case GfMenuOptionsCategory_Game:
				{
					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_GameSettings, This->GuideType);

					CursorHandle = ListLayAcc[LAY_gam_item_cursor];

					This->SettingObjList->Clear();
					This->SettingObjList->PickupObj(ListLayAcc, LAY_gam_item$);

					if (not GfGameManager::IsBattleChallengeInstalled())
					{
						uint32 SpecialBgmIndex = GetLanguageIndex(Category);
						ui::ObjAcc ItemLayAcc(This->SettingObjList->GetObj(SpecialBgmIndex));
						ui::ObjAcc LanguageLayAcc(This->SettingObjList->GetObj(SpecialBgmIndex + 1));

						LanguageLayAcc.SetPosition(ItemLayAcc.GetPosition());
						ItemLayAcc.SetDisp(false);

						This->SettingObjList->RemoveContents(SpecialBgmIndex);
					}

					This->InfoSheet = MNU_OptionGame;
					This->InfoTxtHandle = ListLayAcc[TXT_gam_info];
					This->SettingsHandle = ListLayAcc.SearchSibling(LAY_gam_setting);

					break;
				}
				case GfMenuOptionsCategory_GameDLC:
				{
					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_GameSettings, This->GuideType);

					CursorHandle = ListLayAcc[LAY_gam_dlc_item_cursor];

					This->SettingObjList->Clear();
					This->SettingObjList->PickupObj(ListLayAcc, LAY_gam_dlc_item$);
					This->InfoSheet = MNU_OptionGameDlc;
					This->InfoTxtHandle = ListLayAcc[TXT_gam_dlc_info];
					This->SettingsHandle = ListLayAcc.SearchSibling(LAY_gam_setting);

					break;
				}
				case GfMenuOptionsCategory_Difficulty:
				{
					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_GameSettings, This->GuideType);

					CursorHandle = ListLayAcc[LAY_dif_item_cursor];

					This->SettingObjList->Clear();
					This->SettingObjList->PickupObj(ListLayAcc, LAY_dif_item$);

					while (This->SettingObjList->GetSize() > This->Settings.GetSize())
					{
						uint32 SettingIndex = This->SettingObjList->GetSize() - 1;
						ui::ObjAcc ItemLayAcc(This->SettingObjList->GetObj(SettingIndex));

						ItemLayAcc.SetDisp(false);

						This->SettingObjList->RemoveContents(SettingIndex);
					}

					This->InfoSheet = MNU_OptionGameDif;
					This->InfoTxtHandle = ListLayAcc[TXT_dif_info];
					This->SettingsHandle = ListLayAcc.SearchSibling(LAY_gam_setting);

					break;
				}
				case GfMenuOptionsCategory_Brightness:
				{
					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_DisplaySettings, This->GuideType);

					This->InfoSheet = MNU_OptionDisp;
					This->InfoTxtHandle = ListLayAcc[TXT_dis_info];
					This->SettingsHandle = ListLayAcc.SearchSibling(LAY_dis_setting);

					break;
				}
				case GfMenuOptionsCategory_HDR:
				{
					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_DisplaySettings, This->GuideType);

					CursorHandle = ListLayAcc[LAY_hdr_item_cursor];

					This->SettingObjList->Clear();
					This->UpdateHDRItems();
					This->InfoSheet = nullptr;
					This->InfoTxtHandle = ListLayAcc[TXT_dis_info];
					This->SettingsHandle = ListLayAcc.SearchSibling(LAY_dis_setting);

					break;
				}
			}

			if (CursorHandle)
			{
				ui::ControlCursorSelectParams CursorParams;

				CursorParams.Type = ui::ControlCursorSelectType_Center;
				CursorParams.bDockAbsolute = true;

				This->Cursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), CursorHandle, CursorParams, This->SettingObjList);
			}
			else
			{
				SetupInputSelect(ListLayAcc, 0, 1);
			}

			if (This->InfoTxtHandle)
			{
				This->UpdateInfo(Category, 0);
			}

			This->UpdateSettings(Category);
			This->ActiveCategory = Category;
			This->UpdateHDRDetail();

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->Cursor)
			{
				This->SetItemBaseDisp(Category, This->SettingObjList->GetIndex(), true);
				This->Cursor->SetDisp(false);

				mm::SafeRelease(This->Cursor);
			}

			SetCommonFadeOut(ListLayAcc, GfMenuCommonFadeType_Right, 2);

			if (Category == GfMenuOptionsCategory_Brightness)
			{
				SetCommonFadeOut(This->RootAcc[LAY_disp_preview], GfMenuCommonFadeType_Alpha, 0);
			}

			DisableInput(ListLayAcc);

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Result.Value1 == 0 and Event.Result.Value2 == 0)
			{
				if (Event.Id == This->ResetDefaultCallContext->GetId())
				{
					uint32 RestartItemIndex = GetRestartItemIndex(Category);
					uint8 RestartItemLevel = RestartItemIndex != NO_INDEX ? This->Settings[RestartItemIndex].Level : 0;

					GetDefaultSettings(Category, This->Settings, false);

					if (RestartItemIndex != NO_INDEX and This->Settings[RestartItemIndex].Level != RestartItemLevel)
					{
						if (This->bTitle)
						{
							This->ShowRestartNotice(Category);
						}
						else
						{
							This->Settings[RestartItemIndex].Level = RestartItemLevel;
						}
					}

					This->UpdateSettings(Category);
				}
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjOptions::SettingsListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SettingsLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SettingsLayAcc.SetDisp(false);

			DisableInput(SettingsLayAcc);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SettingsLayAcc.SetDisp(true);

			EnableInput(SettingsLayAcc);

			GfMenuObjOperationInfo::Add(SettingsLayAcc);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SettingsLayAcc.SetDisp(false);

			DisableInput(SettingsLayAcc);

			GfMenuObjOperationInfo::Remove(SettingsLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
