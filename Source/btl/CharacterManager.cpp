#include "CharacterManager.h"

#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "CharacterParameter.h"
#include "TalkManager.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_BTL_Lv_Rev.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfGameInsideBattleLock.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfMenuObjExpGet.h"
#include "gf/GfQuestUtil.h"
#include "gf/GfSmallComAddExp.h"
#include "gf/GfSmallComAddSp.h"
#include "gf/GfSmallComAddWp.h"

void btl::CharacterManager::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	bool bQuestEventEnemy = btl::BattleGlobal::IsQuestEventEnemy();

	for (uint32 i = 0; i < This->ActiveCharacterIndices.GetSize(); ++i)
	{
		uint8 CharacterIndex = This->ActiveCharacterIndices[i];
		btl::Character* Character = &This->Characters[CharacterIndex];

		Character->ManagerPreUpdate(InUpdateInfo);

		if (not bQuestEventEnemy)
		{
			if (not Character->IsPlayer() and Character->IsBattle() and GfQuestUtil::GetCurrentEnemyWithEvent(Character->GetObjId()))
			{
				bQuestEventEnemy = true;
			}
		}
	}

	btl::BattleGlobal::SetQuestEventEnemy(bQuestEventEnemy);
}

void btl::CharacterManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->PartyGaugeLimit = 0;

	UpdateAIId();

	uint32 NewControlCharacterIndex = NO_INDEX;

	for (uint32 i = 0; i < This->ActiveCharacterIndices.GetSize(); ++i)
	{
		uint8 CharacterIndex = This->ActiveCharacterIndices[i];
		btl::Character* Character = &This->Characters[CharacterIndex];

		Character->ManagerUpdate(InUpdateInfo);

		if (NewControlCharacterIndex == NO_INDEX and Character->IsControlCharacter())
		{
			NewControlCharacterIndex = CharacterIndex;
		}
	}

	This->ControlCharacterIndex = NewControlCharacterIndex;

	uint32 PartyGaugeMax = 0;

	if (This->PartyGaugeLimit < btl::PARTY_GAUGE_SEGMENT_COUNT)
	{
		PartyGaugeMax = btl::PARTY_GAUGE_SEGMENT_COUNT - This->PartyGaugeLimit;
	}

	btl::BattleGlobal::SetPartyGaugeMax(PartyGaugeMax);
}

void btl::CharacterManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	bool bScoutEnemy = false;

	for (uint32 i = 0; i < This->ActiveCharacterIndices.GetSize(); ++i)
	{
		uint8 CharacterIndex = This->ActiveCharacterIndices[i];
		btl::Character* Character = &This->Characters[CharacterIndex];

		Character->ManagerPostUpdate(InUpdateInfo);

		if (Character->IsPlayer())
		{
			Character->UpdateHateRingData();
		}
		else
		{
			bScoutEnemy |= Character->IsScout();
		}
	}

	btl::BattleGlobal::SetScoutEnemy(bScoutEnemy);

	for (uint32 i = This->ActiveCharacterIndices.GetSize(); i--; )
	{
		uint8 CharacterIndex = This->ActiveCharacterIndices[i];
		btl::Character* Character = &This->Characters[CharacterIndex];

		if (not Character->IsPlayer())
		{
			Character->UpdateHateRingData();
		}
	}
}

void btl::CharacterManager::PlayEnemyWinVoice()
{
	ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Blade,
		[&](btl::Character* IterCharacter)
	{
		return IterCharacter->NotifyTalkTrigger(btl::TalkTriggerType_Win);
	});
}

