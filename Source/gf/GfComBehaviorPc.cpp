#include "GfComBehaviorPc.h"

#include "GfAppendHandles.h"
#include "GfComAsm.h"
#include "GfComCollider.h"
#include "GfComDynamics.h"
#include "GfComEffectCaster.h"
#include "GfComEnvSensor.h"
#include "GfComIk.h"
#include "GfComModel.h"
#include "GfComPropertyPc.h"
#include "GfComSound.h"
#include "GfComTransform.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataObjAcc.h"
#include "GfEyeBlinkPlugin.h"
#include "GfFieldDamageManager.h"
#include "GfFieldPartsColiUserData.h"
#include "GfFootIkControllerPlugin.h"
#include "GfFootstepPlugin.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGamePlayerCamera.h"
#include "GfGamePlayerFormation.h"
#include "GfGamePlayerPicker.h"
#include "GfGameRide.h"
#include "GfGameSpeed.h"
#include "GfGameTarget.h"
#include "GfGameUtil.h"
#include "GfLipSyncPlugin.h"
#include "GfManager.h"
#include "GfMenuManager.h"
#include "GfMessage.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfPcAccessPlugin.h"
#include "GfPcAiAgent.h"
#include "GfPcAttachPlugin.h"
#include "GfPcColiVelocityPlugin.h"
#include "GfPcDeadColiPlugin.h"
#include "GfPcFadePlugin.h"
#include "GfPcFallDamagePlugin.h"
#include "GfPcFallDistanceAchievPlugin.h"
#include "GfPcFallDistancePlugin.h"
#include "GfPcFallIntoColiPlugin.h"
#include "GfPcFallTimerPlugin.h"
#include "GfPcLookAtPlugin.h"
#include "GfPcLookAxisPlugin.h"
#include "GfPcLurePlugin.h"
#include "GfPcPadAgent.h"
#include "GfPcSlidePlugin.h"
#include "GfPcTargetIkPlugin.h"
#include "GfPcTerrainDamagePlugin.h"
#include "GfPcWaterSplashPlugin.h"
#include "GfPlayFactory.h"
#include "GfSmallComFieldVoice.h"
#include "GfSmallComObjAlpha.h"
#include "GfSmallComQuestGimmick.h"
#include "GfUtil.h"

#include "btl/BattleGlobal.h"
#include "btl/BladeArtsManager.h"
#include "btl/BladeChangeManager.h"
#include "btl/ChainAttackManager.h"
#include "btl/CharacterManager.h"
#include "btl/DataManager.h"
#include "btl/SpAttackManager.h"
#include "btl/Utility.h"

#include "fw/ColiCharacterProxy.h"
#include "fw/ColiObj.h"
#include "fw/ColiQuery.h"
#include "fw/LookIkSolver.h"
#include "fw/MessageManager.h"
#include "fw/NaviUtil.h"
#include "fw/PadManager.h"
#include "fw/ParamList.h"
#include "fw/PlacementGroundIkSolver.h"
#include "fw/ReferenceFrame.h"
#include "fw/SlopeGroundIkSolver.h"
#include "fw/SoundResSource.h"
#include "fw/SpineRotateIkSolver.h"
#include "fw/TwoCharaGroundIkSolver.h"

#include "idcoli/MoveQuery.h"

#include "navi/AccUtil.h"

GfComBehaviorPc::GfComBehaviorPc()
	: StateMachine(fw::Mem_Proc)
{
}

GfComBehaviorPc::~GfComBehaviorPc()
{
}

bool GfComBehaviorPc::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcGetState::MessageId:
			ProcMsgPcGetState(InSender, InMsg.As<GfMsgPcGetState>());
			return true;
		case GfMsgPcResetState::MessageId:
			ProcMsgPcResetState(InSender, InMsg.As<GfMsgPcResetState>());
			return true;
		case GfMsgPcGetLookPoint::MessageId:
			ProcMsgPcGetLookPoint(InSender, InMsg.As<GfMsgPcGetLookPoint>());
			return true;
		case GfMsgPcApplyFieldDamage::MessageId:
			ProcMsgPcApplyFieldDamage(InSender, InMsg.As<GfMsgPcApplyFieldDamage>());
			return true;
		case GfMsgPcFieldWarp::MessageId:
			ProcMsgPcFieldWarp(InSender, InMsg.As<GfMsgPcFieldWarp>());
			return true;
		case GfMsgPcFieldChangeControlMode::MessageId:
			ProcMsgPcFieldChangeControlMode(InSender, InMsg.As<GfMsgPcFieldChangeControlMode>());
			return true;
		case GfMsgPcFieldReqFallDeadMotion::MessageId:
			ProcMsgPcFieldReqFallDeadMotion(InSender, InMsg.As<GfMsgPcFieldReqFallDeadMotion>());
			return true;
		case GfMsgPcFieldNotifyWallEvent::MessageId:
			ProcMsgPcFieldNotifyWallEvent(InSender, InMsg.As<GfMsgPcFieldNotifyWallEvent>());
			return true;
		case GfMsgPcFieldNotifyWallJumpStart::MessageId:
			ProcMsgPcFieldNotifyWallJumpStart(InSender, InMsg.As<GfMsgPcFieldNotifyWallJumpStart>());
			return true;
		case GfMsgPcFieldNotifyBigJumpStart::MessageId:
			ProcMsgPcFieldNotifyBigJumpStart(InSender, InMsg.As<GfMsgPcFieldNotifyBigJumpStart>());
			return true;
		case GfMsgPcFieldNotifyWaterWarp::MessageId:
			ProcMsgPcFieldNotifyWaterWarp(InSender, InMsg.As<GfMsgPcFieldNotifyWaterWarp>());
			return true;
		case GfMsgPcFieldNotifyWaterWarpBuddy::MessageId:
			ProcMsgPcFieldNotifyWaterWarpBuddy(InSender, InMsg.As<GfMsgPcFieldNotifyWaterWarpBuddy>());
			return true;
		case GfMsgPcFieldGetAccessTarget::MessageId:
			ProcMsgPcFieldGetAccessTarget(InSender, InMsg.As<GfMsgPcFieldGetAccessTarget>());
			return true;
		case GfMsgPcFieldElevatorWarp::MessageId:
			ProcMsgPcFieldElevatorWarp(InSender, InMsg.As<GfMsgPcFieldElevatorWarp>());
			return true;
		case GfMsgPcFieldGetFallMaxHeight::MessageId:
			ProcMsgPcFieldGetFallMaxHeight(InSender, InMsg.As<GfMsgPcFieldGetFallMaxHeight>());
			return true;
		case GfMsgPcFieldSetFallMaxHeight::MessageId:
			ProcMsgPcFieldSetFallMaxHeight(InSender, InMsg.As<GfMsgPcFieldSetFallMaxHeight>());
			return true;
		case GfMsgGameChangeTarget::MessageId:
			ProcMsgGameChangeTarget(InSender, InMsg.As<GfMsgGameChangeTarget>());
			return true;
		case GfMsgObjNotifyDamage::MessageId:
			ProcMsgObjNotifyDamage(InSender, InMsg.As<GfMsgObjNotifyDamage>());
			return true;
		case GfMsgObjNotifyDead::MessageId:
			ProcMsgObjNotifyDead(InSender, InMsg.As<GfMsgObjNotifyDead>());
			return true;
		case GfMsgObjGetVelocity::MessageId:
			ProcMsgObjGetVelocity(InSender, InMsg.As<GfMsgObjGetVelocity>());
			return true;
	}

	GfPcStateEvent Event;

	Event.Sender = InSender;
	Event.Message = &InMsg;

	return StateMachine.ExecEvent(Event);
}

void GfComBehaviorPc::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();
	bool bUpdateMove = false;
	bool bUpdateWarp = false;
	bool bUpdateAgent = false;
	bool bUpdateState = false;
	bool bUpdatePlugins = false;

	if (GfGamePlayerPicker::IsPick())
	{
		bUpdateAgent = mm::RTTI::IsA<GfPcPadAgent>(Agent.Get());
	}
	else if (GfGameManager::IsTalking() and PropertyComponent->IsPadControl())
	{
		bUpdateAgent = mm::RTTI::IsA<GfPcPadAgent>(Agent.Get());
		bUpdatePlugins = true;
	}
	else if (GfGameManager::IsPlayEventHideCharacter(GetObjHandle()))
	{
		bUpdateAgent = mm::RTTI::IsA<GfPcPadAgent>(Agent.Get());
	}
	else if (PropertyComponent->IsRide())
	{
		bUpdateState = true;
	}
	else
	{
		bUpdateMove = true;
		bUpdateAgent = true;
		bUpdateState = true;
		bUpdatePlugins = true;

		if (PropertyComponent->IsWarp())
		{
			if (Warp())
			{
				PropertyComponent->SetWarp(false);

				bUpdateWarp = true;
			}
		}
	}

	PropertyComponent->Flush();

	if (bUpdateMove)
	{
		if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
		{
			ColiObj->SetMatrixInstantly(mm::Mat44::RotationTranslation(PropertyComponent->Transform.Rotation, PropertyComponent->Transform.Position));
		}

		ResetHeadColiPosition(PropertyComponent->Transform);
	}

	if (bUpdateWarp)
	{
		OnWarp(PropertyComponent);
	}

	if (bUpdateAgent)
	{
		Agent->Update(PropertyComponent, InUpdateInfo);
	}

	if (bUpdateState)
	{
		StateMachine.Update(InUpdateInfo);
	}

	if (bUpdateMove)
	{
		NotifyGround();
	}

	if (bUpdatePlugins)
	{
		PluginManager.Update(InUpdateInfo);
	}

	if (bUpdateMove)
	{
		IntegrateMove(InUpdateInfo);
	}

	PropertyComponent->WriteBack();
}

void GfComBehaviorPc::ProcAsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
	if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_LOOK))
	{
		SetEnableLookIk(InData.Notify->Data.Int != 0);
	}
	else if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_CHANGE_LOOK_AXIS))
	{
		if (GfPcLookAxisPlugin* LookAxisPlugin = PluginManager.GetPlugin<GfPcLookAxisPlugin>())
		{
			LookAxisPlugin->ChangeAxisYaw(mm::String::ToFloat(InData.Notify->Data.String));
		}
	}
	else
	{
		GfMsgObjNotifyAsmCallback NotifyAsmCallbackMsg;

		NotifyAsmCallbackMsg.Notify = InData.Notify;

		GfPcStateEvent StateEvent;

		StateEvent.Sender = GetObj();
		StateEvent.Message = &NotifyAsmCallbackMsg;

		StateMachine.ExecEvent(StateEvent);
	}
}

void GfComBehaviorPc::Cleanup()
{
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

	StateMachine.Cleanup();
	PluginManager.Cleanup();

	if (Agent)
	{
		Agent->Cleanup(GetObj()->GetPropertyPcComponent());
		Agent = nullptr;
	}
}

void GfComBehaviorPc::Setup(const GfComBehaviorPcParams& InParams)
{
	GetObj()->SetAttributeFlag(GfObjAttributeFlag_LookAt, true);

	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		AsmComponent->SetCallback(GfAsmNotifyLayer_System, GF_ASM_NOTIFY_NAME_SYSTEM, GfAsmCallback(this, &GfComBehavior::AsmCallback));
		AsmComponent->SetCallback(GfAsmNotifyLayer_Field, GF_ASM_NOTIFY_NAME_FIELD, GfAsmCallback(this, &GfComBehaviorPc::AsmCallbackField));
		AsmComponent->SetCallback(GfAsmNotifyLayer_Battle, GF_ASM_NOTIFY_NAME_BATTLE, GfAsmCallback(this, &GfComBehaviorPc::AsmCallbackBattle));
	}

	if (GfComSound* SoundComponent = GetObj()->GetSoundComponent())
	{
		SoundComponent->GetVolumeCallback().Bind(this, &GfComBehaviorPc::SoundVolumeCallback);
	}

	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsPadControl())
	{
		Agent = mm::UniquePtr<GfPcPadAgent>::New(MM_TAG_ALLOC(GfMem_Program));
	}
	else
	{
		Agent = mm::UniquePtr<GfPcAiAgent>::New(MM_TAG_ALLOC(GfMem_Program));
	}

	Agent->Setup(PropertyComponent);

	bool bPadControl = PropertyComponent->IsPadControl();
	bool bMainChar = false;

	if (PropertyComponent->FormationIndex != NO_INDEX)
	{
		bMainChar = GfGamePlayerFormation::IsMainChar(PropertyComponent->FormationIndex);
	}

	PluginManager.BeginSetup(this, 22);
	PluginManager.RegisterPlugin<GfFootstepPlugin>(true);
	PluginManager.RegisterPlugin<GfEyeBlinkPlugin>(true);
	PluginManager.RegisterPlugin<GfLipSyncPlugin>(true);
	PluginManager.RegisterPlugin<GfFootIkControllerPlugin>(true);
	PluginManager.RegisterPlugin<GfPcAccessPlugin>(bPadControl);
	PluginManager.RegisterPlugin<GfPcFallIntoColiPlugin>(bPadControl);
	PluginManager.RegisterPlugin<GfPcFadePlugin>(bPadControl);
	PluginManager.RegisterPlugin<GfPcLurePlugin>(bPadControl);
	PluginManager.RegisterPlugin<GfPcLookAtPlugin>(true);
	PluginManager.RegisterPlugin<GfPcTargetIkPlugin>(true);
	PluginManager.RegisterPlugin<GfPcFallDamagePlugin>(bMainChar);
	PluginManager.RegisterPlugin<GfPcFallTimerPlugin>(true);
	PluginManager.RegisterPlugin<GfPcSlidePlugin>(true);
	PluginManager.RegisterPlugin<GfPcAttachPlugin>(true);
	PluginManager.RegisterPlugin<GfPcColiVelocityPlugin>(true);
	PluginManager.RegisterPlugin<GfPcTerrainDamagePlugin>(bMainChar);
	PluginManager.RegisterPlugin<GfPcFallDistancePlugin>(true);
	PluginManager.RegisterPlugin<GfPcWaterSplashPlugin>(true);
	PluginManager.RegisterPlugin<GfPcDeadColiPlugin>(bMainChar);
	PluginManager.RegisterPlugin<GfPcLookAxisPlugin>(true);
	PluginManager.RegisterPlugin<GfPcFallDistanceAchievPlugin>(bMainChar);
	PluginManager.EndSetup();
	PluginManager.SetPluginActive<GfPcColiVelocityPlugin>(true);
	PluginManager.SetPluginActive<GfPcTerrainDamagePlugin>(true);
	PluginManager.SetPluginActive<GfLipSyncPlugin>(true);
	PluginManager.SetPluginActive<GfFootIkControllerPlugin>(true);
	PluginManager.SetPluginActive<GfPcDeadColiPlugin>(true);
	PluginManager.SetPluginActive<GfPcLookAxisPlugin>(true);

	StateMachine.BeginSetup(this, GfPcState_COUNT, 8);

	RegisterFieldStates();
	RegisterBattleStates();

	StateMachine.EndSetup();
	StateMachine.SetState(InParams.State);

	LookPointFrame = GetObj()->GetModelComponent()->CreateBoneFrame("JU_neck");

	if (not LookPointFrame)
	{
		LookPointFrame = GetObj()->GetModelComponent()->CreateBoneFrame("JU_spA");

		if (not LookPointFrame)
		{
			LookPointFrame = GetObj()->GetTransformComponent()->GetFrame();
		}
	}

	if (GfComEffectCaster* EffectCasterComponent = GetObj()->GetEffectCasterComponent())
	{
		EffectCasterComponent->SetChestHeight(PropertyComponent->ChestHeight);
	}
}

void GfComBehaviorPc::RegisterFieldStates()
{
	StateMachine.AddState<StateField>(GfPcState_Field);
	StateMachine.AddState<StateFieldRideOn>(GfPcState_FieldRideOn);
	StateMachine.AddState<StateFieldDead>(GfPcState_FieldDead);
	StateMachine.AddState<StateFieldAlive>(GfPcState_FieldAlive);
	StateMachine.AddState<StateFieldStart>(GfPcState_FieldStart, GfPcState_Field);
	StateMachine.AddState<StateFieldAccess>(GfPcState_FieldAccess, GfPcState_Field);
	StateMachine.AddState<StateFieldTalk>(GfPcState_FieldTalk, GfPcState_Field);
	StateMachine.AddState<StateFieldPrepareBigJump>(GfPcState_FieldPrepareBigJump, GfPcState_Field);
	StateMachine.AddState<StateFieldBigJump>(GfPcState_FieldBigJump, GfPcState_Field);
	StateMachine.AddState<StateFieldLure>(GfPcState_FieldLure, GfPcState_Field);
	StateMachine.AddState<StateFieldExtraControl>(GfPcState_FieldExtraControl, GfPcState_Field);
	StateMachine.AddState<StateFieldOnGround>(GfPcState_FieldOnGround, GfPcState_Field);
	StateMachine.AddState<StateFieldIdle>(GfPcState_FieldIdle, GfPcState_FieldOnGround);
	StateMachine.AddState<StateFieldIdleTurn>(GfPcState_FieldIdleTurn, GfPcState_FieldOnGround);
	StateMachine.AddState<StateFieldStopBrake>(GfPcState_FieldStopBrake, GfPcState_FieldOnGround);
	StateMachine.AddState<StateFieldMoveCommon>(GfPcState_FieldMoveCommon, GfPcState_FieldOnGround);
	StateMachine.AddState<StateFieldMove>(GfPcState_FieldMove, GfPcState_FieldMoveCommon);
	StateMachine.AddState<StateFieldTurn>(GfPcState_FieldTurn, GfPcState_FieldMoveCommon);
	StateMachine.AddState<StateFieldSlide>(GfPcState_FieldSlide, GfPcState_Field);
	StateMachine.AddState<StateFieldSlideMove>(GfPcState_FieldSlideMove, GfPcState_FieldSlide);
	StateMachine.AddState<StateFieldSlideLandBrake>(GfPcState_FieldSlideLandBrake, GfPcState_FieldSlide);
	StateMachine.AddState<StateFieldAir>(GfPcState_FieldAir, GfPcState_Field);
	StateMachine.AddState<StateFieldJump>(GfPcState_FieldJump, GfPcState_FieldAir);
	StateMachine.AddState<StateFieldFall>(GfPcState_FieldFall, GfPcState_FieldAir);
	StateMachine.AddState<StateFieldAirDead>(GfPcState_FieldAirDead, GfPcState_FieldAir);
	StateMachine.AddState<StateFieldLand>(GfPcState_FieldLand, GfPcState_Field);
	StateMachine.AddState<StateFieldLandBig>(GfPcState_FieldLandBig, GfPcState_Field);
	StateMachine.AddState<StateFieldWater>(GfPcState_FieldWater, GfPcState_Field);
	StateMachine.AddState<StateFieldWaterNormal>(GfPcState_FieldWaterNormal, GfPcState_FieldWater);
	StateMachine.AddState<StateFieldWaterIdle>(GfPcState_FieldWaterIdle, GfPcState_FieldWaterNormal);
	StateMachine.AddState<StateFieldWaterIdleTurn>(GfPcState_FieldWaterIdleTurn, GfPcState_FieldWaterNormal);
	StateMachine.AddState<StateFieldWaterSwim>(GfPcState_FieldWaterSwim, GfPcState_FieldWaterNormal);
	StateMachine.AddState<StateFieldWaterBrake>(GfPcState_FieldWaterBrake, GfPcState_FieldWaterNormal);
	StateMachine.AddState<StateFieldWaterDive>(GfPcState_FieldWaterDive, GfPcState_FieldWater);
	StateMachine.AddState<StateFieldWaterSink>(GfPcState_FieldWaterSink, GfPcState_FieldWaterDive);
	StateMachine.AddState<StateFieldWaterRise>(GfPcState_FieldWaterRise, GfPcState_FieldWaterDive);
	StateMachine.AddState<StateFieldWaterSwimSink>(GfPcState_FieldWaterSwimSink, GfPcState_FieldWaterDive);
	StateMachine.AddState<StateFieldWaterSwimRise>(GfPcState_FieldWaterSwimRise, GfPcState_FieldWaterDive);
	StateMachine.AddState<StateFieldWaterPrepareWarp>(GfPcState_FieldWaterPrepareWarp, GfPcState_FieldWater);
	StateMachine.AddState<StateFieldWaterWarpDive>(GfPcState_FieldWaterWarpDive, GfPcState_FieldWaterDive);
	StateMachine.AddState<StateFieldWaterWarpRise>(GfPcState_FieldWaterWarpRise, GfPcState_FieldWaterDive);
	StateMachine.AddState<StateFieldWaterWarpRiseBuddy>(GfPcState_FieldWaterWarpRiseBuddy, GfPcState_FieldWaterDive);
	StateMachine.AddState<StateFieldWaterDead>(GfPcState_FieldWaterDead, GfPcState_FieldWater);
	StateMachine.AddState<StateFieldWaterDeadDive>(GfPcState_FieldWaterDeadDive, GfPcState_FieldWaterDead);
	StateMachine.AddState<StateFieldWaterDeadSink>(GfPcState_FieldWaterDeadSink, GfPcState_FieldWaterDeadDive);
	StateMachine.AddState<StateFieldWaterDeadRise>(GfPcState_FieldWaterDeadRise, GfPcState_FieldWaterDeadDive);
	StateMachine.AddState<StateFieldWaterDeadIdle>(GfPcState_FieldWaterDeadIdle, GfPcState_FieldWaterDead);
	StateMachine.AddState<StateFieldWall>(GfPcState_FieldWall, GfPcState_Field);
	StateMachine.AddState<StateFieldWallPerformance>(GfPcState_FieldWallPerformance, GfPcState_FieldWall);
	StateMachine.AddState<StateFieldWallAdsorptionGround>(GfPcState_FieldWallAdsorptionGround, GfPcState_FieldWallPerformance);
	StateMachine.AddState<StateFieldWallAdsorptionAir>(GfPcState_FieldWallAdsorptionAir, GfPcState_FieldWallPerformance);
	StateMachine.AddState<StateFieldWallAdsorptionUnderGround>(GfPcState_FieldWallAdsorptionUnderGround, GfPcState_FieldWallPerformance);
	StateMachine.AddState<StateFieldWallLand>(GfPcState_FieldWallLand, GfPcState_FieldWallPerformance);
	StateMachine.AddState<StateFieldWallClimbEnd>(GfPcState_FieldWallClimbEnd, GfPcState_FieldWallPerformance);
	StateMachine.AddState<StateFieldOnWall>(GfPcState_FieldOnWall, GfPcState_FieldWall);
	StateMachine.AddState<StateFieldWallIdle>(GfPcState_FieldWallIdle, GfPcState_FieldOnWall);
	StateMachine.AddState<StateFieldWallMove>(GfPcState_FieldWallMove, GfPcState_FieldOnWall);
	StateMachine.AddState<StateFieldWallPrepareJump>(GfPcState_FieldWallPrepareJump, GfPcState_FieldWall);
	StateMachine.AddState<StateFieldWallJump>(GfPcState_FieldWallJump, GfPcState_FieldWall);
	StateMachine.AddState<StateFieldWallJumpStart>(GfPcState_FieldWallJumpStart, GfPcState_FieldWallJump);
	StateMachine.AddState<StateFieldWallJumpMove>(GfPcState_FieldWallJumpMove, GfPcState_FieldWallJump);
	StateMachine.AddState<StateFieldWallJumpEnd>(GfPcState_FieldWallJumpEnd, GfPcState_FieldWallJump);
}

void GfComBehaviorPc::RegisterBattleStates()
{
	StateMachine.AddState<StateBattle>(GfPcState_Battle);
	StateMachine.AddState<StateBattleStart>(GfPcState_BattleStart, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleIdle, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattlePutOutWeapon, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattlePutAwayWeapon, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleMove, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleKizunaMax, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleAttack, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleArts, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleBladeArts, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleBladeChange, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleSpAttack, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleSupport, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleBladeGuard, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleRepelled, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleDown, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleKnockback, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleBreak, GfPcState_Battle);
	StateMachine.AddState<StateBattleDead>(GfPcState_BattleDead, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleRescue, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleMindEye, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleOCG, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleHanaBusterReboot, GfPcState_Battle);
	StateMachine.AddState<StateBattleActionBase>(GfPcState_BattleFormationChange, GfPcState_Battle);
}

void GfComBehaviorPc::IntegrateMove(const fw::UpdateInfo& InUpdateInfo)
{
	ReflectionAdsorption();

	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (not PropertyComponent->IsSalvage())
	{
		switch (PropertyComponent->MoveType)
		{
			case GfPcMoveType_Normal:
				IntegrateMoveNormal(InUpdateInfo, PropertyComponent);
				break;
			case GfPcMoveType_WaterDive:
				IntegrateMoveWaterDive(InUpdateInfo, PropertyComponent);
				break;
			case GfPcMoveType_Wall:
				IntegrateMoveWall(InUpdateInfo, PropertyComponent);
				break;
		}
	}
}

void GfComBehaviorPc::IntegrateMoveNormal(const fw::UpdateInfo& InUpdateInfo, GfComPropertyPc* InPropertyComponent)
{
	GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();
	fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0);

	if (not ColiObj)
	{
		return;
	}

	ResetHeadColiPosition(InPropertyComponent->Transform);

	fw::Transform NewTransform = InPropertyComponent->Transform;
	fw::ColiCharacterProxy Proxy(ColiObj);

	if (InPropertyComponent->IsField() and InPropertyComponent->IsAir())
	{
		Proxy.SetFloor(0.05f);
	}

	const fw::Transform& LocomotionTransform = InPropertyComponent->GetLocomotion();

	mm::Vec3 MoveVector = mm::Quat::Rotate(InPropertyComponent->Transform.Rotation, LocomotionTransform.Position);

	MoveVector += InPropertyComponent->Velocity * InUpdateInfo.ElapsedGameTime;
	MoveVector.Y += InPropertyComponent->VerticalSpeed * InUpdateInfo.ElapsedGameTime;
	MoveVector += InPropertyComponent->SlideDir * InPropertyComponent->SlideSpeed * InUpdateInfo.ElapsedGameTime;

	if (GfGameManager::IsEnableCollisionVelocity())
	{
		MoveVector += InPropertyComponent->CollisionVelocity * GfGameSpeed::GetLayerSpeed(GfObjLayer_Game1) * ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
	}

	if (InPropertyComponent->IsWater())
	{
		float Buoyancy = InPropertyComponent->WaterHeight - InPropertyComponent->ChestHeight - InPropertyComponent->Transform.Position.Y;

		if (Buoyancy < 0.0001f and Buoyancy >= 0.0f)
		{
			Buoyancy = 0.0f;
		}

		MoveVector.Y = Buoyancy;
	}

	mm::Vec3 Gravity = mm::Vec3(0.0f, InPropertyComponent->GetGravity() * InUpdateInfo.ElapsedGameTime, 0.0f);
	mm::Vec3 ProxyMoveVector;

	Proxy.Integrate(MoveVector, Gravity, ProxyMoveVector);

	bool bInvalidWater = false;

	if (InPropertyComponent->IsInvalidWater())
	{
		const GfEnvSensorParams* EnvSensorParams = GetObj()->GetEnvSensorComponent()->GetParams();
		GfEnvSensorVertInfo VerticalInfo;
		GfEnvSensorVertPacket VerticalSearchPacket;

		VerticalSearchPacket.CheckFlags.Set(GfEnvSensorFlag_Ground);
		VerticalSearchPacket.CheckFlags.Set(GfEnvSensorFlag_Water);
		VerticalSearchPacket.DownDir = InPropertyComponent->LocalDownDir;
		VerticalSearchPacket.StartDistance = -EnvSensorParams->SearchVertUp;
		VerticalSearchPacket.EndDistance = EnvSensorParams->SearchVertDown;
		VerticalSearchPacket.Data = &VerticalInfo;

		GfEnvSensor::SearchVertical(NewTransform.Position + ProxyMoveVector, VerticalSearchPacket);

		if (VerticalSearchPacket.ResultFlags.Test(GfEnvSensorFlag_Water))
		{
			if ((VerticalInfo.Water.Height - VerticalInfo.Ground.Position.Y) >= InPropertyComponent->ChestHeight)
			{
				bInvalidWater = true;
			}
		}
	}

	if (not bInvalidWater)
	{
		NewTransform.Position += ProxyMoveVector;
	}

	NewTransform.Rotation = mm::Quat::Mul(NewTransform.Rotation, LocomotionTransform.Rotation);
	NewTransform.Rotation = mm::Quat::Mul(NewTransform.Rotation, mm::Quat::Yaw(InPropertyComponent->AngularVelocity * InUpdateInfo.ElapsedGameTime));

	DetectHead(InPropertyComponent, ColiObj, Gravity, NewTransform);

	InPropertyComponent->SetTransform(NewTransform);
}

