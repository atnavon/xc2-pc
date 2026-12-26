#include "GfMenuReference.h"

#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataObjAcc.h"
#include "GfGameParty.h"
#include "GfMenuObjArtsPalette.h"
#include "GfMenuObjBladeChange.h"
#include "GfMenuObjOCG.h"
#include "GfMenuObjUtil.h"

void GfMenuReference::SetWorldMap(uint32 InMapId)
{
	This->ReferenceWorldMapId = InMapId;
}

uint32 GfMenuReference::GetWorldMap()
{
	return This->ReferenceWorldMapId;
}

void GfMenuReference::SetDriver(uint32 InIndex, uint32 InDriverId)
{
	This->DriverIds[InIndex] = InDriverId;
}

uint32 GfMenuReference::GetDriver(uint32 InIndex)
{
	return This->DriverIds[InIndex];
}

void GfMenuReference::SetDriverVirtualLevel(uint32 InLevel)
{
	This->DriverVirtualLevel = InLevel;
}

uint32 GfMenuReference::GetDriverVirtualLevel()
{
	return This->DriverVirtualLevel;
}

void GfMenuReference::SetDriverVirtualBlade(uint32 InBladeId)
{
	This->DriverVirtualBladeId = InBladeId;
}

uint32 GfMenuReference::GetDriverVirtualBlade()
{
	return This->DriverVirtualBladeId;
}

void GfMenuReference::SetDriverVirtualBladeSlot(uint32 InBladeSlot)
{
	This->DriverVirtualBladeSlot = InBladeSlot;
}

uint32 GfMenuReference::GetDriverVirtualBladeSlot()
{
	return This->DriverVirtualBladeSlot;
}

void GfMenuReference::SetDriverVirtualAccessoryItem(uint32 InItemId)
{
	This->DriverVirtualAccessoryItemId = InItemId;
}

uint32 GfMenuReference::GetDriverVirtualAccessoryItem()
{
	return This->DriverVirtualAccessoryItemId;
}

void GfMenuReference::SetDriverVirtualAccessorySlot(uint32 InSlot)
{
	This->DriverVirtualAccessorySlot = InSlot;
}

uint32 GfMenuReference::GetDriverVirtualAccessorySlot()
{
	return This->DriverVirtualAccessorySlot;
}

void GfMenuReference::SetDriverVirtualIdeaLevelAdd(uint32 InIndex, uint32 InLevel)
{
	This->DriverVirtualIdeaLevelAdd[InIndex] = InLevel;
}

uint32 GfMenuReference::GetDriverVirtualIdeaLevelAdd(uint32 InIndex)
{
	return This->DriverVirtualIdeaLevelAdd[InIndex];
}

void GfMenuReference::ResetDriverVirtual()
{
	This->DriverVirtualLevel = 0;
	This->DriverVirtualBladeId = 0;
	This->DriverVirtualBladeSlot = 0;
	This->DriverVirtualAccessoryItemId = 0;
	This->DriverVirtualAccessorySlot = 0;

	This->DriverVirtualIdeaLevelAdd.Clear();
}

void GfMenuReference::SetBladeVirtualWeaponChipItem(uint32 InItemId)
{
	This->BladeVirtualWeaponChipItemId = InItemId;
}

uint32 GfMenuReference::GetBladeVirtualWeaponChipItem()
{
	return This->BladeVirtualWeaponChipItemId;
}

void GfMenuReference::SetBladeVirtualOrbItem(uint32 InItemId)
{
	This->BladeVirtualOrbItemId = InItemId;
}

uint32 GfMenuReference::GetBladeVirtualOrbItem()
{
	return This->BladeVirtualOrbItemId;
}

void GfMenuReference::SetBladeVirtualOrbSlot(uint32 InSlot)
{
	This->BladeVirtualOrbSlot = InSlot;
}

uint32 GfMenuReference::GetBladeVirtualOrbSlot()
{
	return This->BladeVirtualOrbSlot;
}

void GfMenuReference::ResetBladeVirtual()
{
	This->BladeVirtualWeaponChipItemId = 0;
	This->BladeVirtualOrbItemId = 0;
	This->BladeVirtualOrbSlot = 0;
}

void GfMenuReference::ResetReferenceParam()
{
	This->DriverIds.Clear();
	This->BladeIds.Clear();
	This->TeamId = 0;
	This->ZoneId = 0;
	This->MissionId = 0;
	This->ShopId = 0;
	This->ReferenceWorldMapId = 0;
	This->BattleChallengeDifficulty = GfGameDifficulty_Normal;
	This->ItemType = GfItemType_None;

	ResetDriverVirtual();
	ResetBladeVirtual();
}

