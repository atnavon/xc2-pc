#include "GfSequentialPlay.h"

#include "GfFieldGrave.h"
#include "GfFieldJump.h"
#include "GfFieldMapGimmick.h"
#include "GfFieldWarp.h"
#include "GfGameManager.h"
#include "GfGameScene.h"
#include "GfGameState.h"
#include "GfManager.h"
#include "GfPauseManager.h"
#include "GfPlayCom.h"
#include "GfPlayComAfterEventScript.h"
#include "GfPlayComArenaBattleMapJump.h"
#include "GfPlayComArenaLeaveMapJump.h"
#include "GfPlayComArtsMovie.h"
#include "GfPlayComBattleChallenge.h"
#include "GfPlayComBattleStart.h"
#include "GfPlayComCallbackEventSequence.h"
#include "GfPlayComChainAttack.h"
#include "GfPlayComCollect.h"
#include "GfPlayComEvent.h"
#include "GfPlayComEventFade.h"
#include "GfPlayComEventPlayerStop.h"
#include "GfPlayComEventWeather.h"
#include "GfPlayComExecuteSignal.h"
#include "GfPlayComFieldSkillChallenge.h"
#include "GfPlayComFieldTreasureBox.h"
#include "GfPlayComGimmickCamera.h"
#include "GfPlayComGimmickTaskComplete.h"
#include "GfPlayComGimmickTutorial.h"
#include "GfPlayComHoodHomuraEnterBattle.h"
#include "GfPlayComMapJump.h"
#include "GfPlayComMenuChapter.h"
#include "GfPlayComMenuChapterEnd.h"
#include "GfPlayComMenuChapterSave.h"
#include "GfPlayComMenuCommonMessage.h"
#include "GfPlayComMenuCommonMessageFromParams.h"
#include "GfPlayComMenuKizunaTalkMessage.h"
#include "GfPlayComMenuPrecious.h"
#include "GfPlayComMenuZone.h"
#include "GfPlayComMinigame.h"
#include "GfPlayComOpenMainMenu.h"
#include "GfPlayComOpenMenu.h"
#include "GfPlayComPause.h"
#include "GfPlayComPlayerDead.h"
#include "GfPlayComQuestComplete.h"
#include "GfPlayComQuestOrder.h"
#include "GfPlayComResetBlade.h"
#include "GfPlayComResetBladePlayerStop.h"
#include "GfPlayComReturnTitle.h"
#include "GfPlayComSalvage.h"
#include "GfPlayComScriptTutorial.h"
#include "GfPlayComStartTutorial.h"
#include "GfPlayComState.h"
#include "GfPlayComTalk.h"
#include "GfPlayComWait.h"
#include "GfPlayComWaitArenaStateField.h"
#include "GfPlayComWaitBattleEnd.h"
#include "GfPlayComWaitEvent.h"
#include "GfPlayComWaitPlayerGimmickTutorial.h"

void GfSequentialPlay::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	for (GfPlayCom* Command : This->PendingInsertCommands)
	{
		This->Commands.AddFront(Command);
	}

	This->PendingInsertCommands.Clear();

	for (auto Iter = This->Commands.Iter(); Iter; ++Iter)
	{
		GfPlayCom* Command = *Iter;

		if (Command->IsPendingStart())
		{
			Command->ClearPendingStart();
			Command->Start();
		}

		if (not Command->Update(InUpdateInfo, GfManager::IsDestroyNow()))
		{
			break;
		}

		Command->End();

		bool bContinue = Command->IsContinueAfterEnd();

		Iter.RemoveCurrent();

		mm::Delete(GfMem_Program, Command);

		if (not bContinue)
		{
			break;
		}
	}
}

void GfSequentialPlay::BeginCommand(bool bInInsertMode)
{
	This->bInsertMode = bInInsertMode;
}

void GfSequentialPlay::Play()
{
	This->bInsertMode = false;
}

void GfSequentialPlay::AddCommand(GfPlayCom* InCommand)
{
	if (not InCommand)
	{
		return;
	}

	if (This->bInsertMode)
	{
		This->PendingInsertCommands.AddFront(InCommand);
	}
	else
	{
		This->Commands.Add(InCommand);
	}
}

