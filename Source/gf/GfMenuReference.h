#pragma once

#include "gf.h"

#include "GfItemCommon.h"
#include "GfSingleton.h"

#include "mm/InlineArray.h"

#include "ui/Str.h"

MM_NAMESPACE(gf)

enum GfHomuraMode : uint8
{
	GfHomuraMode_Homura,
	GfHomuraMode_Hikari,
	GfHomuraMode_Pneuma,
};

struct GfMenuArtsSlotInfo
{
	uint16 Id = 0;
	float RecastRate = 0.0f;
};

struct GfMenuArtsIconInfo
{
	uint32 Type = 0;
	uint32 Enhance = 0;
	uint32 Reaction = 0;
	GfArtsRange Range = GfArtsRange_OneTarget;
};

enum GfMenuArtsPaletteDisableFlags : uint8
{
	GfMenuArtsPaletteDisableFlag_None = 0x0,
	GfMenuArtsPaletteDisableFlag_OutOfRange = 0x1,
	GfMenuArtsPaletteDisableFlag_PartyArtsBusy = 0x2,
	GfMenuArtsPaletteDisableFlag_Reaction = 0x4,
};

struct GfMenuArtsPalette
{
	GfMenuArtsSlotInfo SlotInfo;
	GfMenuArtsIconInfo IconInfo;
	GfAttribute Attribute = GfAttribute_None;
	bool bEnable = false;
	GfMenuArtsPaletteDisableFlags DisableFlags = GfMenuArtsPaletteDisableFlag_None;
};

struct GfMenuShiftPalette
{
	bool bDisp = false;
	bool bEnable = false;
	bool bPush = false;
};

class GfMenuReference : public GfSingleton<GfMenuReference>
{
public:
	static void SetWorldMap(uint32 InMapId);
	static uint32 GetWorldMap();
	static void SetDriver(uint32 InIndex, uint32 InDriverId);
	static uint32 GetDriver(uint32 InIndex);
	static void SetDriverVirtualLevel(uint32 InLevel);
	static uint32 GetDriverVirtualLevel();
	static void SetDriverVirtualBlade(uint32 InBladeId);
	static uint32 GetDriverVirtualBlade();
	static void SetDriverVirtualBladeSlot(uint32 InBladeSlot);
	static uint32 GetDriverVirtualBladeSlot();
	static void SetDriverVirtualAccessoryItem(uint32 InItemId);
	static uint32 GetDriverVirtualAccessoryItem();
	static void SetDriverVirtualAccessorySlot(uint32 InSlot);
	static uint32 GetDriverVirtualAccessorySlot();
	static void SetDriverVirtualIdeaLevelAdd(uint32 InIndex, uint32 InLevel);
	static uint32 GetDriverVirtualIdeaLevelAdd(uint32 InIndex);
	static void ResetDriverVirtual();
	static void SetBladeVirtualWeaponChipItem(uint32 InItemId);
	static uint32 GetBladeVirtualWeaponChipItem();
	static void SetBladeVirtualOrbItem(uint32 InItemId);
	static uint32 GetBladeVirtualOrbItem();
	static void SetBladeVirtualOrbSlot(uint32 InSlot);
	static uint32 GetBladeVirtualOrbSlot();
	static void ResetBladeVirtual();
	static void ResetReferenceParam();
	static void SetBlade(uint32 InIndex, uint32 InBladeId);
	static uint32 GetBlade(uint32 InIndex);
	static void SetItemType(GfItemType InType);
	static GfItemType GetItemType();
	static void SetTeamId(uint32 InTeamId);
	static uint32 GetTeamId();
	static void SetMissionId(uint32 InMissionId);
	static uint32 GetMissionId();
	static void SetShop(uint32 InShopId);
	static uint32 GetShop();
	static void SetZone(uint32 InZoneId);
	static uint32 GetZone();
	static void SetNumber(uint32 InIndex, int32 InValue);
	static int32 GetNumber(uint32 InIndex);
	static void SetNumberMin(uint32 InIndex, int32 InMin);
	static int32 GetNumberMin(uint32 InIndex);
	static void SetNumberMax(uint32 InIndex, int32 InMax);
	static int32 GetNumberMax(uint32 InIndex);
	static void SetString(uint32 InIndex, const ui::Str& InString);
	static const ui::Str& GetString(uint32 InIndex);
	static void SetAutoBattleMode(bool bInEnable);
	static bool IsAutoBattleMode();
	static void SetArtsPaletteInfo(uint32 InIndex, const GfMenuArtsSlotInfo& InInfo);
	static void SetArtsPaletteEnable(uint32 InIndex, bool bInEnable, GfMenuArtsPaletteDisableFlags InDisableFlags);
	static const GfMenuArtsSlotInfo& GetArtsPaletteSlotInfo(uint32 InIndex);
	static const GfMenuArtsIconInfo& GetArtsPaletteIconInfo(uint32 InIndex);
	static GfAttribute GetArtsPaletteAttribute(uint32 InIndex);
	static bool IsArtsPaletteEnable(uint32 InIndex);
	static GfMenuArtsPaletteDisableFlags GetArtsPaletteDisableFlags(uint32 InIndex);
	static void SetShiftPaletteInfo(uint32 InIndex, bool bInDisp, bool bInEnable, bool bInPush);
	static bool IsShiftPaletteDisp(uint32 InIndex);
	static bool IsShiftPaletteEnable(uint32 InIndex);
	static void SetArsPaletteShift(bool bInEnable);
	static bool IsArtsPaletteShift();
	static void SetElementalComboRouteId(uint32 InIndex, uint32 InElementalComboId);
	static uint32 GetElementalComboRouteId(uint32 InIndex);
	static uint32 GetElementalComboRouteIndex(uint32 InElementalComboId);
	static void SetWeaponJustRange(bool bInEnable);
	static bool IsWeaponJustRange();
	static void SetChainAttackActionPartyIndex(uint32 InIndex);
	static uint32 GetChainAttackActionPartyIndex();
	static void SetChainAttackDamageRate(float InRate);
	static float GetChainAttackDamageRate();
	static void SetChainAttackTotalDamage(uint32 InDamage);
	static uint32 GetChainAttackTotalDamage();
	static void SetChainAttackBurstCount(uint32 InCount);
	static uint32 GetChainAttackBurstCount();
	static void SetChainAttackOverkillBonus(uint32 InBonus);
	static uint32 GetChainAttackOverkillBonus();
	static void SetAwakeningRemainingTimeRatio(float InRatio);
	static float GetAwakeningRemainingTimeRatio();
	static void SetHomuraModeInBattle(GfHomuraMode InMode);
	static GfHomuraMode GetHomuraModeInBattle();
	static void SetElementalEffectType(btl::ElementalEffectType InElementalEffectType);
	static btl::ElementalEffectType GetElementalEffectType();
	static void SetElementalEffectRemainingTimeRatio(float InRatio);
	static float GetElementalEffectRemainingTimeRatio();
	static void SetVisionTimeRatio(float InRatio);
	static float GetVisionTimeRatio();
	static void OpenOCG();
	static void CloseOCG();
	static void StartOCGResult(GfMenuCallContext* InCallContext, uint32 InPlayerDamage, uint32 InPartyDamage);
	static void SetOCGCount(uint32 InCount);
	static void SetOCGDamageBonus(uint32 InBonus);
	static void SetOCGRecastBonus(uint32 InBonus);
	static void SetOCGResistBonus(uint32 InBonus);
	static void SetOCGTimeRatio(float InRate);
	static uint32 GetOCGCount();
	static uint32 GetOCGDamageBonus();
	static uint32 GetOCGRecastBonus();
	static uint32 GetOCGResistBonus();
	static float GetOCGTimeRatio();
	static void SetBattleTime(float InTime);
	static float GetBattleTime();
	static void SetBattleChallengeDifficulty(GfGameDifficulty InDifficulty);
	static GfGameDifficulty GetBattleChallengeDifficulty();

