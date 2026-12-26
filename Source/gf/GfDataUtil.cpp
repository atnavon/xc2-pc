#include "GfDataUtil.h"

#include "GfBdat_CHR_Bl.h"
#include "GfDataAoc.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfManager.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

void GfDataUtil::InitializeSaveDataDriverAndBlade()
{
	GfGameData& GameData = GfDataManager::GetGameData();

	GfDataDriver::InitializeSaveData(GameData);
	GfDataBlade::InitializeSaveData(GameData);

	GfDataBlade::SetCreatorDriverId(GfBladeId_RexDummy, GfDriverId_Rex);
	GfDataBlade::SetCreatorDriverId(GfBladeId_Homura, GfDriverId_Rex);
	GfDataBlade::SetCreatorDriverId(GfBladeId_Hikari, GfDriverId_Rex);
	GfDataBlade::SetCreatorDriverId(GfBladeId_Pneuma, GfDriverId_Rex);
	GfDataBlade::SetCreatorDriverId(GfBladeId_Byakko, GfDriverId_Nia);
	GfDataBlade::SetCreatorDriverId(GfBladeId_HanaJS, GfDriverId_Tora);
	GfDataBlade::SetCreatorDriverId(GfBladeId_HanaJK, GfDriverId_Tora);
	GfDataBlade::SetCreatorDriverId(GfBladeId_HanaJD, GfDriverId_Tora);
	GfDataBlade::SetCreatorDriverId(GfBladeId_Suzaku, GfDriverId_Vandamme);
	GfDataBlade::SetCreatorDriverId(GfBladeId_Kagutsuchi, GfDriverId_Melef);
	GfDataBlade::SetCreatorDriverId(GfBladeId_Saika, GfDriverId_Sieg);
	GfDataBlade::SetCreatorDriverId(GfBladeId_Nia, GfDriverId_Rex);
	GfDataBlade::SetCreatorDriverId(GfBladeId_ShinDummy, GfDriverId_Shin);
	GfDataBlade::SetCreatorDriverId(GfBladeId_ShinDummy_Pc, GfDriverId_Shin_Pc);
	GfDataBlade::SetCreatorDriverId(GfBladeId_ShinDummy_Challenge, GfDriverId_Shin_Challenge);

	for (uint32 i = 0; i < GF_DRIVER_MAX; ++i)
	{
		uint32 DriverId = GfDataDriver::GetDriverId(i);

		for (uint32 j = 0; j < 3; ++j)
		{
			if (uint32 DefaultBladeId = GfDataDriver::GetDefaultBladeId(DriverId, j))
			{
				if (not GfDataBlade::GetCreatorDriverId(DefaultBladeId))
				{
					GfDataBlade::SetCreatorDriverId(DefaultBladeId, DriverId);

					if (DefaultBladeId == GfBladeId_Kubira_Powered)
					{
						GfDataBlade::SetCreatorDriverId(GfBladeId_Kubira, DriverId);
					}
				}
			}
		}
	}

	GfDataBlade::SetActivateDriver(GfBladeId_RexDummy, NO_INDEX, GfDriverId_Rex, 0);
}

uint32 GfDataUtil::GetScenario()
{
	return GetScenario(GfDataManager::GetGameData());
}

uint32 GfDataUtil::GetScenario(const GfGameData& InGameData)
{
	return GfDataFlags::Get(InGameData.Flags, GfFlag16_Scenario);
}

void GfDataUtil::SetScenario(uint32 InScenario)
{
	GfDataFlags::Set(GfFlag16_Scenario, InScenario);
}

uint32 GfDataUtil::GetSkipTravelMapJumpId()
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	return GameData.Map.MapJumpId;
}

uint32 GfDataUtil::GetSkipTravelMapId()
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	return GameData.Map.MapId;
}

void GfDataUtil::SetChapterSave(uint32 InEventId, uint32 InScenario)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	GameData.ChapterSaveScenario = InScenario;
	GameData.ChapterSaveEventId = InEventId;
}

