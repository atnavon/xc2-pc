#include "GfPcAiAgentField.h"

#include "GfComPropertyPc.h"
#include "GfGamePlayerFormation.h"
#include "GfManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfPcAiBlackboardField.h"
#include "GfPcAiCommon.h"
#include "GfPcAiTaskFieldCheckWarp.h"
#include "GfPcAiTaskFieldCheckWarpWaterDead.h"
#include "GfPcAiTaskFieldFollowBuddyPc.h"
#include "GfPcAiTaskFieldFollowMainPc.h"
#include "GfPcAiTaskFieldFollowTarget.h"
#include "GfPcAiTaskFieldIdle.h"
#include "GfPcAiTaskFieldIdleTurn.h"
#include "GfPcAiTaskFieldJump.h"
#include "GfPcAiTaskFieldRetreat.h"
#include "GfPcAiTaskFieldSensor.h"
#include "GfPcAiTaskFieldWallEscape.h"
#include "GfPcAiTaskFieldWallFall.h"
#include "GfPcAiTaskFieldWallFollow.h"
#include "GfPcAiTaskFieldWallJumpWait.h"
#include "GfPcAiTaskFieldWallPrepare.h"

#include "ai/ParallelNode.h"
#include "ai/SelectorNode.h"
#include "ai/SequenceNode.h"

#include "fw/NaviManager.h"
#include "fw/NaviUtil.h"
#include "fw/ParamList.h"

#include "navi/AccUtil.h"
#include "navi/Obj.h"

static bool IsLocalSteerIgnore(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (Obj->GetPropertyPcComponent())
		{
			return true;
		}
	}

	return false;
}

GfPcAiAgentField::GfPcAiAgentField()
{
}

GfPcAiAgentField::~GfPcAiAgentField()
{
}

