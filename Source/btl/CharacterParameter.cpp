#include "CharacterParameter.h"

#include "ArtsData.h"
#include "ArtsPaletteData.h"
#include "BalanceAccess.h"
#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "BladeChangeManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "DataManager.h"
#include "SpAttackManager.h"
#include "TalkManager.h"
#include "UIManager.h"
#include "Utility.h"

#include "gf/GfBdat_BTL_Buff.h"
#include "gf/GfBdat_BTL_FightCombo.h"
#include "gf/GfBdat_BTL_UniteCombo.h"
#include "gf/GfBdat_CHR_Dr.h"
#include "gf/GfBdat_CHR_EnParam.h"
#include "gf/GfBdat_ITM_PcWpn.h"
#include "gf/GfBdat_RSC_En.h"
#include "gf/GfComModel.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameUtil.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSaveData.h"

btl::CharacterParameter::CharacterParameter()
{
}

btl::CharacterParameter::~CharacterParameter()
{
}

void btl::CharacterParameter::Reset()
{
	ObjHandle = GfObjHandle();
	BuddyObjHandle = GfObjHandle();
	Flags.Clear();
	SuperArmorLevel = 0;
	Handle = btl::CharacterParameterHandle();
	CharacterHandle = btl::CharacterHandle();
	ObjId = NO_INDEX;
	GroupIndex = NO_INDEX;
	BattleId = 0;
	ClearNamedTime = 0.0f;
	UniteComboElapsed = -1.0f;
	ElementalComboElapsed = -1.0f;
	LimitHpPct = 0;
	PerfectAvoidCount = 0;
	KizunaLinkId = 0;
	KizunaLinkRangeAdd = 0;
	Family = NO_INDEX;
	ElementalComboId = 0;
	UniteComboId = 0;
	FightCombo = btl::FightComboData();
	SelfFightCombo = btl::FightComboData();
	ArtsEffect = btl::ArtsEffectType_None;
	Buffs.Clear();
	BuffBitmap.Clear();
	WeaponItemId = 0;
	WeaponDamage = 0;
	WeaponStability = 0;
	WeaponJustRangeMin = 0;
	WeaponJustRangeMax = 0;
	WeaponEffectType = 0;
	ResistReactionBitmap.Clear();
	InvalidReactionBitmap.Clear();
	AbsorbDamage = 0;
	ResistantAttributeBitmap.Clear();

	Flags.Set(btl::CharacterParameterFlag_ProgressCoolTime);

	ResetEnhance(true);

	Flags.Set(btl::CharacterParameterFlag_Forward);
}

void btl::CharacterParameter::Initialize(GfObjHandle InObjHandle, btl::CharacterParameterHandle InHandle)
{
	Reset();

	GfObjAcc ObjAcc(InObjHandle);

	ObjHandle = InObjHandle;
	ObjId = ObjAcc.GetId();
	CharacterHandle = btl::CharacterManager::GetCharacterHandle(InObjHandle);

	GfDataObjAcc DataAcc(InObjHandle);

	float BaseChestHeight = DataAcc.GetChestHeight() / 100.0f;

	if (IsPlayerParameter())
	{
		Size = GfCharSize_S;
		Scale = 1.0f;
		Radius = 0.5f;
		CapsuleHeight = BaseChestHeight / 0.7f;
		CapsuleRadius = 0.5f;
		FrontAngle = mm::Math::DegToRad(90.0f);
		ChestHeight = BaseChestHeight;
		CenterHeight = BaseChestHeight;
		WalkSpeed = mm::Math::KmphToMps(ml::FrameToTime(18.0f));
		BackSpeed = mm::Math::KmphToMps(ml::FrameToTime(12.0f));
		RunSpeed = mm::Math::KmphToMps(ml::FrameToTime(28.0f));

		if (GfDataDriver::IsValidId(ObjId))
		{
			BlowRotateSpeed = CHR_Dr_RotateDeg(ObjId);
			BlowRotateAxisX = CHR_Dr_RotateX(ObjId);
			BlowRotateAxisY = CHR_Dr_RotateY(ObjId);
			BlowRotateAxisZ = CHR_Dr_RotateZ(ObjId);
		}
		else
		{
			BlowRotateSpeed = 0;
			BlowRotateAxisX = 0;
			BlowRotateAxisY = 0;
			BlowRotateAxisZ = 0;
		}
	}
	else
	{
		const GfEnemyData* EnemyData = DataAcc.GetEnemyData();

		Size = EnemyData->Size;

		float ModelScale = 0.0f;

		if (GfComModel* ModelComponent = ObjAcc.GetObj()->GetModelComponent())
		{
			ModelScale = ModelComponent->GetScale();
		}

		if (ModelScale <= 0.0f)
		{
			ModelScale = ObjAcc.GetModelScale();
		}

		Scale = mm::Math::Max(ModelScale, 0.0001f);

		if (btl::BalanceAccess::IsSpSizeEnemy(EnemyData->ResourceId))
		{
			Radius = 2.4f;
		}
		else
		{
			Radius = mm::Math::Max(RSC_En_EnRadius(EnemyData->ResourceId) * Scale, 0.1f);
		}

		CapsuleHeight = mm::Math::Max(RSC_En_BallHeight(EnemyData->ResourceId) * Scale, 0.1f);
		CapsuleRadius = mm::Math::Max(RSC_En_BallRadius(EnemyData->ResourceId) * Scale, 0.1f);
		ChestHeight = BaseChestHeight * Scale;
		CenterHeight = RSC_En_ChestHeight2(EnemyData->ResourceId) / 100.0f * Scale;

		if (uint8 FronAngleInt = RSC_En_FrontAngle(EnemyData->ResourceId))
		{
			FrontAngle = mm::Math::DegToRad(FronAngleInt);
		}
		else
		{
			FrontAngle = mm::Math::DegToRad(90.0f);
		}

		WalkSpeed = mm::Math::KmphToMps(ml::FrameToTime(EnemyData->BattleSpeed) * Scale);
		BackSpeed = WalkSpeed / 1.5f;
		RunSpeed = mm::Math::KmphToMps(ml::FrameToTime(EnemyData->RunSpeed) * Scale);
		BlowRotateSpeed = RSC_En_RotateDeg(EnemyData->ResourceId);
		BlowRotateAxisX = RSC_En_RotateX(EnemyData->ResourceId);
		BlowRotateAxisY = RSC_En_RotateY(EnemyData->ResourceId);
		BlowRotateAxisZ = RSC_En_RotateZ(EnemyData->ResourceId);
	}

	Flags.Set(btl::CharacterParameterFlag_Active);

	if (IsBlade())
	{
		Flags.Set(btl::CharacterParameterFlag_Dummy, btl::Utility::IsDummyBlade(ObjHandle));
	}
	else
	{
		Flags.Set(btl::CharacterParameterFlag_Dummy, btl::Utility::IsDummyDriver(ObjHandle));
	}
}

void btl::CharacterParameter::InitializeAttack()
{
	WeaponItemId = 0;
	WeaponTypeId = 0;
	WeaponEffectType = 0;
	WeaponDamage = 0;
	WeaponStability = 0;
	WeaponJustRangeMin = 0;
	WeaponJustRangeMax = 0;
	ResistReactionBitmap.Clear();
	InvalidReactionBitmap.Clear();
	GuardAttackPositionBitmap.Clear();

	Flags.Set(btl::CharacterParameterFlag_AttackInit);
}

bool btl::CharacterParameter::InitializeEnhance()
{
	Flags.Set(btl::CharacterParameterFlag_EnhanceInit);
	KizunaLinkRangeAdd = 0.0f;

	btl::EnhanceEffect EnhanceEffect;

	if (GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_KizunaLinkRangeUp))
	{
		KizunaLinkRangeAdd += EnhanceEffect.Rate;
	}

	return true;
}

void btl::CharacterParameter::ResetRecast()
{
	GetArtsPalette().ResetAllRecast();
}

void btl::CharacterParameter::SetResistantAttribute(GfAttribute InAttribute, uint32 InSourceGroupIndex, bool bInEnhance)
{
}

void btl::CharacterParameter::BattleStart()
{
	InitializeArtsPalettes();

	if (BattleId != btl::BattleGlobal::GetBattleId() and not btl::BladeChangeManager::IsRegister(ObjHandle))
	{
		ResetRecast();
	}

	BattleId = btl::BattleGlobal::GetBattleId();
	Flags.Set(btl::CharacterParameterFlag_Battle);
}

void btl::CharacterParameter::BattleEnd()
{
	ResetRecast();

	Flags.Clear(btl::CharacterParameterFlag_Battle);
}

void btl::CharacterParameter::BattleEndInitialize()
{
	ResetEnhance(false);

	LimitHpPct = 0;
}

void btl::CharacterParameter::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not IsActive())
	{
		return;
	}

	if (IsPlayerParameter() and IsBlade())
	{
		if (btl::GroupData* Group = GetGroup())
		{
			uint32 BladeArtsSlotMax = Group->GetBladeArtsSlotMax();
			btl::ArtsPaletteData& ArtsPalette = GetArtsPalette();
			static constexpr uint32 SlotIndices[] = { 0, 1, 2, btl::ARTS_SLOT_BLADE_SP_ATTACK };

			for (uint32 i = 0; i < mm::CountOf(SlotIndices); ++i)
			{
				btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(SlotIndices[i]);

				if (i < BladeArtsSlotMax)
				{
					ArtsSlot.SetRecastLock(false);
				}
				else
				{
					ArtsSlot.SetRecastLock(true);
					ArtsSlot.ResetRecast(false);
				}
			}
		}
	}

	ResetSpecialEnhanceRate(false);
}

