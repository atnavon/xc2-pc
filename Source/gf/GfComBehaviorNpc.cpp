#include "GfComBehaviorNpc.h"

#include "GfBdat_EVT_listTlk01.h"
#include "GfBdat_FLD_BladePop.h"
#include "GfBdat_FLD_NpcMobMotionId.h"
#include "GfBdat_FLD_NpcPop.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfComAsm.h"
#include "GfComCollider.h"
#include "GfComModel.h"
#include "GfComTransform.h"
#include "GfDataBlade.h"
#include "GfDataDevelop.h"
#include "GfDataFlags.h"
#include "GfDataMap.h"
#include "GfDataMenu.h"
#include "GfDataNpc.h"
#include "GfEyeBlinkPlugin.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfLipSyncPlugin.h"
#include "GfMenuCallContext.h"
#include "GfMenuObjTargetInfo.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjSetupNpc.h"
#include "GfObjUtil.h"
#include "GfPcCommon.h"
#include "GfPlayComTalk.h"
#include "GfPlayFactory.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComAddDevelop.h"
#include "GfSmallComDestroyGameObj.h"
#include "GfUtil.h"

#include "bdat/Sheet.h"

#include "fw/ColiMoveObj.h"
#include "fw/NaviManager.h"
#include "fw/NaviUtil.h"
#include "fw/ReferenceFrame.h"

#include "gmk/Obj.h"
#include "gmk/ObjBattleChallengePortal.h"
#include "gmk/ObjBlade.h"
#include "gmk/ObjRoutedNpc.h"
#include "gmk/RouteNavi.h"
#include "gmk/Util.h"

#include "navi/AccUtil.h"
#include "navi/Obj.h"

#include "ui/Str.h"

GfComBehaviorNpc::GfComBehaviorNpc()
	: StateMachine(fw::Mem_Proc)
{
	CreateNaviMeshObj();
}

GfComBehaviorNpc::~GfComBehaviorNpc()
{
	DisposeNaviMeshObj();
}

bool GfComBehaviorNpc::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcGetLookPoint::MessageId:
			ProcMsgPcGetLookPoint(InSender, InMsg.As<GfMsgPcGetLookPoint>());
			return true;
		case GfMsgPcFieldGetAccessType::MessageId:
			ProcMsgPcFieldGetAccessType(InSender, InMsg.As<GfMsgPcFieldGetAccessType>());
			return true;
		case GfMsgPcFieldNotifyAction::MessageId:
			ProcMsgPcFieldNotifyAction(InSender, InMsg.As<GfMsgPcFieldNotifyAction>());
			return true;
		case GfMsgGameTalkAction::MessageId:
			ProcMsgGameTalkAction(InSender, InMsg.As<GfMsgGameTalkAction>());
			return true;
		case GfMsgGameLipAction::MessageId:
			ProcMsgGameLipAction(InSender, InMsg.As<GfMsgGameLipAction>());
			return true;
		case GfMsgGameSetLipWeight::MessageId:
			ProcMsgGameSetLipWeight(InSender, InMsg.As<GfMsgGameSetLipWeight>());
			return true;
		case GfMsgObjGetVelocity::MessageId:
			ProcMsgObjGetVelocity(InSender, InMsg.As<GfMsgObjGetVelocity>());
			return true;
	}

	return GfComBehavior::ReceiveMessage(InSender, InMsg);
}

void GfComBehaviorNpc::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not bTalking)
	{
		LookIk.Update(InUpdateInfo.ElapsedRealTime);
	}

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

	if (IsStateCondMatch(GfNpcState_Battle))
	{
		SetState(GfNpcState_Battle, false);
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

	StuckMeter.Update(InUpdateInfo.ElapsedGameTime);
	ExecCmdTurn.Update(InUpdateInfo.ElapsedGameTime);
	PluginManager.Update(InUpdateInfo);

	if (Velocity.X == 0.0f and Velocity.Z == 0.0f)
	{
		LocalSteer.Reset();
	}
	else
	{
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

	UpdateNaviMeshObj(InUpdateInfo.ElapsedGameTime);
}

void GfComBehaviorNpc::Cleanup()
{
	DisposeFsm();
	DisposeMenuObj();

	if (LookPointFrame)
	{
		if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
		{
			if (ModelComponent->GetBoneFrame("JU_neck"))
			{
				ModelComponent->DestroyBoneFrame("JU_neck");
			}
			else if (ModelComponent->GetBoneFrame("JU_spA"))
			{
				ModelComponent->DestroyBoneFrame("JU_spA");
			}
		}

		mm::SafeRelease(LookPointFrame);
	}

	PluginManager.Cleanup();
}

void GfComBehaviorNpc::Setup()
{
	Cleanup();

	gmk::Obj* GmkObj = GetGmkObj();

	PluginManager.BeginSetup(this, 4);
	PluginManager.RegisterPlugin<GfEyeBlinkPlugin>(true);
	PluginManager.RegisterPlugin<GfLipSyncPlugin>(true);
	PluginManager.EndSetup();
	PluginManager.SetPluginActive<GfLipSyncPlugin>(true);

	if (GmkObj and gmk::Util::HasEyeBlink(GmkObj))
	{
		PluginManager.SetPluginActive<GfEyeBlinkPlugin>(true);
	}

	SetMovable(false);
	CreateFsm();

	GfFieldMoveSpeedParams MoveSpeedParams;

	MoveSpeedParams.ObjHandle = GetObjHandle();

	MoveSpeed.Create(MoveSpeedParams);

	UpdateBoundGmk(false);

	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		GfFieldStuckMeterParams StuckMeterParams;

		StuckMeterParams.ColiObj = ColiObj;

		StuckMeter.Create(StuckMeterParams);
	}

	GfFieldDepopMeterParams DepopMeterParams;

	DepopMeterParams.ObjHandle = GetObjHandle();

	DepopMeter.Create(DepopMeterParams);
}

