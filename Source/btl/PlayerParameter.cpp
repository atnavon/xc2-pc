#include "PlayerParameter.h"

#include "ArtsData.h"
#include "ArtsPaletteData.h"
#include "BalanceAccess.h"
#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "Character.h"
#include "DataManager.h"
#include "Utility.h"

#include "gf/GfBdat_CHR_Dr.h"
#include "gf/GfBdat_ITM_PcWpn.h"
#include "gf/GfBdat_ITM_PcWpnType.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataIdea.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMomoManager.h"
#include "gf/GfObjUtil.h"

btl::PlayerParameter::PlayerParameter()
{
}

btl::PlayerParameter::~PlayerParameter()
{
	mm::DeleteN(GfMem_Program, ArtsPalettes, ArtsPaletteCount);
}

void btl::PlayerParameter::Initialize(GfObjHandle InObjHandle, btl::CharacterParameterHandle InHandle)
{
	btl::CharacterParameter::Initialize(InObjHandle, InHandle);

	GroupIndex = btl::Utility::GetPartyIndex(InObjHandle);
	Flags.Set(btl::CharacterParameterFlag_Blade, GfObjUtil::GetType(InObjHandle) == GfObjType_Blade);
	Flags.Set(btl::CharacterParameterFlag_Forward, not IsBlade());

	if (IsBlade())
	{
		KizunaLinkId = GfGameUtil::GetKizunaLinkId(ObjId);
	}

	Material = 0;
	Family = GfFamily_Humanoid;

	if (not IsBlade())
	{
		BladeChangePersonality = CHR_Dr_Personality(ObjId);
	}
	else
	{
		BladeChangePersonality = 0;
	}

	mm::DeleteN(GfMem_Program, ArtsPalettes, ArtsPaletteCount);

	if (IsBlade())
	{
		ArtsPaletteCount = 1;
	}
	else
	{
		ArtsPaletteCount = GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO;
	}

	ArtsPalettes = mm::NewN<btl::ArtsPaletteData>(MM_TAG_ALLOC(GfMem_Program), ArtsPaletteCount);
	bMindEye = false;
	MindEyeRestRemaining = 0.0f;
	HanaBusterRebootRemaining = 0.0f;
	bApplyMapRev = not IsBlade() or not GfDataBlade::IsNoMapRev(ObjId);
	PouchDamageArmor = UINT32_MAX;
}