void GfMenuReference::SetBlade(uint32 InIndex, uint32 InBladeId)
{
	This->BladeIds[InIndex] = InBladeId;
}

uint32 GfMenuReference::GetBlade(uint32 InIndex)
{
	return This->BladeIds[InIndex];
}

void GfMenuReference::SetItemType(GfItemType InType)
{
	This->ItemType = InType;
}

GfItemType GfMenuReference::GetItemType()
{
	return This->ItemType;
}

void GfMenuReference::SetTeamId(uint32 InTeamId)
{
	This->TeamId = InTeamId;
}

uint32 GfMenuReference::GetTeamId()
{
	return This->TeamId;
}

void GfMenuReference::SetMissionId(uint32 InMissionId)
{
	This->MissionId = InMissionId;
}

uint32 GfMenuReference::GetMissionId()
{
	return This->MissionId;
}

void GfMenuReference::SetShop(uint32 InShopId)
{
	This->ShopId = InShopId;
}

uint32 GfMenuReference::GetShop()
{
	return This->ShopId;
}

void GfMenuReference::SetZone(uint32 InZoneId)
{
	This->ZoneId = InZoneId;
}

uint32 GfMenuReference::GetZone()
{
	return This->ZoneId;
}

void GfMenuReference::SetNumber(uint32 InIndex, int32 InValue)
{
	This->Number[InIndex] = InValue;
}

int32 GfMenuReference::GetNumber(uint32 InIndex)
{
	return This->Number[InIndex];
}

void GfMenuReference::SetNumberMin(uint32 InIndex, int32 InMin)
{
	This->NumberMin[InIndex] = InMin;
}

int32 GfMenuReference::GetNumberMin(uint32 InIndex)
{
	return This->NumberMin[InIndex];
}

void GfMenuReference::SetNumberMax(uint32 InIndex, int32 InMax)
{
	This->NumberMax[InIndex] = InMax;
}

int32 GfMenuReference::GetNumberMax(uint32 InIndex)
{
	return This->NumberMax[InIndex];
}

void GfMenuReference::SetString(uint32 InIndex, const ui::Str& InString)
{
	This->String[InIndex] = InString;
}

const ui::Str& GfMenuReference::GetString(uint32 InIndex)
{
	return This->String[InIndex];
}

void GfMenuReference::SetAutoBattleMode(bool bInEnable)
{
	if (This->bAutoBattleMode != bInEnable)
	{
		GfMenuObjBladeChange::RefreshBattleMode();

		This->bAutoBattleMode = bInEnable;
	}
}

bool GfMenuReference::IsAutoBattleMode()
{
	return This->bAutoBattleMode;
}

void GfMenuReference::SetArtsPaletteInfo(uint32 InIndex, const GfMenuArtsSlotInfo& InInfo)
{
	if (InIndex < This->ArtsPalette.GetSize())
	{
		uint32 PrevId = This->ArtsPalette[InIndex].SlotInfo.Id;

		This->ArtsPalette[InIndex].SlotInfo = InInfo;

		if (InInfo.Id != PrevId)
		{
			GfDataObjAcc DriverDataAcc(GfGameParty::GetLeader());
			uint32 ArtsLevel = GfDataDriver::GetArtsLevel(DriverDataAcc.GetId(), InInfo.Id);

			if (GfMenuObjUtil::GetArtsIconInfo(InInfo.Id, ArtsLevel, This->ArtsPalette[InIndex].IconInfo))
			{
				if (uint32 BladeId = DriverDataAcc.GetBladeId())
				{
					This->ArtsPalette[InIndex].Attribute = GfDataBlade::GetAttribute(BladeId);
				}
				else
				{
					This->ArtsPalette[InIndex].Attribute = GfAttribute_None;
				}
			}
			else
			{
				This->ArtsPalette[InIndex].IconInfo = GfMenuArtsIconInfo();
			}
		}
	}
}

void GfMenuReference::SetArtsPaletteEnable(uint32 InIndex, bool bInEnable, GfMenuArtsPaletteDisableFlags InDisableFlags)
{
	if (InIndex < This->ArtsPalette.GetSize())
	{
		This->ArtsPalette[InIndex].bEnable = bInEnable;
		This->ArtsPalette[InIndex].DisableFlags = InDisableFlags;
	}
}