void btl::CharacterManager::UpdateAIId()
{
	bool bAnyBattle = false;

	ForEachCharacter(GfObjHandle(), btl::CharacterListMode_All, btl::CharacterListSkipFlag_NotBattle, [&bAnyBattle](btl::Character* IterCharacter)
	{
		if (IterCharacter->IsBattle())
		{
			bAnyBattle = true;

			return true;
		}
		else
		{
			return false;
		}
	});

	if (bAnyBattle)
	{
		ForEachCharacter(GfObjHandle(), btl::CharacterListMode_Player, btl::CharacterListSkipFlag_None, [&](btl::Character* IterCharacter)
		{
			int32 AIId = IterCharacter->GetAIId();

			if (AIId == -1)
			{
				uint32 PartyIndex = IterCharacter->GetGroupIndex();

				if (IterCharacter->IsBlade())
				{
					for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
					{
						if (GfGameParty::GetHandleBlade(PartyIndex, i, false) == IterCharacter->GetObjHandle())
						{
							AIId = GF_PARTY_ACTIVE_MAX + (PartyIndex * GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO) + i;

							break;
						}
					}
				}
				else
				{
					AIId = PartyIndex;
				}

				This->AIHandles[AIId] = IterCharacter->GetHandle();

				IterCharacter->SetAIId(AIId);
			}

			return false;
		});

		ForEachCharacter(GfObjHandle(), btl::CharacterListMode_Enemy, btl::CharacterListSkipFlag_None, [&](btl::Character* IterCharacter)
		{
			int32 AIId = IterCharacter->GetAIId();

			if (AIId == -1)
			{
				AIId = IterCharacter->GetHandle().Index;

				This->AIHandles[AIId] = IterCharacter->GetHandle();

				IterCharacter->SetAIId(AIId);
			}

			return false;
		});
	}
	else
	{
		ForEachCharacter(GfObjHandle(), btl::CharacterListMode_All, btl::CharacterListSkipFlag_None, [&](btl::Character* IterCharacter)
		{
			int32 AIId = IterCharacter->GetAIId();

			if (AIId >= 0)
			{
				This->AIHandles[AIId] = btl::CharacterHandle();
			}

			IterCharacter->SetAIId(-1);

			return false;
		});
	}
}

void btl::CharacterManager::AddPartyGaugeLimit(uint32 InValue)
{
	uint32 NewLimit = This->PartyGaugeLimit + InValue;

	if (NewLimit > UINT8_MAX)
	{
		NewLimit = UINT8_MAX;
	}

	This->PartyGaugeLimit = NewLimit;
}

static uint32 ApplyRewardRate(uint32 InValue, float InRate)
{
	if (InValue == 0)
	{
		return 0;
	}

	if (InRate == 0.0f)
	{
		return InValue;
	}

	float Rate = InRate + 1.0f;
	uint32 Value = mm::Math::Trunc(InValue * Rate);

	if (Value == InValue)
	{
		if (Rate > 1.0f)
		{
			Value++;
		}
		else
		{
			Value--;
		}
	}

	return Value;
}

