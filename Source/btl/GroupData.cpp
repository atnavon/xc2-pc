#include "GroupData.h"

#include "ArtsSlotData.h"
#include "BattleGlobal.h"
#include "CharacterManager.h"

#include "gf/GfGameParty.h"
#include "gf/GfMountManager.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjCommon.h"

btl::GroupData::GroupData()
{
	Flags.Set(btl::GroupFlag_MapSupportArtsEnable);
}

btl::GroupData::~GroupData()
{
}

void btl::GroupData::Initialize(uint32 InIndex)
{
	Index = InIndex;
}

void btl::GroupData::Update(const btl::GroupDataUpdateParams& InParams)
{
	MapAttackRev = InParams.MapAttackRev;
	MapDefenseRev = InParams.MapDefenseRev;
	BladeArtsSlotMax = InParams.BladeArtsSlotMax;
	Flags.Set(btl::GroupFlag_MapSupportArtsEnable, InParams.bEnableSupportArts);

	if (not InParams.bDead)
	{
		btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InParams.DriverHandle);
		bool bShackleBlade = DriverCharacter and DriverCharacter->IsBuff(btl::BuffType_ShackleBlade);

		if (IsPlayer())
		{
			bool bResetRecast = true;

			if (DriverCharacter)
			{
				if (Flags.Test(btl::GroupFlag_BladeChange))
				{
					bResetRecast = false;
				}
				else
				{
					if (BuddyBladeIndex != NO_INDEX and DriverCharacter->IsBattle() and GetBlade().IsActive())
					{
						if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleBlade(Index, BuddyBladeIndex)))
						{
							bResetRecast = false;

							for (uint32 i = 0; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
							{
								btl::ArtsSlotData& ArtsSlot = BladeCharacter->GetArtsSlot(i);

								if (ArtsSlot.IsValid())
								{
									RecastRate[i] = ArtsSlot.GetRecastRate();
								}
								else
								{
									RecastRate[i] = 0.0f;
								}
							}
						}
					}
				}
			}

			if (bResetRecast)
			{
				for (uint32 i = 0; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
				{
					RecastRate[i] = 0.0f;
				}
			}

			Flags.Clear(btl::GroupFlag_BladeChange);

			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
			{
				if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleBlade(Index, i)))
				{
					for (uint32 j = 0; j < btl::REGULAR_ARTS_SLOT_MAX; ++j)
					{
						btl::ArtsSlotData& ArtsSlot = BladeCharacter->GetArtsSlot(j);

						if (ArtsSlot.IsValid())
						{
							ArtsSlot.SetRecastRate(RecastRate[j]);
						}
					}
				}
			}
		}

		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
		{
			Blades[i].GetKizunaGauge().SetLockAdd(i == BuddyBladeIndex and bShackleBlade);
		}

		if (not Flags.Test(btl::GroupFlag_Dummy))
		{
			BuddyBladeElapsed += InParams.DeltaTime;

			if (InParams.bProgressCoolTime)
			{
				ProgressCoolTime(InParams.DeltaTime);
			}

			if (InParams.bProgressKizuna)
			{
				if (DriverCharacter and not Flags.Test(btl::GroupFlag_KizunaUpdate))
				{
					float StartGauge;

					if (btl::BattleGlobal::IsBattleDisadvantage())
					{
						StartGauge = DriverCharacter->GetFriendEnhanceRate(btl::EnhanceType_EnemyInitiativeKizunaUp);
					}
					else
					{
						StartGauge = DriverCharacter->GetFriendEnhanceRate(btl::EnhanceType_PlayerInitiativeKizunaUp);
					}

					GetBlade().GetKizunaGauge().AddGauge(StartGauge, true);

					if (btl::BattleGlobal::IsAlwaysHikari())
					{
						for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
						{
							if (Blades[i].GetBladeId() == GfBladeId_Hikari)
							{
								Blades[i].GetKizunaGauge().SetGauge(btl::KIZUNA_GAUGE_MAX);
							}
						}
					}

					Flags.Set(btl::GroupFlag_KizunaUpdate);
				}

				for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
				{
					btl::GroupBladeData& GroupBlade = Blades[i];

					if (GroupBlade.IsActive())
					{
						btl::KizunaGaugeData& KizunaGaugeData = GroupBlade.GetKizunaGauge();

						KizunaGaugeData.SetLock(InParams.bLockKizuna);

						if (i == BuddyBladeIndex)
						{
							KizunaGaugeData.SetKizunaMax(InParams.MapKizunaMax);
							KizunaGaugeData.UpdateBuddy(InParams.DeltaTime, GroupBlade.GetTrustRank(), Flags.Test(btl::GroupFlag_KizunaLink));
						}
						else
						{
							KizunaGaugeData.UpdateReserve(InParams.DeltaTime);
						}
					}
				}
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
		{
			Blades[i].ResetElapsed();
		}

		BladeChangeCount = 0;

		Flags.Clear(btl::GroupFlag_BladeChange);
	}
}

