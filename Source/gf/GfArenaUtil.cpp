#include "GfArenaUtil.h"

#include "GfArenaCommon.h"
#include "GfBdat_BTL_ChBtl.h"
#include "GfBdat_BTL_ChBtlWpnRev.h"
#include "GfBdat_FLD_ConditionList.h"
#include "GfBdat_FLD_ConditionNamed.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataObjAcc.h"
#include "GfGameCondition.h"
#include "GfGameParty.h"
#include "GfSaveData.h"
#include "GfSmallComPopup.h"

#include "bdat/Sheet.h"

#include "mm/InlineVector.h"

GfArenaData& GfArenaUtil::GetArenaData()
{
	return GfDataManager::GetGameData().Arena;
}

GfArenaChallengeData& GfArenaUtil::GetArenaChallengeData(uint32 InChallengeId)
{
	return GetArenaData().Challenges[InChallengeId];
}

GfArenaChallengeRecordData& GfArenaUtil::GetArenaChallengeRecordData(uint32 InChallengeId, GfGameDifficulty InDifficulty)
{
	return GetArenaChallengeData(InChallengeId).Records[InDifficulty];
}

uint32 GfArenaUtil::GetPlayEventId(uint32 InChallengeId)
{
	return BTL_ChBtl_Event(InChallengeId);
}

void GfArenaUtil::SetPlayEvent(uint32 InChallengeId)
{
	if (not InChallengeId)
	{
		return;
	}

	GetArenaChallengeRecordData(InChallengeId, GfGameDifficulty_Normal).bPlayEvent = true;
}

bool GfArenaUtil::IsPlayEvent(uint32 InChallengeId)
{
	if (not InChallengeId)
	{
		return false;
	}

	return GetArenaChallengeRecordData(InChallengeId, GfGameDifficulty_Normal).bPlayEvent;
}

void GfArenaUtil::SetupBattleChallengeList(mm::InlineVector<uint16, 128>& OutChallengeIds)
{
	OutChallengeIds.Clear();

	for (uint32 IterChallengeId : BTL_ChBtl)
	{
		OutChallengeIds.Add(IterChallengeId);
	}
}

void GfArenaUtil::ApplyChallengeStatus(mm::InlineVector<uint16, 128>& InChallengeIds)
{
	for (uint16 ChallengeId : InChallengeIds)
	{
		GfArenaChallengeData& ArenaChallengeData = GetArenaChallengeData(ChallengeId);

		if (ArenaChallengeData.State == GfArenaChallengeState_None)
		{
			if (GfGameCondition::IsCondition(BTL_ChBtl_Condition(ChallengeId)))
			{
				ArenaChallengeData.State = GfArenaChallengeState_Ready;
				ArenaChallengeData.bCondition = true;

				GfSmallComPopup::CreateNewBattleChallenge(ChallengeId);
			}
		}
		else
		{
			if (not ArenaChallengeData.bCondition)
			{
				if (GfGameCondition::IsCondition(BTL_ChBtl_Condition(ChallengeId)))
				{
					ArenaChallengeData.bCondition = true;
				}
			}
		}
	}
}

void GfArenaUtil::SetupBattleMapWeather(uint32 InChallengeId)
{
	if (uint32 MapJumpId = BTL_ChBtl_MapJump(InChallengeId))
	{
		uint32 MapId = GfDataMap::GetMapId(MapJumpId);
		GfWeatherData& WeatherData = GfDataMap::GetWeatherData(MapId);

		if (WeatherData.MapId == MapId)
		{
			uint32 Weather = BTL_ChBtl_Weather(InChallengeId);

			switch (Weather)
			{
				case 0:
					WeatherData.Preset = GfWeatherPreset_A;
					break;
				case 1:
					WeatherData.Preset = GfWeatherPreset_B;
					break;
				case 2:
					WeatherData.Preset = GfWeatherPreset_C;
					break;
				case 3:
					WeatherData.Preset = GfWeatherPreset_D;
					break;
				default:
					WeatherData.Preset = GfWeatherPreset_Default;
					break;
			}

			WeatherData.Elapsed = 0.0f;
			WeatherData.Duration = 100.0f;
		}
	}
}

void GfArenaUtil::SetupMenuInfoForClearTime(GfArenaChallengeRecordData& InRecordData, GfArenaMenuInfo& InMenuInfo, uint32 InClearTime)
{
	if (InRecordData.ClearTime == 0 or InClearTime < InRecordData.ClearTime)
	{
		InRecordData.ClearTime = InClearTime;
	}

	InMenuInfo.ClearTime = InClearTime;
}

void GfArenaUtil::SetupMenuInfoForScore(GfArenaChallengeRecordData& InRecordData, GfArenaMenuInfo& InMenuInfo, uint32 InScore)
{
	InRecordData.Score = mm::Math::Max(InRecordData.Score, InScore);
	InMenuInfo.Score = InScore;
}