void GfComBehaviorNpc::CreateFsm()
{
	DisposeFsm();

	StateMachine.BeginSetup(this, GfNpcState_COUNT);
	StateMachine.AddState<StateIdle>(GfNpcState_Idle);
	StateMachine.AddState<StateWalk>(GfNpcState_Walk);
	StateMachine.AddState<StateAreaMove>(GfNpcState_AreaMove);
	StateMachine.AddState<StateApproachPc>(GfNpcState_ApproachPc);
	StateMachine.AddState<StateReaction>(GfNpcState_Reaction);
	StateMachine.AddState<StateBattle>(GfNpcState_Battle);
	StateMachine.AddState<StateTalk>(GfNpcState_Talk);
	StateMachine.EndSetup();
}

void GfComBehaviorNpc::DisposeFsm()
{
	StateMachine.Cleanup();
}

void GfComBehaviorNpc::CreateNaviMeshObj()
{
	DisposeNaviMeshObj();

	NaviObj = fw::NaviManager::Get().CreateObj();

	if (NaviObj)
	{
		NaviObj->SetLodIndex(0);
		NaviObj->SetActive(true);
	}
}

void GfComBehaviorNpc::DisposeNaviMeshObj()
{
	fw::NaviManager::Get().ReleaseObj(NaviObj);

	NaviObj = nullptr;
}

void GfComBehaviorNpc::UpdateNaviMeshObj(float InDeltaTime)
{
	if (not NaviObj)
	{
		return;
	}

	if (not NaviObj->IsActive())
	{
		return;
	}

	NaviObj->SetStartPos(GetPosition());
	NaviObj->SetEndPos(GoalPosition);
	NaviObj->SetMoveSpeed(Speed * InDeltaTime);
}

void GfComBehaviorNpc::CreateMenuObj()
{
	DisposeMenuObj();

	MenuCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfObjSetupNpc* ObjSetup = GfObjUtil::GetSetupNpc(GetObjHandle());

	GfMenuTargetInfoOpenOtherParams OpenParams;

	OpenParams.ObjHandle = GetObjHandle();
	OpenParams.Offset = GfDataMenu::GetMenuOffset(GfGameUtil::GetUIOffsetId(GetObjHandle()));
	OpenParams.ShopId = ShopId;
	OpenParams.Name = GfDataNpc::GetName(ObjSetup->Id);

	GfMenuObjTargetInfo::OpenOther(MenuCallContext, OpenParams);
}

void GfComBehaviorNpc::DisposeMenuObj()
{
	if (MenuCallContext)
	{
		GfMenuObjTargetInfo::Close(MenuCallContext);

		mm::SafeRelease(MenuCallContext);
	}
}

void GfComBehaviorNpc::SetTalkBonusFlag()
{
	uint32 FlagIndex = EventId - EVT_listTlk01->GetFirstRowId();

	if (FlagIndex < 2000)
	{
		GfDataFlags::Set(GfFlag1_TalkBonus, FlagIndex, true);
	}
	else
	{
		GfDataFlags::Set(GfFlag1_TalkBonusEx, FlagIndex - 2000, true);
	}
}

bool GfComBehaviorNpc::SetState(GfNpcState InState, bool bInReset)
{
	if (bInReset or StateMachine.GetState() != InState)
	{
		StateMachine.SetState(InState);

		UpdateLocalSteer(InState);

		return true;
	}

	return false;
}

void GfComBehaviorNpc::SetMovable(bool bInEnable)
{
	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		ColiObj->SetType(bInEnable ? fw::ColiObjType_Movable : fw::ColiObjType_Static);
		ColiObj->SetPriority(bInEnable ? GfColiPrio_MovableNpc : GfColiPrio_StaticNpc);
		ColiObj->SetState(fw::ColiObjState_CollisionChar, true);
		ColiObj->SetState(fw::ColiObjState_CollisionGround, bInEnable);

		if (ColiObj->GetShape().Type == fw::ColiShapeType_Data)
		{
			ColiObj->SetPriority(GfColiPrio_StaticNpc);
		}
	}

	if (NaviObj)
	{
		NaviObj->SetActive(bInEnable);
	}
}

