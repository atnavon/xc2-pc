#include "GfSmallComAchievement.h"

#include "GfDataAchievement.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataFlags.h"
#include "GfDataObjAcc.h"
#include "GfFlags.h"
#include "GfGameAchievement.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfMomoManager.h"
#include "GfObjUtil.h"
#include "GfQuestUtil.h"
#include "GfReqSmallComManager.h"

static void IncreaseAchievementPartyForm(uint32 InStatsId, uint32 InCount)
{
	MM_ASSERT(InStatsId);

	GfBladeIdList BladeIds;

	GfDataBlade::GetListPartyForm(BladeIds);

	GfGameAchievement::IncreaseAchievementWithBlade(InStatsId, InCount, BladeIds);
}

static void IncreaseAchievementPartyAll(uint32 InStatsId, uint32 InCount)
{
	MM_ASSERT(InStatsId);

	GfBladeIdList BladeIds;

	GfDataBlade::GetListPartyAll(BladeIds);

	GfGameAchievement::IncreaseAchievementWithBlade(InStatsId, InCount, BladeIds);
}

void GfSmallComAchievement::AddTotalCount(uint32 InStatsId, int32 InCount)
{
	GfDataAchievement::AddTotalCount(InStatsId, InCount);
}

void GfSmallComAchievement::Create(uint32 InStatsId, int32 InCount, uint32 InBladeId)
{
	GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComAchievement>(MM_TAG_ALLOC(GfMem_Program), InStatsId, InCount, InBladeId));
}

void GfSmallComAchievement::CreateTotal(uint32 InStatsId, int32 InCount, uint32 InBladeId)
{
	AddTotalCount(InStatsId, InCount);
	Create(InStatsId, InCount, InBladeId);
}

void GfSmallComAchievement::CreatePartyBlade(uint32 InStatsId, int32 InCount)
{
	GfSmallComAchievement* Command = mm::New<GfSmallComAchievement>(MM_TAG_ALLOC(GfMem_Program), InStatsId, InCount, 0);

	GfDataBlade::GetListPartyForm(Command->BladeIds);

	GfReqSmallComManager::AddRequestParallel(Command);
}

void GfSmallComAchievement::CreatePartyBladeAll(uint32 InStatsId, int32 InCount)
{
	GfSmallComAchievement* Command = mm::New<GfSmallComAchievement>(MM_TAG_ALLOC(GfMem_Program), InStatsId, InCount, 0);

	GfDataBlade::GetListPartyAll(Command->BladeIds);

	GfReqSmallComManager::AddRequestParallel(Command);
}

void GfSmallComAchievement::CreateCurrentBlade(GfObjHandle InDriverObjHandle, uint32 InStatsId, int32 InCount)
{
	GfDataObjAcc DriverDataAcc(InDriverObjHandle);
	uint32 BladeId = GfMomoManager::GetCurrentBladeId(DriverDataAcc.GetBladeId());

	if (not BladeId)
	{
		return;
	}

	if (GfDataBlade::IsDummyBlade(BladeId))
	{
		return;
	}

	Create(InStatsId, InCount, BladeId);
}

void GfSmallComAchievement::CreateBladeArts(GfObjHandle InDriverObjHandle, uint32 InArtsId)
{
	if (not InArtsId)
	{
		return;
	}

	GfDataObjAcc DriverDataAcc(InDriverObjHandle);

	if (not DriverDataAcc.IsValid())
	{
		return;
	}

	uint32 StatsId = 0;
	uint32 ArtsIndex = NO_INDEX;

	if (DriverDataAcc.GetBladeArtsId(0) == InArtsId)
	{
		StatsId = GfStatsId_BladeArts1;
		ArtsIndex = 0;
	}
	else if (DriverDataAcc.GetBladeArtsId(1) == InArtsId)
	{
		StatsId = GfStatsId_BladeArts2;
		ArtsIndex = 1;
	}
	else if (DriverDataAcc.GetBladeArtsId(2) == InArtsId)
	{
		StatsId = GfStatsId_BladeArts3;
		ArtsIndex = 2;
	}

	if (ArtsIndex == NO_INDEX)
	{
		return;
	}

	GfGameUtil::CalcQuestArtsCount(DriverDataAcc.GetId(), ArtsIndex);

	CreateCurrentBlade(InDriverObjHandle, GfStatsId_BladeArtsAll, 1);
	CreateCurrentBlade(InDriverObjHandle, StatsId, 1);
}