void GfArenaUtil::SetupMenuInfoForEtherCube(GfArenaChallengeRecordData& InRecordData, GfArenaMenuInfo& InMenuInfo, uint32 InEtherCube)
{
	InRecordData.EtherCube = InEtherCube;
	InMenuInfo.EtherCube = InEtherCube;

	mm::Mem::Zero(InMenuInfo.BoxRates);

	uint32 BoxEtherCubeMin = 0;

	for (uint32 i = 0; i < mm::CountOf(InMenuInfo.BoxRates); ++i)
	{
		uint32 BoxEtherCubeMax = BTL_ChBtl_TresureNeed(InMenuInfo.ChallengeId, i);

		if (InEtherCube < BoxEtherCubeMax)
		{
			InMenuInfo.BoxRates[i] = mm::Math::Alpha(InEtherCube, BoxEtherCubeMin, BoxEtherCubeMax);

			break;
		}
		else
		{
			InMenuInfo.BoxRates[i] = 1.0f;
		}

		BoxEtherCubeMin = BoxEtherCubeMax;
	}
}

void GfArenaUtil::SetupDriverLimit(GfArenaLimitInfo& OutOverrideInfo, const GfArenaStartInfo& InStartInfo)
{
	OutOverrideInfo.Drivers.Clear();

	uint32 LevelMax = BTL_ChBtl_MaxLevel(InStartInfo.ChallengeId);

	if (LevelMax == 0)
	{
		return;
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (uint32 DriverId = GfGameParty::GetDriverId(i))
		{
			uint32 Level = GfDataDriver::GetLevel(DriverId);

			if (BTL_ChBtl_Type(InStartInfo.ChallengeId) == GfArenaChallengeType_ThirdParty or Level > LevelMax)
			{
				GfArenaDriverLimitInfo& DriverInfo = OutOverrideInfo.Drivers.Add();

				DriverInfo.DriverId = DriverId;
				DriverInfo.PrevLevel = Level;
				DriverInfo.NewLevel = LevelMax;
			}
		}
	}
}

void GfArenaUtil::SetupBladeLimit(GfArenaLimitInfo& OutChanged, const GfArenaStartInfo& InStartInfo)
{
	OutChanged.Blades.Clear();

	uint32 WeaponRankMax = BTL_ChBtl_MaxWpnRank(InStartInfo.ChallengeId);

	if (WeaponRankMax == 0)
	{
		return;
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (uint32 DriverId = GfGameParty::GetDriverId(i))
		{
			bool bAnyRequire = false;
			bool bIsRequire = false;

			for (uint32 j = 0; j < BTL_ChBtl_Driver_COUNT; ++j)
			{
				if (uint32 RequireDriverId = BTL_ChBtl_Driver(InStartInfo.ChallengeId, j))
				{
					bAnyRequire = true;

					if (DriverId == RequireDriverId)
					{
						bIsRequire = true;

						break;
					}
				}
			}

			if (bAnyRequire and not bIsRequire)
			{
				continue;
			}

			for (uint32 j = 0; j < GfDataDriver::GetBladeSlotCount(DriverId); ++j)
			{
				uint32 BladeId = GfDataDriver::GetBladeId(DriverId, j);

				if (BladeId and GfDataBlade::GetWeaponRank(BladeId) > WeaponRankMax)
				{
					GfArenaBladeLimitInfo& BladeInfo = OutChanged.Blades.Add();

					BladeInfo.BladeId = BladeId;
					BladeInfo.PrevWeaponDamage = GfDataObjAcc(GfObjType_Blade, BladeId).GetWeaponDamage();
					BladeInfo.NewWeaponDamage = GetWeaponDamage(InStartInfo, BladeId);
				}
			}
		}
	}
}

uint32 GfArenaUtil::GetWeaponDamage(const GfArenaStartInfo& InStartInfo, uint32 InBladeId)
{
	GfDataObjAcc BladeDataAcc(GfObjType_Blade, InBladeId);
	uint32 WeaponRankMax = BTL_ChBtl_MaxWpnRank(InStartInfo.ChallengeId);

	if (WeaponRankMax != 0 and GfDataBlade::GetWeaponRank(InBladeId) > WeaponRankMax)
	{
		if (uint32 RevTableId = BTL_ChBtl_WpnRevTable(InStartInfo.ChallengeId))
		{
			uint32 WeaponTypeId = BladeDataAcc.GetWeaponTypeId();

			return BTL_ChBtlWpnRev_WpnDmg(RevTableId, WeaponTypeId - 1);
		}
	}

	return BladeDataAcc.GetWeaponDamage();
}

void GfArenaUtil::CreatePopupForKillEnemy(uint32 InArrangeId)
{
	for (uint32 IterChallengeId : BTL_ChBtl)
	{
		if (uint32 ConditionId = BTL_ChBtl_Condition(IterChallengeId))
		{
			if (FLD_ConditionList_ConditionType(ConditionId, 0) == GfCondType_NamedEnemy
				and FLD_ConditionNamed_Named(FLD_ConditionList_Condition(ConditionId, 0)) == InArrangeId)
			{
				GfArenaChallengeData& ArenaChallengeData = GetArenaChallengeData(IterChallengeId);

				if (not ArenaChallengeData.bCondition)
				{
					GfSmallComPopup::CreateNewBattleChallenge(IterChallengeId);

					ArenaChallengeData.bCondition = true;
				}

				break;
			}
		}
	}
}