void GfComBehaviorNpc::MoveToGoal(const fw::UpdateInfo& InUpdateInfo)
{
	MoveSpeed.Update(InUpdateInfo.ElapsedGameTime);

	UpdateNaviMeshObj(InUpdateInfo.ElapsedGameTime);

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

void GfComBehaviorNpc::ExecTurnCmd(float InYaw, float InSpeed, float InNoAnimThreshold, float InNoAnimDuration)
{
	GfFieldExecCmdTurnParams Params;

	Params.ObjHandle = GetObjHandle();
	Params.TargetYaw = InYaw;

	if (LocalSteer.IsValid())
	{
		Params.TargetYaw += LocalSteer.GetAngle();
	}

	Params.Speed = InSpeed;
	Params.NoAnimThreshold = InNoAnimThreshold;
	Params.NoAnimDuration = InNoAnimDuration;

	ExecCmdTurn.Setup(Params);
}

void GfComBehaviorNpc::ExecTurnCmd(float InYaw)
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

void GfComBehaviorNpc::ExecTurnCmdToGoal()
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

void GfComBehaviorNpc::ExecTurnCmdToPos(const mm::Vec3& InPosition)
{
	mm::Vec3 MoveVec = InPosition - GetPosition();
	float Yaw = mm::Math::ATan2(MoveVec.X, MoveVec.Z);

	ExecTurnCmd(Yaw);
}

void GfComBehaviorNpc::DisposeTurnCmd()
{
	ExecCmdTurn.Cleanup();
}

void GfComBehaviorNpc::UpdateBoundGmk(bool bInResetState)
{
	gmk::Obj* GmkObj = GetGmkObj();

	if (not GmkObj)
	{
		return;
	}

	const bdat::Sheet* GmkSheet = GmkObj->GetSheet();
	uint32 GmkId = GmkObj->GetId();

	switch (GmkObj->GetType())
	{
		case gmk::Type_Npc:
		case gmk::Type_RoutedNpc:
		case gmk::Type_BattleChallengePortal:
		{
			ShopId = FLD_NpcPop_ShopID(GmkId, GmkSheet);
			CloseRangeSqr = mm::Math::Sqr(FLD_NpcPop_CloseRange(GmkId, GmkSheet));
			Speed = FLD_NpcPop_MoveSpeed(GmkId, GmkSheet);
			ReactionRangeSqr = mm::Math::Sqr(FLD_NpcPop_ReactionRange(GmkId, GmkSheet));
			ReactionPercent = FLD_NpcPop_ReactionPercent(GmkId, GmkSheet);
			ReactionMotionId = FLD_NpcPop_ReactionMot(GmkId, GmkSheet);
			BattleReaction = (GfBattleReaction)FLD_NpcPop_BattleReaction(GmkId, GmkSheet);
			BattleMotionId = FLD_NpcPop_BattleMot(GmkId, GmkSheet);
			EventId = FLD_NpcPop_EventID(GmkId, GmkSheet);

			break;
		}
		case gmk::Type_Blade:
		{
			ShopId = 0;
			CloseRangeSqr = 0.0f;
			Speed = 0.0f;
			ReactionRangeSqr = 0.0f;
			ReactionPercent = 0;
			ReactionMotionId = 0;
			BattleReaction = (GfBattleReaction)FLD_BladePop_BattleReaction(GmkId);
			BattleMotionId = FLD_BladePop_BattleMot(GmkId);

			if (uint32 BladeId = GmkObj->As<gmk::ObjBlade>()->GetBladeId())
			{
				EventId = GfDataBlade::GetTalkEventId(BladeId);
			}

			break;
		}
	}

	bTalkBonus = not ShopId and EventId and EVT_listTlk01->IsValidRowId(EventId);

	MoveSpeed.SetSpeedKmph(Speed * 3.6f, 1.0f);

	GfNpcState State = GfNpcState_Idle;

	if (gmk::RouteNavi* GmkRouteNavi = GetGmkRouteNavi())
	{
		if (fw::ColiMoveObj* ColiObj = GetColiObj())
		{
			const fw::ColiShape& Shape = ColiObj->GetShape();

			if (Shape.Type == fw::ColiShapeType_Char)
			{
				GmkRouteNavi->SetAcceptanceRadius(Shape.Char.Radius);
				GmkRouteNavi->SetAcceptanceHeight(Shape.Char.Height);
			}
			else
			{
				mm::Vec3 BoundsMin;
				mm::Vec3 BoundsMax;

				ColiObj->GetAABB(BoundsMin, BoundsMax);

				GmkRouteNavi->SetAcceptanceRadius(mm::Vec3::LengthXZ(BoundsMax - BoundsMin) * 0.5f);
				GmkRouteNavi->SetAcceptanceHeight(BoundsMax.Y - BoundsMin.Y);
			}
		}

		State = GfNpcState_Walk;
	}
	else
	{
		State = GetNextState();

		if (State == -1)
		{
			State = GfNpcState_Idle;
		}
	}

	SetState(State, bInResetState);

	bool bTarget = (GmkObj->GetType() == gmk::Type_Blade or FLD_NpcPop_Talkable(GmkId, GmkSheet)) and EventId;

	GetObj()->SetAttributeFlag(GfObjAttributeFlag_Access, bTarget);
	GetObj()->SetAttributeFlag(GfObjAttributeFlag_Target, bTarget);

	if (bTarget or (GmkObj->GetType() != gmk::Type_Blade and FLD_NpcPop_QuestID(GmkId, GmkSheet)))
	{
		CreateMenuObj();

		if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
		{
			LookPointFrame = ModelComponent->CreateBoneFrame("JU_neck");

			if (not LookPointFrame)
			{
				LookPointFrame = ModelComponent->CreateBoneFrame("JU_spA");
			}
		}

		if (not LookPointFrame)
		{
			LookPointFrame = GetObj()->GetTransformComponent()->GetFrame();
		}
	}
	else
	{
		DisposeMenuObj();
	}

	GfFieldLookIkParams LookIkParams;

	LookIkParams.ObjHandle = GetObjHandle();
	LookIkParams.Sheet = GmkObj->GetSheet();
	LookIkParams.Id = GmkObj->GetId();

	LookIk.Create(LookIkParams);
}

void GfComBehaviorNpc::UpdateLocalSteer(GfNpcState InState)
{
	GfFieldLocalSteerParams LocalSteerParams;

	LocalSteerParams.ObjHandle = GetObjHandle();

	if (InState == GfNpcState_ApproachPc)
	{
		LocalSteerParams.IgnoreCallback.Bind(this, &GfComBehaviorNpc::IsLocalSteerIgnore);
	}

	LocalSteer.Create(LocalSteerParams);
}

void GfComBehaviorNpc::ProcMsgPcGetLookPoint(fw::MessageObj* InSender, GfMsgPcGetLookPoint& InMsg)
{
	if (LookPointFrame)
	{
		InMsg.Point = LookPointFrame->GetSyncedWorldPosition();
		InMsg.bValid = true;
	}
}

void GfComBehaviorNpc::ProcMsgPcFieldGetAccessType(fw::MessageObj* InSender, GfMsgPcFieldGetAccessType& InMsg)
{
	InMsg.Type = GfPcAccessType_Talk;
	InMsg.bValid = false;

	if (not bTalking and IsStateCondMatch(GfNpcState_Talk))
	{
		if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(GetObjHandle()))
		{
			switch (GmkObj->GetType())
			{
				case gmk::Type_Npc:
				{
					InMsg.bValid = GmkObj->As<gmk::ObjNpc>()->IsPopCondMatchedExceptDist();

					break;
				}
				case gmk::Type_RoutedNpc:
				{
					InMsg.bValid = GmkObj->As<gmk::ObjRoutedNpc>()->IsPopCondMatchedExceptDist();

					break;
				}
				case gmk::Type_Blade:
				{
					InMsg.bValid = GmkObj->As<gmk::ObjBlade>()->IsPopCondMatchedExceptDist();

					break;
				}
				case gmk::Type_BattleChallengePortal:
				{
					InMsg.bValid = GmkObj->As<gmk::ObjBattleChallengePortal>()->IsPopCondMatchedExceptDist();

					break;
				}
			}
		}
	}
}