void btl::CharacterManager::AddExpWpSp(uint32 InLevel, uint32 InExp, uint32 InWp, uint32 InSp, float InExpRate, float InWpRate, float InSpRate)
{
	float OwnerBonusExpRate = mm::Math::Clamp(GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_ExpRate] / 100.0f, 0.0f, 1.0f);
	uint32 BaseExp = ApplyRewardRate(InExp, InExpRate + OwnerBonusExpRate);
	uint32 BaseWp = ApplyRewardRate(InWp, InWpRate);
	uint32 BaseSp = ApplyRewardRate(InSp, InSpRate);

	GfDriverIdList FormDriverIds;
	GfDriverIdList DriverIds;

	GfDataDriver::GetListPartyForm(FormDriverIds);
	GfDataDriver::GetListPartyAll(DriverIds);

	for (uint32 i = 0; i < DriverIds.GetSize(); ++i)
	{
		uint32 DriverId = DriverIds[i];
		GfDataObjAcc DataAcc(GfObjType_Driver, DriverId);
		uint32 Level = DataAcc.GetLevel();

		if (Level < 1)
		{
			continue;
		}

		float Exp = BaseExp;
		float Wp = BaseWp;
		float Sp = BaseSp;

		if (Level > InLevel)
		{
			uint32 RevId = mm::Math::Clamp(Level - InLevel, BTL_Lv_Rev->GetFirstRowId(), BTL_Lv_Rev->GetLastRowId());
			float LevelRate = BTL_Lv_Rev_ExpRevLow(RevId) / 100.0f;

			Exp *= LevelRate;
			Wp *= LevelRate;
			Sp *= LevelRate;
		}
		else if (Level < InLevel)
		{
			uint32 RevId = mm::Math::Clamp(InLevel - Level, BTL_Lv_Rev->GetFirstRowId(), BTL_Lv_Rev->GetLastRowId());
			float LevelRate = BTL_Lv_Rev_ExpRevHigh(RevId) / 100.0f;

			Exp *= LevelRate;
			Wp *= LevelRate;
			Sp *= LevelRate;
		}

		GfObjHandle DriverObjHandle;

		if (i < FormDriverIds.GetSize())
		{
			DriverObjHandle = GfGameParty::GetHandleDriverById(DriverId);
		}

		if (not btl::BattleChallengeManager::IsProc())
		{
			if (InExp != 0)
			{
				uint32 ExpValue = mm::Math::Clamp(mm::Math::Trunc(Exp), 1, 99999);

				GfSmallComAddExp::CreateBattleExp(ExpValue, DriverId);

				if (DriverObjHandle)
				{
					GfMenuObjExpGetOpenParams OpenParams;

					OpenParams.Type = GfMenuObjExpGetType_Exp;
					OpenParams.Value = ExpValue;
					OpenParams.bBonus = ExpValue > InExp;
					OpenParams.ObjHandle = DriverObjHandle;

					GfMenuObjExpGet::Open(OpenParams);
				}
			}

			if (InSp != 0)
			{
				uint32 SpValue = mm::Math::Clamp(mm::Math::Trunc(Sp), 1, 99999);

				GfSmallComAddSp::Create(DriverId, SpValue);

				if (DriverObjHandle)
				{
					GfMenuObjExpGetOpenParams OpenParams;

					OpenParams.Type = GfMenuObjExpGetType_Sp;
					OpenParams.Value = SpValue;
					OpenParams.bBonus = SpValue > InSp;
					OpenParams.ObjHandle = DriverObjHandle;

					GfMenuObjExpGet::Open(OpenParams);
				}
			}
		}

		if (InWp != 0)
		{
			uint32 WpValue = mm::Math::Clamp(mm::Math::Trunc(Wp), 1, 99999);
			uint64 WeaponTypeBitmap = 0;

			for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
			{
				if (uint32 WeaponTypeId = DataAcc.GetWeaponTypeId(j))
				{
					if (not mm::Bit::Test(WeaponTypeBitmap, WeaponTypeId))
					{
						GfSmallComAddWp::Create(DriverId, WeaponTypeId, WpValue);

						mm::Bit::Set(WeaponTypeBitmap, WeaponTypeId);
					}
				}
			}

			if (DriverObjHandle)
			{
				GfMenuObjExpGetOpenParams OpenParams;

				OpenParams.Type = GfMenuObjExpGetType_Wp;
				OpenParams.Value = WpValue;
				OpenParams.bBonus = WpValue > InWp;
				OpenParams.ObjHandle = DriverObjHandle;

				GfMenuObjExpGet::Open(OpenParams);
			}
		}
	}
}

void btl::CharacterManager::SetupBgm(bool bInBattle, bool bInDeadFallback)
{
	bool bPlay = false;

	ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		btl::CharacterListSkipFlag_Dead | (bInBattle ? btl::CharacterListSkipFlag_NotBattle : btl::CharacterListSkipFlag_None),
		[&](btl::Character* IterCharacter)
	{
		if (not bPlay)
		{
			btl::BattleGlobal::ResetBgm();
		}

		IterCharacter->GetParameter()->SetupBGM();

		bPlay = true;

		return false;
	});

	if (bPlay or not bInDeadFallback)
	{
		return;
	}

	ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		bInBattle ? btl::CharacterListSkipFlag_NotBattle : btl::CharacterListSkipFlag_None,
		[&](btl::Character* IterCharacter)
	{
		if (not bPlay)
		{
			btl::BattleGlobal::ResetBgm();
		}

		IterCharacter->GetParameter()->SetupBGM();

		bPlay = true;

		return false;
	});
}