void GfPcAiAgentField::Setup(GfComPropertyPc* InPropertyComponent)
{
	bool bMainChar = GfGamePlayerFormation::IsMainChar(InPropertyComponent->GetFormationIndex());

	NaviObj = fw::NaviManager::Get().CreateObj();
	ParamList = GfManager::GetParamList(GfParamList_PcAiField);
	BehaviorTree.BeginSetup(GfPcAiBehaviorNode_COUNT, fw::Mem_Proc);
	BehaviorTree.CreateBlackboard<GfPcAiBlackboardField>();
	BehaviorTree.CreateComposite<ai::ParallelNode>(GfPcAiBehaviorNode_RootSequence, "root_sequence", 3);
	BehaviorTree.CreateTask<GfPcAiTaskFieldSensor>(GfPcAiBehaviorNode_SensorTask, "sensor_task");
	BehaviorTree.CreateComposite<ai::SelectorNode>(GfPcAiBehaviorNode_CheckWarpSelector, "check_warp_selector", 2);
	BehaviorTree.CreateTask<GfPcAiTaskFieldCheckWarp>(GfPcAiBehaviorNode_CheckWarpTask, "check_warp_task");
	BehaviorTree.CreateTask<GfPcAiTaskFieldCheckWarpWaterDead>(GfPcAiBehaviorNode_CheckWarpWaterDeadTask, "check_warp_water_dead_task");
	BehaviorTree.CreateComposite<ai::SelectorNode>(GfPcAiBehaviorNode_MoveSelector, "move_selector", 6);
	BehaviorTree.CreateTask<GfPcAiTaskFieldJump>(GfPcAiBehaviorNode_JumpTask, "jump_task");
	BehaviorTree.CreateComposite<ai::SequenceNode>(GfPcAiBehaviorNode_FollowSequence, "follow_sequence", 2);
	BehaviorTree.CreateTask<GfPcAiTaskFieldFollowTarget>(GfPcAiBehaviorNode_FollowTargetTask, "follow_target_task");

	if (bMainChar)
	{
		BehaviorTree.CreateTask<GfPcAiTaskFieldFollowMainPc>(GfPcAiBehaviorNode_FollowTask, "follow_task");
		BehaviorTree.CreateComposite<ai::SelectorNode>(GfPcAiBehaviorNode_WallSelector, "wall_selector", 5);
		BehaviorTree.CreateTask<GfPcAiTaskFieldWallFall>(GfPcAiBehaviorNode_WallFallTask, "fall_wall_task");
		BehaviorTree.CreateTask<GfPcAiTaskFieldWallJumpWait>(GfPcAiBehaviorNode_WallJumpWaitTask, "wall_jump_wait_task");
		BehaviorTree.CreateTask<GfPcAiTaskFieldWallPrepare>(GfPcAiBehaviorNode_WallPrepareTask, "prepare_wall_task");
		BehaviorTree.CreateTask<GfPcAiTaskFieldWallEscape>(GfPcAiBehaviorNode_WallEscapeTask, "escape_wall_task");
		BehaviorTree.CreateTask<GfPcAiTaskFieldWallFollow>(GfPcAiBehaviorNode_WallFollowTask, "follow_wall_task");
	}
	else
	{
		BehaviorTree.CreateTask<GfPcAiTaskFieldFollowBuddyPc>(GfPcAiBehaviorNode_FollowTask, "follow_task");
		BehaviorTree.CreateTask<GfPcAiTaskFieldRetreat>(GfPcAiBehaviorNode_RetreatTask, "retreat_task");
	}

	BehaviorTree.CreateTask<GfPcAiTaskFieldIdleTurn>(GfPcAiBehaviorNode_IdleTurnTask, "idle_turn_task");
	BehaviorTree.CreateTask<GfPcAiTaskFieldIdle>(GfPcAiBehaviorNode_IdleTask, "idle_task");
	BehaviorTree.EndSetup();

	BehaviorTree.AttachRoot(GfPcAiBehaviorNode_RootSequence);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_RootSequence, GfPcAiBehaviorNode_SensorTask, 0);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_RootSequence, GfPcAiBehaviorNode_CheckWarpSelector, 1);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_CheckWarpSelector, GfPcAiBehaviorNode_CheckWarpTask, 0);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_CheckWarpSelector, GfPcAiBehaviorNode_CheckWarpWaterDeadTask, 1);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_RootSequence, GfPcAiBehaviorNode_MoveSelector, 2);

	if (bMainChar)
	{
		BehaviorTree.AttachComposite(GfPcAiBehaviorNode_MoveSelector, GfPcAiBehaviorNode_WallSelector, 0);
		BehaviorTree.AttachComposite(GfPcAiBehaviorNode_WallSelector, GfPcAiBehaviorNode_WallFallTask, 0);
		BehaviorTree.AttachComposite(GfPcAiBehaviorNode_WallSelector, GfPcAiBehaviorNode_WallPrepareTask, 1);
		BehaviorTree.AttachComposite(GfPcAiBehaviorNode_WallSelector, GfPcAiBehaviorNode_WallJumpWaitTask, 2);
		BehaviorTree.AttachComposite(GfPcAiBehaviorNode_WallSelector, GfPcAiBehaviorNode_WallEscapeTask, 3);
		BehaviorTree.AttachComposite(GfPcAiBehaviorNode_WallSelector, GfPcAiBehaviorNode_WallFollowTask, 4);
	}
	else
	{
		BehaviorTree.AttachComposite(GfPcAiBehaviorNode_MoveSelector, GfPcAiBehaviorNode_RetreatTask, 2);
	}

	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_MoveSelector, GfPcAiBehaviorNode_JumpTask, 1);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_MoveSelector, GfPcAiBehaviorNode_FollowSequence, 3);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_FollowSequence, GfPcAiBehaviorNode_FollowTargetTask, 0);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_FollowSequence, GfPcAiBehaviorNode_FollowTask, 1);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_MoveSelector, GfPcAiBehaviorNode_IdleTurnTask, 4);
	BehaviorTree.AttachComposite(GfPcAiBehaviorNode_MoveSelector, GfPcAiBehaviorNode_IdleTask, 5);

	GfFieldLocalSteerParams LocalSteerParams;

	LocalSteerParams.ObjHandle = InPropertyComponent->GetObjHandle();
	LocalSteerParams.IgnoreCallback.Bind(IsLocalSteerIgnore);

	LocalSteer.Create(LocalSteerParams);
}

