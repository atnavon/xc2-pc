#pragma once

#include "gf.h"

#include "ui/Control.h"
#include "ui/ControlCursorSelect.h"
#include "ui/ObjPluginDock.h"

MM_NAMESPACE(gf)

struct GfMercenariesMissionConditionInfo;

struct GfMenuParams
{
	float FadeTimeHUD;
	float FadeTimeFS;
	float ArtsPaletteDisableScale;
	float BackgroundMoveTime;
	float CharacterSelectScale;
	float FullscreenWaitTime;
	float ChainAttackStartTime;
};

struct GfMenuCursorControlParams
{
	ui::ObjHandle ParentHandle;
	ui::ObjHandle CursorHandle;
	ui::NameList ObjNameList = nullptr;
	const ui::Name* ObjNames = nullptr;
	uint32 ObjNameCount = 0;
	ui::ControlCursorSelectParams CursorParams;
};

enum GfMenuSeId : uint32
{
	GfMenuSeId_Confirm = 1,
	GfMenuSeId_Cancel = 2,
	GfMenuSeId_OpenMenu = 3,
	GfMenuSeId_CloseMenu = 4,
	GfMenuSeId_Tab = 5,
	GfMenuSeId_Cursor = 6,
	GfMenuSeId_Error = 7,
	GfMenuSeId_Save = 8,
	GfMenuSeId_Dialog = 9,
	GfMenuSeId_GetItem = 10,
	GfMenuSeId_Sort = 11,
	GfMenuSeId_SubMenuOpen = 12,
	GfMenuSeId_SubMenuMove = 13,
	GfMenuSeId_SubMenuClose = 14,
	GfMenuSeId_SkillLearn = 15,
	GfMenuSeId_FieldSkill = 16,
	GfMenuSeId_EquipAccessory = 17,
	GfMenuSeId_EquipWeapon = 18,
	GfMenuSeId_EquipHanaParts = 19,
	GfMenuSeId_MakeHanaParts = 20,
	GfMenuSeId_CrystalHanaParts = 21,
	GfMenuSeId_SkipTime = 22,
	GfMenuSeId_SkipTravel = 23,
	GfMenuSeId_BuySell = 24,
	GfMenuSeId_ChangeAmount = 25,
	GfMenuSeId_OrbCreate = 26,
	GfMenuSeId_Access = 27,
	GfMenuSeId_Target = 28,
	GfMenuSeId_Popup = 29,
	GfMenuSeId_QuestLogOpenClose = 30,
	GfMenuSeId_QuestLogNext = 31,
	GfMenuSeId_EnemyScout = 33,
	GfMenuSeId_ArtsReady = 34,
	GfMenuSeId_ArtsExec = 35,
	GfMenuSeId_ArtsExecFail = 36,
	GfMenuSeId_PartyGaugeSegmentFull = 37,
	GfMenuSeId_PartyGaugeFull = 38,
	GfMenuSeId_BladeArtsReady = 39,
	GfMenuSeId_BladeArtsExec = 40,
	GfMenuSeId_ElementalComboOpen = 41,
	GfMenuSeId_ElementalComboExec = 42,
	GfMenuSeId_ElementalComboClose = 43,
	GfMenuSeId_BladeChangeReady = 44,
	GfMenuSeId_BladeChangeExec = 45,
	GfMenuSeId_PartySwitch = 46,
	GfMenuSeId_ElementalCombo = 47,
	GfMenuSeId_ButtonChallengeStart = 48,
	GfMenuSeId_ButtonChallengeHit = 49,
	GfMenuSeId_ButtonChallengeMiss = 50,
	GfMenuSeId_ChainAttackStart = 51,
	GfMenuSeId_ChainAttackChangeCharacter = 52,
	GfMenuSeId_UniteCombo = 54,
	GfMenuSeId_ZoomIn = 55,
	GfMenuSeId_ZoomOut = 56,
	GfMenuSeId_PouchIn = 57,
};

enum GfMenuBgmId : uint32
{
	GfMenuBgmId_None = 0,
	GfMenuBgmId_JingleLandmark = 1,
	GfMenuBgmId_JingleArea = 2,
	GfMenuBgmId_JingleSecret = 3,
	GfMenuBgmId_JingleInn = 4,
	GfMenuBgmId_JingleLevelUp = 5,
	GfMenuBgmId_JingleQuestOrder = 6,
	GfMenuBgmId_JingleQuestComplete = 7,
	GfMenuBgmId_JingleTutorial = 11,
	GfMenuBgmId_JingleBladeCreateRare = 12,
	GfMenuBgmId_JingleBladeCreateCommon = 13,
	GfMenuBgmId_JingleChainAttackResult = 14,
	GfMenuBgmId_JingleSalvageResult = 15,
	GfMenuBgmId_JingleKizunaRingComplete = 16,
	GfMenuBgmId_JingleFieldSkill = 19,
	GfMenuBgmId_BladeCreate = 20,
	GfMenuBgmId_Mercenaries = 22,
};