void GfComBehaviorNpc::ProcMsgPcFieldNotifyAction(fw::MessageObj* InSender, GfMsgPcFieldNotifyAction& InMsg)
{
	if (InMsg.Type == GfPcFieldActionType_Start)
	{
		if (not bTalking and IsStateCondMatch(GfNpcState_Talk))
		{
			SetState(GfNpcState_Talk, true);

			bTalking = true;

			DepopMeter.SetEnable(false);
		}
	}
	else
	{
		if (bTalking)
		{
			bTalking = false;

			DepopMeter.SetEnable(true);
		}
	}
}

void GfComBehaviorNpc::ProcMsgGameTalkAction(fw::MessageObj* InSender, GfMsgGameTalkAction& InMsg)
{
	static constexpr const char* Commands[] =
	{
		"C_talkA_00",
		nullptr,
		"C_talkA_02",
		nullptr,
	};

	static constexpr const char* States[] =
	{
		"S_talkA_00",
		"S_talkA_01",
		"S_talkA_02",
		"S_idle",
	};

	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		bool bSuccess = false;

		if (const char* Command = Commands[InMsg.Type])
		{
			bSuccess = AsmComponent->ExecCommand(Command);
		}

		if (not bSuccess)
		{
			AsmComponent->SetState(States[InMsg.Type]);
		}
	}
}

void GfComBehaviorNpc::ProcMsgGameLipAction(fw::MessageObj* InSender, GfMsgGameLipAction& InMsg)
{
	if (GfLipSyncPlugin* LipSyncPlugin = PluginManager.GetPlugin<GfLipSyncPlugin>())
	{
		LipSyncPlugin->SetTalkAction(InMsg.Type == GfObjLipActionType_Play);
	}
}

void GfComBehaviorNpc::ProcMsgGameSetLipWeight(fw::MessageObj* InSender, GfMsgGameSetLipWeight& InMsg)
{
	if (GfLipSyncPlugin* LipSyncPlugin = PluginManager.GetPlugin<GfLipSyncPlugin>())
	{
		LipSyncPlugin->SetWeight(InMsg.Weight);
	}
}

void GfComBehaviorNpc::ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg)
{
	InMsg.Velocity = Velocity;
}

float GfComBehaviorNpc::GetMoveSpeedMps() const
{
	return MoveSpeed.GetSpeedMps() * GfObjUtil::GetSetupNpc(GetObjHandle())->Scale.X;
}

GfNpcState GfComBehaviorNpc::GetNextState()
{
	if (IsStateCondMatch(GfNpcState_Reaction))
	{
		return GfNpcState_Reaction;
	}

	if (IsStateCondMatch(GfNpcState_ApproachPc))
	{
		return GfNpcState_ApproachPc;
	}

	if (IsStateCondMatch(GfNpcState_AreaMove))
	{
		return GfNpcState_AreaMove;
	}

	if (IsStateCondMatch(GfNpcState_Walk))
	{
		if (gmk::Obj* GmkObj = GetGmkObj())
		{
			if (mm::Vec3::DistanceSqrXZ(GmkObj->GetPosition(), GetPosition()) > MM_SMALL_FLOAT)
			{
				return GfNpcState_Walk;
			}
		}
	}

	return GfNpcState(-1);
}

gmk::Obj* GfComBehaviorNpc::GetGmkObj() const
{
	return gmk::Util::GetBoundGameObj(GetObjHandle());
}