void GfPcAiAgentField::Cleanup(GfComPropertyPc* InPropertyComponent)
{
	LocalSteer.Dispose();
	BehaviorTree.Cleanup();

	if (NaviObj)
	{
		if (fw::NaviManager* NaviManager = fw::NaviManager::GetPtr())
		{
			NaviManager->ReleaseObj(NaviObj);
		}

		NaviObj = nullptr;
	}
}

void GfPcAiAgentField::Update(GfComPropertyPc* InPropertyComponent, const fw::UpdateInfo& InUpdateInfo)
{
	InPropertyComponent->ResetInput();

	GfPcAiBlackboardField& Blackboard = BehaviorTree.GetBlackboard().As<GfPcAiBlackboardField>();

	Blackboard.PropertyComponent = InPropertyComponent;
	Blackboard.NaviObj = NaviObj;
	Blackboard.LocalSteer = &LocalSteer;
	Blackboard.UpdateInfo = &InUpdateInfo;

	bool bFollowMove = false;

	if (GfObjHandle FollowObjHandle = GfGamePlayerFormation::GetFollowObjHandle(InPropertyComponent->GetFormationIndex()))
	{
		if (GfObj* FollowObj = GfObjUtil::GetObj(FollowObjHandle))
		{
			if (GfComPropertyPc* PropertyPcComponent = FollowObj->GetPropertyPcComponent())
			{
				if (PropertyPcComponent->IsMove())
				{
					bFollowMove = true;
				}
			}
		}
	}

	if (bFollowMove)
	{
		Blackboard.Flags.Set(GfPcAiBlackboardFieldFlag_FollowMove);
	}
	else
	{
		Blackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_FollowMove);
	}

	if (Blackboard.Flags.Test(GfPcAiBlackboardFieldFlag_WallClimb))
	{
		static const mm::Vec3 RetreatOffsets[] =
		{
			mm::Vec3(-3.0f, 0.0f, -2.0f),
			mm::Vec3(3.0f, 0.0f, -3.0f),
			mm::Vec3(-3.0f, 0.0f, -4.0f),
		};

		mm::Vec3 Offset = RetreatOffsets[InPropertyComponent->GetFormationIndex() / 2];
		mm::Vec3 Front = -mm::Plane::GetNormal(Blackboard.WallPlane);
		mm::Vec3 Up = mm::Vec3::UnitY;
		mm::Vec3 Side = mm::Vec3::Cross(Up, Front);
		mm::Vec3 RetreatPos = Blackboard.WallEnterPos + mm::Mat44::TransformDir(mm::Mat44(Side, Up, Front), Offset);

		if (fw::NaviUtil::TestStraightLine(Blackboard.RetreatPos, InPropertyComponent->GetTransform().Position, RetreatPos, 1.0f, 3.0f) == navi::StraightLineResult_Invalid)
		{
			Blackboard.RetreatPos = InPropertyComponent->GetTransform().Position;
		}
	}

	BehaviorTree.Execute();

	Blackboard.NaviObj = nullptr;
	Blackboard.LocalSteer = nullptr;
	Blackboard.UpdateInfo = nullptr;
	Blackboard.PropertyComponent = nullptr;
}

void GfPcAiAgentField::Activate(GfComPropertyPc* InPropertyComponent)
{
	LocalSteer.Reset();

	if (NaviObj)
	{
		NaviObj->SetActive(true);
	}
}

void GfPcAiAgentField::Deactivate(GfComPropertyPc* InPropertyComponent)
{
	if (NaviObj)
	{
		NaviObj->SetActive(false);
	}
}