void GfSmallComAchievement::CreateBladeArtsSp(GfObjHandle InDriverObjHandle, uint32 InArtsId)
{
	if (not InArtsId)
	{
		return;
	}

	GfDataObjAcc DriverDataAcc(InDriverObjHandle);

	if (not DriverDataAcc.IsValid())
	{
		return;
	}

	if (DriverDataAcc.GetBladeArtsExId() != InArtsId and DriverDataAcc.GetBladeArtsEx2Id() != InArtsId)
	{
		return;
	}

	CreateCurrentBlade(InDriverObjHandle, GfStatsId_BladeArtsAll, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_BladeArtsEx, 1);
}

void GfSmallComAchievement::CreateBladeSupportArts(GfObjHandle InDriverObjHandle)
{
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_BladeSupportArts, 1);
}

void GfSmallComAchievement::CreateKizuna(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_KizunaTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_Kizuna, 1);
}

void GfSmallComAchievement::CreateKizunaTalk()
{
	uint32 Count = 0;

	for (uint32 i = 1; i <= 100; ++i)
	{
		if (GfDataFlags::Get(GfFlag2_Kizuna_Start, i) == 2)
		{
			Count++;
		}
	}

	Count += GfDataFlags::Get(GfFlag32_KizunaTalkAddCount);

	GfDataAchievement::ClearTotalCount(GfStatsId_KizunatalkTotal);
	GfDataAchievement::AddTotalCount(GfStatsId_KizunatalkTotal, Count);
}

template <C_Invocable<bool, uint32> TFunction>
bool IsExistPartyBlade(uint32 InExcludeBladeId, const TFunction& InFunction)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (uint32 DriverId = GfGameParty::GetDriverId(i))
		{
			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

			for (uint32 j = 0; j < BladeSlotCount; ++j)
			{
				if (uint32 BladeId = GfDataDriver::GetBladeId(DriverId, j))
				{
					if (BladeId == InExcludeBladeId)
					{
						continue;
					}

					if (InFunction(BladeId))
					{
						return true;
					}
				}
			}
		}
	}

	return false;
};

void GfSmallComAchievement::CreateBattle()
{
	struct CrystalStatsInfo
	{
		uint32 ItemId;
		uint32 StatsId;
	};

	struct WeaponStatsInfo
	{
		uint32 WeaponTypeId;
		uint32 StatsId;
	};

	static constexpr CrystalStatsInfo CrystalStatsInfos[] =
	{
		{ GfCoreCrystalItemId_Wadatsumi, GfStatsId_BattleWadatsumi },
		{ GfCoreCrystalItemId_Mikumari, GfStatsId_BattleMikumari },
		{ GfCoreCrystalItemId_Seori, GfStatsId_BattleSeori },
		{ GfCoreCrystalItemId_Musubi, GfStatsId_BattleMusubi },
	};

	static constexpr WeaponStatsInfo WeaponStatsInfos[] =
	{
		{ GfWeaponTypeId_Axe, GfStatsId_BattleAxe },
		{ GfWeaponTypeId_Lance, GfStatsId_BattleLance },
		{ GfWeaponTypeId_EtherCannon, GfStatsId_BattleEtherCannon },
		{ GfWeaponTypeId_Hammer, GfStatsId_BattleHammer },
		{ GfWeaponTypeId_Katana, GfStatsId_BattleKatana },
		{ GfWeaponTypeId_Ball, GfStatsId_BattleBall },
		{ GfWeaponTypeId_KnuckleClaws, GfStatsId_BattleKnuckleClaws },
	};

	CreateTotal(GfStatsId_BattleTotal, 1);

	for (const CrystalStatsInfo& Info : CrystalStatsInfos)
	{
		if (GfItemUtil::GetBoxItemCount(Info.ItemId) != 0)
		{
			CreateTotal(Info.StatsId, 1);
		}
	}

	GfDataObjAcc LeaderDataAcc(GfGameManager::GetPartyLeader());
	uint32 LeaderBladeId = LeaderDataAcc.GetBladeId();

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfDataObjAcc DriverDataAcc(GfGameParty::GetHandleDriver(i));

		if (not DriverDataAcc.IsValid())
		{
			continue;
		}

		uint32 BladeId = GfMomoManager::GetCurrentBladeId(DriverDataAcc.GetBladeId());

		Create(GfStatsId_Battle, 1, BladeId);

		if (IsExistPartyBlade(LeaderBladeId, [](uint32 IterBladeId)
		{
			return GfDataBlade::GetGender(IterBladeId) == GfGender_Male;
		}))
		{
			Create(GfStatsId_BattleMale, 1, BladeId);
		}

		if (IsExistPartyBlade(LeaderBladeId, [](uint32 IterBladeId)
		{
			return GfDataBlade::GetGender(IterBladeId) == GfGender_Female;
		}))
		{
			Create(GfStatsId_BattleFemale, 1, BladeId);
		}

		if (IsExistPartyBlade(LeaderBladeId, [](uint32 IterBladeId)
		{
			return GfDataBlade::GetQuestRace(IterBladeId) != GfRace_Animal;
		}))
		{
			Create(GfStatsId_BattleHumanoid, 1, BladeId);
		}

		for (const WeaponStatsInfo& Info : WeaponStatsInfos)
		{
			if (IsExistPartyBlade(LeaderBladeId, [&Info](uint32 IterBladeId)
			{
				return GfDataBlade::GetWeaponTypeId(IterBladeId) == Info.WeaponTypeId;
			}))
			{
				Create(Info.StatsId, 1, BladeId);
			}
		}

		if (GfDataBlade::IsActivateParty(GfBladeId_Homura) or GfDataBlade::IsActivateParty(GfBladeId_Hikari))
		{
			Create(GfStatsId_BattleHomura, 1, BladeId);
		}
	}
}