gmk::RouteNavi* GfComBehaviorNpc::GetGmkRouteNavi() const
{
	if (gmk::ObjRoutedNpc* GmkRoutedNpcObj = GetGmkObj()->TryAs<gmk::ObjRoutedNpc>())
	{
		return GmkRoutedNpcObj->GetRouteNavi();
	}

	return nullptr;
}

fw::ColiMoveObj* GfComBehaviorNpc::GetColiObj() const
{
	if (GfComCollider* ColliderComponent = GetObj()->GetColliderComponent())
	{
		return mm::RTTI::Cast<fw::ColiMoveObj>(ColliderComponent->GetColiObj(0));
	}

	return nullptr;
}

const mm::Vec3& GfComBehaviorNpc::GetPosition() const
{
	return GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldPosition();
}

const mm::Quat& GfComBehaviorNpc::GetRotation() const
{
	return GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldRotation();
}

const fw::Transform& GfComBehaviorNpc::GetTransform() const
{
	return GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldTransform();
}

bool GfComBehaviorNpc::IsStateCondMatch(GfNpcState InState)
{
	switch (InState)
	{
		case GfNpcState_Idle:
		{
			return true;
		}
		case GfNpcState_Walk:
		{
			return true;
		}
		case GfNpcState_AreaMove:
		{
			if (gmk::ObjNpc* GmkNpcObj = GetGmkObj()->TryAs<gmk::ObjNpc>())
			{
				return GmkNpcObj->IsAreaShape();
			}

			break;
		}
		case GfNpcState_ApproachPc:
		{
			return IsApproachRange();
		}
		case GfNpcState_Reaction:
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
		case GfNpcState_Battle:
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
		case GfNpcState_Talk:
		{
			if (GfGameManager::IsTalkOk())
			{
				return StateMachine.GetState() != GfNpcState_Talk;
			}

			break;
		}
	}

	return false;
}

bool GfComBehaviorNpc::IsLocalSteerIgnore(GfObjHandle InObjHandle)
{
	return InObjHandle == GfGameManager::GetControlMover();
}

bool GfComBehaviorNpc::IsTurnEnd() const
{
	return ExecCmdTurn.IsEnd();
}

bool GfComBehaviorNpc::IsTalking() const
{
	return bTalking;
}

bool GfComBehaviorNpc::IsArrivedToGoal() const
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

bool GfComBehaviorNpc::IsApproachRange() const
{
	if (gmk::Util::IsPlayerExist())
	{
		if (CloseRangeSqr > 0.0f)
		{
			if (PlayerDistanceHorzSqr <= CloseRangeSqr and PlayerDistanceVertSqr < 2.0f)
			{
				return true;
			}
		}
	}

	return false;
}

bool GfComBehaviorNpc::IsReactionRange() const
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

bool GfComBehaviorNpc::IsTalkBonus() const
{
	if (not bTalkBonus)
	{
		return false;
	}

	uint32 FlagIndex = EventId - EVT_listTlk01->GetFirstRowId();

	if (FlagIndex < 2000)
	{
		return not GfDataFlags::Get(GfFlag1_TalkBonus, FlagIndex);
	}
	else
	{
		return not GfDataFlags::Get(GfFlag1_TalkBonusEx, FlagIndex - 2000);
	}
}

void GfComBehaviorNpc::StateIdle::OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState)
{
	bEndSchedule = IsExecEndSchedule(InBehaviorComponent, InPrevState);

	if (InBehaviorComponent->IsTurnEnd())
	{
		ApplyInitState(InBehaviorComponent);

		UpdateFunc = &StateIdle::SeqCheckNextState;
	}
	else
	{
		UpdateFunc = &StateIdle::SeqWaitTurnEnd;
	}
}

void GfComBehaviorNpc::StateIdle::OnLeave(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InNextState)
{
	if (InNextState and not InNextState->Is(Type))
	{
		if (IsExecEndSchedule(InBehaviorComponent, InNextState))
		{
			GfUtil::ExecEndSchedule(InBehaviorComponent->GetObj());
		}
	}
}

void GfComBehaviorNpc::StateIdle::OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorNpc::StateIdle::ApplyInitState(GfComBehaviorNpc* InBehaviorComponent)
{
	const char* AsmState = nullptr;

	if (GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent())
	{
		AsmState = AsmComponent->GetState();
	}

	GfObjSetupNpc* ObjSetup = GfObjUtil::GetSetupNpc(InBehaviorComponent->GetObjHandle());

	if (AsmState)
	{
		if (mm::String::Contains(AsmState, "S_schedule_"))
		{
			mm::Str32 ScheduleState = AsmState;

			if (ScheduleState[ScheduleState.GetLength() - 1] != '2')
			{
				ScheduleState[ScheduleState.GetLength() - 1] = ObjSetup->AsmState[ObjSetup->AsmState.GetLength() - 1];
			}

			if (mm::String::Equals(ScheduleState, ObjSetup->AsmState))
			{
				return;
			}
		}
		else
		{
			if (mm::String::Equals(AsmState, ObjSetup->AsmState))
			{
				return;
			}
		}
	}

	if (bEndSchedule)
	{
		GfUtil::ExecEndSchedule(InBehaviorComponent->GetObj());
	}

	if (not AsmState or not mm::String::Equals(AsmState, ObjSetup->AsmState))
	{
		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = ObjSetup->AsmState;
		ExecCmdParams.Command[0] = 'C';

		ExecCmd.Setup(ExecCmdParams);
	}
}

