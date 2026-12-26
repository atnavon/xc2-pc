#include "EnemyParameter.h"

#include "BalanceAccess.h"
#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "CharacterManager.h"
#include "DataManager.h"
#include "Utility.h"

#include "gf/GfBdat_BTL_Aura.h"
#include "gf/GfBdat_BTL_Bl_KizunaLinkSet.h"
#include "gf/GfBdat_BTL_EnAwake.h"
#include "gf/GfBdat_CHR_Bl.h"
#include "gf/GfBdat_CHR_EnArrange.h"
#include "gf/GfBdat_CHR_EnParam.h"
#include "gf/GfBdat_MSG_btl_aura_ms.h"
#include "gf/GfBdat_MSG_btl_buff_ms.h"
#include "gf/GfBdat_RSC_En.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataEnemy.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfGameManager.h"
#include "gf/GfGamePad.h"
#include "gf/GfGameParty.h"
#include "gf/GfMenuObjBuff.h"
#include "gf/GfMountManager.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSaveData.h"

btl::EnemyParameter::EnemyParameter()
{
	EnemyFlags.Set(btl::EnemyParameterFlag_LevelDiffDamage);
	EnemyFlags.Set(btl::EnemyParameterFlag_FallDeadDrop);
}

btl::EnemyParameter::~EnemyParameter()
{
	btl::DataManager::ReleaseEnemyGroup(ObjHandle);
}

void btl::EnemyParameter::Initialize(GfObjHandle InObjHandle, btl::CharacterParameterHandle InHandle)
{
	btl::CharacterParameter::Initialize(InObjHandle, InHandle);

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.IsEnemyBlade())
	{
		Flags.Set(btl::CharacterParameterFlag_Blade);
	}

	UpdateBuddy();

	Flags.Set(btl::CharacterParameterFlag_Forward, not IsBlade());

	GfDataObjAcc DataAcc(InObjHandle);

	EnemyData = DataAcc.GetEnemyData();
	Family = RSC_En_TypeFamily(EnemyData->ResourceId);
	Material = RSC_En_Material(EnemyData->ResourceId);
	ChallengeScore = CHR_EnArrange_Score(ObjId);
	ChallengeEtherCube = CHR_EnArrange_ECube(ObjId);
	DeadSeIndex = RSC_En_DeadSeNum(EnemyData->ResourceId);
	ElementalAwakeId = CHR_EnParam_AwakeLev(EnemyData->ParamId);
	ElementalAwakeResistantAttributeCount = 0;
	ElementalAwakeAttackRate = 1.0f;
	ElementalAwakeRecastRate = 1.0f;
	EnemyFlags.Clear(btl::EnemyParameterFlag_Angry);
	EnemyFlags.Clear(btl::EnemyParameterFlag_ElementalAwake);
	EnemyFlags.Set(btl::EnemyParameterFlag_InvalidTarget, IsBlade() or CHR_EnArrange_NoTarget(ObjId));
	EnemyFlags.Set(btl::EnemyParameterFlag_InvalidHikariSpAttack, CHR_EnArrange_HikariSP4(ObjId));
	EnemyFlags.Set(btl::EnemyParameterFlag_AlwaysAwakening, CHR_EnArrange_Homuri(ObjId));
	EnemyFlags.Set(btl::EnemyParameterFlag_Child, CHR_EnArrange_Child(ObjId));
	EnemyFlags.Set(btl::EnemyParameterFlag_InvalidWarp, CHR_EnArrange_NoWarp(ObjId));
	EnemyFlags.Set(btl::EnemyParameterFlag_LevelDiffDamage, not CHR_EnArrange_IgnoreLevPow(ObjId));
	EnemyFlags.Set(btl::EnemyParameterFlag_FallDeadDrop, not CHR_EnArrange_Salvage(ObjId));
	EnemyFlags.Set(btl::EnemyParameterFlag_BattleChallengeTarget, not CHR_EnArrange_NoChgBtl(ObjId));
	EnemyFlags.Set(btl::EnemyParameterFlag_LadyTarget, CHR_EnParam_TrgRndLady(EnemyData->ParamId));
	EnemyFlags.Set(btl::EnemyParameterFlag_EatTarget, RSC_En_Bait(EnemyData->ResourceId));

	if (IsBlade())
	{
		uint32 BladeId = CHR_EnArrange_BladeID(ObjId);
		uint32 KizunaLinkSetId = CHR_Bl_BKLSet(BladeId);

		KizunaLinkId = BTL_Bl_KizunaLinkSet_KizunaLink1(KizunaLinkSetId);
	}

	AngryAuraId = CHR_EnParam_Aura(EnemyData->ParamId);
	AngryRemaining = -1.0f;
	AngryAttribute = GfAttribute_COUNT;
	LadyTargetGroupIndex = NO_INDEX;
	SpecialBgmConditionId = 0;
	OverwriteAttribute = GfAttribute_COUNT;
}

