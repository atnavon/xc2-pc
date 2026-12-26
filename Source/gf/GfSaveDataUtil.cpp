#include "GfSaveDataUtil.h"

#include "GfDataAoc.h"
#include "GfDataBlade.h"
#include "GfDataDifficulty.h"
#include "GfDataDriver.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfDataUtil.h"
#include "GfFieldTime.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGamePlayerCamera.h"
#include "GfGameSave.h"
#include "GfGameScene.h"
#include "GfManager.h"
#include "GfMenuManager.h"
#include "GfObjAcc.h"
#include "GfSaveData.h"
#include "GfSoundManager.h"

#include "fw/Language.h"

#include "tl/TitleMain.h"

GfOptionsData& GfSaveDataUtil::GetValidOptionsData()
{
	if (GfManager::IsExecModeTheater() or GfManager::IsExecModeTitle())
	{
		if (tl::TitleMain* TitleMain = tl::TitleMain::GetPtr())
		{
			return *TitleMain->GetOptionsBuffer();
		}
	}

	return GfDataManager::GetOptionsData();
}

void GfSaveDataUtil::InitOptionsData(GfOptionsData& InOptionsData)
{
	mm::Construct(&InOptionsData);

	InOptionsData.CameraGradientCorrection = 1;

	GfSoundMasterVolume MasterVolume;

	InOptionsData.ScreenBrightness = 128;
	InOptionsData.VoiceLanguage = 1;
	InOptionsData.Subtitles = 0;
	InOptionsData.VolumeEventVoice = mm::Math::Trunc(MasterVolume.EventVoice * UINT8_MAX);
	InOptionsData.VolumeEventCutscene = mm::Math::Trunc(MasterVolume.EventCutscene * UINT8_MAX);
	InOptionsData.VolumeEventBgm = mm::Math::Trunc(MasterVolume.EventBgm * UINT8_MAX);
	InOptionsData.VolumeEventSe = mm::Math::Trunc(MasterVolume.EventSe * UINT8_MAX);
	InOptionsData.VolumeGameBgm = mm::Math::Trunc(MasterVolume.GameBgm * UINT8_MAX);
	InOptionsData.VolumeGameEnv = mm::Math::Trunc(MasterVolume.GameEnv * UINT8_MAX);
	InOptionsData.VolumeGameWeather = mm::Math::Trunc(MasterVolume.GameWeather * UINT8_MAX);
	InOptionsData.VolumeGameSe = mm::Math::Trunc(MasterVolume.GameSe * UINT8_MAX);
	InOptionsData.VolumePlayerVoice = mm::Math::Trunc(MasterVolume.PlayerVoice * UINT8_MAX);
	InOptionsData.VolumeEnemyVoice = mm::Math::Trunc(MasterVolume.EnemyVoice * UINT8_MAX);
	InOptionsData.VolumeNarratorVoice = mm::Math::Trunc(MasterVolume.NarratorVoice * UINT8_MAX);
	InOptionsData.VolumeSystem = mm::Math::Trunc(MasterVolume.System * UINT8_MAX);
	InOptionsData.VolumeMenuBgm = mm::Math::Trunc(MasterVolume.MenuBgm * UINT8_MAX);

	InOptionsData.SpecialBgm = 0;
	InOptionsData.AutoBattle = 0;
	InOptionsData.AutoButtonChallenges = 0;
	InOptionsData.EnemyAggression = 0;

	GfDataDifficulty::SetDifficulty(InOptionsData, GfGameDifficulty_Normal);
}

void GfSaveDataUtil::ApplyOptionsData()
{
	const GfOptionsData& OptionsData = GetValidOptionsData();

	GfMenuManager::ApplyOptionsData(OptionsData);

	if (GfMenuManager::IsEnableVoiceChange())
	{
		fw::Language::SetVoiceLanguage(OptionsData.VoiceLanguage == 0 ? fw::LanguageType_GB : fw::LanguageType_JP);
	}

	GfSoundManager::SetupGame();
}

void GfSaveDataUtil::SetTitleSaveData(const GfSaveData& InSaveData)
{
	if (tl::TitleMain* TitleMain = tl::TitleMain::GetPtr())
	{
		*TitleMain->GetSaveBuffer() = InSaveData;
	}
}