void GfComBehaviorPc::IntegrateMoveWaterDive(const fw::UpdateInfo& InUpdateInfo, GfComPropertyPc* InPropertyComponent)
{
	GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();
	fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0);

	if (not ColiObj)
	{
		return;
	}

	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();

	fw::Transform NewTransform = InPropertyComponent->Transform;
	fw::ColiCharacterProxy Proxy(ColiObj);
	const fw::Transform& LocomotionTransform = InPropertyComponent->GetLocomotion();
	mm::Vec3 MoveVector = mm::Quat::Rotate(TransformComponent->GetChildFrame()->GetSyncedWorldRotation(), LocomotionTransform.Position);

	MoveVector += InPropertyComponent->Velocity * InUpdateInfo.ElapsedGameTime;
	MoveVector.Y += InPropertyComponent->VerticalSpeed * InUpdateInfo.ElapsedGameTime;

	if (GfGameManager::IsEnableCollisionVelocity())
	{
		MoveVector += InPropertyComponent->CollisionVelocity * GfGameSpeed::GetLayerSpeed(GfObjLayer_Game1) * ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
	}

	mm::Vec3 Gravity = mm::Vec3(0.0f, InPropertyComponent->GetGravity() * InUpdateInfo.ElapsedGameTime, 0.0f);
	mm::Vec3 ProxyMoveVector;

	Proxy.Integrate(MoveVector, Gravity, ProxyMoveVector);

	ProxyMoveVector.Y = 0.0f;

	NewTransform.Position += ProxyMoveVector;
	NewTransform.Rotation = mm::Quat::Mul(NewTransform.Rotation, LocomotionTransform.Rotation);
	NewTransform.Rotation = mm::Quat::Mul(NewTransform.Rotation, mm::Quat::Yaw(InPropertyComponent->AngularVelocity * InUpdateInfo.ElapsedGameTime));

	InPropertyComponent->SetTransform(NewTransform);
	InPropertyComponent->SetChildFrameHeight(TransformComponent->GetChildFrame()->GetLocalPosition().Y + MoveVector.Y);
}

void GfComBehaviorPc::IntegrateMoveWall(const fw::UpdateInfo& InUpdateInfo, GfComPropertyPc* InPropertyComponent)
{
	GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();
	fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0);

	if (not ColiObj)
	{
		return;
	}

	fw::ColiCharacterProxy Proxy(ColiObj);
	const fw::Transform& LocomotionTransform = InPropertyComponent->GetLocomotion();
	const GfEnvObstacleInfo* WallInfo = InPropertyComponent->GetWallInfoBase();

	if (not WallInfo)
	{
		return;
	}

	fw::Transform NewTransform = InPropertyComponent->Transform;
	const GfPcFieldWallParams* WallParams = InPropertyComponent->GetWallParams();
	mm::Vec3 MoveVector = mm::Plane::GetNormal(WallInfo->Plane) * WallParams->WallFloat;
	mm::Vec3 ProxyMoveVector;

	Proxy.Integrate(MoveVector, mm::Vec3::Zero, ProxyMoveVector);

	NewTransform.Position += ProxyMoveVector;

	ColiObj->SetMatrixInstantly(mm::Mat44::RotationTranslation(NewTransform.Rotation, NewTransform.Position));

	MoveVector = mm::Quat::Rotate(InPropertyComponent->Transform.Rotation, LocomotionTransform.Position);
	MoveVector += InPropertyComponent->Velocity * InUpdateInfo.ElapsedGameTime;
	MoveVector.Y += InPropertyComponent->VerticalSpeed * InUpdateInfo.ElapsedGameTime;

	if (const GfEnvGroundInfo* GroundInfo = InPropertyComponent->GetGroundInfo())
	{
		float NewHeightOverGround = (NewTransform.Position.Y + MoveVector.Y) - GroundInfo->Position.Y;

		if (NewHeightOverGround <= 0.0f)
		{
			MoveVector -= mm::Plane::GetNormal(GroundInfo->Plane) * NewHeightOverGround;
		}
	}

	Proxy.Integrate(MoveVector, mm::Vec3::Zero, ProxyMoveVector);

	NewTransform.Position += ProxyMoveVector;

	ColiObj->SetMatrixInstantly(mm::Mat44::RotationTranslation(NewTransform.Rotation, NewTransform.Position));

	GfEnvSensorHorzInfo HorizontalInfo;
	GfEnvSensorHorzPacket HorizontalSearchPacket;

	HorizontalSearchPacket.CheckFlags.Set(GfEnvSensorFlag_Wall);

	if (InPropertyComponent->IsWallDescend())
	{
		HorizontalSearchPacket.ForwardDir = mm::Plane::GetNormal(WallInfo->Plane);
	}
	else
	{
		HorizontalSearchPacket.ForwardDir = InPropertyComponent->GetLocalFrontDir();
	}

	HorizontalSearchPacket.StartDistance = 0.0f;
	HorizontalSearchPacket.EndDistance = WallParams->MoveSearchLength;
	HorizontalSearchPacket.WallHeight = 0.05f;
	HorizontalSearchPacket.Data = &HorizontalInfo;

	GfEnvSensor::SearchHorizontal(NewTransform.Position, HorizontalSearchPacket);

	mm::Plane WallPlane = WallInfo->Plane;

	if (HorizontalSearchPacket.ResultFlags.Test(GfEnvSensorFlag_Wall) and (HorizontalInfo.Wall.MaterialFlags & fw::ColiMaterialFlag_Climb))
	{
		WallPlane = HorizontalInfo.Wall.Plane;
	}

	mm::Vec3 WallNormal = mm::Plane::GetNormal(WallPlane);

	MoveVector = WallNormal * (InPropertyComponent->WallClimbDistance - mm::Plane::Distance(WallPlane, NewTransform.Position));

	Proxy.Integrate(MoveVector, mm::Vec3::Zero, ProxyMoveVector);

	NewTransform.Position += ProxyMoveVector;

	NewTransform.Rotation = mm::Quat::Mul(NewTransform.Rotation, LocomotionTransform.Rotation);
	NewTransform.Rotation = mm::Quat::Mul(NewTransform.Rotation, mm::Quat::Yaw(InPropertyComponent->AngularVelocity * InUpdateInfo.ElapsedGameTime));

	mm::Vec3 WallSide = mm::Vec3::Normalize(mm::Vec3::Cross(WallNormal, mm::Vec3::UnitY));

	if (not mm::Vec3::IsNearlyZero(WallSide))
	{
		mm::Vec3 WallUp = mm::Vec3::Normalize(mm::Vec3::Cross(-WallNormal, WallSide));
		mm::Mat44 WallMatrix = mm::Mat44(WallSide, WallUp, -WallNormal);
		mm::Vec3 WallAngles = mm::Vec3::NormalizeRotation(mm::Mat44::ToRollPitchYaw(WallMatrix));
		mm::Vec3 PcAngles = mm::Vec3::NormalizeRotation(mm::Quat::ToRollPitchYaw(NewTransform.Rotation));
		mm::Vec3 DiffAngles = mm::Vec3::NormalizeRotation(WallAngles - PcAngles);
		mm::Vec3 DiffSigns = mm::Vec3::Sign(DiffAngles);
		mm::Vec3 RotAngles = DiffAngles * DiffSigns;

		if (RotAngles.X >= WallParams->RotThresholdX)
		{
			RotAngles.X = mm::Math::Min(RotAngles.X, WallParams->RotSpeedX * InUpdateInfo.ElapsedGameTime);
		}
		else
		{
			RotAngles.X = 0.0f;
		}

		if (RotAngles.Y >= WallParams->RotThresholdY)
		{
			RotAngles.Y = mm::Math::Min(RotAngles.Y, WallParams->RotSpeedY * InUpdateInfo.ElapsedGameTime);
		}
		else
		{
			RotAngles.Y = 0.0f;
		}

		if (RotAngles.Z >= WallParams->RotThresholdZ)
		{
			RotAngles.Z = mm::Math::Min(RotAngles.Z, WallParams->RotSpeedZ * InUpdateInfo.ElapsedGameTime);
		}
		else
		{
			RotAngles.Z = 0.0f;
		}

		NewTransform.Rotation = mm::Quat::RollPitchYaw(PcAngles + RotAngles * DiffSigns);
	}

	InPropertyComponent->SetTransform(NewTransform);
}

bool GfComBehaviorPc::Warp()
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	switch (PropertyComponent->WarpType)
	{
		case GfPcWarpType_Normal:
			return WarpNormal(PropertyComponent);
		case GfPcWarpType_Wall:
			return WarpWall(PropertyComponent);
		case GfPcWarpType_Battle:
			return WarpBattle(PropertyComponent);
		case GfPcWarpType_FallDead:
			return WarpFallDead(PropertyComponent);
	}

	return false;
}

bool GfComBehaviorPc::WarpBattle(GfComPropertyPc* InPropertyComponent)
{
	fw::ReferenceFrame* Frame = GetObj()->GetTransformComponent()->GetRootFrame();

	Frame->SetWorldTransform(InPropertyComponent->WarpTransform);

	if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
	{
		ColiObj->SetMatrixInstantly(mm::Mat44::RotationTranslation(InPropertyComponent->WarpTransform.Rotation, InPropertyComponent->WarpTransform.Position));
	}

	ResetHeadColiPosition(InPropertyComponent->WarpTransform);

	return true;
}

bool GfComBehaviorPc::WarpExternal(GfComPropertyPc* InPropertyComponent, const fw::Transform& InTransform)
{
	OnWarpBeforeTransform(InPropertyComponent);

	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();

	TransformComponent->GetRootFrame()->SetWorldTransform(InTransform);

	GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();

	if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
	{
		ColiObj->SetMatrixInstantly(mm::Mat44::RotationTranslation(InTransform.Rotation, InTransform.Position));
	}

	ResetHeadColiPosition(InTransform);
	OnWarpAfterTransform(InPropertyComponent);

	return true;
}

bool GfComBehaviorPc::WarpFallDead(GfComPropertyPc* InPropertyComponent)
{
	return WarpNormal(InPropertyComponent);
}

bool GfComBehaviorPc::WarpNormal(GfComPropertyPc* InPropertyComponent)
{
	const GfPcWarpParams* WarpParams = InPropertyComponent->GetWarpParams();
	const fw::Transform& FollowTransform = GfGamePlayerFormation::GetFollowTransform(InPropertyComponent->FormationIndex);
	fw::Transform WarpTransform = InPropertyComponent->WarpTransform;
	mm::Vec3 WarpPos;

	navi::StraightLineResult NaviResult = fw::NaviUtil::TestStraightLine(WarpPos, FollowTransform.Position, WarpTransform.Position, WarpParams->NaviSearchUp, WarpParams->NaviSearchDown);

	if (NaviResult == navi::StraightLineResult_Partial)
	{
		return false;
	}

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Damage | fw::ColiMaterialFlag_Kill | fw::ColiMaterialFlag_Climb | fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Move | fw::ColiMaterialFlag_Ladder | fw::ColiMaterialFlag_Solid;

	fw::ColiQuery::TestLine(QueryResult, WarpTransform.Position + mm::Vec3::UnitY * 3.0f, WarpTransform.Position - mm::Vec3::UnitY * 3.0f, QueryParams);

	if (QueryResult.HitCount > 0)
	{
		WarpPos = QueryResult.Hits[0].Position;
	}
	else
	{
		if (NaviResult == navi::StraightLineResult_Invalid)
		{
			return false;
		}
	}

	if (InPropertyComponent->IsWater() and InPropertyComponent->IsDead())
	{
		InPropertyComponent->SetChildFrameHeight(0.0f);
	}

	PluginManager.SetPluginActive<GfPcAttachPlugin>(false);

	WarpTransform.Position = WarpPos;

	fw::ReferenceFrame* Frame = GetObj()->GetTransformComponent()->GetRootFrame();

	Frame->SetWorldTransform(WarpTransform);

	if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
	{
		ColiObj->SetMatrixInstantly(mm::Mat44::RotationTranslation(WarpTransform.Rotation, WarpTransform.Position));
	}

	ResetHeadColiPosition(WarpTransform);

	PluginManager.SetPluginActive<GfPcAttachPlugin>(true);

	return true;
}

bool GfComBehaviorPc::WarpWall(GfComPropertyPc* InPropertyComponent)
{
	const GfPcWarpParams* WarpParams = InPropertyComponent->GetWarpParams();
	GfEnvSensorHorzInfo HorizontalInfo;
	GfEnvSensorHorzPacket HorizontalSearchPacket;

	HorizontalSearchPacket.CheckFlags.Set(GfEnvSensorFlag_Wall);
	HorizontalSearchPacket.ForwardDir = fw::Transform::TransformDir(InPropertyComponent->WarpTransform, mm::Vec3::UnitZ);
	HorizontalSearchPacket.StartDistance = 0.0f;
	HorizontalSearchPacket.EndDistance = WarpParams->WallSearchDistance;
	HorizontalSearchPacket.WallHeight = InPropertyComponent->GetEnvSensor().GetWallHeight();
	HorizontalSearchPacket.Data = &HorizontalInfo;

	GfEnvSensor::SearchHorizontal(InPropertyComponent->WarpTransform.Position, HorizontalSearchPacket);

	if (not HorizontalSearchPacket.ResultFlags.Test(GfEnvSensorFlag_Wall))
	{
		return false;
	}

	if (not (HorizontalInfo.Wall.MaterialFlags & fw::ColiMaterialFlag_Climb))
	{
		return false;
	}

	fw::ReferenceFrame* Frame = GetObj()->GetTransformComponent()->GetRootFrame();

	Frame->SetWorldTransform(InPropertyComponent->WarpTransform);

	InPropertyComponent->SetOnWallInfo(&HorizontalInfo.Wall);

	if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
	{
		ColiObj->SetMatrixInstantly(mm::Mat44::RotationTranslation(InPropertyComponent->WarpTransform.Rotation, InPropertyComponent->WarpTransform.Position));
	}

	ResetHeadColiPosition(InPropertyComponent->WarpTransform);

	return true;
}

void GfComBehaviorPc::OnWarp(GfComPropertyPc* InPropertyComponent)
{
	switch (InPropertyComponent->WarpType)
	{
		case GfPcWarpType_Normal:
			OnWarpNormal(InPropertyComponent);
			break;
		case GfPcWarpType_Wall:
			OnWarpWall(InPropertyComponent);
			break;
		case GfPcWarpType_Battle:
			OnWarpBattle(InPropertyComponent);
			break;
		case GfPcWarpType_FallDead:
			OnWarpFallDead(InPropertyComponent);
			break;
	}
}

void GfComBehaviorPc::OnWarpNormal(GfComPropertyPc* InPropertyComponent)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	GfComEnvSensor* EnvSensorComponent = GetObj()->GetEnvSensorComponent();
	GfComAsm* AsmComponent = GetObj()->GetAsmComponent();

	EnvSensorComponent->UpdateEnv(TransformComponent->GetRootFrame()->GetSyncedWorldTransform());

	InPropertyComponent->Flush();

	if (InPropertyComponent->IsWater() and InPropertyComponent->IsDead())
	{
		if (GfGameManager::IsBattle())
		{
			InPropertyComponent->BattleStartCondition = GfPcBattleStartCondition_Dead;

			StateMachine.SetState(GfPcState_BattleStart);
		}
	}
	else
	{
		if (InPropertyComponent->WaterState == GfPcWaterState_Swim)
		{
			if (AsmComponent and AsmComponent->SetState("S_wateridle"))
			{
				StateMachine.SetState(GfPcState_FieldWaterIdle);

				if (GfGameRide::IsVehicle(GetObjHandle()))
				{
					NotifyRiderEvent(GfPcRiderEventType_Warp);
				}
			}
		}
		else
		{
			if (AsmComponent and AsmComponent->SetState("S_idle"))
			{
				StateMachine.SetState(GfPcState_FieldIdle);

				if (GfGameRide::IsVehicle(GetObjHandle()))
				{
					NotifyRiderEvent(GfPcRiderEventType_Warp);
				}
			}
		}
	}

	InPropertyComponent->Velocity = mm::Vec3::Zero;
	InPropertyComponent->AngularVelocity = 0.0f;
	InPropertyComponent->VerticalSpeed = 0.0f;
	InPropertyComponent->SlideSpeed = 0.0f;
	InPropertyComponent->SetOnSlide(false);
	InPropertyComponent->SetLanding(true);

	if (GfComDynamics* DynamicsComponent = GetObj()->GetDynamicsComponent())
	{
		DynamicsComponent->ResetMovement();
	}

	if (GfPcFallDamagePlugin* FallDamagePlugin = GetPluginManager().GetPlugin<GfPcFallDamagePlugin>())
	{
		FallDamagePlugin->CacheMaxHeight(true);
	}

	if (GfPcFallDistancePlugin* FallDistancePlugin = GetPluginManager().GetPlugin<GfPcFallDistancePlugin>())
	{
		FallDistancePlugin->CacheMaxHeight(true);
	}

	const GfPcWarpParams* WarpParams = InPropertyComponent->GetWarpParams();

	GfObjAcc(GetObjHandle()).SetAlphaNormal(0.0f);
	GfSmallComObjAlpha::Create(GetObjHandle(), 0.0f, 0.0f);
	GfSmallComObjAlpha::Create(GetObjHandle(), WarpParams->FadeTime, 1.0f);

	if (GfObj* Obj = GetObj())
	{
		GfMsgObjStopAutoHeal StopAutoHealMsg;

		StopAutoHealMsg.bStop = false;

		Obj->ReceiveMessage(StopAutoHealMsg);

		GfMsgObjFlushSound FlushSoundMsg;

		Obj->ReceiveMessage(FlushSoundMsg);
	}
}

void GfComBehaviorPc::OnWarpWall(GfComPropertyPc* InPropertyComponent)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	GfComEnvSensor* EnvSensorComponent = GetObj()->GetEnvSensorComponent();

	EnvSensorComponent->UpdateEnv(TransformComponent->GetRootFrame()->GetSyncedWorldTransform());

	InPropertyComponent->Flush();

	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		if (AsmComponent->SetState("S_climbidle_base"))
		{
			StateMachine.SetState(GfPcState_FieldWallIdle);
		}
	}

	if (GfComDynamics* DynamicsComponent = GetObj()->GetDynamicsComponent())
	{
		DynamicsComponent->ResetMovement();
	}

	const GfPcWarpParams* WarpParams = InPropertyComponent->GetWarpParams();

	GfObjAcc(GetObjHandle()).SetAlphaNormal(0.0f);
	GfSmallComObjAlpha::Create(GetObjHandle(), 0.0f, 0.0f);
	GfSmallComObjAlpha::Create(GetObjHandle(), WarpParams->FadeTime, 1.0f);
}

void GfComBehaviorPc::OnWarpBattle(GfComPropertyPc* InPropertyComponent)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	GfComEnvSensor* EnvSensorComponent = GetObj()->GetEnvSensorComponent();

	EnvSensorComponent->UpdateEnv(TransformComponent->GetRootFrame()->GetSyncedWorldTransform());

	InPropertyComponent->Flush();

	InPropertyComponent->SlideSpeed = 0.0f;
	InPropertyComponent->SetOnSlide(false);

	if (GfComDynamics* DynamicsComponent = GetObj()->GetDynamicsComponent())
	{
		DynamicsComponent->ResetMovement();
	}

	if (GfPcFallDamagePlugin* FallDamagePlugin = GetPluginManager().GetPlugin<GfPcFallDamagePlugin>())
	{
		FallDamagePlugin->CacheMaxHeight(true);
	}

	if (GfPcFallDistancePlugin* FallDistancePlugin = GetPluginManager().GetPlugin<GfPcFallDistancePlugin>())
	{
		FallDistancePlugin->CacheMaxHeight(true);
	}
}

void GfComBehaviorPc::OnWarpFallDead(GfComPropertyPc* InPropertyComponent)
{
	OnWarpNormal(InPropertyComponent);

	InPropertyComponent->SetDead(false);
}

void GfComBehaviorPc::OnWarpBeforeTransform(GfComPropertyPc* InPropertyComponent)
{
	SetEnableAttach(false);
}

void GfComBehaviorPc::OnWarpAfterTransform(GfComPropertyPc* InPropertyComponent)
{
	SetEnableAttach(true);
}

void GfComBehaviorPc::OnLandSliding()
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();
	const GfPcSlideParams* SlideParams = PropertyComponent->GetSlideParams();

	PropertyComponent->SlideSpeed = mm::Math::Min(PropertyComponent->SlideSpeed, SlideParams->EndSpeed);
	PropertyComponent->Velocity = mm::Vec3::Zero;
}

void GfComBehaviorPc::NotifyGround()
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (GfPcFallDamagePlugin* FallDamagePlugin = PluginManager.GetPlugin<GfPcFallDamagePlugin>())
	{
		if (PropertyComponent->WaterState == GfPcWaterState_Swim)
		{
			bool bDisableDamage = FallDamagePlugin->IsDisableDamage();

			FallDamagePlugin->SetDisableDamage(true);
			FallDamagePlugin->SetActive(false);
			FallDamagePlugin->SetDisableDamage(bDisableDamage);
		}
		else
		{
			FallDamagePlugin->SetActive(not PropertyComponent->IsLanding());
		}
	}

	if (GfPcFallDistancePlugin* FallDistancePlugin = PluginManager.GetPlugin<GfPcFallDistancePlugin>())
	{
		FallDistancePlugin->SetActive(not PropertyComponent->IsLanding());
	}

	if (GfPcSlidePlugin* SlidePlugin = PluginManager.GetPlugin<GfPcSlidePlugin>())
	{
		if (PropertyComponent->IsOnSlide())
		{
			SlidePlugin->SetActive(true);
		}
		else if (PropertyComponent->SlideSpeed <= FLT_EPSILON)
		{
			SlidePlugin->SetActive(false);
		}
	}
}

void GfComBehaviorPc::NotifyTurn()
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsMainPc())
	{
		GfGamePlayerFormation::FlipFormation();
	}
}

void GfComBehaviorPc::NotifyJumpEnd()
{
	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(GetObjHandle(), GfObjMountSlot_Extra))
	{
		GfMsgPcFieldNotifyExtraEvent NotifyExtraMsg;

		AppendHandles->ReceiveMessage(GetObj(), NotifyExtraMsg);
	}
}

void GfComBehaviorPc::NotifySkillAction(bool bInStart)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (GfObj* SkillActionObj = GfObjUtil::GetObj(PropertyComponent->SkillActionObjHandle))
	{
		GfMsgPcFieldNotifySkillEvent NotifySkillEventMsg;

		NotifySkillEventMsg.Type = bInStart ? GfPcSkillEventType_Start : GfPcSkillEventType_Stop;

		SkillActionObj->ReceiveMessage(GetObj(), NotifySkillEventMsg);

		if (not bInStart)
		{
			PropertyComponent->SkillActionObjHandle = GfObjHandle();
		}
	}
}

void GfComBehaviorPc::NotifyRiderEvent(GfPcRiderEventType InType)
{
	GfMsgPcFieldNotifyRiderEvent NotifyRiderEventMsg;

	NotifyRiderEventMsg.Type = InType;

	SendMessageToRider(NotifyRiderEventMsg);
}

void GfComBehaviorPc::NotifyDead(GfDeadType InType, bool bInPlayerDeadSequence)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetDead(true);

	if (PropertyComponent->IsPadControl() and bInPlayerDeadSequence)
	{
		if (PropertyComponent->IsPlayerDeadSequence())
		{
			if (InType == GfDeadType_FallOut)
			{
				GfPlayFactory::CreatePlayerDead(InType);
			}
		}
		else
		{
			PropertyComponent->SetPlayerDeadSequence(true);

			GfPlayFactory::CreatePlayerDead(InType);
		}
	}
}

void GfComBehaviorPc::NotifyRevival()
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetDead(false);
}

void GfComBehaviorPc::ApplyFieldDamage(uint32 InDamageRate)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();
	GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty();

	if (StatusProperty->Hp == 0 or StatusProperty->bBattleCamera)
	{
		return;
	}

	float ReduceRate = mm::Math::Clamp(GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_EnvDamageDown] / 100.0f, 0.0f, 0.8f);
	GfObjAcc ObjAcc(GetObjHandle());
	uint32 DriverId = 0;

	if (ObjAcc.GetType() == GfObjType_Driver)
	{
		DriverId = ObjAcc.GetId();
	}
	else if (ObjAcc.GetType() == GfObjType_Blade)
	{
		DriverId = GfDataBlade::GetDriverId(ObjAcc.GetBladeId());
	}

	if (DriverId)
	{
		ReduceRate += GfDataDriver::IntegrateAccessoryEffect(DriverId, GfEnhanceEffectId_TerrainDamageDown);
		ReduceRate += GfDataDriver::IntegrateOrbEffect(DriverId, NO_INDEX, GfEnhanceEffectId_TerrainDamageDown);
	}

	uint32 Damage = GfFieldDamageManager::CalculateDamage(StatusProperty->HpMax, InDamageRate, mm::Math::Sat(ReduceRate));

	if (not PropertyComponent->IsPadControl())
	{
		Damage = mm::Math::Min(Damage, StatusProperty->Hp - 1);
	}

	if (Damage != 0)
	{
		GfMsgObjDamage DamageMsg;

		DamageMsg.Type = GfDamageType_Field;
		DamageMsg.HpDamage = Damage;
		DamageMsg.DisplayDamage = Damage;
		DamageMsg.bDispUI = true;

		GetObj()->ReceiveMessage(DamageMsg);
	}
}