void btl::CharacterParameter::Update(const fw::UpdateInfo& InUpdateInfo, bool bInHateDecay)
{
	if (not IsActive())
	{
		return;
	}

	if (IsPlayerParameter())
	{
		if (WeaponItemId != GetWeaponId(NO_INDEX))
		{
			Flags.Clear(btl::CharacterParameterFlag_AttackInit);
		}
		else
		{
			for (uint32 i = 0; i < GF_DRIVER_ACCESSORY_MAX; ++i)
			{
				if (AccessoryItemIds[i] != GetAccessoryItemId(i))
				{
					Flags.Clear(btl::CharacterParameterFlag_AttackInit);

					break;
				}
			}
		}
	}

	if (not Flags.Test(btl::CharacterParameterFlag_AttackInit))
	{
		InitializeAttack();
		InitializeArtsPalettes();
	}

	if (btl::BattleGlobal::IsBattle())
	{
		if (not Flags.Test(btl::CharacterParameterFlag_EnhanceInit))
		{
			InitializeEnhance();
		}

		UpdateBuff(InUpdateInfo);
		UpdateFightCombo(InUpdateInfo);

		if (UniteComboElapsed >= 0.0f)
		{
			UniteComboElapsed += InUpdateInfo.ElapsedGameTime;

			if (UniteComboElapsed >= 1.0f)
			{
				ClearUniteCombo();
			}
		}

		if (ElementalComboElapsed >= 0.0f)
		{
			ElementalComboElapsed += InUpdateInfo.ElapsedGameTime;

			if (ElementalComboElapsed >= 1.0f)
			{
				ClearElementalCombo();
			}
		}

		uint32 Hp = GetHp();
		uint32 MaxHp = GetMaxHp();

		if (Hp == 0 or MaxHp == 0 or (Hp < MaxHp and mm::Math::FDiv(Hp, MaxHp) <= 0.3f))
		{
			Flags.Set(btl::CharacterParameterFlag_LowHp);
		}
		else
		{
			Flags.Clear(btl::CharacterParameterFlag_LowHp);
			Flags.Clear(btl::CharacterParameterFlag_LowHpVoice);
		}
	}
	else
	{
		if (not IsBattle())
		{
			ResetEnhance(false);
		}

		ClearAllBuff();
		ClearFightCombo();
		ClearUniteCombo();

		ElementalComboId = 0;
		ResistantAttributeBitmap.Clear();

		if (ArtsEffect == btl::ArtsEffectType_DamageRelease)
		{
			AbsorbDamage = 0;
		}

		SelfFightCombo = btl::FightComboData();
		ArtsEffect = btl::ArtsEffectType_None;

		Flags.Clear(btl::CharacterParameterFlag_SelfFightCombo);
		Flags.Clear(btl::CharacterParameterFlag_LowHp);
		Flags.Clear(btl::CharacterParameterFlag_LowHpVoice);
	}

	if (IsBattle())
	{
		if (not btl::BattleGlobal::IsPause())
		{
			ClearNamedTime += InUpdateInfo.ElapsedRealTime;
		}
	}
	else
	{
		ClearNamedTime = 0.0f;
	}
}

void btl::CharacterParameter::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
}

void btl::CharacterParameter::UpdateBuddy()
{
}

void btl::CharacterParameter::UpdateLadyTarget()
{
}

int32 btl::CharacterParameter::ApplyStatusEnhance(int32 InValue, btl::EnhanceType InMulType, btl::EnhanceType InAddType) const
{
	btl::EnhanceEffect Effect;

	if (GetAdditionalEnhanceEffect(Effect, InMulType))
	{
		InValue += mm::Math::Trunc(InValue * Effect.Rate);
	}

	if (GetAdditionalEnhanceEffect(Effect, InAddType))
	{
		InValue += mm::Math::Trunc(Effect.Rate);
	}

	return InValue;
}

int32 btl::CharacterParameter::ApplyStatusEnhanceAndDifficulty(int32 InValue, btl::EnhanceType InMulType, btl::EnhanceType InAddType) const
{
	return ApplyStatusEnhance(InValue, InMulType, InAddType);
}

void btl::CharacterParameter::SetupBGM()
{
}

bool btl::CharacterParameter::SetAngry(bool bInEnable, float InDuration)
{
	return false;
}

void btl::CharacterParameter::UseAngryArts()
{
}

void btl::CharacterParameter::EndElementalAwake()
{
}

float btl::CharacterParameter::GetElementalAwakeAttackRate() const
{
	return 1.0f;
}

float btl::CharacterParameter::GetElementalAwakeRecastRate() const
{
	return 1.0f;
}

float btl::CharacterParameter::GetElementalAwakeReduceElementalComboFrame() const
{
	return 0.0f;
}

GfAttribute btl::CharacterParameter::GetAttribute() const
{
	GfDataObjAcc DataAcc(ObjHandle);

	return DataAcc.GetAttribute();
}

GfAttribute btl::CharacterParameter::GetWeakAttribute() const
{
	return btl::Utility::GetAntiAttribute(GetAttribute());
}

uint32 btl::CharacterParameter::GetActiveBladeSlot() const
{
	return NO_INDEX;
}

uint32 btl::CharacterParameter::GetWeaponId(uint32 InBladeSlot) const
{
	return 0;
}

uint32 btl::CharacterParameter::GetAccessoryItemId(uint32 InIndex) const
{
	return 0;
}

uint32 btl::CharacterParameter::GetIdeaLevel(GfIdea InIdea) const
{
	return 0;
}

uint32 btl::CharacterParameter::GetHateGroupIndex()
{
	return NO_INDEX;
}

void btl::CharacterParameter::AddHate(uint32 InGroupIndex, btl::HateType InType, float InValue)
{
}

void btl::CharacterParameter::MulHate(uint32 InGroupIndex, btl::HateType InType, float InRate)
{
}

void btl::CharacterParameter::ResetHate(uint32 InGroupIndex, bool bInResetStart)
{
}

void btl::CharacterParameter::SetOverwriteAttribute(GfAttribute InAttribute)
{
}

void btl::CharacterParameter::StartMindEye()
{
}

void btl::CharacterParameter::EndMindEye(bool bInBlow)
{
}

float btl::CharacterParameter::GetMindEyeArtsSpeedRate() const
{
	return 1.0f;
}

float btl::CharacterParameter::GetMindEyeMoveSpeedRate() const
{
	return 1.0f;
}

float btl::CharacterParameter::GetMindEyeAttackRate() const
{
	return 1.0f;
}

float btl::CharacterParameter::GetMindEyeHateRate() const
{
	return 1.0f;
}

float btl::CharacterParameter::GetMindEyeRestRate() const
{
	return 0.0f;
}

bool btl::CharacterParameter::IsMindEye() const
{
	return false;
}

void btl::CharacterParameter::SetHanaBusterRebootTimer()
{
}

void btl::CharacterParameter::ResetHanaBusterRebootTimer()
{
}

bool btl::CharacterParameter::IsHanaBusterRebootEnd() const
{
	return false;
}

bool btl::CharacterParameter::IsPlayerParameter() const
{
	return false;
}

bool btl::CharacterParameter::IsEnemyParameter() const
{
	return false;
}

bool btl::CharacterParameter::IsInvalidTarget() const
{
	return not Flags.Test(btl::CharacterParameterFlag_Forward);
}

bool btl::CharacterParameter::IsInvalidWarp() const
{
	return false;
}

bool btl::CharacterParameter::IsLadyTarget()
{
	return false;
}

bool btl::CharacterParameter::IsEnableLevelDiffDamage() const
{
	return false;
}

bool btl::CharacterParameter::IsAngry() const
{
	return false;
}

bool btl::CharacterParameter::IsAngryArts() const
{
	return false;
}

bool btl::CharacterParameter::IsElementalAwake() const
{
	return false;
}

bool btl::CharacterParameter::IsForward() const
{
	return Flags.Test(btl::CharacterParameterFlag_Forward);
}

bool btl::CharacterParameter::IsBackward() const
{
	return not Flags.Test(btl::CharacterParameterFlag_Forward);
}

bool btl::CharacterParameter::IsDriver() const
{
	return not IsBlade() and BuddyObjHandle;
}

bool btl::CharacterParameter::IsBlade() const
{
	return Flags.Test(btl::CharacterParameterFlag_Blade);
}

bool btl::CharacterParameter::IsBoss() const
{
	return false;
}

bool btl::CharacterParameter::IsNamed() const
{
	return false;
}

bool btl::CharacterParameter::IsBossOrNamed() const
{
	return false;
}

bool btl::CharacterParameter::IsEatTarget() const
{
	return false;
}

bool btl::CharacterParameter::IsFallDeadDrop() const
{
	return true;
}

uint32 btl::CharacterParameter::GetDeadSeIndex() const
{
	return 0;
}

uint32 btl::CharacterParameter::GetEatCount() const
{
	return 0;
}

void btl::CharacterParameter::IncEatCount()
{
}

bool btl::CharacterParameter::IsChild() const
{
	return false;
}

bool btl::CharacterParameter::IsAlwaysAwakening() const
{
	return false;
}

bool btl::CharacterParameter::IsInvalidHikariSpAttack() const
{
	return false;
}

bool btl::CharacterParameter::IsBattleChallengeTarget() const
{
	return false;
}

bool btl::CharacterParameter::IsApplyMapRev() const
{
	return true;
}

void btl::CharacterParameter::SetBuddy(GfObjHandle InObjHandle, bool bInDummy)
{
	BuddyObjHandle = InObjHandle;
	Flags.Set(btl::CharacterParameterFlag_DummyBuddy, bInDummy);
}

uint32 btl::CharacterParameter::GetBladeChangePersonality() const
{
	return 0;
}

uint32 btl::CharacterParameter::GetChallengeScore() const
{
	return 0;
}

uint32 btl::CharacterParameter::GetChallengeEtherCube() const
{
	return 0;
}

uint32 btl::CharacterParameter::GetBgmConditionId()
{
	return 0;
}

uint32 btl::CharacterParameter::CalcDamageArmor(uint32 InDamage)
{
	if (btl::BuffData* BuffData = FindBuffData(btl::BuffType_AbsorbDamage))
	{
		if (BuffData->Value >= InDamage)
		{
			BuffData->Value -= InDamage;

			InDamage = 0;
		}
		else
		{
			InDamage -= mm::Math::Trunc(BuffData->Value);

			ClearBuff(btl::BuffType_AbsorbDamage, false, true);
		}
	}

	return InDamage;
}

void btl::CharacterParameter::SetActive(bool bInEnable)
{
	Flags.Set(btl::CharacterParameterFlag_Active, bInEnable);
}

