#pragma once

#include "gf.h"

#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

class GfPlayFactory : public mm::NoInstance
{
public:
	static bool CreateStartTutorial(uint32 InTutorialId);
	static bool CreateTutorialScript(const char* InScriptName, uint32 InStartId);
	static bool CreateGimmickTutorial(const char* InScriptName, uint32 InId);
	static bool CreateBattleStart(bool bInIdle);
	static bool CreateMapJump(const GfMapJumpParams& InParams);
	static bool CreateSkipTravel(uint32 InMapJumpId);
	static bool CreateOneEvent(uint32 InEventId);
	static bool CreateOneEventForGimmick(uint32 InEventId);
	static bool CreateReserveEvent(const char* InEventName);
	static bool CreateBladeEvent(uint32 InEventId, uint32 InViewIndex, uint32 InBladeId, GfSequentialPlaySignal* InSignal = nullptr);
	static bool CreateEventMapJump(const GfMapJumpParams& InInfo);
	static bool CreateEventAfterScript(uint32 InEventId);
	static bool CreateTheaterEvent(const GfEventTheaterParams& InParams);
	static bool CreateBattleChallenge(uint32 InChallengeId, GfGameDifficulty InDifficulty);
	static bool CreateArenaLeaveMapJump();
	static bool CreateArenaBattleStartMapJump(uint32 InMapJumpId);
	static bool CreateArenaBattleReturnMapJump(uint32 InMapJumpId);
	static bool CreateReturnTitle(const GfReturnTitleParams& InParams);
	static bool CreateOpenMenu(uint32 InFSMenuId, GfSequentialPlaySignal* InSignal = nullptr);
	static bool CreateOpenMainMenu(GfMainMenuType InMainMenuType, GfSequentialPlaySignal* InSignal = nullptr);
	static bool CreateCommonMessage(const GfMenuCommonTextWindowParams& InParams);
	static uint32 CreateCommonMessage(uint32 InCommonWindowId);
	static uint32 GetCommonMessageResult(uint32 InHandle);
	static bool CreateMenuKizunaTalkMessage(const GfMenuCommonTextKizunaTalkParams& InParams);
	static bool CreateMenuChapterSave(uint32 InEventId);
	static bool CreateMenuChapter(uint32 InChapter);
	static bool CreateMenuChapterEnd(uint32 InChapter);
	static bool CreateMenuPrecious(uint32 InItemId);
	static bool CreateMenuZone(uint32 InTextId);
	static bool CreateResetBladeForBattleEnd(uint32 InPartyIndex, uint32 InBladeSlot, bool bInPlayerStop);
	static bool CreateResetBladeForBladeSwitch(uint32 InPartyIndex, uint32 InBladeSlot);
	static void CreateHoodHomuraEnterBattle();
	static bool CreateTalk(const GfTalkParams& InParams);
	static bool CreateSalvage(GfObjHandle InObjHandle);
	static bool CreateCollect(GfObjHandle InObjHandle);
	static bool CreateMapGimmick(GfObjHandle InObjHandle);
	static bool CreateGrave(GfObjHandle InObjHandle);
	static bool CreateTreasureBox(GfObjHandle InObjHandle);
	static bool CreateJump(GfObjHandle InObjHandle);
	static bool CreateWarp(GfObjHandle InObjHandle);
	static bool CreateGimmickCamera(fw::Camera* InCamera);
	static bool CreateMinigame();
	static bool CreateChainAttack();
	static bool CreateArtsMovie(const char* InFileName);
	static bool CreatePlayerDead(GfDeadType InDeadType);
	static bool CreateGameOver();
	static bool CreateEventWait(float InDuration);
	static bool CreateQuestOrder(GfQuestHandle InQuestHandle, bool bInImmediate);
	static bool CreateQuestComplete(GfQuestHandle InQuestHandle);
	static bool CreateQuestComplete(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState);
	static bool CreateGimmickTaskComplete(gmk::Type InType, uint32 InId, float InDelay);
};

MM_NAMESPACE_END()