void GfComBehaviorPc::RequestGetOffRider()
{
	GfMsgGameRideEvent RideEventMsg;

	RideEventMsg.Type = GfGameRideEventType_GetDown;

	GfGameRide::GetPtr()->ReceiveMessage(GetObj(), RideEventMsg);
}

void GfComBehaviorPc::StartWaterWarpFade()
{
	PluginManager.SetPluginActive<GfPcFadePlugin>(true);
}

void GfComBehaviorPc::SetTarget(GfObjHandle InObjHandle)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsMainPc())
	{
		GfGameTarget::ChangeTarget(InObjHandle);
	}
	else
	{
		GfMsgGameChangeTarget ChangeTargetMsg;

		ChangeTargetMsg.ObjHandle = InObjHandle;

		GetObj()->ReceiveMessage(ChangeTargetMsg);
	}
}

void GfComBehaviorPc::SendMessageToBuddy(fw::Message& InMsg)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (GfObj* BuddyObj = GfObjUtil::GetObj(PropertyComponent->GetBuddyObjHandle()))
	{
		BuddyObj->ReceiveMessage(GetObj(), InMsg);
	}
}

void GfComBehaviorPc::SendMessageToRider(fw::Message& InMsg)
{
	if (not GfGameRide::IsVehicle(GetObjHandle()))
	{
		return;
	}

	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (GfObj* RiderObj = GfObjUtil::GetObj(PropertyComponent->GetBuddyObjHandle()))
	{
		RiderObj->ReceiveMessage(GetObj(), InMsg);
	}
}

void GfComBehaviorPc::SendMessageToDrivers(fw::Message& InMsg)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjHandle ObjHandle = GfGameParty::GetHandleDriver(i);

		if (ObjHandle != GetObjHandle())
		{
			if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
			{
				Obj->ReceiveMessage(GetObj(), InMsg);
			}
		}
	}
}

void GfComBehaviorPc::SendMessageToBlades(fw::Message& InMsg)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjHandle ObjHandle = GfGameParty::GetHandleBlade(i);

		if (ObjHandle != GetObjHandle())
		{
			if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
			{
				Obj->ReceiveMessage(GetObj(), InMsg);
			}
		}
	}
}

void GfComBehaviorPc::SendMessageToOthers(fw::Message& InMsg)
{
	SendMessageToDrivers(InMsg);
	SendMessageToBlades(InMsg);
}

void GfComBehaviorPc::SendMessageMainChar(fw::Message& InMsg)
{
	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		if (GfGamePlayerFormation::IsMainChar(i))
		{
			GfObjHandle ObjHandle = GfGamePlayerFormation::GetObjHandle(i);

			if (ObjHandle != GetObjHandle())
			{
				if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
				{
					Obj->ReceiveMessage(GetObj(), InMsg);
				}
			}
		}
	}
}

void GfComBehaviorPc::SendMessageWallChildren(fw::Message& InMsg)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	for (uint32 i = 1; i < GF_FORMATION_MAX; ++i)
	{
		if ((PropertyComponent->IsMainPc() and GfGamePlayerFormation::IsMainChar(i))
			or PropertyComponent->FormationIndex == GfGamePlayerFormation::GetFollowIndex(i))
		{
			if (GfObj* Obj = GfObjUtil::GetObj(GfGamePlayerFormation::GetObjHandle(i)))
			{
				Obj->ReceiveMessage(GetObj(), InMsg);
			}
		}
	}
}

void GfComBehaviorPc::ReflectionAdsorption()
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();
	GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();
	fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0);

	if (not ColiObj)
	{
		return;
	}

	float Adsorption = 0.005f;

	if (PropertyComponent->IsGravity())
	{
		const GfPcMoveParams* MoveParams = PropertyComponent->CommonParamList->GetParam<GfPcMoveParams>(GfParamPcCommon_Move);

		if (const GfEnvGroundInfo* GroundInfo = PropertyComponent->GetGroundInfo())
		{
			float Angle = mm::Vec3::Angle(mm::Plane::GetNormal(GroundInfo->Plane), mm::Vec3::UnitY);
			float Alpha = mm::Math::Sat(mm::Math::RadToDeg(Angle) / MoveParams->AdsorptionMaxAngle);

			Adsorption = mm::Math::LerpStable(MoveParams->AdsorptionMin, MoveParams->AdsorptionMax, Alpha);
		}
		else
		{
			Adsorption = MoveParams->AdsorptionMin;
		}
	}
	else
	{
		if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
		{
			if (mm::String::Equals(AsmComponent->GetState(), "S_jump_01"))
			{
				Adsorption = 0.026f;
			}
		}
	}

	ColiObj->SetAdsorption(Adsorption);
}

void GfComBehaviorPc::ResetCameraForWall(float InDuration)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsPadControl())
	{
		GfGamePlayerCamera::ResetCameraClimb(InDuration);
	}
}

void GfComBehaviorPc::ResetHeadColiPosition(const fw::Transform& InTransform)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->HeadDistance > FLT_EPSILON)
	{
		PropertyComponent->HeadColiPosition = CalcHeadColiPosition(PropertyComponent->HeadDistance, InTransform);
	}
}

mm::Vec3 GfComBehaviorPc::CalcHeadColiPosition(float InHeadDistance, const fw::Transform& InTransform)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();
	mm::Vec3 SideDir = fw::Transform::TransformDir(InTransform, mm::Vec3::UnitX);
	mm::Vec3 UpDir = mm::Vec3::UnitY;

	if (const GfEnvGroundInfo* GroundInfo = PropertyComponent->GetGroundInfo())
	{
		UpDir = mm::Plane::GetNormal(GroundInfo->Plane);
	}

	mm::Vec3 ForwardDir = mm::Vec3::Normalize(mm::Vec3::Cross(SideDir, UpDir));

	if (mm::Vec3::IsNearlyZero(ForwardDir))
	{
		ForwardDir = fw::Transform::TransformDir(InTransform, mm::Vec3::UnitZ);
	}

	return InTransform.Position + (ForwardDir * InHeadDistance);
}

void GfComBehaviorPc::DetectHead(GfComPropertyPc* InPropertyComponent, fw::ColiObj* InColiObj, const mm::Vec3& InGravity, fw::Transform& InOutTransform)
{
	if (InColiObj->TestState(fw::ColiObjState_Deactivate) or not InPropertyComponent->IsHeadDetect())
	{
		return;
	}

	float HeadDistance = InPropertyComponent->HeadDistance;

	if (HeadDistance <= FLT_EPSILON)
	{
		return;
	}

	const fw::ColiShape& Shape = InColiObj->GetShape();

	if (Shape.Type != fw::ColiShapeType_Char)
	{
		return;
	}

	idcoli::MoveQuery MoveQuery;

	MoveQuery.SetShapeParams(Shape.Char.Radius, Shape.Char.Height);
	MoveQuery.SetTestChar(true);
	MoveQuery.SetTestGrand(true);
	MoveQuery.SetTestGrandChar(true);
	MoveQuery.SetOffMaterialPropertyBitmap(fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Kill | fw::ColiMaterialFlag_Obstacle | fw::ColiMaterialFlag_Pc);
	MoveQuery.SetAccurate(true);

	mm::Vec3 HeadMoveVector = CalcHeadColiPosition(HeadDistance, InOutTransform) - InPropertyComponent->HeadColiPosition;

	MoveQuery.Move(InPropertyComponent->HeadColiPosition, HeadMoveVector + InGravity);

	mm::Vec3 PushVector = MoveQuery.GetMoveVector() - HeadMoveVector;

	PushVector.Y = 0.0f;

	InColiObj->SetMatrixInstantly(mm::Mat44::RotationTranslation(InOutTransform.Rotation, InOutTransform.Position));

	if (mm::Math::Abs(PushVector.X) > MM_SMALL_FLOAT or mm::Math::Abs(PushVector.Z) > MM_SMALL_FLOAT)
	{
		mm::Vec3 Gravity = InGravity;

		if (mm::Vec3::IsNearlyZero(Gravity))
		{
			Gravity = mm::Vec3::UnitY * -0.001f;
		}

		float Adsorption = InColiObj->GetAdsorption();

		if (InColiObj->TestAttr(fw::ColiObjAttr_Landing))
		{
			InColiObj->SetAdsorption(0.1f);
		}

		fw::ColiCharacterProxy Proxy(InColiObj);
		mm::Vec3 ProxyMoveVector;

		Proxy.Integrate(PushVector, Gravity, ProxyMoveVector);

		InColiObj->SetAdsorption(Adsorption);

		InOutTransform.Position += ProxyMoveVector;
	}

	InPropertyComponent->HeadColiPosition = CalcHeadColiPosition(HeadDistance, InOutTransform);
}

void GfComBehaviorPc::ProcMsgPcGetState(fw::MessageObj* InSender, GfMsgPcGetState& InMsg)
{
	InMsg.State = StateMachine.GetState();
}

void GfComBehaviorPc::ProcMsgPcResetState(fw::MessageObj* InSender, GfMsgPcResetState& InMsg)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (not PropertyComponent->IsRide())
	{
		PropertyComponent->Flush();

		OnWarpNormal(PropertyComponent);
	}
}

void GfComBehaviorPc::ProcMsgPcGetLookPoint(fw::MessageObj* InSender, GfMsgPcGetLookPoint& InMsg)
{
	if (LookPointFrame)
	{
		InMsg.Point = LookPointFrame->GetSyncedWorldPosition();
		InMsg.bValid = true;
	}
}

void GfComBehaviorPc::ProcMsgPcApplyFieldDamage(fw::MessageObj* InSender, GfMsgPcApplyFieldDamage& InMsg)
{
	ApplyFieldDamage(InMsg.DamageRate);
}

void GfComBehaviorPc::ProcMsgPcFieldWarp(fw::MessageObj* InSender, GfMsgPcFieldWarp& InMsg)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsField())
	{
		if (InMsg.bImmediate)
		{
			WarpExternal(PropertyComponent, InMsg.Transform);
			OnWarpNormal(PropertyComponent);
		}
		else
		{
			PropertyComponent->SetWarp(GfPcWarpType_Normal, InMsg.Transform);
		}

		InMsg.bSuccess = true;
	}
}

void GfComBehaviorPc::ProcMsgPcFieldReqFallDeadMotion(fw::MessageObj* InSender, GfMsgPcFieldReqFallDeadMotion& InMsg)
{
	GfComAsm* AsmComponent = GetObj()->GetAsmComponent();

	if (not mm::String::Equals(AsmComponent->GetState(), "S_fall"))
	{
		AsmComponent->SetState("S_fall");
	}

	AsmComponent->ExecCommand("C_falldead");
}

void GfComBehaviorPc::ProcMsgPcFieldNotifyWallEvent(fw::MessageObj* InSender, GfMsgPcFieldNotifyWallEvent& InMsg)
{
	if (Agent)
	{
		Agent->ReceiveMessage(GetObj()->GetPropertyPcComponent(), InSender, InMsg);
	}
}

void GfComBehaviorPc::ProcMsgPcFieldNotifyWallJumpStart(fw::MessageObj* InSender, GfMsgPcFieldNotifyWallJumpStart& InMsg)
{
	if (Agent)
	{
		Agent->ReceiveMessage(GetObj()->GetPropertyPcComponent(), InSender, InMsg);
	}
}

void GfComBehaviorPc::ProcMsgPcFieldNotifyBigJumpStart(fw::MessageObj* InSender, GfMsgPcFieldNotifyBigJumpStart& InMsg)
{
	if (Agent)
	{
		Agent->ReceiveMessage(GetObj()->GetPropertyPcComponent(), InSender, InMsg);
	}
}

void GfComBehaviorPc::ProcMsgPcFieldNotifyWaterWarp(fw::MessageObj* InSender, GfMsgPcFieldNotifyWaterWarp& InMsg)
{
	if (Agent)
	{
		Agent->ReceiveMessage(GetObj()->GetPropertyPcComponent(), InSender, InMsg);
	}
}

void GfComBehaviorPc::ProcMsgPcFieldNotifyWaterWarpBuddy(fw::MessageObj* InSender, GfMsgPcFieldNotifyWaterWarpBuddy& InMsg)
{
	if (Agent)
	{
		Agent->ReceiveMessage(GetObj()->GetPropertyPcComponent(), InSender, InMsg);
	}
}

void GfComBehaviorPc::ProcMsgPcFieldGetAccessTarget(fw::MessageObj* InSender, GfMsgPcFieldGetAccessTarget& InMsg)
{
	if (GfPcAccessPlugin* AccessPlugin = PluginManager.GetPlugin<GfPcAccessPlugin>())
	{
		InMsg.ObjHandle = AccessPlugin->GetTargetObjHandle();
	}
}

void GfComBehaviorPc::ProcMsgPcFieldElevatorWarp(fw::MessageObj* InSender, GfMsgPcFieldElevatorWarp& InMsg)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsRide())
	{
		return;
	}

	if (GfPcAttachPlugin* AttachPlugin = PluginManager.GetPlugin<GfPcAttachPlugin>())
	{
		GfObjHandle ParentObjHandle = AttachPlugin->GetParentObjHandle();

		if (ParentObjHandle and InMsg.ElevatorLift->LiftObjHandles.Contains(ParentObjHandle))
		{
			return;
		}
	}

	GfObj* TargetObj = GfObjUtil::GetObj(InMsg.ObjHandle);

	if (not TargetObj)
	{
		return;
	}

	GfComTransform* TargetTransformComponent = TargetObj->GetTransformComponent();
	const GfFormationParams* FormationParams = GfUtil::GetFormationParams(GfParamFormation_Elevator);
	const mm::Vec2& Offset = FormationParams->PlayerOffsets[PropertyComponent->FormationIndex - 1];
	fw::Transform WarpTransform;

	WarpTransform.Position = TargetTransformComponent->GetPosition() + mm::Quat::Rotate(TargetTransformComponent->GetRotation(), mm::Vec3(Offset.X, 0.0f, Offset.Y));
	WarpTransform.Rotation = TargetTransformComponent->GetRotation();

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Damage | fw::ColiMaterialFlag_Kill | fw::ColiMaterialFlag_Climb | fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Move | fw::ColiMaterialFlag_Ladder | fw::ColiMaterialFlag_Solid;

	fw::ColiQuery::TestLine(QueryResult, WarpTransform.Position + mm::Vec3::UnitY * 3.0f, WarpTransform.Position - mm::Vec3::UnitY * 3.0f, QueryParams);

	bool bHitLift = false;

	if (QueryResult.HitCount > 0)
	{
		if (GfFieldPartsColiUserData* ColiUserData = mm::RTTI::Cast<GfFieldPartsColiUserData>(QueryResult.Hits[0].UserData))
		{
			GfObjHandle LiftObjHandle = ColiUserData->GetObjHandle();

			if (LiftObjHandle and InMsg.ElevatorLift->LiftObjHandles.Contains(LiftObjHandle))
			{
				bHitLift = true;
			}
		}
	}

	if (bHitLift)
	{
		WarpTransform.Position = QueryResult.Hits[0].Position;
	}
	else
	{
		WarpTransform = GfGamePlayerFormation::GetFollowTransform(PropertyComponent->FormationIndex);
	}

	WarpExternal(PropertyComponent, WarpTransform);
	OnWarpNormal(PropertyComponent);
}

void GfComBehaviorPc::ProcMsgPcFieldGetFallMaxHeight(fw::MessageObj* InSender, GfMsgPcFieldGetFallMaxHeight& InMsg)
{
	if (GfPcFallDamagePlugin* FallDamagePlugin = PluginManager.GetPlugin<GfPcFallDamagePlugin>())
	{
		FallDamagePlugin->ProcMsgPcFieldGetFallMaxHeight(InSender, InMsg);
	}
}

void GfComBehaviorPc::ProcMsgPcFieldSetFallMaxHeight(fw::MessageObj* InSender, GfMsgPcFieldSetFallMaxHeight& InMsg)
{
	if (GfPcFallDamagePlugin* FallDamagePlugin = PluginManager.GetPlugin<GfPcFallDamagePlugin>())
	{
		FallDamagePlugin->SetActive(true);
		FallDamagePlugin->ProcMsgPcFieldSetFallMaxHeight(InSender, InMsg);
	}
}

void GfComBehaviorPc::ProcMsgGameChangeTarget(fw::MessageObj* InSender, GfMsgGameChangeTarget& InMsg)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (GfPcTargetIkPlugin* TargetIkPlugin = PluginManager.GetPlugin<GfPcTargetIkPlugin>())
	{
		GfPcLookAtPlugin* LookAtPlugin = PluginManager.GetPlugin<GfPcLookAtPlugin>();

		if (InMsg.ObjHandle)
		{
			if (LookAtPlugin)
			{
				LookAtPlugin->SetActive(false);
			}

			if (PropertyComponent->IsLookIk())
			{
				TargetIkPlugin->SetActive(true);
			}
		}
		else
		{
			TargetIkPlugin->SetActive(false);

			if (LookAtPlugin and PropertyComponent->IsLookAt())
			{
				LookAtPlugin->SetActive(true);
			}
		}

		TargetIkPlugin->SetTarget(InMsg.ObjHandle);
	}
}

void GfComBehaviorPc::ProcMsgPcFieldChangeControlMode(fw::MessageObj* InSender, GfMsgPcFieldChangeControlMode& InMsg)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = GetObj()->GetAsmComponent();
	GfPcControlMode ControlMode;

	if (PropertyComponent->IsRide())
	{
		ControlMode = GfPcControlMode_Ride;
	}
	else if (PropertyComponent->IsPadControl())
	{
		ControlMode = GfPcControlMode_Pad;
	}
	else
	{
		ControlMode = GfPcControlMode_Ai;
	}

	if (ControlMode == InMsg.Mode)
	{
		return;
	}

	PropertyComponent->SetWarp(false);

	StateMachine.ClearState();

	switch (ControlMode)
	{
		case GfPcControlMode_Pad:
		{
			if (Agent)
			{
				Agent->Cleanup(PropertyComponent);
				Agent = nullptr;
			}

			PluginManager.DestroyPlugin<GfPcDeadColiPlugin>();
			PluginManager.DestroyPlugin<GfPcTerrainDamagePlugin>();
			PluginManager.DestroyPlugin<GfPcAccessPlugin>();
			PluginManager.DestroyPlugin<GfPcFallIntoColiPlugin>();
			PluginManager.DestroyPlugin<GfPcFallDamagePlugin>();
			PluginManager.DestroyPlugin<GfPcFadePlugin>();
			PluginManager.DestroyPlugin<GfPcLurePlugin>();
			PluginManager.DestroyPlugin<GfPcFallDistanceAchievPlugin>();

			PropertyComponent->SetPadControl(false);

			break;
		}
		case GfPcControlMode_Ai:
		{
			if (Agent)
			{
				Agent->Cleanup(PropertyComponent);
				Agent = nullptr;
			}

			break;
		}
		case GfPcControlMode_Ride:
		{
			GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();

			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
			{
				ColiObj->SetActivate(true);
			}

			PropertyComponent->SetRide(false);

			SetEnableAttach(true);

			AsmComponent->SetState("S_idle");

			break;
		}
	}

	switch (InMsg.Mode)
	{
		case GfPcControlMode_Pad:
		{
			Agent = mm::UniquePtr<GfPcPadAgent>::New(MM_TAG_ALLOC(GfMem_Program));
			Agent->Setup(PropertyComponent);

			PropertyComponent->SetPadControl(true);

			PluginManager.CreatePlugin<GfPcAccessPlugin>();
			PluginManager.CreatePlugin<GfPcFallIntoColiPlugin>();
			PluginManager.CreatePlugin<GfPcFallDamagePlugin>();
			PluginManager.CreatePlugin<GfPcFadePlugin>();
			PluginManager.CreatePlugin<GfPcLurePlugin>();
			PluginManager.CreatePlugin<GfPcTerrainDamagePlugin>();
			PluginManager.CreatePlugin<GfPcDeadColiPlugin>();
			PluginManager.CreatePlugin<GfPcFallDistanceAchievPlugin>();

			StateMachine.SetState(GfPcState_FieldIdle);

			AsmComponent->SetState("S_idle");

			PluginManager.SetPluginActive<GfPcTerrainDamagePlugin>(true);

			PluginManager.SetPluginActive<GfPcDeadColiPlugin>(true);

			break;
		}
		case GfPcControlMode_Ai:
		{
			Agent = mm::UniquePtr<GfPcAiAgent>::New(MM_TAG_ALLOC(GfMem_Program));
			Agent->Setup(PropertyComponent);

			StateMachine.SetState(GfPcState_FieldIdle);

			break;
		}
		case GfPcControlMode_Ride:
		{
			GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();

			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
			{
				ColiObj->SetActivate(false);
			}

			PropertyComponent->SetRide(true);

			if (GfComIk* IkComponent = GetObj()->GetIkComponent())
			{
				if (fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->GetSolver<fw::PlacementGroundIkSolver>(GfIkSolverSlot_Feet))
				{
					PlacementGroundSolver->SetEnableFootIk(false);
					PlacementGroundSolver->SetEnableDownIk(false);
				}

				if (fw::SlopeGroundIkSolver* SlopeGroundSolver = IkComponent->GetSolver<fw::SlopeGroundIkSolver>(GfIkSolverSlot_Rotate))
				{
					SlopeGroundSolver->SetEnableFootIk(false);
					SlopeGroundSolver->SetEnableSlopeIk(false);
				}

				if (fw::TwoCharaGroundIkSolver* TwoCharaGroundSolver = IkComponent->GetSolver<fw::TwoCharaGroundIkSolver>(GfIkSolverSlot_Feet))
				{
					TwoCharaGroundSolver->SetEnableFootIk(false);
					TwoCharaGroundSolver->SetEnableDownIk(false);
				}
			}

			SetEnableAttach(false);

			AsmComponent->SetState("S_ride");

			StateMachine.SetState(GfPcState_FieldRideOn);

			break;
		}
	}
}

void GfComBehaviorPc::ProcMsgObjNotifyDamage(fw::MessageObj* InSender, GfMsgObjNotifyDamage& InMsg)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (const GfMsgObjDamage* DamageMsg = InMsg.SrcMsg->TryAs<GfMsgObjDamage>())
	{
		if (DamageMsg->Type == GfDamageType_Battle and DamageMsg->ReactionType != btl::ReactionType_None)
		{
			if (PropertyComponent->IsRide())
			{
				RequestGetOffRider();
			}
		}
	}

	GfPcStateEvent Event;

	Event.Sender = InSender;
	Event.Message = &InMsg;

	StateMachine.ExecEvent(Event);
}

void GfComBehaviorPc::ProcMsgObjNotifyDead(fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (GfGameRide::IsVehicle(GetObjHandle()))
	{
		RequestGetOffRider();
		SendMessageToBuddy(InMsg);
	}
	else
	{
		if (PropertyComponent->IsRide())
		{
			RequestGetOffRider();
		}

		if (not PropertyComponent->IsDead() or InMsg.Type == GfDeadType_FallOut)
		{
			GfPcStateEvent Event;

			Event.Sender = InSender;
			Event.Message = &InMsg;

			StateMachine.ExecEvent(Event);
		}
	}

	if (GetObjHandle() == GfGameManager::GetPartyLeader())
	{
		if (btl::BattleGlobal::IsBattle())
		{
			if (InMsg.Type == GfDeadType_FallHit)
			{
				if (const GfMsgObjDamage* DamageMsg = InMsg.SrcMsg->TryAs<GfMsgObjDamage>())
				{
					if (DamageMsg->HpDamage >= GfGameUtil::GetMaxHp(GetObjHandle()))
					{
						btl::BattleGlobal::SetFallDead();
					}
				}
			}
			else if (InMsg.Type == GfDeadType_FallOut)
			{
				btl::BattleGlobal::SetFallDead();
			}
		}
		else
		{
			btl::DataManager::SetPartyGauge(0, true);
		}
	}

	if (btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter())
	{
		BattleCharacter->NotifyDead(InMsg);
	}
}

void GfComBehaviorPc::ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg)
{
	if (GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent())
	{
		PropertyComponent->ReceiveMessage(GetObj(), InMsg);
	}
}

void GfComBehaviorPc::AsmCallbackField(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
}

void GfComBehaviorPc::AsmCallbackBattle(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
}

void GfComBehaviorPc::SoundVolumeCallback(const fw::SoundResSourceData& InSourceData, float& OutVolume)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();
	const GfPcSoundParams* SoundParams = GfManager::GetParamList(GfParamList_PcSound)->GetParam<GfPcSoundParams>(0);

	if (PropertyComponent->FormationIndex != 0 and PropertyComponent->FormationIndex < GF_FORMATION_MAX)
	{
		static constexpr const char* AttenuationPackNames[] =
		{
			"se_mov_pc_default",
			"se_fld_move_nopon",
			"se_fld_move_large",
			"se_fld_move_hana",
			"se_fld_move_beast",
			"se_fld_move_float",
			"se_fld_allmap",
		};

		if (mm::Algo::TryFindWhere(AttenuationPackNames, [&InSourceData](const char* IterPackName)
		{
			return mm::String::Equals(IterPackName, InSourceData.PackName);
		}))
		{
			OutVolume = SoundParams->Volume[PropertyComponent->FormationIndex - 1];
		}
	}
}

void GfComBehaviorPc::SetEnableLookIk(bool bInEnable)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	SetEnableLookAt(bInEnable);

	PluginManager.SetPluginActive<GfPcTargetIkPlugin>(bInEnable and PropertyComponent->GetTarget());

	PropertyComponent->SetLookIk(bInEnable);
}

void GfComBehaviorPc::SetEnableDownIk(bool bInEnable)
{
	if (GfFootIkControllerPlugin* FootIkControllerPlugin = PluginManager.GetPlugin<GfFootIkControllerPlugin>())
	{
		FootIkControllerPlugin->SetEnableDownIk(bInEnable);
	}
}

void GfComBehaviorPc::SetEnableSpineIk(bool bInEnable)
{
	if (GfComIk* IkComponent = GetObj()->GetIkComponent())
	{
		if (fw::LookIkSolver* LookSolver = IkComponent->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look))
		{
			LookSolver->SetEnableSpine(bInEnable);
		}
	}
}

void GfComBehaviorPc::SetEnableSpineRotate(bool bInEnable, float InFadeDuration)
{
	if (GfComIk* IkComponent = GetObj()->GetIkComponent())
	{
		if (fw::SpineRotateIkSolver* SpineRotateIkSolver = IkComponent->GetSolver<fw::SpineRotateIkSolver>(GfIkSolverSlot_Spine))
		{
			if (bInEnable)
			{
				SpineRotateIkSolver->FadeIn(InFadeDuration);
			}
			else
			{
				SpineRotateIkSolver->FadeOut(InFadeDuration);
			}
		}
	}
}