void btl::CharacterParameter::InitializeArtsPalette(uint32 InBladeSlot)
{
	btl::ArtsPaletteData& ArtsPalette = GetArtsPalette(InBladeSlot);

	ArtsPalette.Initialize(ObjHandle, IsBlade());

	uint32 SlotCount;

	if (IsBlade() or IsPlayerParameter())
	{
		SlotCount = btl::REGULAR_ARTS_SLOT_MAX;
	}
	else
	{
		SlotCount = btl::ARTS_SLOT_MAX;
	}

	GfDataObjAcc DataAcc(ObjHandle);

	for (uint32 i = 0; i < SlotCount; ++i)
	{
		btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(i, false);
		uint32 Id;
		uint32 Level = 1;
		float DamageRate = 1.0f;

		if (IsBlade())
		{
			Id = DataAcc.GetBladeArtsId(i);
			Level = DataAcc.GetBladeArtsLevel(i);
			DamageRate = DataAcc.GetBladeArtsRev(i) / 100.0f;
		}
		else if (IsPlayerParameter())
		{
			Id = DataAcc.GetDriverArtsId(GetWeaponType(InBladeSlot), i);
			Level = DataAcc.GetDriverArtsLevel(Id);
		}
		else
		{
			Id = CHR_EnParam_ArtsNum(DataAcc.GetEnemyParamId(), i);
		}

		Level = mm::Math::Clamp(Level, 1, btl::ARTS_LEVEL_MAX);

		if (Id)
		{
			if (ArtsSlot.GetArtsId() != Id)
			{
				ArtsSlot.Initialize(Id, i, DamageRate);

				if (IsBlade())
				{
					ArtsSlot.SetDataType(btl::ArtsDataType_Blade);
				}
				else if (IsPlayerParameter())
				{
					ArtsSlot.SetDataType(btl::ArtsDataType_Driver);
				}
				else
				{
					ArtsSlot.SetDataType(btl::ArtsDataType_Enemy);
				}
			}

			ArtsSlot.SetBaseLevel(Level);
			ArtsSlot.SetLevel(Level);
			ArtsSlot.SetCharacter(CharacterHandle);

			const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();

			if (IsBlade())
			{
				for (uint32 j = 1; j <= btl::ARTS_LEVEL_MAX_WITH_AWAKENING; ++j)
				{
					ArtsSlot.SetRecast(j, btl::BalanceAccess::GetBladeArtsRecast(i));
				}
			}
			else
			{
				for (uint32 j = 1; j <= btl::ARTS_LEVEL_MAX_WITH_AWAKENING; ++j)
				{
					ArtsSlot.SetRecast(j, ArtsData.GetRecast(j));
				}
			}

			btl::FightComboType FightComboType = ArtsData.GetFightCombo();

			if (FightComboType != btl::FightComboType_None)
			{
				ArtsPalette.SetFightCombo(FightComboType);
			}
		}
		else
		{
			ArtsSlot.Reset();
		}
	}

	GfObjHandle DriverObjHandle;
	GfObjHandle BladeObjHandle;

	if (IsBlade())
	{
		DriverObjHandle = BuddyObjHandle;
		BladeObjHandle = ObjHandle;
	}
	else if (IsDriver())
	{
		DriverObjHandle = ObjHandle;

		if (IsPlayerParameter())
		{
			BladeObjHandle = GfGameParty::GetHandleBlade(GroupIndex, InBladeSlot);
		}
		else
		{
			BladeObjHandle = BuddyObjHandle;
		}
	}

	if (DriverObjHandle and BladeObjHandle)
	{
		GfDataObjAcc DriverDataAcc(DriverObjHandle);
		GfDataObjAcc BladeDataAcc(BladeObjHandle);
		uint32 SpSlotCount = 1;

		if (IsPlayerParameter() and DriverDataAcc.GetId() == GfDriverId_Rex)
		{
			SpSlotCount = 3;
		}

		for (uint32 i = 0; i < SpSlotCount; ++i)
		{
			static constexpr uint32 SlotIndices[] =
			{
				btl::ARTS_SLOT_BLADE_SP_ATTACK,
				btl::ARTS_SLOT_BLADE_SP_ATTACK_TRINITY_HOMURA,
				btl::ARTS_SLOT_BLADE_SP_ATTACK_TRINITY_NIA
			};

			btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(SlotIndices[i], false);
			uint32 Id = 0;
			float DamageRate = 1.0f;

			if (i == 0)
			{
				if (SpSlotCount > 1)
				{
					Id = BladeDataAcc.GetBladeArtsEx2Id();
					DamageRate = BladeDataAcc.GetBladeArtsEx2Rev() / 100.0f;
				}

				if (not Id)
				{
					Id = BladeDataAcc.GetBladeArtsExId();
					DamageRate = BladeDataAcc.GetBladeArtsExRev() / 100.0f;
				}
			}
			else
			{
				Id = i;
			}

			if (Id and IsDriver())
			{
				const btl::ArtsData& ArtsData = btl::DataManager::GetArtsData(btl::ArtsDataType_SpAttack, Id);

				Id = ArtsData.GetSpAttackDriverArtsId(ObjId);
			}

			if (Id)
			{
				if (ArtsSlot.GetArtsId() != Id)
				{
					ArtsSlot.Initialize(Id, btl::ARTS_SLOT_BLADE_SP_ATTACK, DamageRate);
					ArtsSlot.SetDataType(btl::ArtsDataType_SpAttack);
				}

				ArtsSlot.SetBaseLevel(1);
				ArtsSlot.SetLevel(1);
				ArtsSlot.SetCharacter(CharacterHandle);

				const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();

				for (uint32 j = 1; j <= btl::ARTS_LEVEL_MAX_WITH_AWAKENING; ++j)
				{
					ArtsSlot.SetRecast(j, ArtsData.GetRecast(1));
				}
			}
			else
			{
				ArtsSlot.Reset();
			}
		}
	}

	if (IsBlade())
	{
		GfDataObjAcc BladeDataAcc(ObjHandle);

		for (uint32 i = 0; i < btl::ARTS_SUPPORT_SLOT_MAX; ++i)
		{
			btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSupportSlot(i);
			uint32 ArtsId = BladeDataAcc.GetBladeSupportArtsId(i);

			if (ArtsId and ArtsId - 1 >= btl::BLADE_SUPPORT_MAX)
			{
				ArtsId = 0;
			}

			if (ArtsSlot.GetArtsId() != ArtsId)
			{
				ArtsSlot.Initialize(ArtsId, i, 1.0f);
				ArtsSlot.SetDataType(btl::ArtsDataType_Support);
				ArtsSlot.SetBaseLevel(1);
				ArtsSlot.SetLevel(1);
				ArtsSlot.SetCharacter(CharacterHandle);

				uint32 Recast = UINT16_MAX;

				if (ArtsId)
				{
					Recast = mm::Math::Trunc(BTL_Buff_BaseRecast(ArtsId) * (DataAcc.GetBladeSupportArtsRev(i) / 100.0f));
				}

				for (uint32 j = 1; j <= btl::ARTS_LEVEL_MAX_WITH_AWAKENING; ++j)
				{
					ArtsSlot.SetRecast(j, Recast);
				}
			}
		}
	}
}

void btl::CharacterParameter::ResetAttackData()
{
	Flags.Clear(btl::CharacterParameterFlag_AttackInit);
}

void btl::CharacterParameter::ClearResistantAttribute(GfAttribute InAttribute)
{
	ResistantAttributeBitmap.Clear(InAttribute);
}

void btl::CharacterParameter::ClearAllResistantAttribute()
{
	ResistantAttributeBitmap.Clear();
}

void btl::CharacterParameter::SetLimitHp(uint32 InLimitPct)
{
	LimitHpPct = mm::Math::Min(InLimitPct, 100);
}

void btl::CharacterParameter::SetArtsEffect(btl::ArtsEffectType InType)
{
	if (InType != btl::ArtsEffectType_DamageRelease and ArtsEffect == btl::ArtsEffectType_DamageRelease)
	{
		AbsorbDamage = 0;
	}

	SelfFightCombo = btl::FightComboData();
	Flags.Clear(btl::CharacterParameterFlag_SelfFightCombo);

	btl::FightComboType FightComboType = btl::FightComboType_None;

	switch (InType)
	{
		case btl::ArtsEffectType_SelfDown:
			FightComboType = btl::FightComboType_Down;
			break;
		case btl::ArtsEffectType_SelfBreak:
			FightComboType = btl::FightComboType_Break;
			break;
		case btl::ArtsEffectType_SelfRising:
			FightComboType = btl::FightComboType_Rising;
			break;
	}

	if (FightComboType != btl::FightComboType_None)
	{
		SelfFightCombo.Type = FightComboType;
		SelfFightCombo.DamageBonus = BTL_FightCombo_BaseNum(FightComboType);
		SelfFightCombo.Remaining = BTL_FightCombo_BaseTime(FightComboType);
		SelfFightCombo.Duration = SelfFightCombo.Remaining;
		SelfFightCombo.Slow = 1.0f;

		if (FightComboType != btl::FightComboType_Rising)
		{
			Flags.Set(btl::CharacterParameterFlag_SelfFightCombo);
		}
	}

	ArtsEffect = InType;
}

void btl::CharacterParameter::SetSuperArmorLevel(uint32 InLevel)
{
	SuperArmorLevel = InLevel;
}