bool GfComBehaviorNpc::StateIdle::IsExecEndSchedule(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InOtherState)
{
	if (not InOtherState)
	{
		return false;
	}

	if (InOtherState->Is(GfNpcState_Talk))
	{
		if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
		{
			uint8 TurnType = GmkObj->GetType() == gmk::Type_Blade ? FLD_BladePop_NpcTurn(GmkObj->GetId()) : FLD_NpcPop_NpcTurn(GmkObj->GetId(), GmkObj->GetSheet());

			if (TurnType == 3)
			{
				return false;
			}
		}
	}

	return true;
}

void GfComBehaviorNpc::StateIdle::SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (InBehaviorComponent->IsTurnEnd())
	{
		ApplyInitState(InBehaviorComponent);

		UpdateFunc = &StateIdle::SeqCheckNextState;
	}
}

void GfComBehaviorNpc::StateIdle::SeqCheckNextState(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

	GfNpcState NextState = InBehaviorComponent->GetNextState();

	if (NextState != -1)
	{
		SwitchState(NextState);
	}
}

void GfComBehaviorNpc::StateWalk::OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState)
{
	UpdateGoalPos(InBehaviorComponent);

	InBehaviorComponent->ExecTurnCmdToGoal();

	UpdateFunc = &StateWalk::SeqWaitTurnEnd;
}

void GfComBehaviorNpc::StateWalk::OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateGoalPos(InBehaviorComponent);

	if (InBehaviorComponent->IsStateCondMatch(GfNpcState_Reaction))
	{
		SwitchState(GfNpcState_Reaction);

		return;
	}

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorNpc::StateWalk::UpdateGoalPos(GfComBehaviorNpc* InBehaviorComponent)
{
	if (gmk::RouteNavi* GmkRouteNavi = InBehaviorComponent->GetGmkRouteNavi())
	{
		mm::Vec3 Position = InBehaviorComponent->GetPosition();

		InBehaviorComponent->LocalSteer.UpdateGmkRouteNavi(*GmkRouteNavi, Position);

		if (GmkRouteNavi->IsValid())
		{
			GmkRouteNavi->Update(Position);

			if (GmkRouteNavi->IsValidGoalPoint())
			{
				InBehaviorComponent->GoalPosition = GmkRouteNavi->GetGoalPosition();
			}
		}
	}
	else if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
	{
		InBehaviorComponent->GoalPosition = GmkObj->GetPosition();
	}
}

void GfComBehaviorNpc::StateWalk::SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateWalk::SeqUpdateMove;
}

void GfComBehaviorNpc::StateWalk::SeqUpdateMove(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (ExecCmd.IsEndNow())
	{
		InBehaviorComponent->SetMovable(true);
	}

	InBehaviorComponent->ExecTurnCmdToGoal();

	if (not InBehaviorComponent->IsTurnEnd())
	{
		UpdateFunc = &StateWalk::SeqWaitTurnEnd;
	}
	else if (InBehaviorComponent->GetGmkRouteNavi() or mm::Vec3::DistanceSqrXZ(InBehaviorComponent->GetPosition(), InBehaviorComponent->GoalPosition) >= 0.01f)
	{
		InBehaviorComponent->MoveToGoal(InUpdateInfo);
	}
	else if (InBehaviorComponent->GetGmkObj()->TryAs<gmk::ObjNpc>())
	{
		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = "C_walkend";

		ExecCmd.Setup(ExecCmdParams);

		UpdateFunc = &StateWalk::SeqWaitMoveEnd;

		InBehaviorComponent->MoveToGoal(InUpdateInfo);
	}
	else
	{
		SwitchState(GfNpcState_Idle);
	}
}

void GfComBehaviorNpc::StateWalk::SeqWaitMoveEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
	{
		mm::Vec3 MoveVec = mm::Quat::Rotate(mm::Quat::YawPitchRoll(GmkObj->GetRotation()), mm::Vec3::UnitZ);
		float Yaw = mm::Math::ATan2(MoveVec.X, MoveVec.Z);

		InBehaviorComponent->ExecTurnCmd(Yaw);

		InterpElapsed = 0.0f;
		UpdateFunc = &StateWalk::SeqInterpPosRotToGoal;
	}
}

void GfComBehaviorNpc::StateWalk::SeqInterpPosRotToGoal(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	if (InBehaviorComponent->GetGmkObj())
	{
		fw::ReferenceFrame* Frame = InBehaviorComponent->GetObj()->GetTransformComponent()->GetFrame();

		InterpElapsed += InUpdateInfo.ElapsedGameTime;

		if (InterpElapsed < 0.5f)
		{
			Frame->SetWorldPosition(mm::Vec3::Lerp(Frame->GetWorldPosition(), InBehaviorComponent->GoalPosition, InUpdateInfo.ElapsedGameTime * 0.2f));
		}
		else
		{
			Frame->SetWorldPosition(InBehaviorComponent->GoalPosition);

			SwitchState(GfNpcState_Idle);
		}
	}
}

void GfComBehaviorNpc::StateAreaMove::OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState)
{
	if (not InBehaviorComponent->IsStateCondMatch(GfNpcState_AreaMove))
	{
		SwitchState(GfNpcState_Idle);

		return;
	}

	UpdateFunc = &StateAreaMove::SeqInitGoalPos;
}