void GfComBehaviorPc::SetEnableLookAt(bool bInEnable)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetLookAt(bInEnable);

	if (not PropertyComponent->GetTarget())
	{
		PluginManager.SetPluginActive<GfPcLookAtPlugin>(bInEnable);
	}
}

void GfComBehaviorPc::SetEnableAccess(bool bInEnable)
{
	PluginManager.SetPluginActive<GfPcAccessPlugin>(bInEnable);
}

void GfComBehaviorPc::SetEnableGravity(bool bInEnable)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetGravity(bInEnable);
}

void GfComBehaviorPc::SetEnableFallIntoCollision(bool bInEnable)
{
	PluginManager.SetPluginActive<GfPcFallIntoColiPlugin>(bInEnable);
}

void GfComBehaviorPc::SetEnableFallTimer(bool bInEnable)
{
	PluginManager.SetPluginActive<GfPcFallTimerPlugin>(bInEnable);
}

void GfComBehaviorPc::SetEnableAttach(bool bInEnable)
{
	PluginManager.SetPluginActive<GfPcAttachPlugin>(bInEnable);
}

void GfComBehaviorPc::SetEnableFootstep(bool bInEnable)
{
	PluginManager.SetPluginActive<GfFootstepPlugin>(bInEnable);
}

void GfComBehaviorPc::SetEnableAgentField(bool bInEnable)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (PropertyComponent and Agent)
	{
		Agent->SetFieldAi(PropertyComponent, bInEnable);
	}
}

void GfComBehaviorPc::SetEnableAgentBattle(bool bInEnable)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (PropertyComponent and Agent)
	{
		Agent->SetBattleAi(PropertyComponent, bInEnable);
	}
}

void GfComBehaviorPc::SetEnableFallDistanceChecker(bool bInEnable)
{
	PluginManager.SetPluginActive<GfPcFallDistanceAchievPlugin>(bInEnable);
}

void GfComBehaviorPc::SetEnableFallDamage(bool bInEnable)
{
	if (GfPcFallDamagePlugin* FallDamagePlugin = PluginManager.GetPlugin<GfPcFallDamagePlugin>())
	{
		FallDamagePlugin->SetDisableDamage(not bInEnable);
	}
}

void GfComBehaviorPc::SetEnableWaterSplash(bool bInEnable)
{
	PluginManager.SetPluginActive<GfPcWaterSplashPlugin>(bInEnable);
}

void GfComBehaviorPc::SetEnableLure(bool bInEnable)
{
	PluginManager.SetPluginActive<GfPcLurePlugin>(bInEnable);
}

void GfComBehaviorPc::SetEnableHeadDetect(bool bInEnable)
{
	if (GfFootIkControllerPlugin* FootIkControllerPlugin = PluginManager.GetPlugin<GfFootIkControllerPlugin>())
	{
		if (FootIkControllerPlugin->IsEnableSwitch())
		{
			GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

			PropertyComponent->SetHeadDetect(bInEnable);
		}
	}
}

void GfComBehaviorPc::SetIdleStatus(bool bInEnable)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetIdle(bInEnable);
}

void GfComBehaviorPc::SetAirStatus(bool bInAir)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetAir(bInAir);
}

void GfComBehaviorPc::SetWaterMode(bool bInEnable)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	SetEnableGravity(not bInEnable);

	PropertyComponent->SetWater(bInEnable);
}

void GfComBehaviorPc::SetWallMoveMode(bool bInEnable)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();
	GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();
	fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0);

	if (bInEnable)
	{
		PropertyComponent->MoveType = GfPcMoveType_Wall;

		ColiObj->SetState(fw::ColiObjState_CollisionChar, false);
		ColiObj->SetState(fw::ColiObjState_CollisionGround, false);
	}
	else
	{
		PropertyComponent->MoveType = GfPcMoveType_Normal;

		ColiObj->SetState(fw::ColiObjState_CollisionChar, true);
		ColiObj->SetState(fw::ColiObjState_CollisionGround, true);

		if (GfPcFallDamagePlugin* FallDamagePlugin = GetPluginManager().GetPlugin<GfPcFallDamagePlugin>())
		{
			FallDamagePlugin->CacheMaxHeight(true);
		}

		if (GfPcFallDistancePlugin* FallDistancePlugin = GetPluginManager().GetPlugin<GfPcFallDistancePlugin>())
		{
			FallDistancePlugin->CacheMaxHeight(true);
		}

		ResetHeadCollisionPosition();
	}

	PropertyComponent->SetWall(bInEnable);

	PropertyComponent->WallMoveDir = GfPcWallMoveDir_INVALID;

	if (GfPcAttachPlugin* AttachPlugin = PluginManager.GetPlugin<GfPcAttachPlugin>())
	{
		AttachPlugin->SetWallMode(bInEnable);
	}
}

void GfComBehaviorPc::SetFallTimer(bool bInEnable)
{
	if (GfPcFallTimerPlugin* FallTimerPlugin = PluginManager.GetPlugin<GfPcFallTimerPlugin>())
	{
		FallTimerPlugin->SetEnable(bInEnable);
	}
}

void GfComBehaviorPc::SetSpecialAction(bool bInEnable)
{
	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetSpecialAction(bInEnable);
}

void GfComBehaviorPc::SetSpineRotateAngles(float InPitch, float InYaw)
{
	if (GfComIk* IkComponent = GetObj()->GetIkComponent())
	{
		if (fw::SpineRotateIkSolver* SpineRotateIkSolver = IkComponent->GetSolver<fw::SpineRotateIkSolver>(GfIkSolverSlot_Spine))
		{
			SpineRotateIkSolver->SetAngles(InPitch, InYaw);
		}
	}
}

void GfComBehaviorPc::SetGroundAnglesForMotion(const mm::Quat& InRotation)
{
	if (GfComIk* IkComponent = GetObj()->GetIkComponent())
	{
		if (fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->GetSolver<fw::PlacementGroundIkSolver>(GfIkSolverSlot_Feet))
		{
			PlacementGroundSolver->SetSlopeRotation(InRotation);
		}
	}
}

void GfComBehaviorPc::SwitchPlacementIk(bool bInSlope)
{
	if (GfFootIkControllerPlugin* FootIkControllerPlugin = PluginManager.GetPlugin<GfFootIkControllerPlugin>())
	{
		FootIkControllerPlugin->SwitchMode(bInSlope ? GfFootIkControllerMode_Slope : GfFootIkControllerMode_Placement);
	}
}

void GfComBehaviorPc::SetPlacementDownDistance(float InDistance)
{
	if (GfComIk* IkComponent = GetObj()->GetIkComponent())
	{
		if (fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->GetSolver<fw::PlacementGroundIkSolver>(GfIkSolverSlot_Feet))
		{
			PlacementGroundSolver->OverrideRaycastDown(InDistance);
		}
	}
}

void GfComBehaviorPc::ResetPlacementDownDistance()
{
	if (GfComIk* IkComponent = GetObj()->GetIkComponent())
	{
		if (fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->GetSolver<fw::PlacementGroundIkSolver>(GfIkSolverSlot_Feet))
		{
			PlacementGroundSolver->ResetRaycastDown();
		}
	}
}

void GfComBehaviorPc::ResetHeadCollisionPosition()
{
	ResetHeadColiPosition(GetObj()->GetPropertyPcComponent()->Transform);
}

void GfComBehaviorPc::SetLipSyncSpeed(float InSpeed)
{
	if (GfLipSyncPlugin* LipSyncPlugin = PluginManager.GetPlugin<GfLipSyncPlugin>())
	{
		LipSyncPlugin->SetSpeed(InSpeed);
	}
}

GfObj* GfComBehaviorPc::GetAccessTarget() const
{
	if (GfPcAccessPlugin* AccessPlugin = PluginManager.GetPlugin<GfPcAccessPlugin>())
	{
		return GfObjUtil::GetObj(AccessPlugin->GetTargetObjHandle());
	}

	return nullptr;
}

GfObj* GfComBehaviorPc::GetLureTarget() const
{
	if (GfPcLurePlugin* LurePlugin = PluginManager.GetPlugin<GfPcLurePlugin>())
	{
		return GfObjUtil::GetObj(LurePlugin->GetTargetObjHandle());
	}

	return nullptr;
}

GfObjHandle GfComBehaviorPc::GetLureTargetHandle() const
{
	if (GfPcLurePlugin* LurePlugin = PluginManager.GetPlugin<GfPcLurePlugin>())
	{
		return LurePlugin->GetTargetObjHandle();
	}

	return GfObjHandle();
}

const void* GfComBehaviorPc::GetAiParams(uint32 InIndex) const
{
	return mm::RTTI::Cast<GfPcAiAgent>(Agent.Get())->GetFieldParams(InIndex);
}

const float* GfComBehaviorPc::GetFallTimerElapsed() const
{
	if (GfPcFallTimerPlugin* FallTimerPlugin = PluginManager.GetPlugin<GfPcFallTimerPlugin>())
	{
		return FallTimerPlugin->GetElapsedTime();
	}

	return nullptr;
}

bool GfComBehaviorPc::IsBigLandDistance() const
{
	GfPcFallDistancePlugin* FallDistancePlugin = PluginManager.GetPlugin<GfPcFallDistancePlugin>();

	if (not FallDistancePlugin)
	{
		return false;
	}

	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();
	const GfPcMoveParams* MoveParams = PropertyComponent->CommonParamList->GetParam<GfPcMoveParams>(GfParamPcCommon_Move);

	return (FallDistancePlugin->CalcDistance(PropertyComponent->Transform.Position) + 0.01f) >= MoveParams->BigLandDistance;
}

void GfComBehaviorPc::StateField::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	GfObjUtil::SetEnableEyeBlink(InBehaviorComponent->GetObjHandle(), true);

	InBehaviorComponent->SetEnableLookAt(true);
	InBehaviorComponent->SetEnableLookIk(true);
	InBehaviorComponent->SetEnableAgentField(true);
	InBehaviorComponent->SetEnableDownIk(false);
	InBehaviorComponent->SwitchPlacementIk(true);
	InBehaviorComponent->SetEnableHeadDetect(true);

	PropertyComponent->SetField(true);
	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_Obstacle, true);
	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_Wall, true);
	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_WallDescend, true);

	InBehaviorComponent->SetEnableFallDamage(true);
	InBehaviorComponent->SetEnableSpineIk(true);
	InBehaviorComponent->SetEnableAttach(true);
	InBehaviorComponent->SetEnableFallTimer(true);

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateField::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	GfObjUtil::SetEnableEyeBlink(InBehaviorComponent->GetObjHandle(), false);

	PropertyComponent->SetAutoRun(false);

	InBehaviorComponent->SetEnableLookAt(false);
	InBehaviorComponent->SetEnableAgentField(false);

	PropertyComponent->SetField(false);
	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_Obstacle, false);
	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_Wall, false);
	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_WallDescend, false);

	InBehaviorComponent->SetEnableHeadDetect(false);
	InBehaviorComponent->SetEnableSpineIk(false);
	InBehaviorComponent->SwitchPlacementIk(false);
	InBehaviorComponent->SetEnableAttach(false);
	InBehaviorComponent->SetEnableFallTimer(false);
}

void GfComBehaviorPc::StateField::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsInputFlag(GfPcInput_FieldLock))
	{
		PropertyComponent->ToggleAutoRun();
	}

	if (PropertyComponent->IsInputInverseDirAutoRun())
	{
		PropertyComponent->SetAutoRun(false);
	}

	if (PropertyComponent->IsAutoRun())
	{
		PropertyComponent->SetInputAutoRun();
	}
}

bool GfComBehaviorPc::StateField::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcBattleStart::MessageId:
			ProcMsgPcBattleStart(InBehaviorComponent, InSender, InMsg.As<GfMsgPcBattleStart>());
			return true;
		case GfMsgPcFieldRelaySurvive::MessageId:
			ProcMsgPcFieldRelaySurvive(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldRelaySurvive>());
			return true;
		case GfMsgObjNotifyDamage::MessageId:
			ProcMsgObjNotifyDamage(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyDamage>());
			return true;
		case GfMsgObjNotifyDead::MessageId:
			ProcMsgObjNotifyDead(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyDead>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateField::ProcMsgPcBattleStart(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcBattleStart& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->BattleStartCondition = InMsg.Condition;
	PropertyComponent->BattleStartReactionType = InMsg.ReactionType;
	PropertyComponent->BattleStartReactionLevel = InMsg.ReactionLevel;

	SwitchState(GfPcState_BattleStart);
}

void GfComBehaviorPc::StateField::ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg)
{
	if (const GfMsgObjNotifyDead* NotifyDeadMsg = InMsg.SrcMsg->TryAs<GfMsgObjNotifyDead>())
	{
		OnDead(InBehaviorComponent, NotifyDeadMsg->Type);
	}
}

void GfComBehaviorPc::StateField::ProcMsgObjNotifyDamage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDamage& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (const GfMsgObjDamage* DamageMsg = InMsg.SrcMsg->TryAs<GfMsgObjDamage>())
	{
		if (DamageMsg->Type == GfDamageType_Battle and DamageMsg->ReactionType != btl::ReactionType_None)
		{
			PropertyComponent->BattleStartCondition = GfPcBattleStartCondition_Reaction;
			PropertyComponent->BattleStartReactionType = DamageMsg->ReactionType;
			PropertyComponent->BattleStartReactionLevel = DamageMsg->ReactionLevel;

			SwitchState(GfPcState_BattleStart);
		}
	}
}

void GfComBehaviorPc::StateField::ProcMsgObjNotifyDead(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (const GfMsgObjDamage* DamageMsg = InMsg.SrcMsg->TryAs<GfMsgObjDamage>())
	{
		if (DamageMsg->Type == GfDamageType_Battle)
		{
			PropertyComponent->Velocity = mm::Vec3::Zero;
			PropertyComponent->AngularVelocity = 0.0f;
			PropertyComponent->VerticalSpeed = 0.0f;
			PropertyComponent->BattleStartCondition = GfPcBattleStartCondition_Dead;

			SwitchState(GfPcState_BattleStart);

			return;
		}
	}

	OnDead(InBehaviorComponent, InMsg.Type);

	if (InMsg.Type != GfDeadType_FallOut)
	{
		GfMsgPcFieldRelaySurvive RelaySurviveMsg;

		RelaySurviveMsg.SrcMsg = &InMsg;

		InBehaviorComponent->SendMessageToBuddy(RelaySurviveMsg);
	}
}

void GfComBehaviorPc::StateField::OnDead(GfComBehaviorPc* InBehaviorComponent, GfDeadType InDeadType)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (btl::BladeChangeManager::IsEnableFieldDead(InBehaviorComponent->GetObjHandle()))
	{
		InBehaviorComponent->NotifyDead(InDeadType, true);

		if (InDeadType == GfDeadType_FallOut)
		{
			if (not mm::String::Equals(AsmComponent->GetState(), "S_fall"))
			{
				AsmComponent->SetState("S_fall");
			}

			AsmComponent->ExecCommand("C_falldead");

			InBehaviorComponent->SetEnableFallDamage(false);

			GfMsgPcFieldReqFallDeadMotion ReqFallDeadMotionMsg;

			InBehaviorComponent->SendMessageToBuddy(ReqFallDeadMotionMsg);
		}
		else
		{
			AsmComponent->SetState("S_idle");

			if (PropertyComponent->IsLanding())
			{
				AsmComponent->ExecCommand("C_dead");

				SwitchState(GfPcState_FieldDead);
			}
			else
			{
				if (not AsmComponent->ExecCommand("C_down_00"))
				{
					AsmComponent->ExecCommand("C_dead");
				}

				SwitchState(GfPcState_FieldAirDead);
			}
		}
	}
}

void GfComBehaviorPc::StateFieldOnGround::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	InBehaviorComponent->SetEnableAccess(true);
	InBehaviorComponent->SetEnableFootstep(true);

	bAccess = false;
	bLure = false;

	InBehaviorComponent->SetEnableLure(true);

	if (GfPcAccessPlugin* AccessPlugin = InBehaviorComponent->PluginManager.GetPlugin<GfPcAccessPlugin>())
	{
		AccessPlugin->SetTargetEnable(true);
	}
}

void GfComBehaviorPc::StateFieldOnGround::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	if (not bAccess)
	{
		InBehaviorComponent->SetEnableAccess(false);
	}

	InBehaviorComponent->SetEnableFootstep(false);

	if (not bLure)
	{
		InBehaviorComponent->SetEnableLure(false);
	}

	if (GfPcAccessPlugin* AccessPlugin = InBehaviorComponent->PluginManager.GetPlugin<GfPcAccessPlugin>())
	{
		AccessPlugin->SetTargetEnable(false);
	}
}

void GfComBehaviorPc::StateFieldOnGround::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsPadControl())
	{
		if (GfGameManager::IsGmkTutorialSequenceOk())
		{
			SwitchState(GfPcState_FieldExtraControl);

			return;
		}
	}

	if (btl::Utility::IsBattleStart(InBehaviorComponent->GetObjHandle()))
	{
		if (PropertyComponent->Type == GfComPropertyPcType_Driver)
		{
			PropertyComponent->BattleStartCondition = GfPcBattleStartCondition_DrawWeapon;

			SwitchState(GfPcState_BattleStart);

			return;
		}
		else if (PropertyComponent->Type == GfComPropertyPcType_Blade)
		{
			if (GfGameRide::TestRideOn())
			{
				GfMsgGameRideEvent* RideEventMsg = fw::MessageManager::CreateMessage<GfMsgGameRideEvent>(MM_TAG_CALL());

				RideEventMsg->Type = GfGameRideEventType_Battle;

				fw::MessageManager::Get().Push(InBehaviorComponent->GetObj(), GfGameRide::GetPtr(), RideEventMsg, 0.0f);
			}

			return;
		}
	}

	if (GfObj* AccessTargetObj = InBehaviorComponent->GetAccessTarget())
	{
		if (PropertyComponent->IsInputFlag(GfPcInput_FieldDecide))
		{
			GfMsgPcFieldGetAccessType GetAccessTypeMsg;

			AccessTargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), GetAccessTypeMsg);

			if (GetAccessTypeMsg.bValid)
			{
				GfMenuManager::AcceptAccess(AccessTargetObj->GetObjHandle());

				if (GetAccessTypeMsg.bSalvage)
				{
					PropertyComponent->SetSalvage(true);
				}

				switch (GetAccessTypeMsg.Type)
				{
					case GfPcAccessType_Open:
					{
						if (AsmComponent->ExecCommand("C_access"))
						{
							bAccess = true;

							SwitchState(GfPcState_FieldAccess);

							return;
						}

						break;
					}
					case GfPcAccessType_Talk:
					{
						bAccess = true;

						SwitchState(GfPcState_FieldTalk);

						return;
					}
					case GfPcAccessType_Jump:
					{
						bAccess = true;

						SwitchState(GfPcState_FieldPrepareBigJump);

						return;
					}
					case GfPcAccessType_Warp:
					{
						bAccess = true;

						SwitchState(GfPcState_FieldAccess);

						return;
					}
					case GfPcAccessType_Use:
					{
						AsmComponent->ExecCommand("C_idle");

						bAccess = true;

						SwitchState(GfPcState_FieldAccess);

						return;
					}
				}
			}
		}
	}

	if (PropertyComponent->IsInputFlag(GfPcInput_FieldLure) and InBehaviorComponent->GetLureTarget())
	{
		if (AsmComponent->ExecCommand("C_lure"))
		{
			bLure = true;

			SwitchState(GfPcState_FieldLure);

			return;
		}
	}

	if (PropertyComponent->IsWallAdsorption())
	{
		if (AsmComponent->ExecCommand("C_uplanding_00"))
		{
			SwitchState(GfPcState_FieldWallAdsorptionGround);

			return;
		}
	}

	if (PropertyComponent->IsWallAdsorptionUnderWall())
	{
		if (AsmComponent->ExecCommand("C_downlanding_00"))
		{
			SwitchState(GfPcState_FieldWallAdsorptionUnderGround);

			return;
		}
	}

	if (not PropertyComponent->IsLanding())
	{
		if (AsmComponent->ExecCommand("C_fall"))
		{
			SwitchState(GfPcState_FieldFall);

			return;
		}
	}

	if (PropertyComponent->WaterState == GfPcWaterState_Swim)
	{
		if (PropertyComponent->HasInputXY())
		{
			if (AsmComponent->ExecCommand("C_swim_00"))
			{
				SwitchState(GfPcState_FieldWaterSwim);

				return;
			}
		}
		else
		{
			if (AsmComponent->ExecCommand("C_wateridle"))
			{
				SwitchState(GfPcState_FieldWaterIdle);

				return;
			}
		}
	}

	if (PropertyComponent->IsInputFlag(GfPcInput_FieldJump) and PropertyComponent->IsJumpEnable())
	{
		if (AsmComponent->ExecCommand("C_jump"))
		{
			SwitchState(GfPcState_FieldJump);

			return;
		}
	}

	if (PropertyComponent->IsStartSlidePosture())
	{
		if (AsmComponent->ExecCommand("C_slope"))
		{
			SwitchState(GfPcState_FieldSlideMove);
		}
	}
}

void GfComBehaviorPc::StateFieldStart::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetSpecialAction(true);

	if (not PropertyComponent->IsPadControl())
	{
		InBehaviorComponent->SetTarget(GfObjHandle());
	}
}

void GfComBehaviorPc::StateFieldStart::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetSpecialAction(false);
}

void GfComBehaviorPc::StateFieldStart::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->WaterState == GfPcWaterState_Swim)
	{
		if (PropertyComponent->IsDead())
		{
			if (AsmComponent->ExecCommand("C_waterdead"))
			{
				SwitchState(GfPcState_FieldWaterDeadSink);
			}
		}
		else
		{
			if (AsmComponent->ExecCommand("C_wateridle"))
			{
				SwitchState(GfPcState_FieldWaterSink);
			}
		}
	}
	else if (PropertyComponent->IsLanding())
	{
		if (const char* AsmState = AsmComponent->GetState())
		{
			if (mm::String::Equals(AsmState, "S_idle"))
			{
				SwitchState(GfPcState_FieldIdle);
			}
		}
	}
	else
	{
		if (AsmComponent->ExecCommand("C_fall"))
		{
			SwitchState(GfPcState_FieldFall);
		}
	}
}

void GfComBehaviorPc::StateFieldIdle::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetEnableDownIk(true);
	InBehaviorComponent->SetIdleStatus(true);

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
}

void GfComBehaviorPc::StateFieldIdle::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetIdleStatus(false);
	InBehaviorComponent->SetEnableDownIk(false);
	InBehaviorComponent->SetEnableLookIk(true);
}

void GfComBehaviorPc::StateFieldIdle::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	bool bLookIk = false;

	if (const char* AsmState = AsmComponent->GetState())
	{
		bLookIk = mm::String::Equals(AsmState, "S_idle");
	}

	InBehaviorComponent->SetEnableLookIk(bLookIk);

	if (PropertyComponent->HasInputXY())
	{
		if (AsmComponent->ExecCommand("C_move"))
		{
			if (PropertyComponent->IsInputInverseDir())
			{
				SwitchState(GfPcState_FieldIdleTurn);
			}
			else
			{
				SwitchState(GfPcState_FieldMove);
			}
		}
	}
}

bool GfComBehaviorPc::StateFieldIdle::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldBigJump::MessageId:
			ProcMsgPcFieldBigJump(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldBigJump>());
			return true;
		case GfMsgPcFieldSetUniqueMotion::MessageId:
			ProcMsgPcFieldSetUniqueMotion(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldSetUniqueMotion>());
			return true;
		case GfMsgPcFieldTestEnableUniqueMotion::MessageId:
			ProcMsgPcFieldTestEnableUniqueMotion(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldTestEnableUniqueMotion>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldIdle::ProcMsgPcFieldBigJump(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldBigJump& InMsg)
{
	InMsg.bSuccess = true;

	SwitchState(GfPcState_FieldBigJump);
}

void GfComBehaviorPc::StateFieldIdle::ProcMsgPcFieldSetUniqueMotion(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldSetUniqueMotion& InMsg)
{
	if (IsEnableUniqueMotion(InBehaviorComponent) and CheckUniqueMotionSpace(InBehaviorComponent))
	{
		if (GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent())
		{
			const char* AsmCommand = nullptr;

			switch (InMsg.Index)
			{
				case 0:
					AsmCommand = "C_uniqueA";
					break;
				case 1:
					AsmCommand = "C_uniqueB";
					break;
				case 2:
					AsmCommand = "C_uniqueC";
					break;
			}

			InMsg.bSuccess = AsmComponent->ExecCommand(AsmCommand);
		}
	}
}

void GfComBehaviorPc::StateFieldIdle::ProcMsgPcFieldTestEnableUniqueMotion(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldTestEnableUniqueMotion& InMsg)
{
	InMsg.bEnable = IsEnableUniqueMotion(InBehaviorComponent);
}

bool GfComBehaviorPc::StateFieldIdle::IsEnableUniqueMotion(GfComBehaviorPc* InBehaviorComponent)
{
	if (not GfGameRide::IsVehicle(InBehaviorComponent->GetObjHandle()))
	{
		if (GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent())
		{
			if (const char* AsmState = AsmComponent->GetState())
			{
				if (mm::String::Equals(AsmState, "S_idle"))
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfComBehaviorPc::StateFieldIdle::CheckUniqueMotionSpace(GfComBehaviorPc* InBehaviorComponent)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	float UniqueIdleSpace = PropertyComponent->UniqueIdleSpace;

	if (UniqueIdleSpace <= FLT_EPSILON)
	{
		return true;
	}

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_Check;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Damage | fw::ColiMaterialFlag_Kill | fw::ColiMaterialFlag_Climb | fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Move | fw::ColiMaterialFlag_Solid;

	mm::Vec3 Center = PropertyComponent->Transform.Position + (PropertyComponent->LocalUpDir * 0.6f);
	mm::Vec3 Bottom = Center + (PropertyComponent->LocalFrontDir * 0.5f);
	mm::Vec3 Top = Center + (PropertyComponent->LocalFrontDir * mm::Math::Max(UniqueIdleSpace - 0.5f, 0.01f));

	return not fw::ColiQuery::TestCapsule(QueryResult, Bottom, Top, 0.5f, QueryParams);
}

void GfComBehaviorPc::StateFieldIdleTurn::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	AsmComponent->SetVariableFloat("V_speed", 8.0f);

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;

	mm::Vec3 InputVec = PropertyComponent->GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		InputDir = PropertyComponent->LocalBackDir;
	}
	else
	{
		InputDir = mm::Vec3::Normalize(InputVec);
	}

	InBehaviorComponent->NotifyTurn();
}

void GfComBehaviorPc::StateFieldIdleTurn::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
}

void GfComBehaviorPc::StateFieldIdleTurn::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsTurnEndRange(InputDir))
	{
		if (not PropertyComponent->HasInputXY())
		{
			if (AsmComponent->ExecCommand("C_idle"))
			{
				SwitchState(GfPcState_FieldIdle);

				return;
			}
		}

		AsmComponent->ExecCommand("C_move");

		if (const char* AsmState = AsmComponent->GetState())
		{
			if (mm::String::Equals(AsmState, "S_move"))
			{
				SwitchState(GfPcState_FieldMove);

				return;
			}
		}
	}

	PropertyComponent->UpdateMoveTurn(InUpdateInfo, InputDir);
}