void GfSmallComAchievement::CreateKillEnemy(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_KillEnemyTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_KillEnemy, 1);
}

void GfSmallComAchievement::CreateFightCombo()
{
	CreateTotal(GfStatsId_FightComboTotal, 1);
	CreatePartyBlade(GfStatsId_FightCombo, 1);
}

void GfSmallComAchievement::CreateFightComboFinish()
{
	CreateTotal(GfStatsId_FightComboFinishTotal, 1);
	CreatePartyBlade(GfStatsId_FightComboFinish, 1);
}

void GfSmallComAchievement::CreateElementalCombo(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_ElementalComboTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_ElementalCombo, 1);
}

void GfSmallComAchievement::CreateElementalComboFinish(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_ElementalComboFinishTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_ElementalComboFinish, 1);
}

void GfSmallComAchievement::CreateDriverCombo2(GfObjHandle InDriverObjHandle)
{
	if (InDriverObjHandle and InDriverObjHandle != GfGameManager::GetPartyLeader())
	{
		return;
	}

	if (GfQuestUtil::IsOrder(GfQuestUtil::MakeHandle(2285)))
	{
		GfDataFlags::Add(GfFlag8_DriverCombo2, 1);
	}
}

void GfSmallComAchievement::CreateDriverCombo4(GfObjHandle InDriverObjHandle)
{
	if (InDriverObjHandle and InDriverObjHandle != GfGameManager::GetPartyLeader())
	{
		return;
	}

	if (GfQuestUtil::IsOrder(GfQuestUtil::MakeHandle(2288)))
	{
		GfDataFlags::Add(GfFlag8_DriverCombo4, 1);
	}
}

void GfSmallComAchievement::CreateBladeCombo2()
{
	if (GfQuestUtil::IsOrder(GfQuestUtil::MakeHandle(2291)))
	{
		GfDataFlags::Add(GfFlag8_BladeCombo2, 1);
	}
}

void GfSmallComAchievement::CreateBladeCombo3()
{
	if (GfQuestUtil::IsOrder(GfQuestUtil::MakeHandle(2294)))
	{
		GfDataFlags::Add(GfFlag8_BladeCombo3, 1);
	}
}

void GfSmallComAchievement::CreateFusionCombo()
{
	if (GfQuestUtil::IsOrder(GfQuestUtil::MakeHandle(2297)))
	{
		GfDataFlags::Add(GfFlag8_FusionCombo, 1);
	}
}

void GfSmallComAchievement::CreateChainAttack(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_ChainAttackTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_ChainAttack, 1);
}

void GfSmallComAchievement::CreateButtonChallenge()
{
	CreateTotal(GfStatsId_ButtonChallengeTotal, 1);
	CreateCurrentBlade(GfGameManager::GetPartyLeader(), GfStatsId_ButtonChallenge, 1);
}

void GfSmallComAchievement::CreateHelp(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_HelpTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_Help, 1);
}