void btl::EnemyParameter::InitializeArtsPalettes()
{
	InitializeArtsPalette(0);

	bool bNormalAttack = false;

	if (not IsBlade())
	{
		if (uint32 FirstArtsId = CHR_EnParam_NormalAttackTop(EnemyData->ParamId))
		{
			btl::ArtsPaletteData& ArtsPalette = GetArtsPalette(0);

			for (uint32 i = 0; i < btl::AUTO_ATTACK_MAX; ++i)
			{
				btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(i, true);

				if (ArtsSlot.GetArtsId() != FirstArtsId + i)
				{
					ArtsSlot.Initialize(FirstArtsId + i, i, 1.0f);
					ArtsSlot.SetDataType(btl::ArtsDataType_Enemy);
				}

				ArtsSlot.SetBaseLevel(1);
				ArtsSlot.SetLevel(1);
				ArtsSlot.SetCharacter(CharacterHandle);

				const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();

				for (uint32 k = 1; k <= btl::ARTS_LEVEL_MAX_WITH_AWAKENING; ++k)
				{
					ArtsSlot.SetRecast(k, ArtsData.GetRecast(k));
				}
			}

			bNormalAttack = true;
		}
	}

	Flags.Set(btl::CharacterParameterFlag_AutoAttackArts, bNormalAttack);
}

void btl::EnemyParameter::InitializeAttack()
{
	btl::CharacterParameter::InitializeAttack();

	WeaponEffectType = btl::HitEffectType_Blunt;
	WeaponItemId = GetWeaponId(NO_INDEX);
	WeaponDamage = 1;
	WeaponStability = btl::BalanceAccess::GetEnemyWeaponStability();

	GuardAttackPositionBitmap.Clear();

	if (CHR_EnParam_GrdDirFront(EnemyData->ParamId))
	{
		GuardAttackPositionBitmap.Set(btl::AttackPosition_Front);
	}

	if (CHR_EnParam_GrdDirLeft(EnemyData->ParamId))
	{
		GuardAttackPositionBitmap.Set(btl::AttackPosition_Left);
	}

	if (CHR_EnParam_GrdDirRight(EnemyData->ParamId))
	{
		GuardAttackPositionBitmap.Set(btl::AttackPosition_Right);
	}

	if (CHR_EnParam_GrdDirBack(EnemyData->ParamId))
	{
		GuardAttackPositionBitmap.Set(btl::AttackPosition_Back);
	}

	ResistReactionBitmap = btl::ReactionTypeBitmap::FromRawValue(CHR_EnParam_RstFiCombo(EnemyData->ParamId));
	InvalidReactionBitmap = btl::ReactionTypeBitmap::FromRawValue(CHR_EnParam_IvdFiCombo(EnemyData->ParamId));
}

bool btl::EnemyParameter::InitializeEnhance()
{
	uint32 MasterArrangeId;

	if (IsBlade())
	{
		btl::Character* BuddyCharacter = GetBuddyCharacter();

		if (not BuddyCharacter)
		{
			return false;
		}

		MasterArrangeId = BuddyCharacter->GetObjId();
	}
	else
	{
		MasterArrangeId = ObjId;
	}

	if (not MasterArrangeId)
	{
		return false;
	}

	mm::InlineVector<uint16, 64> EnhanceIds;

	if (GfDataEnemy::GetEnhance(EnhanceIds, MasterArrangeId))
	{
		for (uint16 EnhanceId : EnhanceIds)
		{
			AddEnhance(EnhanceId);
		}
	}

	btl::CharacterParameter::InitializeEnhance();

	return true;
}

void btl::EnemyParameter::SetResistantAttribute(GfAttribute InAttribute, uint32 InSourceGroupIndex, bool bInEnhance)
{
	ResistantAttributeBitmap.Set(InAttribute);

	if (InSourceGroupIndex != NO_INDEX and bInEnhance)
	{
		ResistantAttributeHateProc(InSourceGroupIndex);
	}

	if (not EnemyFlags.Test(btl::EnemyParameterFlag_ElementalAwake) and ElementalAwakeId)
	{
		uint32 AwakeProbability = IsAngry() ? BTL_EnAwake_AngryProb(ElementalAwakeId) : BTL_EnAwake_NormalProb(ElementalAwakeId);
		float AwakeRate = AwakeProbability / 100.0f;

		if (AwakeProbability != 0 and not btl::BattleGlobal::IsDifficultyEasyOrNormal())
		{
			AwakeRate += (btl::BattleGlobal::GetDifficultyEnemyPower() - 1.0f) * 0.08f;
		}

		if (AwakeRate >= 1.0f or mm::ThreadRand::Float() <= AwakeRate)
		{
			SetupElementalAwakeParam();
		}
	}
}

void btl::EnemyParameter::BattleStart()
{
	btl::CharacterParameter::BattleStart();

	if (IsBoss())
	{
		btl::BattleGlobal::SetBossEnemy(true);
	}

	if (IsNamed())
	{
		btl::BattleGlobal::SetNamedEnemy(true);
	}

	if (btl::BalanceAccess::IsSpPlayerZombieEnemy(ObjId))
	{
		btl::BattleGlobal::SetSpPlayerZombieEnemy(true);
	}

	if (CHR_EnArrange_Hikari(ObjId))
	{
		btl::BattleGlobal::SetAlwaysHikari(true);
	}

	if (CHR_EnArrange_PGMax(ObjId))
	{
		if (btl::BattleGlobal::IsBattle())
		{
			btl::DataManager::FluctuatePartyGauge(btl::PartyGaugeFluctuateType_BattleStartMax);
		}
		else
		{
			btl::BattleGlobal::SetStartPartyGaugeMax();
		}
	}

	if (IsInvalidWarp())
	{
		btl::BattleGlobal::SetInvalidWarp(true);
	}

	SpecialBgmConditionId = 0;

	SetupBGM();
}

void btl::EnemyParameter::BattleEnd()
{
	btl::CharacterParameter::BattleEnd();

	btl::DataManager::ReleaseEnemyGroup(ObjHandle);
}