void GfComBehaviorPc::StateFieldStopBrake::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->AngularVelocity = 0.0f;

	bEnd = false;
}

void GfComBehaviorPc::StateFieldStopBrake::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->HasInputXY())
	{
		if (AsmComponent->ExecCommand("C_move"))
		{
			if (PropertyComponent->IsInputInverseDir())
			{
				SwitchState(GfPcState_FieldIdleTurn);

				return;
			}
			else
			{
				SwitchState(GfPcState_FieldMove);

				return;
			}
		}
	}

	const GfPcFieldCommonParams* CommonParams = PropertyComponent->GetCommonParams();

	PropertyComponent->UpdateMoveBrake(InUpdateInfo);

	float Speed = mm::Vec3::Length(PropertyComponent->Velocity);

	if (Speed <= 0.0f)
	{
		if (CommonParams->StopMotionThreshold == 0.0f)
		{
			if (AsmComponent->ExecCommand("C_idle"))
			{
				SwitchState(GfPcState_FieldIdle);

				return;
			}
		}
		else
		{
			if (mm::String::Equals(AsmComponent->GetState(), "S_idle"))
			{
				SwitchState(GfPcState_FieldIdle);

				return;
			}
		}
	}

	if (not bEnd)
	{
		if (CommonParams->StopMotionThreshold != 0.0f and Speed <= CommonParams->StopMotionThreshold)
		{
			if (AsmComponent->ExecCommand("C_walkend"))
			{
				bEnd = true;

				InBehaviorComponent->SetEnableDownIk(true);

				PropertyComponent->Velocity = mm::Vec3::Zero;
			}
		}
	}

	PropertyComponent->SetAsmSpeedMove();
}

void GfComBehaviorPc::StateFieldMoveCommon::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	NoInputElapsed = 0.0f;
}

void GfComBehaviorPc::StateFieldMoveCommon::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->HasInputXY())
	{
		NoInputElapsed = 0.0f;
	}
	else
	{
		NoInputElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
	}

	if (PropertyComponent->IsStop(NoInputElapsed))
	{
		SwitchState(GfPcState_FieldStopBrake);
	}
}

void GfComBehaviorPc::StateFieldMove::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->EnterMoveRun();
	PropertyComponent->SetAsmSpeedMove();

	InBehaviorComponent->SetPlacementDownDistance(0.05f);
	InBehaviorComponent->SetEnableDownIk(false);
}

void GfComBehaviorPc::StateFieldMove::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->ResetPlacementDownDistance();
}

void GfComBehaviorPc::StateFieldMove::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsTurnRange(InputHistory, ml::TimeToFrame(InUpdateInfo.ElapsedRealTime)))
	{
		SwitchState(GfPcState_FieldTurn);

		return;
	}

	PropertyComponent->UpdateMoveRun(InUpdateInfo);
	PropertyComponent->SetAsmSpeedMove();
}

void GfComBehaviorPc::StateFieldTurn::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetAsmSpeedMove();
	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;

	bIdleTurn = not InPrevState->Is(GfPcState_FieldMove);

	mm::Vec3 InputVec = PropertyComponent->GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		TargetDir = PropertyComponent->LocalBackDir;
	}
	else
	{
		TargetDir = mm::Vec3::Normalize(InputVec);
	}

	InBehaviorComponent->NotifyTurn();
}

void GfComBehaviorPc::StateFieldTurn::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (InNextState and not InNextState->Is(GfPcState_FieldJump))
	{
		PropertyComponent->Velocity = mm::Vec3::Zero;
	}

	PropertyComponent->AngularVelocity = 0.0f;
}

void GfComBehaviorPc::StateFieldTurn::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsTurnEndRange(TargetDir))
	{
		SwitchState(GfPcState_FieldMove);
	}
	else if (bIdleTurn)
	{
		PropertyComponent->UpdateMoveIdleTurn(InUpdateInfo, TargetDir);
	}
	else
	{
		PropertyComponent->UpdateMoveTurn(InUpdateInfo, TargetDir);
	}
}

void GfComBehaviorPc::StateFieldAccess::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	TargetObjHandle = GfObjHandle();

	if (GfObj* AccessTargetObj = InBehaviorComponent->GetAccessTarget())
	{
		if (PropertyComponent->IsPadControl())
		{
			GfMsgPcGetElevatorLift GetElevatorLiftMsg;

			AccessTargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), GetElevatorLiftMsg);

			if (GetElevatorLiftMsg.bLiftSwitch)
			{
				GfMsgPcFieldElevatorWarp ElevatorWarpMsg;

				ElevatorWarpMsg.ElevatorLift = &GetElevatorLiftMsg;
				ElevatorWarpMsg.ObjHandle = AccessTargetObj->GetObjHandle();

				InBehaviorComponent->SendMessageToOthers(ElevatorWarpMsg);
			}
		}

		TargetObjHandle = AccessTargetObj->GetObjHandle();

		GfMsgPcFieldNotifyAction NotifyActionMsg;

		NotifyActionMsg.Type = GfPcFieldActionType_Start;

		AccessTargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), NotifyActionMsg);
	}

	InBehaviorComponent->SetEnableAccess(false);
	InBehaviorComponent->SetSpecialAction(true);
	InBehaviorComponent->SetEnableDownIk(true);

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;

	GfObjUtil::SetInvincible(InBehaviorComponent->GetObjHandle(), true, false);
}

void GfComBehaviorPc::StateFieldAccess::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (GfObj* TargetObj = GfObjUtil::GetObj(TargetObjHandle))
	{
		GfMsgPcFieldNotifyAction NotifyActionMsg;

		NotifyActionMsg.Type = GfPcFieldActionType_Stop;

		TargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), NotifyActionMsg);
	}

	InBehaviorComponent->SetSpecialAction(false);
	InBehaviorComponent->SetEnableDownIk(false);

	GfObjUtil::SetInvincible(InBehaviorComponent->GetObjHandle(), false, false);

	PropertyComponent->SetSalvage(false);
}

void GfComBehaviorPc::StateFieldAccess::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (mm::String::Equals(AsmComponent->GetState(), "S_idle"))
	{
		if (not GfGameManager::IsPlayerPause())
		{
			SwitchState(GfPcState_FieldIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldTalk::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	TargetObjHandle = GfObjHandle();

	if (GfObj* AccessTargetObj = InBehaviorComponent->GetAccessTarget())
	{
		TargetObjHandle = AccessTargetObj->GetObjHandle();

		GfMsgPcFieldNotifyAction NotifyActionMsg;

		NotifyActionMsg.Type = GfPcFieldActionType_Start;

		AccessTargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), NotifyActionMsg);
	}

	InBehaviorComponent->SetEnableAccess(false);
	InBehaviorComponent->SetSpecialAction(true);
	InBehaviorComponent->SetEnableDownIk(true);

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;

	AsmComponent->ExecCommand("C_idle");
}

void GfComBehaviorPc::StateFieldTalk::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	if (GfObj* TargetObj = GfObjUtil::GetObj(TargetObjHandle))
	{
		GfMsgPcFieldNotifyAction NotifyActionMsg;

		NotifyActionMsg.Type = GfPcFieldActionType_Stop;

		TargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), NotifyActionMsg);
	}

	InBehaviorComponent->SetSpecialAction(false);
	InBehaviorComponent->SetEnableDownIk(false);
}

void GfComBehaviorPc::StateFieldTalk::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (not GfGameManager::IsPlayerPause())
	{
		const char* AsmState = AsmComponent->GetState();

		if (mm::String::Equals(AsmState, "S_talkA_02") or mm::String::Equals(AsmState, "S_idle") or AsmComponent->ExecCommand("C_idle"))
		{
			SwitchState(GfPcState_FieldIdle);
		}
	}
}

bool GfComBehaviorPc::StateFieldTalk::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgGameTalkAction::MessageId:
			ProcMsgGameTalkAction(InBehaviorComponent, InSender, InMsg.As<GfMsgGameTalkAction>());
			return true;
		case GfMsgGameLipAction::MessageId:
			ProcMsgGameLipAction(InBehaviorComponent, InSender, InMsg.As<GfMsgGameLipAction>());
			return true;
		case GfMsgGameSetLipWeight::MessageId:
			ProcMsgGameSetLipWeight(InBehaviorComponent, InSender, InMsg.As<GfMsgGameSetLipWeight>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldTalk::ProcMsgGameTalkAction(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgGameTalkAction& InMsg)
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

	if (GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent())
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

void GfComBehaviorPc::StateFieldTalk::ProcMsgGameLipAction(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgGameLipAction& InMsg)
{
	if (GfLipSyncPlugin* LipSyncPlugin = InBehaviorComponent->PluginManager.GetPlugin<GfLipSyncPlugin>())
	{
		LipSyncPlugin->SetTalkAction(InMsg.Type == GfObjLipActionType_Play);
	}
}

void GfComBehaviorPc::StateFieldTalk::ProcMsgGameSetLipWeight(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgGameSetLipWeight& InMsg)
{
	if (GfLipSyncPlugin* LipSyncPlugin = InBehaviorComponent->PluginManager.GetPlugin<GfLipSyncPlugin>())
	{
		LipSyncPlugin->SetWeight(InMsg.Weight);
	}
}

void GfComBehaviorPc::StateFieldAir::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	InBehaviorComponent->SetEnableGravity(false);
	InBehaviorComponent->SetEnableFallIntoCollision(true);
	InBehaviorComponent->SetAirStatus(true);
	InBehaviorComponent->SetEnableWaterSplash(true);
	InBehaviorComponent->SetEnableFallDistanceChecker(true);
}

void GfComBehaviorPc::StateFieldAir::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetEnableWaterSplash(false);
	InBehaviorComponent->SetEnableGravity(true);
	InBehaviorComponent->SetEnableFallIntoCollision(false);
	InBehaviorComponent->SetAirStatus(false);
	InBehaviorComponent->SetEnableFallDistanceChecker(false);

	if (InNextState and InNextState->Is(GfPcState_FieldSlideMove))
	{
		PropertyComponent->SetSlideDirForce();
	}
}

void GfComBehaviorPc::StateFieldAir::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsWallAdsorptionAir())
	{
		if (AsmComponent->ExecCommand("C_climbidle"))
		{
			SwitchState(GfPcState_FieldWallAdsorptionAir);

			return;
		}
	}

	if (PropertyComponent->WaterState == GfPcWaterState_Swim)
	{
		if (PropertyComponent->IsDead())
		{
			if (AsmComponent->ExecCommand("C_waterdead"))
			{
				SwitchState(GfPcState_FieldWaterDeadSink);
			}
		}
		else if (PropertyComponent->IsSwimFromAir())
		{
			if (PropertyComponent->IsSwimMoveFromAir())
			{
				if (AsmComponent->ExecCommand("C_swim_00"))
				{
					SwitchState(GfPcState_FieldWaterSwim);
				}
			}
			else
			{
				if (AsmComponent->ExecCommand("C_wateridle"))
				{
					SwitchState(GfPcState_FieldWaterIdle);
				}
			}
		}
		else
		{
			if (AsmComponent->ExecCommand("C_wateridle"))
			{
				if (PropertyComponent->IsSwimMoveFromAir())
				{
					SwitchState(GfPcState_FieldWaterSwimSink);
				}
				else
				{
					SwitchState(GfPcState_FieldWaterSink);
				}
			}
		}
	}
}

void GfComBehaviorPc::StateFieldJump::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->VerticalSpeed = 0.0f;
	PropertyComponent->AngularVelocity = 0.0f;

	if (InPrevState and InPrevState->Is(GfPcState_FieldSlideMove))
	{
		bSlideJump = true;
	}
	else
	{
		bSlideJump = false;
	}

	Elapsed = 0.0f;
	FallSpeed = 0.0f;

	GfSmallComFieldVoice::CreateJump(InBehaviorComponent->GetObjHandle());
}

void GfComBehaviorPc::StateFieldJump::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	if (InNextState and not InNextState->Is(GfPcState_FieldLand) and not InNextState->Is(GfPcState_FieldFall))
	{
		InBehaviorComponent->NotifyJumpEnd();
	}
}

void GfComBehaviorPc::StateFieldJump::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	const GfPcMoveParams* MoveParams = PropertyComponent->CommonParamList->GetParam<GfPcMoveParams>(GfParamPcCommon_Move);
	fw::Transform LocomotionTransform = AsmComponent->GetLocomotionTransform();

	LocomotionTransform.Position *= MoveParams->JumpRatio;

	PropertyComponent->SetLocomotion(LocomotionTransform);

	Elapsed += InUpdateInfo.ElapsedGameTime;

	if (not PropertyComponent->IgnoreOnGroundJump(Elapsed))
	{
		if (PropertyComponent->IsLanding())
		{
			if (PropertyComponent->IsSlideGroundLanding())
			{
				if (AsmComponent->ExecCommand("C_slope"))
				{
					SwitchState(GfPcState_FieldSlideMove);

					return;
				}
			}

			if (PropertyComponent->SlideSpeed > 0.0f)
			{
				if (AsmComponent->ExecCommand("C_move"))
				{
					InBehaviorComponent->OnLandSliding();

					SwitchState(GfPcState_FieldSlideLandBrake);

					return;
				}
			}

			if (InBehaviorComponent->IsBigLandDistance())
			{
				AsmComponent->ExecCommand("C_jumpdmg");

				SwitchState(GfPcState_FieldLandBig);

				return;
			}
			else
			{
				AsmComponent->ExecCommand("C_jump_end");

				SwitchState(GfPcState_FieldLand);

				return;
			}
		}

		if (PropertyComponent->IsSlideSlope())
		{
			if (AsmComponent->ExecCommand("C_slope"))
			{
				SwitchState(GfPcState_FieldSlideMove);

				return;
			}
		}
	}

	if (AsmComponent->IsEnd())
	{
		if (mm::String::Equals(AsmComponent->GetState(), "S_jump_01"))
		{
			PropertyComponent->VerticalSpeed = FallSpeed;
			PropertyComponent->ClearLocomotion();

			if (AsmComponent->ExecCommand("C_fall"))
			{
				SwitchState(GfPcState_FieldFall);

				return;
			}
		}
	}

	float LocomotionOffset = PropertyComponent->GetLocomotion().Position.Y;

	if (mm::Math::Abs(LocomotionOffset) > FLT_EPSILON)
	{
		FallSpeed = LocomotionOffset / InUpdateInfo.ElapsedGameTime;
	}

	if (not bSlideJump)
	{
		if (PropertyComponent->IsBackRangeAir())
		{
			PropertyComponent->UpdateMoveJumpBack(InUpdateInfo);
		}
		else
		{
			PropertyComponent->UpdateMoveJump(InUpdateInfo);
		}
	}
}

void GfComBehaviorPc::StateFieldLand::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->VerticalSpeed = 0.0f;

	InBehaviorComponent->SetAirStatus(true);
	InBehaviorComponent->SetEnableDownIk(true);
}

void GfComBehaviorPc::StateFieldLand::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetAirStatus(false);
	InBehaviorComponent->SetEnableDownIk(false);
	InBehaviorComponent->SetEnableFallDamage(true);
	InBehaviorComponent->NotifyJumpEnd();
}

void GfComBehaviorPc::StateFieldLand::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (not PropertyComponent->IsPadControl() or not GfGameManager::IsGmkTutorialSequenceOk())
	{
		if (PropertyComponent->HasInputXY())
		{
			if (AsmComponent->ExecCommand("C_move"))
			{
				if (PropertyComponent->IsInputInverseDir())
				{
					SwitchState(GfPcState_FieldIdleTurn);

					return;
				}
				else
				{
					SwitchState(GfPcState_FieldMove);

					return;
				}
			}
		}

		if (not PropertyComponent->IsLanding())
		{
			if (AsmComponent->ExecCommand("C_fall"))
			{
				SwitchState(GfPcState_FieldFall);

				return;
			}
		}

		if (PropertyComponent->IsInputFlag(GfPcInput_FieldJump) and PropertyComponent->IsJumpEnable())
		{
			if (AsmComponent->ExecCommand("C_jump"))
			{
				SwitchState(GfPcState_FieldJump);

				return;
			}
		}
	}

	PropertyComponent->UpdateMoveLandBrake(InUpdateInfo);

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_idle"))
		{
			SwitchState(GfPcState_FieldIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldLandBig::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->VerticalSpeed = 0.0f;

	InBehaviorComponent->SetAirStatus(true);
	InBehaviorComponent->SetEnableDownIk(true);

	GfSmallComFieldVoice::CreateHighLanding(InBehaviorComponent->GetObjHandle());

	PropertyComponent->PlayVibration(fw::PadVibration_AUDIO_BAM_2);
}

void GfComBehaviorPc::StateFieldLandBig::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetAirStatus(false);
	InBehaviorComponent->SetEnableDownIk(false);
	InBehaviorComponent->SetEnableFallDamage(true);
	InBehaviorComponent->NotifyJumpEnd();
}

void GfComBehaviorPc::StateFieldLandBig::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_idle"))
		{
			SwitchState(GfPcState_FieldIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldFall::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	if (InPrevState and InPrevState->IsChild(GfPcState_FieldWall))
	{
		InBehaviorComponent->SetFallTimer(true);
	}
}

void GfComBehaviorPc::StateFieldFall::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetFallTimer(false);

	if (InNextState and not InNextState->Is(GfPcState_FieldLand))
	{
		InBehaviorComponent->NotifyJumpEnd();
	}
}

void GfComBehaviorPc::StateFieldFall::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (not PropertyComponent->IsDead() and PropertyComponent->IsLanding())
	{
		if (PropertyComponent->IsSlideGroundLanding())
		{
			if (AsmComponent->ExecCommand("C_slope"))
			{
				SwitchState(GfPcState_FieldSlideMove);

				return;
			}
		}

		if (PropertyComponent->SlideSpeed > 0.0f)
		{
			if (AsmComponent->ExecCommand("C_move"))
			{
				InBehaviorComponent->OnLandSliding();

				SwitchState(GfPcState_FieldSlideLandBrake);

				return;
			}
		}

		if (InBehaviorComponent->IsBigLandDistance())
		{
			AsmComponent->ExecCommand("C_jumpdmg");

			SwitchState(GfPcState_FieldLandBig);

			return;
		}
		else
		{
			AsmComponent->ExecCommand("C_jump_end");

			SwitchState(GfPcState_FieldLand);

			return;
		}
	}

	if (PropertyComponent->IsSlideSlope())
	{
		if (AsmComponent->ExecCommand("C_slope"))
		{
			SwitchState(GfPcState_FieldSlideMove);

			return;
		}
	}

	if (PropertyComponent->IsBackRangeAir())
	{
		PropertyComponent->UpdateMoveJumpBack(InUpdateInfo);
	}
	else
	{
		PropertyComponent->UpdateMoveJump(InUpdateInfo);
	}

	PropertyComponent->UpdateMoveFall(InUpdateInfo);
}

void GfComBehaviorPc::StateFieldPrepareBigJump::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (GfObj* AccessTargetObj = InBehaviorComponent->GetAccessTarget())
	{
		GfMsgPcFieldNotifyAction NotifyActionMsg;

		NotifyActionMsg.Type = GfPcFieldActionType_Start;

		AccessTargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), NotifyActionMsg);
	}

	AsmComponent->ExecCommand("C_idle");

	InBehaviorComponent->SetEnableAccess(false);
	InBehaviorComponent->SetSpecialAction(true);

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldPrepareBigJump::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetSpecialAction(false);

	if (GfLipSyncPlugin* LipSyncPlugin = InBehaviorComponent->PluginManager.GetPlugin<GfLipSyncPlugin>())
	{
		LipSyncPlugin->SetWeight(1.0f);
	}
}

void GfComBehaviorPc::StateFieldPrepareBigJump::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not GfGameManager::IsPlayerPause())
	{
		SwitchState(GfPcState_FieldIdle);
	}
}

bool GfComBehaviorPc::StateFieldPrepareBigJump::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldNotifyBigJump::MessageId:
			ProcMsgPcFieldNotifyBigJump(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldNotifyBigJump>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldPrepareBigJump::ProcMsgPcFieldNotifyBigJump(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldNotifyBigJump& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetBigJumpInfo(&InMsg.Info);

	GfMsgPcFieldNotifyBigJumpStart NotifyBigJumpStartMsg;

	NotifyBigJumpStartMsg.Info = &InMsg.Info;

	InBehaviorComponent->SendMessageToOthers(NotifyBigJumpStartMsg);

	if (GfObj* Obj = mm::RTTI::Cast<GfObj>(InSender))
	{
		PropertyComponent->SkillActionObjHandle = Obj->GetObjHandle();
	}

	SwitchState(GfPcState_FieldBigJump);
}

void GfComBehaviorPc::StateFieldBigJump::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	const GfPcBigJumpInfo* BigJumpInfo = PropertyComponent->GetBigJumpInfo();
	const GfPcFieldFallDownParams* FallDownParams = PropertyComponent->GetFallDownParams();

	InBehaviorComponent->SetEnableGravity(false);
	InBehaviorComponent->SetSpecialAction(true);
	InBehaviorComponent->NotifySkillAction(true);
	InBehaviorComponent->SetEnableFallDamage(false);

	ElapsedTime = 0.0f;
	StartTransform = PropertyComponent->Transform;

	float Height = BigJumpInfo->Height;
	float HeightDiff = BigJumpInfo->TargetPosition.Y - StartTransform.Position.Y;
	float Accel = FallDownParams->Acceleration;

	if (HeightDiff > 0.0f)
	{
		Height += HeightDiff;
	}

	JumpDuration = mm::Math::Max(BigJumpInfo->Duration, 0.03f);
	JumpHeight = (Height + ((FallDownParams->Acceleration * 0.5f) * mm::Math::Sqr(JumpDuration))) / JumpDuration;
	UpTime = mm::Math::Max((JumpHeight - mm::Math::Sqrt(mm::Math::Sqr(JumpHeight) - (HeightDiff * (Accel * 2.0f)))) / Accel, 0.0f);
	LandTime = mm::Math::Max((JumpHeight + mm::Math::Sqrt(mm::Math::Sqr(JumpHeight) - (HeightDiff * (Accel * 2.0f)))) / Accel, 0.0f);

	if (AsmComponent->HasState("S_highjump_00"))
	{
		AsmComponent->ExecCommand("C_highjump");

		float AnimDuration = 0.0f;

		AsmComponent->GetDuration(AsmComponent->GetState(), AnimDuration);
		AsmComponent->SetSpeed(mm::Math::Max(AnimDuration, 0.01f) / JumpDuration);

		bJumpAnim = true;
	}
	else
	{
		bJumpAnim = false;
	}
}

void GfComBehaviorPc::StateFieldBigJump::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->NotifySkillAction(false);

	if (const GfPcBigJumpInfo* BigJumpInfo = PropertyComponent->GetBigJumpInfo())
	{
		if (PropertyComponent->IsPadControl())
		{
			GfSmallComQuestGimmick::Create(gmk::Type_Jump, BigJumpInfo->Id);
		}

		PropertyComponent->SetBigJumpInfo(nullptr);
	}

	InBehaviorComponent->SetEnableGravity(true);
	InBehaviorComponent->SetSpecialAction(false);
}

void GfComBehaviorPc::StateFieldBigJump::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	const GfPcBigJumpInfo* BigJumpInfo = PropertyComponent->GetBigJumpInfo();
	const GfPcFieldFallDownParams* FallDownParams = PropertyComponent->GetFallDownParams();

	ElapsedTime += InUpdateInfo.ElapsedGameTime;

	if (ElapsedTime < LandTime)
	{
		if (bJumpAnim)
		{
			if (AsmComponent->IsEnd())
			{
				AsmComponent->ExecCommand("C_highjump_01");

				float AnimDuration = 0.0f;

				AsmComponent->GetDuration(AsmComponent->GetState(), AnimDuration);
				AsmComponent->SetSpeed(AnimDuration / mm::Math::Max(LandTime - JumpDuration, 0.01f));

				bJumpAnim = false;
			}
		}

		if (ElapsedTime < UpTime)
		{
			PropertyComponent->SetPosition(StartTransform.Position);
		}
		else
		{
			float Alpha = mm::Math::Sat(mm::Math::Alpha(ElapsedTime, UpTime, LandTime));

			PropertyComponent->SetPosition(mm::Vec3::Lerp(StartTransform.Position, BigJumpInfo->TargetPosition, Alpha));
			PropertyComponent->SetRotation(mm::Quat::Slerp(StartTransform.Rotation, mm::Quat::Yaw(BigJumpInfo->TargetRotation), Alpha));
		}

		PropertyComponent->Transform.Position.Y = (StartTransform.Position.Y + (JumpHeight * ElapsedTime)) - ((FallDownParams->Acceleration * 0.5f) * mm::Math::Sqr(ElapsedTime));
	}
	else
	{
		PropertyComponent->SetPosition(BigJumpInfo->TargetPosition);
		PropertyComponent->SetRotation(mm::Quat::Yaw(BigJumpInfo->TargetRotation));

		GfMsgObjFlushSound FlushSoundMsg;

		InBehaviorComponent->GetObj()->ReceiveMessage(FlushSoundMsg);

		if (InBehaviorComponent->IsBigLandDistance())
		{
			AsmComponent->ExecCommand("C_jumpdmg");

			SwitchState(GfPcState_FieldLandBig);
		}
		else
		{
			AsmComponent->ExecCommand("C_jump_end");

			SwitchState(GfPcState_FieldLand);
		}
	}
}

void GfComBehaviorPc::StateFieldWater::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetWaterMode(true);
	InBehaviorComponent->SetEnableLookIk(false);
	InBehaviorComponent->SetEnableLookAt(false);

	PropertyComponent->SlideSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldWater::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetWaterMode(false);
	InBehaviorComponent->SetEnableLookIk(true);
	InBehaviorComponent->SetEnableLookAt(true);
}

void GfComBehaviorPc::StateFieldWater::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if ((PropertyComponent->WaterDepth <= PropertyComponent->LandingHeight) or PropertyComponent->IsWaterInterruption())
	{
		if (PropertyComponent->HasInputXY())
		{
			if (AsmComponent->ExecCommand("C_move"))
			{
				SwitchState(GfPcState_FieldMove);
			}
		}
		else
		{
			if (AsmComponent->ExecCommand("C_idle"))
			{
				SwitchState(GfPcState_FieldIdle);
			}
		}
	}
}