void btl::PlayerParameter::InitializeArtsPalettes()
{
	bool bNormalAttack = false;

	for (uint32 i = 0; i < ArtsPaletteCount; ++i)
	{
		InitializeArtsPalette(i);

		if (not IsBlade())
		{
			btl::ArtsPaletteData& ArtsPalette = GetArtsPalette(i);

			if (uint32 BladeWeaponTypeId = GetWeaponType(i))
			{
				for (uint32 j = 0; j < btl::AUTO_ATTACK_MAX; ++j)
				{
					btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(j, true);
					uint32 ArtsId = btl::BattleGlobal::GetAutoAttackArtsId(ObjId, BladeWeaponTypeId, j);

					if (ArtsSlot.GetArtsId() != ArtsId)
					{
						ArtsSlot.Initialize(ArtsId, j, 1.0f);
						ArtsSlot.SetDataType(btl::ArtsDataType_Driver);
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
			else
			{
				for (uint32 j = 0; j < btl::AUTO_ATTACK_MAX; ++j)
				{
					btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(j, true);

					ArtsSlot.Reset();
				}
			}
		}
	}

	Flags.Set(btl::CharacterParameterFlag_AutoAttackArts, bNormalAttack);
}

void btl::PlayerParameter::InitializeAttack()
{
	btl::CharacterParameter::InitializeAttack();

	WeaponItemId = GetWeaponId(NO_INDEX);

	for (uint32 i = 0; i < GF_DRIVER_ACCESSORY_MAX; ++i)
	{
		AccessoryItemIds[i] = GetAccessoryItemId(i);
	}

	if (WeaponItemId)
	{
		WeaponTypeId = ITM_PcWpn_WpnType(WeaponItemId);
	}

	if (WeaponTypeId)
	{
		WeaponEffectType = ITM_PcWpnType_EffType(WeaponTypeId);
		WeaponJustRangeMin = ITM_PcWpnType_JustRange(WeaponTypeId);
		WeaponJustRangeMax = ITM_PcWpnType_JustRange2(WeaponTypeId);
	}

	if (WeaponItemId)
	{
		if (btl::BattleChallengeManager::IsProc())
		{
			WeaponDamage = GfGameUtil::GetWeaponDamage(ObjHandle);
		}
		else
		{
			WeaponDamage = ITM_PcWpn_Damage(WeaponItemId);
		}

		WeaponStability = ITM_PcWpn_Stability(WeaponItemId);
	}
	else
	{
		WeaponDamage = 0;
		WeaponStability = 0;
	}
}

bool btl::PlayerParameter::InitializeEnhance()
{
	uint32 DriverId;

	if (IsBlade())
	{
		DriverId = GfObjUtil::GetId(BuddyObjHandle);
	}
	else
	{
		DriverId = ObjId;
	}

	if (not DriverId)
	{
		return false;
	}

	mm::InlineVector<uint16, 64> EnhanceIds;

	if (GfDataDriver::GetEnhance(EnhanceIds, DriverId))
	{
		for (uint16 EnhanceId : EnhanceIds)
		{
			AddEnhance(EnhanceId);
		}
	}

	btl::CharacterParameter::InitializeEnhance();

	return true;
}

void btl::PlayerParameter::ResetRecast()
{
	for (uint32 i = 0; i < ArtsPaletteCount; ++i)
	{
		GetArtsPalette(i).ResetAllRecast();
	}
}

void btl::PlayerParameter::BattleStart()
{
	if (IsBlade())
	{
		KizunaLinkId = GfGameUtil::GetKizunaLinkId(ObjId);
	}

	btl::CharacterParameter::BattleStart();

	SetupPouchDamageArmor();
}

void btl::PlayerParameter::BattleEndInitialize()
{
	btl::CharacterParameter::BattleEndInitialize();

	PouchDamageArmor = UINT32_MAX;
}

void btl::PlayerParameter::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not Flags.Test(btl::CharacterParameterFlag_Active))
	{
		return;
	}

	btl::CharacterParameter::PreUpdate(InUpdateInfo);

	if (bMindEye)
	{
		if (IsBattle())
		{
			MindEyeRestRemaining -= InUpdateInfo.ElapsedGameTime;

			if (MindEyeRestRemaining <= 0.0f)
			{
				EndMindEye(true);
			}
		}
		else
		{
			EndMindEye(false);
		}
	}

	if (HanaBusterRebootRemaining > 0.0f)
	{
		HanaBusterRebootRemaining -= InUpdateInfo.ElapsedGameTime;
	}
}

void btl::PlayerParameter::Update(const fw::UpdateInfo& InUpdateInfo, bool bInHateDecay)
{
	if (not Flags.Test(btl::CharacterParameterFlag_Active))
	{
		return;
	}

	uint32 NewGroupIndex = btl::Utility::GetPartyIndex(ObjHandle);

	if (NewGroupIndex != NO_INDEX)
	{
		GroupIndex = NewGroupIndex;
	}

	UpdateBuddy();

	btl::CharacterParameter::Update(InUpdateInfo, bInHateDecay);
}

void btl::PlayerParameter::UpdateBuddy()
{
	GfObjHandle NewBuddyObjHandle;

	if (IsBlade())
	{
		NewBuddyObjHandle = GfGameParty::GetHandleDriver(GroupIndex);
	}
	else
	{
		uint32 BladeSlot = GetActiveBladeSlot();

		if (BladeSlot != NO_INDEX)
		{
			NewBuddyObjHandle = GfGameParty::GetHandleBlade(GroupIndex, BladeSlot);
		}

		if (ObjId == GfDriverId_Rex)
		{
			uint32 CopySlot = NO_INDEX;
			uint32 HomuraSlot = btl::BattleGlobal::GetHomuraSlot();

			if (BladeSlot == HomuraSlot)
			{
				CopySlot = GF_DRIVER_BLADE_SLOT_HIKARI;
			}
			else if (BladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
			{
				CopySlot = HomuraSlot;
			}

			if (CopySlot != NO_INDEX)
			{
				btl::ArtsPaletteData& SrcArtsPalette = GetArtsPalette(BladeSlot);
				btl::ArtsPaletteData& DstArtsPalette = GetArtsPalette(CopySlot);

				for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
				{
					DstArtsPalette.GetSlot(i).SetRecastRate(SrcArtsPalette.GetSlot(i).GetRecastRate());
				}
			}
		}

		if (GfMomoManager::IsMomo(NewBuddyObjHandle))
		{
			uint32 CurrentBladeSlot = GfDataObjAcc(ObjHandle).GetCurrentBladeSlot();
			btl::ArtsPaletteData& SrcArtsPalette = GetArtsPalette(CurrentBladeSlot);

			for (uint32 i = 0; i < GfMomoManager::MODE_COUNT; ++i)
			{
				uint32 ModeBladeSlot = GfMomoManager::GetModeInfoByIndex(i).BladeSlot;

				if (ModeBladeSlot == CurrentBladeSlot)
				{
					continue;
				}

				btl::ArtsPaletteData& DstArtsPalette = GetArtsPalette(ModeBladeSlot);

				for (uint32 j = 0; j < btl::ARTS_SLOT_MAX; ++j)
				{
					DstArtsPalette.GetSlot(j).SetRecastRate(SrcArtsPalette.GetSlot(j).GetRecastRate());
				}
			}
		}
	}

	bool bDummyBuddy = false;

	if (NewBuddyObjHandle)
	{
		if (IsBlade())
		{
			bDummyBuddy = btl::Utility::IsDummyDriver(NewBuddyObjHandle);

			if (bDummyBuddy)
			{
				NewBuddyObjHandle = btl::BattleGlobal::GetPartyLeaderObjHandle();
			}
		}
		else
		{
			bDummyBuddy = btl::Utility::IsDummyBlade(NewBuddyObjHandle);
		}
	}
	else
	{
		bDummyBuddy = true;
	}

	if (BuddyObjHandle != NewBuddyObjHandle)
	{
		SetBuddy(NewBuddyObjHandle, bDummyBuddy);
	}
}

uint32 btl::PlayerParameter::GetActiveBladeSlot() const
{
	GfObjHandle DriverObjHandle;

	if (IsBlade())
	{
		DriverObjHandle = BuddyObjHandle;
	}
	else
	{
		DriverObjHandle = ObjHandle;
	}

	GfDataObjAcc DriverDataAcc(DriverObjHandle);

	return DriverDataAcc.GetActiveBladeSlot();
}

uint32 btl::PlayerParameter::GetWeaponId(uint32 InBladeSlot) const
{
	GfDataObjAcc DriverDataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);

	uint32 BladeId = DriverDataAcc.GetBladeId(InBladeSlot);

	if (InBladeSlot != GF_DRIVER_BLADE_SLOT_MOMO)
	{
		BladeId = GfMomoManager::GetCurrentBladeId(BladeId);
	}

	if (GfMomoManager::IsMomo(BladeId))
	{
		return GfDataBlade::GetWeaponItemId(BladeId);
	}

	return DriverDataAcc.GetWeaponItemId(InBladeSlot);
}

uint32 btl::PlayerParameter::GetAccessoryItemId(uint32 InIndex) const
{
	GfDataObjAcc DriverDataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);

	return DriverDataAcc.GetAccessoryItemId(InIndex);
}