void btl::EnemyParameter::BattleEndInitialize()
{
	btl::CharacterParameter::BattleEndInitialize();

	SpecialBgmConditionId = 0;
}

void btl::EnemyParameter::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not IsActive())
	{
		return;
	}

	btl::CharacterParameter::PreUpdate(InUpdateInfo);

	if (EnemyFlags.Test(btl::EnemyParameterFlag_ElementalAwake))
	{
		SetupElementalAwakeParam();
	}
}

void btl::EnemyParameter::Update(const fw::UpdateInfo& InUpdateInfo, bool bInHateDecay)
{
	if (not IsActive())
	{
		return;
	}

	if (IsAngry() and not IsBlade())
	{
		if (IsBattle())
		{
			AngryNoBattleElapsed = 0.0f;
		}
		else
		{
			AngryNoBattleElapsed += InUpdateInfo.ElapsedGameTime;
		}

		bool bClearAngry = AngryNoBattleElapsed >= 1.0f;

		if (AngryRemaining > 0.0f)
		{
			AngryRemaining -= InUpdateInfo.ElapsedGameTime;

			bClearAngry |= AngryRemaining <= 0.0f;
		}

		if (bClearAngry)
		{
			SetAngry(false);
		}
	}

	CheckChangeAttribute();
	UpdateHate(InUpdateInfo, bInHateDecay);

	if ((IsDriver() or IsBlade()) and IsDummyBuddy())
	{
		btl::CharacterManager::ForEachCharacter(
			ObjHandle,
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_Self,
			[&](btl::Character* IterCharacter)
		{
			if (ObjHandle == IterCharacter->GetBuddyObjHandle())
			{
				SetBuddy(IterCharacter->GetObjHandle(), false);

				return true;
			}

			return false;
		});
	}

	btl::CharacterParameter::Update(InUpdateInfo, bInHateDecay);
}

void btl::EnemyParameter::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not IsActive())
	{
		return;
	}

	if (not IsBattle())
	{
		return;
	}

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		if (btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(i)))
		{
			float HateAdd = DriverCharacter->GetParameter()->GetSpecialEnhanceRate(btl::SpecialEnhanceType_HateUp);

			if (HateAdd != 0.0f)
			{
				AddHate(i, btl::HateType_Normal, HateAdd);
			}

			HateGroups[i].DecayRate = 1.0f + DriverCharacter->GetParameter()->GetSpecialEnhanceRate(btl::SpecialEnhanceType_HateReductionUp);
		}
	}
}

void btl::EnemyParameter::UpdateBuddy()
{
	GfObjMountType MountType;

	if (IsBlade())
	{
		MountType = GfObjMountType_Out;
	}
	else
	{
		MountType = GfObjMountType_Blade;
	}

	GfObjHandle NewBuddyObjHandle = GfMountManager::GetObjHandle(ObjHandle, GfObjMountSlot_Weapon, MountType);
	bool bDummyBuddy = false;

	if (IsDriver())
	{
		bDummyBuddy = GfDataBlade::IsDummyBlade(CHR_EnArrange_BladeID(ObjId));
	}

	if (NewBuddyObjHandle == ObjHandle)
	{
		NewBuddyObjHandle = GfObjHandle();
		bDummyBuddy = true;
	}

	SetBuddy(NewBuddyObjHandle, bDummyBuddy);
}

void btl::EnemyParameter::UpdateLadyTarget()
{
	if (not IsLadyTarget())
	{
		return;
	}

	mm::InlineVector<uint32, btl::PLAYER_GROUP_MAX> GroupIndices;

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i))
		{
			if (btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle))
			{
				if (not DriverCharacter->IsDead())
				{
					if (DriverCharacter->GetParameter()->GetGender() == GfGender_Female)
					{
						GroupIndices.Add(i);
					}
					else if (btl::Character* BuddyCharacter = DriverCharacter->GetBuddyCharacter())
					{
						if (BuddyCharacter->GetParameter()->GetGender() == GfGender_Female)
						{
							GroupIndices.Add(i);
						}
					}
				}
			}
		}
	}

	if (GroupIndices.IsEmpty())
	{
		LadyTargetGroupIndex = NO_INDEX;
	}
	else
	{
		LadyTargetGroupIndex = GroupIndices.Rand();
	}
}

int32 btl::EnemyParameter::ApplyStatusEnhanceAndDifficulty(int32 InValue, btl::EnhanceType InMulType, btl::EnhanceType InAddType) const
{
	float Value = ApplyStatusEnhance(InValue, InMulType, InAddType) * btl::BattleGlobal::GetDifficultyEnemyStatusRate();
	int32 Result = mm::Math::Trunc(Value);

	if (Value - Result > 0.35f)
	{
		Result++;
	}

	return Result;
}

void btl::EnemyParameter::SetupBGM()
{
	uint32 BgmConditionId = GetBgmConditionId();

	if (btl::BattleGlobal::SetBgm(BgmConditionId))
	{
		if (btl::BattleChallengeManager::IsProc())
		{
			btl::BattleChallengeManager::SetBgm(BgmConditionId);
		}
	}
}