void GfSequentialPlay::PushState(GfGameStateType InState)
{
	AddCommand(GfPlayComState::Create(InState, This->bInsertMode));
}

void GfSequentialPlay::PopState()
{
	AddCommand(GfPlayComState::Create(GfGameStateType_None, false));
}

void GfSequentialPlay::PushPause(GfPauseFlags InPauseFlags)
{
	AddCommand(GfPlayComPause::Create(InPauseFlags));
}

void GfSequentialPlay::PopPause()
{
	AddCommand(GfPlayComPause::Create(GfPauseFlag_None));
}

void GfSequentialPlay::AddStartTutorial(uint32 InTutorialId)
{
	AddCommand(GfPlayComStartTutorial::Create(InTutorialId));
}

void GfSequentialPlay::AddTutorialScript(const char* InScriptName, uint32 InStartId)
{
	AddCommand(GfPlayComScriptTutorial::Create(InScriptName, InStartId));
}

void GfSequentialPlay::AddGimmickTutorial(const char* InScriptName, uint32 InId)
{
	AddCommand(GfPlayComGimmickTutorial::Create(InScriptName, InId));
}

void GfSequentialPlay::AddGimmickTaskComplete(gmk::Type InType, uint32 InId, float InDelay)
{
	AddCommand(GfPlayComGimmickTaskComplete::Create(InType, InId, InDelay));
}

void GfSequentialPlay::AddBattleStart(bool bInIdle)
{
	AddCommand(GfPlayComBattleStart::Create(bInIdle));
}

void GfSequentialPlay::AddEvent(uint32 InEventId, uint32 InOffscreenViewIndex, uint32 InBladeCreateId, const char* InFieldBgmPath)
{
	AddCommand(GfPlayComEvent::Create(InEventId, InOffscreenViewIndex, InBladeCreateId, InFieldBgmPath));
}

void GfSequentialPlay::AddCallbackEventSequence(uint32 InEventId, bool bInStart)
{
	AddCommand(GfPlayComCallbackEventSequence::Create(InEventId, bInStart));
}

void GfSequentialPlay::AddMapJump(const GfMapJumpParams& InParams)
{
	AddCommand(GfPlayComMapJump::Create(InParams));
}

void GfSequentialPlay::AddArenaLeaveMapJump(const GfMapJumpParams& InParams)
{
	AddCommand(GfPlayComArenaLeaveMapJump::Create(InParams));
}

void GfSequentialPlay::AddArenaBattleMapJump(const GfMapJumpParams& InParams)
{
	AddCommand(GfPlayComArenaBattleMapJump::Create(InParams));
}

void GfSequentialPlay::AddReturnTitle(const GfReturnTitleParams& InParams)
{
	AddCommand(GfPlayComReturnTitle::Create(InParams));
}

void GfSequentialPlay::AddEventWeather(GfWeatherType InWeatherType)
{
	AddCommand(GfPlayComEventWeather::Create(InWeatherType));
}

void GfSequentialPlay::AddEventFade()
{
	AddCommand(GfPlayComEventFade::Create());
}

void GfSequentialPlay::AddEventPlayerStop(bool bInEnable)
{
	AddCommand(GfPlayComEventPlayerStop::Create(bInEnable));
}

void GfSequentialPlay::AddAfterEventScript(uint32 InEventId)
{
	AddCommand(GfPlayComAfterEventScript::Create(InEventId));
}

void GfSequentialPlay::AddBattleChallenge(const GfArenaStartInfo& InStartInfo)
{
	AddCommand(GfPlayComBattleChallenge::Create(InStartInfo));
}

void GfSequentialPlay::AddOpenMenu(uint32 InFSMenuId)
{
	AddCommand(GfPlayComOpenMenu::Create(InFSMenuId));
}

void GfSequentialPlay::AddOpenMainMenu(GfMainMenuType InOpenType)
{
	AddCommand(GfPlayComOpenMainMenu::Create(InOpenType));
}

