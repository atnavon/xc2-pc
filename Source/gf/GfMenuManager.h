#pragma once

#include "gf.h"

#include "GfGmkLocatorAtlas.h"
#include "GfSingleton.h"
#include "IGfEvent.h"
#include "IGfQuestEvent.h"

#include "mm/IntrusiveList.h"

#include "ui/IGameEventListener.h"
#include "ui/IUpdateCallback.h"

MM_NAMESPACE(gf)

enum GfMenuHUDState : uint8
{
	GfMenuHUDState_Party,
	GfMenuHUDState_Main,
	GfMenuHUDState_Upper,
	GfMenuHUDState_Lower,
	GfMenuHUDState_BattleChainAttack,
	GfMenuHUDState_BattleDirector,
	GfMenuHUDState_BattleFutureView,
	GfMenuHUDState_COUNT,
};

MM_ENUM_BITMAP(GfMenuHUDState, GfMenuHUDStateBitmap);

enum GfMenuBattleState : uint8
{
	GfMenuBattleState_PlayerBattle,
	GfMenuBattleState_Battle,
	GfMenuBattleState_Dead,
	GfMenuBattleState_ChainAttack,
	GfMenuBattleState_AwakeningEnable,
	GfMenuBattleState_Awakening,
	GfMenuBattleState_Sequence,
	GfMenuBattleState_Director,
	GfMenuBattleState_FutureView,
	GfMenuBattleState_COUNT,
};

MM_ENUM_BITMAP(GfMenuBattleState, GfMenuBattleStateBitmap);

class GfMenuManager : public GfSingleton<GfMenuManager>, public IGfEvent, public IGfQuestEvent, public ui::IGameEventListener, public ui::IUpdateCallback
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void SetupGame();
	static void LeaveGame();
	static void InitOptionsData(GfOptionsData& InOutOptionsData);
	static void InitLayers(uint32 InExpansionIndex);
	static void OpenFullscreen(GfMenuFullscreenType InType, bool bInFadeOut, bool bInFadeIn);
	static void CloseFullscreen(bool bInFadeOut, bool bInFadeIn);
	static void OpenMenu(uint32 InFSMenuId);
	static void OpenSave();
	static void SetMainMenuOpenSystem();
	static void SetMainMenuOpenSkipTravel();
	static void SetTheaterNoTelop(bool bInEnable);
	static bool IsLoading();
	static bool IsFading();
	static bool IsFading(uint8 InPriority);
	static mm::Col4 GetFadeColor(uint8 InPriority);
	static void SetHideAll(bool bInHide);
	static bool IsHideAll();
	static bool IsSwitchingFullscreen();
	static bool IsOpenFullscreen();
	static bool IsFieldHudInputEnable();
	static bool CanPlayerControl();
	static bool IsOpenCallContext(GfMenuCallContextType InType);
	static void OpenCommonWindow(uint32 InId);
	static void OpenCommonWindow(const GfMenuCommonTextWindowParams& InParams);
	static void OpenCommonWindowWithNamed(uint32 InId, uint32 InArrangeId);
	static void CloseCommonWindow();
	static bool IsOpenCommonWindow();
	static void OpenPreciousWindow(uint32 InItemId);
	static bool IsOpenPreciousWindow();
	static uint32 GetCommonWindowResult();
	static uint32 GetLastCommonWindowId();
	static void ResetLastCommonWindowId();
	static void OpenChapterTelop(uint32 InChapter);
	static void OpenChapterEndTelop(uint32 InChapter);
	static bool IsOpenChapterTelop();
	static void OpenZoneTelop(uint32 InTextId);
	static bool IsOpenZoneTelop();
	static void OpenOpeningTelop();
	static void CloseOpeningTelop();
	static bool IsOpenOpeningTelop();
	static void OpenNameSelect();
	static bool IsOpenNameSelect();
	static void OpenStaffroll();
	static void CloseStaffroll();
	static void OpenBattleModelView();
	static void CloseBattleModelView();
	static bool IsOpenBattleModelView();
	static void OpenNamedList();
	static bool IsOpenNamedList();
	static void OpenBattleChallengeOrder();
	static bool IsOpenBattleChallengeOrder();
	static void OpenBattleChallengeUI();
	static void CloseBattleChallengeUI();
	static bool IsOpenBattleChallengeUI();
	static void OpenBattleChallengeTutorial();
	static bool IsOpenBattleChallengeTutorial();
	static bool IsRegionJP();
	static bool IsRegionUS();
	static bool IsEnableVoiceChange();
	static bool IsEnableMinimap();
	static bool IsEnableQuestOpen();
	static bool IsEnableElmaKamuya();
	static bool IsCameraTargetLock();
	static bool IsTheaterNoTelop();
	static void SetBattleState(GfMenuBattleState InState, bool bInEnable);
	static bool IsBattleState(GfMenuBattleState InState);
	static bool IsHUDState(GfMenuHUDState InState);
	static void SetEnableQuestOpen(bool bInEnable);
	static void ApplyOptionsData(const GfOptionsData& InOptionsData);
	static void ApplyGammaCorrectValue(float InGammaCorrect);
	static float GetUpdateDeltaTime();
	static void UpdateBattleState();
	static void UpdateHUDState();
	static void UpdateElementalCombo();
	static void SetPartyStatusLock(bool bInEnable);
	static void ClearPartyStatusLock();
	static void SetMapJumpGmkLocatorAtlasParams(const GfGmkLocatorAtlasParams& InParams);
	static void AcceptAccess(GfObjHandle InObjHandle);
	static bool StartTutorial(uint32 InTutorialId);
	static uint32 GetTutorialStartId();
	static GfObjHandle GetTargetObjHandle();
	static GfObjHandle GetAccessObjHandle();

	GfMenuManager();
	virtual ~GfMenuManager() override;
	virtual void IGfEvent_PlayerControl(GfEventType InType) override;
	virtual void IGfEvent_ItemAdd(uint32 InItemId, int32 InCount) override;
	virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId) override;
	virtual void IGfEvent_CameraControl(bool bInTargetLock) override;
	virtual void IGfEvent_TargetChange(GfObjHandle InObjHandle) override;
	virtual void IGfEvent_TargetAccess(GfObjHandle InObjHandle) override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;
	virtual void IGfEvent_BattleStart() override;
	virtual void IGfEvent_BattleEnd() override;
	virtual void IGfEvent_SalvageStateChange(GfSalvageStateType InType) override;
	virtual void IGfQuestEvent_OrderQuest(GfQuestHandle InQuestHandle) override;
	virtual void IGfQuestEvent_CompleteChildQuest(GfQuestHandle InQuestHandle) override;
	virtual void IGfQuestEvent_ChangeCurrentQuest(GfQuestHandle InPrevQuestHandle, GfQuestHandle InNewQuestHandle) override;
	virtual void IGfQuestEvent_ChangeQuestState(GfQuestHandle InQuestHandle, GfQuestState InPrevState, GfQuestState InNewState) override;
	virtual void IGfQuestEvent_ChangeTaskState(const GfQuestTaskInfo& InTaskInfo) override;
	virtual void IGfQuestEvent_RefreshTaskState(GfQuestHandle InQuestHandle) override;
	virtual void IGameEventListener_ReceiveEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle) override;
	virtual void IUpdateCallback_BeginUpdate(float InElapsedTime) override;