void btl::CharacterParameter::SetFightCombo(btl::FightComboType InFightComboType, btl::CharacterHandle InAttackerHandle, btl::AttackHandle InAttackHandle)
{
	if (InFightComboType == btl::FightComboType_None)
	{
		ClearFightCombo();

		return;
	}

	if (InFightComboType == GetFightCombo().Type)
	{
		return;
	}

	if (Flags.Test(btl::CharacterParameterFlag_SelfFightCombo)
		and SelfFightCombo.Type != btl::FightComboType_None
		and SelfFightCombo.Type <= InFightComboType)
	{
		SelfFightCombo = btl::FightComboData();
		Flags.Clear(btl::CharacterParameterFlag_SelfFightCombo);
	}

	btl::Character* AttackerCharacter = btl::CharacterManager::GetCharacter(InAttackerHandle);

	FightCombo.Type = InFightComboType;
	FightCombo.AttackerHandle = InAttackerHandle;
	FightCombo.AttackHandle = InAttackHandle;
	FightCombo.DamageBonus = BTL_FightCombo_BaseNum(InFightComboType);

	if (InFightComboType == btl::FightComboType_Smash)
	{
		FightCombo.DamageBonus += mm::Math::Trunc(FightCombo.Remaining * 3.0f);

		if (AttackerCharacter)
		{
			FightCombo.DamageBonus += AttackerCharacter->SatisfyEnhanceCondition(btl::EnhanceType_SmashDamageUp);
		}

		FightCombo.Remaining = ml::TimeToFrame(60.0f);
		FightCombo.ExtendMax = 0.0f;
	}
	else
	{
		FightCombo.Remaining = BTL_FightCombo_BaseTime(InFightComboType);
		FightCombo.ExtendMax = FightCombo.Remaining;

		if (AttackerCharacter)
		{
			float ExtendDurationRate = 1.0f;

			switch (InFightComboType)
			{
				case btl::FightComboType_Break:
					ExtendDurationRate = AttackerCharacter->SatisfyEnhanceCondition(btl::EnhanceType_BreakDurationUp);
					break;
				case btl::FightComboType_Down:
					ExtendDurationRate = AttackerCharacter->SatisfyEnhanceCondition(btl::EnhanceType_DownDurationUp);
					break;
				case btl::FightComboType_Rising:
					ExtendDurationRate = AttackerCharacter->SatisfyEnhanceCondition(btl::EnhanceType_RisingDurationUp);
					break;
			}

			float ExtendDuration = mm::Math::Min(FightCombo.Remaining * ExtendDurationRate, FightCombo.ExtendMax);

			FightCombo.ExtendMax -= ExtendDuration;
			FightCombo.Remaining += ExtendDuration;
		}

		if (InFightComboType == btl::FightComboType_Break and IsEnemyParameter())
		{
			btl::BattleGlobal::Tutorial(btl::TutorialType_FightCombo);
		}
	}

	FightCombo.Duration = FightCombo.Remaining;
	FightCombo.Slow = 1.0f;

	if (AttackerCharacter)
	{
		AttackerCharacter->AchieveCondition(btl::AchievementType_FightCombo);

		switch (InFightComboType)
		{
			case btl::FightComboType_Break:
				AttackerCharacter->FluctuatePartyGauge(btl::PartyGaugeFluctuateType_Break);
				break;
			case btl::FightComboType_Down:
				AttackerCharacter->AchieveCondition(btl::AchievementType_DriverCombo);
				AttackerCharacter->FluctuatePartyGauge(btl::PartyGaugeFluctuateType_Down);
				break;
			case btl::FightComboType_Rising:
				AttackerCharacter->FluctuatePartyGauge(btl::PartyGaugeFluctuateType_Rising);
				break;
			case btl::FightComboType_Smash:
				AttackerCharacter->AchieveCondition(btl::AchievementType_FightComboFinish);
				break;
		}

		if (AttackerCharacter->IsDriver())
		{
			if (btl::Character* BladeCharacter = AttackerCharacter->GetBuddyCharacter())
			{
				BladeCharacter->NotifyBuddyFightCombo(InFightComboType);
			}
		}
	}

	if (IsEnemyParameter())
	{
		if (btl::BattleGlobal::IsOCG())
		{
			switch (InFightComboType)
			{
				case btl::FightComboType_Break:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_Break);
					break;
				case btl::FightComboType_Down:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_Down);
					break;
				case btl::FightComboType_Rising:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_Rising);
					break;
				case btl::FightComboType_Smash:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_Smash);
					break;
			}
		}
	}

	if (IsDriver())
	{
		if (btl::Character* BladeCharacter = GetBuddyCharacter())
		{
			BladeCharacter->NotifyBuddySufferFightCombo(InFightComboType);
		}
	}

	bool bUniteCombo = CheckUniteCombo(InAttackerHandle, true);

	if (not bUniteCombo and InFightComboType == btl::FightComboType_Rising and IsEnemyParameter())
	{
		btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_Attack, 0, 0);
	}
}

void btl::CharacterParameter::ClearFightCombo()
{
	FightCombo = btl::FightComboData();
}

void btl::CharacterParameter::ExtendFightCombo(float InDuration)
{
	float ExtendDuration = mm::Math::Min(InDuration, FightCombo.ExtendMax);

	FightCombo.ExtendMax -= ExtendDuration;
	FightCombo.Remaining += ExtendDuration;
}

void btl::CharacterParameter::UpdateFightCombo(const fw::UpdateInfo& InUpdateInfo)
{
	if (SelfFightCombo.Type == btl::FightComboType_Rising)
	{
		if (btl::Character* Character = GetCharacter())
		{
			if (Flags.Test(btl::CharacterParameterFlag_SelfFightCombo))
			{
				if (Character->IsLanding())
				{
					SelfFightCombo = btl::FightComboData();
					Flags.Clear(btl::CharacterParameterFlag_SelfFightCombo);
				}
			}
			else
			{
				if (not Character->IsLanding())
				{
					if (Character->GetPosition().Y >= (Character->GetLandHeight() + (CapsuleHeight * 0.5f)))
					{
						Flags.Set(btl::CharacterParameterFlag_SelfFightCombo);
					}
				}
			}
		}
		else
		{
			Flags.Clear(btl::CharacterParameterFlag_SelfFightCombo);
		}
	}

	if (FightCombo.Type != btl::FightComboType_None)
	{
		if (IsPlayerParameter() and btl::ChainAttackManager::IsProc(false))
		{
			FightCombo = btl::FightComboData();

			return;
		}

		if (IsSuspendFightComboTimer())
		{
			return;
		}

		float ElapsedFrame = ml::TimeToFrame(InUpdateInfo.ElapsedGameTime);

		if (mm::OneOf(FightCombo.Type, btl::FightComboType_Down, btl::FightComboType_Rising))
		{
			if (btl::Character* ControlCharater = btl::CharacterManager::GetControlCharacter())
			{
				if (ObjHandle == ControlCharater->GetObjHandle())
				{
					if (uint32 LeverGacha = btl::BattleGlobal::GetLeverGacha())
					{
						ElapsedFrame += LeverGacha * btl::BalanceAccess::GetLeverGachaComboReduceRate();
					}
				}
			}
		}

		if (btl::ChainAttackManager::IsProc(false))
		{
			ElapsedFrame *= btl::BalanceAccess::GetChainAttackComboSpeedRate();
		}

		if (IsEnemyParameter())
		{
			ElapsedFrame *= btl::BattleGlobal::GetDifficultyEnemyFightComboSpeedRate();
		}

		FightCombo.Remaining -= ElapsedFrame;

		if (FightCombo.Remaining <= 0.0f)
		{
			FightCombo = btl::FightComboData();
		}
	}
}

bool btl::CharacterParameter::IsSuspendFightComboTimer() const
{
	if (btl::BattleGlobal::IsSuspendCombo())
	{
		if (ObjHandle == btl::BattleGlobal::GetControlTargetObjHandle())
		{
			return true;
		}
	}

	if (btl::BattleGlobal::IsElementalComboDirector())
	{
		return true;
	}

	if (btl::SpAttackManager::IsCameraProc())
	{
		return true;
	}

	if (btl::ChainAttackManager::IsStopTime())
	{
		return true;
	}

	return false;
}

bool btl::CharacterParameter::IsProgressCoolTime() const
{
	if (not IsBattle())
	{
		return false;
	}

	if (btl::ChainAttackManager::IsProc(true))
	{
		return false;
	}

	return Flags.Test(btl::CharacterParameterFlag_ProgressCoolTime);
}

void btl::CharacterParameter::SetElementalCombo(uint32 InElementalComboId, btl::CharacterHandle InAttackerHandle)
{
	if (ElementalComboId == InElementalComboId)
	{
		return;
	}

	ElementalComboId = InElementalComboId;

	if (not InElementalComboId)
	{
		return;
	}

	uint32 ElementalComboStage = btl::BattleGlobal::GetElementalComboStage(InElementalComboId);

	if (IsEnemyParameter() and btl::BattleGlobal::IsOCG())
	{
		switch (ElementalComboStage)
		{
			case 1:
				btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_ElementalComboStage1);
				break;
			case 2:
				btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_ElementalComboStage2);
				break;
			case 3:
				btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_ElementalComboStage3);
				break;
		}
	}

	CheckUniteCombo(InAttackerHandle, false);

	if (btl::Character* AttackerCharacter = btl::CharacterManager::GetCharacter(InAttackerHandle))
	{
		AttackerCharacter->NotifyElementalCombo();

		if (btl::Character* AttackerBuddyCharacter = AttackerCharacter->GetBuddyCharacter())
		{
			AttackerBuddyCharacter->NotifyElementalCombo();
		}

		if (ElementalComboStage == 1)
		{
			AttackerCharacter->FluctuatePartyGauge(btl::PartyGaugeFluctuateType_ElementalComboStage1);
		}
		else if (ElementalComboStage == 2)
		{
			AttackerCharacter->FluctuatePartyGauge(btl::PartyGaugeFluctuateType_ElementalComboStage2);
		}

		if (btl::BattleChallengeManager::IsProc() and IsEnemyParameter() and AttackerCharacter->IsPlayer())
		{
			btl::BattleChallengeScoreType ScoreType = btl::BattleChallengeScoreType_None;

			switch (ElementalComboStage)
			{
				case 1:
					ScoreType = btl::BattleChallengeScoreType_ElementalComboStage1;
					break;
				case 2:
					ScoreType = btl::BattleChallengeScoreType_ElementalComboStage2;
					break;
				case 3:
					ScoreType = btl::BattleChallengeScoreType_ElementalComboStage3;
					break;
			}

			btl::BattleChallengeManager::AddScore(ScoreType, GetCharacter());
		}
	}

	GetCharacter()->NotifySufferElementalCombo();

	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		BuddyCharacter->NotifySufferElementalCombo();
	}

	ElementalComboElapsed = 0.0f;

	if (IsEnemyParameter())
	{
		btl::BattleGlobal::Tutorial(btl::TutorialType_ElementalCombo);
	}
}

void btl::CharacterParameter::ClearElementalCombo()
{
	ElementalComboElapsed = -1.0f;
}

