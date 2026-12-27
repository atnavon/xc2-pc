#include "GfComBehaviorMob.h"

#include "GfBdat_FLD_MobPop.h"
#include "GfBdat_FLD_NpcMobMotionId.h"
#include "GfComAsm.h"
#include "GfComCollider.h"
#include "GfComTransform.h"
#include "GfEyeBlinkPlugin.h"
#include "GfFootstepPlugin.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjSetupMob.h"
#include "GfObjUtil.h"
#include "GfSmallComDestroyGameObj.h"
#include "GfUtil.h"

#include "bdat/Sheet.h"

#include "fw/ColiMoveObj.h"
#include "fw/NaviManager.h"
#include "fw/NaviUtil.h"
#include "fw/ReferenceFrame.h"

#include "gmk/Obj.h"
#include "gmk/ObjMob.h"
#include "gmk/ObjRoutedMob.h"
#include "gmk/ObjSquadLeader.h"
#include "gmk/Squad.h"
#include "gmk/Util.h"

#include "navi/AccUtil.h"
#include "navi/Obj.h"

GfComBehaviorMob::GfComBehaviorMob()
	: StateMachine(fw::Mem_Proc)
{
}

GfComBehaviorMob::~GfComBehaviorMob()
{
}

void GfComBehaviorMob::Update(const fw::UpdateInfo& InUpdateInfo)
{
	Velocity.X = 0.0f;
	Velocity.Z = 0.0f;

	bool bGravity = false;

	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		bGravity = not ColiObj->TestAttr(fw::ColiObjAttr_Landing) and ColiObj->GetType() != fw::ColiObjType_Static;
	}

	if (bGravity)
	{
		Velocity.Y -= InUpdateInfo.ElapsedGameTime * 9.8f;
	}
	else
	{
		Velocity.Y = 0.0f;
	}

	if (gmk::Util::IsPlayerExist())
	{
		mm::Vec3 DistanceToPlayer = GetPosition() - gmk::Util::GetPlayerPos();

		PlayerDistanceHorzSqr = mm::Vec3::LengthSqrXZ(DistanceToPlayer);
		PlayerDistanceVertSqr = mm::Math::Sqr(DistanceToPlayer.Y);
	}

	if (IsStateCondMatch(GfMobState_Battle))
	{
		SetState(GfMobState_Battle);
	}

	if (GfGameManager::IsBattle() and BattleReaction == GfBattleReaction_Vanish)
	{
		if (not GfObjUtil::TestFlag(GetObjHandle(), GfObjFlag_Out))
		{
			GfSmallComDestroyGameObj::Create(GetObjHandle());
		}
	}

	StateMachine.Update(InUpdateInfo);

	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		ColiObj->SetMoveVector(Velocity * InUpdateInfo.ElapsedGameTime);
	}

	UpdateNaviMeshObj(InUpdateInfo.ElapsedGameTime);

	LookIk.Update(InUpdateInfo.ElapsedRealTime);
	MoveSpeed.Update(InUpdateInfo.ElapsedGameTime);
	StuckMeter.Update(InUpdateInfo.ElapsedGameTime);
	ExecCmdTurn.Update(InUpdateInfo.ElapsedGameTime);
	PluginManager.Update(InUpdateInfo);

	if (GetColiObj() and GetColiObj()->GetType() == fw::ColiObjType_Movable)
	{
		LocalSteer.UpdateCollision(GoalPosition);
	}
	else
	{
		LocalSteer.ClearCollision();
	}

	LocalSteer.Update(InUpdateInfo.ElapsedGameTime);
}

bool GfComBehaviorMob::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgObjGetVelocity::MessageId:
			ProcMsgObjGetVelocity(InSender, InMsg.As<GfMsgObjGetVelocity>());
			return true;
	}

	return GfComBehavior::ReceiveMessage(InSender, InMsg);
}

void GfComBehaviorMob::Cleanup()
{
	GmkRouteNavi = nullptr;

	DisposeNaviMeshObj();
	DisposeFsm();

	PluginManager.Cleanup();
}