uint32 GfSequentialPlay::AddMenuCommonMessage(uint32 InCommonWindowId)
{
	GfPlayComMenuCommonMessage* Command = GfPlayComMenuCommonMessage::Create(InCommonWindowId);

	AddCommand(Command);

	return Command->GetHandle();
}

void GfSequentialPlay::AddMenuCommonMessage(const GfMenuCommonTextWindowParams& InParams)
{
	AddCommand(GfPlayComMenuCommonMessageFromParams::Create(InParams));
}

void GfSequentialPlay::AddMenuKizunaTalkMessage(const GfMenuCommonTextKizunaTalkParams& InParams)
{
	AddCommand(GfPlayComMenuKizunaTalkMessage::Create(InParams));
}

void GfSequentialPlay::AddMenuChapterSave(uint32 InEventId)
{
	AddCommand(GfPlayComMenuChapterSave::Create(InEventId));
}

void GfSequentialPlay::AddMenuChapter(uint32 InChapter)
{
	AddCommand(GfPlayComMenuChapter::Create(InChapter));
}

void GfSequentialPlay::AddMenuChapterEnd(uint32 InChapter)
{
	AddCommand(GfPlayComMenuChapterEnd::Create(InChapter));
}

void GfSequentialPlay::AddMenuPrecious(uint32 InItemId)
{
	AddCommand(GfPlayComMenuPrecious::Create(InItemId));
}

void GfSequentialPlay::AddMenuZone(uint32 InTextId)
{
	AddCommand(GfPlayComMenuZone::Create(InTextId));
}

void GfSequentialPlay::AddResetBlade(uint32 InPartyIndex, uint32 InBladeSlot)
{
	AddCommand(GfPlayComResetBlade::Create(InPartyIndex, InBladeSlot));
}

void GfSequentialPlay::AddResetBladePlayerStop(bool bInEnable)
{
	AddCommand(GfPlayComResetBladePlayerStop::Create(bInEnable));
}

void GfSequentialPlay::AddHoodHomuraEnterBattle()
{
	AddCommand(GfPlayComHoodHomuraEnterBattle::Create());
}

void GfSequentialPlay::AddTalk(const GfTalkParams& InParams)
{
	AddCommand(GfPlayComTalk::Create(InParams));
}

void GfSequentialPlay::AddSalvage(GfObjHandle InObjHandle)
{
	AddCommand(GfPlayComSalvage::Create(InObjHandle));
}

void GfSequentialPlay::AddCollect(GfObjHandle InObjHandle)
{
	AddCommand(GfPlayComCollect::Create(InObjHandle));
}

void GfSequentialPlay::AddMapGimmick(GfObjHandle InObjHandle)
{
	AddCommand(GfPlayComFieldSkill::Create(GfFieldMapGimmick::GetPtr(), InObjHandle));
}

void GfSequentialPlay::AddGrave(GfObjHandle InObjHandle)
{
	AddCommand(GfPlayComFieldSkill::Create(GfFieldGrave::GetPtr(), InObjHandle));
}

void GfSequentialPlay::AddTreasureBox(GfObjHandle InObjHandle)
{
	AddCommand(GfPlayComFieldTreasureBox::Create(InObjHandle));
}

void GfSequentialPlay::AddJump(GfObjHandle InObjHandle)
{
	AddCommand(GfPlayComFieldSkill::Create(GfFieldJump::GetPtr(), InObjHandle));
}

void GfSequentialPlay::AddWarp(GfObjHandle InObjHandle)
{
	AddCommand(GfPlayComFieldSkill::Create(GfFieldWarp::GetPtr(), InObjHandle));
}

void GfSequentialPlay::AddQuestOrder(GfQuestHandle InQuestHandle)
{
	AddCommand(GfPlayComQuestOrder::Create(InQuestHandle));
}

void GfSequentialPlay::AddQuestComplete(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState)
{
	AddCommand(GfPlayComQuestComplete::Create(InQuestHandle, InCompleteQuestHandle, InCompleteState));
}

void GfSequentialPlay::AddMinigame()
{
	AddCommand(GfPlayComMinigame::Create());
}

