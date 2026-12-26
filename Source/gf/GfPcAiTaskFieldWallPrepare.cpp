#include "GfPcAiTaskFieldWallPrepare.h"

#include "GfComPropertyPc.h"

#include "navi/Obj.h"

GfPcAiTaskFieldWallPrepare::GfPcAiTaskFieldWallPrepare(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldWallPrepare::~GfPcAiTaskFieldWallPrepare()
{
}

bool GfPcAiTaskFieldWallPrepare::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (InBlackboard.PropertyComponent->IsWall())
	{
		return false;
	}

	if (not InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_WallClimb))
	{
		return false;
	}

	return true;
}

void GfPcAiTaskFieldWallPrepare::Update(GfPcAiBlackboardField& InBlackboard)
{
	Blackboard = &InBlackboard;

	StateMachine->Update(*InBlackboard.UpdateInfo);

	Blackboard = nullptr;
}

void GfPcAiTaskFieldWallPrepare::OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive)
{
	if (not bInActive)
	{
		Blackboard = &InBlackboard;

		StateMachine->SetState(GfPcAiFieldWallState_Wait);

		Blackboard = nullptr;
	}
}

void GfPcAiTaskFieldWallPrepare::OnSetup(GfPcAiBlackboardField& InBlackboard)
{
	StateMachine = mm::UniquePtr<ai::Fsm<GfPcAiFieldWallStateBase>>::New(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);

	StateMachine->BeginSetup(&Blackboard, GfPcAiFieldWallState_COUNT);
	StateMachine->AddState<StateWait>(GfPcAiFieldWallState_Wait);
	StateMachine->AddState<StatePrepare>(GfPcAiFieldWallState_Prepare);
	StateMachine->AddState<StateAdsorption>(GfPcAiFieldWallState_Adsorption);
	StateMachine->EndSetup();

	Blackboard = &InBlackboard;

	StateMachine->SetState(GfPcAiFieldWallState_Wait);

	Blackboard = nullptr;
}

void GfPcAiTaskFieldWallPrepare::OnCleanup(GfPcAiBlackboardField& InBlackboard)
{
	Blackboard = &InBlackboard;

	StateMachine->Cleanup();

	Blackboard = nullptr;
	StateMachine = nullptr;
}

void GfPcAiTaskFieldWallPrepare::StateWait::OnUpdate(GfPcAiBlackboardField** InBlackboard, const fw::UpdateInfo& InUpdateInfo)
{
	GfPcAiBlackboardField& Blackboard = **InBlackboard;
	mm::Vec3 PreparePos = Blackboard.PropertyComponent->CalcAiWallPreparePosition(Blackboard.WallEnterPos, Blackboard.WallPlane);

	if (Blackboard.PropertyComponent->IsEnableAiWallAdsorptionStart(Blackboard.WallEnterPos, PreparePos))
	{
		SwitchState(GfPcAiFieldWallState_Adsorption);

		return;
	}

	if (Blackboard.PropertyComponent->IsEnableAiWallPrepare())
	{
		SwitchState(GfPcAiFieldWallState_Prepare);

		return;
	}

	Blackboard.PropertyComponent->SetInputAiIdle();
}

void GfPcAiTaskFieldWallPrepare::StatePrepare::OnEnter(GfPcAiBlackboardField** InBlackboard, GfPcAiFieldWallStateBase* InPrevState)
{
	GfPcAiBlackboardField& Blackboard = **InBlackboard;
	mm::Vec3 PreparePos = Blackboard.PropertyComponent->CalcAiWallPreparePosition(Blackboard.WallEnterPos, Blackboard.WallPlane);

	Blackboard.NaviObj->SetAcceptanceRadius(0.0f);
	Blackboard.NaviObj->SetStartPos(Blackboard.PropertyComponent->GetTransform().Position);
	Blackboard.NaviObj->SetEndPos(PreparePos);
}

void GfPcAiTaskFieldWallPrepare::StatePrepare::OnUpdate(GfPcAiBlackboardField** InBlackboard, const fw::UpdateInfo& InUpdateInfo)
{
	GfPcAiBlackboardField& Blackboard = **InBlackboard;
	mm::Vec3 PreparePos = Blackboard.PropertyComponent->CalcAiWallPreparePosition(Blackboard.WallEnterPos, Blackboard.WallPlane);

	if (Blackboard.PropertyComponent->IsEnableAiWallAdsorptionStart(Blackboard.WallEnterPos, PreparePos))
	{
		SwitchState(GfPcAiFieldWallState_Adsorption);

		return;
	}

	if (Blackboard.PropertyComponent->IsAiWallPreparePosition(PreparePos))
	{
		Blackboard.PropertyComponent->SetInputAiIdle();
	}
	else
	{
		Blackboard.PropertyComponent->SetInputAiFollow(Blackboard.NaviObj, mm::Vec3::DistanceXZ(Blackboard.PropertyComponent->GetTransform().Position, PreparePos));
	}

	Blackboard.NaviObj->SetAcceptanceRadius(0.0f);
	Blackboard.NaviObj->SetStartPos(Blackboard.PropertyComponent->GetTransform().Position);
	Blackboard.NaviObj->SetEndPos(PreparePos);
}

void GfPcAiTaskFieldWallPrepare::StateAdsorption::OnEnter(GfPcAiBlackboardField** InBlackboard, GfPcAiFieldWallStateBase* InPrevState)
{
	GfPcAiBlackboardField& Blackboard = **InBlackboard;

	Blackboard.NaviObj->SetAcceptanceRadius(0.0f);
	Blackboard.NaviObj->SetStartPos(Blackboard.PropertyComponent->GetTransform().Position);
	Blackboard.NaviObj->SetEndPos(Blackboard.WallEnterPos);

	Blackboard.PropertyComponent->SetWallEnable(true);
}

void GfPcAiTaskFieldWallPrepare::StateAdsorption::OnLeave(GfPcAiBlackboardField** InBlackboard, GfPcAiFieldWallStateBase* InNextState)
{
	GfPcAiBlackboardField& Blackboard = **InBlackboard;

	Blackboard.PropertyComponent->SetWallEnable(false);
}

void GfPcAiTaskFieldWallPrepare::StateAdsorption::OnUpdate(GfPcAiBlackboardField** InBlackboard, const fw::UpdateInfo& InUpdateInfo)
{
	GfPcAiBlackboardField& Blackboard = **InBlackboard;

	Blackboard.PropertyComponent->SetInputAiFollow(Blackboard.NaviObj, mm::Vec3::DistanceXZ(Blackboard.PropertyComponent->GetTransform().Position, Blackboard.WallEnterPos));

	Blackboard.NaviObj->SetAcceptanceRadius(0.0f);
	Blackboard.NaviObj->SetStartPos(Blackboard.PropertyComponent->GetTransform().Position);
	Blackboard.NaviObj->SetEndPos(Blackboard.WallEnterPos);
}