uint32 btl::PlayerParameter::GetIdeaLevel(GfIdea InIdea) const
{
	GfDataObjAcc DriverDataAcc(IsBlade() ? BuddyObjHandle : ObjHandle);

	if (DriverDataAcc.GetType() == GfObjType_Driver)
	{
		return GfDataIdea::GetLevel(GfDataDriver::GetIdeagramData(DriverDataAcc.GetId()), InIdea);
	}

	return 0;
}

btl::ArtsPaletteData& btl::PlayerParameter::GetArtsPalette(uint32 InIndex)
{
	if (InIndex == NO_INDEX)
	{
		if (IsBlade())
		{
			InIndex = 0;
		}
		else
		{
			InIndex = GfDataObjAcc(ObjHandle).GetCurrentBladeSlot();
		}
	}

	return ArtsPalettes[InIndex];
}

uint32 btl::PlayerParameter::GetArtsPaletteCount()
{
	return ArtsPaletteCount;
}

void btl::PlayerParameter::StartMindEye()
{
	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return;
	}

	bMindEye = true;
	MindEyeRestRemaining = btl::BalanceAccess::GetMindEyeRestDuration();
}

void btl::PlayerParameter::EndMindEye(bool bInBlow)
{
	if (not bMindEye)
	{
		return;
	}

	MindEyeRestRemaining = 0.0;
	bMindEye = false;

	GetCharacter()->NotifyMindEyeEnd(bInBlow);
}

float btl::PlayerParameter::GetMindEyeArtsSpeedRate() const
{
	if (IsDriver())
	{
		if (bMindEye)
		{
			return btl::BalanceAccess::GetMindEyeArtsSpeedRate();
		}
	}

	return 1.0f;
}