bool btl::EnemyParameter::SetAngry(bool bInEnable, float InDuration)
{
	if (not AngryAuraId)
	{
		return false;
	}

	if (bInEnable != IsAngry())
	{
		if (bInEnable)
		{
			AngryRemaining = InDuration;
		}
		else
		{
			AngryRemaining = -1.0f;
		}

		EnemyFlags.Set(btl::EnemyParameterFlag_Angry, bInEnable);

		btl::Character* Character = GetCharacter();

		if (bInEnable)
		{
			SetAdditionalEnhance(btl::AdditionalEnhanceType_Angry1, BTL_Aura_Enhance1(AngryAuraId));
			SetAdditionalEnhance(btl::AdditionalEnhanceType_Angry2, BTL_Aura_Enhance2(AngryAuraId));
			SetAdditionalEnhance(btl::AdditionalEnhanceType_Angry3, BTL_Aura_Enhance3(AngryAuraId));

			uint32 ChangeAttribute = BTL_Aura_ChangeAtr(AngryAuraId);

			if (ChangeAttribute == 0xFE)
			{
				AngryAttribute = (GfAttribute)mm::ThreadRand::Int(GfAttribute_Fire, GfAttribute_Dark);
			}
			else if (ChangeAttribute == 0xFF)
			{
				AngryAttribute = GfAttribute_COUNT;
			}
			else
			{
				AngryAttribute = (GfAttribute)ChangeAttribute;
			}

			if (uint32 NameId = BTL_Aura_Name(AngryAuraId))
			{
				GfMenuObjBuffOpenParams OpenParams;

				OpenParams.Type = GfMenuObjBuffType_Buff;
				OpenParams.TextSheet = btl_aura_ms;
				OpenParams.TextId = NameId;
				OpenParams.Position = Character->GetCenterPosition();

				GfMenuObjBuff::Open(OpenParams);
			}

			btl::EnhanceEffect EnhanceEffect;

			if (GetAdditionalEnhanceEffect(EnhanceEffect, btl::EnhanceType_AngryResetHate))
			{
				ResetHate(NO_INDEX, false);
			}

			if (GetAdditionalEnhanceEffect(EnhanceEffect, btl::EnhanceType_AngryElementalComboDurationDown))
			{
				Character->GetElementalCombo().MulTimeRemainingSpeed(1.0f + EnhanceEffect.Rate);
			}

			if (GetAdditionalEnhanceEffect(EnhanceEffect, btl::EnhanceType_PerfectAvoidAdd))
			{
				AddPerfectAvoid(mm::Math::Trunc(EnhanceEffect.Rate));
			}

			if (GetAdditionalEnhanceEffect(EnhanceEffect, btl::EnhanceType_AngrySpread))
			{
				btl::CharacterManager::ForEachCharacter(
					ObjHandle,
					btl::CharacterListMode_Friend,
					btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self,
					[&](btl::Character* IterCharacter)
				{
					float Range = IterCharacter->GetParameter()->GetRadius() + EnhanceEffect.Rate;

					if (btl::Utility::CheckInRange(Character->GetPosition(), IterCharacter, Range, false) and not IterCharacter->IsAngry())
					{
						IterCharacter->GetParameter()->SetAngry(true);
					}

					return false;
				});
			}

			if (btl::BattleGlobal::IsDifficultyAngryBuff())
			{
				AngryArtsCount = mm::Math::Min(AngryArtsCount + btl::BalanceAccess::GetAngryPerfectAvoidCount(), UINT8_MAX);
			}

			Character->NotifyAngryStart();

			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Foe,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
				[&](btl::Character* IterCharacter)
			{
				IterCharacter->NotifyEnemyAngry();

				return false;
			});

			btl::BattleGlobal::Tutorial(btl::TutorialType_Angry);
		}
		else
		{
			SetAdditionalEnhance(btl::AdditionalEnhanceType_Angry1, 0);
			SetAdditionalEnhance(btl::AdditionalEnhanceType_Angry2, 0);
			SetAdditionalEnhance(btl::AdditionalEnhanceType_Angry3, 0);

			PerfectAvoidCount = 0;
			AngryArtsCount = 0;

			Character->NotifyAngryEnd();
		}

		return true;
	}
	else if (bInEnable)
	{
		if (InDuration >= 0.0f)
		{
			if (AngryRemaining >= 0.0f)
			{
				AngryRemaining = mm::Math::Max(AngryRemaining, InDuration);
			}
		}
		else
		{
			AngryRemaining = InDuration;
		}
	}

	return false;
}

void btl::EnemyParameter::UseAngryArts()
{
	if (IsBlade())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			BuddyCharacter->GetParameter()->UseAngryArts();

			return;
		}
	}

	if (AngryArtsCount > 0)
	{
		AngryArtsCount--;
	}
}

void btl::EnemyParameter::EndElementalAwake()
{
	if (EnemyFlags.Test(btl::EnemyParameterFlag_ElementalAwake))
	{
		if (btl::Character* Character = GetCharacter())
		{
			Character->NotifyElementalAwakeEnd();
		}
	}

	EnemyFlags.Clear(btl::EnemyParameterFlag_ElementalAwake);

	ElementalAwakeResistantAttributeCount = 0;
	ElementalAwakeAttackRate = 1.0f;
	ElementalAwakeRecastRate = 1.0f;
	ElementalAwakeReduceElementalComboFrame = 0;
}

float btl::EnemyParameter::GetElementalAwakeAttackRate() const
{
	if (IsBlade())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			return BuddyCharacter->GetParameter()->GetElementalAwakeAttackRate();
		}

		return 1.0f;
	}

	return ElementalAwakeAttackRate;
}

float btl::EnemyParameter::GetElementalAwakeRecastRate() const
{
	if (IsBlade())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			return BuddyCharacter->GetParameter()->GetElementalAwakeRecastRate();
		}

		return 1.0f;
	}

	return ElementalAwakeRecastRate;
}

