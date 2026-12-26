#include "GfPlayComState.h"

#include "GfGameState.h"
#include "GfSequentialPlay.h"

GfPlayComState* GfPlayComState::Create(GfGameStateType InState, bool bInInsertMode)
{
	return mm::New<GfPlayComState>(MM_TAG_ALLOC(GfMem_Program), InState, bInInsertMode);
}

GfPlayComState::GfPlayComState(GfGameStateType InState, bool bInInsertMode)
	: GfPlayCom(GfPlayComType_State, true)
{
	bInsertMode = bInInsertMode;
	State = InState;

	if (not bInInsertMode or GfGameState::GetStateReserve() == GfGameStateType_Control)
	{
		GfGameState::SetStateReserve(InState);
	}
}

void GfPlayComState::Start()
{
	if (State != GfGameStateType_None)
	{
		GfSequentialPlay::ExecPushState(State);
	}
	else
	{
		GfSequentialPlay::ExecPopState();
	}
}

GfGameStateType GfPlayComState::GetState() const
{
	return State;
}