float btl::PlayerParameter::GetMindEyeMoveSpeedRate() const
{
	if (IsForward())
	{
		if (bMindEye)
		{
			return btl::BalanceAccess::GetMindEyeMoveSpeedRate();
		}
	}
	else if (btl::Character* ForwardCharacter = GetBuddyCharacter())
	{
		return ForwardCharacter->GetParameter()->GetMindEyeMoveSpeedRate();
	}

	return 1.0f;
}

float btl::PlayerParameter::GetMindEyeAttackRate() const
{
	if (IsForward())
	{
		if (bMindEye)
		{
			return btl::BalanceAccess::GetMindEyeAttackRate();
		}
	}
	else if (btl::Character* ForwardCharacter = GetBuddyCharacter())
	{
		return ForwardCharacter->GetParameter()->GetMindEyeAttackRate();
	}

	return 1.0f;
}

float btl::PlayerParameter::GetMindEyeHateRate() const
{
	if (IsForward())
	{
		if (bMindEye)
		{
			return btl::BalanceAccess::GetMindEyeHateRate();
		}
	}
	else if (btl::Character* ForwardCharacter = GetBuddyCharacter())
	{
		return ForwardCharacter->GetParameter()->GetMindEyeHateRate();
	}

	return 1.0f;
}

float btl::PlayerParameter::GetMindEyeRestRate() const
{
	if (MindEyeRestRemaining > 0.0f)
	{
		return MindEyeRestRemaining / btl::BalanceAccess::GetMindEyeRestDuration();
	}

	return 0.0f;
}

bool btl::PlayerParameter::IsMindEye() const
{
	if (IsForward())
	{
		return bMindEye;
	}
	else if (btl::Character* ForwardCharacter = GetBuddyCharacter())
	{
		return ForwardCharacter->GetParameter()->IsMindEye();
	}

	return false;
}

void btl::PlayerParameter::SetHanaBusterRebootTimer()
{
	HanaBusterRebootRemaining = ml::FrameToTime(btl::BalanceAccess::GetHanaBusterRebootDuration());
}

void btl::PlayerParameter::ResetHanaBusterRebootTimer()
{
	HanaBusterRebootRemaining = 0.0f;
}

bool btl::PlayerParameter::IsHanaBusterRebootEnd() const
{
	return HanaBusterRebootRemaining <= 0.0f;
}

bool btl::PlayerParameter::IsPlayerParameter() const
{
	return true;
}

bool btl::PlayerParameter::IsApplyMapRev() const
{
	return bApplyMapRev;
}

uint32 btl::PlayerParameter::GetBladeChangePersonality() const
{
	return BladeChangePersonality;
}

uint32 btl::PlayerParameter::CalcDamageArmor(uint32 InDamage)
{
	SetupPouchDamageArmor();

	if (InDamage == 0)
	{
		return 0;
	}

	if (PouchDamageArmor > 0)
	{
		if (PouchDamageArmor > InDamage)
		{
			PouchDamageArmor -= InDamage;

			return 0;
		}
		else
		{
			InDamage -= PouchDamageArmor;

			PouchDamageArmor = 0;
		}
	}

	return CharacterParameter::CalcDamageArmor(InDamage);
}

void btl::PlayerParameter::CheckChangeArtsPalette()
{
	if (IsActive() and not IsBattle() and not btl::BattleGlobal::IsBattle())
	{
		InitializeArtsPalettes();
	}
}

void btl::PlayerParameter::SetupPouchDamageArmor()
{
	if (PouchDamageArmor == UINT32_MAX)
	{
		float PouchDamageArmorRate = btl::DataManager::GetPouchBuffParam(btl::PouchBuffType_DamageArmor, GroupIndex);

		PouchDamageArmor = 0;

		if (PouchDamageArmorRate > 0.0f)
		{
			uint32 MaxHp = GfGameUtil::GetMaxHp(ObjHandle);
			btl::EnhanceEffect EnhanceEffect;

			if (GetAdditionalEnhanceEffect(EnhanceEffect, btl::EnhanceType_MaxHPUp))
			{
				MaxHp += mm::Math::Trunc(EnhanceEffect.Rate);
			}

			PouchDamageArmor = mm::Math::Trunc(mm::Math::FNext(PouchDamageArmorRate / 100.0f * MaxHp));
		}
	}
}