bool btl::CharacterParameter::CheckUniteCombo(btl::CharacterHandle InAttackerHandle, bool bInFromFightCombo)
{
	btl::FightComboType FightComboType = GetFightCombo().Type;
	uint32 NewUniteComboId = btl::Utility::GetUniteComboId(FightComboType, ElementalComboId);

	if (not NewUniteComboId)
	{
		return false;
	}

	if (IsEnemyParameter())
	{
		if (btl::BattleGlobal::IsOCG())
		{
			switch (NewUniteComboId)
			{
				case btl::UniteComboId_2Stages:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_UniteCombo2Stages);
					break;
				case btl::UniteComboId_3Stages:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_UniteCombo3Stages);
					break;
				case btl::UniteComboId_4Stages:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_UniteCombo4Stages);
					break;
				case btl::UniteComboId_5Stages:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_UniteCombo5Stages);
					break;
				case btl::UniteComboId_6Stages:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_UniteCombo6Stages);
					break;
				case btl::UniteComboId_7Stages:
					btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType_UniteCombo7Stages);
					break;
			}
		}
	}

	btl::Character* Character = GetCharacter();
	btl::Character* AttackerCharacter = btl::CharacterManager::GetCharacter(InAttackerHandle);
	uint32 EffectBonus = 0;

	if (AttackerCharacter)
	{
		btl::EnhanceEffect EnhanceEffect;

		if (AttackerCharacter->GetParameter()->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_UniteComboEffectUp))
		{
			EffectBonus = mm::Math::Max(mm::Math::Trunc(EnhanceEffect.Rate), 1);
		}
	}

	uint32 DamageBonus = 0;
	uint32 TimeBonus = 0;
	uint32 PartyBonus = 0;
	uint32 DamageBonusLevel = 0;
	uint32 TimeBonusLevel = 0;
	uint32 PartyBonusLevel = 0;

	if (btl::ChainAttackManager::IsProc(true))
	{
		ClearUniteCombo();
	}
	else
	{
		if (not bInFromFightCombo or FightComboType == btl::FightComboType_Smash)
		{
			DamageBonusLevel = BTL_UniteCombo_DamageBonusNum(NewUniteComboId);
			DamageBonus = BTL_UniteCombo_NorDamageBonus(NewUniteComboId);
			DamageBonus += EffectBonus;
		}

		if (bInFromFightCombo)
		{
			TimeBonusLevel = BTL_UniteCombo_TimeBonusNum(NewUniteComboId);
			TimeBonus = BTL_UniteCombo_NorTimeBonus(NewUniteComboId);
			TimeBonus += EffectBonus;
		}

		PartyBonusLevel = BTL_UniteCombo_PartyBonusNum(NewUniteComboId);
		PartyBonus = BTL_UniteCombo_NorPartyBonus(NewUniteComboId);
		PartyBonus += EffectBonus;

		FightCombo.DamageBonus += DamageBonus;

		if (bInFromFightCombo)
		{
			if (uint32 BaseTime = BTL_FightCombo_BaseTime(FightComboType))
			{
				float TimeAdd = BaseTime * (TimeBonus / 100.0f);

				FightCombo.Remaining += TimeAdd;
				FightCombo.Duration += TimeAdd;
				FightCombo.Slow = FightCombo.Duration / BaseTime;
			}
		}

		Character->GetElementalCombo().ApplyBonus(ElementalComboId, DamageBonus, TimeBonus);

		if (AttackerCharacter)
		{
			AttackerCharacter->AddPartyGauge((PartyBonus / 100.0f) * btl::PARTY_GAUGE_SEGMENT_MAX);
		}

		UniteComboId = NewUniteComboId;
		UniteComboElapsed = 0.0f;
	}

	if (btl::BattleGlobal::RegisterUniteComboDirector(ObjHandle, NewUniteComboId, FightComboType, ElementalComboId, InAttackerHandle, DamageBonusLevel, TimeBonusLevel, PartyBonusLevel))
	{
		if (bInFromFightCombo)
		{
			btl::BattleGlobal::StartUniteComboDirector();
		}
	}
	else
	{
		btl::UIManager::DispUniteComboUI(Character->GetCenterPosition(), FightComboType, ElementalComboId);
		btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_UniteCombo, ElementalComboId, FightComboType);

		if (NewUniteComboId >= btl::UniteComboId_4Stages)
		{
			btl::Utility::SomebodyPraise(InAttackerHandle, false, false);
		}
	}

	if (AttackerCharacter)
	{
		btl::CharacterManager::ForEachCharacter(
			AttackerCharacter->GetObjHandle(),
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
			[&](btl::Character* IterCharacter)
		{
			IterCharacter->SatisfyEnhanceCondition(btl::EnhanceType_UniteComboPartyHeal, BTL_UniteCombo_StageSum(NewUniteComboId));

			return false;
		});

		AttackerCharacter->AchieveCondition(btl::AchievementType_FusionCombo);
	}

	return true;
}

void btl::CharacterParameter::ClearUniteCombo()
{
	UniteComboId = 0;
	UniteComboElapsed = -1.0f;
}

void btl::CharacterParameter::AddPerfectAvoid(int32 InCount)
{
	if (IsForward())
	{
		PerfectAvoidCount = mm::Math::Clamp(PerfectAvoidCount + InCount, 0, UINT8_MAX);
	}
	else
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
		{
			BuddyCharacter->GetParameter()->AddPerfectAvoid(InCount);
		}
	}
}

bool btl::CharacterParameter::UsePerfectAvoid()
{
	if (PerfectAvoidCount > 0)
	{
		PerfectAvoidCount--;

		return true;
	}
	else
	{
		return btl::BattleGlobal::UsePartyPerfectAvoid(IsPlayerParameter());
	}
}

void btl::CharacterParameter::ClearPerfectAvoid()
{
	PerfectAvoidCount = 0;
}

void btl::CharacterParameter::AddAbsorbDamage(uint32 InDamage)
{
	AbsorbDamage += InDamage;
}

void btl::CharacterParameter::AddEnhance(uint32 InEnhanceId)
{
	btl::Enhance Enhance;

	if (btl::DataManager::GetEnhanceData(InEnhanceId, Enhance, false))
	{
		if (btl::Enhance* ExistingEnhance = EnhanceEffects.TryFindWhere([&Enhance](const btl::Enhance& IterEnhance)
		{
			return IterEnhance.Type == Enhance.Type;
		}))
		{
			ExistingEnhance->Effect.Rate += Enhance.Effect.Rate;
		}
		else
		{
			EnhanceEffects.Add(Enhance);
			EnhanceBitmap.Set(Enhance.Type);
		}
	}
}

void btl::CharacterParameter::ResetEnhance(bool bInForce)
{
	if (not bInForce and not Flags.Test(btl::CharacterParameterFlag_EnhanceInit))
	{
		return;
	}

	EnhanceEffects.Clear();
	EnhanceBitmap.Clear();

	mm::Mem::Zero(AdditionalEnhances, sizeof(AdditionalEnhances));

	ResetSpecialEnhanceRate(bInForce);

	Flags.Clear(btl::CharacterParameterFlag_EnhanceInit);
}

static void CombineEnhanceEffect(btl::EnhanceEffect& InOutEffect, const btl::EnhanceEffect& InAddEffect, btl::EnhanceCombineMode InMode)
{
	if (InMode == btl::EnhanceCombineMode_Max)
	{
		if (InAddEffect.Rate > mm::Math::Abs(InOutEffect.Rate))
		{
			InOutEffect.Rate = InAddEffect.Rate;
		}
	}
	else if (InMode == btl::EnhanceCombineMode_Min)
	{
		if (InAddEffect.Rate != 0.0f and (InOutEffect.Rate == 0.0f or InAddEffect.Rate < mm::Math::Abs(InOutEffect.Rate)))
		{
			InOutEffect.Rate = InAddEffect.Rate;
		}
	}
	else
	{
		InOutEffect.Rate += InAddEffect.Rate;
	}

	InOutEffect.Value = mm::Math::Max(InOutEffect.Value, InAddEffect.Value);

	if (InAddEffect.NameId)
	{
		InOutEffect.NameId = InAddEffect.NameId;
		InOutEffect.bBuff = InAddEffect.bBuff;
	}

	InOutEffect.bUI = InAddEffect.bUI;
	InOutEffect.bPartyGauge = InAddEffect.bPartyGauge;
}

static void AdjustEnhanceRate(btl::EnhanceEffect& InOutEffect, btl::EnhanceRateMode InMode)
{
	switch (InMode)
	{
		case btl::EnhanceRateMode_Percent:
			InOutEffect.Rate /= 100.0f;
			break;
		case btl::EnhanceRateMode_One:
			InOutEffect.Rate = 1.0f;
			break;
		case btl::EnhanceRateMode_Zero:
			InOutEffect.Rate = 0.0f;
			break;
	}
}

bool btl::CharacterParameter::GetEnhanceEffect(btl::EnhanceEffect& OutEffect, btl::EnhanceType InType)
{
	OutEffect = btl::EnhanceEffect();

	if (not Flags.Test(btl::CharacterParameterFlag_EnhanceInit))
	{
		if (not InitializeEnhance())
		{
			return false;
		}
	}

	btl::EnhanceRateMode RateMode = btl::EnhanceRateMode_Value;
	btl::EnhanceCombineMode CombineMode = btl::EnhanceCombineMode_Add;
	bool bValid = false;

	if (EnhanceBitmap.Test(InType))
	{
		if (btl::Enhance* Enhance = EnhanceEffects.TryFindWhere([&InType](const btl::Enhance& IterEnhance)
		{
			return IterEnhance.Type == InType;
		}))
		{
			OutEffect = Enhance->Effect;
			RateMode = Enhance->RateMode;
			CombineMode = Enhance->CombineMode;
			bValid = true;
		}
	}

	btl::EnhanceEffect AddEffect;

	if (GetAdditionalEnhanceEffect(AddEffect, InType, &RateMode))
	{
		if (bValid)
		{
			CombineEnhanceEffect(OutEffect, AddEffect, CombineMode);
		}
		else
		{
			OutEffect = AddEffect;
		}

		bValid = true;
	}

	if (not bValid)
	{
		return false;
	}

	AdjustEnhanceRate(OutEffect, RateMode);

	if (InType == btl::EnhanceType_GoldCollectedAttackPowerUp)
	{
		btl::BattleGlobal::SetMoneyDamageBonusData(OutEffect.Rate, OutEffect.Value / 100.0f);
	}

	return true;
}

