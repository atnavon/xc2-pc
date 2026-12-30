#include "GfPlayFactory.h"

#include "GfArenaCommon.h"
#include "GfDataEvent.h"
#include "GfFieldTreasureBox.h"
#include "GfGameArena.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameScene.h"
#include "GfGameState.h"
#include "GfManager.h"
#include "GfObjAcc.h"
#include "GfPauseManager.h"
#include "GfPlayComBattleStart.h"
#include "GfPlayComMenuChapterSave.h"
#include "GfPlayComMenuCommonMessage.h"
#include "GfPlayComMenuPrecious.h"
#include "GfPlayComPlayerDead.h"
#include "GfPlayComResetBlade.h"
#include "GfPlayComReturnTitle.h"
#include "GfPlayComTalk.h"
#include "GfPlayComWaitBattleEnd.h"
#include "GfReqCommand.h"
#include "GfSequentialPlay.h"

bool GfPlayFactory::CreateStartTutorial(uint32 InTutorialId)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	if (GfGameArena::IsInvalidTutorial())
	{
		return true;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::AddWaitBattleStart();
	GfSequentialPlay::PushPause(GfPauseFlag_Play);
	GfSequentialPlay::AddStartTutorial(InTutorialId);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateTutorialScript(const char* InScriptName, uint32 InStartId)
{
	if (not GfManager::IsExecModeGame())
	{
		return false;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return true;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddEventPlayerStop(true);
	GfSequentialPlay::AddTutorialScript(InScriptName, InStartId);
	GfSequentialPlay::AddEventPlayerStop(false);
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateGimmickTutorial(const char* InScriptName, uint32 InId)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (not GfGameManager::IsGmkTutorialOk())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	GfGameManager::SetGmkTutorialSequenceOk(true);

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_GimmickTutorial);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::AddWaitPlayerGimmickTutorial();
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddGimmickTutorial(InScriptName, InId);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateBattleStart(bool bInIdle)
{
	if (GfGameManager::IsLeaveGame())
	{
		return true;
	}

	if (GfPlayComBattleStart::GetPtr())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::AddBattleStart(bInIdle);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateMapJump(const GfMapJumpParams& InParams)
{
	GfSequentialPlay::BeginCommand(false);

	if (InParams.bSkipTravel)
	{
		GfSequentialPlay::AddEventPlayerStop(true);
	}

	GfSequentialPlay::PushState(InParams.bSkipTravel ? GfGameStateType_SkipTravel : GfGameStateType_MapJump);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::AddMapJump(InParams);
	GfSequentialPlay::PopState();

	if (InParams.bSkipTravel)
	{
		GfSequentialPlay::AddEventPlayerStop(false);
	}

	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateSkipTravel(uint32 InMapJumpId)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfMapJumpParams MapJumpParams;

	MapJumpParams.MapJumpId = InMapJumpId;
	MapJumpParams.bSkipTravel = true;

	return CreateMapJump(MapJumpParams);
}

bool GfPlayFactory::CreateOneEvent(uint32 InEventId)
{
	if (not InEventId)
	{
		return true;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	if (InEventId != 10001 and GfSequentialPlay::IsExistEvent(InEventId))
	{
		return true;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Event);
	GfSequentialPlay::AddCallbackEventSequence(InEventId, true);
	GfSequentialPlay::AddWaitBattleEnd(InEventId);
	GfSequentialPlay::AddEventPlayerStop(true);

	GfPauseFlags PauseFlags = GfPauseFlag_Event;

	if (GfDataEvent::GetEventType(InEventId) == GfDataEventType_Field)
	{
		PauseFlags |= GfPauseFlag_Time;
	}

	GfSequentialPlay::PushPause(PauseFlags);
	GfSequentialPlay::AddEvent(InEventId, 0, 0, nullptr);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::AddEventFade();
	GfSequentialPlay::AddCallbackEventSequence(InEventId, false);
	GfSequentialPlay::PopState();
	GfSequentialPlay::AddEventPlayerStop(false);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateOneEventForGimmick(uint32 InEventId)
{
	if (GfSequentialPlay::IsInnerState(GfGameStateType_Menu))
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_Collect))
	{
		return false;
	}

	return CreateOneEvent(InEventId);
}

bool GfPlayFactory::CreateReserveEvent(const char* InEventName)
{
	uint32 EventId = GfDataEvent::GetEventId(InEventName);

	if (not EventId)
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Event);
	GfSequentialPlay::AddEventPlayerStop(true);

	GfPauseFlags PauseFlags = GfPauseFlag_Event;

	if (GfDataEvent::GetEventType(EventId) == GfDataEventType_Field)
	{
		PauseFlags |= GfPauseFlag_Time;
	}

	GfSequentialPlay::PushPause(PauseFlags);
	GfSequentialPlay::AddEvent(EventId, 0, 0, nullptr);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::AddEventFade();
	GfSequentialPlay::PopState();
	GfSequentialPlay::AddEventPlayerStop(false);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateBladeEvent(uint32 InEventId, uint32 InViewIndex, uint32 InBladeId, GfSequentialPlaySignal* InSignal)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::StartSignal(InSignal);
	GfSequentialPlay::PushState(GfGameStateType_Event);
	GfSequentialPlay::AddCallbackEventSequence(InEventId, true);

	GfPauseFlags PauseFlags = GfPauseFlag_Event;

	if (GfDataEvent::GetEventType(InEventId) == GfDataEventType_Field)
	{
		PauseFlags |= GfPauseFlag_Time;
	}

	GfSequentialPlay::PushPause(PauseFlags);
	GfSequentialPlay::AddEvent(InEventId, InViewIndex, InBladeId, nullptr);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::AddEventFade();
	GfSequentialPlay::AddCallbackEventSequence(InEventId, false);
	GfSequentialPlay::PopState();
	GfSequentialPlay::EndSignal(InSignal);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateEventMapJump(const GfMapJumpParams& InInfo)
{
	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Event);
	GfSequentialPlay::PushState(GfGameStateType_MapJump);
	GfSequentialPlay::AddCallbackEventSequence(0, true);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::AddMapJump(InInfo);
	GfSequentialPlay::AddCallbackEventSequence(0, false);
	GfSequentialPlay::PopState();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateEventAfterScript(uint32 InEventId)
{
	if (not GfManager::IsExecModeGame())
	{
		return false;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddAfterEventScript(InEventId);
	GfSequentialPlay::PopState();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateTheaterEvent(const GfEventTheaterParams& InParams)
{
	if (not InParams.EventId)
	{
		return true;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (InParams.EventId != 10001 and GfSequentialPlay::IsExistEvent(InParams.EventId))
	{
		return true;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Event);
	GfSequentialPlay::AddCallbackEventSequence(InParams.EventId, true);
	GfSequentialPlay::AddEventWeather(InParams.WeatherType);
	GfSequentialPlay::AddWaitBattleEnd(0);

	GfPauseFlags PauseFlags = GfPauseFlag_Event;

	if (GfDataEvent::GetEventType(InParams.EventId) == GfDataEventType_Field)
	{
		PauseFlags |= GfPauseFlag_Time;
	}

	GfSequentialPlay::PushPause(PauseFlags);
	GfSequentialPlay::AddEvent(InParams.EventId, GfDataEvent::IsBladeCreateEvent(InParams.EventId) ? 1 : 0, InParams.CreateBladeId, InParams.FieldBgmPath);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::AddEventFade();
	GfSequentialPlay::AddCallbackEventSequence(InParams.EventId, false);
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateBattleChallenge(uint32 InChallengeId, GfGameDifficulty InDifficulty)
{
	GfArenaStartInfo StartInfo;

	StartInfo.ChallengeId = InChallengeId;
	StartInfo.Difficulty = InDifficulty;

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Event);
	GfSequentialPlay::AddBattleChallenge(StartInfo);
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateArenaLeaveMapJump()
{
	GfMapJumpParams MapJumpParams;

	MapJumpParams.MapJumpId = 1964;

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::AddEventPlayerStop(true);
	GfSequentialPlay::PushState(GfGameStateType_MapJump);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::AddArenaLeaveMapJump(MapJumpParams);
	GfSequentialPlay::PopState();
	GfSequentialPlay::AddEventPlayerStop(false);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateArenaBattleStartMapJump(uint32 InMapJumpId)
{
	GfMapJumpParams MapJumpParams;

	MapJumpParams.MapJumpId = InMapJumpId;
	MapJumpParams.bForceReload = true;

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::AddEventPlayerStop(true);
	GfSequentialPlay::PushState(GfGameStateType_MapJump);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::AddArenaBattleMapJump(MapJumpParams);
	GfSequentialPlay::PopState();
	GfSequentialPlay::AddEventPlayerStop(false);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateArenaBattleReturnMapJump(uint32 InMapJumpId)
{
	GfMapJumpParams MapJumpParams;

	MapJumpParams.MapJumpId = InMapJumpId;

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::AddEventPlayerStop(true);
	GfSequentialPlay::PushState(GfGameStateType_MapJump);
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::AddArenaBattleMapJump(MapJumpParams);
	GfSequentialPlay::AddWaitArenaStateField();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::AddEventPlayerStop(false);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateReturnTitle(const GfReturnTitleParams& InParams)
{
	if (GfPlayComReturnTitle::GetPtr())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(not GfManager::IsExecModeTheater());
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddReturnTitle(InParams);
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateOpenMenu(uint32 InFSMenuId, GfSequentialPlaySignal* InSignal)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::StartSignal(InSignal);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_GameSe | GfPauseFlag_Time | GfPauseFlag_Menu);
	GfSequentialPlay::EndSignal(InSignal);
	GfSequentialPlay::AddOpenMenu(InFSMenuId);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateOpenMainMenu(GfMainMenuType InOpenType, GfSequentialPlaySignal* InSignal)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfGameManager::IsEvent(false))
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_Event))
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_Talk))
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerPause(GfPauseFlag_Play | GfPauseFlag_Time))
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::StartSignal(InSignal);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_GameSe | GfPauseFlag_Time | GfPauseFlag_Menu);
	GfSequentialPlay::EndSignal(InSignal);
	GfSequentialPlay::AddOpenMainMenu(InOpenType);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateCommonMessage(const GfMenuCommonTextWindowParams& InParams)
{
	if (not GfManager::IsExecModeGame())
	{
		return false;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfGameManager::IsControlFree())
	{
		if (GfSequentialPlay::IsPlay())
		{
			return false;
		}

		GfSequentialPlay::BeginCommand(true);
		GfSequentialPlay::PushState(GfGameStateType_Menu);
		GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
		GfSequentialPlay::AddEventFade();
		GfSequentialPlay::AddMenuCommonMessage(InParams);
		GfSequentialPlay::PopPause();
		GfSequentialPlay::PopState();
		GfSequentialPlay::AddWait(0.5f);
		GfSequentialPlay::Play();
	}
	else
	{
		GfSequentialPlay::BeginCommand(true);
		GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
		GfSequentialPlay::PushState(GfGameStateType_Menu);
		GfSequentialPlay::AddEventFade();
		GfSequentialPlay::AddMenuCommonMessage(InParams);
		GfSequentialPlay::PopState();
		GfSequentialPlay::PopPause();
		GfSequentialPlay::Play();
	}

	return true;
}

uint32 GfPlayFactory::CreateCommonMessage(uint32 InCommonWindowId)
{
	if (not GfManager::IsExecModeGame())
	{
		return NO_INDEX;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return NO_INDEX;
	}

	uint32 Handle;

	if (GfGameManager::IsControlFree())
	{
		if (GfSequentialPlay::IsPlay())
		{
			return NO_INDEX;
		}

		GfSequentialPlay::BeginCommand(true);
		GfSequentialPlay::PushState(GfGameStateType_Menu);
		GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
		GfSequentialPlay::AddEventFade();

		Handle = GfSequentialPlay::AddMenuCommonMessage(InCommonWindowId);

		GfSequentialPlay::PopPause();
		GfSequentialPlay::PopState();
		GfSequentialPlay::AddWait(0.5f);
		GfSequentialPlay::Play();
	}
	else
	{
		GfSequentialPlay::BeginCommand(true);
		GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
		GfSequentialPlay::PushState(GfGameStateType_Menu);
		GfSequentialPlay::AddEventFade();

		Handle = GfSequentialPlay::AddMenuCommonMessage(InCommonWindowId);

		GfSequentialPlay::PopState();
		GfSequentialPlay::PopPause();
		GfSequentialPlay::Play();
	}

	return Handle;
}

uint32 GfPlayFactory::GetCommonMessageResult(uint32 InHandle)
{
	return GfPlayComMenuCommonMessage::GetResult(InHandle);
}

bool GfPlayFactory::CreateMenuKizunaTalkMessage(const GfMenuCommonTextKizunaTalkParams& InParams)
{
	if (not GfManager::IsExecModeGame())
	{
		return false;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddEventFade();
	GfSequentialPlay::AddMenuKizunaTalkMessage(InParams);
	GfSequentialPlay::PopState();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateMenuChapterSave(uint32 InEventId)
{
	if (not GfManager::IsExecModeGame())
	{
		return false;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddMenuChapterSave(InEventId);
	GfSequentialPlay::PopState();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateMenuChapter(uint32 InChapter)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::AddEventFade();
	GfSequentialPlay::AddMenuChapter(InChapter);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateMenuChapterEnd(uint32 InChapter)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::AddMenuChapterEnd(InChapter);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateMenuPrecious(uint32 InItemId)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(not GfPlayComMenuPrecious::IsActive());
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddMenuPrecious(InItemId);
	GfSequentialPlay::PopState();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateMenuZone(uint32 InTextId)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::AddEventFade();
	GfSequentialPlay::AddMenuZone(InTextId);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateResetBladeForBattleEnd(uint32 InPartyIndex, uint32 InBladeSlot, bool bInPlayerStop)
{
	if (GfPlayComResetBlade::IsPlaying(InPartyIndex))
	{
		return false;
	}

	GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(InPartyIndex));

	if (DriverObjAcc.IsBattle())
	{
		return false;
	}

	if (not GfPlayComWaitBattleEnd::IsActive())
	{
		if (GfSequentialPlay::IsInnerState(GfGameStateType_Event))
		{
			return false;
		}

		if (GfSequentialPlay::IsSequenceSpecialAction())
		{
			return false;
		}

		if (GfSequentialPlay::IsExistResetBladeParty(InPartyIndex))
		{
			return false;
		}

		GfSequentialPlay::BeginCommand(false);

		if (bInPlayerStop)
		{
			GfSequentialPlay::AddResetBladePlayerStop(true);
		}

		GfSequentialPlay::PushState(GfGameStateType_ResetBlade);
		GfSequentialPlay::AddResetBlade(InPartyIndex, InBladeSlot);
		GfSequentialPlay::PopState();

		if (bInPlayerStop)
		{
			GfSequentialPlay::AddResetBladePlayerStop(false);
		}

		GfSequentialPlay::Play();
	}
	else
	{
		GfReqCommand::ReqChangeBladeSlot(InPartyIndex, InBladeSlot, true);
	}

	return true;
}

bool GfPlayFactory::CreateResetBladeForBladeSwitch(uint32 InPartyIndex, uint32 InBladeSlot)
{
	if (GfPlayComResetBlade::IsPlaying(InPartyIndex))
	{
		return false;
	}

	GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(InPartyIndex));

	if (DriverObjAcc.IsBattle())
	{
		return false;
	}

	if (not GfPlayComWaitBattleEnd::IsActive())
	{
		if (GfSequentialPlay::IsInnerState(GfGameStateType_Event))
		{
			return false;
		}

		if (GfSequentialPlay::IsSequenceSpecialAction())
		{
			return false;
		}

		if (GfSequentialPlay::IsExistResetBladeParty(InPartyIndex))
		{
			return false;
		}

		GfSequentialPlay::BeginCommand(false);
		GfSequentialPlay::PushState(GfGameStateType_ResetBlade);
		GfSequentialPlay::AddResetBlade(InPartyIndex, InBladeSlot);
		GfSequentialPlay::PopState();
		GfSequentialPlay::Play();
	}
	else
	{
		GfReqCommand::ReqChangeBladeSlot(InPartyIndex, InBladeSlot, true);
	}

	return true;
}

void GfPlayFactory::CreateHoodHomuraEnterBattle()
{
	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_ResetBlade);
	GfSequentialPlay::AddHoodHomuraEnterBattle();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();
}

bool GfPlayFactory::CreateTalk(const GfTalkParams& InParams)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	if (not GfGameManager::IsTalkOk())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::AddCallbackEventSequence(InParams.EventId, true);
	GfSequentialPlay::PushState(GfGameStateType_Talk);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::AddEventPlayerStop(true);
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddTalk(InParams);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::AddEventFade();
	GfSequentialPlay::AddCallbackEventSequence(InParams.EventId, false);
	GfSequentialPlay::AddWait(0.5f);
	GfSequentialPlay::AddEventPlayerStop(false);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateSalvage(GfObjHandle InObjHandle)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_ResetBlade))
	{
		return false;
	}

	if (not GfGameManager::IsControlFree())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Salvage);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddSalvage(InObjHandle);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateCollect(GfObjHandle InObjHandle)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_Event))
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Collect);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddCollect(InObjHandle);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateMapGimmick(GfObjHandle InObjHandle)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_MapGimmick);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddMapGimmick(InObjHandle);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateGrave(GfObjHandle InObjHandle)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_Event))
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Grave);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddGrave(InObjHandle);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateTreasureBox(GfObjHandle InObjHandle)
{
	if (not GfFieldTreasureBox::Get().IsEnd())
	{
		return false;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_TreasureBox);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddTreasureBox(InObjHandle);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateJump(GfObjHandle InObjHandle)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Jump);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddJump(InObjHandle);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateWarp(GfObjHandle InObjHandle)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Warp);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddWarp(InObjHandle);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateGimmickCamera(fw::Camera* InCamera)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (not GfGameManager::IsGmkTutorialOk())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	GfGameManager::SetGmkTutorialSequenceOk(true);

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_GimmickCamera);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::AddWaitPlayerGimmickTutorial();
	GfSequentialPlay::PushPause(GfPauseFlag_Time);
	GfSequentialPlay::AddWaitGimmickCameraEnd(InCamera);
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateMinigame()
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddWaitBattleEnd(0);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_GameSe | GfPauseFlag_Time | GfPauseFlag_Menu);
	GfSequentialPlay::AddMinigame();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateChainAttack()
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (not GfGameManager::IsControlFree())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
	GfSequentialPlay::PushState(GfGameStateType_ChainAttack);
	GfSequentialPlay::AddChainAttack();
	GfSequentialPlay::PopState();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateArtsMovie(const char* InFileName)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	if (not GfGameManager::IsControlFree())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
	GfSequentialPlay::PushState(GfGameStateType_ArtsMovie);
	GfSequentialPlay::AddArtsMovie(InFileName);
	GfSequentialPlay::PopState();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreatePlayerDead(GfDeadType InDeadType)
{
	if (GfGameManager::IsBattleChallengeActive())
	{
		GfGameArena::NotifyPlayerDead();

		return false;
	}

	if (GfPlayComPlayerDead::ReplaceDeadType(InDeadType))
	{
		return true;
	}

	if (not GfGameManager::IsEnablePlayerDeadSequence())
	{
		return false;
	}

	if (GfGameManager::IsGameOver())
	{
		return CreateGameOver();
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_PlayerDead);
	GfSequentialPlay::AddPlayerDead(InDeadType);
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateGameOver()
{
	if (not GfGameManager::IsEnablePlayerDeadSequence())
	{
		return false;
	}

	if (GfGameScene::GetDeadType() != GfDeadType_None)
	{
		return false;
	}

	GfGameScene::SetDeadType(GfDeadType_Battle);

	GfReturnTitleParams ReturnTitleParams;

	ReturnTitleParams.bWaitVoiceEnd = true;

	return CreateReturnTitle(ReturnTitleParams);
}

bool GfPlayFactory::CreateEventWait(float InDuration)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_WaitEvent);
	GfSequentialPlay::AddWaitEvent(InDuration);
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateQuestOrder(GfQuestHandle InQuestHandle, bool bInImmediate)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(bInImmediate);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddQuestOrder(InQuestHandle);
	GfSequentialPlay::PopState();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateQuestComplete(GfQuestHandle InQuestHandle)
{
	if (not GfManager::IsExecModeGame())
	{
		return false;
	}

	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(true);
	GfSequentialPlay::AddQuestComplete(InQuestHandle, GfQuestHandle(), GfQuestState_NotOrder);
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateQuestComplete(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushPause(GfPauseFlag_Play | GfPauseFlag_Time);
	GfSequentialPlay::PushState(GfGameStateType_Menu);
	GfSequentialPlay::AddQuestComplete(InQuestHandle, InCompleteQuestHandle, InCompleteState);
	GfSequentialPlay::PopState();
	GfSequentialPlay::PopPause();
	GfSequentialPlay::Play();

	return true;
}

bool GfPlayFactory::CreateGimmickTaskComplete(gmk::Type InType, uint32 InId, float InDelay)
{
	if (GfGameManager::IsLeaveGame())
	{
		return false;
	}

	GfSequentialPlay::BeginCommand(false);
	GfSequentialPlay::PushState(GfGameStateType_GimmickTask);
	GfSequentialPlay::AddGimmickTaskComplete(InType, InId, InDelay);
	GfSequentialPlay::PopState();
	GfSequentialPlay::Play();

	return true;
}