bool GfPcAiAgentField::ReceiveMessage(GfComPropertyPc* InPropertyComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	GfPcAiBlackboardField& Blackboard = BehaviorTree.GetBlackboard().As<GfPcAiBlackboardField>();

	Blackboard.PropertyComponent = InPropertyComponent;
	Blackboard.NaviObj = NaviObj;
	Blackboard.UpdateInfo = nullptr;

	bool bResult = false;

	switch (InMsg.Id)
	{
		case GfMsgPcFieldNotifyWallEvent::MessageId:
			ProcMsgPcFieldNotifyWallEvent(InMsg.As<GfMsgPcFieldNotifyWallEvent>());
			bResult = true;
			break;
		case GfMsgPcFieldNotifyWallJumpStart::MessageId:
			ProcMsgPcFieldNotifyWallJumpStart(InMsg.As<GfMsgPcFieldNotifyWallJumpStart>());
			bResult = true;
			break;
		case GfMsgPcFieldNotifyBigJumpStart::MessageId:
			ProcMsgPcFieldNotifyBigJumpStart(InMsg.As<GfMsgPcFieldNotifyBigJumpStart>());
			bResult = true;
			break;
		case GfMsgPcFieldNotifyWaterWarp::MessageId:
			ProcMsgPcFieldNotifyWaterWarp(InMsg.As<GfMsgPcFieldNotifyWaterWarp>());
			bResult = true;
			break;
		case GfMsgPcFieldNotifyWaterWarpBuddy::MessageId:
			ProcMsgPcFieldNotifyWaterWarpBuddy(InMsg.As<GfMsgPcFieldNotifyWaterWarpBuddy>());
			bResult = true;
			break;
	}

	Blackboard.PropertyComponent = nullptr;
	Blackboard.NaviObj = nullptr;
	Blackboard.UpdateInfo = nullptr;

	return bResult;
}

void GfPcAiAgentField::ProcMsgPcFieldNotifyWallEvent(GfMsgPcFieldNotifyWallEvent& InMsg)
{
	GfPcAiBlackboardField& Blackboard = BehaviorTree.GetBlackboard().As<GfPcAiBlackboardField>();

	switch (InMsg.Type)
	{
		case GfPcWallEventType_Enter:
		{
			Blackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_WallFall);
			Blackboard.Flags.Set(GfPcAiBlackboardFieldFlag_WallClimb);

			if (not Blackboard.PropertyComponent->IsWall())
			{
				Blackboard.WallPlane = InMsg.WallPlane;
				Blackboard.WallEnterPos = InMsg.Transform.Position;
			}

			break;
		}
		case GfPcWallEventType_Leave:
		{
			Blackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_WallClimb);
			Blackboard.WallLeavePos = InMsg.Transform.Position;
			Blackboard.WallFollowTransforms.Clear();

			break;
		}
		case GfPcWallEventType_Fall:
		{
			Blackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_WallClimb);
			Blackboard.Flags.Set(GfPcAiBlackboardFieldFlag_WallFall);
			Blackboard.WallFollowTransforms.Clear();

			break;
		}
		case GfPcWallEventType_Move:
		{
			if (Blackboard.WallFollowTransforms.IsFull())
			{
				Blackboard.WallFollowTransforms.PopBack();
			}

			Blackboard.WallFollowTransforms.PushFront(InMsg.Transform);

			break;
		}
	}
}

void GfPcAiAgentField::ProcMsgPcFieldNotifyWallJumpStart(GfMsgPcFieldNotifyWallJumpStart& InMsg)
{
	GfPcAiBlackboardField& Blackboard = BehaviorTree.GetBlackboard().As<GfPcAiBlackboardField>();

	if (Blackboard.PropertyComponent->IsWall())
	{
		Blackboard.PropertyComponent->SetWallJumpInfo(InMsg.Info);

		Blackboard.Flags.Set(GfPcAiBlackboardFieldFlag_WallJump);
	}
}