void GfSmallComAchievement::CreatePotion()
{
	CreateTotal(GfStatsId_PotionTotal, 1);
	CreateCurrentBlade(GfGameManager::GetPartyLeader(), GfStatsId_Potion, 1);
}

void GfSmallComAchievement::CreateAvoid(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_AvoidTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_Avoid, 1);
}

void GfSmallComAchievement::CreateGuard(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_GuardTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_Guard, 1);
}

void GfSmallComAchievement::CreateBladeChange(GfObjHandle InBladeObjHandle)
{
	CreateTotal(GfStatsId_ChangeTotal, 1);
	Create(GfStatsId_Change, 1, GfObjUtil::GetId(InBladeObjHandle));
}

void GfSmallComAchievement::CreateRecover(GfObjHandle InDriverObjHandle, uint32 InDamage)
{
	CreateTotal(GfStatsId_RecoverTotal, InDamage);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_Recover, InDamage);
}

void GfSmallComAchievement::CreateDamageMax(GfObjHandle InObjHandle, uint32 InDamage)
{
	CreateTotal(GfStatsId_DamageMaxTotal, InDamage);

	GfDataObjAcc DataAcc(InObjHandle);

	if (DataAcc.GetType() == GfObjType_Driver)
	{
		CreateCurrentBlade(InObjHandle, GfStatsId_DamageMax, InDamage);
	}
	else if (DataAcc.GetType() == GfObjType_Blade)
	{
		Create(GfStatsId_DamageMax, InDamage, DataAcc.GetId());
	}
}

void GfSmallComAchievement::CreateDamageAdd(GfObjHandle InObjHandle, uint32 InDamage)
{
	CreateTotal(GfStatsId_DamageAddTotal, InDamage);

	GfDataObjAcc DataAcc(InObjHandle);

	if (DataAcc.GetType() == GfObjType_Driver)
	{
		CreateCurrentBlade(InObjHandle, GfStatsId_DamageAdd, InDamage);
	}
	else if (DataAcc.GetType() == GfObjType_Blade)
	{
		Create(GfStatsId_DamageAdd, InDamage, DataAcc.GetId());
	}
}

void GfSmallComAchievement::CreateDamageGet(GfObjHandle InDriverObjHandle, uint32 InDamage)
{
	CreateTotal(GfStatsId_DamageTotal, InDamage);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_Damage, InDamage);
}

void GfSmallComAchievement::CreateCriticalHit(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_CriticalHitTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_CriticalHit, 1);
}

void GfSmallComAchievement::CreateCriticalGet(GfObjHandle InDriverObjHandle)
{
	CreateTotal(GfStatsId_CriticalAttackTotal, 1);
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_CriticalAttack, 1);
}

void GfSmallComAchievement::CreateBackAttack(GfObjHandle InDriverObjHandle)
{
	CreateCurrentBlade(InDriverObjHandle, GfStatsId_BackAttack, 1);
}

void GfSmallComAchievement::CreateOverKill()
{
	CreatePartyBladeAll(GfStatsId_OverkillCount, 1);
}

void GfSmallComAchievement::CreateBladeCreate()
{
	CreateTotal(GfStatsId_BladeCreateTotal, 1);

	IncreaseAchievementPartyAll(GfStatsId_BladeCreate, 1);
}

void GfSmallComAchievement::CreateCrystal()
{
	IncreaseAchievementPartyAll(GfStatsId_Crystal, 1);
}

void GfSmallComAchievement::CreateEtherCube(uint32 InCount)
{
	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		return;
	}

	AddTotalCount(GfStatsId_BattleChallengeCubeTotal, InCount);

	IncreaseAchievementPartyForm(GfStatsId_BattleChallengeCube, InCount);
}

void GfSmallComAchievement::CreateBattleChallengeClear()
{
	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		return;
	}

	AddTotalCount(GfStatsId_BattleChallengeTotal, 1);

	IncreaseAchievementPartyForm(GfStatsId_BattleChallengeCount, 1);
}