void btl::CharacterParameter::SetAdditionalEnhance(btl::AdditionalEnhanceType InType, uint32 InEnhanceId)
{
	btl::AdditionalEnhanceData& AdditionalEnhance = AdditionalEnhances[InType];

	if (AdditionalEnhance.EnhanceId != InEnhanceId)
	{
		if (InEnhanceId)
		{
			btl::DataManager::GetEnhanceData(InEnhanceId, AdditionalEnhance.Enhance, true);
		}
		else
		{
			AdditionalEnhance.Enhance = btl::Enhance();
		}

		AdditionalEnhance.EnhanceId = InEnhanceId;
	}

	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		btl::AdditionalEnhanceData& BuddyAdditionalEnhance = BuddyCharacter->GetParameter()->AdditionalEnhances[InType];

		if (BuddyAdditionalEnhance.EnhanceId != InEnhanceId)
		{
			if (InEnhanceId)
			{
				btl::DataManager::GetEnhanceData(InEnhanceId, BuddyAdditionalEnhance.Enhance, true);
			}
			else
			{
				BuddyAdditionalEnhance.Enhance = btl::Enhance();
			}

			BuddyAdditionalEnhance.EnhanceId = InEnhanceId;
		}
	}
}

bool btl::CharacterParameter::GetAdditionalEnhanceEffect(btl::EnhanceEffect& OutEffect, btl::EnhanceType InType, btl::EnhanceRateMode* OutResultMode) const
{
	OutEffect = btl::EnhanceEffect();

	btl::EnhanceRateMode RateMode = btl::EnhanceRateMode_Percent;
	btl::AdditionalEnhanceBitmap AdditionalEnhanceBitmap;
	btl::AdditionalEnhanceBitmap UIBitmap;
	bool bPartyGauge = false;

	for (uint32 i = 0; i < btl::AdditionalEnhanceType_COUNT; ++i)
	{
		btl::AdditionalEnhanceType AdditionalEnhanceType = (btl::AdditionalEnhanceType)i;
		const btl::AdditionalEnhanceData& AdditionalEnhance = AdditionalEnhances[i];

		if (i == btl::AdditionalEnhanceType_Arts and Flags.Test(btl::CharacterParameterFlag_SkipArtsAdditionalEnhance))
		{
			continue;
		}

		if (not AdditionalEnhance.EnhanceId)
		{
			continue;
		}

		if (AdditionalEnhance.Enhance.Type != InType)
		{
			continue;
		}

		const btl::EnhanceEffect& Effect = AdditionalEnhance.Enhance.Effect;

		CombineEnhanceEffect(OutEffect, Effect, AdditionalEnhance.Enhance.CombineMode);

		if (Effect.bPartyGauge)
		{
			bPartyGauge = true;
		}

		UIBitmap.Set(AdditionalEnhanceType, Effect.bUI);
		RateMode = AdditionalEnhance.Enhance.RateMode;
		AdditionalEnhanceBitmap.Set(AdditionalEnhanceType);
	}

	if (not AdditionalEnhanceBitmap.TestAny())
	{
		return false;
	}

	OutEffect.bUI = false;
	OutEffect.bPartyGauge = bPartyGauge;

	if (OutResultMode)
	{
		*OutResultMode = RateMode;
	}
	else
	{
		AdjustEnhanceRate(OutEffect, RateMode);
	}

	if (AdditionalEnhanceBitmap.TestAny(btl::AdditionalEnhanceType_Arts, btl::AdditionalEnhanceType_BladeArts, btl::AdditionalEnhanceType_BulletArts))
	{
		if (OutEffect.bPartyGauge)
		{
			if (btl::Character* Character = GetCharacter())
			{
				Character->FluctuatePartyGauge(btl::PartyGaugeFluctuateType_Enhance);
			}
		}

		OutEffect.bUI = UIBitmap.TestAny(btl::AdditionalEnhanceType_Arts, btl::AdditionalEnhanceType_BladeArts, btl::AdditionalEnhanceType_BulletArts);
	}

	return true;
}

void btl::CharacterParameter::SetSkipArtsAdditionalEnhance(bool bInEnable)
{
	Flags.Set(btl::CharacterParameterFlag_SkipArtsAdditionalEnhance, bInEnable);
}

void btl::CharacterParameter::SetProgressCoolTime(bool bInEnable)
{
	Flags.Set(btl::CharacterParameterFlag_ProgressCoolTime, bInEnable);
}

void btl::CharacterParameter::ResetSpecialEnhanceRate(bool bInForce)
{
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyCloseDamageTakenDown, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_HateReductionUp, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_HateUp, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyDamageTakenDown, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyAttackRangeDamageUp, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyHealUp, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_EnemyRecastRechargeDown, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyDamageUpOnWeakAttribute, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyBlowOnHit, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyDamageUp, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxCriticalRateUp, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyDamageUpRising, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyDebuffResistUp, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyRangeDamageUp, 0.0f, 0);
	SetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyRangeDamageTakenDown, 0.0f, 0);

	if (bInForce or not btl::BattleGlobal::IsBattle())
	{
		SetSpecialEnhanceRate(btl::SpecialEnhanceType_EvadeDamageUp, 0.0f, 0);
		SetSpecialEnhanceRate(btl::SpecialEnhanceType_ArtsDamageUp, 0.0f, 0);
		SetSpecialEnhanceRate(btl::SpecialEnhanceType_SpAttackDamageUp, 0.0f, 0);
		SetSpecialEnhanceRate(btl::SpecialEnhanceType_CriticalDamageUp, 0.0f, 0);
		SetSpecialEnhanceRate(btl::SpecialEnhanceType_HealPotionDamageUp, 0.0f, 0);
		SetSpecialEnhanceRate(btl::SpecialEnhanceType_CancelComboDamageUp, 0.0f, 0);
	}
}

void btl::CharacterParameter::MinSpecialEnhanceRate(btl::SpecialEnhanceType InType, float InRate, uint32 InValue)
{
	if (IsDriver())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			BuddyCharacter->GetParameter()->MinSpecialEnhanceRate(InType, InRate, InValue);
		}

		return;
	}

	btl::SpecialEnhanceData& SpecialEnhance = SpecialEnhances[InType];

	if (SpecialEnhance.Rate == 0.0f)
	{
		SpecialEnhance.Rate = InRate;
	}
	else
	{
		SpecialEnhance.Rate = mm::Math::Min(SpecialEnhance.Rate, InRate);
	}

	SpecialEnhance.Value = InValue;
}

void btl::CharacterParameter::MaxSpecialEnhanceRate(btl::SpecialEnhanceType InType, float InRate, uint32 InValue)
{
	if (IsDriver())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			BuddyCharacter->GetParameter()->MaxSpecialEnhanceRate(InType, InRate, InValue);
		}

		return;
	}

	btl::SpecialEnhanceData& SpecialEnhance = SpecialEnhances[InType];

	if (SpecialEnhance.Rate == 0.0f)
	{
		SpecialEnhance.Rate = InRate;
	}
	else
	{
		SpecialEnhance.Rate = mm::Math::Max(SpecialEnhance.Rate, InRate);
	}

	SpecialEnhance.Value = InValue;
}

void btl::CharacterParameter::SetSpecialEnhanceRate(btl::SpecialEnhanceType InType, float InRate, uint32 InValue)
{
	if (IsDriver())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			BuddyCharacter->GetParameter()->SetSpecialEnhanceRate(InType, InRate, InValue);
		}

		return;
	}

	btl::SpecialEnhanceData& SpecialEnhance = SpecialEnhances[InType];

	SpecialEnhance.Rate = InRate;
	SpecialEnhance.Value = InValue;
}

void btl::CharacterParameter::AddSpecialEnhanceRate(btl::SpecialEnhanceType InType, float InRate, uint32 InValue)
{
	if (IsDriver())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			BuddyCharacter->GetParameter()->AddSpecialEnhanceRate(InType, InRate, InValue);
		}

		return;
	}

	btl::SpecialEnhanceData& SpecialEnhance = SpecialEnhances[InType];

	if (InRate != 0.0f)
	{
		SpecialEnhance.Rate += InRate;
		SpecialEnhance.Value = InValue;
	}
}

float btl::CharacterParameter::GetSpecialEnhanceRate(btl::SpecialEnhanceType InType, uint32* OutValue) const
{
	if (IsDriver())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			return BuddyCharacter->GetParameter()->GetSpecialEnhanceRate(InType, OutValue);
		}

		return 0.0f;
	}

	const btl::SpecialEnhanceData& SpecialEnhance = SpecialEnhances[InType];

	if (OutValue)
	{
		*OutValue = SpecialEnhance.Value;
	}

	return SpecialEnhance.Rate;
}

bool btl::CharacterParameter::IsBuff(btl::BuffType InBuffType) const
{
	if (IsForward())
	{
		return BuffBitmap.Test(InBuffType);
	}
	else if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
	{
		return BuddyCharacter->IsBuff(InBuffType);
	}

	return false;
}

bool btl::CharacterParameter::IsBuffInfinite(btl::BuffType InBuffType) const
{
	if (const btl::BuffData* BuffData = FindBuffData(InBuffType))
	{
		return BuffData->RemainingFrame < 0.0f;
	}

	return false;
}

bool btl::CharacterParameter::IsDebuff() const
{
	return Flags.Test(btl::CharacterParameterFlag_Debuff);
}

bool btl::CharacterParameter::IsDebuffEnable() const
{
	if (IsPlayerParameter())
	{
		if (btl::ChainAttackManager::IsProc(false))
		{
			return false;
		}
	}

	if (btl::BattleGlobal::IsAwakening())
	{
		btl::Character* Character = GetCharacter();

		if (Character and Character->IsAwakening())
		{
			return false;
		}
	}

	return true;
}