btl::CharacterHandle btl::CharacterManager::RegisterCharacter(GfObjHandle InObjHandle, bool bInEnemy)
{
	btl::CharacterHandle Handle;

	if (InObjHandle)
	{
		uint32 Index = This->ActiveCharacterIndices.BinarySearch([InObjHandle](uint8 IterIndex)
		{
			return mm::Math::Compare(This->Characters[IterIndex].GetObjHandle().Value, InObjHandle.Value);
		});

		if (Index != NO_INDEX)
		{
			Handle.Index = This->ActiveCharacterIndices[Index];

			return Handle;
		}
	}

	uint32 StartIndex;
	uint32 EndIndex;

	GetCharacterIterRange(GfObjHandle(), bInEnemy ? btl::CharacterListMode_Enemy : btl::CharacterListMode_Player, StartIndex, EndIndex);

	for (uint32 i = StartIndex; i <= EndIndex; ++i)
	{
		if (not This->Characters[i].IsActive())
		{
			This->ActiveCharacterIndices.InsertWhere([InObjHandle](uint8 IterIndex)
			{
				return InObjHandle.Value < This->Characters[IterIndex].GetObjHandle().Value;
			}, i);

			Handle.Index = i;

			This->Characters[i].SetActive(true);
			This->Characters[i].Initialize(InObjHandle, Handle);

			return Handle;
		}
	}

	return Handle;
}

void btl::CharacterManager::ReleaseCharacter(btl::CharacterHandle InHandle, GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return;
	}

	btl::Character* Character = &This->Characters[InHandle.Index];

	if (InObjHandle != Character->GetObjHandle())
	{
		return;
	}

	int32 AIId = Character->GetAIId();

	if (AIId >= 0)
	{
		Character->SetAIId(-1);

		This->AIHandles[AIId] = btl::CharacterHandle();
	}

	Character->Initialize(GfObjHandle(), btl::CharacterHandle());
	Character->SetActive(false);

	This->ActiveCharacterIndices.Remove(InHandle.Index);
}

btl::Character* btl::CharacterManager::GetCharacter(btl::CharacterHandle InHandle)
{
	if (not InHandle)
	{
		return nullptr;
	}

	btl::Character* Character = &This->Characters[InHandle.Index];

	if (not Character->IsActive())
	{
		return nullptr;
	}

	return Character;
}

btl::Character* btl::CharacterManager::GetCharacter(GfObjHandle InObjHandle)
{
	btl::CharacterHandle Handle = GetCharacterHandle(InObjHandle);

	if (not Handle)
	{
		return nullptr;
	}

	return &This->Characters[Handle.Index];
}

btl::CharacterHandle btl::CharacterManager::GetCharacterHandle(GfObjHandle InObjHandle)
{
	btl::CharacterHandle Handle;

	if (InObjHandle)
	{
		uint32 Index = This->ActiveCharacterIndices.BinarySearch([InObjHandle](uint8 IterIndex)
		{
			return mm::Math::Compare(This->Characters[IterIndex].GetObjHandle().Value, InObjHandle.Value);
		});

		if (Index != NO_INDEX)
		{
			Handle.Index = This->ActiveCharacterIndices[Index];
		}
	}

	return Handle;
}

btl::CharacterHandle btl::CharacterManager::GetCharacterHandleByAIId(int32 InAIId)
{
	return This->AIHandles[InAIId];
}

btl::CharacterHandle btl::CharacterManager::GetControlCharacterHandle()
{
	btl::CharacterHandle Handle;

	Handle.Index = This->ControlCharacterIndex;

	return Handle;
}