void GfComBehaviorMob::Setup()
{
	Cleanup();

	gmk::Obj* GmkObj = GetGmkObj();

	PluginManager.BeginSetup(this, 4);
	PluginManager.RegisterPlugin<GfFootstepPlugin>(true);
	PluginManager.RegisterPlugin<GfEyeBlinkPlugin>(true);
	PluginManager.EndSetup();
	PluginManager.SetPluginActive<GfFootstepPlugin>(true);

	if (GmkObj and gmk::Util::HasEyeBlink(GmkObj))
	{
		PluginManager.SetPluginActive<GfEyeBlinkPlugin>(true);
	}

	if (GmkObj)
	{
		const bdat::Sheet* GmkSheet = GmkObj->GetSheet();
		uint32 GmkId = GmkObj->GetId();

		ReactionRangeSqr = mm::Math::Sqr(FLD_MobPop_ReactionRange(GmkId, GmkSheet));
		ReactionPercent = FLD_MobPop_ReactionPercent(GmkId, GmkSheet);
		ReactionMotionId = FLD_MobPop_ReactionMot(GmkId, GmkSheet);
		BattleReaction = (GfBattleReaction)FLD_MobPop_BattleReaction(GmkId, GmkSheet);

		if (GmkSheet->GetProperty("BattleMot"))
		{
			BattleMotionId = GmkSheet->GetUInt16Check("BattleMot", GmkId);
		}
	}

	CreateNaviMeshObj();
	CreateFsm();
	SetMovable(IsMovable());

	GfFieldMoveSpeedParams MoveSpeedParams;

	MoveSpeedParams.ObjHandle = GetObjHandle();

	MoveSpeed.Create(MoveSpeedParams);

	InitMoveSpeed(0.0f);
	CreateSquadNavi();

	if (gmk::ObjRoutedMob* GmkRoutedMobObj = GmkObj->TryAs<gmk::ObjRoutedMob>())
	{
		GmkRouteNavi = GmkRoutedMobObj->FindRouteNavi(GetObjHandle());
	}

	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		GfFieldStuckMeterParams StuckMeterParams;

		StuckMeterParams.ColiObj = ColiObj;

		StuckMeter.Create(StuckMeterParams);
	}

	GfFieldDepopMeterParams DepopMeterParams;

	DepopMeterParams.ObjHandle = GetObjHandle();

	DepopMeter.Create(DepopMeterParams);

	if (GmkObj)
	{
		GfFieldLookIkParams LookIkParams;

		LookIkParams.ObjHandle = GetObjHandle();
		LookIkParams.Sheet = GmkObj->GetSheet();
		LookIkParams.Id = GmkObj->GetId();

		LookIk.Create(LookIkParams);
	}

	GfFieldLocalSteerParams LocalSteerParams;

	LocalSteerParams.ObjHandle = GetObjHandle();

	if (SquadNavi.GetSquad())
	{
		LocalSteerParams.IgnoreCallback.Bind(this, &GfComBehaviorMob::IsLocalSteerIgnore);
	}

	LocalSteer.Create(LocalSteerParams);

	if (GmkObj->TryAs<gmk::ObjRoutedMob>())
	{
		SetState(GfMobState_Move);
	}
	else
	{
		SetState(GfMobState_Idle);
	}
}

void GfComBehaviorMob::CreateFsm()
{
	DisposeFsm();

	StateMachine.BeginSetup(this, GfMobState_COUNT);
	StateMachine.AddState<StateIdle>(GfMobState_Idle);
	StateMachine.AddState<StateMove>(GfMobState_Move);
	StateMachine.AddState<StateAreaMove>(GfMobState_AreaMove);
	StateMachine.AddState<StateSquadMember>(GfMobState_SquadMember);
	StateMachine.AddState<StateReaction>(GfMobState_Reaction);
	StateMachine.AddState<StateBattle>(GfMobState_Battle);
	StateMachine.EndSetup();
}

void GfComBehaviorMob::DisposeFsm()
{
	StateMachine.Cleanup();
}

void GfComBehaviorMob::CreateNaviMeshObj()
{
	DisposeNaviMeshObj();

	NaviObj = fw::NaviManager::Get().CreateObj();

	if (NaviObj)
	{
		NaviObj->SetLodIndex(0);
		NaviObj->SetActive(true);
	}
}

void GfComBehaviorMob::DisposeNaviMeshObj()
{
	fw::NaviManager::Get().ReleaseObj(NaviObj);

	NaviObj = nullptr;
}