float btl::EnemyParameter::GetElementalAwakeReduceElementalComboFrame() const
{
	if (IsBlade())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			return BuddyCharacter->GetParameter()->GetElementalAwakeReduceElementalComboFrame();
		}

		return 0.0f;
	}

	return ElementalAwakeReduceElementalComboFrame;
}

GfAttribute btl::EnemyParameter::GetAttribute() const
{
	if (OverwriteAttribute != GfAttribute_COUNT)
	{
		return OverwriteAttribute;
	}

	if (IsAngry())
	{
		if (AngryAttribute != GfAttribute_COUNT)
		{
			return AngryAttribute;
		}
	}

	return btl::CharacterParameter::GetAttribute();
}

uint32 btl::EnemyParameter::GetWeaponId(uint32 InBladeSlot) const
{
	GfDataObjAcc DriverDataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);

	return DriverDataAcc.GetWeaponItemId(0);
}

btl::ArtsPaletteData& btl::EnemyParameter::GetArtsPalette(uint32 InIndex)
{
	return ArtsPaletteData;
}

uint32 btl::EnemyParameter::GetArtsPaletteCount()
{
	return 1;
}

uint32 btl::EnemyParameter::GetHateGroupIndex()
{
	if (IsBattle())
	{
		return HateGroupIndex;
	}
	else
	{
		return NO_INDEX;
	}
}

void btl::EnemyParameter::AddHate(uint32 InGroupIndex, btl::HateType InType, float InValue)
{
	if (btl::BattleGlobal::IsAwakening())
	{
		return;
	}

	btl::EnemyHateGroupData& HateGroupData = HateGroups[InGroupIndex];

	HateGroupData.Values[InType] = mm::Math::Max(HateGroupData.Values[InType] + InValue, 0.0f);
	HateGroupData.bClear = false;
}

void btl::EnemyParameter::MulHate(uint32 InGroupIndex, btl::HateType InType, float InRate)
{
	if (btl::BattleGlobal::IsAwakening())
	{
		return;
	}

	btl::EnemyHateGroupData& HateGroupData = HateGroups[InGroupIndex];

	HateGroupData.Values[InType] = mm::Math::Max(HateGroupData.Values[InType] * InRate, 0.0f);
	HateGroupData.bClear = false;
}

void btl::EnemyParameter::ResetHate(uint32 InGroupIndex, bool bInResetStart)
{
	if (InGroupIndex == NO_INDEX)
	{
		if (bInResetStart)
		{
			EnemyFlags.Clear(btl::EnemyParameterFlag_StartHate);
		}

		for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
		{
			ResetHate(i, false);
		}
	}
	else
	{
		btl::EnemyHateGroupData& HateGroupData = HateGroups[InGroupIndex];

		if (not HateGroupData.bClear)
		{
			for (uint32 i = 0; i < btl::HateType_COUNT; ++i)
			{
				HateGroupData.Values[i] = 0.0f;
			}

			HateGroupData.DecayRate = 1.0f;
			HateGroupData.bDead = false;
			HateGroupData.bClear = true;
		}
	}
}

void btl::EnemyParameter::SetOverwriteAttribute(GfAttribute InAttribute)
{
	OverwriteAttribute = InAttribute;
}

bool btl::EnemyParameter::IsEnemyParameter() const
{
	return true;
}

bool btl::EnemyParameter::IsInvalidTarget() const
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_InvalidTarget);
}

bool btl::EnemyParameter::IsInvalidWarp() const
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_InvalidWarp);
}

bool btl::EnemyParameter::IsLadyTarget()
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_LadyTarget);
}

bool btl::EnemyParameter::IsEnableLevelDiffDamage() const
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_LevelDiffDamage);
}

bool btl::EnemyParameter::IsAngry() const
{
	if (IsBlade())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			return BuddyCharacter->IsAngry();
		}
	}

	return EnemyFlags.Test(btl::EnemyParameterFlag_Angry);
}

bool btl::EnemyParameter::IsAngryArts() const
{
	if (IsBlade())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			return BuddyCharacter->GetParameter()->IsAngryArts();
		}
	}

	return AngryArtsCount > 0;
}

bool btl::EnemyParameter::IsElementalAwake() const
{
	if (IsBlade())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			return BuddyCharacter->IsElementalAwake();
		}
	}

	return EnemyFlags.Test(btl::EnemyParameterFlag_ElementalAwake);
}

bool btl::EnemyParameter::IsBoss() const
{
	return EnemyData->Flags & GfEnemyDataFlag_Boss;
}

bool btl::EnemyParameter::IsNamed() const
{
	return EnemyData->Flags & GfEnemyDataFlag_Named;
}

bool btl::EnemyParameter::IsBossOrNamed() const
{
	return EnemyData->Flags & (GfEnemyDataFlag_Named | GfEnemyDataFlag_Boss);
}

bool btl::EnemyParameter::IsEatTarget() const
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_EatTarget);
}

bool btl::EnemyParameter::IsFallDeadDrop() const
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_FallDeadDrop);
}

uint32 btl::EnemyParameter::GetDeadSeIndex() const
{
	return DeadSeIndex;
}

uint32 btl::EnemyParameter::GetEatCount() const
{
	return EatCount;
}

void btl::EnemyParameter::IncEatCount()
{
	if (EatCount != UINT8_MAX)
	{
		EatCount++;
	}
}

bool btl::EnemyParameter::IsChild() const
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_Child);
}

bool btl::EnemyParameter::IsAlwaysAwakening() const
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_AlwaysAwakening);
}