void GfSmallComAchievement::CreateBattleChallengeClearStage(uint32 InChallengeId)
{
	static constexpr uint32 CountStatsIds[] =
	{
		GfStatsId_BattleChallengeCount1,
		GfStatsId_BattleChallengeCount2,
		GfStatsId_BattleChallengeCount3,
		GfStatsId_BattleChallengeCount4,
		GfStatsId_BattleChallengeCount5,
		GfStatsId_BattleChallengeCount6,
		GfStatsId_BattleChallengeCount7,
		GfStatsId_BattleChallengeCount8,
		GfStatsId_BattleChallengeCount9,
		GfStatsId_BattleChallengeCount10,
		GfStatsId_BattleChallengeCount11,
		GfStatsId_BattleChallengeCount12,
		GfStatsId_BattleChallengeCount13,
		GfStatsId_BattleChallengeCount14,
		GfStatsId_BattleChallengeCount15,
		GfStatsId_BattleChallengeCount16,
		GfStatsId_BattleChallengeCount17,
		GfStatsId_BattleChallengeCount18,
		GfStatsId_BattleChallengeCount19,
		GfStatsId_BattleChallengeCount20,
		GfStatsId_BattleChallengeCount21,
		GfStatsId_BattleChallengeCount22,
		GfStatsId_BattleChallengeCount23,
		GfStatsId_BattleChallengeCount24,
		GfStatsId_BattleChallengeCount25,
		GfStatsId_BattleChallengeCount26,
		GfStatsId_BattleChallengeCount27,
	};

	static constexpr uint32 CountTotalStatsIds[] =
	{
		GfStatsId_BattleChallengeCountTotal1,
		GfStatsId_BattleChallengeCountTotal2,
		GfStatsId_BattleChallengeCountTotal3,
		GfStatsId_BattleChallengeCountTotal4,
		GfStatsId_BattleChallengeCountTotal5,
		GfStatsId_BattleChallengeCountTotal6,
		GfStatsId_BattleChallengeCountTotal7,
		GfStatsId_BattleChallengeCountTotal8,
		GfStatsId_BattleChallengeCountTotal9,
		GfStatsId_BattleChallengeCountTotal10,
		GfStatsId_BattleChallengeCountTotal11,
		GfStatsId_BattleChallengeCountTotal12,
		GfStatsId_BattleChallengeCountTotal13,
		GfStatsId_BattleChallengeCountTotal14,
		GfStatsId_BattleChallengeCountTotal15,
		GfStatsId_BattleChallengeCountTotal16,
		GfStatsId_BattleChallengeCountTotal17,
		GfStatsId_BattleChallengeCountTotal18,
		GfStatsId_BattleChallengeCountTotal19,
		GfStatsId_BattleChallengeCountTotal20,
		GfStatsId_BattleChallengeCountTotal21,
		GfStatsId_BattleChallengeCountTotal22,
		GfStatsId_BattleChallengeCountTotal23,
		GfStatsId_BattleChallengeCountTotal24,
		GfStatsId_BattleChallengeCountTotal25,
		GfStatsId_BattleChallengeCountTotal26,
		GfStatsId_BattleChallengeCountTotal27,
	};

	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		return;
	}

	CreateBattleChallengeClear();

	if (not InChallengeId or InChallengeId > mm::CountOf(CountStatsIds))
	{
		return;
	}

	CreateTotal(CountTotalStatsIds[InChallengeId - 1], 1);

	IncreaseAchievementPartyForm(CountStatsIds[InChallengeId - 1], 1);
}

void GfSmallComAchievement::CreateTiger(uint32 InStatsId)
{
	IncreaseAchievementPartyForm(InStatsId, 1);
}

GfSmallComAchievement::GfSmallComAchievement(uint32 InStatsId, int32 InCount, uint32 InBladeId)
	: GfSmallCom(GfSmallComType_Achievement)
{
	MM_ASSERT(InStatsId);

	StatsId = InStatsId;
	Count = InCount;

	if (InBladeId)
	{
		BladeIds.Add(InBladeId);
	}

	if (InStatsId == GfStatsId_SalvageShop)
	{
		SalvageShopCount++;
	}
}

bool GfSmallComAchievement::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (mm::OneOf(StatsId, GfStatsId_SalvageShop, GfStatsId_Stay, GfStatsId_Box))
	{
		if (not GfGameManager::IsControlFree())
		{
			return false;
		}
	}

	if (StatsId == GfStatsId_SalvageShop)
	{
		if (SalvageShopCount != 0)
		{
			SalvageShopCount = 0;

			GfGameAchievement::IncreaseAchievement(GfStatsId_SalvageShop, 1);
		}
	}
	else
	{
		if (BladeIds.IsEmpty())
		{
			GfGameAchievement::IncreaseAchievement(StatsId, Count);
		}
		else
		{
			GfGameAchievement::IncreaseAchievementWithBlade(StatsId, Count, BladeIds);
		}
	}

	return true;
}