void GfComBehaviorNpc::StateAreaMove::OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorNpc::StateAreaMove::SeqInitGoalPos(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

void GfComBehaviorNpc::StateAreaMove::SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

void GfComBehaviorNpc::StateAreaMove::SeqMoveToGoal(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

void GfComBehaviorNpc::StateAreaMove::SeqWaitMoveEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

void GfComBehaviorNpc::StateAreaMove::SeqIdle(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	IdleElapsed += InUpdateInfo.ElapsedGameTime;

	if (IdleElapsed >= IdleDuration)
	{
		UpdateFunc = &StateAreaMove::SeqInitGoalPos;
	}
}

void GfComBehaviorNpc::StateApproachPc::OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState)
{
	InBehaviorComponent->UpdateLocalSteer(GetType());

	UpdateFunc = &StateApproachPc::SeqTurnPc;
}

void GfComBehaviorNpc::StateApproachPc::OnLeave(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InNextState)
{
	if (InNextState)
	{
		InBehaviorComponent->UpdateLocalSteer(InNextState->GetType());
	}

	UpdateFunc = nullptr;
}

void GfComBehaviorNpc::StateApproachPc::OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);
	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorNpc::StateApproachPc::SeqTurnPc(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (gmk::Util::IsPlayerExist())
	{
		InBehaviorComponent->ExecTurnCmdToPos(gmk::Util::GetPlayerPos());

		UpdateFunc = &StateApproachPc::SeqWaitTurnEnd;
	}
}

void GfComBehaviorNpc::StateApproachPc::SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateApproachPc::SeqApproachPc;
}

void GfComBehaviorNpc::StateApproachPc::SeqApproachPc(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (ExecCmd.IsEndNow())
	{
		InBehaviorComponent->SetMovable(true);
	}

	if (gmk::Util::IsPlayerExist())
	{
		if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
		{
			InBehaviorComponent->GoalPosition = gmk::Util::GetPlayerPos();

			if (InBehaviorComponent->IsApproachRange())
			{
				GfObjAcc ObjAcc(InBehaviorComponent->GetObjHandle());
				mm::Vec3 Pos = ObjAcc.GetWorldTransform().Position;
				mm::Vec3 PlayerPos = gmk::Util::GetPlayerPos();
				mm::Vec3 IdlePos = GmkObj->GetPosition();

				if (((PlayerPos.Y - Pos.Y) < 1.0f and mm::Vec3::DistanceSqrXZ(Pos, PlayerPos) < 1.0f)
					or (IdlePos.Y - Pos.Y) > 2.0f
					or mm::Vec3::DistanceSqrXZ(Pos, IdlePos) > InBehaviorComponent->CloseRangeSqr)
				{
					GfFieldExecCmdParams ExecCmdParams;

					ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
					ExecCmdParams.Command = "C_idle";

					ExecCmd.Setup(ExecCmdParams);

					UpdateFunc = &StateApproachPc::SeqApproachPcIdle;
				}
				else
				{
					InBehaviorComponent->MoveToGoal(InUpdateInfo);
				}
			}
			else
			{
				SwitchState(GfNpcState_Walk);
			}
		}
	}
}

void GfComBehaviorNpc::StateApproachPc::SeqApproachPcIdle(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (ExecCmd.IsEndNow())
	{
		InBehaviorComponent->SetMovable(false);
	}

	if (not InBehaviorComponent->IsApproachRange())
	{
		SwitchState(GfNpcState_Walk);
	}
}

void GfComBehaviorNpc::StateReaction::OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState)
{
	UpdateFunc = &StateReaction::SeqTurnToPc;
}

void GfComBehaviorNpc::StateReaction::OnLeave(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InNextState)
{
}

void GfComBehaviorNpc::StateReaction::OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorNpc::StateReaction::SeqTurnToPc(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not gmk::Util::IsPlayerExist())
	{
		return;
	}

	InBehaviorComponent->SetMovable(false);
	InBehaviorComponent->ExecTurnCmdToPos(gmk::Util::GetPlayerPos());

	UpdateFunc = &StateReaction::SeqWaitTurnToPcEnd;
}

void GfComBehaviorNpc::StateReaction::SeqWaitTurnToPcEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

void GfComBehaviorNpc::StateReaction::SeqUpdateMove(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

void GfComBehaviorNpc::StateReaction::SeqTurnToPrev(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

void GfComBehaviorNpc::StateReaction::SeqWaitTurnToPrevEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (InBehaviorComponent->IsTurnEnd())
	{
		SwitchState(GfNpcState_Idle);
	}
}

void GfComBehaviorNpc::StateBattle::OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState)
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

void GfComBehaviorNpc::StateBattle::OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

bool GfComBehaviorNpc::StateBattle::FindGoalPos(mm::Vec3& OutPosition, GfComBehaviorNpc* InBehaviorComponent)
{
	if (not gmk::Util::IsPlayerExist())
	{
		return false;
	}

	mm::Vec3 Position = InBehaviorComponent->GetPosition();

	OutPosition = Position + mm::Vec3::Normalize(Position - gmk::Util::GetPlayerPos()) * 100.0f;

	return true;
}

void GfComBehaviorNpc::StateBattle::SeqApplyBattleMot(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = FLD_NpcMobMotionId_cmdName(InBehaviorComponent->BattleMotionId);

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateBattle::SeqUpdateBattleMot;
}

void GfComBehaviorNpc::StateBattle::SeqUpdateBattleMot(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameManager::IsBattle())
	{
		return;
	}

	SwitchState(GfNpcState_Idle);
}