bool btl::EnemyParameter::IsInvalidHikariSpAttack() const
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_InvalidHikariSpAttack);
}

bool btl::EnemyParameter::IsBattleChallengeTarget() const
{
	return EnemyFlags.Test(btl::EnemyParameterFlag_BattleChallengeTarget);
}

void btl::EnemyParameter::SetBuddy(GfObjHandle InObjHandle, bool bInDummy)
{
	btl::CharacterParameter::SetBuddy(InObjHandle, bInDummy);

	if (InObjHandle)
	{
		GroupIndex = btl::DataManager::GetEnemyGroupIndex(ObjHandle);

		if (GroupIndex == NO_INDEX)
		{
			GfObjHandle DriverObjHandle;
			GfObjHandle BladeObjHandle;

			if (IsBlade())
			{
				DriverObjHandle = InObjHandle;
				BladeObjHandle = ObjHandle;
			}
			else
			{
				DriverObjHandle = ObjHandle;
				BladeObjHandle = InObjHandle;
			}

			GroupIndex = btl::DataManager::RegisterEnemyGroup(DriverObjHandle, BladeObjHandle);
		}
	}
	else
	{
		btl::DataManager::ReleaseEnemyGroup(ObjHandle);
	}
}

uint32 btl::EnemyParameter::GetChallengeScore() const
{
	return ChallengeScore;
}

uint32 btl::EnemyParameter::GetChallengeEtherCube() const
{
	return ChallengeEtherCube;
}

uint32 btl::EnemyParameter::GetBgmConditionId()
{
	if (IsNamed()
		and GfGameManager::IsEnableSpecialBgm()
		and not btl::BattleChallengeManager::IsProc())
	{
		if (SpecialBgmConditionId)
		{
			return SpecialBgmConditionId;
		}

		mm::InlineVector<uint16, GF_PARTY_ACTIVE_MAX* GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE> SpecialBgmConditionIds;

		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (GfGameParty::GetHandleDriver(i))
			{
				for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++j)
				{
					if (GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i, j))
					{
						switch (GfObjUtil::GetId(BladeObjHandle))
						{
							case GfBladeId_Shulk:
							case GfBladeId_Fiorung:
								SpecialBgmConditionIds.Add(82);
								break;
							case GfBladeId_Elma:
								SpecialBgmConditionIds.Add(84);
								break;
						}
					}
				}
			}
		}

		if (not SpecialBgmConditionIds.IsEmpty())
		{
			SpecialBgmConditionId = SpecialBgmConditionIds.Rand();

			return SpecialBgmConditionId;
		}
	}

	return CHR_EnArrange_BGMID(ObjId);
}