void GfComBehaviorMob::UpdateNaviMeshObj(float InDeltaTime)
{
	if (not NaviObj)
	{
		return;
	}

	if (not NaviObj->IsActive())
	{
		return;
	}

	if (not MoveSpeed.IsValid())
	{
		return;
	}

	NaviObj->SetStartPos(GetPosition());
	NaviObj->SetEndPos(GoalPosition);
	NaviObj->SetMoveSpeed(GetMoveSpeedMps() * InDeltaTime);
}

void GfComBehaviorMob::CreateSquadNavi()
{
	DisposeSquadNavi();

	gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(GetObjHandle());

	if (not GmkObj)
	{
		return;
	}

	gmk::SquadNaviParams SquadNaviParams;

	if (gmk::ObjMob* GmkMobObj = GmkObj->TryAs<gmk::ObjMob>())
	{
		SquadNaviParams.Squad = GmkMobObj->GetSquad();
	}
	else if (gmk::ObjRoutedMob* GmkRoutedMobObj = GmkObj->TryAs<gmk::ObjRoutedMob>())
	{
		SquadNaviParams.Squad = GmkRoutedMobObj->GetSquad();
	}
	else
	{
		return;
	}

	SquadNaviParams.GameObjHandle = GetObjHandle();

	if (SquadNaviParams.Squad and SquadNaviParams.GameObjHandle)
	{
		SquadNavi.Create(SquadNaviParams);
	}
}

void GfComBehaviorMob::DisposeSquadNavi()
{
	SquadNavi.Dispose();
}

bool GfComBehaviorMob::SetState(GfMobState InState)
{
	if (StateMachine.GetState() == InState)
	{
		return false;
	}

	StateMachine.SetState(InState);

	return true;
}

void GfComBehaviorMob::SetMovable(bool bInEnable)
{
	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		ColiObj->SetType(bInEnable ? fw::ColiObjType_Movable : fw::ColiObjType_Static);
		ColiObj->SetPriority(bInEnable ? GfColiPrio_MovableMob : GfColiPrio_StaticMob);
		ColiObj->SetState(fw::ColiObjState_CollisionChar, true);
		ColiObj->SetState(fw::ColiObjState_CollisionGround, bInEnable);

		if (ColiObj->GetShape().Type == fw::ColiShapeType_Data)
		{
			ColiObj->SetPriority(GfColiPrio_StaticMob);
		}
	}

	if (NaviObj)
	{
		NaviObj->SetActive(bInEnable);
	}
}

void GfComBehaviorMob::InitMoveSpeed(float InDuration)
{
	MoveSpeed.SetSpeedKmph(MoveSpeed.GetSpeedMin() * (GfObjUtil::GetSetupMob(GetObjHandle())->MotionSpeed / 100.0f), InDuration);
}

void GfComBehaviorMob::MoveToGoal(const fw::UpdateInfo& InUpdateInfo)
{
	mm::Vec3 Position = GetPosition();
	mm::Vec3 MoveDir;

	if (not GfGameUtil::GetNaviMoveVec(MoveDir, NaviObj))
	{
		MoveDir = GoalPosition - Position;
	}

	MoveDir = mm::Vec3::Normalize(MoveDir);

	mm::Vec3 MoveVelocity = MoveDir * GetMoveSpeedMps();

	Velocity.X = MoveVelocity.X;
	Velocity.Z = MoveVelocity.Z;

	if (LocalSteer.IsValid())
	{
		Velocity = LocalSteer.Apply(Velocity);
	}

	fw::ReferenceFrame* Frame = GetObj()->GetTransformComponent()->GetFrame();
	mm::Vec3 PrevDir = mm::Quat::Rotate(Frame->GetWorldRotation(), mm::Vec3::UnitZ);
	float PrevYaw = mm::Math::ATan2(PrevDir.X, PrevDir.Z);
	float TargetYaw = mm::Math::ATan2(Velocity.X, Velocity.Z);
	float Yaw = PrevYaw + mm::Math::NormalizeRotation(TargetYaw - PrevYaw) * mm::Math::RateAlpha(0.1f, ml::TimeToFrame(InUpdateInfo.ElapsedRealTime));

	Frame->SetWorldRotation(mm::Quat::Yaw(Yaw));
}

void GfComBehaviorMob::ExecTurnCmd(float InYaw)
{
	GfFieldExecCmdTurnParams Params;

	Params.ObjHandle = GetObjHandle();
	Params.TargetYaw = InYaw;

	if (LocalSteer.IsValid())
	{
		Params.TargetYaw += LocalSteer.GetAngle();
	}

	ExecCmdTurn.Setup(Params);
}