const GfMenuArtsSlotInfo& GfMenuReference::GetArtsPaletteSlotInfo(uint32 InIndex)
{
	if (InIndex < This->ArtsPalette.GetSize())
	{
		return This->ArtsPalette[InIndex].SlotInfo;
	}

	static GfMenuArtsSlotInfo DummyInfo;

	return DummyInfo;
}

const GfMenuArtsIconInfo& GfMenuReference::GetArtsPaletteIconInfo(uint32 InIndex)
{
	if (InIndex < This->ArtsPalette.GetSize())
	{
		return This->ArtsPalette[InIndex].IconInfo;
	}

	static GfMenuArtsIconInfo DummyInfo;

	return DummyInfo;
}

GfAttribute GfMenuReference::GetArtsPaletteAttribute(uint32 InIndex)
{
	if (InIndex < This->ArtsPalette.GetSize())
	{
		return This->ArtsPalette[InIndex].Attribute;
	}

	return GfAttribute_None;
}

bool GfMenuReference::IsArtsPaletteEnable(uint32 InIndex)
{
	if (InIndex < This->ArtsPalette.GetSize())
	{
		return This->ArtsPalette[InIndex].bEnable;
	}

	return false;
}

GfMenuArtsPaletteDisableFlags GfMenuReference::GetArtsPaletteDisableFlags(uint32 InIndex)
{
	if (InIndex < This->ArtsPalette.GetSize())
	{
		return This->ArtsPalette[InIndex].DisableFlags;
	}

	return GfMenuArtsPaletteDisableFlag_None;
}

void GfMenuReference::SetShiftPaletteInfo(uint32 InIndex, bool bInDisp, bool bInEnable, bool bInPush)
{
	if (bInEnable and bInPush and not This->ShiftPalette[InIndex].bPush)
	{
		GfMenuObjArtsPalette::PushReverse(InIndex);
	}

	This->ShiftPalette[InIndex].bDisp = bInDisp;
	This->ShiftPalette[InIndex].bEnable = bInEnable;
	This->ShiftPalette[InIndex].bPush = bInPush;
}

bool GfMenuReference::IsShiftPaletteDisp(uint32 InIndex)
{
	return This->ShiftPalette[InIndex].bDisp;
}

bool GfMenuReference::IsShiftPaletteEnable(uint32 InIndex)
{
	return This->ShiftPalette[InIndex].bEnable;
}

void GfMenuReference::SetArsPaletteShift(bool bInEnable)
{
	if (This->bShiftPalette != bInEnable)
	{
		GfMenuObjArtsPalette::Reverse(bInEnable);

		This->bShiftPalette = bInEnable;
	}
}

bool GfMenuReference::IsArtsPaletteShift()
{
	return This->bShiftPalette;
}

void GfMenuReference::SetElementalComboRouteId(uint32 InIndex, uint32 InElementalComboId)
{
	This->ElementalComboRouteIds[InIndex] = InElementalComboId;
}

uint32 GfMenuReference::GetElementalComboRouteId(uint32 InIndex)
{
	return This->ElementalComboRouteIds[InIndex];
}