void btl::EnemyParameter::UpdateHate(const fw::UpdateInfo& InUpdateInfo, bool bInHateDecay)
{
	if (not IsBattle() or IsBlade())
	{
		ResetHate(NO_INDEX, true);

		HateGroupIndex = NO_INDEX;
		HateChangeRemaining = 0.0f;

		return;
	}

	bool bInvalidGroup[btl::PLAYER_GROUP_MAX] = {};
	btl::Character* GroupCharacters[btl::PLAYER_GROUP_MAX] = {};

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		GroupCharacters[i] = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(i));

		if (GroupCharacters[i])
		{
			bInvalidGroup[i] = GroupCharacters[i]->IsDead();
		}
		else
		{
			bInvalidGroup[i] = true;
		}
	}

	mm::Vec3 Position;
	bool bValidPosition = btl::Utility::GetObjectPosition(ObjHandle, Position);
	uint32 NewHateGroupIndex = NO_INDEX;

	if (IsInvalidTarget())
	{
		ResetHate(NO_INDEX, true);

		mm::InlineVector<uint32, btl::PLAYER_GROUP_MAX> GroupIndices;

		for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
		{
			if (not bInvalidGroup[i])
			{
				GroupIndices.Add(i);
			}
		}

		if (not GroupIndices.IsEmpty())
		{
			NewHateGroupIndex = GroupIndices.Rand();
		}
	}
	else
	{
		float BestHateValue = 0.0f;

		for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
		{
			btl::EnemyHateGroupData& HateGroupData = HateGroups[i];

			if (bInvalidGroup[i])
			{
				if (not HateGroupData.bDead)
				{
					float HateKeepRate = 0.0f;

					if (GroupCharacters[i])
					{
						HateKeepRate = GroupCharacters[i]->SatisfyEnhanceCondition(btl::EnhanceType_DeadKeepHate);
					}

					if (HateKeepRate > 0.0f)
					{
						for (uint32 j = 0; j < btl::HateType_COUNT; ++j)
						{
							MulHate(i, (HateType)j, HateKeepRate);
						}
					}
					else
					{
						ResetHate(i, false);
					}

					HateGroupData.bDead = true;
				}
			}
			else
			{
				HateGroupData.bDead = false;

				if (not EnemyFlags.Test(btl::EnemyParameterFlag_StartHate))
				{
					HateGroupData.Values[btl::HateType_Normal] += GroupCharacters[i]->GetEnhanceRate(btl::EnhanceType_StartHateUp, nullptr, false);
				}

				if (not btl::BattleGlobal::IsAwakening() and bInHateDecay)
				{
					bool bNearRange = true;

					if (bValidPosition)
					{
						bNearRange = btl::Utility::CheckInRange(Position, GroupCharacters[i], btl::BalanceAccess::GetHateNearRange(), false);
					}

					if (not bNearRange and HateGroupData.Values[btl::HateType_Normal] > 0.0f)
					{
						uint32 Level = GroupCharacters[i]->GetLevel();
						float DecayValue = HateGroupData.DecayRate;

						DecayValue *= ml::FrameToTime(btl::BalanceAccess::GetHateDecay() + (btl::BalanceAccess::GetHateLevelDecay() * (Level - 1.0f)));

						HateGroupData.Values[btl::HateType_Normal] = mm::Math::Max(HateGroupData.Values[btl::HateType_Normal] - DecayValue, 0.0f);
					}

					if (HateGroupData.Values[btl::HateType_Arts] > 0.0f)
					{
						float DecayValue = HateGroupData.DecayRate;

						DecayValue *= btl::BalanceAccess::GetHateArtsDecay();

						if (i == HateGroupIndex)
						{
							DecayValue *= btl::BattleGlobal::GetDifficultyHateDecayRate();
						}

						if (not bNearRange)
						{
							DecayValue *= btl::BalanceAccess::GetHateArtsFarDecayRate();
						}

						HateGroupData.Values[btl::HateType_Arts] = mm::Math::Max(HateGroupData.Values[btl::HateType_Arts] - DecayValue, 0.0f);
					}
				}

				float HateValue = 0.0f;

				for (uint32 j = 0; j < btl::HateType_COUNT; ++j)
				{
					HateValue += HateGroupData.Values[j];
				}

				if (i == HateGroupIndex)
				{
					HateValue = mm::Math::Max(HateValue, 0.01f);
				}

				if (HateValue > BestHateValue)
				{
					BestHateValue = HateValue;
					NewHateGroupIndex = i;
				}
			}
		}
	}

	EnemyFlags.Set(btl::EnemyParameterFlag_StartHate);

	if (NewHateGroupIndex == NO_INDEX and bValidPosition)
	{
		uint32 TargetType = CHR_EnParam_Hate0Target(EnemyData->ParamId);
		uint32 AreaType = CHR_EnArrange_BatAreaType(EnemyData->ArrangeId);
		float AreaDistanceSqr;

		if (mm::OneOf(AreaType, 1, 3))
		{
			AreaDistanceSqr = FLT_MAX;
		}
		else
		{
			float AreaDistance = CHR_EnArrange_BatInterval(EnemyData->ArrangeId);

			if (AreaDistance == 0.0f)
			{
				AreaDistance = 40.0f;
			}

			AreaDistanceSqr = mm::Math::Sqr(AreaDistance);
		}

		uint32 BestValue = 0;
		float BestDistanceSqr = 0.0f;

		for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
		{
			if (not bInvalidGroup[i] and not btl::Utility::IsDummyDriver(GroupCharacters[i]->GetObjHandle()))
			{
				float DistanceSqr = mm::Vec3::DistanceSqr(Position, GroupCharacters[i]->GetPosition());

				if (DistanceSqr < AreaDistanceSqr)
				{
					switch (TargetType)
					{
						case 0:
						{
							if (NewHateGroupIndex == NO_INDEX)
							{
								NewHateGroupIndex = i;
							}
							else
							{
								if (mm::ThreadRand::Float() < (0.5f - (BestValue * 0.1f)))
								{
									NewHateGroupIndex = i;
								}

								BestValue++;
							}

							break;
						}
						case 1:
						{
							uint32 Hp = GroupCharacters[i]->GetParameter()->GetHp();

							if (Hp > BestValue)
							{
								BestValue = Hp;
								NewHateGroupIndex = i;
							}

							break;
						}
						case 2:
						{
							uint32 Hp = GroupCharacters[i]->GetParameter()->GetHp();

							if (BestValue == 0 or Hp < BestValue)
							{
								BestValue = Hp;
								NewHateGroupIndex = i;
							}

							break;
						}
						case 3:
						{
							uint32 Strength = GroupCharacters[i]->GetParameter()->GetStrength();
							uint32 Ether = GroupCharacters[i]->GetParameter()->GetEther();
							uint32 Attack = GroupCharacters[i]->GetWeaponAttack(false, true, 0);
							uint32 Power = Strength + Ether + Attack;

							if (Power > BestValue)
							{
								BestValue = Power;
								NewHateGroupIndex = i;
							}

							break;
						}
						case 4:
						{
							uint32 Strength = GroupCharacters[i]->GetParameter()->GetStrength();
							uint32 Ether = GroupCharacters[i]->GetParameter()->GetEther();
							uint32 Attack = GroupCharacters[i]->GetWeaponAttack(false, true, 0);
							uint32 Power = Strength + Ether + Attack;

							if (BestValue == 0 or Power < BestValue)
							{
								BestValue = Power;
								NewHateGroupIndex = i;
							}

							break;
						}
						case 5:
						{
							uint32 PhysicalArmor = GroupCharacters[i]->GetParameter()->GetPhysicalArmor();
							uint32 EtherArmor = GroupCharacters[i]->GetParameter()->GetEtherArmor();
							uint32 Armor = PhysicalArmor + EtherArmor;

							if (Armor > BestValue)
							{
								BestValue = Armor;
								NewHateGroupIndex = i;
							}

							break;
						}
						case 6:
						{
							uint32 PhysicalArmor = GroupCharacters[i]->GetParameter()->GetPhysicalArmor();
							uint32 EtherArmor = GroupCharacters[i]->GetParameter()->GetEtherArmor();
							uint32 Armor = PhysicalArmor + EtherArmor;

							if (BestValue == 0 or Armor < BestValue)
							{
								BestValue = Armor;
								NewHateGroupIndex = i;
							}

							break;
						}
						case 7:
						{
							if (BestDistanceSqr <= 0.0f or DistanceSqr < BestDistanceSqr)
							{
								BestDistanceSqr = DistanceSqr;
								NewHateGroupIndex = i;
							}

							break;
						}
						case 8:
						{
							if (DistanceSqr > BestDistanceSqr)
							{
								BestDistanceSqr = DistanceSqr;
								NewHateGroupIndex = i;
							}

							break;
						}
						case 9:
						{
							if (NewHateGroupIndex == NO_INDEX or GroupCharacters[i]->IsControlCharacter())
							{
								NewHateGroupIndex = i;
							}

							break;
						}
					}
				}
			}
		}
	}

	if (btl::BattleGlobal::IsAwakening())
	{
		for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
		{
			if (not bInvalidGroup[i])
			{
				if (GroupCharacters[i]->GetObjId() == GfDriverId_Rex)
				{
					HateGroupIndex = i;

					return;
				}
			}
		}
	}

	HateChangeRemaining -= InUpdateInfo.ElapsedGameTime;

	if (LadyTargetGroupIndex != NO_INDEX)
	{
		if (not bInvalidGroup[LadyTargetGroupIndex])
		{
			HateGroupIndex = LadyTargetGroupIndex;

			return;
		}

		LadyTargetGroupIndex = NO_INDEX;
	}

	if (NewHateGroupIndex != HateGroupIndex and (HateGroupIndex == NO_INDEX or HateChangeRemaining <= 0.0f or bInvalidGroup[HateGroupIndex]))
	{
		HateGroupIndex = NewHateGroupIndex;

		if (IsInvalidTarget())
		{
			HateChangeRemaining = btl::BalanceAccess::GetHateChangeCooldown();
		}
		else
		{
			HateChangeRemaining = 1.0f;
		}
	}
}