void GfComBehaviorPc::StateFieldWaterNormal::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetEnableAccess(true);

	if (GfPcAccessPlugin* AccessPlugin = InBehaviorComponent->PluginManager.GetPlugin<GfPcAccessPlugin>())
	{
		AccessPlugin->SetTargetEnable(true);
	}

	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldWaterNormal::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	if (InNextState and not InNextState->Is(GfPcState_FieldWaterPrepareWarp))
	{
		InBehaviorComponent->SetEnableAccess(false);
	}

	if (GfPcAccessPlugin* AccessPlugin = InBehaviorComponent->PluginManager.GetPlugin<GfPcAccessPlugin>())
	{
		AccessPlugin->SetTargetEnable(false);
	}
}

void GfComBehaviorPc::StateFieldWaterNormal::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (GfObj* AccessTargetObj = InBehaviorComponent->GetAccessTarget())
	{
		if (PropertyComponent->IsInputFlag(GfPcInput_FieldDecide))
		{
			GfMsgPcFieldGetAccessType GetAccessTypeMsg;

			AccessTargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), GetAccessTypeMsg);

			if (GetAccessTypeMsg.Type == GfPcAccessType_Warp)
			{
				SwitchState(GfPcState_FieldWaterPrepareWarp);
			}
		}
	}
}

bool GfComBehaviorPc::StateFieldWaterNormal::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldWaterWarp::MessageId:
			ProcMsgPcFieldWaterWarp(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldWaterWarp>());
			return true;
		case GfMsgPcFieldRelaySurvive::MessageId:
			ProcMsgPcFieldRelaySurvive(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldRelaySurvive>());
			return true;
		case GfMsgPcFieldWaterWarpBuddy::MessageId:
			ProcMsgPcFieldWaterWarpBuddy(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldWaterWarpBuddy>());
			return true;
		case GfMsgObjNotifyDead::MessageId:
			ProcMsgObjNotifyDead(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyDead>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldWaterNormal::ProcMsgPcFieldWaterWarp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldWaterWarp& InMsg)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	GfMsgPcGetState GetStateMsg;

	InBehaviorComponent->GetObj()->ReceiveMessage(GetStateMsg);

	if (GetStateMsg.State == GfPcState_FieldWaterIdle)
	{
		if (AsmComponent->ExecCommand("C_waterhole_00"))
		{
			InMsg.bSuccess = true;

			SwitchState(GfPcState_FieldWaterWarpDive);
		}
	}
}

void GfComBehaviorPc::StateFieldWaterNormal::ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (const GfMsgObjNotifyDead* NotifyDeadMsg = InMsg.SrcMsg->TryAs<GfMsgObjNotifyDead>())
	{
		InBehaviorComponent->NotifyDead(NotifyDeadMsg->Type, true);

		AsmComponent->ExecCommand("C_waterdead");

		SwitchState(GfPcState_FieldWaterDeadSink);
	}
}

void GfComBehaviorPc::StateFieldWaterNormal::ProcMsgPcFieldWaterWarpBuddy(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldWaterWarpBuddy& InMsg)
{
	InMsg.bSuccess = true;

	SwitchState(GfPcState_FieldWaterWarpRiseBuddy);
}

void GfComBehaviorPc::StateFieldWaterNormal::ProcMsgObjNotifyDead(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	InBehaviorComponent->NotifyDead(InMsg.Type, true);

	AsmComponent->ExecCommand("C_waterdead");

	if (InMsg.Type != GfDeadType_FallHit)
	{
		GfMsgPcFieldRelaySurvive RelaySurviveMsg;

		RelaySurviveMsg.SrcMsg = &InMsg;

		InBehaviorComponent->SendMessageToBuddy(RelaySurviveMsg);
	}

	SwitchState(GfPcState_FieldWaterDeadSink);
}

void GfComBehaviorPc::StateFieldWaterIdle::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetIdleStatus(true);

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
}

void GfComBehaviorPc::StateFieldWaterIdle::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetIdleStatus(false);
}

void GfComBehaviorPc::StateFieldWaterIdle::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->HasInputXY())
	{
		if (PropertyComponent->IsInputInverseDir())
		{
			SwitchState(GfPcState_FieldWaterIdleTurn);
		}
		else
		{
			if (AsmComponent->ExecCommand("C_swim_00"))
			{
				SwitchState(GfPcState_FieldWaterSwim);
			}
		}
	}
}

void GfComBehaviorPc::StateFieldWaterIdleTurn::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;

	mm::Vec3 InputVec = PropertyComponent->GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		InputDir = PropertyComponent->LocalBackDir;
	}
	else
	{
		InputDir = mm::Vec3::Normalize(InputVec);
	}

	InBehaviorComponent->NotifyTurn();
}

void GfComBehaviorPc::StateFieldWaterIdleTurn::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
}

void GfComBehaviorPc::StateFieldWaterIdleTurn::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsTurnEndRange(InputDir))
	{
		if (not PropertyComponent->HasInputXY())
		{
			SwitchState(GfPcState_FieldWaterIdle);

			return;
		}

		if (AsmComponent->ExecCommand("C_swim_00"))
		{
			SwitchState(GfPcState_FieldWaterSwim);

			return;
		}
	}

	PropertyComponent->UpdateMoveWaterTurn(InUpdateInfo, InputDir);
}

void GfComBehaviorPc::StateFieldWaterSwim::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->EnterMoveSwim();
}

void GfComBehaviorPc::StateFieldWaterSwim::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsTurnRange(InputHistory, ml::TimeToFrame(InUpdateInfo.ElapsedRealTime)))
	{
		if (AsmComponent->ExecCommand("C_swim_01"))
		{
			SwitchState(GfPcState_FieldWaterIdleTurn);

			return;
		}
	}

	if (not PropertyComponent->HasInputXY())
	{
		SwitchState(GfPcState_FieldWaterBrake);

		return;
	}

	PropertyComponent->UpdateMoveSwim(InUpdateInfo);
	PropertyComponent->SetAsmSpeedSwim();
}

void GfComBehaviorPc::StateFieldWaterBrake::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->AngularVelocity = 0.0f;

	bEnd = false;
}

void GfComBehaviorPc::StateFieldWaterBrake::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->HasInputXY())
	{
		if (PropertyComponent->IsInputInverseDir())
		{
			AsmComponent->ExecCommand("C_swim_01");

			SwitchState(GfPcState_FieldWaterIdleTurn);

			return;
		}
		else
		{
			AsmComponent->ExecCommand("C_swim_00");

			SwitchState(GfPcState_FieldWaterSwim);

			return;
		}
	}

	const GfPcFieldCommonParams* CommonParams = PropertyComponent->GetCommonParams();

	PropertyComponent->UpdateMoveBrake(InUpdateInfo);

	float Speed = mm::Vec3::Length(PropertyComponent->Velocity);

	if (Speed <= 0.0f)
	{
		if (mm::String::Equals(AsmComponent->GetState(), "S_wateridle"))
		{
			SwitchState(GfPcState_FieldWaterIdle);

			return;
		}
	}

	if (not bEnd)
	{
		if (Speed <= CommonParams->StopMotionThresholdWater)
		{
			if (AsmComponent->ExecCommand("C_swim_01"))
			{
				bEnd = true;
			}
		}
	}
}

void GfComBehaviorPc::StateFieldWaterDive::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->SetWaterDiveMove(true);

	InBehaviorComponent->SetEnableFallDamage(false);
}

void GfComBehaviorPc::StateFieldWaterDive::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (not InNextState or not InNextState->Is(GfPcState_FieldWaterDeadSink))
	{
		PropertyComponent->SetWaterDiveMove(false);
		PropertyComponent->VerticalSpeed = 0.0f;
	}

	InBehaviorComponent->SetEnableFallDamage(true);
}

bool GfComBehaviorPc::StateFieldWaterDive::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldRelaySurvive::MessageId:
			ProcMsgPcFieldRelaySurvive(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldRelaySurvive>());
			return true;
		case GfMsgObjNotifyDead::MessageId:
			ProcMsgObjNotifyDead(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyDead>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldWaterDive::ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (const GfMsgObjNotifyDead* NotifyDeadMsg = InMsg.SrcMsg->TryAs<GfMsgObjNotifyDead>())
	{
		InBehaviorComponent->NotifyDead(NotifyDeadMsg->Type, true);

		AsmComponent->ExecCommand("C_waterdead");

		SwitchState(GfPcState_FieldWaterDeadSink);
	}
}

void GfComBehaviorPc::StateFieldWaterDive::ProcMsgObjNotifyDead(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	InBehaviorComponent->NotifyDead(InMsg.Type, true);

	AsmComponent->ExecCommand("C_waterdead");

	if (InMsg.Type != GfDeadType_FallHit)
	{
		GfMsgPcFieldRelaySurvive RelaySurviveMsg;

		RelaySurviveMsg.SrcMsg = &InMsg;

		InBehaviorComponent->SendMessageToBuddy(RelaySurviveMsg);
	}

	SwitchState(GfPcState_FieldWaterDeadSink);
}

void GfComBehaviorPc::StateFieldWaterSink::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->Velocity = mm::Vec3::Zero;

	ElapsedTime = 0.0f;
}

void GfComBehaviorPc::StateFieldWaterSink::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	const GfPcFieldWaterCommonParams* WaterCommonParams = PropertyComponent->GetWaterCommonParams();

	ElapsedTime += InUpdateInfo.ElapsedGameTime;

	if (PropertyComponent->IsLanding() or ElapsedTime >= WaterCommonParams->SinkTime)
	{
		SwitchState(GfPcState_FieldWaterRise);
	}
	else if (PropertyComponent->GetChildFrameHeight() <= -WaterCommonParams->SinkDepth)
	{
		PropertyComponent->VerticalSpeed = 0.0f;
	}
	else
	{
		PropertyComponent->UpdateMoveWaterSink(InUpdateInfo);
	}
}

void GfComBehaviorPc::StateFieldWaterRise::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldWaterRise::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->UpdateMoveWaterRise(InUpdateInfo);

	if ((PropertyComponent->GetChildFrameHeight() + (PropertyComponent->VerticalSpeed * InUpdateInfo.ElapsedGameTime)) >= 0.0f)
	{
		SwitchState(GfPcState_FieldWaterIdle);
	}
}

void GfComBehaviorPc::StateFieldWaterSwimSink::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	ElapsedTime = 0.0f;
}

void GfComBehaviorPc::StateFieldWaterSwimSink::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	const GfPcFieldWaterCommonParams* WaterCommonParams = PropertyComponent->GetWaterCommonParams();

	ElapsedTime += InUpdateInfo.ElapsedGameTime;

	if (PropertyComponent->IsLanding() or ElapsedTime >= WaterCommonParams->SwimSinkTime)
	{
		if (AsmComponent->ExecCommand("C_swim_00"))
		{
			SwitchState(GfPcState_FieldWaterSwimRise);

			return;
		}
	}

	PropertyComponent->UpdateMoveSwim(InUpdateInfo);

	if (PropertyComponent->GetChildFrameHeight() <= -WaterCommonParams->SinkDepth)
	{
		PropertyComponent->VerticalSpeed = 0.0f;
	}
	else
	{
		PropertyComponent->UpdateMoveWaterSink(InUpdateInfo);
	}
}

void GfComBehaviorPc::StateFieldWaterSwimRise::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldWaterSwimRise::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->UpdateMoveSwim(InUpdateInfo);
	PropertyComponent->UpdateMoveWaterRise(InUpdateInfo);

	if ((PropertyComponent->GetChildFrameHeight() + (PropertyComponent->VerticalSpeed * InUpdateInfo.ElapsedGameTime)) >= 0.0f)
	{
		SwitchState(GfPcState_FieldWaterSwim);
	}
}

void GfComBehaviorPc::StateFieldWaterPrepareWarp::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (GfObj* AccessTargetObj = InBehaviorComponent->GetAccessTarget())
	{
		GfMsgPcFieldNotifyAction NotifyActionMsg;

		NotifyActionMsg.Type = GfPcFieldActionType_Start;

		AccessTargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), NotifyActionMsg);
	}

	InBehaviorComponent->SetEnableAccess(false);
	InBehaviorComponent->SetSpecialAction(true);

	AsmComponent->ExecCommand("C_swim_01");

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->VerticalSpeed = 0.0f;
	PropertyComponent->AngularVelocity = 0.0f;

	bReady = false;
}

void GfComBehaviorPc::StateFieldWaterPrepareWarp::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetSpecialAction(false);
}

void GfComBehaviorPc::StateFieldWaterPrepareWarp::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (bReady)
	{
		if (AsmComponent->ExecCommand("C_waterhole_00"))
		{
			GfMsgPcFieldNotifyWaterWarp NotifyWaterWarpMsg;

			NotifyWaterWarpMsg.Info = PropertyComponent->GetWarpInfo();

			InBehaviorComponent->SendMessageMainChar(NotifyWaterWarpMsg);

			SwitchState(GfPcState_FieldWaterWarpDive);
		}
	}
	else
	{
		if (not GfGameManager::IsPlayerPause())
		{
			SwitchState(GfPcState_FieldWaterIdle);
		}
	}
}

bool GfComBehaviorPc::StateFieldWaterPrepareWarp::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldNotifyWarp::MessageId:
			ProcMsgPcFieldNotifyWarp(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldNotifyWarp>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldWaterPrepareWarp::ProcMsgPcFieldNotifyWarp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldNotifyWarp& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetWarpInfo(&InMsg.Info);

	if (GfObj* Obj = mm::RTTI::Cast<GfObj>(InSender))
	{
		PropertyComponent->SkillActionObjHandle = Obj->GetObjHandle();
	}

	bReady = true;
}

void GfComBehaviorPc::StateFieldWaterWarpDive::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	Elapsed = 0.0f;
	bFade = false;

	InBehaviorComponent->SetSpecialAction(true);
	InBehaviorComponent->NotifySkillAction(true);

	const GfPcFieldWaterCommonParams* WaterCommonParams = PropertyComponent->GetWaterCommonParams();
	const GfPcFieldWaterFadeParams* WaterFadeParams = PropertyComponent->GetWaterFadeParams();

	Duration = WaterCommonParams->WaterHoleDiveTime - WaterFadeParams->FadeInTime;

	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldWaterWarpDive::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetSpecialAction(false);
}

void GfComBehaviorPc::StateFieldWaterWarpDive::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	Elapsed += InUpdateInfo.ElapsedGameTime;

	PropertyComponent->SetLocomotion(AsmComponent->GetLocomotionTransform());

	if (not bFade and Elapsed >= Duration and PropertyComponent->GetFormationIndex() == 0)
	{
		InBehaviorComponent->StartWaterWarpFade();

		bFade = true;
	}

	const GfPcFieldWaterCommonParams* WaterCommonParams = PropertyComponent->GetWaterCommonParams();

	if (Elapsed > WaterCommonParams->WaterHoleDiveTime)
	{
		if (AsmComponent->SetState("S_waterhole_01"))
		{
			const GfPcWarpInfo* WarpInfo = PropertyComponent->GetWarpInfo();
			GfMsgPcFieldNotifyWaterWarpBuddy NotifyWaterWarpBuddyMsg;

			NotifyWaterWarpBuddyMsg.Info = WarpInfo;

			InBehaviorComponent->SendMessageToBuddy(NotifyWaterWarpBuddyMsg);

			PropertyComponent->SetPosition(WarpInfo->TargetPosition - mm::Vec3(0.0f, PropertyComponent->ChestHeight, 0.0f));
			PropertyComponent->SetRotation(mm::Quat::Yaw(WarpInfo->TargetRotation));
			PropertyComponent->SetChildFrameHeight(-PropertyComponent->WaterHoleHeight);

			if (GfComDynamics* DynamicsComponent = InBehaviorComponent->GetObj()->GetDynamicsComponent())
			{
				DynamicsComponent->ResetMovement();
			}

			if (PropertyComponent->IsMainPc())
			{
				GfGamePlayerCamera::RequestResetCamera();
			}

			PropertyComponent->SetOnWallInfo(nullptr);

			SwitchState(GfPcState_FieldWaterWarpRise);
		}
	}
}

void GfComBehaviorPc::StateFieldWaterWarpRise::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	InBehaviorComponent->SetSpecialAction(true);
}

void GfComBehaviorPc::StateFieldWaterWarpRise::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetSpecialAction(false);
	InBehaviorComponent->NotifySkillAction(false);

	if (const GfPcWarpInfo* WarpInfo = PropertyComponent->GetWarpInfo())
	{
		if (PropertyComponent->IsPadControl())
		{
			GfSmallComQuestGimmick::Create(gmk::Type_Warp, WarpInfo->Id);
		}
	}
}

void GfComBehaviorPc::StateFieldWaterWarpRise::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	PropertyComponent->SetLocomotion(AsmComponent->GetLocomotionTransform());

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_wateridle"))
		{
			SwitchState(GfPcState_FieldWaterIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldWaterWarpRiseBuddy::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	const GfPcWarpInfo* WarpInfo = PropertyComponent->GetWarpInfo();

	PropertyComponent->SetPosition(WarpInfo->TargetPosition - mm::Vec3(0.0f, PropertyComponent->ChestHeight, 0.0f));
	PropertyComponent->SetRotation(mm::Quat::Yaw(WarpInfo->TargetRotation));
	PropertyComponent->SetChildFrameHeight(-PropertyComponent->WaterHoleHeight);

	if (GfComDynamics* DynamicsComponent = InBehaviorComponent->GetObj()->GetDynamicsComponent())
	{
		DynamicsComponent->ResetMovement();
	}
}

void GfComBehaviorPc::StateFieldWaterWarpRiseBuddy::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->UpdateMoveWaterHoleRise(InUpdateInfo);

	if ((PropertyComponent->GetChildFrameHeight() + (PropertyComponent->VerticalSpeed * InUpdateInfo.ElapsedGameTime)) >= 0.0f)
	{
		SwitchState(GfPcState_FieldWaterIdle);
	}
}

void GfComBehaviorPc::StateFieldWaterDead::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
}

bool GfComBehaviorPc::StateFieldWaterDead::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldRelaySurvive::MessageId:
			ProcMsgPcFieldRelaySurvive(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldRelaySurvive>());
			return true;
		case GfMsgObjNotifyHealHp::MessageId:
			ProcMsgObjNotifyHealHp(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyHealHp>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldWaterDead::ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg)
{
	if (const GfMsgObjNotifyHealHp* NotifyHealHpMsg = InMsg.SrcMsg->TryAs<GfMsgObjNotifyHealHp>())
	{
		if (not NotifyHealHpMsg->HpPrev)
		{
			OnAlive(InBehaviorComponent);
		}
	}
}

void GfComBehaviorPc::StateFieldWaterDead::ProcMsgObjNotifyHealHp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyHealHp& InMsg)
{
	if (not InMsg.HpPrev)
	{
		OnAlive(InBehaviorComponent);

		GfMsgPcFieldRelaySurvive RelaySurviveMsg;

		RelaySurviveMsg.SrcMsg = &InMsg;

		InBehaviorComponent->SendMessageToBuddy(RelaySurviveMsg);
	}
}

void GfComBehaviorPc::StateFieldWaterDead::OnAlive(GfComBehaviorPc* InBehaviorComponent)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	InBehaviorComponent->NotifyRevival();

	if (AsmComponent->ExecCommand("C_wateridle"))
	{
		SwitchState(GfPcState_FieldWaterIdle);
	}
}

void GfComBehaviorPc::StateFieldWaterDeadDive::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (not PropertyComponent->IsWaterDiveMove())
	{
		PropertyComponent->SetWaterDiveMove(true);
	}
}

void GfComBehaviorPc::StateFieldWaterDeadDive::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetWaterDiveMove(false);
}

void GfComBehaviorPc::StateFieldWaterDeadSink::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	Elapsed = 0.0f;

	const GfPcFieldWaterCommonParams* WaterCommonParams = PropertyComponent->GetWaterCommonParams();

	PropertyComponent->VerticalSpeed = mm::Math::Min(PropertyComponent->VerticalSpeed, -WaterCommonParams->WaterDeadSpeedMin);
}

void GfComBehaviorPc::StateFieldWaterDeadSink::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	const GfPcFieldWaterCommonParams* WaterCommonParams = PropertyComponent->GetWaterCommonParams();

	Elapsed += InUpdateInfo.ElapsedGameTime;

	if (PropertyComponent->IsLanding() or Elapsed >= WaterCommonParams->SinkTime)
	{
		SwitchState(GfPcState_FieldWaterDeadRise);

		return;
	}

	if (PropertyComponent->GetChildFrameHeight() <= -WaterCommonParams->SinkDepth)
	{
		PropertyComponent->VerticalSpeed = 0.0f;
	}
	else
	{
		PropertyComponent->UpdateMoveWaterSink(InUpdateInfo);
	}
}

void GfComBehaviorPc::StateFieldWaterDeadRise::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldWaterDeadRise::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->UpdateMoveWaterRise(InUpdateInfo);

	if ((PropertyComponent->GetChildFrameHeight() + (PropertyComponent->VerticalSpeed * InUpdateInfo.ElapsedGameTime)) >= 0.0f)
	{
		SwitchState(GfPcState_FieldWaterDeadIdle);
	}
}

void GfComBehaviorPc::StateFieldWaterDeadIdle::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->StatusProperty->Hp)
	{
		GfMsgObjNotifyHealHp NotifyHealHpMsg;

		NotifyHealHpMsg.HpPrev = 0;

		InBehaviorComponent->GetObj()->ReceiveMessage(NotifyHealHpMsg);
	}
}

void GfComBehaviorPc::StateFieldWall::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetEnableLookIk(false);
	InBehaviorComponent->SetWallMoveMode(true);

	const GfEnvObstacleInfo* WallInfo = PropertyComponent->GetOnWallInfo();

	PropertyComponent->WallClimbDistance = WallInfo->Distance;
	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->SlideSpeed = 0.0f;
	PropertyComponent->VerticalSpeed = 0.0f;

	FlushWallType(InBehaviorComponent);
}

void GfComBehaviorPc::StateFieldWall::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetEnableLookIk(true);
	InBehaviorComponent->NotifyRiderEvent(GfPcRiderEventType_WallLeave);
	InBehaviorComponent->SetWallMoveMode(false);

	PropertyComponent->SetOnWallInfo(nullptr);
	PropertyComponent->SetRotation(mm::Quat::Yaw(mm::Quat::ToRollPitchYaw(PropertyComponent->Transform.Rotation).Y));
	PropertyComponent->SetWallPreventUp(false);
}

void GfComBehaviorPc::StateFieldWall::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	FlushWallType(InBehaviorComponent);

	if (not PropertyComponent->IsOnWallInfo())
	{
		if (AsmComponent->ExecCommand("C_idle"))
		{
			SwitchState(GfPcState_FieldIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldWall::FlushWallType(GfComBehaviorPc* InBehaviorComponent)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComSound* SoundComponent = InBehaviorComponent->GetObj()->GetSoundComponent();

	if (const GfEnvObstacleInfo* WallInfo = PropertyComponent->GetOnWallInfo())
	{
		SoundComponent->SetVariable(GF_SOUND_VARIABLE_WALL, WallInfo->MaterialFlags & fw::ColiMaterialFlag_Ladder);
	}
}

void GfComBehaviorPc::StateFieldWallPerformance::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->NotifyRiderEvent(GfPcRiderEventType_WallEnter);

	PropertyComponent->SetLocomotion(fw::Transform::Identity);
}

void GfComBehaviorPc::StateFieldWallAdsorptionGround::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	InBehaviorComponent->ResetCameraForWall(0.23333f);
}

void GfComBehaviorPc::StateFieldWallAdsorptionGround::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	fw::Transform LocomotionTransform = AsmComponent->GetLocomotionTransform();
	float LocomotionDistance = LocomotionTransform.Position.Z;

	LocomotionTransform.Position.X = 0.0f;
	LocomotionTransform.Position.Z = 0.0f;

	PropertyComponent->SetLocomotion(LocomotionTransform);

	PropertyComponent->WallClimbDistance = mm::Math::Max(PropertyComponent->WallClimbDistance - LocomotionDistance, PropertyComponent->WallClimbOffset);

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_climbidle"))
		{
			SwitchState(GfPcState_FieldWallIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldWallAdsorptionAir::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	ElapsedTime = 0.0f;
	StartDistance = PropertyComponent->WallClimbDistance;

	InBehaviorComponent->ResetCameraForWall(0.23333f);
}

void GfComBehaviorPc::StateFieldWallAdsorptionAir::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	ElapsedTime += InUpdateInfo.ElapsedGameTime;

	const GfPcFieldWallParams* WallParams = PropertyComponent->GetWallParams();

	if (ElapsedTime >= WallParams->AdsorptionTime)
	{
		SwitchState(GfPcState_FieldWallIdle);

		return;
	}

	PropertyComponent->WallClimbDistance = mm::Math::Lerp(StartDistance, PropertyComponent->WallClimbOffset, ElapsedTime / WallParams->AdsorptionTime);
}

void GfComBehaviorPc::StateFieldWallAdsorptionUnderGround::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	OffsetTransform = fw::Transform::Identity;
	StartDistance = PropertyComponent->WallClimbDistance;

	if (PropertyComponent->GetFormationIndex() == 0)
	{
		PropertyComponent->SetWallPreventUp(true);
	}

	PropertyComponent->SetWallDescend(true);
	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_Wall, false);

	InBehaviorComponent->ResetCameraForWall(0.66667f);
}

void GfComBehaviorPc::StateFieldWallAdsorptionUnderGround::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_Wall, true);
	PropertyComponent->SetWallDescend(false);
}

void GfComBehaviorPc::StateFieldWallAdsorptionUnderGround::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	fw::Transform LocomotionTransform = AsmComponent->GetLocomotionTransform();
	mm::Vec3 LocomotionPos = LocomotionTransform.Position;
	mm::Quat LocomotionRot = LocomotionTransform.Rotation;

	LocomotionTransform.Position.X = 0.0f;
	LocomotionTransform.Position.Z = 0.0f;

	PropertyComponent->SetLocomotion(LocomotionTransform);

	OffsetTransform.Position += mm::Quat::Rotate(OffsetTransform.Rotation, LocomotionPos);
	OffsetTransform.Rotation = mm::Quat::Mul(OffsetTransform.Rotation, LocomotionRot);

	PropertyComponent->WallClimbDistance = mm::Math::Min(StartDistance + OffsetTransform.Position.Z, PropertyComponent->WallClimbOffset);

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_climbidle"))
		{
			SwitchState(GfPcState_FieldWallIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldWallClimbEnd::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_Wall, false);
}

void GfComBehaviorPc::StateFieldWallClimbEnd::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_Wall, true);
}