private:
	bool bFinalizing = false;
	bool bOpenedNew = false;
	bool bPreload = true;
	bool bHideAll = false;
	float UpdateDeltaTime = 0.0f;
	GfMenuPadRead* PadRead = nullptr;
	mm::IntrusiveList<GfMenuObj> MenuObjects;
	mm::Ref<GfMenuCallContext> CallContext;
	uint32 CommonWindowResult = 0;
	uint32 LastCommonWindowId = 0;
	uint32 TutorialStartId = 0;
	GfMenuBattleStateBitmap BattleStateBitmap;
	GfMenuBattleStateBitmap PrevBattleStateBitmap;
	GfMenuHUDStateBitmap HUDStateBitmap;
	GfMenuHUDStateBitmap PrevHUDStateBitmap;
	bool bRegionJP = false;
	bool bPlayerControl = false;
	bool bOpeningTelopOpen = false;
	bool bNameSelectOpen = false;
	bool bBattleModelViewOpen = false;
	bool bNamedListOpen = false;
	bool bBattleChallengeOrderOpen = false;
	bool bBattleChallengeTutorialOpen = false;
	bool bComboRouteOpen = false;
	bool bTargetChanged = false;
	bool bAccessChanged = false;
	bool bCameraTargetLock = false;
	bool bEnableVoiceChange = false;
	bool bEnableQuestOpen = false;
	bool bEnableElmaKamuya = false;
	bool bPartyStatusLock = false;
	bool bTheaterNoTelop = false;
	float PartyStatusUnlockRemaining = 0.0f;
	GfObjHandle TargetObjHandle;
	GfObjHandle AccessObjHandle;
	GfGmkLocatorAtlasParams MapJumpGmkLocatorAtlasParams;
};

MM_NAMESPACE_END()