void btl::GroupData::Reset(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		Flags.Clear(btl::GroupFlag_Active);

		return;
	}

	if (IsPlayer())
	{
		uint32 DriverId = GfGameParty::GetDriverId(Index);

		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
		{
			uint32 BladeId = GfGameParty::GetBladeId(Index, i);

			if (BladeId)
			{
				Blades[i].Initialize(BladeId, DriverId, Index);
			}
			else
			{
				Blades[i].Finalize();
			}
		}
	}
	else
	{
		uint32 DriverId = GfObjAcc(InObjHandle).GetId();
		GfObjHandle BladeObjHandle = GfMountManager::GetObjHandle(InObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade);
		uint32 BladeId = GfObjAcc(BladeObjHandle).GetId();

		if (BladeId)
		{
			Blades[0].Initialize(BladeId, DriverId, Index);
		}
		else
		{
			Blades[0].Finalize();
		}
	}

	ObjHandle = InObjHandle;
	BuddyBladeIndex = NO_INDEX;
	MapAttackRev = 1.0f;
	MapDefenseRev = 1.0f;

	for (uint32 i = 0; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
	{
		RecastRate[i] = 0.0f;
	}

	BladeChangeCount = 0;
	BladeArtsSlotMax = 4;
	ArtsSlotIndex = NO_INDEX;
	ElementalComboId = 0;

	Flags.Set(btl::GroupFlag_Active);
	Flags.Set(btl::GroupFlag_MapSupportArtsEnable);
}

void btl::GroupData::SetBuddyBladeIndex(uint32 InIndex)
{
	if (BuddyBladeIndex != InIndex)
	{
		BuddyBladeIndex = InIndex;
		BuddyBladeElapsed = 0.0f;
	}
}

void btl::GroupData::SetArtsEnable(uint32 InSlotIndex, bool bInEnable)
{
	ArtsSlotIndex = InSlotIndex;
	Flags.Set(btl::GroupFlag_ArtsEnable, bInEnable);
}

void btl::GroupData::SetNeedArtsPermit(bool bInEnable)
{
	if (not Flags.Test(btl::GroupFlag_NeedArtsPermit) or not bInEnable)
	{
		ResetArtsPermit();
	}

	Flags.Set(btl::GroupFlag_NeedArtsPermit, bInEnable);
}

void btl::GroupData::SetArtsPermit()
{
	Flags.Set(btl::GroupFlag_ArtsPermit);
}

void btl::GroupData::SetArtsExec()
{
	Flags.Set(btl::GroupFlag_ArtsExec);
}

void btl::GroupData::SetKizunaLink(bool bInEnable)
{
	Flags.Set(btl::GroupFlag_KizunaLink, bInEnable);
}

void btl::GroupData::SetElementalComboDirector(bool bInEnable)
{
	Flags.Set(btl::GroupFlag_ElementalComboDirector, bInEnable);
}

void btl::GroupData::SetElementalCombo(uint32 InId, uint32 InStage, bool bInEnableStart)
{
	ElementalComboId = InId;
	ElementalComboStage = InStage;

	Flags.Set(btl::GroupFlag_ElementalComboEnableStart, bInEnableStart);
	Flags.Clear(btl::GroupFlag_ElementalComboTalk);
}

void btl::GroupData::SetElementalComboTalk()
{
	Flags.Set(btl::GroupFlag_ElementalComboTalk);
}

void btl::GroupData::SetDummy(bool bInEnable)
{
	Flags.Set(btl::GroupFlag_Dummy, bInEnable);
}

void btl::GroupData::SetBladeChange()
{
	Flags.Set(btl::GroupFlag_BladeChange);
}

void btl::GroupData::AddBladeChangeCount()
{
	BladeChangeCount++;
}

void btl::GroupData::ResetArtsPermit()
{
	Flags.Clear(btl::GroupFlag_ArtsPermit);
	Flags.Clear(btl::GroupFlag_ArtsExec);
}

void btl::GroupData::ProgressCoolTime(float InDeltaTime)
{
	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
	{
		if (i != BuddyBladeIndex)
		{
			Blades[i].ProgressCoolTime(InDeltaTime);
		}
	}
}