void btl::CharacterParameter::UpdateBuff(const fw::UpdateInfo& InUpdateInfo)
{
	if (IsDebuff() and not IsDebuffEnable())
	{
		for (uint32 i = btl::BuffType_None + 1; i < btl::BuffType_COUNT; ++i)
		{
			btl::BuffType BuffType = (btl::BuffType)i;

			if (not BTL_Buff_Buff(BuffType))
			{
				if (IsBuff(BuffType))
				{
					ClearBuff(BuffType, false, true);

					if (not IsDebuff())
					{
						break;
					}
				}
			}
		}
	}

	btl::BuffTypeBitmap EndBuffBitmap;

	for (btl::BuffData& BuffData : Buffs)
	{
		if (BuffData.RemainingFrame >= 0.0f)
		{
			BuffData.RemainingFrame -= ml::TimeToFrame(InUpdateInfo.ElapsedGameTime);

			if (BuffData.RemainingFrame <= 0.0f)
			{
				EndBuffBitmap.Set(BuffData.Id);
			}
		}
	}

	for (btl::BuffType EndBuffType : EndBuffBitmap)
	{
		ClearBuff(EndBuffType, true, true);
	}
}

bool btl::CharacterParameter::SetBuff(btl::BuffType InBuffType, btl::CharacterHandle InSourceCharacterHandle, const mm::Vec3* InUIPosition, float InValue, float InDuration)
{
	bool bDebuff = not BTL_Buff_Buff(InBuffType);

	if (bDebuff and not IsDebuffEnable())
	{
		return false;
	}

	if (InBuffType == btl::BuffType_DebuffCancel)
	{
		for (uint32 i = btl::BuffType_None + 1; i < btl::BuffType_COUNT; ++i)
		{
			btl::BuffType BuffType = (btl::BuffType)i;

			if (BuffBitmap.Test(BuffType))
			{
				if (not BTL_Buff_Buff(BuffType))
				{
					ClearBuff(BuffType, false, true);
				}
			}
		}
	}
	else if (InBuffType == btl::BuffType_DrawAggro)
	{
		if (IsPlayerParameter())
		{
			uint32 HateBase = (120 * GetLevel() + 1880) * BTL_Buff_BaseNum(btl::BuffType_DrawAggro);
			float HateValue = HateBase / 100.0f * InValue;
			uint32 HateGroupIndex = GroupIndex < btl::PLAYER_GROUP_MAX ? GroupIndex : 0;

			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Foe,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
				[&](btl::Character* IterCharacter)
			{
				IterCharacter->GetParameter()->AddHate(HateGroupIndex, btl::HateType_Arts, HateValue);

				return false;
			});
		}
	}
	else
	{
		uint32 BaseValue = BTL_Buff_BaseNum(InBuffType);
		float Value = InValue;

		if (InBuffType == btl::BuffType_AbsorbDamage)
		{
			if (Value >= 0.0f)
			{
				Value *= BaseValue / 100.0f;
			}
			else
			{
				Value = -Value;
			}

			if (IsEnemyParameter())
			{
				Value = Value * 0.2f;
			}

			Value *= GetMaxHp();
		}
		else if (not mm::OneOf(InBuffType, btl::BuffType_Taunt, btl::BuffType_Doom, btl::BuffType_GuardRecovery))
		{
			Value *= BaseValue;
		}

		bool bRefresh = true;
		bool bNew = false;
		btl::BuffData* BuffData;

		if (IsBuff(InBuffType))
		{
			if (not mm::OneOf(InBuffType, btl::BuffType_Taunt, btl::BuffType_Doom))
			{
				bRefresh = Value >= GetBuffEffect(InBuffType);
			}

			BuffData = FindBuffData(InBuffType);
		}
		else
		{
			if (Buffs.IsFull())
			{
				return false;
			}

			BuffData = &Buffs.Add();
			bNew = true;
		}

		float DurationFrame = -1.0f;

		if (InBuffType != btl::BuffType_AbsorbDamage)
		{
			if (InDuration >= 10000.0f)
			{
				DurationFrame = InDuration - 10000.0f;
			}
			else
			{
				DurationFrame = InDuration * BTL_Buff_BaseTime(InBuffType);
			}

			if (InBuffType != btl::BuffType_Doom and bDebuff and DurationFrame > 0.0f and IsPlayerParameter())
			{
				DurationFrame *= btl::BattleGlobal::GetDifficultyEnemyDebuffDurationRate();
			}
		}

		if (bRefresh)
		{
			if (bNew or (DurationFrame >= BuffData->RemainingFrame))
			{
				BuffData->Id = InBuffType;
				BuffData->SourceCharacterHandle = InSourceCharacterHandle;
				BuffData->Interval = BTL_Buff_Interval(InBuffType);
				BuffData->RemainingFrame = DurationFrame;
				BuffData->Value = Value;

				BuffBitmap.Set(InBuffType);
			}
		}
	}

	CheckDebuff();

	if (InUIPosition)
	{
		btl::UIManager::DispBuffUI(*InUIPosition, InBuffType, false);
	}

	GetCharacter()->NotifyBuffStart(InBuffType, InSourceCharacterHandle);

	if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
	{
		BuddyCharacter->NotifyBuffStart(InBuffType, InSourceCharacterHandle);
	}

	return true;
}

void btl::CharacterParameter::ClearBuff(btl::BuffType InBuffType, bool bInExpired, bool bInNotify)
{
	btl::CharacterHandle SourceCharacterHandle;

	for (uint32 i = 0; i < Buffs.GetSize(); ++i)
	{
		btl::BuffData& BuffData = Buffs[i];

		if (BuffData.Id == InBuffType)
		{
			SourceCharacterHandle = BuffData.SourceCharacterHandle;

			Buffs.RemoveAt(i);

			break;
		}
	}

	BuffBitmap.Clear(InBuffType);

	if (bInNotify)
	{
		GetCharacter()->NotifyBuffEnd(InBuffType, SourceCharacterHandle, bInExpired);

		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			BuddyCharacter->NotifyBuffEnd(InBuffType, SourceCharacterHandle, bInExpired);
		}
	}

	CheckDebuff();
}

void btl::CharacterParameter::ClearAllBuff()
{
	for (uint32 i = btl::BuffType_None + 1; i < btl::BuffType_COUNT; ++i)
	{
		btl::BuffType BuffType = (btl::BuffType)i;

		if (IsBuff(BuffType))
		{
			ClearBuff(BuffType, false, true);
		}
	}
}

void btl::CharacterParameter::CheckDebuff()
{
	Flags.Clear(btl::CharacterParameterFlag_Debuff);

	for (uint32 i = btl::BuffType_None + 1; i < btl::BuffType_COUNT; ++i)
	{
		btl::BuffType BuffType = (btl::BuffType)i;

		if (not BTL_Buff_Buff(BuffType))
		{
			if (IsBuff(BuffType))
			{
				Flags.Set(btl::CharacterParameterFlag_Debuff);

				break;
			}
		}
	}
}

float btl::CharacterParameter::GetBuffEffect(btl::BuffType InBuffType) const
{
	if (IsForward())
	{
		if (const btl::BuffData* BuffData = FindBuffData(InBuffType))
		{
			return BuffData->Value;
		}
	}
	else if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
	{
		return BuddyCharacter->GetParameter()->GetBuffEffect(InBuffType);
	}

	return 0.0f;
}

btl::CharacterHandle btl::CharacterParameter::GetBuffSourceCharacterHandle(btl::BuffType InBuffType) const
{
	if (IsForward())
	{
		if (const btl::BuffData* BuffData = FindBuffData(InBuffType))
		{
			return BuffData->SourceCharacterHandle;
		}
	}
	else if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
	{
		return BuddyCharacter->GetParameter()->GetBuffSourceCharacterHandle(InBuffType);
	}

	return btl::CharacterHandle();
}

btl::BuffData* btl::CharacterParameter::FindBuffData(btl::BuffType InBuffType)
{
	for (btl::BuffData& BuffData : Buffs)
	{
		if (BuffData.Id == InBuffType)
		{
			return &BuffData;
		}
	}

	return nullptr;
}

const btl::BuffData* btl::CharacterParameter::FindBuffData(btl::BuffType InBuffType) const
{
	for (const btl::BuffData& BuffData : Buffs)
	{
		if (BuffData.Id == InBuffType)
		{
			return &BuffData;
		}
	}

	return nullptr;
}

bool btl::CharacterParameter::CheckLowHpVoice()
{
	if (not Flags.Test(btl::CharacterParameterFlag_LowHp))
	{
		return false;
	}

	if (Flags.Test(btl::CharacterParameterFlag_LowHpVoice))
	{
		return false;
	}

	Flags.Set(btl::CharacterParameterFlag_LowHpVoice);

	return true;
}

void btl::CharacterParameter::SetHp(uint32 InHp) const
{
	GfObjUtil::SetHp(ObjHandle, InHp);
}

GfObjHandle btl::CharacterParameter::GetObjHandle() const
{
	return ObjHandle;
}

GfObjHandle btl::CharacterParameter::GetBuddyObjHandle() const
{
	return BuddyObjHandle;
}

GfObjHandle btl::CharacterParameter::GetBuddyObjHandleNoDummy() const
{
	if (IsDummyBuddy())
	{
		return GfObjHandle();
	}

	return GetBuddyObjHandle();
}

btl::Character* btl::CharacterParameter::GetCharacter() const
{
	return btl::CharacterManager::GetCharacter(CharacterHandle);
}

btl::Character* btl::CharacterParameter::GetBuddyCharacter() const
{
	return btl::CharacterManager::GetCharacter(BuddyObjHandle);
}

btl::Character* btl::CharacterParameter::GetBuddyCharacterNoDummy() const
{
	if (IsDummyBuddy())
	{
		return nullptr;
	}

	return GetBuddyCharacter();
}

const btl::FightComboData& btl::CharacterParameter::GetFightCombo() const
{
	if (Flags.Test(btl::CharacterParameterFlag_SelfFightCombo) and SelfFightCombo.Type != btl::FightComboType_None)
	{
		return SelfFightCombo;
	}
	else
	{
		return FightCombo;
	}
}

uint32 btl::CharacterParameter::GetElementalComboId() const
{
	return ElementalComboId;
}

float btl::CharacterParameter::GetElementalComboElapsed() const
{
	return ElementalComboElapsed;
}

float btl::CharacterParameter::GetClearNamedTime() const
{
	return ClearNamedTime;
}

uint32 btl::CharacterParameter::GetUniteComboId() const
{
	return UniteComboId;
}