void GfComBehaviorMob::ExecTurnCmdToGoal()
{
	mm::Vec3 NaviMoveVec;

	if (GfGameUtil::GetNaviMoveVec(NaviMoveVec, NaviObj))
	{
		ExecTurnCmdToPos(GetPosition() + NaviMoveVec);
	}
	else
	{
		ExecTurnCmdToPos(GoalPosition);
	}
}

void GfComBehaviorMob::ExecTurnCmdToPos(const mm::Vec3& InPosition)
{
	mm::Vec3 MoveVec = InPosition - GetPosition();
	float Yaw = mm::Math::ATan2(MoveVec.X, MoveVec.Z);

	ExecTurnCmd(Yaw);
}

void GfComBehaviorMob::ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg)
{
	InMsg.Velocity = Velocity;
}

float GfComBehaviorMob::GetMoveSpeedMps() const
{
	return MoveSpeed.GetSpeedMps() * GfObjUtil::GetSetupMob(GetObjHandle())->Scale.X;
}

GfMobState GfComBehaviorMob::GetNextState()
{
	if (IsStateCondMatch(GfMobState_SquadMember))
	{
		return GfMobState_SquadMember;
	}

	if (IsStateCondMatch(GfMobState_Reaction))
	{
		return GfMobState_Reaction;
	}

	if (IsStateCondMatch(GfMobState_AreaMove))
	{
		return GfMobState_AreaMove;
	}

	if (IsStateCondMatch(GfMobState_Move))
	{
		if (gmk::Obj* GmkObj = GetGmkObj())
		{
			if (mm::Vec3::DistanceSqrXZ(GmkObj->GetPosition(), GetPosition()) > MM_SMALL_FLOAT)
			{
				return GfMobState_Move;
			}
		}
	}

	return GfMobState(-1);
}

gmk::Obj* GfComBehaviorMob::GetGmkObj() const
{
	return gmk::Util::GetBoundGameObj(GetObjHandle());
}

fw::ColiMoveObj* GfComBehaviorMob::GetColiObj() const
{
	if (GfComCollider* ColliderComponent = GetObj()->GetColliderComponent())
	{
		return mm::RTTI::Cast<fw::ColiMoveObj>(ColliderComponent->GetColiObj(0));
	}

	return nullptr;
}

const mm::Vec3& GfComBehaviorMob::GetPosition() const
{
	return GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldPosition();
}

const mm::Quat& GfComBehaviorMob::GetRotation() const
{
	return GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldRotation();
}

const fw::Transform& GfComBehaviorMob::GetTransform() const
{
	return GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldTransform();
}

bool GfComBehaviorMob::IsStateCondMatch(GfMobState InState)
{
	switch (InState)
	{
		case GfMobState_Idle:
		{
			return true;
		}
		case GfMobState_Move:
		{
			return GmkRouteNavi != nullptr;
		}
		case GfMobState_AreaMove:
		{
			if (gmk::ObjMob* GmkMobObj = GetGmkObj()->TryAs<gmk::ObjMob>())
			{
				return GmkMobObj->IsAreaShape();
			}

			break;
		}
		case GfMobState_SquadMember:
		{
			return IsSquadMember();
		}
		case GfMobState_Reaction:
		{
			if (IsReactionRange())
			{
				if (bReaction)
				{
					return false;
				}

				bReaction = true;

				return ReactionPercent > mm::ThreadRand::IntExc(100);
			}
			else
			{
				bReaction = false;
			}

			break;
		}
		case GfMobState_Battle:
		{
			if (GfGameManager::IsBattle() and gmk::Util::IsPlayerExist())
			{
				if (BattleReaction != GfBattleReaction_Flee and not BattleMotionId)
				{
					return false;
				}

				return mm::Vec3::DistanceSqr(gmk::Util::GetPlayerPos(), GfObjAcc(GetObjHandle()).GetWorldTransform().Position) <= mm::Math::Sqr(25.0f);
			}

			break;
		}
	}

	return false;
}