void GfComBehaviorPc::StateFieldWallClimbEnd::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	fw::Transform LocomotionTransform = AsmComponent->GetLocomotionTransform();
	float LocomotionDistance = LocomotionTransform.Position.Z;

	LocomotionTransform.Position.X = 0.0f;
	LocomotionTransform.Position.Z = 0.0f;

	PropertyComponent->SetLocomotion(LocomotionTransform);

	PropertyComponent->WallClimbDistance = PropertyComponent->WallClimbDistance - LocomotionDistance;

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_idle"))
		{
			SwitchState(GfPcState_FieldIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldWallLand::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	fw::Transform LocomotionTransform = AsmComponent->GetLocomotionTransform();
	float LocomotionDistance = LocomotionTransform.Position.Z;

	LocomotionTransform.Position.X = 0.0f;
	LocomotionTransform.Position.Z = 0.0f;

	PropertyComponent->SetLocomotion(LocomotionTransform);

	PropertyComponent->WallClimbDistance = PropertyComponent->WallClimbDistance - LocomotionDistance;

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_idle"))
		{
			SwitchState(GfPcState_FieldIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldOnWall::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetOnWall(true);
	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_GroundWallEnd, true);

	InBehaviorComponent->SetEnableAccess(true);

	PropertyComponent->WallClimbDistance = PropertyComponent->WallClimbOffset;

	LastWallInfo = *PropertyComponent->GetOnWallInfo();

	GfMsgPcFieldNotifyWallEvent NotifyWallEventMsg;

	NotifyWallEventMsg.Type = GfPcWallEventType_Enter;
	NotifyWallEventMsg.WallPlane = LastWallInfo.Plane;
	NotifyWallEventMsg.Transform = PropertyComponent->Transform;

	InBehaviorComponent->SendMessageWallChildren(NotifyWallEventMsg);

	if (GfPcAccessPlugin* AccessPlugin = InBehaviorComponent->PluginManager.GetPlugin<GfPcAccessPlugin>())
	{
		AccessPlugin->SetTargetEnable(true);
	}
}

void GfComBehaviorPc::StateFieldOnWall::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetOnWall(false);
	PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_GroundWallEnd, false);

	if (InNextState and not InNextState->Is(GfPcState_FieldWallPrepareJump))
	{
		InBehaviorComponent->SetEnableAccess(false);

		GfMsgPcFieldNotifyWallEvent NotifyWallEventMsg;

		NotifyWallEventMsg.WallPlane = LastWallInfo.Plane;
		NotifyWallEventMsg.Transform = PropertyComponent->Transform;

		if (InNextState->Is(GfPcState_FieldFall))
		{
			NotifyWallEventMsg.Type = GfPcWallEventType_Fall;
		}
		else
		{
			NotifyWallEventMsg.Type = GfPcWallEventType_Leave;

			if (InNextState->Is(GfPcState_FieldWallClimbEnd))
			{
				if (const GfEnvGroundInfo* ClimbEndGroundInfo = PropertyComponent->GetClimbEndGroundInfo())
				{
					NotifyWallEventMsg.Transform.Position.Y = ClimbEndGroundInfo->Position.Y;
				}
			}
		}

		InBehaviorComponent->SendMessageWallChildren(NotifyWallEventMsg);
	}

	if (GfPcAccessPlugin* AccessPlugin = InBehaviorComponent->PluginManager.GetPlugin<GfPcAccessPlugin>())
	{
		AccessPlugin->SetTargetEnable(false);
	}
}

void GfComBehaviorPc::StateFieldOnWall::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsWallDetach())
	{
		if (AsmComponent->ExecCommand("C_downlanding_01"))
		{
			SwitchState(GfPcState_FieldWallLand);

			return;
		}
	}

	if (GfObj* AccessTargetObj = InBehaviorComponent->GetAccessTarget())
	{
		if (PropertyComponent->IsInputFlag(GfPcInput_FieldDecide))
		{
			GfMsgPcFieldGetAccessType GetAccessTypeMsg;

			AccessTargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), GetAccessTypeMsg);

			if (GetAccessTypeMsg.Type == GfPcAccessType_Jump)
			{
				SwitchState(GfPcState_FieldWallPrepareJump);

				return;
			}
		}
	}

	if (PropertyComponent->IsWallFall())
	{
		if (AsmComponent->ExecCommand("C_fall"))
		{
			SwitchState(GfPcState_FieldFall);

			return;
		}
	}

	if (const GfEnvObstacleInfo* WallInfo = PropertyComponent->GetClimbWallInfo())
	{
		PropertyComponent->SetOnWallInfo(WallInfo);

		LastWallInfo = *WallInfo;
	}
}

bool GfComBehaviorPc::StateFieldOnWall::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldWallJump::MessageId:
			ProcMsgPcFieldWallJump(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldWallJump>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldOnWall::ProcMsgPcFieldWallJump(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldWallJump& InMsg)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (AsmComponent->ExecCommand("C_climbjump_00"))
	{
		InMsg.bSuccess = true;

		SwitchState(GfPcState_FieldWallJumpStart);
	}
}

void GfComBehaviorPc::StateFieldWallIdle::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->Velocity = mm::Vec3::Zero;
}

void GfComBehaviorPc::StateFieldWallIdle::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfPcWallMoveDir WallMoveDir = PropertyComponent->DecideWallMoveDir();

	if (PropertyComponent->IsMovableWall(WallMoveDir))
	{
		GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
		const char* AsmCommand;

		switch (WallMoveDir)
		{
			case GfPcWallMoveDir_Up:
			case GfPcWallMoveDir_UpRight:
			case GfPcWallMoveDir_UpLeft:
				AsmCommand = "C_climbup";
				break;
			case GfPcWallMoveDir_Down:
			case GfPcWallMoveDir_DownRight:
			case GfPcWallMoveDir_DownLeft:
				AsmCommand = "C_climbdown";
				break;
			case GfPcWallMoveDir_Right:
				AsmCommand = "C_climbright";
				break;
			case GfPcWallMoveDir_Left:
				AsmCommand = "C_climbleft";
				break;
			default:
				AsmCommand = "C_climbidle";
				break;
		}

		if (AsmComponent->ExecCommand(AsmCommand))
		{
			PropertyComponent->WallMoveDir = WallMoveDir;

			SwitchState(GfPcState_FieldWallMove);
		}
	}
	else if (not PropertyComponent->IsWallUpMove(WallMoveDir))
	{
		PropertyComponent->SetWallPreventUp(false);
	}
}

void GfComBehaviorPc::StateFieldWallMove::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetWallPreventUp(false);
}

void GfComBehaviorPc::StateFieldWallMove::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (const GfEnvObstacleInfo* WallInfo = PropertyComponent->GetOnWallInfo())
	{
		GfMsgPcFieldNotifyWallEvent NotifyWallEventMsg;

		NotifyWallEventMsg.Type = GfPcWallEventType_Move;
		NotifyWallEventMsg.WallPlane = WallInfo->Plane;
		NotifyWallEventMsg.Transform = PropertyComponent->Transform;

		InBehaviorComponent->SendMessageWallChildren(NotifyWallEventMsg);
	}

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldWallMove::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsWallClimbEnd())
	{
		if (AsmComponent->ExecCommand("C_uplanding_01"))
		{
			SwitchState(GfPcState_FieldWallClimbEnd);

			return;
		}
	}

	if (AsmComponent->IsEnd())
	{
		GfPcWallMoveDir WallMoveDir = PropertyComponent->DecideWallMoveDir();

		if (PropertyComponent->IsMovableWall(WallMoveDir))
		{
			const char* AsmCommand;

			switch (WallMoveDir)
			{
				case GfPcWallMoveDir_Up:
				case GfPcWallMoveDir_UpRight:
				case GfPcWallMoveDir_UpLeft:
					AsmCommand = "C_climbup";
					break;
				case GfPcWallMoveDir_Down:
				case GfPcWallMoveDir_DownRight:
				case GfPcWallMoveDir_DownLeft:
					AsmCommand = "C_climbdown";
					break;
				case GfPcWallMoveDir_Right:
					AsmCommand = "C_climbright";
					break;
				case GfPcWallMoveDir_Left:
					AsmCommand = "C_climbleft";
					break;
				default:
					AsmCommand = "C_climbidle";
					break;
			}

			if (AsmComponent->ExecCommand(AsmCommand))
			{
				PropertyComponent->WallMoveDir = WallMoveDir;

				SwitchState(GfPcState_FieldWallMove);

				return;
			}
		}
		else
		{
			if (AsmComponent->ExecCommand("C_climbidle"))
			{
				PropertyComponent->WallMoveDir = GfPcWallMoveDir_INVALID;

				SwitchState(GfPcState_FieldWallIdle);

				return;
			}
		}
	}

	PropertyComponent->UpdateMoveWall(InUpdateInfo);
}

void GfComBehaviorPc::StateFieldWallPrepareJump::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (GfObj* AccessTargetObj = InBehaviorComponent->GetAccessTarget())
	{
		GfMsgPcFieldNotifyAction NotifyActionMsg;

		NotifyActionMsg.Type = GfPcFieldActionType_Start;

		AccessTargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), NotifyActionMsg);
	}

	InBehaviorComponent->SetEnableAccess(false);
	InBehaviorComponent->SetSpecialAction(true);

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->VerticalSpeed = 0.0f;
	PropertyComponent->AngularVelocity = 0.0f;

	bReady = false;
}

void GfComBehaviorPc::StateFieldWallPrepareJump::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetEnableAccess(false);
	InBehaviorComponent->SetSpecialAction(false);
}

void GfComBehaviorPc::StateFieldWallPrepareJump::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (const char* AsmState = AsmComponent->GetState())
	{
		if (not mm::String::Equals(AsmState, "S_climbidle_base") and not mm::String::Equals(AsmState, "S_climbidle_mirror"))
		{
			if (AsmComponent->IsEnd())
			{
				AsmComponent->ExecCommand("C_climbidle");
			}
		}
	}

	if (bReady)
	{
		if (AsmComponent->ExecCommand("C_climbjump_00"))
		{
			GfMsgPcFieldNotifyWallJumpStart NotifyWallJumpStartMsg;

			NotifyWallJumpStartMsg.Info = PropertyComponent->GetWallJumpInfo();

			InBehaviorComponent->SendMessageMainChar(NotifyWallJumpStartMsg);

			SwitchState(GfPcState_FieldWallJumpStart);
		}
	}
	else
	{
		if (not GfGameManager::IsPlayerPause())
		{
			SwitchState(GfPcState_FieldWallIdle);
		}
	}
}

bool GfComBehaviorPc::StateFieldWallPrepareJump::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldNotifyWallJump::MessageId:
			ProcMsgPcFieldNotifyWallJump(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldNotifyWallJump>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldWallPrepareJump::ProcMsgPcFieldNotifyWallJump(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldNotifyWallJump& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetWallJumpInfo(&InMsg.Info);

	if (GfObj* Obj = mm::RTTI::Cast<GfObj>(InSender))
	{
		PropertyComponent->SkillActionObjHandle = Obj->GetObjHandle();
	}

	bReady = true;
}

void GfComBehaviorPc::StateFieldWallJump::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetEnableGravity(false);
	InBehaviorComponent->SetSpecialAction(true);
	InBehaviorComponent->NotifySkillAction(true);

	PropertyComponent->MoveType = GfPcMoveType_Normal;
}

void GfComBehaviorPc::StateFieldWallJump::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	InBehaviorComponent->SetSpecialAction(false);
	InBehaviorComponent->NotifySkillAction(false);

	if (const GfPcWallJumpInfo* WallJumpInfo = PropertyComponent->GetWallJumpInfo())
	{
		if (PropertyComponent->IsPadControl())
		{
			GfSmallComQuestGimmick::Create(gmk::Type_Jump, WallJumpInfo->Id);
		}

		PropertyComponent->SetWallJumpInfo(nullptr);
	}

	PropertyComponent->MoveType = GfPcMoveType_Wall;
}

void GfComBehaviorPc::StateFieldWallJumpStart::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_climbjump_01"))
		{
			SwitchState(GfPcState_FieldWallJumpMove);
		}
	}
}

void GfComBehaviorPc::StateFieldWallJumpMove::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	const GfPcFieldWallParams* WallParams = PropertyComponent->GetWallParams();

	Elapsed = 0.0f;
	StartPos = PropertyComponent->Transform.Position;
	EndPos = PropertyComponent->GetWallJumpInfo()->TargetPosition;
	EndPos.Y -= PropertyComponent->ClimbJumpHeight;

	if (const GfEnvObstacleInfo* ClimbWallInfo = PropertyComponent->GetClimbWallInfo())
	{
		EndPos += mm::Plane::GetNormal(ClimbWallInfo->Plane) * PropertyComponent->WallClimbDistance;
	}

	float Distance = mm::Vec3::Distance(StartPos, EndPos);

	Duration = mm::Math::Max(Distance / WallParams->JumpSpeed, mm::Math::Rcp(ml::FRAME_RATE));

	float AsmDuration = 0.0f;

	AsmComponent->GetDuration(AsmComponent->GetState(), AsmDuration);
	AsmComponent->SetSpeed(AsmDuration / Duration);
}

void GfComBehaviorPc::StateFieldWallJumpMove::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	Elapsed += InUpdateInfo.ElapsedGameTime;

	PropertyComponent->Transform.Position = mm::Vec3::LerpStable(StartPos, EndPos, mm::Math::Sat(Elapsed / Duration));

	if (Elapsed >= Duration)
	{
		if (AsmComponent->IsEnd())
		{
			if (AsmComponent->ExecCommand("C_climbjump_02"))
			{
				SwitchState(GfPcState_FieldWallJumpEnd);
			}
		}
	}
}

void GfComBehaviorPc::StateFieldWallJumpEnd::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	PropertyComponent->SetLocomotion(AsmComponent->GetLocomotionTransform());

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_climbidle"))
		{
			SwitchState(GfPcState_FieldWallIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldSlide::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetSlide(true);
}

void GfComBehaviorPc::StateFieldSlide::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetSlide(false);
}

void GfComBehaviorPc::StateFieldSlideMove::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SlideSpeed = mm::Vec3::Dot(PropertyComponent->SlideDir, PropertyComponent->Velocity + (mm::Vec3::UnitY * PropertyComponent->VerticalSpeed) + (PropertyComponent->SlideDir * PropertyComponent->SlideSpeed));
	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->VerticalSpeed = 0.0f;

	InBehaviorComponent->SetGroundAnglesForMotion(mm::Quat::Pitch(mm::Math::DegToRad(45.0f)));
}

void GfComBehaviorPc::StateFieldSlideMove::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetGroundAnglesForMotion(mm::Quat::Identity);
}

void GfComBehaviorPc::StateFieldSlideMove::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsEndSlidePosture())
	{
		if (AsmComponent->ExecCommand("C_move"))
		{
			if (PropertyComponent->HasInputXY())
			{
				SwitchState(GfPcState_FieldMove);

				return;
			}
			else
			{
				SwitchState(GfPcState_FieldSlideLandBrake);

				return;
			}
		}
	}

	if (PropertyComponent->IsFallFromSlide())
	{
		if (AsmComponent->ExecCommand("C_fall"))
		{
			SwitchState(GfPcState_FieldFall);

			return;
		}
	}

	if (PropertyComponent->IsInputFlag(GfPcInput_FieldJump) and PropertyComponent->IsJumpEnable())
	{
		if (AsmComponent->ExecCommand("C_jump"))
		{
			SwitchState(GfPcState_FieldJump);

			return;
		}
	}

	PropertyComponent->UpdateMoveSlide(InUpdateInfo);
}

void GfComBehaviorPc::StateFieldSlideLandBrake::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetAsmSpeedSlideBrake();

	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldSlideLandBrake::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsFallFromSlide())
	{
		if (AsmComponent->ExecCommand("C_fall"))
		{
			SwitchState(GfPcState_FieldFall);

			return;
		}
	}

	if (PropertyComponent->IsInputFlag(GfPcInput_FieldJump) and PropertyComponent->IsJumpEnable())
	{
		if (AsmComponent->ExecCommand("C_jump"))
		{
			SwitchState(GfPcState_FieldJump);

			return;
		}
	}

	if (PropertyComponent->IsStartSlidePosture())
	{
		if (AsmComponent->ExecCommand("C_slope"))
		{
			SwitchState(GfPcState_FieldSlideMove);

			return;
		}
	}

	if (PropertyComponent->HasInputXY())
	{
		PropertyComponent->SlideSpeed = 0.0f;

		SwitchState(GfPcState_FieldMove);

		return;
	}

	if (PropertyComponent->IsSlideStop())
	{
		if (AsmComponent->ExecCommand("C_idle"))
		{
			SwitchState(GfPcState_FieldIdle);

			return;
		}
	}

	PropertyComponent->SetAsmSpeedSlideBrake();
}

void GfComBehaviorPc::StateFieldLure::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;

	TargetObjHandle = InBehaviorComponent->GetLureTargetHandle();
}

void GfComBehaviorPc::StateFieldLure::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetEnableLure(false);
}

void GfComBehaviorPc::StateFieldLure::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_idle"))
		{
			if (GfObj* TargetObj = GfObjUtil::GetObj(TargetObjHandle))
			{
				GfMsgObjLure LureMsg;

				TargetObj->ReceiveMessage(LureMsg);
			}

			SwitchState(GfPcState_FieldIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldRideOn::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetField(true);
}

void GfComBehaviorPc::StateFieldRideOn::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->SetField(false);
}

void GfComBehaviorPc::StateFieldRideOn::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	SyncMotion(InBehaviorComponent);

	while (not AsmCommandQueue.IsEmpty())
	{
		GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

		AsmComponent->ExecCommand(AsmCommandQueue.PopFront());
	}
}

bool GfComBehaviorPc::StateFieldRideOn::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldNotifyRiderEvent::MessageId:
			ProcMsgPcFieldNotifyRiderEvent(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldNotifyRiderEvent>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldRideOn::ProcMsgPcFieldNotifyRiderEvent(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldNotifyRiderEvent& InMsg)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	switch (InMsg.Type)
	{
		case GfPcRiderEventType_WallEnter:
		{
			AsmCommandQueue.PushBack("C_rideclimbidle");

			break;
		}
		case GfPcRiderEventType_WallLeave:
		{
			AsmCommandQueue.PushBack("C_ride");

			break;
		}
		case GfPcRiderEventType_Warp:
		{
			AsmCommandQueue.Clear();

			AsmComponent->SetState("S_ride");

			break;
		}
	}
}

void GfComBehaviorPc::StateFieldRideOn::SyncMotion(GfComBehaviorPc* InBehaviorComponent)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	GfObj* VehicleObj = GfObjUtil::GetObj(PropertyComponent->GetBuddyObjHandle());
	GfComAsm* VehicleAsmComponent = VehicleObj->GetAsmComponent();
	uint32 VehicleMotionType = GetVehicleMotionType(VehicleAsmComponent);
	uint32 RiderMotionType = GetRiderMotionType(AsmComponent);

	if (VehicleMotionType != RiderMotionType)
	{
		bool bStateChanged = false;

		switch (VehicleMotionType)
		{
			case 0:
			{
				bStateChanged = AsmComponent->ExecCommand("C_move_ride");

				break;
			}
			case 1:
			{
				bStateChanged = AsmComponent->ExecCommand("C_rideup_00");

				break;
			}
			case 2:
			{
				bStateChanged = AsmComponent->ExecCommand("C_rideup_01");

				break;
			}
			case 3:
			{
				bStateChanged = AsmComponent->ExecCommand("C_ridedown_00");

				break;
			}
			case 4:
			{
				bStateChanged = AsmComponent->ExecCommand("C_ridedown_01");

				break;
			}
			case 5:
			{
				bStateChanged = AsmComponent->ExecCommand("C_ridejump_00");

				break;
			}
			case 6:
			{
				bStateChanged = AsmComponent->ExecCommand("C_ridejump_02");

				break;
			}
			case 7:
			{
				bStateChanged = AsmComponent->ExecCommand("C_ridejumpdmg");

				break;
			}
			case 8:
			{
				bStateChanged = AsmComponent->ExecCommand("C_ridehighjump_00");

				break;
			}
			case 9:
			{
				bStateChanged = AsmComponent->ExecCommand("C_ridehighjump_01");

				break;
			}
			case 10:
			{
				bStateChanged = AsmComponent->ExecCommand("C_ridefall");

				break;
			}
			case 11:
			{
				bStateChanged = AsmComponent->ExecCommand("C_ridewaterhole_00");

				break;
			}
			case 12:
			{
				bStateChanged = AsmComponent->SetState("S_ridewaterhole_01");

				break;
			}
			case 13:
			{
				switch (RiderMotionType)
				{
					case 0:
					case 5:
					case 6:
					case 7:
					case 8:
					case 9:
					case 10:
					case 11:
					case 12:
						bStateChanged = AsmComponent->ExecCommand("C_ride");
						break;
				}

				break;
			}
		}

		if (bStateChanged)
		{
			AsmComponent->SetLocalTime(VehicleAsmComponent->GetLocalTime());

			AsmCommandQueue.Clear();
		}
	}

	if (VehicleMotionType == 0)
	{
		float Speed;

		if (VehicleAsmComponent->GetVariableFloat("V_speed", Speed))
		{
			AsmComponent->SetVariableFloat("V_speed", Speed);
		}
	}
}

uint32 GfComBehaviorPc::StateFieldRideOn::GetVehicleMotionType(GfComAsm* InAsmComponent)
{
	if (const char* AsmState = InAsmComponent->GetState())
	{
		if (mm::String::Equals(AsmState, "S_move"))
		{
			return 0;
		}
		else if (mm::String::Equals(AsmState, "S_uplanding_00"))
		{
			return 1;
		}
		else if (mm::String::Equals(AsmState, "S_uplanding_01"))
		{
			return 2;
		}
		else if (mm::String::Equals(AsmState, "S_downlanding_00"))
		{
			return 3;
		}
		else if (mm::String::Equals(AsmState, "S_downlanding_01"))
		{
			return 4;
		}
		else if (mm::String::Equals(AsmState, "S_jump_00") or mm::String::Equals(AsmState, "S_jump_01"))
		{
			return 5;
		}
		else if (mm::String::Equals(AsmState, "S_jump_02"))
		{
			return 6;
		}
		else if (mm::String::Equals(AsmState, "S_jumpdmg"))
		{
			return 7;
		}
		else if (mm::String::Equals(AsmState, "S_highjump_00"))
		{
			return 8;
		}
		else if (mm::String::Equals(AsmState, "S_highjump_01"))
		{
			return 9;
		}
		else if (mm::String::Equals(AsmState, "S_fall"))
		{
			return 10;
		}
		else if (mm::String::Equals(AsmState, "S_waterhole_00"))
		{
			return 11;
		}
		else if (mm::String::Equals(AsmState, "S_waterhole_01"))
		{
			return 12;
		}
	}

	return 13;
}

uint32 GfComBehaviorPc::StateFieldRideOn::GetRiderMotionType(GfComAsm* InAsmComponent)
{
	if (const char* AsmState = InAsmComponent->GetState())
	{
		if (mm::String::Equals(AsmState, "S_move_ride"))
		{
			return 0;
		}
		else if (mm::String::Equals(AsmState, "S_rideup_00"))
		{
			return 1;
		}
		else if (mm::String::Equals(AsmState, "S_rideup_01"))
		{
			return 2;
		}
		else if (mm::String::Equals(AsmState, "S_ridedown_00"))
		{
			return 3;
		}
		else if (mm::String::Equals(AsmState, "S_ridedown_01"))
		{
			return 4;
		}
		else if (mm::String::Equals(AsmState, "S_ridejump_00") or mm::String::Equals(AsmState, "S_ridejump_01"))
		{
			return 5;
		}
		else if (mm::String::Equals(AsmState, "S_ridejump_02"))
		{
			return 6;
		}
		else if (mm::String::Equals(AsmState, "S_ridejumpdmg"))
		{
			return 7;
		}
		else if (mm::String::Equals(AsmState, "S_ridehighjump_00"))
		{
			return 8;
		}
		else if (mm::String::Equals(AsmState, "S_ridehighjump_01"))
		{
			return 9;
		}
		else if (mm::String::Equals(AsmState, "S_ridefall"))
		{
			return 10;
		}
		else if (mm::String::Equals(AsmState, "S_ridewaterhole_00"))
		{
			return 11;
		}
		else if (mm::String::Equals(AsmState, "S_ridewaterhole_01"))
		{
			return 12;
		}
	}

	return 13;
}

void GfComBehaviorPc::StateFieldDead::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	bPlayMot = not mm::String::Equals(AsmComponent->GetState(), "S_downpose");

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->VerticalSpeed = 0.0f;
}

void GfComBehaviorPc::StateFieldDead::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (bPlayMot)
	{
		if (AsmComponent->IsEnd())
		{
			if (AsmComponent->ExecCommand("C_downpose"))
			{
				bPlayMot = false;
			}
		}
	}
}

bool GfComBehaviorPc::StateFieldDead::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldRelaySurvive::MessageId:
			ProcMsgPcFieldRelaySurvive(InBehaviorComponent, InSender, InMsg.As<GfMsgPcFieldRelaySurvive>());
			return true;
		case GfMsgObjNotifyHealHp::MessageId:
			ProcMsgObjNotifyHealHp(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyHealHp>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateFieldDead::ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg)
{
	if (const GfMsgObjNotifyHealHp* NotifyHealHpMsg = InMsg.SrcMsg->TryAs<GfMsgObjNotifyHealHp>())
	{
		if (NotifyHealHpMsg->HpPrev == 0)
		{
			OnAlive(InBehaviorComponent);
		}
	}
}

void GfComBehaviorPc::StateFieldDead::ProcMsgObjNotifyHealHp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyHealHp& InMsg)
{
	if (InMsg.HpPrev == 0)
	{
		OnAlive(InBehaviorComponent);

		GfMsgPcFieldRelaySurvive RelaySurviveMsg;

		RelaySurviveMsg.SrcMsg = &InMsg;

		InBehaviorComponent->SendMessageToBuddy(RelaySurviveMsg);
	}
}

void GfComBehaviorPc::StateFieldDead::OnAlive(GfComBehaviorPc* InBehaviorComponent)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	InBehaviorComponent->NotifyRevival();

	if (AsmComponent->ExecCommand("C_rise"))
	{
		SwitchState(GfPcState_FieldAlive);
	}
}

void GfComBehaviorPc::StateFieldAlive::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (AsmComponent->IsEnd())
	{
		if (AsmComponent->ExecCommand("C_idle"))
		{
			SwitchState(GfPcState_FieldIdle);
		}
	}
}

void GfComBehaviorPc::StateFieldAirDead::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	bPlayMot = mm::String::Equals(AsmComponent->GetState(), "S_down_00");

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
	PropertyComponent->VerticalSpeed = 4.3f;
}

