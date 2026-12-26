#pragma once

#include "gf.h"

#include "GfQuestCommon.h"
#include "GfSingleton.h"

#include "mm/InlineList.h"
#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

class GfSequentialPlay : public GfSingleton<GfSequentialPlay>
{
public:
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void BeginCommand(bool bInInsertMode);
	static void Play();
	static void AddCommand(GfPlayCom* InCommand);
	static void PushState(GfGameStateType InState);
	static void PopState();
	static void PushPause(GfPauseFlags InPauseFlags);
	static void PopPause();
	static void AddStartTutorial(uint32 InTutorialId);
	static void AddTutorialScript(const char* InScriptName, uint32 InStartId);
	static void AddGimmickTutorial(const char* InScriptName, uint32 InId);
	static void AddGimmickTaskComplete(gmk::Type InType, uint32 InId, float InDelay);
	static void AddBattleStart(bool bInIdle);
	static void AddEvent(uint32 InEventId, uint32 InOffscreenViewIndex, uint32 InBladeCreateId, const char* InFieldBgmPath);
	static void AddCallbackEventSequence(uint32 InEventId, bool bInStart);
	static void AddMapJump(const GfMapJumpParams& InParams);
	static void AddArenaLeaveMapJump(const GfMapJumpParams& InParams);
	static void AddArenaBattleMapJump(const GfMapJumpParams& InParams);
	static void AddReturnTitle(const GfReturnTitleParams& InParams);
	static void AddEventWeather(GfWeatherType InWeatherType);
	static void AddEventFade();
	static void AddEventPlayerStop(bool bInEnable);
	static void AddAfterEventScript(uint32 InEventId);
	static void AddBattleChallenge(const GfArenaStartInfo& InStartInfo);
	static void AddOpenMenu(uint32 InFSMenuId);
	static void AddOpenMainMenu(GfMainMenuType InMainMenuType);
	static uint32 AddMenuCommonMessage(uint32 InCommonWindowId);
	static void AddMenuCommonMessage(const GfMenuCommonTextWindowParams& InParams);
	static void AddMenuKizunaTalkMessage(const GfMenuCommonTextKizunaTalkParams& InParams);
	static void AddMenuChapterSave(uint32 InEventId);
	static void AddMenuChapter(uint32 InChapter);
	static void AddMenuChapterEnd(uint32 InChapter);
	static void AddMenuPrecious(uint32 InItemId);
	static void AddMenuZone(uint32 InTextId);
	static void AddResetBlade(uint32 InPartyIndex, uint32 InBladeSlot);
	static void AddResetBladePlayerStop(bool bInEnable);
	static void AddHoodHomuraEnterBattle();
	static void AddTalk(const GfTalkParams& InParams);
	static void AddSalvage(GfObjHandle InObjHandle);
	static void AddCollect(GfObjHandle InObjHandle);
	static void AddMapGimmick(GfObjHandle InObjHandle);
	static void AddGrave(GfObjHandle InObjHandle);
	static void AddTreasureBox(GfObjHandle InObjHandle);
	static void AddJump(GfObjHandle InObjHandle);
	static void AddWarp(GfObjHandle InObjHandle);
	static void AddQuestOrder(GfQuestHandle InQuestHandle);
	static void AddQuestComplete(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState);
	static void AddMinigame();
	static void AddChainAttack();
	static void AddArtsMovie(const char* InFileName);
	static void AddPlayerDead(GfDeadType InDeadType);
	static void AddWait(float InDuration);
	static void AddWaitEvent(float InDuration);
	static void AddWaitBattleStart();
	static void AddWaitBattleEnd(uint32 InEventId);
	static void AddWaitPlayerGimmickTutorial();
	static void AddWaitGimmickCameraEnd(fw::Camera* InCamera);
	static void AddWaitArenaStateField();
	static void StartSignal(GfSequentialPlaySignal* InSignal);
	static void EndSignal(GfSequentialPlaySignal* InSignal);
	static void ExecPushState(GfGameStateType InState);
	static void ExecPopState();
	static void ExecPushPause(GfPauseFlags InPauseFlags);
	static void ExecPopPause();
	static bool IsPlay();
	static bool IsExistEvent(uint32 InEventId);
	static bool IsOpenMenu(uint32 InFSMenuId);
	static bool IsExistResetBladeParty(uint32 InPartyIndex);
	static bool IsInnerState(GfGameStateType InState);
	static bool IsInnerPause(GfPauseFlags InPauseFlags);
	static bool IsSequenceSpecialAction();
	static bool HasCommand(GfPlayComType InType, GfPlayCom* InAfterCommand);

	GfSequentialPlay();
	virtual ~GfSequentialPlay() override;

private:
	bool bInsertMode = false;
	mm::InlineList<GfPlayCom*, 256> Commands;
	mm::InlineList<GfPlayCom*, 128> PendingInsertCommands;
	mm::InlineQueue<GfGameStateType, 128> StateStack;
	mm::InlineQueue<GfPauseHandle, 128> PauseStack;
};

MM_NAMESPACE_END()