bool GfComBehaviorMob::IsLocalSteerIgnore(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComBehaviorMob* BehaviorComponent = Obj->GetBehaviorMobComponent())
		{
			if (gmk::Squad* Squad = BehaviorComponent->SquadNavi.GetSquad())
			{
				if (Squad == SquadNavi.GetSquad())
				{
					if (gmk::ObjSquadLeader* GmkSquadLeaderObj = Squad->GetSquadLeader())
					{
						if (GmkSquadLeaderObj->IsFormation())
						{
							return true;
						}
					}
				}
			}
		}
	}

	return false;
}

bool GfComBehaviorMob::IsSquadMember() const
{
	return SquadNavi.IsMember();
}

bool GfComBehaviorMob::IsMovable() const
{
	if (not IsTurnEnd())
	{
		return false;
	}

	fw::ColiMoveObj* ColiObj = GetColiObj();

	if (not ColiObj)
	{
		return false;
	}

	if (ColiObj->GetType() == fw::ColiObjType_Static)
	{
		return false;
	}

	if (not GmkRouteNavi and not SquadNavi.IsMember())
	{
		if (gmk::Obj* GmkObj = GetGmkObj())
		{
			if (not GmkObj->IsAreaShape())
			{
				return false;
			}
		}
	}

	return true;
}

bool GfComBehaviorMob::IsTurnEnd() const
{
	return ExecCmdTurn.IsEnd();
}

bool GfComBehaviorMob::IsArrivedToGoal() const
{
	if (LocalSteer.IsTimeoutCollide())
	{
		return true;
	}

	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		float AcceptanceHeight;
		float AcceptanceRadius;
		const fw::ColiShape& Shape = ColiObj->GetShape();

		if (Shape.Type == fw::ColiShapeType_Char)
		{
			AcceptanceRadius = Shape.Char.Radius;
			AcceptanceHeight = Shape.Char.Height;
		}
		else
		{
			mm::Vec3 BoundsMin;
			mm::Vec3 BoundsMax;

			ColiObj->GetAABB(BoundsMin, BoundsMax);

			AcceptanceRadius = mm::Vec3::LengthXZ(BoundsMax - BoundsMin) * 0.5f;
			AcceptanceHeight = BoundsMax.Y - BoundsMin.Y;
		}

		mm::Vec3 Position = GetPosition();

		if ((GoalPosition.Y - Position.Y) > AcceptanceHeight)
		{
			return false;
		}

		if (mm::Vec3::DistanceSqrXZ(Position, GoalPosition) > mm::Math::Sqr(AcceptanceRadius))
		{
			return false;
		}

		return true;
	}

	return false;
}

bool GfComBehaviorMob::IsReactionRange() const
{
	if (gmk::Util::IsPlayerExist())
	{
		if (ReactionRangeSqr > 0.0f and ReactionMotionId and ReactionPercent)
		{
			if (PlayerDistanceHorzSqr <= ReactionRangeSqr and PlayerDistanceVertSqr < 4.0f)
			{
				return true;
			}
		}
	}

	return false;
}

void GfComBehaviorMob::StateIdle::OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState)
{
	if (InPrevState)
	{
		GfUtil::ExecEndSchedule(InBehaviorComponent->GetObj());
	}

	const char* AsmState = nullptr;

	if (GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent())
	{
		AsmState = AsmComponent->GetState();
	}

	GfObjSetupMob* ObjSetup = GfObjUtil::GetSetupMob(InBehaviorComponent->GetObjHandle());

	if (not AsmState or not mm::String::Equals(AsmState, ObjSetup->AsmState))
	{
		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = ObjSetup->AsmState;
		ExecCmdParams.Command[0] = 'C';

		ExecCmd.Setup(ExecCmdParams);
	}
}

void GfComBehaviorMob::StateIdle::OnLeave(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InNextState)
{
	GfUtil::ExecEndSchedule(InBehaviorComponent->GetObj());
}

void GfComBehaviorMob::StateIdle::OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (ExecCmd.IsValid())
	{
		ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

		if (not ExecCmd.IsEnd())
		{
			return;
		}

		if (ExecCmd.IsEndNow())
		{
			InBehaviorComponent->SetMovable(false);
		}
	}

	GfMobState NextState = InBehaviorComponent->GetNextState();

	if (NextState != -1)
	{
		SwitchState(NextState);
	}
}

void GfComBehaviorMob::StateMove::OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState)
{
	GfUtil::ExecEndSchedule(InBehaviorComponent->GetObj());

	InBehaviorComponent->SetMovable(true);

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateMove::SeqUpdateMove;
}