void btl::GroupData::FinishCoolTime()
{
	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
	{
		Blades[i].FinishCoolTime();
	}
}

void btl::GroupData::SyncHomuraData(uint32 InBladeSlot, uint32 InHomuraSlot)
{
	uint32 SyncSlot1;
	uint32 SyncSlot2;

	if (InBladeSlot == InHomuraSlot)
	{
		SyncSlot1 = GF_DRIVER_BLADE_SLOT_HIKARI;
		SyncSlot2 = GF_DRIVER_BLADE_SLOT_PNEUMA;
	}
	else if (InBladeSlot == GF_DRIVER_BLADE_SLOT_PNEUMA)
	{
		SyncSlot1 = InHomuraSlot;
		SyncSlot2 = GF_DRIVER_BLADE_SLOT_HIKARI;
	}
	else if (InBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
	{
		SyncSlot1 = InHomuraSlot;
		SyncSlot2 = GF_DRIVER_BLADE_SLOT_PNEUMA;
	}
	else
	{
		return;
	}

	const btl::GroupBladeData& SourceBlade = Blades[InBladeSlot];

	Blades[SyncSlot1].SyncData(SourceBlade);
	Blades[SyncSlot2].SyncData(SourceBlade);
}

void btl::GroupData::SyncMomoData(uint32 InBladeSlot, uint32 InOtherBladeSlot)
{
	Blades[InOtherBladeSlot].SyncData(Blades[InBladeSlot]);
}

GfObjHandle btl::GroupData::GetObjHandle() const
{
	return ObjHandle;
}

uint32 btl::GroupData::GetBuddyBladeIndex() const
{
	return mm::IndexCast<uint32>(BuddyBladeIndex);
}

uint32 btl::GroupData::GetArtsSlotIndex() const
{
	return mm::IndexCast<uint32>(ArtsSlotIndex);
}

uint32 btl::GroupData::GetElementalComboId() const
{
	return ElementalComboId;
}

uint32 btl::GroupData::GetElementalComboStage() const
{
	return ElementalComboStage;
}

bool btl::GroupData::IsActive() const
{
	return Flags.Test(btl::GroupFlag_Active);
}

bool btl::GroupData::IsPlayer() const
{
	return Index < btl::PLAYER_GROUP_MAX;
}

bool btl::GroupData::IsArtsEnable() const
{
	return Flags.Test(btl::GroupFlag_ArtsEnable);
}

bool btl::GroupData::IsNeedArtsPermit() const
{
	return Flags.Test(btl::GroupFlag_NeedArtsPermit);
}

bool btl::GroupData::IsArtsPermit() const
{
	return Flags.Test(btl::GroupFlag_ArtsPermit);
}

bool btl::GroupData::IsArtsExec() const
{
	return Flags.Test(btl::GroupFlag_ArtsExec);
}

bool btl::GroupData::IsElementalComboEnableStart() const
{
	return Flags.Test(btl::GroupFlag_ElementalComboEnableStart);
}

bool btl::GroupData::IsElementalComboTalk() const
{
	return Flags.Test(btl::GroupFlag_ElementalComboTalk);
}

bool btl::GroupData::IsMapNoSupportArts() const
{
	return not Flags.Test(btl::GroupFlag_MapSupportArtsEnable);
}

bool btl::GroupData::IsKizunaLink() const
{
	return Flags.Test(btl::GroupFlag_KizunaLink);
}

bool btl::GroupData::IsDummy() const
{
	return Flags.Test(btl::GroupFlag_Dummy);
}

bool btl::GroupData::IsElementalComboDirector() const
{
	return Flags.Test(btl::GroupFlag_ElementalComboDirector);
}

btl::GroupBladeData& btl::GroupData::GetBlade(uint32 InIndex)
{
	if (InIndex == NO_INDEX)
	{
		InIndex = BuddyBladeIndex;
	}

	return Blades[InIndex];
}

float btl::GroupData::GetMapAttackRev() const
{
	return MapAttackRev;
}

float btl::GroupData::GetMapDefenseRev() const
{
	return MapDefenseRev;
}

float btl::GroupData::GetBuddyBladeElapsed() const
{
	return BuddyBladeElapsed;
}

uint32 btl::GroupData::GetBladeChangeCount() const
{
	return BladeChangeCount;
}

uint32 btl::GroupData::GetBladeArtsSlotMax() const
{
	return BladeArtsSlotMax;
}