btl::Character* btl::CharacterManager::GetControlCharacter()
{
	return GetCharacter(GetControlCharacterHandle());
}

btl::Character* btl::CharacterManager::GetBattleEnemyCharacter(bool bInSkipDead, bool bInSkipBlade)
{
	btl::CharacterListSkipFlags SkipFlags = btl::CharacterListSkipFlag_NotBattle;

	if (bInSkipDead)
	{
		SkipFlags |= btl::CharacterListSkipFlag_Dead;
	}

	if (bInSkipBlade)
	{
		SkipFlags |= btl::CharacterListSkipFlag_Blade;
	}

	btl::Character* EnemyCharacter = nullptr;

	ForEachCharacter(GfObjHandle(), btl::CharacterListMode_Enemy, SkipFlags, [&](btl::Character* IterCharacter)
	{
		EnemyCharacter = IterCharacter;

		return true;
	});

	return EnemyCharacter;
}

uint32 btl::CharacterManager::GetCharacterCount(GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags)
{
	uint32 StartIndex;
	uint32 EndIndex;

	if (not GetCharacterIterRange(InObjHandle, InMode, StartIndex, EndIndex))
	{
		return 0;
	}

	uint32 Count = 0;

	for (uint32 i = StartIndex; i <= EndIndex; ++i)
	{
		btl::Character* Character = &This->Characters[i];

		if (FilterCharacter(Character, InObjHandle, InSkipFlags))
		{
			Count++;
		}
	}

	return Count;
}

uint32 btl::CharacterManager::GetAliveBossCount()
{
	uint32 Count = 0;

	ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Blade,
		[&](btl::Character* IterCharacter)
	{
		if (IterCharacter->IsBoss())
		{
			Count++;
		}

		return false;
	});

	return Count;
}

btl::CharacterHandle btl::CharacterManager::GetCharacterHandle(GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags, uint32 InId)
{
	btl::CharacterHandle CharacterHandle;

	ForEachCharacter(InObjHandle, InMode, InSkipFlags, [&](btl::Character* IterCharacter)
	{
		if (IterCharacter->GetObjId() == InId)
		{
			CharacterHandle = IterCharacter->GetHandle();

			return true;
		}
		else
		{
			return false;
		}
	});

	return CharacterHandle;
}

btl::Character* btl::CharacterManager::GetCharacter(GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags, uint32 InId)
{
	btl::Character* Character = nullptr;

	ForEachCharacter(InObjHandle, InMode, InSkipFlags, [&](btl::Character* IterCharacter)
	{
		if (IterCharacter->GetObjId() == InId)
		{
			Character = IterCharacter;

			return true;
		}
		else
		{
			return false;
		}
	});

	return Character;
}

uint32 btl::CharacterManager::GetCharacterList(mm::InlineVector<btl::CharacterHandle, btl::CHARACTER_MAX>& OutCharacterHandles, GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags)
{
	uint32 StartIndex;
	uint32 EndIndex;

	if (not GetCharacterIterRange(InObjHandle, InMode, StartIndex, EndIndex))
	{
		return 0;
	}

	for (uint32 i = StartIndex; i <= EndIndex; ++i)
	{
		btl::Character* Character = &This->Characters[i];

		if (FilterCharacter(Character, InObjHandle, InSkipFlags))
		{
			OutCharacterHandles.Add(Character->GetHandle());
		}
	}

	return OutCharacterHandles.GetSize();
}

uint32 btl::CharacterManager::GetCharacterList(mm::InlineVector<btl::Character*, btl::CHARACTER_MAX>& OutCharacters, GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags)
{
	uint32 StartIndex;
	uint32 EndIndex;

	if (not GetCharacterIterRange(InObjHandle, InMode, StartIndex, EndIndex))
	{
		return 0;
	}

	for (uint32 i = StartIndex; i <= EndIndex; ++i)
	{
		btl::Character* Character = &This->Characters[i];

		if (FilterCharacter(Character, InObjHandle, InSkipFlags))
		{
			OutCharacters.Add(Character);
		}
	}

	return OutCharacters.GetSize();
}