void GfComBehaviorMob::StateMove::OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (InBehaviorComponent->IsSquadMember())
	{
		SwitchState(GfMobState_SquadMember);

		return;
	}

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorMob::StateMove::SeqUpdateMove(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	mm::Vec3 Position = InBehaviorComponent->GetPosition();

	if (InBehaviorComponent->GmkRouteNavi)
	{
		InBehaviorComponent->LocalSteer.UpdateGmkRouteNavi(*InBehaviorComponent->GmkRouteNavi, Position);

		if (InBehaviorComponent->GmkRouteNavi->IsValid())
		{
			InBehaviorComponent->GmkRouteNavi->Update(Position);

			if (InBehaviorComponent->GmkRouteNavi->IsValidGoalPoint())
			{
				InBehaviorComponent->GoalPosition = InBehaviorComponent->GmkRouteNavi->GetGoalPosition();
			}
		}
	}
	else
	{
		if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
		{
			InBehaviorComponent->GoalPosition = GmkObj->GetPosition();
		}

		if (mm::Vec3::DistanceSqr(Position, InBehaviorComponent->GoalPosition) < 0.1f)
		{
			InBehaviorComponent->GetObj()->GetTransformComponent()->GetFrame()->SetWorldPosition(InBehaviorComponent->GoalPosition);

			SwitchState(GfMobState_Idle);

			return;
		}
	}

	InBehaviorComponent->ExecTurnCmdToGoal();

	if (InBehaviorComponent->IsTurnEnd())
	{
		InBehaviorComponent->MoveToGoal(InUpdateInfo);
	}
	else
	{
		InBehaviorComponent->SetMovable(false);

		UpdateFunc = &StateMove::SeqWaitTurnEnd;
	}
}

void GfComBehaviorMob::StateMove::SeqWaitTurnEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	InBehaviorComponent->SetMovable(true);

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateMove::SeqUpdateMove;
}

void GfComBehaviorMob::StateAreaMove::OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState)
{
	if (not InBehaviorComponent->IsStateCondMatch(GfMobState_AreaMove))
	{
		SwitchState(GfMobState_Idle);

		return;
	}

	UpdateFunc = &StateAreaMove::SeqInitGoalPos;
}

void GfComBehaviorMob::StateAreaMove::OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorMob::StateAreaMove::SeqInitGoalPos(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
	{
		mm::Vec3 GoalPosition = GmkObj->GetPositionInShape(false);

		if (GmkObj->GetPositionSnapToGround(GoalPosition, GoalPosition, true))
		{
			float StartUp = InBehaviorComponent->NaviObj->GetStartUp();
			float StartDown = InBehaviorComponent->NaviObj->GetStartDown();
			float StartRadius = InBehaviorComponent->NaviObj->GetStartRadius();
			float StartSearchRadius = InBehaviorComponent->NaviObj->GetStartSearchRadius();
			float GoalUpDown = GmkObj->GetScale().Y * 0.5f;

			if (fw::NaviUtil::TestPath(InBehaviorComponent->GetPosition(), StartUp, StartDown, StartRadius, StartSearchRadius, GoalPosition, GoalUpDown, GoalUpDown, 0.1f, 0.0f) == navi::PathResult_Valid)
			{
				InBehaviorComponent->SetMovable(true);

				InBehaviorComponent->GoalPosition = GoalPosition;

				InBehaviorComponent->ExecTurnCmdToPos(GoalPosition);

				UpdateFunc = &StateAreaMove::SeqWaitTurnEnd;
			}
		}
	}
}

void GfComBehaviorMob::StateAreaMove::SeqWaitTurnEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateAreaMove::SeqMoveToGoal;
}

void GfComBehaviorMob::StateAreaMove::SeqMoveToGoal(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (GfGameUtil::CanGetNaviMoveVec(InBehaviorComponent->NaviObj))
	{
		if (InBehaviorComponent->IsArrivedToGoal())
		{
			InBehaviorComponent->MoveSpeed.SetSpeedKmph(InBehaviorComponent->MoveSpeed.GetSpeedMin(), 0.5f);

			GfFieldExecCmdParams ExecCmdParams;

			ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
			ExecCmdParams.Command = "C_walkend";

			ExecCmd.Setup(ExecCmdParams);

			UpdateFunc = &StateAreaMove::SeqWaitMoveEnd;
		}

		InBehaviorComponent->MoveToGoal(InUpdateInfo);
	}
	else
	{
		UpdateFunc = &StateAreaMove::SeqInitGoalPos;
	}
}