	GfMenuReference();
	virtual ~GfMenuReference() override;

private:
	uint32 ReferenceWorldMapId = 0;
	mm::InlineArray<uint32, 8> DriverIds;
	uint32 DriverVirtualLevel = 0;
	uint32 DriverVirtualBladeId = 0;
	uint32 DriverVirtualBladeSlot = 0;
	uint32 DriverVirtualAccessoryItemId = 0;
	uint32 DriverVirtualAccessorySlot = 0;
	mm::InlineArray<uint32, GfIdea_COUNT> DriverVirtualIdeaLevelAdd;
	uint32 BladeVirtualWeaponChipItemId = 0;
	uint32 BladeVirtualOrbItemId = 0;
	uint32 BladeVirtualOrbSlot = 0;
	mm::InlineArray<uint32, 8> BladeIds;
	GfItemType ItemType = GfItemType_None;
	uint32 TeamId = 0;
	uint32 MissionId = 0;
	uint32 ShopId = 0;
	uint32 ZoneId = 0;
	mm::InlineArray<int32, 8> Number;
	mm::InlineArray<int32, 8> NumberMin;
	mm::InlineArray<int32, 8> NumberMax;
	float VisionTimeRatio = 0.0f;
	mm::InlineArray<ui::Str, 8> String;
	mm::InlineArray<GfMenuArtsPalette, GF_DRIVER_ARTS_MAX> ArtsPalette;
	mm::InlineArray<GfMenuShiftPalette, 4> ShiftPalette;
	mm::InlineArray<uint8, GF_ELEMENTAL_COMBO_ROUTE_MAX> ElementalComboRouteIds;
	bool bAutoBattleMode = false;
	bool bShiftPalette = false;
	bool bWeaponJustRange = false;
	uint32 ChainAttackActionPartyIndex = NO_INDEX;
	float ChainAttackDamageRate = 0.0f;
	uint32 ChainAttackTotalDamage = 0;
	uint32 ChainAttackBurstCount = 0;
	uint32 ChainAttackOverkillBonus = 0;
	float AwakeningRemainingTimeRatio = 0.0f;
	GfHomuraMode HomuraModeInBattle = GfHomuraMode_Homura;
	btl::ElementalEffectType ElementalEffectType = btl::ElementalEffectType_None;
	float ElementalEffectRemainingTimeRatio = 0.0f;
	uint16 OCGCount = 0;
	uint16 OCGDamageBonus = 0;
	uint16 OCGRecastBonus = 0;
	uint16 OCGResistBonus = 0;
	float OCGTimeRatio = 0;
	float BattleTime = 0.0f;
	GfGameDifficulty BattleChallengeDifficulty = GfGameDifficulty_INVALID;
};

MM_NAMESPACE_END()