bool GfDataUtil::IsStartChapterSave()
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	return GameData.ChapterSaveScenario == GetScenario(GameData) and GameData.ChapterSaveEventId;
}

bool GfDataUtil::IsInvalidAoc(const GfGameData& InGameData)
{
	static GfDataAocType CheckAocs[] =
	{
		GfDataAocType_QuestsPack,
		GfDataAocType_RareBladePack,
		GfDataAocType_ChallengeModePack,
	};

	for (uint32 i = 0; i < mm::CountOf(CheckAocs); ++i)
	{
		if (InGameData.AocInstalled[CheckAocs[i]] != 0 and not GfDataAoc::IsInstalled(CheckAocs[i]))
		{
			return true;
		}
	}

	return false;
}

void GfDataUtil::SetCameraYaw(float InYaw)
{
	GfDataManager::GetGameData().CameraYaw = InYaw;
}

float GfDataUtil::GetCameraYaw()
{
	return GfDataManager::GetGameData().CameraYaw;
}

void GfDataUtil::SetCameraPitch(float InPitch)
{
	GfDataManager::GetGameData().CameraPitch = InPitch;
}

float GfDataUtil::GetCameraPitch()
{
	return GfDataManager::GetGameData().CameraPitch;
}

void GfDataUtil::SetCameraDistance(float InDistance)
{
	GfDataManager::GetGameData().CameraDistance = InDistance;
}

float GfDataUtil::GetCameraDistance()
{
	return GfDataManager::GetGameData().CameraDistance;
}

void GfDataUtil::SetCameraHeight(float InHeight)
{
	GfDataManager::GetGameData().CameraHeight = InHeight;
}

float GfDataUtil::GetCameraHeight()
{
	return GfDataManager::GetGameData().CameraHeight;
}

void GfDataUtil::SetCameraSide(uint8 InSide)
{
	GfDataManager::GetGameData().CameraSide = InSide;
}

uint8 GfDataUtil::GetCameraSide()
{
	return GfDataManager::GetGameData().CameraSide;
}

void GfDataUtil::SetCameraManualMode(bool bInEnable)
{
	GfDataManager::GetGameData().bCameraManual = bInEnable;
}

bool GfDataUtil::IsCameraManualMode()
{
	return GfDataManager::GetGameData().bCameraManual;
}

uint32 GfDataUtil::GetMoney()
{
	return GfDataManager::GetGameData().Money;
}

void GfDataUtil::SetMoney(uint32 InMoney)
{
	GfDataManager::GetGameData().Money = mm::Math::Min(InMoney, GF_GOLD_MAX);
}

uint32 GfDataUtil::GetCoin()
{
	return GfDataManager::GetGameData().Coin;
}

void GfDataUtil::SetCoin(uint32 InCoins)
{
	GfDataManager::GetGameData().Coin = mm::Math::Min(InCoins, GF_COIN_MAX);
}

uint32 GfDataUtil::GetPcColiPriority(uint32 InFormationIndex)
{
	static uint32 PrioTable[] =
	{
		GfColiPrio_PartyMain1,
		GfColiPrio_PartyBuddy1,
		GfColiPrio_PartyMain2,
		GfColiPrio_PartyBuddy2,
		GfColiPrio_PartyMain3,
		GfColiPrio_PartyBuddy3,
	};

	return PrioTable[InFormationIndex];
}

void GfDataUtil::SetRandomInn()
{
	GfDataFlags::Set(GfFlag4_RandomInn, mm::ThreadRand::Int(16));
}

void GfDataUtil::SetWalkDistance(float InDistance)
{
	GfDataManager::GetGameData().WalkDistance = InDistance;
}

float GfDataUtil::GetWalkDistance()
{
	return GfDataManager::GetGameData().WalkDistance;
}

void GfDataUtil::SetSwimDistance(float InDistance)
{
	GfDataManager::GetGameData().SwimDistance = InDistance;
}

float GfDataUtil::GetSwimDistance()
{
	return GfDataManager::GetGameData().SwimDistance;
}