void GfComBehaviorMob::StateAreaMove::SeqWaitMoveEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	IdleDuration = mm::ThreadRand::Float(3.0f, 5.0f);
	IdleElapsed = 0.0f;

	InBehaviorComponent->SetMovable(false);

	UpdateFunc = &StateAreaMove::SeqIdle;
}

void GfComBehaviorMob::StateAreaMove::SeqIdle(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	IdleElapsed += InUpdateInfo.ElapsedGameTime;

	if (IdleElapsed >= IdleDuration)
	{
		UpdateFunc = &StateAreaMove::SeqInitGoalPos;
	}
}

void GfComBehaviorMob::StateSquadMember::OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState)
{
	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateSquadMember::SeqUpdateMove;

	InBehaviorComponent->SetMovable(true);
}

void GfComBehaviorMob::StateSquadMember::OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsSquadMember())
	{
		InBehaviorComponent->InitMoveSpeed(0.5f);

		SwitchState(GfMobState_Idle);

		return;
	}

	mm::Vec3 GoalPosition;
	float GoalRotation;

	if (InBehaviorComponent->SquadNavi.GetGoalPosRot(GoalPosition, GoalRotation))
	{
		float Distance = mm::Vec3::DistanceXZ(InBehaviorComponent->GoalPosition, GoalPosition);

		InBehaviorComponent->GoalPosition = GoalPosition;

		bMoving = Distance >= 0.0001f;

		ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

		UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
	}
}

void GfComBehaviorMob::StateSquadMember::SeqUpdateMove(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not ExecCmd.IsEnd())
	{
		return;
	}

	float GoalDistance = mm::Vec3::DistanceXZ(InBehaviorComponent->GetPosition(), InBehaviorComponent->GoalPosition);

	if (GoalDistance < GoalAcceptanceRadius)
	{
		if (bMoving)
		{
			InBehaviorComponent->MoveSpeed.SetSpeedKmph(InBehaviorComponent->MoveSpeed.GetSpeedMin() * mm::Math::Max((GoalDistance - 0.1f) / GoalAcceptanceRadius, 0.0f), 0.5f);
			InBehaviorComponent->MoveToGoal(InUpdateInfo);
		}
		else
		{
			GfFieldExecCmdParams ExecCmdParams;

			ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
			ExecCmdParams.Command = "C_idle";

			ExecCmd.Setup(ExecCmdParams);

			UpdateFunc = &StateSquadMember::SeqUpdateIdle;

			InBehaviorComponent->InitMoveSpeed(0.5f);
			InBehaviorComponent->SetMovable(false);
		}
	}
	else
	{
		float Alpha = mm::Math::Alpha(mm::Math::Min(GoalDistance, 1.0f), GoalAcceptanceRadius, 1.0f);

		InBehaviorComponent->MoveSpeed.SetSpeedKmph(mm::Math::Lerp(InBehaviorComponent->MoveSpeed.GetSpeedMin(), InBehaviorComponent->MoveSpeed.GetSpeedMax(), Alpha), 0.5f);
		InBehaviorComponent->MoveToGoal(InUpdateInfo);
	}
}

void GfComBehaviorMob::StateSquadMember::SeqUpdateIdle(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	float GoalDistance = mm::Vec3::DistanceXZ(InBehaviorComponent->GetPosition(), InBehaviorComponent->GoalPosition);

	if (GoalDistance < GoalAcceptanceRadius)
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateSquadMember::SeqUpdateMove;

	InBehaviorComponent->SetMovable(true);
}

void GfComBehaviorMob::StateReaction::OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState)
{
	UpdateFunc = &StateReaction::SeqTurnToPc;
}

void GfComBehaviorMob::StateReaction::OnLeave(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InNextState)
{
}

void GfComBehaviorMob::StateReaction::OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorMob::StateReaction::SeqTurnToPc(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not gmk::Util::IsPlayerExist())
	{
		return;
	}

	InBehaviorComponent->SetMovable(false);
	InBehaviorComponent->ExecTurnCmdToPos(gmk::Util::GetPlayerPos());

	UpdateFunc = &StateReaction::SeqWaitTurnToPcEnd;
}