uint32 GfMenuReference::GetElementalComboRouteIndex(uint32 InElementalComboId)
{
	for (uint32 i = 0; i < GF_ELEMENTAL_COMBO_ROUTE_MAX; ++i)
	{
		if (This->ElementalComboRouteIds[i] == InElementalComboId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

void GfMenuReference::SetWeaponJustRange(bool bInEnable)
{
	This->bWeaponJustRange = bInEnable;
}

bool GfMenuReference::IsWeaponJustRange()
{
	return This->bWeaponJustRange;
}

void GfMenuReference::SetChainAttackActionPartyIndex(uint32 InIndex)
{
	This->ChainAttackActionPartyIndex = InIndex;
}

uint32 GfMenuReference::GetChainAttackActionPartyIndex()
{
	return This->ChainAttackActionPartyIndex;
}

void GfMenuReference::SetChainAttackDamageRate(float InRate)
{
	This->ChainAttackDamageRate = InRate;
}

float GfMenuReference::GetChainAttackDamageRate()
{
	return This->ChainAttackDamageRate;
}

void GfMenuReference::SetChainAttackTotalDamage(uint32 InDamage)
{
	This->ChainAttackTotalDamage = InDamage;
}

uint32 GfMenuReference::GetChainAttackTotalDamage()
{
	return This->ChainAttackTotalDamage;
}

void GfMenuReference::SetChainAttackBurstCount(uint32 InCount)
{
	This->ChainAttackBurstCount = InCount;
}

uint32 GfMenuReference::GetChainAttackBurstCount()
{
	return This->ChainAttackBurstCount;
}

void GfMenuReference::SetChainAttackOverkillBonus(uint32 InBonus)
{
	This->ChainAttackOverkillBonus = InBonus;
}

uint32 GfMenuReference::GetChainAttackOverkillBonus()
{
	return This->ChainAttackOverkillBonus;
}

void GfMenuReference::SetAwakeningRemainingTimeRatio(float InRatio)
{
	This->AwakeningRemainingTimeRatio = InRatio;
}

float GfMenuReference::GetAwakeningRemainingTimeRatio()
{
	return This->AwakeningRemainingTimeRatio;
}

void GfMenuReference::SetHomuraModeInBattle(GfHomuraMode InMode)
{
	This->HomuraModeInBattle = InMode;
}

GfHomuraMode GfMenuReference::GetHomuraModeInBattle()
{
	return This->HomuraModeInBattle;
}

void GfMenuReference::SetElementalEffectType(btl::ElementalEffectType InElementalEffectType)
{
	This->ElementalEffectType = InElementalEffectType;
}

btl::ElementalEffectType GfMenuReference::GetElementalEffectType()
{
	return This->ElementalEffectType;
}

void GfMenuReference::SetElementalEffectRemainingTimeRatio(float InRatio)
{
	This->ElementalEffectRemainingTimeRatio = InRatio;
}

float GfMenuReference::GetElementalEffectRemainingTimeRatio()
{
	return This->ElementalEffectRemainingTimeRatio;
}

void GfMenuReference::SetVisionTimeRatio(float InRatio)
{
	This->VisionTimeRatio = mm::Math::Sat(InRatio);
}

float GfMenuReference::GetVisionTimeRatio()
{
	return This->VisionTimeRatio;
}

void GfMenuReference::OpenOCG()
{
	GfMenuObjOCG::OpenGear();
}

void GfMenuReference::CloseOCG()
{
	GfMenuObjOCG::CloseGear();
}

void GfMenuReference::StartOCGResult(GfMenuCallContext* InCallContext, uint32 InPlayerDamage, uint32 InPartyDamage)
{
	GfMenuObjOCG::OpenResult(InCallContext, InPlayerDamage, InPartyDamage);
}

void GfMenuReference::SetOCGCount(uint32 InCount)
{
	This->OCGCount = mm::Math::Min(InCount, btl::OCG_COUNT_MAX);
}

void GfMenuReference::SetOCGDamageBonus(uint32 InBonus)
{
	This->OCGDamageBonus = mm::Math::Min(InBonus, btl::OCG_BONUS_MAX);
}

void GfMenuReference::SetOCGRecastBonus(uint32 InBonus)
{
	This->OCGRecastBonus = mm::Math::Min(InBonus, btl::OCG_BONUS_MAX);
}

void GfMenuReference::SetOCGResistBonus(uint32 InBonus)
{
	This->OCGResistBonus = mm::Math::Min(InBonus, btl::OCG_BONUS_MAX);
}

void GfMenuReference::SetOCGTimeRatio(float InRate)
{
	float PrevTimeRatio = This->OCGTimeRatio;

	This->OCGTimeRatio = mm::Math::Min(InRate, 1.0f);

	if (This->OCGTimeRatio > PrevTimeRatio)
	{
		GfMenuObjOCG::NoticeExtend();
	}
}

uint32 GfMenuReference::GetOCGCount()
{
	return This->OCGCount;
}

uint32 GfMenuReference::GetOCGDamageBonus()
{
	return This->OCGDamageBonus;
}

uint32 GfMenuReference::GetOCGRecastBonus()
{
	return This->OCGRecastBonus;
}

uint32 GfMenuReference::GetOCGResistBonus()
{
	return This->OCGResistBonus;
}

float GfMenuReference::GetOCGTimeRatio()
{
	return This->OCGTimeRatio;
}

void GfMenuReference::SetBattleTime(float InTime)
{
	This->BattleTime = InTime;
}

float GfMenuReference::GetBattleTime()
{
	return This->BattleTime;
}

void GfMenuReference::SetBattleChallengeDifficulty(GfGameDifficulty InDifficulty)
{
	This->BattleChallengeDifficulty = InDifficulty;
}

GfGameDifficulty GfMenuReference::GetBattleChallengeDifficulty()
{
	return This->BattleChallengeDifficulty;
}

GfMenuReference::GfMenuReference()
{
	for (uint32 i = 0; i < NumberMax.GetSize(); ++i)
	{
		NumberMax[i] = 9999;
	}
}

GfMenuReference::~GfMenuReference()
{
}