void GfSaveDataUtil::SetupSaveData(GfSaveData& InSaveData)
{
	InSaveData.System = GfDataManager::GetSystemData();
	InSaveData.Game = GfDataManager::GetGameData();

	InSaveData.Game.GameVersion = GF_GAME_VERSION;

	for (uint32 i = GfDataAocType_QuestsPack; i < GfDataAocType_COUNT; ++i)
	{
		InSaveData.Game.AocInstalled[i] = GfDataAoc::IsInstalled((GfDataAocType)i);
	}

	if (GfDataUtil::GetScenario() > GF_SCENARIO(10, 42) or GfDataManager::GetGameData().bEndGameSave)
	{
		if (InSaveData.Game.GameClearCount < 9999)
		{
			InSaveData.Game.GameClearCount++;
		}

		InSaveData.Game.bEndGameSave = true;

		GfDataFlags::Set(InSaveData.Game.Flags, GfFlag16_Scenario, GF_SCENARIO(10, 32));

		if (tl::TitleMain* TitleMain = tl::TitleMain::GetPtr())
		{
			struct KeepFlagRange
			{
				uint32 Size;
				uint32 Start;
				uint32 Count;
			};

			static const KeepFlagRange KeepFlagRanges[] =
			{
				{ 2, GfFlag2_ScenarioQuestChildState_Start, 1000 },
				{ 2, GfFlag2_ScenarioQuestState_Start, 30 },
				{ 1, GfFlag1_StoryTaskComplete_Start, 600 },
				{ 1, GfFlag1_AchievementTaskComplete_Start, 1200 },
				{ 1, GfFlag1_MissionComplete_Start, 4000 },
				{ 1, GfFlag1_MapPartDisp_Start, 1024 },
				{ 1, GfFlag1_MapPartAnimReverse_Start, 1024 },
				{ 1, GfFlag1_MapGimmickSolved_Start + 1, 1600 },
				{ 1, GfFlag1_ElevatorComplete_Start + 1, 160 },
				{ 2, GfFlag2_Door_Start + 1, 1600 },
				{ 8, GfFlag8_QuestSuppressCount_Start, 1500 },
			};

			const GfGameData& TitleGameData = TitleMain->GetSaveBuffer()->Game;

			for (const KeepFlagRange& Range : KeepFlagRanges)
			{
				for (uint32 i = 0; i < Range.Count; ++i)
				{
					GfDataFlags::SetSize(InSaveData.Game.Flags, Range.Size, Range.Start + i, GfDataFlags::GetSize(TitleGameData.Flags, Range.Size, Range.Start + i));
				}
			}

			InSaveData.Game.ScenarioQuestHandle = TitleGameData.ScenarioQuestHandle;
			InSaveData.Game.SelectQuestHandle = TitleGameData.SelectQuestHandle;

			for (uint32 i = 0; i < mm::CountOf(InSaveData.Game.OrderParentQuestHandles); ++i)
			{
				InSaveData.Game.OrderParentQuestHandles[i] = TitleGameData.OrderParentQuestHandles[i];
			}

			InSaveData.Game.OrderParentQuestCount = TitleGameData.OrderParentQuestCount;
			InSaveData.Game.ChapterSaveScenario = TitleGameData.ChapterSaveScenario;
			InSaveData.Game.ChapterSaveEventId = TitleGameData.ChapterSaveEventId;
		}

		uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(GfBladeId_Kubira_Powered);

		if (CreatorDriverId != 0 and GfDataBlade::GetCreatorDriverId(GfBladeId_Kubira) != CreatorDriverId)
		{
			GfDataBlade::SetCreatorDriverId(GfBladeId_Kubira, CreatorDriverId);
		}
	}
	else
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(i));
			mm::Vec3 DriverPosition;
			float DriverRotation;

			DriverObjAcc.GetObjPosRot(DriverPosition, DriverRotation);

			InSaveData.Game.Map.DriverPositions[i] = DriverPosition;
			InSaveData.Game.Map.DriverRotations[i] = mm::Vec3(0.0f, mm::Math::RadToDeg(DriverRotation), 0.0f);

			GfObjAcc BladeObjAcc(GfGameParty::GetHandleBlade(i));
			mm::Vec3 BladePosition;
			float BladeRotation;

			BladeObjAcc.GetObjPosRot(BladePosition, BladeRotation);

			InSaveData.Game.Map.BladePositions[i] = BladePosition;
			InSaveData.Game.Map.BladeRotations[i] = mm::Vec3(0.0f, mm::Math::RadToDeg(BladeRotation), 0.0f);
		}

		InSaveData.Game.Map.DriverPositions[0] = GfGameScene::GetEnableSavePos();
		InSaveData.Game.Map.MapJumpId = GfGameManager::GetMapJumpId();
		InSaveData.Game.Map.MapId = GfGameManager::GetMapId();

		InSaveData.Game.bEndGameSave = false;
		InSaveData.Game.CameraYaw = GfGamePlayerCamera::GetYaw();
		InSaveData.Game.CameraPitch = GfGamePlayerCamera::GetPitch();
		InSaveData.Game.CameraDistance = GfGamePlayerCamera::GetDistance();
		InSaveData.Game.CameraHeight = GfGamePlayerCamera::GetHeight();
		InSaveData.Game.CameraSide = GfGamePlayerCamera::GetSide();
		InSaveData.Game.bCameraManual = GfGamePlayerCamera::IsManual();
	}

	InSaveData.Game.GameTime = GfFieldTime::GetGameTime();
	InSaveData.Game.ElapsedTime = GfFieldTime::GetElapsedTime();
	InSaveData.Game.TimeStop = GfFieldTime::IsTimeStop();

	GfFieldTime::GetRealTime(InSaveData.System.SaveTime);
	GfFieldTime::GetRealTime(InSaveData.Game.SaveTime);
}