void GfComBehaviorPc::StateFieldAirDead::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (PropertyComponent->IsLanding())
	{
		if (bPlayMot)
		{
			AsmComponent->ExecCommand("C_down_01");
		}

		AsmComponent->ExecCommand("C_dead");

		SwitchState(GfPcState_FieldDead);
	}
	else
	{
		if (bPlayMot)
		{
			if (AsmComponent->IsEnd())
			{
				if (AsmComponent->ExecCommand("C_down_01"))
				{
					bPlayMot = false;
				}
			}
		}

		PropertyComponent->UpdateMoveFall(InUpdateInfo);
	}
}

enum ExtraControlMode : uint8
{
	ExtraControlMode_None,
	ExtraControlMode_Move,
	ExtraControlMode_Brake,
	ExtraControlMode_Idle,
	ExtraControlMode_Talk,
};

void GfComBehaviorPc::StateFieldExtraControl::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	Mode = ExtraControlMode_None;

	if (const char* AsmState = AsmComponent->GetState())
	{
		if (mm::String::Equals(AsmState, "S_move"))
		{
			SetMode(InBehaviorComponent, ExtraControlMode_Move);
		}
		else if (mm::String::Equals(AsmState, "S_walkendL") or mm::String::Equals(AsmState, "S_walkendR"))
		{
			SetMode(InBehaviorComponent, ExtraControlMode_Brake);
		}
		else if (mm::String::Equals(AsmState, "S_idle"))
		{
			SetMode(InBehaviorComponent, ExtraControlMode_Idle);
		}
		else if (mm::String::Equals(AsmState, "S_talkA_02"))
		{
			SetMode(InBehaviorComponent, ExtraControlMode_Talk);
		}
	}

	PropertyComponent->AngularVelocity = 0.0f;
}

void GfComBehaviorPc::StateFieldExtraControl::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	InBehaviorComponent->SetEnableDownIk(false);
}

void GfComBehaviorPc::StateFieldExtraControl::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (Mode == ExtraControlMode_None)
	{
		SwitchState(GfPcState_FieldIdle);

		return;
	}

	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	const char* AsmState = AsmComponent->GetState();

	if (not GfGameManager::IsGmkTutorialSequenceOk())
	{
		if (not AsmState or not mm::String::Equals(AsmState, "S_talkA_02"))
		{
			if (not AsmState or not mm::String::Equals(AsmState, "S_idle"))
			{
				if (not AsmComponent->ExecCommand("C_idle"))
				{
					AsmComponent->SetState("S_idle");
				}
			}

			SwitchState(GfPcState_FieldIdle);

			return;
		}
	}

	if (Mode == ExtraControlMode_Move)
	{
		PropertyComponent->UpdateMoveBrake(InUpdateInfo);

		const GfPcFieldCommonParams* CommonParams = PropertyComponent->GetCommonParams();
		float Speed = mm::Vec3::Length(PropertyComponent->Velocity);

		if (Speed > 0.0f)
		{
			if (CommonParams->StopMotionThreshold != 0.0f and Speed <= CommonParams->StopMotionThreshold and AsmComponent->ExecCommand("C_idle"))
			{
				InBehaviorComponent->SetEnableDownIk(true);

				PropertyComponent->Velocity = mm::Vec3::Zero;

				SetMode(InBehaviorComponent, ExtraControlMode_Brake);
			}
			else
			{
				PropertyComponent->SetAsmSpeedMove();
			}
		}
		else
		{
			if (CommonParams->StopMotionThreshold != 0.0f and AsmComponent->ExecCommand("C_idle"))
			{
				SetMode(InBehaviorComponent, ExtraControlMode_Idle);
			}
			else
			{
				PropertyComponent->SetAsmSpeedMove();
			}
		}
	}
	else if (Mode == ExtraControlMode_Brake)
	{
		PropertyComponent->UpdateMoveBrake(InUpdateInfo);

		if (AsmState and mm::String::Equals(AsmState, "S_idle"))
		{
			SetMode(InBehaviorComponent, ExtraControlMode_Idle);
		}
	}
	else if (Mode == ExtraControlMode_Talk)
	{
		if (AsmState and mm::String::Equals(AsmState, "S_idle"))
		{
			SetMode(InBehaviorComponent, ExtraControlMode_Idle);
		}
	}
}

void GfComBehaviorPc::StateFieldExtraControl::SetMode(GfComBehaviorPc* InBehaviorComponent, uint32 InMode)
{
	if (Mode == InMode)
	{
		return;
	}

	if (InMode == ExtraControlMode_Idle)
	{
		GfGameManager::SetGmkTutorialMoverOk(true);
	}

	if (mm::OneOf(InMode, ExtraControlMode_Idle, ExtraControlMode_Talk))
	{
		InBehaviorComponent->SetEnableDownIk(true);
	}

	Mode = InMode;
}

void GfComBehaviorPc::StateBattleBase::OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	bChangeState = false;

	PreUpdate(InBehaviorComponent, InUpdateInfo);
	Update(InBehaviorComponent, InUpdateInfo);
	PostUpdate(InBehaviorComponent, InUpdateInfo);
}

bool GfComBehaviorPc::StateBattleBase::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgObjNotifyDamage::MessageId:
			ProcMsgObjNotifyDamage(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyDamage>());
			return true;
		case GfMsgObjNotifyDead::MessageId:
			ProcMsgObjNotifyDead(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyDead>());
			return true;
		case GfMsgObjNotifyHealHp::MessageId:
			ProcMsgObjNotifyHealHp(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyHealHp>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateBattleBase::PreUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
}

void GfComBehaviorPc::StateBattleBase::Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
}

void GfComBehaviorPc::StateBattleBase::PostUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
}

bool GfComBehaviorPc::StateBattleBase::IsActionState()
{
	return false;
}

void GfComBehaviorPc::StateBattleBase::ProcMsgObjNotifyDamage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDamage& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->NotifySufferDamage(InMsg);
}

void GfComBehaviorPc::StateBattleBase::ProcMsgObjNotifyDead(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();
	bool bFallDead = mm::OneOf(InMsg.Type, GfDeadType_FallHit, GfDeadType_FallOut);

	if (bFallDead and BattleCharacter->IsControlCharacter())
	{
		btl::BattleGlobal::SetFallDead();
	}

	if (BattleCharacter->IsForward())
	{
		InBehaviorComponent->NotifyDead(InMsg.Type, bFallDead);
	}

	BattleCharacter->NotifyDead(InMsg);

	if (BattleCharacter->IsForward())
	{
		GfMsgPcFieldRelaySurvive RelaySurviveMsg;

		RelaySurviveMsg.SrcMsg = &InMsg;

		InBehaviorComponent->SendMessageToBuddy(RelaySurviveMsg);
	}
}

void GfComBehaviorPc::StateBattleBase::ProcMsgObjNotifyHealHp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyHealHp& InMsg)
{
	if (InMsg.HpPrev == 0)
	{
		InBehaviorComponent->NotifyRevival();

		GfMsgPcFieldRelaySurvive RelaySurviveMsg;

		RelaySurviveMsg.SrcMsg = &InMsg;

		InBehaviorComponent->SendMessageToBuddy(RelaySurviveMsg);
	}
}

void GfComBehaviorPc::StateBattleBase::ChangeState(GfComBehaviorPc* InBehaviorComponent, GfPcState InState, uint32 InActionParam)
{
	if (Type == InState)
	{
		return;
	}

	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	PropertyComponent->BattleActionParam = InActionParam;

	SwitchState(InState);

	bChangeState = true;
}

bool GfComBehaviorPc::StateBattleActionBase::ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcBattleEnd::MessageId:
			ProcMsgPcBattleEnd(InBehaviorComponent, InSender, InMsg.As<GfMsgPcBattleEnd>());
			return true;
		case GfMsgObjNotifyAsmCallback::MessageId:
			ProcMsgObjNotifyAsmCallback(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyAsmCallback>());
			return true;
	}

	return false;
}

void GfComBehaviorPc::StateBattleActionBase::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	InBehaviorComponent->SetEnableFallDamage(true);

	if (Type >= GfPcState_Battle)
	{
		btl::ActionType Action = btl::ActionType_None + (Type - GfPcState_BattleStart);
		uint32 ActionParam = 0;

		if (mm::OneOf(Action, btl::ActionType_Idle, btl::ActionType_Dead))
		{
			ActionParam = PropertyComponent->BattleActionParam;
		}

		PropertyComponent->BattleActionParam = 0;

		BattleCharacter->SetAction(Action, false, ActionParam, 0.0f);
	}
}

void GfComBehaviorPc::StateBattleActionBase::PreUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->PreUpdate(InUpdateInfo);

	PropertyComponent->Velocity = mm::Vec3::Zero;
	PropertyComponent->AngularVelocity = 0.0f;
}

void GfComBehaviorPc::StateBattleActionBase::Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->Update();

	if (InUpdateInfo.ElapsedGameTime <= MM_SMALL_FLOAT)
	{
		return;
	}

	if (not BattleCharacter->IsReturnField()
		and not (BattleCharacter->IsExitBattle() and BattleCharacter->IsExitBattleForce())
		and Type != GfPcState_BattleStart)
	{
		if (GfGameManager::IsPlayEvent())
		{
			BattleCharacter->SetExitBattle(true, true);
		}
		else if (BattleCharacter->GetExternalForce().Y <= 0.0f)
		{
			bool bSink = false;

			if (BattleCharacter->IsForward()
				or (not btl::BladeChangeManager::IsRegister(InBehaviorComponent->GetObjHandle()) and not btl::ChainAttackManager::IsProc(false)))
			{
				if (PropertyComponent->WaterState == GfPcWaterState_Swim)
				{
					bSink = not BattleCharacter->IsFloating();
				}
			}

			if (bSink)
			{
				PropertyComponent->bBattleKillPlane = false;

				BattleCharacter->SetExitBattle(true, true);
			}
			else if (const GfEnvKillInfo* KillInfo = PropertyComponent->GetEnvSensor().GetKillInfo())
			{
				float PositionY = InBehaviorComponent->GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldPosition().Y;

				if (not BattleCharacter->IsLanding())
				{
					float ExternalForceY = BattleCharacter->GetExternalForce().Y;

					if (ExternalForceY < 0.0f)
					{
						PositionY += mm::Math::Min(ExternalForceY * 0.25f, -2.0f);
					}
				}

				PropertyComponent->bBattleKillPlane = PositionY <= KillInfo->Position.Y;
			}

			if (PropertyComponent->bBattleKillPlane)
			{
				if (BattleCharacter->IsControlCharacter())
				{
					BattleCharacter->SetFallOutDead();
				}
				else if (BattleCharacter->IsForward())
				{
					btl::Character* ControlBattleCharacter = btl::CharacterManager::GetControlCharacter();

					if (ControlBattleCharacter)
					{
						if (ControlBattleCharacter->IsBattle())
						{
							bool bFallOut = false;

							if (ControlBattleCharacter->IsLanding())
							{
								bFallOut = true;
							}
							else if (ControlBattleCharacter->GetPosition().Y - ControlBattleCharacter->GetLandHeight() < 5.0f)
							{
								bFallOut = true;
							}

							if (bFallOut)
							{
								if (BattleCharacter->SetFallOutDead())
								{
									PropertyComponent->bBattleKillPlane = false;
								}
							}
						}
						else
						{
							if (not BattleCharacter->IsDead())
							{
								BattleCharacter->SetExitBattle(true, true);
							}
						}
					}
					else
					{
						if (not BattleCharacter->IsDead())
						{
							BattleCharacter->SetExitBattle(true, true);
						}
					}
				}
				else if (btl::Character* BuddyBattleCharacter = BattleCharacter->GetBuddyCharacter())
				{
					bool bFallOut = false;

					if (BuddyBattleCharacter->IsLanding())
					{
						bFallOut = true;
					}
					else if (BuddyBattleCharacter->GetPosition().Y - BuddyBattleCharacter->GetLandHeight() < 5.0f)
					{
						float FallStartHeight = BuddyBattleCharacter->GetFallStartHeight();

						if (FallStartHeight == -FLT_MAX
							or (FallStartHeight - BuddyBattleCharacter->GetPosition().Y) < (BattleCharacter->GetParameter()->GetCapsuleHeight() * 2.5f))
						{
							bFallOut = true;
						}
					}

					if (bFallOut)
					{
						mm::Vec3 WarpPosition = BuddyBattleCharacter->GetPosition();

						WarpPosition.Y = BuddyBattleCharacter->GetLandHeight();

						if (BattleCharacter->SetWarp(WarpPosition, BuddyBattleCharacter->IsControlCharacter(), 2.0f))
						{
							PropertyComponent->bBattleKillPlane = false;
						}
					}
				}
			}
		}
	}

	if (BattleCharacter->IsReturnField())
	{
		ChangeState(InBehaviorComponent, GfPcState_FieldStart, 0);
	}
	else if (BattleCharacter->IsActionChanged())
	{
		ChangeState(InBehaviorComponent, GfPcState_BattleStart + (BattleCharacter->GetAction() - btl::ActionType_None), 0);

		BattleCharacter->ClearActionChanged();
	}
}

void GfComBehaviorPc::StateBattleActionBase::PostUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->PostUpdate();

	if (InUpdateInfo.ElapsedGameTime <= MM_SMALL_FLOAT)
	{
		return;
	}

	GfObjHandle ObjHandle = InBehaviorComponent->GetObjHandle();
	GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty();

	StatusProperty->bBattleCamera =
		btl::BattleGlobal::IsElementalComboDirector() or
		btl::SpAttackManager::IsCameraProc() or
		btl::ChainAttackManager::IsProc(true);

	bool bInvalidWater = false;

	if (not BattleCharacter->IsModifyMoveLanding())
	{
		bool bDiveFall = false;

		if (const GfEnvWaterInfo* WaterInfo = PropertyComponent->GetEnvSensor().GetWaterInfo())
		{
			if (BattleCharacter->GetPosition().Y <= (WaterInfo->Height + 3.0f) and not BattleCharacter->IsLanding())
			{
				bDiveFall = true;
			}
		}

		if (not bDiveFall)
		{
			if (BattleCharacter->IsAttackAction(BattleCharacter->GetAction(), false)
				or btl::BladeChangeManager::IsRegister(ObjHandle)
				or (BattleCharacter->IsBlade() and btl::BladeArtsManager::IsRegister(ObjHandle))
				or btl::SpAttackManager::IsRegister(ObjHandle))
			{
				bInvalidWater = true;
			}
		}
	}

	PropertyComponent->SetInvalidWater(bInvalidWater);

	if (BattleCharacter->IsTargetChange())
	{
		GfObjHandle TargetObjHandle;

		if (BattleCharacter->IsForward())
		{
			TargetObjHandle = BattleCharacter->GetTargetObjHandle();
		}
		else
		{
			TargetObjHandle = BattleCharacter->GetAttackTargetObjHandle();

			if (not TargetObjHandle)
			{
				TargetObjHandle = BattleCharacter->GetBuddyTargetObjHandle();
			}
		}

		if (TargetObjHandle != PropertyComponent->GetTargetProperty()->ObjHandle)
		{
			InBehaviorComponent->SetTarget(TargetObjHandle);
		}
	}

	bool bLocomotion = true;

	if (BattleCharacter->IsWarp())
	{
		fw::Transform& Transform = InBehaviorComponent->GetObj()->GetTransformComponent()->GetRootFrame()->MakeWorldTransform();

		Transform.Position = BattleCharacter->GetWarpPosition();

		if (BattleCharacter->IsWarpRotation())
		{
			Transform.Rotation = BattleCharacter->GetWarpRotation();

			mm::Vec3 Direction = btl::Utility::GetPostureDirection(Transform.Rotation);

			BattleCharacter->TurnToDirection(Direction, true, false);

			bLocomotion = false;
		}
		else
		{
			Transform.Rotation = mm::Quat::Mul(Transform.Rotation, mm::Quat::Yaw(BattleCharacter->GetAngularVelocity()));
		}

		PropertyComponent->SetWarp(BattleCharacter->IsWarpBattle() ? GfPcWarpType_Battle : GfPcWarpType_Normal, Transform);

		if (BattleCharacter->IsControlCharacter())
		{
			GfGamePlayerCamera::ResetCameraBattleWarp();
		}

		BattleCharacter->ResetWarp(true);
	}
	else
	{
		float AngularVelocity = BattleCharacter->GetAngularVelocityPerSec();
		mm::Vec3 LinearVelocity = BattleCharacter->GetLinearVelocityPerSec();

		PropertyComponent->Velocity = mm::Vec3::VecXZ(LinearVelocity);
		PropertyComponent->AngularVelocity = AngularVelocity;
		PropertyComponent->VerticalSpeed = LinearVelocity.Y;
		PropertyComponent->bBattleNotLanding = not BattleCharacter->IsLanding();
	}

	if (bLocomotion and BattleCharacter->IsLocomotionRotation())
	{
		fw::Transform LocomotionTransform = fw::Transform::Identity;

		LocomotionTransform.Rotation = BattleCharacter->GetLocomotionRotation();

		PropertyComponent->SetLocomotion(LocomotionTransform);
	}

	PropertyComponent->SetGravity(BattleCharacter->IsEnableGravity());
	PropertyComponent->SetNoSlide(not BattleCharacter->IsSlide(true));
	InBehaviorComponent->SetEnableFallDistanceChecker(not BattleCharacter->IsLanding());

	if (BattleCharacter->IsControlCharacterGroup())
	{
		if (btl::BladeArtsManager::IsRegister(ObjHandle) or btl::SpAttackManager::IsRegister(ObjHandle))
		{
			float BattleSpeed = btl::BattleGlobal::GetPlaySpeed();

			if (BattleSpeed > MM_SMALL_FLOAT and PropertyComponent->BattleSpeed != BattleSpeed)
			{
				float LipSyncSpeed = 1.0f / BattleSpeed;

				if (LipSyncSpeed > 1.0f)
				{
					LipSyncSpeed = ((LipSyncSpeed - 1.0f) * 0.5f) + 1.0f;
				}

				InBehaviorComponent->SetLipSyncSpeed(LipSyncSpeed);

				PropertyComponent->BattleSpeed = BattleSpeed;
			}
		}
		else if (PropertyComponent->BattleSpeed != 1.0f)
		{
			InBehaviorComponent->SetLipSyncSpeed(1.0f);

			PropertyComponent->BattleSpeed = 1.0f;
		}
	}

	btl::AnimationType Animation = BattleCharacter->GetAnimation();
	bool bLookIk = false;

	switch (Animation)
	{
		case btl::AnimationType_WeaponInIdle:
		case btl::AnimationType_MoveForward:
		case btl::AnimationType_MoveBackward:
		case btl::AnimationType_Run:
		case btl::AnimationType_TurnLeft:
		case btl::AnimationType_TurnLeftBig:
		case btl::AnimationType_TurnRight:
		case btl::AnimationType_TurnRightBig:
		case btl::AnimationType_BladeSupport:
		case btl::AnimationType_BladeGuard:
		case btl::AnimationType_SendPower:
		case btl::AnimationType_SendPowerEnd:
			bLookIk = true;
			break;
	}

	bool bSpineIk = mm::OneOf(Animation, btl::AnimationType_WeaponInIdle, btl::AnimationType_Run);
	bool bDownIk = BattleCharacter->IsLanding()
		and BattleCharacter->IsEnableGravity()
		and mm::OneOf(Animation, btl::AnimationType_WeaponOutIdle, btl::AnimationType_WeaponInIdle);

	InBehaviorComponent->SetEnableLookIk(bLookIk);
	InBehaviorComponent->SetEnableSpineIk(bSpineIk);
	InBehaviorComponent->SetEnableDownIk(bDownIk);

	float SpikeIkPitch;
	float SpineIkYaw;
	btl::CharacterIKState SpineIkState = BattleCharacter->GetIKData(SpikeIkPitch, SpineIkYaw);

	if (SpineIkState == btl::CharacterIKState_JustOn)
	{
		InBehaviorComponent->SetEnableSpineRotate(true, 0.5f);
	}
	else if (SpineIkState == btl::CharacterIKState_JustOff)
	{
		InBehaviorComponent->SetEnableSpineRotate(false, 0.5f);
	}

	if (SpineIkState != btl::CharacterIKState_Off)
	{
		InBehaviorComponent->SetSpineRotateAngles(SpikeIkPitch, SpineIkYaw);
	}
}

bool GfComBehaviorPc::StateBattleActionBase::IsActionState()
{
	return true;
}

void GfComBehaviorPc::StateBattleActionBase::ProcMsgPcBattleEnd(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, const GfMsgPcBattleEnd& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->SetExitBattle(true, false);
}

void GfComBehaviorPc::StateBattleActionBase::ProcMsgObjNotifyAsmCallback(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, const GfMsgObjNotifyAsmCallback& InMsg)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->AsmCallback(InMsg);
}

void GfComBehaviorPc::StateBattle::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	PropertyComponent->Flags.Set(GfComPropertyPcFlag_Battle);

	bool bFieldReaction = false;

	if (PropertyComponent->BattleStartCondition == GfPcBattleStartCondition_Reaction
		and PropertyComponent->BattleStartReactionType != btl::ReactionType_None
		and PropertyComponent->BattleStartReactionLevel != 0)
	{
		bFieldReaction = true;
	}

	BattleCharacter->NotifyBattleStart(bFieldReaction);

	InBehaviorComponent->SetEnableAgentBattle(true);

	if (InBehaviorComponent->GetObjHandle() == btl::Utility::GetLeader())
	{
		if (not BattleCharacter->IsFieldReaction())
		{
			btl::BattleGlobal::SetAutoCamera(PropertyComponent->GetTarget() != GfObjHandle());
		}
	}

	PropertyComponent->bBattleKillPlane = false;

	GfObjAcc ObjAcc(InBehaviorComponent->GetObjHandle());

	ObjAcc.SetFlag(GfObjFlag_ModelCameraClip, false);
}

void GfComBehaviorPc::StateBattle::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	PropertyComponent->SetInvalidWater(false);

	BattleCharacter->NotifyBattleEnd();

	InBehaviorComponent->SetEnableAgentBattle(false);
	InBehaviorComponent->SetEnableGravity(true);

	if (InBehaviorComponent->GetObjHandle() == btl::Utility::GetLeader())
	{
		btl::BattleGlobal::SetAutoCamera(false);
	}

	InBehaviorComponent->SetEnableFallDistanceChecker(false);
	InBehaviorComponent->SetEnableSpineRotate(false, 0.2f);
	InBehaviorComponent->SetSpineRotateAngles(0.0f, 0.0f);

	PropertyComponent->BattleSpeed = 1.0f;

	InBehaviorComponent->SetLipSyncSpeed(1.0f);

	PropertyComponent->Flags.Clear(GfComPropertyPcFlag_Battle);
	PropertyComponent->Flags.Clear(GfComPropertyPcFlag_NoSlide);
	PropertyComponent->bBattleNotLanding = false;
	PropertyComponent->StatusProperty->bBattleCamera = false;

	GfObjAcc ObjAcc(InBehaviorComponent->GetObjHandle());

	ObjAcc.SetFlag(GfObjFlag_ModelCameraClip, true);

	if (BattleCharacter->IsWarp())
	{
		fw::Transform& Transform = InBehaviorComponent->GetObj()->GetTransformComponent()->GetRootFrame()->MakeWorldTransform();

		Transform.Position = BattleCharacter->GetWarpPosition();

		if (BattleCharacter->IsWarpRotation())
		{
			Transform.Rotation = BattleCharacter->GetWarpRotation();

			mm::Vec3 Direction = btl::Utility::GetPostureDirection(Transform.Rotation);

			BattleCharacter->TurnToDirection(Direction, true, false);
		}
		else
		{
			Transform.Rotation = mm::Quat::Mul(Transform.Rotation, mm::Quat::Yaw(BattleCharacter->GetAngularVelocity()));
		}

		PropertyComponent->SetWarp(BattleCharacter->IsWarpBattle() ? GfPcWarpType_Battle : GfPcWarpType_Normal, Transform);

		if (BattleCharacter->IsControlCharacter())
		{
			GfGamePlayerCamera::ResetCameraBattleWarp();
		}

		BattleCharacter->ResetWarp(false);
	}
}

void GfComBehaviorPc::StateBattle::Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	if (InBehaviorComponent->GetObjHandle() == btl::Utility::GetLeader())
	{
		if (BattleCharacter->IsFieldReaction())
		{
			btl::BattleGlobal::SetAutoCamera(false);
		}
		else if (PropertyComponent->IsInputFlag(GfPcInput_ChangeCameraMode))
		{
			if (GfGamePlayerCamera::IsManual())
			{
				btl::BattleGlobal::SetAutoCamera(PropertyComponent->GetTarget() != GfObjHandle());
			}
		}
		else if (btl::BattleGlobal::IsAutoCamera())
		{
			btl::BattleGlobal::SetAutoCamera(not GfGamePlayerCamera::IsManual());
		}
	}
}

void GfComBehaviorPc::StateBattleStart::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	GfObjUtil::SetEnableEyeBlink(InBehaviorComponent->GetObjHandle(), false);

	StateBattleActionBase::OnEnter(InBehaviorComponent, InPrevState);

	GfDataObjAcc DataAcc(InBehaviorComponent->GetObjHandle());

	BattleCharacter->SetWeaponType(DataAcc.GetWeaponTypeId());
}

void GfComBehaviorPc::StateBattleStart::Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	StateBattleActionBase::Update(InBehaviorComponent, InUpdateInfo);

	if (not bChangeState)
	{
		switch (PropertyComponent->BattleStartCondition)
		{
			case GfPcBattleStartCondition_DrawWeapon:
				ChangeState(InBehaviorComponent, GfPcState_BattlePutOutWeapon, 0);
				break;
			case GfPcBattleStartCondition_Idle:
				ChangeState(InBehaviorComponent, GfPcState_BattleIdle, 1);
				break;
			case GfPcBattleStartCondition_Dead:
				ChangeState(InBehaviorComponent, GfPcState_BattleDead, 1);
				break;
			case GfPcBattleStartCondition_Reaction:
				ChangeState(InBehaviorComponent, GfPcState_BattleIdle, BTL_ACTION_PARAM_REACT(PropertyComponent->BattleStartReactionType, PropertyComponent->BattleStartReactionLevel));
				break;
		}
	}
}

void GfComBehaviorPc::StateBattleDead::OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState)
{
	bNotify = false;

	StateBattleActionBase::OnEnter(InBehaviorComponent, InPrevState);
}

void GfComBehaviorPc::StateBattleDead::OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState)
{
	bNotify = false;

	StateBattleActionBase::OnLeave(InBehaviorComponent, InNextState);
}

void GfComBehaviorPc::StateBattleDead::Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	StateBattleActionBase::Update(InBehaviorComponent, InUpdateInfo);

	if (not bNotify)
	{
		if (BattleCharacter->IsControlCharacter())
		{
			if (btl::BattleGlobal::IsGameOver() and btl::Utility::IsEnableDeadSequence())
			{
				InBehaviorComponent->NotifyDead(GfDeadType_Battle, true);

				bNotify = true;
			}
		}
		else
		{
			bNotify = true;
		}
	}
}