uint32 btl::CharacterParameter::GetObjId() const
{
	return ObjId;
}

uint32 btl::CharacterParameter::GetGroupIndex() const
{
	return GroupIndex;
}

btl::GroupData* btl::CharacterParameter::GetGroup() const
{
	uint32 GroupIndex = GetGroupIndex();

	if (GroupIndex == NO_INDEX)
	{
		return nullptr;
	}

	btl::GroupData& Group = btl::DataManager::GetGroup(GroupIndex);

	if (not Group.IsActive())
	{
		return nullptr;
	}

	return &Group;
}

uint32 btl::CharacterParameter::GetFamily() const
{
	return Family;
}

uint32 btl::CharacterParameter::GetClassId() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);

	return DataAcc.GetClass();
}

uint32 btl::CharacterParameter::GetLevel() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);

	return DataAcc.GetLevel();
}

uint32 btl::CharacterParameter::GetStrength() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	uint32 Strength = DataAcc.GetStrength();

	Strength = ApplyStatusEnhance(Strength, btl::EnhanceType_StrengthBoost, btl::EnhanceType_StrengthUp);

	return Strength;
}

uint32 btl::CharacterParameter::GetEther() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	uint32 Ether = DataAcc.GetEther();

	Ether = ApplyStatusEnhance(Ether, btl::EnhanceType_EtherBoost, btl::EnhanceType_EtherUp);

	return Ether;
}

uint32 btl::CharacterParameter::GetDexterity() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	uint32 Dexterity = DataAcc.GetDexterity();

	Dexterity = ApplyStatusEnhance(Dexterity, btl::EnhanceType_DexterityBoost, btl::EnhanceType_DexterityUp);

	return Dexterity;
}

uint32 btl::CharacterParameter::GetAgility() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	uint32 Agility = DataAcc.GetAgility();

	Agility = ApplyStatusEnhance(Agility, btl::EnhanceType_AgilityBoost, btl::EnhanceType_AgilityUp);

	return Agility;
}

uint32 btl::CharacterParameter::GetLuck() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	uint32 Luck = DataAcc.GetLuck();

	Luck = ApplyStatusEnhanceAndDifficulty(Luck, btl::EnhanceType_LuckBoost, btl::EnhanceType_LuckUp);

	return Luck;
}

uint32 btl::CharacterParameter::GetHp() const
{
	return GfGameUtil::GetHp(ObjHandle);
}

uint32 btl::CharacterParameter::GetPhysicalArmor() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	uint32 PhysicalArmor = DataAcc.GetPhysicalArmor();

	PhysicalArmor = ApplyStatusEnhance(PhysicalArmor, btl::EnhanceType_PhysicalDefenseBoost, btl::EnhanceType_PhysicalDefenseUp);

	return PhysicalArmor;
}

uint32 btl::CharacterParameter::GetEtherArmor() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	uint32 EtherArmor = DataAcc.GetEtherArmor();

	EtherArmor = ApplyStatusEnhance(EtherArmor, btl::EnhanceType_EtherDefenseBoost, btl::EnhanceType_EtherDefenseUp);

	return EtherArmor;
}

int32 btl::CharacterParameter::GetPhysicalResistance() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	int32 PhysicalResistance = DataAcc.GetPhysicalResistance();

	PhysicalResistance = ApplyStatusEnhance(PhysicalResistance, btl::EnhanceType_PhysicalDefenseBoost, btl::EnhanceType_PhysicalDefenseUp);

	return PhysicalResistance;
}

int32 btl::CharacterParameter::GetEtherResistance() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	int32 EtherResistance = DataAcc.GetEtherResistance();

	EtherResistance = ApplyStatusEnhance(EtherResistance, btl::EnhanceType_EtherDefenseBoost, btl::EnhanceType_EtherDefenseUp);

	return EtherResistance;
}

uint32 btl::CharacterParameter::GetCriticalRate() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	uint32 CriticalRate = DataAcc.GetCriticalRate();

	CriticalRate = ApplyStatusEnhance(CriticalRate, btl::EnhanceType_CriticalRateBoost, btl::EnhanceType_CriticalRateUp);

	return CriticalRate;
}

uint32 btl::CharacterParameter::GetGuardRate() const
{
	GfDataObjAcc DataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);
	uint32 GuardRate = DataAcc.GetGuardRate();

	GuardRate = ApplyStatusEnhance(GuardRate, btl::EnhanceType_GuardRateBoost, btl::EnhanceType_GuardRateUp);

	return GuardRate;
}

uint32 btl::CharacterParameter::GetMaxHp() const
{
	uint32 MaxHp = GfGameUtil::GetMaxHp(ObjHandle);

	MaxHp = ApplyStatusEnhance(MaxHp, btl::EnhanceType_MaxHPBoost, btl::EnhanceType_MaxHPUp);

	return MaxHp;
}

uint32 btl::CharacterParameter::GetLimitHp() const
{
	if (LimitHpPct)
	{
		return mm::Math::Trunc(GetMaxHp() * (LimitHpPct / 100.0f));
	}
	else
	{
		return false;
	}
}

uint32 btl::CharacterParameter::GetSuperArmorLevel() const
{
	return SuperArmorLevel;
}

uint32 btl::CharacterParameter::GetKizunaLinkId() const
{
	if (IsBlade())
	{
		return KizunaLinkId;
	}
	else if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		return BuddyCharacter->GetParameter()->GetKizunaLinkId();
	}

	return 0;
}

uint32 btl::CharacterParameter::GetWeaponType(uint32 InBladeSlot) const
{
	if (uint32 WeaponId = GetWeaponId(InBladeSlot))
	{
		return ITM_PcWpn_WpnType(WeaponId);
	}

	return 0;
}

uint32 btl::CharacterParameter::GetWeaponDamage() const
{
	return WeaponDamage;
}

uint32 btl::CharacterParameter::GetWeaponStability() const
{
	return WeaponStability;
}

uint32 btl::CharacterParameter::GetWeaponEffectType() const
{
	return WeaponEffectType;
}

uint32 btl::CharacterParameter::GetWeaponJustRangeMin() const
{
	return WeaponJustRangeMin;
}

uint32 btl::CharacterParameter::GetWeaponJustRangeMax() const
{
	return WeaponJustRangeMax;
}

uint32 btl::CharacterParameter::GetMaterial() const
{
	return Material;
}

GfGender btl::CharacterParameter::GetGender() const
{
	GfDataObjAcc BuddyDataAcc(ObjHandle);

	return BuddyDataAcc.GetGender();
}

GfCharSize btl::CharacterParameter::GetSize() const
{
	return Size;
}

uint32 btl::CharacterParameter::GetAbsorbDamage() const
{
	return AbsorbDamage;
}

float btl::CharacterParameter::GetHpRate() const
{
	uint32 Hp = GetHp();
	uint32 MaxHp = GetMaxHp();

	if (Hp == 0 or MaxHp == 0)
	{
		return 0.0f;
	}
	else if (Hp > MaxHp)
	{
		return 1.0f;
	}
	else
	{
		return mm::Math::FDiv(Hp, MaxHp);
	}
}

float btl::CharacterParameter::GetScale() const
{
	return Scale;
}

float btl::CharacterParameter::GetRadius() const
{
	return Radius;
}

float btl::CharacterParameter::GetFrontAngle() const
{
	return FrontAngle;
}

float btl::CharacterParameter::GetChestHeight() const
{
	return ChestHeight;
}

float btl::CharacterParameter::GetCenterHeight() const
{
	return CenterHeight;
}

float btl::CharacterParameter::GetCapsuleHeight() const
{
	return CapsuleHeight;
}

float btl::CharacterParameter::GetCapsuleRadius() const
{
	return CapsuleRadius;
}

float btl::CharacterParameter::GetWalkSpeed() const
{
	return WalkSpeed;
}

float btl::CharacterParameter::GetBackSpeed() const
{
	return BackSpeed;
}

float btl::CharacterParameter::GetRunSpeed() const
{
	return RunSpeed;
}

float btl::CharacterParameter::GetBlowRotateSpeed() const
{
	return mm::Math::DegToRad(BlowRotateSpeed);
}

float btl::CharacterParameter::GetKizunaLinkRangeAdd() const
{
	return KizunaLinkRangeAdd / 100.0f;
}

mm::Vec3 btl::CharacterParameter::GetBlowRotateAxis() const
{
	return mm::Vec3::Normalize(mm::Vec3(BlowRotateAxisX, BlowRotateAxisY, BlowRotateAxisZ));
}

btl::ArtsEffectType btl::CharacterParameter::GetArtsEffect() const
{
	return ArtsEffect;
}

btl::ReactionTypeBitmap btl::CharacterParameter::GetResistReactionBitmap() const
{
	return ResistReactionBitmap;
}

btl::ReactionTypeBitmap btl::CharacterParameter::GetInvalidReactionBitmap() const
{
	return InvalidReactionBitmap;
}

GfAttributeBitmap btl::CharacterParameter::GetResistantAttributeBitmap() const
{
	return ResistantAttributeBitmap;
}

bool btl::CharacterParameter::IsGuardAttackPosition(btl::AttackPosition InAttackPosition) const
{
	return GuardAttackPositionBitmap.Test(InAttackPosition);
}

bool btl::CharacterParameter::IsActive() const
{
	return Flags.Test(btl::CharacterParameterFlag_Active);
}

bool btl::CharacterParameter::IsBattle() const
{
	return Flags.Test(btl::CharacterParameterFlag_Battle);
}

bool btl::CharacterParameter::IsAutoAttackArts() const
{
	return Flags.Test(btl::CharacterParameterFlag_AutoAttackArts);
}

bool btl::CharacterParameter::IsBlowRotate() const
{
	if (BlowRotateSpeed == 0)
	{
		return false;
	}

	return BlowRotateAxisX != 0 or BlowRotateAxisY != 0 or BlowRotateAxisZ != 0;
}

bool btl::CharacterParameter::IsDummyBuddy() const
{
	return Flags.Test(btl::CharacterParameterFlag_DummyBuddy);
}

bool btl::CharacterParameter::IsDummy() const
{
	return Flags.Test(btl::CharacterParameterFlag_Dummy);
}

bool btl::CharacterParameter::IsLimitHp() const
{
	return LimitHpPct != 0;
}