void GfSaveDataUtil::SetupOptionsData(GfOptionsData& InOptionsData)
{
	InOptionsData = GfDataManager::GetOptionsData();

	const GfSoundMasterVolume& MasterVolume = GfSoundManager::GetMasterVolume();

	InOptionsData.VolumeEventVoice = mm::Math::Trunc(MasterVolume.EventVoice * UINT8_MAX);
	InOptionsData.VolumeEventCutscene = mm::Math::Trunc(MasterVolume.EventCutscene * UINT8_MAX);
	InOptionsData.VolumeEventBgm = mm::Math::Trunc(MasterVolume.EventBgm * UINT8_MAX);
	InOptionsData.VolumeEventSe = mm::Math::Trunc(MasterVolume.EventSe * UINT8_MAX);
	InOptionsData.VolumeGameBgm = mm::Math::Trunc(MasterVolume.GameBgm * UINT8_MAX);
	InOptionsData.VolumeGameEnv = mm::Math::Trunc(MasterVolume.GameEnv * UINT8_MAX);
	InOptionsData.VolumeGameWeather = mm::Math::Trunc(MasterVolume.GameWeather * UINT8_MAX);
	InOptionsData.VolumeGameSe = mm::Math::Trunc(MasterVolume.GameSe * UINT8_MAX);
	InOptionsData.VolumePlayerVoice = mm::Math::Trunc(MasterVolume.PlayerVoice * UINT8_MAX);
	InOptionsData.VolumeEnemyVoice = mm::Math::Trunc(MasterVolume.EnemyVoice * UINT8_MAX);
	InOptionsData.VolumeNarratorVoice = mm::Math::Trunc(MasterVolume.NarratorVoice * UINT8_MAX);
	InOptionsData.VolumeSystem = mm::Math::Trunc(MasterVolume.System * UINT8_MAX);
	InOptionsData.VolumeMenuBgm = mm::Math::Trunc(MasterVolume.MenuBgm * UINT8_MAX);
	InOptionsData.TextLanguage = fw::Language::GetTextLanguage();
}

void GfSaveDataUtil::GetSaveDataMenuInfo(GfSaveDataMenuInfo& OutMenuInfo)
{
	tl::TitleMain* TitleMain = tl::TitleMain::GetPtr();
	const GfSaveData* SaveBuffer;

	if (TitleMain and TitleMain->GetSaveBuffer()->System.Magic == GF_SAVE_DATA_MAGIC)
	{
		SaveBuffer = TitleMain->GetSaveBuffer();
	}
	else
	{
		SaveBuffer = &GfGameSave::GetSaveData();
	}

	const GfGameData& GameData = SaveBuffer->Game;
	uint32 Scenario = GfDataUtil::GetScenario(GameData);

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		GfSaveDataMenuDriverInfo& DriverInfo = OutMenuInfo.Drivers[i];
		const GfPartyMemberData& MemberData = GameData.Party.Members[i];

		DriverInfo.DriverId = MemberData.DriverId;

		if (DriverInfo.DriverId)
		{
			const GfDriverData& DriverData = GfDataDriver::GetDriverData(GameData, DriverInfo.DriverId);

			DriverInfo.Level = DriverData.Level;
			DriverInfo.BladeSlot = DriverData.ActiveBladeSlot;

			for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
			{
				DriverInfo.BladeIds[j] = DriverData.BladeIds[j];
			}

			for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
			{
				if (DriverInfo.BladeIds[j] == GfBladeId_Homura)
				{
					if (GameData.bHikariCurrent)
					{
						DriverInfo.BladeIds[j] = GfBladeId_Hikari;

						if (DriverInfo.BladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
						{
							DriverInfo.BladeSlot = j;
						}
					}

					break;
				}
			}
		}
	}

	OutMenuInfo.SaveTime = GameData.SaveTime;
	OutMenuInfo.ElapsedTime = GameData.ElapsedTime;
	OutMenuInfo.Scenario = Scenario;

	if (Scenario)
	{
		OutMenuInfo.Chapter = Scenario / 1000;
	}
	else
	{
		OutMenuInfo.Chapter = 1;
	}

	OutMenuInfo.MapJumpId = GameData.Map.MapJumpId;
	OutMenuInfo.bInvalidSave = not GfManager::IsExistSaveData();
	OutMenuInfo.bEndGameSave = GameData.bEndGameSave;
}