void GfPcAiAgentField::ProcMsgPcFieldNotifyBigJumpStart(GfMsgPcFieldNotifyBigJumpStart& InMsg)
{
	GfPcAiBlackboardField& Blackboard = BehaviorTree.GetBlackboard().As<GfPcAiBlackboardField>();

	if (Blackboard.PropertyComponent->IsIdle())
	{
		const GfPcAiBigJumpParams* Params = mm::Cast<GfPcAiBigJumpParams>(GetParams(GfParamPcAiField_BigJump));
		GfPcBigJumpInfo BigJumpInfo = *InMsg.Info;

		BigJumpInfo.TargetPosition = GfGamePlayerFormation::CalcFormationPosition(Blackboard.PropertyComponent->GetFormationIndex(), fw::Transform(InMsg.Info->TargetPosition, mm::Quat::Yaw(InMsg.Info->TargetRotation)));

		fw::NaviUtil::TestColiRange(BigJumpInfo.TargetPosition, BigJumpInfo.TargetPosition, 10.0f, 1.0f, 1.0f);

		Blackboard.PropertyComponent->SetBigJumpInfo(&BigJumpInfo);
		Blackboard.Flags.Set(GfPcAiBlackboardFieldFlag_BigJump);
		Blackboard.WaitTime = Params->BaseWaitTime + mm::ThreadRand::Float(Params->WaitTimeRange);
	}
}

void GfPcAiAgentField::ProcMsgPcFieldNotifyWaterWarp(GfMsgPcFieldNotifyWaterWarp& InMsg)
{
	GfPcAiBlackboardField& Blackboard = BehaviorTree.GetBlackboard().As<GfPcAiBlackboardField>();

	if (Blackboard.PropertyComponent->IsWater())
	{
		const GfPcAiWaterWarpParams* Params = mm::Cast<GfPcAiWaterWarpParams>(GetParams(GfParamPcAiField_WaterWarp));
		GfPcWarpInfo WarpInfo = *InMsg.Info;

		WarpInfo.TargetPosition = GfGamePlayerFormation::CalcFormationPosition(Blackboard.PropertyComponent->GetFormationIndex(), fw::Transform(InMsg.Info->TargetPosition, mm::Quat::Yaw(InMsg.Info->TargetRotation)));

		Blackboard.PropertyComponent->SetWarpInfo(&WarpInfo);
		Blackboard.Flags.Set(GfPcAiBlackboardFieldFlag_WaterWarp);
		Blackboard.WaitTime = Params->BaseWaitTime + mm::ThreadRand::Float(Params->WaitTimeRange);
	}
}

void GfPcAiAgentField::ProcMsgPcFieldNotifyWaterWarpBuddy(GfMsgPcFieldNotifyWaterWarpBuddy& InMsg)
{
	GfPcAiBlackboardField& Blackboard = BehaviorTree.GetBlackboard().As<GfPcAiBlackboardField>();

	if (Blackboard.PropertyComponent->IsWater())
	{
		const GfPcAiWaterWarpParams* Params = mm::Cast<GfPcAiWaterWarpParams>(GetParams(GfParamPcAiField_WaterWarp));
		GfPcWarpInfo WarpInfo = *InMsg.Info;

		WarpInfo.TargetPosition = GfGamePlayerFormation::CalcFormationPosition(Blackboard.PropertyComponent->GetFormationIndex(), fw::Transform(InMsg.Info->TargetPosition, mm::Quat::Yaw(InMsg.Info->TargetRotation)));

		Blackboard.PropertyComponent->SetWarpInfo(&WarpInfo);
		Blackboard.Flags.Set(GfPcAiBlackboardFieldFlag_WaterWarpBuddy);
		Blackboard.WaitTime = Params->BaseWaitTime + mm::ThreadRand::Float(Params->WaitTimeRange);
	}
}

const ai::BehaviorTree& GfPcAiAgentField::GetBehaviorTree() const
{
	return BehaviorTree;
}

const void* GfPcAiAgentField::GetParams(uint32 InIndex) const
{
	return ParamList->GetParam(InIndex);
}