struct GfMenuCharImageParams
{
	mm::Vec2i16 Offset;
	float Scale;
};

enum GfMenuCanDisengageBladeResult : uint8
{
	GfMenuCanDisengageBladeResult_Allowed,
	GfMenuCanDisengageBladeResult_Disallowed,
	GfMenuCanDisengageBladeResult_OtherDriverTopPosition,
	GfMenuCanDisengageBladeResult_CantMoveTopPosition,
};

class GfMenuObjUtil : public mm::NoInstance
{
public:
	static const GfMenuParams* GetMenuParams();
	static void DockPos(ui::ObjHandle InObjHandle, ui::ObjHandle InDockToObjHandle, ui::DockMode InMode, bool bInAbsolute);
	static void AddPos(ui::ObjAcc InObjAcc, int16 InX, int16 InY);
	static void Scale(ui::ObjAcc InObjAcc, float InScale);
	static ui::ObjPluginDisp* CreateFollowDispPlugin(ui::ObjHandle InObjHandle, ui::ObjHandle InFollowObjHandle);
	static ui::ObjPluginDock* CreateDockPlugin(ui::ObjHandle InObjHandle, ui::ObjHandle InTargetHandle, ui::ObjDockMode InDockMode, ui::ObjDockOffsetMode InOffsetMode = ui::ObjDockOffsetMode_Center, const mm::Vec2i16& InOffset = mm::Vec2i16::Zero, const mm::Recti16& InClampRect = mm::Recti16::Zero);
	static ui::ObjPluginFit* CreateFitPlugin(ui::ObjHandle InObjHandle, ui::ObjHandle InTargetHandle, ui::ObjFitFlags InFlags, const mm::Vec2i16& InBorder = mm::Vec2i16::Zero, const mm::Vec2i16& InSizeMin = mm::Vec2i16::Zero, const mm::Vec2i16& InSizeAdd = mm::Vec2i16::Zero, uint16 InBorderReduction = 0);
	static ui::ObjPluginSync* CreateSyncPlugin(ui::ObjHandle InObjHandle, ui::ObjHandle InTargetHandle, ui::ObjSyncFlags InFlags);
	static ui::ObjPluginScrollbar* CreateScrollbarPlugin(ui::ObjHandle InObjHandle, const ui::ListInfoBase* InList, const ui::Name& InBaseObjName, bool bInScale);
	static ui::ObjPluginNumber* CreateNumberPlugin(ui::ObjHandle InObjHandle, int32 InValue);
	static ui::ControlCursorSelect* CreateCursor(const GfMenuCursorControlParams& InParams);
	static void ChangeCursorTarget(ui::ControlCursorSelect* InCursor, ui::ObjHandle InParentHandle, ui::NameList InNameList);
	static void ChangeCursorTarget(ui::ControlCursorSelect* InCursor, ui::ObjHandle InParentHandle, const ui::Name* InObjNames, uint32 InObjNameCount);
	static void PlaceObjectsVert(ui::SelectObjList* InObjectList, const mm::Vec2i16& InPosition, uint32 InItemHeight);
	static void PlaceObjectsVert(ui::ObjHandle InRefHandle, ui::NameList InNameList, uint32 InObjCount, const mm::Vec2i16& InPosition, uint32 InItemHeight);
	static void PlaceObjectsHorz(ui::SelectObjList* InSelectObjList, const mm::Vec2i16& InPosition, uint32 InItemWidth);
	static void PlaceObjectsHorz(ui::ObjHandle InRefHandle, ui::NameList InNameList, uint32 InObjCount, const mm::Vec2i16& InPosition, uint32 InItemWidth);
	static void PlaceObjectsHorzLeft(ui::ObjHandle InRefHandle, ui::NameList InNameList, uint32 InObjCount, const mm::Vec2i16& InPosition, uint32 InItemWidth);
	static void PlaceObjectsHorzRatio(ui::ObjHandle InRefHandle, ui::ObjHandle InPlaceHandle, float InRatio, int16 InOffset);
	static mm::Col3 GetPresetColor(const char* InName);
	static fw::SoundHandle PlaySe(const char* InName);
	static fw::SoundHandle PlaySe(GfMenuSeId InId);
	static void StopSe(fw::SoundHandle InSeHandle, float InFadeTime);
	static fw::SoundHandle PlaySeConfirm();
	static fw::SoundHandle PlaySeCancel();
	static fw::SoundHandle PlaySeCursor();
	static fw::SoundHandle PlaySeError();
	static fw::SoundHandle PlaySeTab();
	static fw::SoundHandle PlaySeSort();
	static fw::SoundHandle PlaySeAction(ui::InputActionType InType);
	static fw::SoundHandle PlayBgm(GfMenuBgmId InId, bool bInPrepare, fw::SoundCategory InCategory);
	static void StopBgm(fw::SoundHandle InBgmHandle, float InFadeTime);
	static GfSoundHandle PlayJingle(GfMenuBgmId InId);
	static void PlayVibration(fw::PadVibration InVibration);
	static uint16 GetButtonIconId(ml::PadButtonBitmap InButtonBitmap);
	static uint16 GetPadSelectIconId(ui::PadSelectType InType);
	static uint16 GetPointerSelectIconId();
	static uint32 GetWeaponTypeIconIndex(uint32 InWeaponTypeId);
	static uint16 GetFaceIconId(const GfGameData& InGameData, GfObjType InObjType, uint32 InObjId);
	static uint16 GetFaceIconId(GfObjType InObjType, uint32 InObjId);
	static bool GetCharImageParams(bool bInBlade, uint32 InId, uint32 InIndex, GfMenuCharImageParams& OutParams);
	static uint32 GetMenuDriverId(uint32 InDriverId);
	static uint32 GetMenuBladeId(uint32 InBladeId);
	static bool IsInBattleChallengeMap();
	static bool CheckMenuCondition(uint32 InMenuConditionId);
	static uint32 GetBladeSlotCount();
	static uint32 GetBladeSlotCount(const GfGameData& InGameData);
	static uint32 GetBladeIdFromDriverSlot(uint32 InDriverId, uint32 InSlotIndex);
	static uint32 GetBladeIdFromPartySlot(uint32 InPartyIndex, uint32 InSlotIndex, bool bInBeforeBattle);
	static uint32 GetBladeIdFromPartyBackSlot(uint32 InPartyIndex, uint32 InSlotIndex, bool bInBeforeBattle);
	static GfObjHandle GetBladeHandleFromPartySlot(uint32 InPartyIndex, uint32 InSlotIndex, bool bInBeforeBattle);
	static uint32 GetBladeSlot(uint32 InPartyIndex, uint32 InSlotIndex, bool bInBeforeBattle);
	static uint32 GetBladeRevType(uint32 InBladeId);
	static int32 GetBladeRev(uint32 InBladeId);
	static void SetFavorite(uint32 InBladeId, bool bInEnable);
	static bool IsBladeFavorite(uint32 InBladeId);
	static bool IsBladeReleasable(uint32 InBladeId);
	static bool IsBladeSelectable(uint32 InBladeId, const GfMenuBladeList* InTeamBladeList = nullptr);
	static bool IsValidBlade(uint32 InBladeId);
	static bool IsScenarioBlade(uint32 InBladeId);
	static bool IsBladeDifferentImage(uint32 InBladeId1, uint32 InBladeId2);
	static bool IsBladeHana(uint32 InBladeId);
	static bool IsBattle(GfObjHandle InObjHandle);
	static bool IsEnemyNamed(GfObjHandle InObjHandle);
	static bool IsEnemyBoss(GfObjHandle InObjHandle);
	static bool IsVoiceSkip();
	static bool IsCustomizeEnableDriver(uint32 InDriverId);
	static bool IsCustomizeEnableBlade(uint32 InBladeId);
	static bool HasHomura(uint32 InDriverId);
	static bool IsLeaderBladeEnable();
	static bool IsBladeNoBuildWeapon(uint32 InBladeId);
	static bool IsLastBlade(uint32 InBladeId, const GfMenuBladeList* InExcludeBladeList = nullptr);
	static bool IsLastEngagedBlade(uint32 InBladeId);
	static ui::Str GetClassName(uint32 InClassId);
	static ui::Str GetClassBuffName(uint32 InClassId, uint32 InBuffIndex);
	static uint32 GetClassBuffLevel(uint32 InClassId, uint32 InBuffIndex);
	static uint32 GetClassBuffValue(uint32 InClassId, uint32 InBuffIndex);
	static GfMenuCanDisengageBladeResult CanDisengageBlade(uint32 InBladeId, uint32 InSourceDriverId, const GfBladeIdList* InExcludeBladeIds = nullptr);
	static void SetupPartyDrivers(const GfDriverIdList& InDriverIdList);
	static bool GetArtsIconInfo(uint32 InId, uint32 InLevel, GfMenuArtsIconInfo& OutIconInfo);
	static GfAttribute GetElementalComboAttribute(uint32 InElementalComboId);
	static const char* GetElementalComboAttributeColor(uint32 InElementalComboId);
	static ui::Str GetElementalComboName(uint32 InElementalComboId);
	static ui::Str GetFightComboName(btl::FightComboType InFightComboType);
	static ui::Str GetEnemyArtsName(uint32 InArtsId);
	static uint32 GetEnableDriverArts(mm::InlineArray<uint32, GF_WEAPON_TYPE_ARTS_MAX>& OutArtsIds, uint32 InDriverId, uint32 InWeaponTypeId);
	static void GetDriverBladeIds(uint32 InDriverId, GfBladeIdList& OutBladeIds, bool bInAllowDummy);
	static ui::Str GetBladeTeamName(uint32 InBladeId);
	static uint32 GetMissionConditionBladeCount(const GfMercenariesMissionConditionInfo& InCondition, const GfMenuBladeList* InBladeList);
	static bool CheckMissionCondition(uint32 InMissionId, const GfMenuBladeList* InBladeList);
};

MM_NAMESPACE_END()