void GfSequentialPlay::AddChainAttack()
{
	AddCommand(GfPlayComChainAttack::Create());
}

void GfSequentialPlay::AddArtsMovie(const char* InFileName)
{
	AddCommand(GfPlayComArtsMovie::Create(InFileName));
}

void GfSequentialPlay::AddPlayerDead(GfDeadType InDeadType)
{
	AddCommand(GfPlayComPlayerDead::Create(InDeadType));
}

void GfSequentialPlay::AddWait(float InDuration)
{
	AddCommand(GfPlayComWait::Create(InDuration));
}

void GfSequentialPlay::AddWaitEvent(float InDuration)
{
	AddCommand(GfPlayComWaitEvent::Create(InDuration));
}

void GfSequentialPlay::AddWaitBattleStart()
{
	if (GfGameScene::IsRideParty(0))
	{
		AddCommand(GfPlayComWait::Create(0.6f));
	}
	else
	{
		AddCommand(GfPlayComWait::Create(0.3f));
	}
}

void GfSequentialPlay::AddWaitBattleEnd(uint32 InEventId)
{
	AddCommand(GfPlayComWaitBattleEnd::Create(InEventId));
}

void GfSequentialPlay::AddWaitPlayerGimmickTutorial()
{
	AddCommand(GfPlayComWaitPlayerGimmickTutorial::Create());
}

void GfSequentialPlay::AddWaitGimmickCameraEnd(fw::Camera* InCamera)
{
	AddCommand(GfPlayComGimmickCamera::Create(InCamera));
}

void GfSequentialPlay::AddWaitArenaStateField()
{
	AddCommand(GfPlayComWaitArenaStateField::Create());
}

void GfSequentialPlay::StartSignal(GfSequentialPlaySignal* InSignal)
{
	AddCommand(GfPlayComExecuteSignal::Create(true, InSignal));
}

void GfSequentialPlay::EndSignal(GfSequentialPlaySignal* InSignal)
{
	AddCommand(GfPlayComExecuteSignal::Create(false, InSignal));
}

void GfSequentialPlay::ExecPushState(GfGameStateType InState)
{
	This->StateStack.PushBack(InState);

	GfGameManager::SetState(InState, false);
}

void GfSequentialPlay::ExecPopState()
{
	This->StateStack.PopBack();

	if (This->StateStack.IsEmpty())
	{
		GfGameManager::SetState(GfGameStateType_Control, true);
	}
	else
	{
		GfGameManager::SetState(*This->StateStack.Back(), true);
	}
}

void GfSequentialPlay::ExecPushPause(GfPauseFlags InPauseFlags)
{
	This->PauseStack.PushBack(GfPauseManager::ReqPause(InPauseFlags));
}

void GfSequentialPlay::ExecPopPause()
{
	GfPauseManager::DestroyPause(This->PauseStack.PopBack());
}

bool GfSequentialPlay::IsPlay()
{
	return not This->Commands.IsEmpty() or not This->PendingInsertCommands.IsEmpty();
}