bool btl::CharacterManager::GetCharacterIterRange(GfObjHandle InObjHandle, btl::CharacterListMode InMode, uint32& OutStartIndex, uint32& OutEndIndex)
{
	if (InMode == btl::CharacterListMode_All)
	{
		OutStartIndex = btl::PLAYER_CHARACTER_START;
		OutEndIndex = btl::ENEMY_CHARACTER_END;
	}
	else if (InMode == btl::CharacterListMode_Player)
	{
		OutStartIndex = btl::PLAYER_CHARACTER_START;
		OutEndIndex = btl::PLAYER_CHARACTER_END;
	}
	else if (InMode == btl::CharacterListMode_Enemy)
	{
		OutStartIndex = btl::ENEMY_CHARACTER_START;
		OutEndIndex = btl::ENEMY_CHARACTER_END;
	}
	else
	{
		btl::Character* Character = GetCharacter(InObjHandle);

		if (not Character)
		{
			return false;
		}

		if ((Character->IsPlayer() and InMode == btl::CharacterListMode_Friend) or (not Character->IsPlayer() and InMode == btl::CharacterListMode_Foe))
		{
			OutStartIndex = btl::PLAYER_CHARACTER_START;
			OutEndIndex = btl::PLAYER_CHARACTER_END;
		}
		else
		{
			OutStartIndex = btl::ENEMY_CHARACTER_START;
			OutEndIndex = btl::ENEMY_CHARACTER_END;
		}
	}

	return true;
}

bool btl::CharacterManager::FilterCharacter(btl::Character* InCharacter, GfObjHandle InObjHandle, btl::CharacterListSkipFlags InSkipFlags)
{
	if (not InCharacter->IsActive())
	{
		return false;
	}

	if ((InSkipFlags & btl::CharacterListSkipFlag_Self) and (InCharacter->GetObjHandle() == InObjHandle))
	{
		return false;
	}

	if ((InSkipFlags & btl::CharacterListSkipFlag_NotBattle) and not InCharacter->IsBattle())
	{
		return false;
	}

	if ((InSkipFlags & btl::CharacterListSkipFlag_Blade) and InCharacter->IsBlade())
	{
		return false;
	}

	if ((InSkipFlags & btl::CharacterListSkipFlag_Forward) and InCharacter->IsForward())
	{
		return false;
	}

	if ((InSkipFlags & btl::CharacterListSkipFlag_Backward) and InCharacter->IsBackward())
	{
		return false;
	}

	if ((InSkipFlags & btl::CharacterListSkipFlag_Dead) and InCharacter->IsDead())
	{
		return false;
	}

	if ((InSkipFlags & btl::CharacterListSkipFlag_Alive) and not InCharacter->IsDead())
	{
		return false;
	}

	return true;
}

uint32 btl::CharacterManager::GetBattleEnemyMaxLevel()
{
	uint32 MaxLevel = 0;

	ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
		[&](btl::Character* IterCharacter)
	{
		uint32 Level = IterCharacter->GetLevel();

		if (IterCharacter->IsNamed())
		{
			Level += 15;
		}

		MaxLevel = mm::Math::Max(MaxLevel, Level);

		return false;
	});

	return MaxLevel;
}

void btl::CharacterManager::NotifyChallengeNextWave()
{
	ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		btl::CharacterListSkipFlag_None,
		[&](btl::Character* IterCharacter)
	{
		if (IterCharacter->IsDead())
		{
			IterCharacter->SetDeadVanish();
		}

		return false;
	});
}

void btl::CharacterManager::BattleEndInitialize()
{
	for (uint32 i = 0; i < This->ActiveCharacterIndices.GetSize(); ++i)
	{
		uint8 CharacterIndex = This->ActiveCharacterIndices[i];
		btl::Character* Character = &This->Characters[CharacterIndex];

		if (not Character->IsBlade() and (Character->IsPlayer() or not Character->IsDead()))
		{
			Character->BattleEndInitialize();
		}
	}
}