void btl::EnemyParameter::CheckChangeAttribute()
{
	if (IsBattle())
	{
		GfAttribute Attribute = GetAttribute();

		if (PrevAttribute != GfAttribute_COUNT and Attribute != PrevAttribute)
		{
			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Foe,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
				[&](btl::Character* IterCharacter)
			{
				IterCharacter->NotifyChangeAttribute(ObjHandle, Attribute);

				return false;
			});
		}

		PrevAttribute = Attribute;
	}
	else
	{
		PrevAttribute = GfAttribute_COUNT;
	}
}

void btl::EnemyParameter::SetupElementalAwakeParam()
{
	if (not ResistantAttributeBitmap.TestAny())
	{
		EndElementalAwake();

		return;
	}

	uint32 ResistantAttributeCount = ResistantAttributeBitmap.GetSize();

	if (ResistantAttributeCount == ElementalAwakeResistantAttributeCount)
	{
		return;
	}

	ElementalAwakeResistantAttributeCount = ResistantAttributeCount;
	ElementalAwakeAttackRate = (BTL_EnAwake_AttackBonus(ElementalAwakeId) / 100.0f * ResistantAttributeCount) + 1.0f;
	ElementalAwakeRecastRate = (BTL_EnAwake_RecastBonus(ElementalAwakeId) / 100.0f * ResistantAttributeCount) + 1.0f;
	ElementalAwakeReduceElementalComboFrame = BTL_EnAwake_ReduceElmCombo(ElementalAwakeId);

	if (not EnemyFlags.Test(btl::EnemyParameterFlag_ElementalAwake))
	{
		if (btl::Character* Character = GetCharacter())
		{
			Character->DispEnhanceNameDirect(BTL_EnAwake_Name(ElementalAwakeId), true);
			Character->NotifyElementalAwakeStart();
		}
	}

	EnemyFlags.Set(btl::EnemyParameterFlag_ElementalAwake);
}

void btl::EnemyParameter::ResistantAttributeHateProc(uint32 InGroupIndex)
{
	uint32 HateGroupIndex = GetHateGroupIndex();

	if (HateGroupIndex != InGroupIndex)
	{
		float HateMin = btl::BattleGlobal::GetDifficultyEnhanceBallHateMin();

		if (HateMin > 0.0f)
		{
			const btl::EnemyHateGroupData& HateGroupData = HateGroups[HateGroupIndex < btl::PLAYER_GROUP_MAX ? HateGroupIndex : 0];

			for (uint32 i = 0; i < btl::HateType_COUNT; ++i)
			{
				float Hate = HateGroups[InGroupIndex].Values[i];
				float HateDiff = HateGroupData.Values[i] - Hate;
				float HateAdd;

				if (HateDiff <= 0.0f)
				{
					HateAdd = Hate * 0.05f;
				}
				else
				{
					HateAdd = mm::Math::Max(HateDiff * btl::BattleGlobal::GetDifficultyEnhanceBallHateRate(), Hate * 0.1f);
				}

				AddHate(InGroupIndex, (btl::HateType)i, mm::Math::Max(HateAdd, HateMin));
			}
		}
	}

	float RecastRate = btl::BattleGlobal::GetDifficultyEnhanceBallRecastRate();

	if (RecastRate > 0.0f)
	{
		btl::ArtsPaletteData& ArtsPalette = GetArtsPalette(NO_INDEX);

		for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
		{
			btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(i);

			if (mm::ThreadRand::Bool() and ArtsSlot.IsValid())
			{
				ArtsSlot.AddRecast(RecastRate, true);
			}
		}
	}
}