void GfComBehaviorMob::StateReaction::SeqWaitTurnToPcEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = FLD_NpcMobMotionId_cmdName(InBehaviorComponent->ReactionMotionId);

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateReaction::SeqUpdateMove;
}

void GfComBehaviorMob::StateReaction::SeqUpdateMove(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (InBehaviorComponent->IsReactionRange())
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = FLD_NpcMobMotionId_cmdName(InBehaviorComponent->ReactionMotionId);
	ExecCmdParams.Command[ExecCmdParams.Command.GetLength() - 1] = '2';

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateReaction::SeqTurnToPrev;
}

void GfComBehaviorMob::StateReaction::SeqTurnToPrev(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not ExecCmd.IsEnd())
	{
		return;
	}

	mm::Vec3 TurnToPosition = mm::Vec3::Zero;

	if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
	{
		TurnToPosition = GmkObj->GetPosition() + mm::Quat::Rotate(mm::Quat::YawPitchRoll(GmkObj->GetRotation()), mm::Vec3::UnitZ);
	}

	InBehaviorComponent->ExecTurnCmdToPos(TurnToPosition);

	UpdateFunc = &StateReaction::SeqWaitTurnToPrevEnd;
}

void GfComBehaviorMob::StateReaction::SeqWaitTurnToPrevEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	SwitchState(GfMobState_Idle);
}

void GfComBehaviorMob::StateBattle::OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState)
{
	InBehaviorComponent->SetMovable(true);

	if (InBehaviorComponent->BattleMotionId)
	{
		UpdateFunc = &StateBattle::SeqApplyBattleMot;
	}
	else
	{
		UpdateFunc = &StateBattle::SeqTurnPc;
	}

	MoveElapsed = 0.0f;
}

void GfComBehaviorMob::StateBattle::OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

bool GfComBehaviorMob::StateBattle::FindGoalPos(mm::Vec3& OutPosition, GfComBehaviorMob* InBehaviorComponent)
{
	if (not gmk::Util::IsPlayerExist())
	{
		return false;
	}

	const mm::Vec3& Position = InBehaviorComponent->GetPosition();

	OutPosition = Position + mm::Vec3::Normalize(Position - gmk::Util::GetPlayerPos()) * 100.0f;

	return true;
}

void GfComBehaviorMob::StateBattle::SeqApplyBattleMot(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = FLD_NpcMobMotionId_cmdName(InBehaviorComponent->BattleMotionId);

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateBattle::SeqUpdateBattleMot;
}

void GfComBehaviorMob::StateBattle::SeqUpdateBattleMot(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameManager::IsBattle())
	{
		return;
	}

	SwitchState(GfMobState_Idle);
}

void GfComBehaviorMob::StateBattle::SeqTurnPc(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	mm::Vec3 GoalPosition;

	if (FindGoalPos(GoalPosition, InBehaviorComponent))
	{
		InBehaviorComponent->GoalPosition = GoalPosition;
		InBehaviorComponent->ExecTurnCmdToPos(GoalPosition);

		UpdateFunc = &StateBattle::SeqWaitTurnEnd;
	}
}

void GfComBehaviorMob::StateBattle::SeqWaitTurnEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateBattle::SeqUpdateMove;
}

void GfComBehaviorMob::StateBattle::SeqUpdateMove(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (ExecCmd.IsEndNow())
	{
		InBehaviorComponent->MoveSpeed.SetSpeedKmph(InBehaviorComponent->MoveSpeed.GetSpeedMax(), 1.0f);
		InBehaviorComponent->SetMovable(true);
	}

	if (not GfGameManager::IsBattle())
	{
		InBehaviorComponent->MoveSpeed.SetSpeedKmph(InBehaviorComponent->MoveSpeed.GetSpeedMin(), 1.0f);

		SwitchState(GfMobState_Move);

		return;
	}

	if (InBehaviorComponent->BattleReaction == GfBattleReaction_Flee)
	{
		mm::Vec3 GoalPosition;

		if (FindGoalPos(GoalPosition, InBehaviorComponent))
		{
			InBehaviorComponent->GoalPosition = GoalPosition;
		}

		InBehaviorComponent->MoveToGoal(InUpdateInfo);

		MoveElapsed += InUpdateInfo.ElapsedGameTime;

		if (MoveElapsed > 2.0f)
		{
			GfSmallComDestroyGameObj::Create(InBehaviorComponent->GetObjHandle());
		}
	}
}