void GfComBehaviorNpc::StateBattle::SeqTurnPc(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	mm::Vec3 GoalPosition;

	if (FindGoalPos(GoalPosition, InBehaviorComponent))
	{
		InBehaviorComponent->GoalPosition = GoalPosition;
		InBehaviorComponent->ExecTurnCmdToPos(GoalPosition);

		UpdateFunc = &StateBattle::SeqWaitTurnEnd;
	}
}

void GfComBehaviorNpc::StateBattle::SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

void GfComBehaviorNpc::StateBattle::SeqUpdateMove(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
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

		SwitchState(GfNpcState_Walk);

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

void GfComBehaviorNpc::StateTalk::OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState)
{
	bTurnToIdle = InPrevState->Is(GfNpcState_Idle);

	if (GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent())
	{
		AsmComponent->ExecCommand("C_walkend");
	}

	if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
	{
		GfTalkParams TalkParams;

		TalkParams.EventId = InBehaviorComponent->EventId;
		TalkParams.NpcObjHandle = InBehaviorComponent->GetObjHandle();
		TalkParams.NpcTurnType = GmkObj->GetType() == gmk::Type_Blade ? FLD_BladePop_NpcTurn(GmkObj->GetId()) : FLD_NpcPop_NpcTurn(GmkObj->GetId(), GmkObj->GetSheet());

		if (not TalkParams.NpcTurnType)
		{
			GfUtil::ExecEndSchedule(InBehaviorComponent->GetObj());
		}

		GfPlayFactory::CreateTalk(TalkParams);
	}

	SetCollideNpcMob(false);

	InBehaviorComponent->SetMovable(false);

	UpdateFunc = &StateTalk::SeqWaitTalkEnd;
}

void GfComBehaviorNpc::StateTalk::OnLeave(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InNextState)
{
	SetCollideNpcMob(true);

	if (bTurnToIdle and UpdateFunc == &StateTalk::SeqWaitTalkEnd)
	{
		RestoreYaw(InBehaviorComponent);
	}
}

void GfComBehaviorNpc::StateTalk::OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorNpc::StateTalk::SetCollideNpcMob(bool bInEnable)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		SetCollideNpcMob(GfGameParty::GetHandleDriver(i), bInEnable);
		SetCollideNpcMob(GfGameParty::GetHandleBlade(i), bInEnable);
	}
}

void GfComBehaviorNpc::StateTalk::SetCollideNpcMob(GfObjHandle InObjHandle, bool bInEnable)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (GfObj* Obj = ObjAcc.GetObj())
	{
		if (GfComCollider* ColliderComponent = Obj->GetColliderComponent())
		{
			for (uint32 i = 0; i < ColliderComponent->GetColiCount(); ++i)
			{
				if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(i))
				{
					if (bInEnable)
					{
						ColiObj->SetHitMaterialFlags(ColiObj->GetHitMaterialFlags() | fw::ColiMaterialFlag_Npc);
					}
					else
					{
						ColiObj->SetHitMaterialFlags(ColiObj->GetHitMaterialFlags() & ~fw::ColiMaterialFlag_Npc);
					}
				}
			}
		}
	}
}

void GfComBehaviorNpc::StateTalk::RestoreYaw(GfComBehaviorNpc* InBehaviorComponent)
{
	if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
	{
		mm::Vec3 GmkForwardVec = mm::Mat44::GetForward(GmkObj->GetMatrix(true));

		InBehaviorComponent->ExecTurnCmd(mm::Math::ATan2(GmkForwardVec.X, GmkForwardVec.Z), 1.0f, MM_SMALL_FLOAT, 0.0f);
	}
}

void GfComBehaviorNpc::StateTalk::SeqWaitTalkEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->bTalking)
	{
		if (InBehaviorComponent->IsTurnEnd())
		{
			if (InBehaviorComponent->IsTalkBonus())
			{
				InBehaviorComponent->SetTalkBonusFlag();

				static constexpr uint32 TalkDevelopPointWildcardIds[] =
				{
					GfFieldWildcardId_TalkDevelopPointOther,
					GfFieldWildcardId_TalkDevelopPointLevel1,
					GfFieldWildcardId_TalkDevelopPointLevel2,
					GfFieldWildcardId_TalkDevelopPointLevel3,
					GfFieldWildcardId_TalkDevelopPointLevel4,
					GfFieldWildcardId_TalkDevelopPointLevel5,
				};

				uint32 ZoneId = GfGameManager::GetMapZoneId();

				if (uint32 DevelopPoint = FLD_wildcardData_valueU2(TalkDevelopPointWildcardIds[GfDataDevelop::GetLevel(ZoneId)]))
				{
					if (ZoneId)
					{
						GfSmallComAddDevelop::Create(ZoneId, DevelopPoint);
					}
					else
					{
						for (uint32 i = GfZoneId_Avaritia; i <= GfZoneId_ElpisSpiritCave; ++i)
						{
							if (i == GfZoneId_Acedia and GfDataMap::IsArcadiaDestroy())
							{
								continue;
							}

							GfSmallComAddDevelop::Create(i, DevelopPoint);
						}
					}
				}

				GfSmallComAchievement::CreateTotal(GfStatsId_TalkFirst, 1);
			}

			if (bTurnToIdle)
			{
				RestoreYaw(InBehaviorComponent);

				UpdateFunc = &StateTalk::SeqWaitTurnEnd;
			}
			else
			{
				SwitchState(GfNpcState_Idle);
			}
		}
	}
}

void GfComBehaviorNpc::StateTalk::SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (InBehaviorComponent->IsTurnEnd())
	{
		SwitchState(GfNpcState_Idle);
	}
}