bool GfSequentialPlay::IsExistEvent(uint32 InEventId)
{
	for (GfPlayCom* Command : This->PendingInsertCommands)
	{
		if (Command->GetType() == GfPlayComType_Event)
		{
			if (GfPlayComEvent* EventCommand = mm::RTTI::Cast<GfPlayComEvent>(Command))
			{
				if (EventCommand->GetEventId() == InEventId)
				{
					return true;
				}
			}
		}
	}

	for (GfPlayCom* Command : This->Commands)
	{
		if (Command->GetType() == GfPlayComType_Event)
		{
			if (GfPlayComEvent* EventCommand = mm::RTTI::Cast<GfPlayComEvent>(Command))
			{
				if (EventCommand->GetEventId() == InEventId)
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfSequentialPlay::IsOpenMenu(uint32 InFSMenuId)
{
	for (GfPlayCom* Command : This->PendingInsertCommands)
	{
		if (Command->GetType() == GfPlayComType_OpenMenu)
		{
			if (GfPlayComOpenMenu* OpenMenuCommand = mm::RTTI::Cast<GfPlayComOpenMenu>(Command))
			{
				if (OpenMenuCommand->GetFSMenuId() == InFSMenuId)
				{
					return true;
				}
			}
		}
	}

	for (GfPlayCom* Command : This->Commands)
	{
		if (Command->GetType() == GfPlayComType_OpenMenu)
		{
			if (GfPlayComOpenMenu* OpenMenuCommand = mm::RTTI::Cast<GfPlayComOpenMenu>(Command))
			{
				if (OpenMenuCommand->GetFSMenuId() == InFSMenuId)
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfSequentialPlay::IsExistResetBladeParty(uint32 InPartyIndex)
{
	for (GfPlayCom* Command : This->Commands)
	{
		if (Command->GetType() == GfPlayComType_ResetBlade)
		{
			if (GfPlayComResetBlade* ResetBladeCommand = mm::RTTI::Cast<GfPlayComResetBlade>(Command))
			{
				if (ResetBladeCommand->GetPartyIndex() == InPartyIndex)
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfSequentialPlay::IsInnerState(GfGameStateType InState)
{
	for (GfPlayCom* Command : This->Commands)
	{
		if (Command->GetType() == GfPlayComType_State)
		{
			if (GfPlayComState* StateCommand = mm::RTTI::Cast<GfPlayComState>(Command))
			{
				if (StateCommand->GetState() == InState)
				{
					return true;
				}
			}
		}
	}

	for (GfPlayCom* Command : This->PendingInsertCommands)
	{
		if (Command->GetType() == GfPlayComType_State)
		{
			if (GfPlayComState* StateCommand = mm::RTTI::Cast<GfPlayComState>(Command))
			{
				if (StateCommand->GetState() == InState)
				{
					return true;
				}
			}
		}
	}

	return This->StateStack.Contains(InState);
}

bool GfSequentialPlay::IsInnerPause(GfPauseFlags InPauseFlags)
{
	for (GfPlayCom* Command : This->Commands)
	{
		if (Command->GetType() == GfPlayComType_Pause)
		{
			if (GfPlayComPause* PauseCommand = mm::RTTI::Cast<GfPlayComPause>(Command))
			{
				if ((PauseCommand->GetPauseFlags() & InPauseFlags) == InPauseFlags)
				{
					return true;
				}
			}
		}
	}

	for (GfPlayCom* Command : This->PendingInsertCommands)
	{
		if (Command->GetType() == GfPlayComType_Pause)
		{
			if (GfPlayComPause* PauseCommand = mm::RTTI::Cast<GfPlayComPause>(Command))
			{
				if ((PauseCommand->GetPauseFlags() & InPauseFlags) == InPauseFlags)
				{
					return true;
				}
			}
		}
	}

	return GfPauseManager::IsPause(InPauseFlags);
}

bool GfSequentialPlay::IsSequenceSpecialAction()
{
	if (GfPlayComMenuKizunaTalkMessage::IsActive())
	{
		return true;
	}

	if (GfPlayComCollect::GetPtr())
	{
		return true;
	}

	if (GfPlayComFieldTreasureBox::GetPtr())
	{
		return true;
	}

	if (GfPlayComFieldSkill::GetPtr())
	{
		return true;
	}

	if (GfPlayComTalk::GetPtr())
	{
		return true;
	}

	if (GfPlayComEvent::IsActive())
	{
		return true;
	}

	return false;
}

bool GfSequentialPlay::HasCommand(GfPlayComType InType, GfPlayCom* InAfterCommand)
{
	auto Iter = This->Commands.Find(InAfterCommand);

	while (Iter)
	{
		GfPlayCom* IterCommand = *Iter;

		if (IterCommand->IsPendingStart() and IterCommand->GetType() == InType)
		{
			return true;
		}

		++Iter;
	}

	return false;
}

GfSequentialPlay::GfSequentialPlay()
{
}

GfSequentialPlay::~GfSequentialPlay()
{
	while (not Commands.IsEmpty() or not PendingInsertCommands.IsEmpty())
	{
		GfSleepTicks();
	}
}