bool btl::CharacterManager::IsExistAlivePlayer()
{
	return GetCharacterCount(GfObjHandle(), btl::CharacterListMode_Player, btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Dead) > 0;
}

bool btl::CharacterManager::IsExistBattlePlayer()
{
	return ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Player,
		btl::CharacterListSkipFlag_NotBattle,
		[&](btl::Character* IterCharacter)
	{
		return not IterCharacter->IsFieldReaction();
	});
}

bool btl::CharacterManager::IsExistBattleEnemy(bool* bOutEnterBattleDamage, GfObjHandle InIgnoreObjHandle, bool bInSkipBlade)
{
	bool bExist = false;

	btl::CharacterListSkipFlags SkipFlags = btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Self;

	if (bInSkipBlade)
	{
		SkipFlags |= btl::CharacterListSkipFlag_Blade;
	}

	ForEachCharacter(InIgnoreObjHandle, btl::CharacterListMode_Enemy, SkipFlags, [&](btl::Character* IterCharacter)
	{
		if (bOutEnterBattleDamage)
		{
			if (IterCharacter->IsEnterBattleNow() or not IterCharacter->IsDead())
			{
				*bOutEnterBattleDamage |= IterCharacter->IsEnterBattleDamage();

				bExist = true;
			}
		}
		else
		{
			if (not IterCharacter->IsDead())
			{
				bExist = true;

				return true;
			}
		}

		return false;
	});

	return bExist;
}

bool btl::CharacterManager::IsExistBattleChallengeEnemy()
{
	return ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Dead,
		[&](btl::Character* IterCharacter)
	{
		if (GfGameInsideBattleLock::IsActive() and not IterCharacter->IsInsideBattleLock())
		{
			return false;
		}

		if (IterCharacter->GetParameter()->IsBattleChallengeTarget())
		{
			return true;
		}

		if (IterCharacter->IsBattle())
		{
			return true;
		}

		return false;
	});
}

bool btl::CharacterManager::IsExistEnemyBattleArrange(uint32 InArrangeId)
{
	return ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
		[&](btl::Character* IterCharacter)
	{
		return IterCharacter->GetObjId() == InArrangeId;
	});
}

bool btl::CharacterManager::IsExistAlwaysAwakening()
{
	return ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
		[&](btl::Character* IterCharacter)
	{
		return IterCharacter->GetParameter()->IsAlwaysAwakening();
	});
}

bool btl::CharacterManager::IsExistInvalidHikariSpAttack()
{
	return ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Enemy,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
		[&](btl::Character* IterCharacter)
	{
		return IterCharacter->GetParameter()->IsInvalidHikariSpAttack();
	});
}

bool btl::CharacterManager::IsExistPneuma()
{
	return ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Player,
		btl::CharacterListSkipFlag_Forward,
		[&](btl::Character* IterCharacter)
	{
		return IterCharacter->GetObjId() == GfBladeId_Pneuma;
	});
}

bool btl::CharacterManager::IsExistPartyDeadDriver(GfObjHandle InIgnoreObjHandle)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);

		if (not DriverObjHandle or DriverObjHandle == InIgnoreObjHandle)
		{
			continue;
		}

		btl::Character* DriverCharacter = GetCharacter(DriverObjHandle);

		if (DriverCharacter and DriverCharacter->IsDead())
		{
			return true;
		}
	}

	return false;
}

bool btl::CharacterManager::IsCharacterDead(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return true;
	}

	btl::Character* Character = GetCharacter(InObjHandle);

	if (not Character)
	{
		return true;
	}

	if (Character->IsDead())
	{
		return true;
	}

	return false;
}

btl::CharacterManager::CharacterManager()
{
}

btl::CharacterManager::~CharacterManager()
{
}
