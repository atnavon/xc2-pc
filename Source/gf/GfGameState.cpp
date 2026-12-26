#include "GfGameState.h"

#include "GfEventManager.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"

void GfGameState::Clear()
{
	This->ElapsedStateTime = 0.0f;
}

void GfGameState::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->ElapsedStateTime += InUpdateInfo.ElapsedGameTime;
	This->StateMachine.Update(InUpdateInfo);
}

void GfGameState::SetState(GfGameStateType InState, bool bInKeepReserve)
{
	if (not bInKeepReserve)
	{
		SetStateReserve(GfGameStateType_Control);
	}

	This->StateMachine.SetState(InState);
	This->ElapsedStateTime = 0.0f;
}

void GfGameState::SetStateReserve(GfGameStateType InState)
{
	if (InState == GfGameStateType_None)
	{
		return;
	}

	This->StateReserve = InState;
}

void GfGameState::ClearStateFlags()
{
	This->StateFlags.Clear();
}

void GfGameState::SetStateFlag(GfGameStateFlag InFlags)
{
	This->StateFlags.Set(InFlags);
}

GfGameStateType GfGameState::GetState()
{
	return This->StateMachine.GetState();
}

GfGameStateType GfGameState::GetStateReserve()
{
	return This->StateReserve;
}

bool GfGameState::TestStateFlag(GfGameStateFlag InFlags)
{
	return This->StateFlags.Test(InFlags);
}

GfGameState::GfGameState()
	: StateMachine(GfMem_Program)
{
	StateMachine.BeginSetup(this, GfGameStateType_COUNT);
	StateMachine.AddState<StateInitialize>(GfGameStateType_Initialize);
	StateMachine.AddState<StateDestroy>(GfGameStateType_Destroy);
	StateMachine.AddState<StateControl>(GfGameStateType_Control);
	StateMachine.AddState<StateMapJump>(GfGameStateType_MapJump);
	StateMachine.AddState<StateMapJump>(GfGameStateType_SkipTravel);
	StateMachine.AddState<StatePlayerDead>(GfGameStateType_PlayerDead);
	StateMachine.AddState<StateMenu>(GfGameStateType_Menu);
	StateMachine.AddState<StateWaitEvent>(GfGameStateType_WaitEvent);
	StateMachine.AddState<StateSalvage>(GfGameStateType_Salvage);
	StateMachine.AddState<StateCollect>(GfGameStateType_Collect);
	StateMachine.AddState<StateTreasureBox>(GfGameStateType_TreasureBox);
	StateMachine.AddState<StateMapGimmick>(GfGameStateType_MapGimmick);
	StateMachine.AddState<StateGrave>(GfGameStateType_Grave);
	StateMachine.AddState<StateJump>(GfGameStateType_Jump);
	StateMachine.AddState<StateWarp>(GfGameStateType_Warp);
	StateMachine.AddState<StateGimmickTutorial>(GfGameStateType_GimmickTutorial);
	StateMachine.AddState<StateGimmickCamera>(GfGameStateType_GimmickCamera);
	StateMachine.AddState<StateEvent>(GfGameStateType_Event);
	StateMachine.AddState<StateTalk>(GfGameStateType_Talk);
	StateMachine.AddState<StateGimmickTask>(GfGameStateType_GimmickTask);
	StateMachine.AddState<StateChainAttack>(GfGameStateType_ChainAttack);
	StateMachine.AddState<StateArtsMovie>(GfGameStateType_ArtsMovie);
	StateMachine.AddState<StateResetBlade>(GfGameStateType_ResetBlade);
	StateMachine.EndSetup();
	StateMachine.SetState(GfGameStateType_Initialize);
}

GfGameState::~GfGameState()
{
}

void GfGameState::StateInitialize::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
}

void GfGameState::StateDestroy::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();

	GfEventManager::CallGameState(InPrevState->GetType(), Type);
}

void GfGameState::StateControl::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);

	GfGameUtil::ExecDevelopLevelUp();
	GfEventManager::CallGameState(InPrevState->GetType(), Type);
}

void GfGameState::StateControl::OnUpdate(GfGameState* InManager, const fw::UpdateInfo& InUpdateInfo)
{
}

void GfGameState::StateTalk::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_Talk);

	GfEventManager::CallGameState(InPrevState->GetType(), GetType());
}

void GfGameState::StateMenu::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_Menu);
}

void GfGameState::StateMapJump::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_MapJump);
}

void GfGameState::StatePlayerDead::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
}

void GfGameState::StatePlayerDead::OnLeave(GfGameState* InManager, GfGameStateBase* InNextState)
{
	GfGameState::ClearStateFlags();
}

void GfGameState::StateSalvage::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
}

void GfGameState::StateCollect::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_Collect);
}

void GfGameState::StateTreasureBox::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_TreasureBox);
}

void GfGameState::StateMapGimmick::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_MapGimmick);
}

void GfGameState::StateGrave::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_MapGimmick);
}

void GfGameState::StateJump::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_Jump);
}

void GfGameState::StateWarp::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_Warp);
}

void GfGameState::StateGimmickTutorial::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_GimmickTutorial);
}

void GfGameState::StateGimmickCamera::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Control);
	GfGameState::SetStateFlag(GfGameStateFlag_GimmickCamera);
}

void GfGameState::StateEvent::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameState::ClearStateFlags();
	GfGameState::SetStateFlag(GfGameStateFlag_Event);

	GfEventManager::CallGameState(InPrevState->GetType(), Type);
}

void GfGameState::StateGimmickTask::OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState)
{
	GfGameManager::EnterBattle(false);
}
