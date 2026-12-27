#include "GfComBehaviorEnemy.h"

#include "GfAppendHandles.h"
#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_FLD_ENActMove.h"
#include "GfBdat_FLD_EnemyPop.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfBdat_RSC_En.h"
#include "GfComAsm.h"
#include "GfComCollider.h"
#include "GfComEnvSensor.h"
#include "GfComModel.h"
#include "GfComPropertyEnemy.h"
#include "GfComTransform.h"
#include "GfDataMenu.h"
#include "GfDataObjAcc.h"
#include "GfFieldEnemySensor.h"
#include "GfFootstepPlugin.h"
#include "GfGameInsideBattleLock.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameUtil.h"
#include "GfManager.h"
#include "GfMenuCallContext.h"
#include "GfMenuObjTargetInfo.h"
#include "GfMessage.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjPropertyEnemy.h"
#include "GfObjSetupEnemy.h"
#include "GfObjUtil.h"
#include "GfSaveData.h"
#include "GfSmallComCharDead.h"
#include "GfSmallComDestroyGameObj.h"

#include "anm/Transform.h"

#include "bdat/Sheet.h"

#include "btl/BalanceAccess.h"
#include "btl/BattleChallengeManager.h"
#include "btl/BattleGlobal.h"
#include "btl/ChainAttackManager.h"
#include "btl/Character.h"
#include "btl/CharacterManager.h"
#include "btl/DataManager.h"
#include "btl/SpAttackManager.h"
#include "btl/UIManager.h"
#include "btl/Utility.h"

#include "fw/ColiMoveObj.h"
#include "fw/ColiObj.h"
#include "fw/ColiQuery.h"
#include "fw/NaviManager.h"
#include "fw/NaviUtil.h"
#include "fw/ParamList.h"

#include "gmk/Obj.h"
#include "gmk/ObjBattleLock.h"
#include "gmk/ObjEnemy.h"
#include "gmk/ObjRoutedEnemy.h"
#include "gmk/ObjRoutedEnemyPoint.h"
#include "gmk/ObjRoutePoint.h"
#include "gmk/ObjSalvageLocator.h"
#include "gmk/ObjSquadLeader.h"
#include "gmk/Set.h"
#include "gmk/Squad.h"
#include "gmk/Util.h"

#include "navi/AccUtil.h"
#include "navi/Obj.h"

GfComBehaviorEnemy::GfComBehaviorEnemy()
	: StateMachine(fw::Mem_Proc)
{
}

GfComBehaviorEnemy::~GfComBehaviorEnemy()
{
}

bool GfComBehaviorEnemy::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcGetLookPoint::MessageId:
			ProcMsgPcGetLookPoint(InSender, InMsg.As<GfMsgPcGetLookPoint>());
			return true;
		case GfMsgObjNotifyDamage::MessageId:
			ProcMsgObjNotifyDamage(InSender, InMsg.As<GfMsgObjNotifyDamage>());
			return true;
		case GfMsgObjNotifyDead::MessageId:
			ProcMsgObjNotifyDead(InSender, InMsg.As<GfMsgObjNotifyDead>());
			return true;
		case GfMsgObjLure::MessageId:
			ProcMsgObjLure(InSender, InMsg.As<GfMsgObjLure>());
			return true;
		case GfMsgObjGetVelocity::MessageId:
			ProcMsgObjGetVelocity(InSender, InMsg.As<GfMsgObjGetVelocity>());
			return true;
	}

	return GfComBehavior::ReceiveMessage(InSender, InMsg);
}

void GfComBehaviorEnemy::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyEnemy* PropertyComponent = GetObj()->GetPropertyEnemyComponent();
	GfComEnvSensor* EnvSensorComponent = GetObj()->GetEnvSensorComponent();

	if (GfGameUtil::IsGameObjWait(GetObjHandle()))
	{
		UpdateNaviMeshObj(InUpdateInfo.ElapsedGameTime);

		EnvSensorComponent->SetEnableSensor(false);

		return;
	}

	EnvSensorComponent->SetEnableSensor(true);
	PropertyComponent->Flush();

	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();
	bool bBattle = false;
	bool bDead = false;

	if (GfObjPropertyCharacter* PropertyCharacter = GfObjUtil::GetPropertyCharacter(GetObjHandle()))
	{
		bBattle = PropertyCharacter->bBattle;
		bDead = PropertyCharacter->Hp == 0;
	}

	GfObjAcc ObjAcc(GetObjHandle());
	bool bMoveTurn = false;
	bool bAngry = BattleCharacter and BattleCharacter->IsAngry();

	if (not bBattle and (not bDead or ObjAcc.IsEnemyBlade()))
	{
		UpdateField(InUpdateInfo);

		if ((bEnableTarget and BattleChangeElapsed >= BattleChangeDelay and (EnemySensor.IsDetect() or EnemySensor.IsGenusLink())) or bAngry)
		{
			if (mm::OneOf(StateMachine.GetState(), GfEnemyState_FieldIdleSpecialA, GfEnemyState_FieldIdleSpecialB) or bLanded)
			{
				bChangeBattleAfterIdle = true;
			}

			if (bAngry)
			{
				DrawElapsed = DrawDuration;
			}
		}

		UpdateInvincible();

		bMoveTurn = true;
	}

	if (bDead)
	{
		if (MenuCallContext)
		{
			GfDataObjAcc DataAcc(GetObjHandle());

			if (RSC_En_NoVanish(DataAcc.GetEnemyResourceId()))
			{
				DisposeMenuObj();
			}
		}
	}

	UpdateBattleLock(bBattle);

	StateMachine.Update(InUpdateInfo);
	PluginManager.Update(InUpdateInfo);

	if (bChangeBattleAfterIdle)
	{
		ExtractLocomotion();
	}

	if (PropertyComponent->IsFieldDeadCondMatched())
	{
		if (bBattle and BattleCharacter)
		{
			if (BattleCharacter->SetFallOutDead())
			{
				GfMsgObjNotifyDead NotifyDeadMsg;

				NotifyDeadMsg.Type = GfDeadType_FallOut;

				GetObj()->ReceiveMessage(NotifyDeadMsg);

				GfSmallComCharDead::Create(GetObjHandle(), NotifyDeadMsg);
			}
		}
		else
		{
			GfSmallComDestroyGameObj::Create(GetObjHandle());
		}
	}

	if (not bBattle)
	{
		if (CanChangeBattleWithoutDelay())
		{
			if (DrawElapsed >= DrawDuration)
			{
				SetState(GfEnemyState_Battle);

				if (GfGameManager::IsBattle())
				{
					btl::BattleGlobal::NotifyLinkJoinBattle(GetObjHandle());
				}
			}
			else
			{
				DrawElapsed += InUpdateInfo.ElapsedGameTime;
			}
		}

		if (bMoveTurn)
		{
			ApplyVelocity(InUpdateInfo.ElapsedGameTime);

			ExecCmdTurn.Update(InUpdateInfo.ElapsedGameTime);
		}
	}

	UpdatePitchRoll(InUpdateInfo);

	fw::ReferenceFrame* Frame = GetObj()->GetTransformComponent()->GetFrame();

	Undulator.Update(Frame, true);

	Frame->SetWorldRotation(mm::Quat::Normalize(Frame->GetWorldRotation()));

	const GfEnvSensor& EnvSensor = GetObj()->GetEnvSensorComponent()->GetSensor();

	Damage.Update(GetObjHandle(), EnvSensor.IsWater() ? EnvSensor.GetWaterInfo()->DamageId : NO_INDEX, InUpdateInfo.ElapsedGameTime);

	UpdateWeaponDisp();

	if (bBattle)
	{
		if (GfGameInsideBattleLock::IsActive())
		{
			GetColiObj()->SetAccurateOnce();
		}
	}

	PropertyComponent->WriteBack();
}

void GfComBehaviorEnemy::ProcAsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
	GfMsgObjNotifyAsmCallback NotifyAsmCallbackMsg;

	NotifyAsmCallbackMsg.Notify = InData.Notify;

	GfEnemyStateEvent StateEvent;

	StateEvent.Sender = GetObj();
	StateEvent.Message = &NotifyAsmCallbackMsg;

	StateMachine.ExecEvent(StateEvent);
}

void GfComBehaviorEnemy::Cleanup()
{
	DisposeField();
	DisposeFsm();
	DisposeMenuObj();

	PluginManager.Cleanup();

	mm::SafeRelease(LookPointFrame);
}

void GfComBehaviorEnemy::Setup()
{
	GfObjSetupEnemy* ObjSetup = GetObjSetup();

	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		AsmComponent->SetCallback(GfAsmNotifyLayer_System, GF_ASM_NOTIFY_NAME_SYSTEM, GfAsmCallback(this, &GfComBehavior::AsmCallback));
		AsmComponent->SetCallback(GfAsmNotifyLayer_Field, GF_ASM_NOTIFY_NAME_FIELD_ENEMY, GfAsmCallback(this, &GfComBehaviorEnemy::AsmCallbackField));
		AsmComponent->SetCallback(GfAsmNotifyLayer_Battle, GF_ASM_NOTIFY_NAME_BATTLE_ENEMY, GfAsmCallback(this, &GfComBehaviorEnemy::AsmCallbackBattle));
	}

	const char* LookPointBoneName = RSC_En_SearchBaseBone(ObjSetup->Id);

	if (mm::String::IsNullOrEmpty(LookPointBoneName))
	{
		LookPointBoneName = "JU_spA";
	}

	LookPointFrame = GetObj()->GetModelComponent()->CreateBoneFrame(LookPointBoneName);

	if (not LookPointFrame)
	{
		LookPointFrame = GetObj()->GetTransformComponent()->GetFrame();
	}

	PluginManager.BeginSetup(this, 4);
	PluginManager.RegisterPlugin<GfFootstepPlugin>(true);
	PluginManager.EndSetup();
	PluginManager.SetPluginActive<GfFootstepPlugin>(true);

	if (GfDataObjAcc(GetObjHandle()).IsEnableTarget())
	{
		CreateMenuObj();
	}

	DrawDuration = CHR_EnArrange_DrawWait(GetArrangeId());
	DrawElapsed = 0.0f;

	CreateFsm();

	GfFieldUndulatorParams UndulatorParams;

	UndulatorParams.ArrangeId = GetArrangeId();
	UndulatorParams.ColiSizeMin = GetCollisionRadius() * 2.0f;

	Undulator.Create(UndulatorParams);
	Undulator.Update(GetObj()->GetTransformComponent()->GetFrame(), false);

	CreateField();

	if (GfObjAcc(GetObjHandle()).IsEnemyBlade())
	{
		StateMachine.SetState(GfEnemyState_FieldBlade);
	}

	if (const GfEnemyData* EnemyData = GetEnemyData())
	{
		if (EnemyData->Flags & GfEnemyDataFlag_FieldDamage)
		{
			GfFieldDamageParams FieldDamageParams;

			FieldDamageParams.bApplyDamage = true;

			Damage.Create(FieldDamageParams);
		}
	}

	UpdateInvincible();

	HideWeaponBitmap.Clear();
	ShowWeaponBitmap.Clear();

	if (GfObjUtil::GetId(GetObjHandle()) == GfEnemyArrangeId_Benkei)
	{
		HideWeaponBitmap.Set(GF_HAND_LEFT);
	}

	UpdateWeaponDisp();
}

void GfComBehaviorEnemy::CreateFsm()
{
	DisposeFsm();

	StateMachine.BeginSetup(this, GfEnemyState_COUNT);
	StateMachine.AddState<StateBattle>(GfEnemyState_Battle);
	StateMachine.AddState<StateFieldIdle>(GfEnemyState_FieldIdle);
	StateMachine.AddState<StateFieldIdle>(GfEnemyState_FieldIdleUniqueA);
	StateMachine.AddState<StateFieldIdle>(GfEnemyState_FieldIdleUniqueB);
	StateMachine.AddState<StateFieldIdle>(GfEnemyState_FieldIdleSpecialA);
	StateMachine.AddState<StateFieldIdle>(GfEnemyState_FieldIdleSpecialB);
	StateMachine.AddState<StateFieldSpawn>(GfEnemyState_FieldSpawnBelow);
	StateMachine.AddState<StateFieldSpawn>(GfEnemyState_FieldSpawnAbove);
	StateMachine.AddState<StateFieldAreaMove>(GfEnemyState_FieldAreaMoveWalk);
	StateMachine.AddState<StateFieldMove>(GfEnemyState_FieldMoveWalk);
	StateMachine.AddState<StateFieldAreaMove>(GfEnemyState_FieldAreaMoveRun);
	StateMachine.AddState<StateFieldMove>(GfEnemyState_FieldMoveRun);
	StateMachine.AddState<StateFieldHome>(GfEnemyState_FieldHome);
	StateMachine.AddState<StateFieldSquadMember>(GfEnemyState_FieldSquadMember);
	StateMachine.AddState<StateFieldBlade>(GfEnemyState_FieldBlade);
	StateMachine.EndSetup();
}

void GfComBehaviorEnemy::DisposeFsm()
{
	StateMachine.Cleanup();
}

void GfComBehaviorEnemy::CreateField()
{
	GfObjSetupEnemy* ObjSetup = GetObjSetup();

	mm::Vec3 BoundsMin;
	mm::Vec3 BoundsMax;

	if (GetObj()->GetColliderComponent()->GetColiObj(0)->GetAABB(BoundsMin, BoundsMax))
	{
		GoalAcceptanceRadius = mm::Vec3::LengthXZ(BoundsMax - BoundsMin) * 0.5f;
		GoalAcceptanceHeight = BoundsMax.Y - BoundsMin.Y;
	}
	else
	{
		GoalAcceptanceRadius = RSC_En_CharColli(ObjSetup->Id);
		GoalAcceptanceHeight = GoalAcceptanceRadius * 2.0f;
	}

	GoalAcceptanceRadius = mm::Math::Max(GoalAcceptanceRadius, 1.0f);
	GoalAcceptanceHeight = mm::Math::Max(GoalAcceptanceHeight, 2.0f);
	ActType = GetEnemyData()->ActType;

	gmk::Obj* GmkObj = GetGmkObj();

	GoalPosition = ObjSetup->Position;

	if (ObjSetup->ActMoveId)
	{
		AreaMoveDirChance = FLD_ENActMove_Dir_Per(ObjSetup->ActMoveId);
		MoveLineAngleThreshold = mm::Math::DegToRad(FLD_ENActMove_Dir_Line(ObjSetup->ActMoveId));
		MoveCurveAngleThreshold = mm::Math::DegToRad(FLD_ENActMove_Dir_Curve(ObjSetup->ActMoveId));
		AreaMoveDistMin = FLD_ENActMove_Dis_Min(ObjSetup->ActMoveId);
		AreaMoveDistMax = FLD_ENActMove_Dis_Max(ObjSetup->ActMoveId);
		MoveParamIndex = FLD_ENActMove_fldEne_Param(ObjSetup->ActMoveId);
	}

	if (GmkObj)
	{
		uint32 GmkId = GmkObj->GetId();

		if (const bdat::Sheet* GmkSheet = GmkObj->GetSheet())
		{
			PartyType = FLD_EnemyPop_party_flag(GmkId, GmkSheet);

			if (GmkSheet->GetProperty("noNaviMesh"))
			{
				bNoNaviMesh = FLD_EnemyPop_noNaviMesh(GmkId, GmkSheet);
			}
		}
	}

	if (not bNoNaviMesh)
	{
		bNoNaviMesh = CHR_EnArrange_NoNaviMesh(ObjSetup->ArrangeId);
	}

	if (GmkObj)
	{
		if (IsParty())
		{
			if (GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(GetObjHandle()))
			{
				PropertyEnemy->PartyGmkObjId = GmkObj->GetId();
			}
		}
	}

	CreateNaviMeshObj();
	CreateSquadNavi();
	CreateSensor();

	GfEnemyFieldMoveSpeedParams MoveSpeedParams;

	MoveSpeedParams.ObjHandle = GetObjHandle();

	MoveSpeed.Create(MoveSpeedParams);

	GfFieldLocalSteerParams LocalSteerParams;

	LocalSteerParams.ObjHandle = GetObjHandle();
	LocalSteerParams.DistanceHorz = GoalAcceptanceRadius * 1.5f;
	LocalSteerParams.DistanceVert = GoalAcceptanceHeight * 0.5f;

	if (SquadNavi.GetSquad())
	{
		LocalSteerParams.IgnoreCallback.Bind(this, &GfComBehaviorEnemy::IsLocalSteerIgnore);
	}

	LocalSteer.Create(LocalSteerParams);

	if (gmk::RouteNavi* GmkRouteNavi = GetGmkRouteNavi())
	{
		GmkRouteNavi->SetAcceptanceRadius(GoalAcceptanceRadius);
		GmkRouteNavi->SetAcceptanceHeight(GoalAcceptanceHeight);
		GmkRouteNavi->Update(GetPosition());

		GoalPosition = GmkRouteNavi->GetGoalPosition();

		if (ObjSetup->Race == GfRace_Bird and ObjSetup->ActMoveId > 0)
		{
			GfFieldPitchRollParams PitchRollParams;

			PitchRollParams.ObjHandle = GetObjHandle();
			PitchRollParams.bPitchUp = FLD_ENActMove_actMove_Atr(ObjSetup->ActMoveId) & GfEnemyMoveFlag_PitchUp;
			PitchRollParams.bPitchDown = FLD_ENActMove_actMove_Atr(ObjSetup->ActMoveId) & GfEnemyMoveFlag_PitchDown;
			PitchRollParams.bRoll = FLD_ENActMove_actMove_Atr(ObjSetup->ActMoveId) & GfEnemyMoveFlag_Roll;

			PitchRoll.Create(PitchRollParams);
		}
	}

	switch (ActType)
	{
		case GfEnemyActType_Walk:
		case GfEnemyActType_Wade:
			bGravity = true;
			break;
		case GfEnemyActType_Float:
		case GfEnemyActType_Fly:
			bGravity = false;
			break;
	}

	BattleChangeDelay = ObjSetup->BattleDelay;
	BattleChangeElapsed = 0.0f;
}

void GfComBehaviorEnemy::DisposeField()
{
	PitchRoll.Dispose();
	LocalSteer.Dispose();
	MoveSpeed.Dispose();

	DisposeSensor();
	DisposeSquadNavi();
	DisposeNaviMeshObj();
}

void GfComBehaviorEnemy::UpdateField(const fw::UpdateInfo& InUpdateInfo)
{
	Velocity.X = 0.0f;
	Velocity.Z = 0.0f;

	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		if (not ColiObj->TestAttr(fw::ColiObjAttr_Landing) and ColiObj->GetType() == fw::ColiObjType_Movable and bGravity)
		{
			Velocity.Y -= InUpdateInfo.ElapsedGameTime * 9.8f;
		}
		else
		{
			Velocity.Y = 0.0f;
		}
	}
	else
	{
		Velocity.Y = 0.0f;
	}

	AngularVelocity = 0.0f;

	UpdateNaviMeshObj(InUpdateInfo.ElapsedGameTime);
	UpdateSensor();

	MoveSpeed.Update(InUpdateInfo.ElapsedGameTime);
	LocalSteer.Update(InUpdateInfo.ElapsedGameTime);

	if (BattleChangeElapsed < BattleChangeDelay)
	{
		BattleChangeElapsed += InUpdateInfo.ElapsedGameTime;
	}

	GfObjAcc ObjAcc(GetObjHandle());

	if (GfObj* Obj = ObjAcc.GetObj())
	{
		if (not GfGameManager::IsControlFree() or ObjAcc.IsEnemyBlade())
		{
			bReturnHome = false;
		}
		else
		{
			GfComPropertyEnemy* PropertyComponent = Obj->GetPropertyEnemyComponent();
			float WaterHeight;
			bool bWater = PropertyComponent->GetWaterHeight(WaterHeight);
			float ChestHeight = PropertyComponent->GetChestHeight();

			if (ActType == GfEnemyActType_Walk)
			{
				bReturnHome = bWater;
			}
			else if (ActType == GfEnemyActType_Float)
			{
				bReturnHome = not bWater;

				if (WaterHeight < ChestHeight)
				{
					bGravity = true;
				}
				else
				{
					bGravity = false;
					Velocity.Y = (WaterHeight - ChestHeight) * 0.1f;
				}
			}
			else if (ActType == GfEnemyActType_Wade)
			{
				if (bWater)
				{
					bReturnHome = WaterHeight > ChestHeight;
				}
				else
				{
					bReturnHome = false;
				}
			}
		}
	}

	if (ObjAcc.IsEnemyBlade())
	{
		GfComPropertyEnemy* PropertyComponent = GetObj()->GetPropertyEnemyComponent();
		btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

		if (btl::Character* DriverBattleCharacter = BattleCharacter->GetBuddyCharacter())
		{
			if (DriverBattleCharacter->IsBattle())
			{
				SetState(GfEnemyState_Battle);
			}
		}
	}

	if (StateMachine.GetState() != GfEnemyState_FieldHome and bReturnHome)
	{
		StateMachine.SetState(GfEnemyState_FieldHome);
	}
}

void GfComBehaviorEnemy::CreateNaviMeshObj()
{
	DisposeNaviMeshObj();

	if (ActType != GfEnemyActType_Fly and not bNoNaviMesh)
	{
		NaviObj = fw::NaviManager::Get().CreateObj();

		if (NaviObj)
		{
			NaviObj->SetLodIndex(0);
			NaviObj->SetActive(true);
		}
	}
}

void GfComBehaviorEnemy::DisposeNaviMeshObj()
{
	fw::NaviManager::Get().ReleaseObj(NaviObj);

	NaviObj = nullptr;
}

void GfComBehaviorEnemy::UpdateNaviMeshObj(float InDeltaTime)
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

	if (IsArrivedToGoal())
	{
		return;
	}

	NaviObj->SetStartPos(GetPosition());
	NaviObj->SetEndPos(GoalPosition);
	NaviObj->SetMoveSpeed(MoveSpeed.GetSpeedMps() * InDeltaTime);
}

void GfComBehaviorEnemy::CreateMenuObj()
{
	DisposeMenuObj();

	MenuCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuTargetInfoOpenEnemyParams OpenParams;

	OpenParams.ObjHandle = GetObjHandle();
	OpenParams.Offset = GfDataMenu::GetMenuOffset(GfGameUtil::GetUIOffsetId(GetObjHandle()));

	GfMenuObjTargetInfo::OpenEnemy(MenuCallContext, OpenParams);
}

void GfComBehaviorEnemy::DisposeMenuObj()
{
	if (MenuCallContext)
	{
		GfMenuObjTargetInfo::Close(MenuCallContext);

		mm::SafeRelease(MenuCallContext);
	}
}

void GfComBehaviorEnemy::CreateSensor()
{
	GfFieldEnemySensorParams Params;

	Params.ObjHandle = GetObjHandle();
	Params.ResourceId = GfDataObjAcc(GetObjHandle()).GetEnemyResourceId();
	Params.ArrangeId = GetArrangeId();

	if (gmk::Obj* GmkObj = GetGmkObj())
	{
		if (GmkObj->GetSheet())
		{
			Params.BattleLockSetId = GmkObj->GetSet()->GetId();
			Params.BattleLockObjIndex = FLD_EnemyPop_battlelockname(GmkObj->GetId(), GmkObj->GetSheet()) - 1;
		}
	}

	EnemySensor.Create(Params);
}

void GfComBehaviorEnemy::DisposeSensor()
{
	EnemySensor.Dispose();
}

void GfComBehaviorEnemy::UpdateSensor()
{
	EnemySensor.Update(GetPlayerSearchTransform());
}

void GfComBehaviorEnemy::CreateSquadNavi()
{
	DisposeSquadNavi();

	gmk::Obj* GmkObj = GetGmkObj();

	if (not GmkObj)
	{
		return;
	}

	gmk::SquadNaviParams SquadNaviParams;

	if (gmk::ObjEnemy* GmkEnemyObj = GmkObj->TryAs<gmk::ObjEnemy>())
	{
		SquadNaviParams.Squad = GmkEnemyObj->GetSquad();
	}
	else if (gmk::ObjRoutedEnemy* GmkRoutedEnemyObj = GmkObj->TryAs<gmk::ObjRoutedEnemy>())
	{
		SquadNaviParams.Squad = GmkRoutedEnemyObj->GetSquad();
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

void GfComBehaviorEnemy::DisposeSquadNavi()
{
	SquadNavi.Dispose();
}

void GfComBehaviorEnemy::UpdatePitchRoll(const fw::UpdateInfo& InUpdateInfo)
{
	if (gmk::RouteNavi* GmkRouteNavi = GetGmkRouteNavi())
	{
		PitchRoll.Update(GmkRouteNavi, InUpdateInfo.ElapsedRealTime);
	}
}

void GfComBehaviorEnemy::UpdateInvincible()
{
	GfDataObjAcc DataAcc(GetObjHandle());
	bool bTargetable = false;
	bool bInvincible = false;

	if (not DataAcc.IsEnableTarget())
	{
		bInvincible = true;
		bTargetable = false;
	}
	else if (mm::OneOf(StateMachine.GetState(), GfEnemyState_FieldSpawnBelow, GfEnemyState_FieldSpawnAbove, GfEnemyState_FieldHome))
	{
		bInvincible = true;
		bTargetable = false;
	}
	else if (gmk::ObjEnemy* GmkEnemyObj = GetGmkObj()->TryAs<gmk::ObjEnemy>())
	{
		if (not EnemySensor.IsBattleLock() or bBattleLockFree)
		{
			bInvincible = GmkEnemyObj->IsInvincible();
			bTargetable = not bInvincible;
		}
		else
		{
			bInvincible = true;
			bTargetable = true;
		}
	}
	else if (gmk::ObjRoutedEnemy* GmkRoutedEnemyObj = GetGmkObj()->TryAs<gmk::ObjRoutedEnemy>())
	{
		bInvincible = GmkRoutedEnemyObj->IsInvincible();
		bTargetable = not bInvincible;
	}
	else
	{
		bInvincible = false;
		bTargetable = true;
	}

	GetObj()->SetAttributeFlag(GfObjAttributeFlag_Target, bTargetable);

	bEnableTarget = bTargetable;

	GfObjUtil::SetInvincible(GetObjHandle(), bInvincible, false);
}

void GfComBehaviorEnemy::UpdateBattleLock(bool bInBattle)
{
	if (EnemySensor.IsBattleLock())
	{
		const gmk::Acc& GmkBattleLockAcc = EnemySensor.GetGmkBattleLockAcc();

		if (GmkBattleLockAcc.IsValid())
		{
			gmk::ObjBattleLock* GmkBattleLockObj = GmkBattleLockAcc.GetObj<gmk::ObjBattleLock>();
			bool bOutsideBattleLock = false;

			if (not bBattleLock or not GmkBattleLockObj->IsActive())
			{
				bBattleLock = false;

				bOutsideBattleLock = true;
			}

			if (bInBattle)
			{
				if (bOutsideBattleLock)
				{
					bBattleLock = true;

					GmkBattleLockObj->IncActiveCount();
				}
			}
			else
			{
				if (not bOutsideBattleLock)
				{
					bBattleLock = false;

					GmkBattleLockObj->DecActiveCount();
				}
			}
		}
		else
		{
			bBattleLock = false;
		}
	}
}

void GfComBehaviorEnemy::UpdateWeaponDisp()
{
	if (not HideWeaponBitmap.TestAny())
	{
		return;
	}

	GfAppendHandles* WeaponAppendHandles = GfMountManager::GetAppendHandles(GetObjHandle(), GfObjMountSlot_Weapon);

	if (not WeaponAppendHandles)
	{
		return;
	}

	for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
	{
		if (GfObjHandle WeaponObjHandle = WeaponAppendHandles->GetObjHandle(i))
		{
			GfObjAcc WeaponObjAcc(WeaponObjHandle);

			if (ShowWeaponBitmap.Test(i))
			{
				HideWeaponBitmap.Clear(i);

				WeaponObjAcc.SetAlphaNormal(1.0f);
			}
			else
			{
				WeaponObjAcc.SetAlphaNormal(0.0f);
			}
		}
	}

	ShowWeaponBitmap.Clear();
}

void GfComBehaviorEnemy::UpdateLocalSteerCollision()
{
	LocalSteer.UpdateCollision(GoalPosition);
}

void GfComBehaviorEnemy::UpdateUndulatorCollision()
{
	Undulator.UpdateCollision(GetObj()->GetTransformComponent()->GetFrame(), true);
}

bool GfComBehaviorEnemy::UpdatePopPosRot(const mm::Vec3& InPosition, const mm::Vec3& InRotation, bool bInTimeout, bool bInCollision)
{
	float CollisionRadius = GetCollisionRadius();
	mm::Vec3 PartyOffset = mm::Vec3::Zero;

	if (PartyType == GfEnemyPartyType_PartyScatter)
	{
		PartyOffset = mm::Quat::Rotate(mm::Quat::Yaw(mm::ThreadRand::Float(MM_PI2)), mm::Vec3::UnitZ * mm::ThreadRand::Float(CollisionRadius));
	}

	mm::Vec3 Position = InPosition + PartyOffset;
	mm::Quat Rotation = mm::Quat::YawPitchRoll(InRotation);

	if (not bInTimeout and bInCollision)
	{
		fw::ColiQueryResult QueryResult;
		fw::ColiQueryParams QueryParams;

		QueryParams.Type = fw::ColiQueryType_ResultMany;
		QueryParams.Flags = fw::ColiQueryFlag_Char;
		QueryParams.MaterialFlags = fw::ColiMaterialFlag_Pc | fw::ColiMaterialFlag_Enemy;

		if (fw::ColiQuery::TestSphere(QueryResult, Position, CollisionRadius, QueryParams))
		{
			return false;
		}
	}

	GfObjSetupEnemy* ObjSetup = GetObjSetup();

	if (not bInTimeout and ObjSetup->bSnapToGround)
	{
		if (gmk::Obj* GmkObj = GetGmkObj())
		{
			if (not GmkObj->GetPositionSnapToGround(Position, Position, false))
			{
				return false;
			}
		}

		if (not gmk::Util::IsNaviMeshExist(Position))
		{
			return false;
		}
	}

	ObjSetup->Position = Position;
	ObjSetup->Rotation = InRotation;

	if (GfObj* Obj = GetObj())
	{
		if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
		{
			TransformComponent->SetPosition(Position);
			TransformComponent->SetRotation(Rotation);
		}

		if (GfComCollider* ColliderComponent = Obj->GetColliderComponent())
		{
			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
			{
				ColiObj->SetMatrixInstantly(mm::Mat44::RotationTranslation(Rotation, Position));
			}
		}

		if (GfComEnvSensor* EnvSensorComponent = Obj->GetEnvSensorComponent())
		{
			EnvSensorComponent->SetEnableSensor(true);
		}
	}

	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		AsmComponent->SetState(ObjSetup->AsmState);
	}

	SquadNavi.SetGoalOffset(PartyOffset);

	GfGameInsideBattleLock::UpdateInfo(GetObjHandle());

	return true;
}

void GfComBehaviorEnemy::OnPopped()
{
	CreateField();

	GfObjSetupEnemy* ObjSetup = GetObjSetup();
	GfEnemyState NextState = GfEnemyState_FieldIdle;

	if (GfObjAcc(GetObjHandle()).IsEnemyBlade())
	{
		NextState = GfEnemyState_FieldBlade;
	}
	else if (gmk::Obj* GmkObj = GetGmkObj())
	{
		GfEnemyPopAction PopAction = GfEnemyPopAction_Default;

		if (const bdat::Sheet* Sheet = GmkObj->GetSheet())
		{
			PopAction = (GfEnemyPopAction)FLD_EnemyPop_pop_act_type(GmkObj->GetId(), Sheet);
		}

		switch (PopAction)
		{
			case GfEnemyPopAction_Default:
			{
				if (ObjSetup->bSummon)
				{
					NextState = GfEnemyState_Battle;
				}
				else
				{
					NextState = GetNextFieldState();
				}

				break;
			}
			case GfEnemyPopAction_SpecialA:
			{
				NextState = GfEnemyState_FieldIdleSpecialA;

				break;
			}
			case GfEnemyPopAction_SpecialB:
			{
				NextState = GfEnemyState_FieldIdleSpecialB;

				break;
			}
			case GfEnemyPopAction_IdleSpawnBelow:
			case GfEnemyPopAction_SpawnBelow:
			{
				NextState = GfEnemyState_FieldSpawnBelow;

				break;
			}
			case GfEnemyPopAction_IdleSpawnAbove:
			case GfEnemyPopAction_SpawnAbove:
			{
				NextState = GfEnemyState_FieldSpawnAbove;

				break;
			}
		}

		bNoIdleSpawn = mm::OneOf(PopAction, GfEnemyPopAction_SpawnBelow, GfEnemyPopAction_SpawnAbove);

		if (IsParty() and IsOtherMemberBattle())
		{
			NextState = GfEnemyState_Battle;
		}

		if (ObjSetup->bSummon)
		{
			switch (PopAction)
			{
				case GfEnemyPopAction_IdleSpawnBelow:
				case GfEnemyPopAction_SpawnBelow:
				case GfEnemyPopAction_IdleSpawnAbove:
				case GfEnemyPopAction_SpawnAbove:
					bChangeBattleAfterIdle = true;
					break;
			}
		}
	}
	else
	{
		if (ObjSetup->bChangeBattleAfterIdle)
		{
			bChangeBattleAfterIdle = true;
		}
	}

	SetState(NextState);
}

bool GfComBehaviorEnemy::CanChangeBattleWithoutDelay()
{
	if (not GfGameObjManager::IsValidGameObj(GetObjHandle(), false))
	{
		return false;
	}

	if (not GfGameManager::IsEnemyChangeBattleOk())
	{
		return false;
	}

	if (not btl::Utility::IsEnableEnemyBattle())
	{
		return false;
	}

	if (bChangeBattleAfterIdle)
	{
		if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
		{
			if (const char* AsmState = AsmComponent->GetState())
			{
				if (mm::String::Equals(AsmState, "S_idle") or mm::String::Equals(AsmState, "S_move"))
				{
					return true;
				}
			}
		}
	}
	else if (bChangeBattle)
	{
		return true;
	}
	else if (bEnableTarget and BattleChangeElapsed >= BattleChangeDelay and (EnemySensor.IsDetect() or EnemySensor.IsGenusLink()))
	{
		return true;
	}

	GfComPropertyEnemy* PropertyComponent = GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	if (BattleCharacter and BattleCharacter->IsAngry())
	{
		return true;
	}

	return false;
}

void GfComBehaviorEnemy::SetState(GfEnemyState InState)
{
	if (InState == GfEnemyState_Battle)
	{
		bChangeBattleAfterIdle = false;
		bChangeBattle = false;
		DrawElapsed = 0.0f;
		PitchRoll.SetEnablePitch(false);
		PitchRoll.SetEnableRoll(false);

		GetObj()->SetAttributeFlag(GfObjAttributeFlag_Target, true);

		GfObjUtil::SetInvincible(GetObjHandle(), false, false);

		if (IsParty())
		{
			ChangeBattleOtherMember();
		}
	}

	StateMachine.SetState(InState);
}

void GfComBehaviorEnemy::ChangeBattle()
{
	if (StateMachine.GetState() != GfEnemyState_Battle)
	{
		bChangeBattle = true;
	}
}

void GfComBehaviorEnemy::ChangeBattleAfterIdle()
{
	if (StateMachine.GetState() != GfEnemyState_Battle)
	{
		bChangeBattleAfterIdle = true;
	}
}

void GfComBehaviorEnemy::ChangeBattleOtherMember() const
{
	gmk::Obj* GmkObj = GetGmkObj();

	if (not GmkObj or not mm::OneOf(GmkObj->GetType(), gmk::Type_Enemy, gmk::Type_RoutedEnemy))
	{
		return;
	}

	uint32 GameObjCount = GmkObj->GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		GfObjHandle GameObjHandle = GmkObj->GetGameObjHandle(i);

		if (GameObjHandle == GetObjHandle())
		{
			continue;
		}

		GfObjAcc ObjAcc(GameObjHandle);

		if (not ObjAcc.IsBattle())
		{
			if (GfObj* Obj = ObjAcc.GetObj())
			{
				if (GfComBehaviorEnemy* BehaviorComponent = Obj->GetBehaviorEnemyComponent())
				{
					GfEnemyState State = BehaviorComponent->GetState();

					if (State != GfEnemyState_FieldHome)
					{
						BehaviorComponent->ChangeBattle();
					}
				}
			}
		}
	}
}

void GfComBehaviorEnemy::SetBattleLockFree()
{
	bBattleLockFree = true;
}

void GfComBehaviorEnemy::SetHideWeapon(uint8 InHand, bool bInEnable)
{
	HideWeaponBitmap.Set(InHand, bInEnable);
}

void GfComBehaviorEnemy::SetShowWeapon(uint8 InHand, bool bInEnable)
{
	ShowWeaponBitmap.Set(InHand, bInEnable);
}

void GfComBehaviorEnemy::ApplyVelocity(float InDeltaTime)
{
	if (InDeltaTime <= MM_SMALL_FLOAT)
	{
		return;
	}

	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		if (Velocity.Y < 0.0f)
		{
			if (const GfEnvSensorParams* SensorParams = GfManager::GetParamList(GfParamList_Env)->GetParam<GfEnvSensorParams>(GfParamEnv_Sensor))
			{
				float DownMin = -(SensorParams->SearchVertDown - 0.1f);

				if ((Velocity.Y * InDeltaTime) < DownMin)
				{
					Velocity.Y = DownMin / InDeltaTime;
				}
			}
		}

		ColiObj->SetMoveVector(Velocity * InDeltaTime);
	}

	GfObjAcc ObjAcc(GetObjHandle());

	if (GfObj* Obj = ObjAcc.GetObj())
	{
		fw::ReferenceFrame* Frame = Obj->GetTransformComponent()->GetFrame();

		Frame->SetWorldRotation(mm::Quat::Mul(Frame->GetWorldRotation(), mm::Quat::Yaw(AngularVelocity)));
	}
}

void GfComBehaviorEnemy::ApplyFieldMoveSpeed(GfEnemyMoveSpeed InMoveSpeed)
{
	GfEnemyMoveSpeed PrevMoveSpeed = GfEnemyMoveSpeed_Idle;

	if (IsTurnEnd())
	{
		switch (StateMachine.GetState())
		{
			case GfEnemyState_FieldAreaMoveWalk:
			case GfEnemyState_FieldMoveWalk:
			case GfEnemyState_FieldHome:
			case GfEnemyState_FieldSquadMember:
			case GfEnemyState_FieldBlade:
				PrevMoveSpeed = GfEnemyMoveSpeed_Walk;
				break;
			case GfEnemyState_FieldAreaMoveRun:
			case GfEnemyState_FieldMoveRun:
				PrevMoveSpeed = GfEnemyMoveSpeed_Run;
				break;
		}
	}

	ApplyFieldMoveSpeed(PrevMoveSpeed, InMoveSpeed);
}

void GfComBehaviorEnemy::ApplyFieldMoveSpeed(GfEnemyMoveSpeed InPrevMoveSpeed, GfEnemyMoveSpeed InMoveSpeed)
{
	MoveSpeed.SetSpeedKmph(GetSpeed(InMoveSpeed), GetAcceleration(InPrevMoveSpeed, InMoveSpeed));
}

void GfComBehaviorEnemy::Move(const mm::Vec3& InVector)
{
	if (fw::ColiMoveObj* ColiObj = GetColiObj())
	{
		ColiObj->SetMoveVector(InVector);
	}
}

void GfComBehaviorEnemy::Rotate(const mm::Quat& InRotation)
{
	fw::Transform& Transform = GetObj()->GetTransformComponent()->GetFrame()->MakeWorldTransform();

	Transform.Rotation = mm::Quat::Mul(Transform.Rotation, InRotation);
}

void GfComBehaviorEnemy::MoveToGoal(const fw::UpdateInfo& InUpdateInfo)
{
	Velocity += GetMoveDir() * MoveSpeed.GetSpeedMps() * GetObjSetup()->Scale.X;

	if (LocalSteer.IsValid())
	{
		Velocity = LocalSteer.Apply(Velocity);
	}

	if (GetColiObj())
	{
		float VelocityYaw = mm::Math::ATan2(Velocity.X, Velocity.Z);
		float ForwardYaw = 0.0f;
		GfObjAcc ObjAcc(GetObjHandle());

		if (ObjAcc.IsValidTransform())
		{
			mm::Vec3 FowardDir = mm::Vec3::NormalizeXZ(mm::Quat::Rotate(ObjAcc.GetWorldTransform().Rotation, mm::Vec3::UnitZ));

			if (not mm::Vec3::IsNearlyZero(FowardDir))
			{
				ForwardYaw = mm::Math::ATan2(FowardDir.X, FowardDir.Z);
			}
		}

		float YawDiff = mm::Math::NormalizeRotation(VelocityYaw - ForwardYaw);
		float YawDiffAbs = mm::Math::Abs(YawDiff);

		AngularVelocity = YawDiff * mm::Math::RateAlpha(0.1f, ml::TimeToFrame(InUpdateInfo.ElapsedRealTime));

		if (YawDiffAbs > MoveLineAngleThreshold and YawDiffAbs <= MoveCurveAngleThreshold)
		{
			Velocity = mm::Quat::Rotate(mm::Quat::Yaw(mm::Math::NormalizeRotation((ForwardYaw + AngularVelocity) - VelocityYaw)), Velocity);
		}
	}
}

void GfComBehaviorEnemy::ExtractLocomotion()
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	GfComAsm* AsmComponent = GetObj()->GetAsmComponent();

	if (not TransformComponent or not AsmComponent)
	{
		return;
	}

	fw::Transform LocomotionTransform = AsmComponent->GetLocomotionTransform();

	TransformComponent->SetRotation(mm::Quat::Mul(LocomotionTransform.Rotation, TransformComponent->GetRotation()));
	TransformComponent->SetPosition(TransformComponent->GetPosition() + mm::Quat::Rotate(TransformComponent->GetRotation(), LocomotionTransform.Position) * AsmComponent->GetSpeed());
}

void GfComBehaviorEnemy::ExecTurnCmd(float InYaw, float InSpeed, float InNoAnimThreshold, float InNoAnimDuration)
{
	GfFieldExecCmdTurnParams Params;

	Params.ObjHandle = GetObjHandle();
	Params.TargetYaw = InYaw + LocalSteer.GetAngle();
	Params.Speed = InSpeed;
	Params.NoAnimThreshold = InNoAnimThreshold;
	Params.NoAnimDuration = InNoAnimDuration;

	ExecCmdTurn.Setup(Params);

	if (not ExecCmdTurn.IsEnd())
	{
		MoveSpeed.Reset();
	}
}

void GfComBehaviorEnemy::ExecTurnCmd(float InYaw)
{
	ExecTurnCmd(InYaw, 1.0f, MoveCurveAngleThreshold, 0.0f);
}

void GfComBehaviorEnemy::ExecTurnCmdAccurately(float InYaw)
{
	ExecTurnCmd(InYaw, 1.0f, 0.0f, 0.0f);
}

void GfComBehaviorEnemy::ExecTurnCmdToGoal()
{
	mm::Vec3 MoveDir = mm::Vec3::NormalizeXZ(GetMoveDir());
	float Yaw = mm::Math::ATan2(MoveDir.X, MoveDir.Z);

	ExecTurnCmd(Yaw);
}

void GfComBehaviorEnemy::DisposeTurnCmd()
{
	ExecCmdTurn.Cleanup();
}

void GfComBehaviorEnemy::ProcMsgPcGetLookPoint(fw::MessageObj* InSender, GfMsgPcGetLookPoint& InMsg)
{
	if (LookPointFrame)
	{
		InMsg.Point = LookPointFrame->GetSyncedWorldPosition();
		InMsg.bValid = true;
	}
}

void GfComBehaviorEnemy::ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg)
{
	InMsg.Velocity = Velocity;
}

void GfComBehaviorEnemy::ProcMsgObjNotifyDamage(fw::MessageObj* InSender, GfMsgObjNotifyDamage& InMsg)
{
	if (GfObjUtil::TestInvincible(GetObjHandle()))
	{
		return;
	}

	GfComPropertyEnemy* PropertyComponent = GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();
	const GfMsgObjDamage& DamageMsg = InMsg.SrcMsg->As<GfMsgObjDamage>();

	if (BattleCharacter)
	{
		BattleCharacter->NotifySufferDamage(InMsg);
	}

	if (DamageMsg.bEnterBattle and DamageMsg.ReactionType == btl::ReactionType_None)
	{
		if (bLanded or bChangeBattleAfterIdle or mm::OneOf(GetState(), GfEnemyState_FieldIdleSpecialA,GfEnemyState_FieldIdleSpecialB))
		{
			bChangeBattleAfterIdle = true;
			DrawElapsed = DrawDuration;

			return;
		}
	}

	if (BattleCharacter and not BattleCharacter->IsBattle())
	{
		if (DamageMsg.SrcObjHandle)
		{
			btl::Character* SourceBattleCharacter = btl::CharacterManager::GetCharacter(DamageMsg.SrcObjHandle);

			if (SourceBattleCharacter and SourceBattleCharacter->IsPlayer())
			{
				SetState(GfEnemyState_Battle);

				PropertyComponent->GetTargetProperty()->ObjHandle = DamageMsg.SrcObjHandle;
			}
		}
		else if (DamageMsg.bEnterBattle)
		{
			SetState(GfEnemyState_Battle);
		}
	}
}

void GfComBehaviorEnemy::ProcMsgObjNotifyDead(fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg)
{
	if (gmk::Obj* GmkObj = GetGmkObj())
	{
		switch (GmkObj->GetType())
		{
			case gmk::Type_Enemy:
				GmkObj->As<gmk::ObjEnemy>()->OnEnemyDead(GetObjHandle());
				break;
			case gmk::Type_RoutedEnemy:
				GmkObj->As<gmk::ObjRoutedEnemy>()->OnEnemyDead(GetObjHandle());
				break;
			case gmk::Type_SalvageLocator:
				GmkObj->As<gmk::ObjSalvageLocator>()->OnEnemyDead(GetObjHandle());
				break;
		}
	}

	GfComPropertyEnemy* PropertyComponent = GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();
	bool bDestroyObj = true;

	if (BattleCharacter)
	{
		if (BattleCharacter->IsBattle())
		{
			bDestroyObj = false;
		}
		else if (InMsg.Type == GfDeadType_Battle)
		{
			const GfMsgObjDamage& DamageMsg = InMsg.SrcMsg->As<GfMsgObjDamage>();

			if (DamageMsg.SrcObjHandle)
			{
				btl::Character* SourceBattleCharacter = btl::CharacterManager::GetCharacter(DamageMsg.SrcObjHandle);

				if (SourceBattleCharacter and SourceBattleCharacter->IsPlayer())
				{
					SetState(GfEnemyState_Battle);

					PropertyComponent->GetTargetProperty()->ObjHandle = DamageMsg.SrcObjHandle;

					bDestroyObj = false;
				}
			}
			else if (DamageMsg.bEnterBattle)
			{
				SetState(GfEnemyState_Battle);

				bDestroyObj = false;
			}
		}

		BattleCharacter->NotifyDead(InMsg);
	}

	if (bDestroyObj)
	{
		GfSmallComDestroyGameObj::Create(GetObjHandle());
	}
}

void GfComBehaviorEnemy::ProcMsgObjLure(fw::MessageObj* InSender, GfMsgObjLure& InMsg)
{
	if (InSender)
	{
		bLure = true;

		GfMsgObjDamage DamageMsg;

		DamageMsg.Type = GfDamageType_Battle;
		DamageMsg.HpDamage = 1;
		DamageMsg.DisplayDamage = 1;
		DamageMsg.bDispUI = true;
		DamageMsg.bEnterBattle = true;

		GetObj()->ReceiveMessage(InSender, DamageMsg);
	}
}

void GfComBehaviorEnemy::AsmCallbackField(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
}

void GfComBehaviorEnemy::AsmCallbackBattle(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
}

uint32 GfComBehaviorEnemy::GetSquadIndex() const
{
	return SquadNavi.GetMemberIndex();
}

gmk::Obj* GfComBehaviorEnemy::GetGmkObj() const
{
	return gmk::Util::GetBoundGameObj(GetObjHandle());
}

gmk::RouteNavi* GfComBehaviorEnemy::GetGmkRouteNavi() const
{
	if (gmk::ObjRoutedEnemy* RoutedEnemyObj = GetGmkObj()->TryAs<gmk::ObjRoutedEnemy>())
	{
		return RoutedEnemyObj->FindRouteNavi(GetObjHandle());
	}

	return nullptr;
}

fw::ColiMoveObj* GfComBehaviorEnemy::GetColiObj() const
{
	GfObjAcc ObjAcc(GetObjHandle());

	if (GfObj* Obj = ObjAcc.GetObj())
	{
		if (GfComCollider* ColliderComponent = Obj->GetColliderComponent())
		{
			return mm::RTTI::Cast<fw::ColiMoveObj>(ColliderComponent->GetColiObj(0));
		}
	}

	return nullptr;
}

GfObjSetupEnemy* GfComBehaviorEnemy::GetObjSetup() const
{
	return GfObjUtil::GetSetupEnemy(GetObjHandle());
}

const GfEnemyData* GfComBehaviorEnemy::GetEnemyData() const
{
	GfDataObjAcc DataAcc(GetObjHandle());

	return DataAcc.GetEnemyData();
}

uint32 GfComBehaviorEnemy::GetArrangeId() const
{
	return GetObjSetup()->ArrangeId;
}

uint32 GfComBehaviorEnemy::GetActMoveId() const
{
	return GetObjSetup()->ActMoveId;
}

GfEnemyState GfComBehaviorEnemy::GetState() const
{
	return StateMachine.GetState();
}

GfEnemyState GfComBehaviorEnemy::GetNextFieldState() const
{
	uint32 ActMoveId = GetActMoveId();

	uint8 ActChances[] =
	{
		FLD_ENActMove_actIDL_Per(ActMoveId),
		FLD_ENActMove_actMove_Per(ActMoveId),
	};

	if (mm::Algo::BallotInt(ActChances) == 0)
	{
		uint8 IdleChances[] =
		{
			FLD_ENActMove_IDL_Per(ActMoveId),
			FLD_ENActMove_UIDL1_Per(ActMoveId),
			FLD_ENActMove_UIDL2_Per(ActMoveId),
			FLD_ENActMove_ExIDL1_Per(ActMoveId),
			FLD_ENActMove_ExIDL2_Per(ActMoveId),
		};

		GfEnemyState CurState = StateMachine.GetState();

		switch (CurState)
		{
			case GfEnemyState_FieldIdleUniqueA:
			case GfEnemyState_FieldIdleUniqueB:
			{
				if (FLD_ENActMove_actIDL_Atr(ActMoveId) & GfEnemyIdleFlag_RepeatUnique)
				{
					IdleChances[CurState - 1] = 0;
				}

				break;
			}
			case GfEnemyState_FieldIdleSpecialA:
			case GfEnemyState_FieldIdleSpecialB:
			{
				if (FLD_ENActMove_actIDL_Atr(ActMoveId) & GfEnemyIdleFlag_RepeatSpecial)
				{
					IdleChances[CurState - 1] = 0;
				}

				break;
			}
		}

		return GfEnemyState_FieldIdle + mm::Algo::BallotInt(IdleChances);
	}
	else
	{
		uint8 MoveChances[] =
		{
			FLD_ENActMove_walk_Per(ActMoveId),
			FLD_ENActMove_run_Per(ActMoveId),
		};

		if (mm::Algo::BallotInt(MoveChances) == 0)
		{
			if (IsStateCondMatch(GfEnemyState_FieldAreaMoveWalk))
			{
				return GfEnemyState_FieldAreaMoveWalk;
			}

			if (IsStateCondMatch(GfEnemyState_FieldMoveWalk))
			{
				return GfEnemyState_FieldMoveWalk;
			}
		}
		else
		{
			if (IsStateCondMatch(GfEnemyState_FieldAreaMoveRun))
			{
				return GfEnemyState_FieldAreaMoveRun;
			}

			if (IsStateCondMatch(GfEnemyState_FieldMoveRun))
			{
				return GfEnemyState_FieldMoveRun;
			}
		}
	}

	return GfEnemyState_FieldIdle;
}

mm::Vec3 GfComBehaviorEnemy::GetMoveDir() const
{
	mm::Vec3 MoveDir;

	if (not GfGameUtil::GetNaviMoveVec(MoveDir, NaviObj))
	{
		MoveDir = GoalPosition - GetPosition();

		if (ActType != GfEnemyActType_Fly)
		{
			MoveDir.Y = 0.0f;
		}
	}

	return mm::Vec3::Normalize(MoveDir);
}

float GfComBehaviorEnemy::GetSpeed(GfEnemyMoveSpeed InMoveSpeed) const
{
	if (InMoveSpeed == GfEnemyMoveSpeed_Walk)
	{
		return GetEnemyData()->WalkSpeed;
	}
	else if (InMoveSpeed == GfEnemyMoveSpeed_Run)
	{
		return GetEnemyData()->RunSpeed;
	}
	else
	{
		return MoveSpeed.GetSpeedMin();
	}
}

float GfComBehaviorEnemy::GetAcceleration(GfEnemyMoveSpeed InPrevMoveSpeed, GfEnemyMoveSpeed InMoveSpeed) const
{
	const GfEnemyMoveParams* MoveParams = GfManager::GetParamList(GfParamList_Enemy)->GetParam<GfEnemyMoveParams>(MoveParamIndex);

	if (InPrevMoveSpeed == GfEnemyMoveSpeed_Walk)
	{
		if (InMoveSpeed == GfEnemyMoveSpeed_Idle)
		{
			return MoveParams->WalkToIdle;
		}
		else
		{
			return MoveParams->WalkToRun;
		}
	}
	else if (InPrevMoveSpeed == GfEnemyMoveSpeed_Run)
	{
		if (InMoveSpeed == GfEnemyMoveSpeed_Idle)
		{
			return MoveParams->RunToIdle;
		}
		else
		{
			return MoveParams->RunToWalk;
		}
	}
	else
	{
		if (InMoveSpeed == GfEnemyMoveSpeed_Walk)
		{
			return MoveParams->IdleToWalk;
		}
		else
		{
			return MoveParams->IdleToRun;
		}
	}
}

float GfComBehaviorEnemy::GetCollisionRadius() const
{
	mm::Vec3 BoundsMin;
	mm::Vec3 BoundsMax;

	if (not GetObj()->GetColliderComponent()->GetColiObj(0)->GetAABB(BoundsMin, BoundsMax))
	{
		return 0.0f;
	}

	return mm::Vec3::Length(BoundsMax - BoundsMin) * 0.5f;
}

float GfComBehaviorEnemy::GetDrawDuration() const
{
	return DrawDuration;
}

const mm::Vec3& GfComBehaviorEnemy::GetPosition() const
{
	return GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldTransform().Position;
}

const mm::Quat& GfComBehaviorEnemy::GetRotation() const
{
	return GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldTransform().Rotation;
}

const fw::Transform& GfComBehaviorEnemy::GetTransform() const
{
	return GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldTransform();
}

const fw::Transform& GfComBehaviorEnemy::GetPlayerSearchTransform() const
{
	if (LookPointFrame)
	{
		return LookPointFrame->GetSyncedWorldTransform();
	}
	else
	{
		return GetTransform();
	}
}

bool GfComBehaviorEnemy::IsStateCondMatch(GfEnemyState InState) const
{
	switch (InState)
	{
		case GfEnemyState_Battle:
		case GfEnemyState_FieldIdle:
		case GfEnemyState_FieldIdleUniqueA:
		case GfEnemyState_FieldIdleUniqueB:
		case GfEnemyState_FieldIdleSpecialA:
		case GfEnemyState_FieldIdleSpecialB:
		{
			return true;
		}
		case GfEnemyState_FieldAreaMoveWalk:
		case GfEnemyState_FieldAreaMoveRun:
		{
			if (gmk::ObjEnemy* GmkEnemyObj = GetGmkObj()->TryAs<gmk::ObjEnemy>())
			{
				return GmkEnemyObj->GetWalkDistance() > GoalAcceptanceRadius;
			}

			break;
		}
		case GfEnemyState_FieldMoveWalk:
		case GfEnemyState_FieldMoveRun:
		{
			if (gmk::Obj* GmkObj = GetGmkObj())
			{
				return mm::OneOf(GmkObj->GetType(), gmk::Type_Enemy, gmk::Type_RoutedEnemy);
			}

			break;
		}
		case GfEnemyState_FieldHome:
		{
			return gmk::Util::IsPlayerExist();
		}
		case GfEnemyState_FieldSquadMember:
		{
			return IsSquadMember();
		}
	}

	return false;
}

bool GfComBehaviorEnemy::IsFloat() const
{
	return ActType == GfEnemyActType_Float;
}

bool GfComBehaviorEnemy::IsFly() const
{
	return ActType == GfEnemyActType_Fly;
}

bool GfComBehaviorEnemy::IsFlyInsect() const
{
	if (not IsFly())
	{
		return false;
	}

	uint32 ActMoveId = GetActMoveId();

	if (not ActMoveId)
	{
		return false;
	}

	return FLD_ENActMove_actMove_Atr(ActMoveId) & GfEnemyMoveFlag_Insect;
}

bool GfComBehaviorEnemy::IsFlyCircle() const
{
	if (not IsFly())
	{
		return false;
	}

	uint32 ActMoveId = GetActMoveId();

	if (not ActMoveId)
	{
		return false;
	}

	return FLD_ENActMove_actMove_Atr(ActMoveId) & GfEnemyMoveFlag_Circle;
}

bool GfComBehaviorEnemy::IsSquadLeader() const
{
	return SquadNavi.IsLeader();
}

bool GfComBehaviorEnemy::IsSquadMember() const
{
	return SquadNavi.IsMember();
}

bool GfComBehaviorEnemy::IsTurnEnd() const
{
	return ExecCmdTurn.IsEnd();
}

bool GfComBehaviorEnemy::IsLocalSteerIgnore(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComBehaviorEnemy* BehaviorComponent = Obj->GetBehaviorEnemyComponent())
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

bool GfComBehaviorEnemy::IsArrivedToGoal() const
{
	if (LocalSteer.IsTimeoutCollide())
	{
		return true;
	}

	mm::Vec3 Position = GetPosition();

	if ((GoalPosition.Y - Position.Y) > GoalAcceptanceHeight)
	{
		return false;
	}

	if (ActType == GfEnemyActType_Fly)
	{
		if (mm::Vec3::DistanceSqr(Position, GoalPosition) > mm::Math::Sqr(GoalAcceptanceRadius))
		{
			return false;
		}
	}
	else
	{
		if (mm::Vec3::DistanceSqrXZ(Position, GoalPosition) > mm::Math::Sqr(GoalAcceptanceRadius))
		{
			return false;
		}
	}

	return true;
}

bool GfComBehaviorEnemy::IsLure() const
{
	return bLure;
}

bool GfComBehaviorEnemy::IsParty() const
{
	return PartyType != GfEnemyPartyType_None;
}

bool GfComBehaviorEnemy::IsOtherMemberBattle() const
{
	if (not IsParty())
	{
		return false;
	}

	gmk::Obj* GmkObj = GetGmkObj();

	if (not GmkObj or not mm::OneOf(GmkObj->GetType(), gmk::Type_Enemy, gmk::Type_RoutedEnemy))
	{
		return false;
	}

	uint32 GameObjCount = GmkObj->GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		GfObjHandle GameObjHandle = GmkObj->GetGameObjHandle(i);

		if (GameObjHandle == GetObjHandle())
		{
			continue;
		}

		GfObjAcc ObjAcc(GameObjHandle);

		if (ObjAcc.IsBattle())
		{
			return true;
		}
	}

	return false;
}

bool GfComBehaviorEnemy::IsOtherMemberHome() const
{
	if (not IsParty())
	{
		return false;
	}

	gmk::Obj* GmkObj = GetGmkObj();

	if (not GmkObj or not mm::OneOf(GmkObj->GetType(), gmk::Type_Enemy, gmk::Type_RoutedEnemy))
	{
		return false;
	}

	uint32 GameObjCount = GmkObj->GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		GfObjHandle GameObjHandle = GmkObj->GetGameObjHandle(i);

		if (GameObjHandle == GetObjHandle())
		{
			continue;
		}

		if (GfObj* Obj = GfObjAcc(GameObjHandle).GetObj())
		{
			if (GfComBehaviorEnemy* BehaviorComponent = Obj->GetBehaviorEnemyComponent())
			{
				if (BehaviorComponent->GetState() == GfEnemyState_FieldHome)
				{
					return true;
				}
			}
		}
	}

	return false;
}

void GfComBehaviorEnemy::StateBattleBase::OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	PreUpdate(InBehaviorComponent, InUpdateInfo);
	Update(InBehaviorComponent, InUpdateInfo);
	PostUpdate(InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorEnemy::StateBattleBase::PreUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
}

void GfComBehaviorEnemy::StateBattleBase::Update(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
}

void GfComBehaviorEnemy::StateBattleBase::PostUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
}

bool GfComBehaviorEnemy::StateBattleActionBase::ReceiveMessage(GfComBehaviorEnemy* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgObjNotifyAsmCallback::MessageId:
			ProcMsgObjNotifyAsmCallback(InBehaviorComponent, InSender, InMsg.As<GfMsgObjNotifyAsmCallback>());
			return true;
	}

	return false;
}

void GfComBehaviorEnemy::StateBattleActionBase::PreUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyEnemy* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->PreUpdate(InUpdateInfo);
}

void GfComBehaviorEnemy::StateBattleActionBase::Update(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyEnemy* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->Update();
}

void GfComBehaviorEnemy::StateBattleActionBase::PostUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyEnemy* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->PostUpdate();

	if (InUpdateInfo.ElapsedGameTime <= MM_SMALL_FLOAT)
	{
		return;
	}

	if (BattleCharacter->IsTargetChange())
	{
		PropertyComponent->GetTargetProperty()->ObjHandle = BattleCharacter->GetTargetObjHandle();
	}

	if (BattleCharacter->IsLocomotionRotation())
	{
		InBehaviorComponent->Rotate(BattleCharacter->GetLocomotionRotation());
	}

	if (BattleCharacter->IsWarp())
	{
		fw::Transform& Transform = InBehaviorComponent->GetObj()->GetTransformComponent()->GetRootFrame()->MakeWorldTransform();

		Transform.Position = BattleCharacter->GetWarpPosition();

		if (BattleCharacter->IsWarpRotation())
		{
			Transform.Rotation = BattleCharacter->GetWarpRotation();
		}

		BattleCharacter->ResetWarp(true);
	}
	else
	{
		mm::Vec3 LinearVelocity = BattleCharacter->GetLinearVelocityPerSec();
		float AngularVelocity = BattleCharacter->GetAngularVelocityPerSec();

		InBehaviorComponent->Velocity = LinearVelocity;

		InBehaviorComponent->Rotate(mm::Quat::Yaw(AngularVelocity * InUpdateInfo.ElapsedGameTime));
		InBehaviorComponent->Move(LinearVelocity * InUpdateInfo.ElapsedGameTime);
	}
}

void GfComBehaviorEnemy::StateBattleActionBase::ProcMsgObjNotifyAsmCallback(GfComBehaviorEnemy* InBehaviorComponent, fw::MessageObj* InSender, const GfMsgObjNotifyAsmCallback& InMsg)
{
	GfComPropertyEnemy* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->AsmCallback(InMsg);
}

void GfComBehaviorEnemy::StateBattle::OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState)
{
	GfComPropertyEnemy* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->NotifyBattleStart(false);
	BattleCharacter->SetAction(btl::ActionType_PutOutWeapon);

	EnterPosition = InBehaviorComponent->GetPosition();

	uint32 ArrangeId = InBehaviorComponent->GetArrangeId();

	AreaType = CHR_EnArrange_BatAreaType(ArrangeId);
	AreaSize = CHR_EnArrange_BatArea(ArrangeId);
	AreaInterval = CHR_EnArrange_BatInterval(ArrangeId);

	if (AreaSize == 0.0f)
	{
		AreaSize = 60.0f;
	}

	if (AreaInterval == 0.0f)
	{
		AreaInterval = 40.0f;
	}

	if (GfObjUtil::GetId(InBehaviorComponent->GetObjHandle()) == GfEnemyArrangeId_GulaBattleship)
	{
		InBehaviorComponent->GetObj()->SetAttributeFlag(GfObjAttributeFlag_Target, false);
	}

	SpBenkeiMessageRemaining = 0.0f;
}

void GfComBehaviorEnemy::StateBattle::OnLeave(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InNextState)
{
	GfComPropertyEnemy* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	BattleCharacter->NotifyBattleEnd();

	GfObjAcc ObjAcc(InBehaviorComponent->GetObjHandle());

	ObjAcc.SetModelCameraClipEnable(true);
}

void GfComBehaviorEnemy::StateBattle::Update(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyEnemy* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyEnemyComponent();
	btl::Character* BattleCharacter = PropertyComponent->GetBattleCharacter();

	StateBattleActionBase::Update(InBehaviorComponent, InUpdateInfo);

	if (CheckReturnHome(BattleCharacter, InBehaviorComponent))
	{
		if (BattleCharacter->IsDriver())
		{
			if (btl::Character* BuddyCharacter = BattleCharacter->GetBuddyCharacter())
			{
				BuddyCharacter->StartBackHome();
			}
		}

		return;
	}

	if (btl::BalanceAccess::IsSpBenkeiWeaponEnemy(BattleCharacter->GetObjId()))
	{
		if (btl::DataManager::IsSpecialEffect(btl::SpecialEffectType_SpBenkeiWeapon))
		{
			if (not btl::BattleGlobal::IsElementalComboCameraProc()
				and not btl::SpAttackManager::IsCameraProc()
				and not btl::ChainAttackManager::IsProc(true))
			{
				SpBenkeiMessageRemaining -= InUpdateInfo.ElapsedGameTime;

				if (SpBenkeiMessageRemaining <= 0.0f)
				{
					SpBenkeiMessageRemaining += 4.0f;

					btl::UIManager::DispSystemMessage(BattleCharacter, btl::UISystemMessageType_SpBenkeiWeapon, true);
				}
			}
		}
		else
		{
			SpBenkeiMessageRemaining = 0.0f;
		}
	}
}

bool GfComBehaviorEnemy::StateBattle::CheckReturnHome(btl::Character* InBattleCharacter, GfComBehaviorEnemy* InBehaviorComponent)
{
	if (GfGameManager::IsPlayEvent())
	{
		InBattleCharacter->ResetAllEffect();

		SwitchState(GfEnemyState_FieldHome);

		return true;
	}

	if (not btl::BattleGlobal::IsEnableBattle()
		or btl::BattleGlobal::IsGameOver()
		or InBattleCharacter->IsDead()
		or btl::ChainAttackManager::IsProc(false)
		or not btl::BattleChallengeManager::IsEnableReturnHome())
	{
		return false;
	}

	if (InBattleCharacter->IsReturnField() or InBattleCharacter->IsBackHome())
	{
		if (not InBattleCharacter->IsReturnField() and InBattleCharacter->IsBackHome() and not InBattleCharacter->IsEnableBackHome())
		{
			return false;
		}

		InBattleCharacter->ResetAllEffect();

		SwitchState(GfEnemyState_FieldHome);

		return true;
	}

	if (InBattleCharacter->IsBlade())
	{
		return false;
	}

	btl::Character* LeaderCharacter = btl::CharacterManager::GetCharacter(btl::Utility::GetLeader());

	if (not GfGameManager::IsEnemyChangeBattleOk() or not LeaderCharacter)
	{
		InBattleCharacter->ResetAllEffect();

		SwitchState(GfEnemyState_FieldHome);

		return true;
	}

	if ((not InBattleCharacter->IsFlying() and not InBattleCharacter->IsLanding()) or LeaderCharacter->IsDead())
	{
		return false;
	}

	if (GfGameInsideBattleLock::IsActive())
	{
		if (InBattleCharacter->IsInsideBattleLock() or GfGameInsideBattleLock::IsInside(InBehaviorComponent->GetObjHandle()))
		{
			return false;
		}

		InBattleCharacter->StartBackHome();

		return false;
	}

	if (InBehaviorComponent->IsOtherMemberHome())
	{
		InBattleCharacter->StartBackHome();

		return false;
	}

	const mm::Vec3& Position = InBattleCharacter->GetPosition();

	if (InBattleCharacter->IsLanding()
		and mm::OneOf(InBehaviorComponent->ActType, GfEnemyActType_Walk, GfEnemyActType_Wade)
		and mm::OneOf(InBattleCharacter->GetAction(), btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack))
	{
		float ChestHeight = InBattleCharacter->GetParameter()->GetChestHeight();
		const GfEnvWaterInfo* WaterInfo = InBehaviorComponent->GetObj()->GetEnvSensorComponent()->GetSensor().GetWaterInfo();
		float WaterHeight;

		if (WaterInfo)
		{
			WaterHeight = WaterInfo->Height;
		}
		else
		{
			WaterHeight = btl::Utility::GetLandHeight(Position, ChestHeight + 10.0f, true, false);
		}

		if (Position.Y + ChestHeight <= WaterHeight)
		{
			InBattleCharacter->StartBackHome();

			return false;
		}
	}

	if (AreaType == 1)
	{
		return false;
	}

	if (AreaType == 2 and InBattleCharacter->IsSufferDamage())
	{
		InBattleCharacter->StartBackHome();

		return false;
	}

	float EnterDistanceMax;
	float CharacterDistanceMax;
	float EnterHeightDiffMax;
	float CharacterHeightDiffMax;

	if (btl::BattleGlobal::IsScoutEnemyActive())
	{
		EnterPosition = InBehaviorComponent->GetPosition();

		EnterDistanceMax = btl::BalanceAccess::GetReturnHomeScoutMaxDistance();
		CharacterDistanceMax = btl::BalanceAccess::GetReturnHomeScoutMaxDistance();
		EnterHeightDiffMax = EnterDistanceMax / 3.0f;
	}
	else
	{
		EnterDistanceMax = AreaSize;
		CharacterDistanceMax = AreaInterval;
		EnterHeightDiffMax = mm::Math::Max(EnterDistanceMax / 3.0f, 20.0f);
	}

	CharacterHeightDiffMax = btl::BalanceAccess::GetReturnHomeMaxHeightDifference();

	if (mm::Vec3::DistanceXZ(EnterPosition, Position) >= EnterDistanceMax
		or (not InBattleCharacter->IsFlyEnable() and mm::Math::Abs(EnterPosition.Y - Position.Y) >= EnterHeightDiffMax))
	{
		InBattleCharacter->StartBackHome();

		return false;
	}

	if (AreaType == 3)
	{
		return false;
	}

	if (mm::Vec3::DistanceXZ(Position, LeaderCharacter->GetPosition()) >= CharacterDistanceMax
		or (not InBattleCharacter->IsFlyEnable() and Position.Y - LeaderCharacter->GetPosition().Y >= CharacterHeightDiffMax))
	{
		InBattleCharacter->StartBackHome();

		return false;
	}

	return false;
}

void GfComBehaviorEnemy::StateFieldIdle::OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Walk);

	AsmComponent->ExecCommand("C_walkend");

	mm::Str32 Command;

	if (not InPrevState)
	{
		if (const char* PrevAsmState = AsmComponent->GetState())
		{
			Command = PrevAsmState;
			Command[0] = 'C';
		}
		else
		{
			Command = "C_idle";
		}
	}
	else if (not mm::OneOf(InPrevState->GetType(), GfEnemyState_FieldIdleSpecialA, GfEnemyState_FieldIdleSpecialB))
	{
		switch (GetType())
		{
			case GfEnemyState_FieldIdle:
				Command = "C_idle";
				break;
			case GfEnemyState_FieldIdleUniqueA:
				Command = "C_uniqueA";
				break;
			case GfEnemyState_FieldIdleUniqueB:
				Command = "C_uniqueB";
				break;
			case GfEnemyState_FieldIdleSpecialA:
				Command = "C_specialA_00";
				break;
			case GfEnemyState_FieldIdleSpecialB:
				Command = "C_specialB_00";
				break;
		}
	}

	if (uint32 ActMoveId = InBehaviorComponent->GetActMoveId())
	{
		switch (GetType())
		{
			case GfEnemyState_FieldIdle:
				Duration = FLD_ENActMove_IDL_Time(ActMoveId);
				break;
			case GfEnemyState_FieldIdleSpecialA:
				Duration = FLD_ENActMove_ExIDL1_Time(ActMoveId);
				break;
			case GfEnemyState_FieldIdleSpecialB:
				Duration = FLD_ENActMove_ExIDL2_Time(ActMoveId);
				break;
			default:
				Duration = -1.0f;
				break;
		}
	}
	else
	{
		Duration = 0.0f;
	}

	if (not Command.IsEmpty())
	{
		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = Command;

		ExecCmd.Setup(ExecCmdParams);
	}

	InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Idle);

	Elapsed = 0.0f;

	bool bFlyInsect = InBehaviorComponent->IsFlyInsect();

	if (bFlyInsect and GetType() == GfEnemyState_FieldIdle)
	{
		UpdateFunc = &StateFieldIdle::SeqFlyInsectIdle;
	}
	else
	{
		UpdateFunc = &StateFieldIdle::SeqOthersIdle;
	}
}

void GfComBehaviorEnemy::StateFieldIdle::OnLeave(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InNextState)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	switch (GetType())
	{
		case GfEnemyState_FieldIdleSpecialA:
			AsmComponent->ExecCommand("C_specialA_02");
			break;
		case GfEnemyState_FieldIdleSpecialB:
			AsmComponent->ExecCommand("C_specialB_02");
			break;
	}
}

void GfComBehaviorEnemy::StateFieldIdle::OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (ExecCmd.IsValid() and not ExecCmd.IsEnd())
	{
		return;
	}

	if (ExecCmd.IsEndNow())
	{
		if (Duration < 0.0f)
		{
			GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

			if (const char* AsmState = AsmComponent->GetState())
			{
				AsmComponent->GetDuration(AsmState, Duration);
			}
		}
	}

	Elapsed += InUpdateInfo.ElapsedGameTime;

	if ((Duration != 0.0f and Elapsed >= Duration) or (InBehaviorComponent->bChangeBattleAfterIdle and GetType() != GfEnemyState_FieldIdle))
	{
		if (InBehaviorComponent->IsStateCondMatch(GfEnemyState_FieldSquadMember))
		{
			SwitchState(GfEnemyState_FieldSquadMember);

			return;
		}
		else if (not InBehaviorComponent->GetObjSetup()->bChangeBattleAfterIdle)
		{
			GfEnemyState NextState = InBehaviorComponent->GetNextFieldState();

			if (InBehaviorComponent->IsStateCondMatch(NextState))
			{
				SwitchState(NextState);

				return;
			}
		}
	}

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorEnemy::StateFieldIdle::SeqFlyInsectIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (ExecCmd.IsEndNow())
	{
		mm::Vec3 GoalPosition = InBehaviorComponent->GetPosition();

		GoalPosition.Y = InBehaviorComponent->GetObjSetup()->Position.Y + mm::ThreadRand::Float(-3.0f, 3.0f);

		InBehaviorComponent->GoalPosition = GoalPosition;
	}

	if (ExecCmd.IsEnd())
	{
		InBehaviorComponent->MoveToGoal(InUpdateInfo);
	}

	if (InBehaviorComponent->IsArrivedToGoal())
	{
		Elapsed = Duration;
	}
}

void GfComBehaviorEnemy::StateFieldIdle::SeqOthersIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (ExecCmd.IsEndNow())
	{
		mm::Vec3 GoalPosition = InBehaviorComponent->GetPosition();

		InBehaviorComponent->GoalPosition = GoalPosition;
	}
}

void GfComBehaviorEnemy::StateFieldSpawn::OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState)
{
	InBehaviorComponent->DisposeMenuObj();
}

void GfComBehaviorEnemy::StateFieldSpawn::OnLeave(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InNextState)
{
	InBehaviorComponent->CreateMenuObj();
}

void GfComBehaviorEnemy::StateFieldSpawn::OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	bool bIdle = true;

	if (const char* AsmState = AsmComponent->GetState())
	{
		bIdle = mm::String::Equals(AsmState, "S_idle");
	}

	if (bIdle)
	{
		if (InBehaviorComponent->bNoIdleSpawn)
		{
			SwitchState(InBehaviorComponent->GetNextFieldState());
		}
		else
		{
			SwitchState(GfEnemyState_FieldIdle);
		}
	}
}

void GfComBehaviorEnemy::StateFieldAreaMove::OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState)
{
	if (InBehaviorComponent->GetGmkRouteNavi() or not InBehaviorComponent->GetGmkObj())
	{
		SwitchState(GfEnemyState_FieldIdle);

		return;
	}

	if (InBehaviorComponent->IsFlyInsect())
	{
		MoveType = GfEnemyAreaMoveType_FlyInsect;
	}
	else if (InBehaviorComponent->IsFlyCircle())
	{
		MoveType = GfEnemyAreaMoveType_FlyCircle;
		bInvertCircle = mm::ThreadRand::Float() > 0.5f;
	}
	else if (InBehaviorComponent->IsFloat())
	{
		MoveType = GfEnemyAreaMoveType_Float;
	}
	else
	{
		MoveType = GfEnemyAreaMoveType_Walk;
	}

	GfEnemyMoveSpeed NewMoveSpeed;

	if (GetType() == GfEnemyState_FieldAreaMoveRun)
	{
		NewMoveSpeed = GfEnemyMoveSpeed_Run;
	}
	else
	{
		NewMoveSpeed = GfEnemyMoveSpeed_Walk;
	}

	InBehaviorComponent->ApplyFieldMoveSpeed(NewMoveSpeed);

	UpdateFunc = &StateFieldAreaMove::SeqInitGoalPos;
}

void GfComBehaviorEnemy::StateFieldAreaMove::OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

bool GfComBehaviorEnemy::StateFieldAreaMove::GetGoalPosRandom(mm::Vec3& OutGoalPosition, GfComBehaviorEnemy* InBehaviorComponent)
{
	gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj();

	if (not GmkObj)
	{
		return false;
	}

	GfObjAcc ObjAcc(InBehaviorComponent->GetObjHandle());

	if (not ObjAcc.IsValidTransform())
	{
		return false;
	}

	const fw::Transform& Transform = ObjAcc.GetWorldTransformNoSync();
	mm::Vec3 Position = Transform.Position;
	mm::Vec3 Direction = mm::Quat::Rotate(Transform.Rotation, mm::Vec3::UnitZ);
	bool bTurn = InBehaviorComponent->AreaMoveDirChance < mm::ThreadRand::IntExc(100);
	float Angle = mm::Math::ATan2(Direction.X, Direction.Z);
	float AngleMin = Angle + mm::Math::DegToRad(bTurn ? 90.0f : -90.0f);
	float AngleMax = Angle + mm::Math::DegToRad(bTurn ? 270.0f : 90.0f);
	float DistanceMin = InBehaviorComponent->AreaMoveDistMin / 100.0f;
	float DistanceMax = InBehaviorComponent->AreaMoveDistMax / 100.0f;
	gmk::ObjEnemy* GmkEnemyObj = GmkObj->As<gmk::ObjEnemy>();

	if (GmkEnemyObj->IsPointInsideRandomWalk(Position))
	{
		OutGoalPosition = Position + GmkEnemyObj->GetRandomWalkOffset(AngleMin, AngleMax, DistanceMin, DistanceMax);

		if (not GmkEnemyObj->IsPointInsideRandomWalk(OutGoalPosition))
		{
			return false;
		}
	}
	else
	{
		OutGoalPosition = GmkEnemyObj->GetRandomWalkPoint(AngleMin, AngleMax, DistanceMin, DistanceMax);
	}

	return true;
}

bool GfComBehaviorEnemy::StateFieldAreaMove::GetGoalPosCircle(mm::Vec3& OutGoalPosition, GfComBehaviorEnemy* InBehaviorComponent)
{
	gmk::ObjEnemy* GmkEnemyObj = InBehaviorComponent->GetGmkObj()->TryAs<gmk::ObjEnemy>();

	if (not GmkEnemyObj)
	{
		return false;
	}

	float Radius = GmkEnemyObj->GetWalkDistance();

	if (Radius < MM_SMALL_FLOAT)
	{
		return false;
	}

	mm::Vec3 Dir = mm::Vec3::Normalize(InBehaviorComponent->GoalPosition - GmkEnemyObj->GetPosition());

	if (mm::Vec3::IsNearlyZero(Dir))
	{
		Dir = mm::Vec3::UnitX;
	}

	mm::Vec3 Vec = Dir * Radius;
	float Angle = mm::Math::Min(100.0f / Radius, 90.0f);

	if (bInvertCircle)
	{
		Angle = -Angle;
	}

	OutGoalPosition = GmkEnemyObj->GetPosition() + mm::Quat::Rotate(mm::Quat::Yaw(mm::Math::DegToRad(Angle)), Vec);

	return true;
}

bool GfComBehaviorEnemy::StateFieldAreaMove::GetGoalPosWater(mm::Vec3& OutGoalPosition, GfComBehaviorEnemy* InBehaviorComponent)
{
	if (not GetGoalPosRandom(OutGoalPosition, InBehaviorComponent))
	{
		return false;
	}

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_All;

	if (fw::ColiQuery::TestLineChar(QueryResult, OutGoalPosition + mm::Vec3(0.0f, 5.0f, 0.0f), OutGoalPosition - mm::Vec3(0.0f, 5.0f, 0.0f), QueryParams))
	{
		if (QueryResult.Hits[0].Material->Id == GfEnvMaterialId_Water)
		{
			OutGoalPosition = QueryResult.Hits[0].Position;

			return true;
		}
	}

	return false;
}

void GfComBehaviorEnemy::StateFieldAreaMove::SeqInitGoalPos(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (gmk::Obj* GmkObj = InBehaviorComponent->GetGmkObj())
	{
		mm::Vec3 GoalPosition;

		switch (MoveType)
		{
			case GfEnemyAreaMoveType_Walk:
			case GfEnemyAreaMoveType_FlyInsect:
			{
				if (not GetGoalPosRandom(GoalPosition, InBehaviorComponent))
				{
					return;
				}

				break;
			};
			case GfEnemyAreaMoveType_FlyCircle:
			{
				if (not GetGoalPosCircle(GoalPosition, InBehaviorComponent))
				{
					return;
				}

				break;
			};
			case GfEnemyAreaMoveType_Float:
			{
				if (not GetGoalPosWater(GoalPosition, InBehaviorComponent))
				{
					return;
				}

				break;
			};
		}

		if (InBehaviorComponent->bGravity)
		{
			float StartUp = InBehaviorComponent->NaviObj->GetStartUp();
			float StartDown = InBehaviorComponent->NaviObj->GetStartDown();
			float StartRadius = InBehaviorComponent->NaviObj->GetStartRadius();
			float StartSearchRadius = InBehaviorComponent->NaviObj->GetStartSearchRadius();
			float GoalUpDown = GmkObj->GetSnapToGroundRange() * 0.5f;

			if (fw::NaviUtil::TestPath(InBehaviorComponent->GetPosition(), StartUp, StartDown, StartRadius, StartSearchRadius, GoalPosition, GoalUpDown, GoalUpDown, 0.1f, 0.0f) != navi::PathResult_Valid)
			{
				return;
			}

			if (not GmkObj->GetPositionSnapToGround(GoalPosition, GoalPosition, false))
			{
				return;
			}
		}

		if (mm::OneOf(MoveType, GfEnemyAreaMoveType_FlyInsect, GfEnemyAreaMoveType_FlyCircle))
		{
			GoalPosition.Y = InBehaviorComponent->GetObjSetup()->Position.Y + mm::ThreadRand::Float(-3.0f, 3.0f);
		}

		InBehaviorComponent->GoalPosition = GoalPosition;
		InBehaviorComponent->ExecTurnCmdToGoal();

		UpdateFunc = &StateFieldAreaMove::SeqWaitTurnEnd;
	}
}

void GfComBehaviorEnemy::StateFieldAreaMove::SeqWaitTurnEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	Elapsed = 0.0f;
	UpdateFunc = &StateFieldAreaMove::SeqMoveToGoal;
}

void GfComBehaviorEnemy::StateFieldAreaMove::SeqMoveToGoal(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (InBehaviorComponent->IsFly() or GfGameUtil::CanGetNaviMoveVec(InBehaviorComponent->NaviObj))
	{
		Elapsed += InUpdateInfo.ElapsedGameTime;

		if (InBehaviorComponent->IsArrivedToGoal() or Elapsed > 5.0f)
		{
			if (InBehaviorComponent->IsFly())
			{
				if (MoveType == GfEnemyAreaMoveType_FlyCircle)
				{
					UpdateFunc = &StateFieldAreaMove::SeqInitGoalPos;
				}
				else
				{
					UpdateFunc = &StateFieldAreaMove::SeqChangeState;
				}
			}
			else
			{
				InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Walk);

				GfFieldExecCmdParams ExecCmdParams;

				ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
				ExecCmdParams.Command = "C_walkend";

				ExecCmd.Setup(ExecCmdParams);

				UpdateFunc = &StateFieldAreaMove::SeqWaitMoveEnd;
			}
		}

		InBehaviorComponent->MoveToGoal(InUpdateInfo);
	}
	else
	{
		SwitchState(GfEnemyState_FieldIdle);
	}
}

void GfComBehaviorEnemy::StateFieldAreaMove::SeqWaitMoveEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	UpdateFunc = &StateFieldAreaMove::SeqChangeState;
}

void GfComBehaviorEnemy::StateFieldAreaMove::SeqChangeState(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfEnemyState NextState = InBehaviorComponent->GetNextFieldState();

	if (InBehaviorComponent->IsStateCondMatch(NextState))
	{
		SwitchState(NextState);
	}
	else
	{
		SwitchState(GfEnemyState_FieldIdle);
	}
}

void GfComBehaviorEnemy::StateFieldMove::OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState)
{
	MoveFlags = (GfEnemyMoveFlags)FLD_ENActMove_actMove_Atr(InBehaviorComponent->GetActMoveId());
	UpdateFunc = &StateFieldMove::SeqInitGoalPos;

	if (gmk::ObjRoutedEnemy* GmkRoutedEnemyObj = InBehaviorComponent->GetGmkObj()->TryAs<gmk::ObjRoutedEnemy>())
	{
		if (not GmkRoutedEnemyObj->IsClosed() and GmkRoutedEnemyObj->IsStopAtEnd())
		{
			bStopAtEnd = true;

			if (gmk::RouteNavi* GmkRouteNavi = InBehaviorComponent->GetGmkRouteNavi())
			{
				if (GmkRoutedEnemyObj->IsPopPointRouteEnd(GmkRouteNavi))
				{
					UpdateFunc = &StateFieldMove::SeqIdleInfinite;
				}
			}
		}
	}

	SpeedChangeTime = FLD_wildcardData_valueF4(GfFieldWildcardId_MoveSpeedChangeTime);

	UpdateMoveSpeed(InBehaviorComponent);
}

void GfComBehaviorEnemy::StateFieldMove::OnLeave(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InNextState)
{
	InBehaviorComponent->bLanded = false;
}

void GfComBehaviorEnemy::StateFieldMove::OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (InBehaviorComponent->IsStateCondMatch(GfEnemyState_FieldSquadMember))
	{
		SwitchState(GfEnemyState_FieldSquadMember);

		return;
	}

	if (gmk::RouteNavi* GmkRouteNavi = InBehaviorComponent->GetGmkRouteNavi())
	{
		GoalPointIndex = GmkRouteNavi->GetGoalPointIndex();
	}

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);

	UpdateMoveSpeed(InBehaviorComponent);

	if (not MoveFlags)
	{
		if (gmk::RouteNavi* GmkRouteNavi = InBehaviorComponent->GetGmkRouteNavi())
		{
			if (GmkRouteNavi->GetRoute())
			{
				SpeedChangeElapsed += InUpdateInfo.ElapsedGameTime;

				if (SpeedChangeElapsed >= SpeedChangeTime)
				{
					SpeedChangeElapsed = 0.0f;

					GfEnemyMoveSpeed NewMoveSpeed;

					if (InBehaviorComponent->GetNextFieldState() == GfEnemyState_FieldMoveRun)
					{
						NewMoveSpeed = GfEnemyMoveSpeed_Run;
					}
					else
					{
						NewMoveSpeed = GfEnemyMoveSpeed_Walk;
					}

					InBehaviorComponent->ApplyFieldMoveSpeed(NewMoveSpeed);
				}
			}
		}
	}
}

void GfComBehaviorEnemy::StateFieldMove::UpdateMoveSpeed(GfComBehaviorEnemy* InBehaviorComponent)
{
	GfEnemyMoveType NewMoveType = GfEnemyMoveType_Default;

	if (MoveFlags & GfEnemyMoveFlag_Fly)
	{
		float Pitch = InBehaviorComponent->PitchRoll.GetPitch();

		if (Pitch < mm::Math::DegToRad(-10.0f))
		{
			NewMoveType = GfEnemyMoveType_ForceWalk;
		}
		else if (Pitch > mm::Math::DegToRad(5.0f))
		{
			NewMoveType = GfEnemyMoveType_ForceRun;
		}
		else
		{
			NewMoveType = GfEnemyMoveType_Default;
		}
	}

	if (MoveType != NewMoveType)
	{
		MoveType = NewMoveType;

		GfEnemyMoveSpeed NewMoveSpeed;

		if (MoveType == GfEnemyMoveType_ForceWalk)
		{
			NewMoveSpeed = GfEnemyMoveSpeed_Walk;
		}
		else if (MoveType == GfEnemyMoveType_ForceRun)
		{
			NewMoveSpeed = GfEnemyMoveSpeed_Run;
		}
		else
		{
			if (GetType() == GfEnemyState_FieldMoveRun)
			{
				NewMoveSpeed = GfEnemyMoveSpeed_Run;
			}
			else
			{
				NewMoveSpeed = GfEnemyMoveSpeed_Walk;
			}
		}

		InBehaviorComponent->ApplyFieldMoveSpeed(NewMoveSpeed);
	}
}

void GfComBehaviorEnemy::StateFieldMove::UpdateRouteNavi(GfComBehaviorEnemy* InBehaviorComponent)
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
}

void GfComBehaviorEnemy::StateFieldMove::SeqInitGoalPos(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateRouteNavi(InBehaviorComponent);

	if (InBehaviorComponent->IsArrivedToGoal())
	{
		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = "C_move";

		ExecCmd.Setup(ExecCmdParams);

		UpdateFunc = &StateFieldMove::SeqUpdateMove;
	}
	else
	{
		InBehaviorComponent->ExecTurnCmdToGoal();

		UpdateFunc = &StateFieldMove::SeqWaitTurnEnd;
	}
}

void GfComBehaviorEnemy::StateFieldMove::SeqIdleInfinite(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);
}

void GfComBehaviorEnemy::StateFieldMove::SeqWaitIdleAtRoutePoint(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (bIdleTurn)
	{
		InBehaviorComponent->ExecTurnCmdAccurately(IdleTurnAngle);
	}

	UpdateFunc = &StateFieldMove::SeqWaitTurnEndAtRoutePoint;
}

void GfComBehaviorEnemy::StateFieldMove::SeqWaitTurnEndAtRoutePoint(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	const char* Command = nullptr;

	switch (IdleType)
	{
		case GfEnemyRoutePointIdleType_UniqueA:
			Command = "C_uniqueA";
			break;
		case GfEnemyRoutePointIdleType_UniqueB:
			Command = "C_uniqueB";
			break;
		case GfEnemyRoutePointIdleType_SpecialA:
			Command = "C_specialA_00";
			break;
		case GfEnemyRoutePointIdleType_SpecialB:
			Command = "C_specialB_00";
			break;
	}

	if (Command)
	{
		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = Command;

		ExecCmd.Setup(ExecCmdParams);
	}

	Elapsed = 0.0f;
	UpdateFunc = &StateFieldMove::SeqPlayMotionAtRoutePoint;
}

void GfComBehaviorEnemy::StateFieldMove::SeqPlayMotionAtRoutePoint(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (IdleType == GfEnemyRoutePointIdleType_UniqueB)
	{
		if (GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent())
		{
			if (const char* AsmState = AsmComponent->GetState())
			{
				if (not mm::String::Equals(AsmState, "S_idle"))
				{
					return;
				}
			}
		}
	}
	else
	{
		if (mm::OneOf(IdleType, GfEnemyRoutePointIdleType_SpecialA, GfEnemyRoutePointIdleType_SpecialB))
		{
			InBehaviorComponent->ExtractLocomotion();
		}

		if (IdleDuration == 0.0f)
		{
			return;
		}

		Elapsed += InUpdateInfo.ElapsedGameTime;

		if (Elapsed < IdleDuration)
		{
			return;
		}
	}

	const char* Command = nullptr;

	switch (IdleType)
	{
		case GfEnemyRoutePointIdleType_SpecialA:
			Command = "C_specialA_02";
			break;
		case GfEnemyRoutePointIdleType_SpecialB:
			Command = "C_specialB_02";
			break;
	}

	if (Command)
	{
		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = Command;

		ExecCmd.Setup(ExecCmdParams);

		UpdateFunc = &StateFieldMove::SeqPlayMotionEndAtRoutePoint;
	}
	else
	{
		InBehaviorComponent->ExecTurnCmdToGoal();

		UpdateFunc = &StateFieldMove::SeqWaitTurnEnd;
	}

	UpdateRouteNavi(InBehaviorComponent);
}

void GfComBehaviorEnemy::StateFieldMove::SeqPlayMotionEndAtRoutePoint(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (mm::OneOf(IdleType, GfEnemyRoutePointIdleType_SpecialA, GfEnemyRoutePointIdleType_SpecialB))
	{
		InBehaviorComponent->ExtractLocomotion();
	}

	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (mm::OneOf(IdleType, GfEnemyRoutePointIdleType_SpecialA, GfEnemyRoutePointIdleType_SpecialB))
	{
		UpdateFunc = &StateFieldMove::SeqWaitSyncLocomotion;
	}
	else
	{
		InBehaviorComponent->ExecTurnCmdToGoal();

		UpdateFunc = &StateFieldMove::SeqWaitTurnEnd;
	}
}

void GfComBehaviorEnemy::StateFieldMove::SeqWaitSyncLocomotion(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	InBehaviorComponent->ExtractLocomotion();

	if (GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent())
	{
		const char* AsmState = AsmComponent->GetState();

		if (not AsmState or not mm::String::Equals(AsmState, "S_idle"))
		{
			return;
		}
	}

	if (gmk::RouteNavi* GmkRouteNavi = InBehaviorComponent->GetGmkRouteNavi())
	{
		GmkRouteNavi->UpdateGoalPos();
	}

	InBehaviorComponent->ExecTurnCmdToGoal();

	UpdateFunc = &StateFieldMove::SeqWaitTurnEnd;
}

void GfComBehaviorEnemy::StateFieldMove::SeqWaitTurnEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateFieldMove::SeqUpdateMove;

	GfEnemyMoveSpeed NewMoveSpeed;

	if (GetType() == GfEnemyState_FieldMoveRun)
	{
		NewMoveSpeed = GfEnemyMoveSpeed_Run;
	}
	else
	{
		NewMoveSpeed = GfEnemyMoveSpeed_Walk;
	}

	InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Idle, NewMoveSpeed);
}

void GfComBehaviorEnemy::StateFieldMove::SeqUpdateMove(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	InBehaviorComponent->ExecTurnCmdToGoal();

	if (not InBehaviorComponent->IsTurnEnd())
	{
		UpdateFunc = &StateFieldMove::SeqWaitTurnEnd;

		return;
	}

	UpdateRouteNavi(InBehaviorComponent);

	if (gmk::RouteNavi* GmkRouteNavi = InBehaviorComponent->GetGmkRouteNavi())
	{
		if (GoalPointIndex != GmkRouteNavi->GetGoalPointIndex())
		{
			if (gmk::ObjRoute* GmkRouteObj = GmkRouteNavi->GetRoute())
			{
				if (bStopAtEnd)
				{
					if (mm::OneOf(GoalPointIndex, 0, (GmkRouteObj->GetPointCount() - 1)))
					{
						GfFieldExecCmdParams ExecCmdParams;

						ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
						ExecCmdParams.Command = "C_walkend";

						ExecCmd.Setup(ExecCmdParams);

						UpdateFunc = &StateFieldMove::SeqIdleInfinite;
					}
				}
				else
				{
					if (gmk::ObjRoutedEnemyPoint* GmkRoutedEnemyPointObj = GmkRouteObj->GetPoint(GoalPointIndex)->As<gmk::ObjRoutedEnemyPoint>())
					{
						if (GmkRoutedEnemyPointObj->IsWaitIdle())
						{
							GfFieldExecCmdParams ExecCmdParams;

							ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
							ExecCmdParams.Command = "C_walkend";

							ExecCmd.Setup(ExecCmdParams);

							bIdleTurn = GmkRoutedEnemyPointObj->IsIdleTurn();
							IdleTurnAngle = GmkRoutedEnemyPointObj->GetIdleTurnAngle();
							IdleType = (GfEnemyRoutePointIdleType)GmkRoutedEnemyPointObj->GetIdleType();
							IdleDuration = GmkRoutedEnemyPointObj->GetIdleDuration();

							UpdateFunc = &StateFieldMove::SeqWaitIdleAtRoutePoint;
						}
					}
				}
			}
		}
	}

	if (InBehaviorComponent->IsFly() and InBehaviorComponent->GetObj()->GetAsmComponent())
	{
		if (gmk::RouteNavi* GmkRouteNavi = InBehaviorComponent->GetGmkRouteNavi())
		{
			if (IdleType == GfEnemyRoutePointIdleType_Landing)
			{
				if (gmk::ObjRoute* GmkRouteObj = GmkRouteNavi->GetRoute())
				{
					mm::Vec3 LandingPosition;

					if (GmkRouteObj->GetPointPos(LandingPosition, GoalPointIndex))
					{
						InBehaviorComponent->GoalPosition = LandingPosition;

						if (GmkRouteNavi->IsArrived(LandingPosition, InBehaviorComponent->GetPosition()))
						{
							GfFieldExecCmdParams ExecCmdParams;

							ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
							ExecCmdParams.Command = "C_idle";

							ExecCmd.Setup(ExecCmdParams);

							UpdateFunc = &StateFieldMove::SeqWaitIdleBeforeLanding;

							InBehaviorComponent->bLanded = true;
						}
					}
				}
			}
		}
	}

	InBehaviorComponent->MoveToGoal(InUpdateInfo);
}

void GfComBehaviorEnemy::StateFieldMove::SeqWaitIdleBeforeLanding(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_specialA_00";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateFieldMove::SeqMoveToBeginLanding;

	InBehaviorComponent->PitchRoll.SetEnablePitch(false);
	InBehaviorComponent->MoveSpeed.Reset();
}

void GfComBehaviorEnemy::StateFieldMove::SeqMoveToBeginLanding(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();

	if (ExecCmd.IsEndNow())
	{
		AsmComponent->SetLocalTime(0.0f);
		AsmComponent->SetSpeed(1.0f);

		anm::Transform LocomotionTransform = anm::Transform::Identity;

		if (const char* AsmState = AsmComponent->GetState())
		{
			float LocomotionTime = 1.0f;

			if (not AsmComponent->GetDuration(AsmState, LocomotionTime) or LocomotionTime < MM_SMALL_FLOAT)
			{
				LocomotionTime = 1.0f;
			}

			AsmComponent->GetLocomotionReference(AsmState, LocomotionTime, LocomotionTransform);
		}

		const fw::Transform& Transform = InBehaviorComponent->GetTransform();
		mm::Vec3 LocomotionTranslation = mm::Quat::Rotate(Transform.Rotation, LocomotionTransform.Position);

		for (uint32 i = 0; i < 3; ++i)
		{
			if (mm::Math::Abs(LocomotionTranslation[i]) > MM_SMALL_FLOAT)
			{
				LandingSpeed[i] = (InBehaviorComponent->GoalPosition[i] - Transform.Position[i]) / LocomotionTranslation[i];
			}
			else
			{
				LandingSpeed[i] = 1.0f;
			}
		}
	}

	const char* AsmState = AsmComponent->GetState();

	if (not AsmState or mm::String::Equals(AsmState, "S_specialA_00"))
	{
		GfComTransform* TransformComponent = InBehaviorComponent->GetObj()->GetTransformComponent();
		fw::Transform LocomotionTransform = AsmComponent->GetLocomotionTransform();

		TransformComponent->SetPosition(TransformComponent->GetPosition() + mm::Quat::Rotate(TransformComponent->GetRotation(), LocomotionTransform.Position) * LandingSpeed * AsmComponent->GetSpeed());
	}
	else
	{
		Elapsed = 0.0f;
		UpdateFunc = &StateFieldMove::SeqLandingIdle;
	}
}

void GfComBehaviorEnemy::StateFieldMove::SeqLandingIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	Elapsed += InUpdateInfo.ElapsedGameTime;

	if (InBehaviorComponent->bChangeBattleAfterIdle or Elapsed >= IdleDuration)
	{
		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = "C_specialA_02";

		ExecCmd.Setup(ExecCmdParams);

		UpdateFunc = &StateFieldMove::SeqWaitTakeOffEnd;
	}
}

void GfComBehaviorEnemy::StateFieldMove::SeqWaitTakeOffEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent();
	const char* AsmState = AsmComponent->GetState();

	if (AsmState and not mm::String::Equals(AsmState, "S_specialA_02"))
	{
		if (gmk::RouteNavi* GmkRouteNavi = InBehaviorComponent->GetGmkRouteNavi())
		{
			if (GmkRouteNavi->GetRoute())
			{
				gmk::RouteInitResult InitResult;

				GmkRouteNavi->Init(InitResult, GmkRouteNavi->GetGoalPointIndex(), 0.0f);

				InBehaviorComponent->GoalPosition = InitResult.Pos;

				GfFieldExecCmdParams ExecCmdParams;

				ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
				ExecCmdParams.Command = "C_move";

				ExecCmd.Setup(ExecCmdParams);

				UpdateFunc = &StateFieldMove::SeqUpdateMove;

				InBehaviorComponent->PitchRoll.SetEnablePitch(true);
				InBehaviorComponent->bLanded = false;

				GfEnemyMoveSpeed NewMoveSpeed;

				if (GetType() == GfEnemyState_FieldMoveRun)
				{
					NewMoveSpeed = GfEnemyMoveSpeed_Run;
				}
				else
				{
					NewMoveSpeed = GfEnemyMoveSpeed_Walk;
				}

				InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Idle, NewMoveSpeed);

				IdleType = GfEnemyRoutePointIdleType_None;

				return;
			}
		}
	}

	GfComTransform* TransformComponent = InBehaviorComponent->GetObj()->GetTransformComponent();
	fw::Transform LocomotionTransform = AsmComponent->GetLocomotionTransform();

	TransformComponent->SetPosition(TransformComponent->GetPosition() + mm::Quat::Rotate(TransformComponent->GetRotation(), LocomotionTransform.Position) * AsmComponent->GetSpeed());
}

void GfComBehaviorEnemy::StateFieldHome::OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState)
{
	GfObjAcc ObjAcc(InBehaviorComponent->GetObjHandle());

	if (ObjAcc.IsEnemyBlade())
	{
		SwitchState(GfEnemyState_FieldBlade);

		return;
	}

	if (gmk::ObjSalvageLocator* GmkSalvageLocatorObj = InBehaviorComponent->GetGmkObj()->TryAs<gmk::ObjSalvageLocator>())
	{
		if (GfGameManager::IsEnemyChangeBattleOk())
		{
			GmkSalvageLocatorObj->SyncDepopTreasure();
		}
		else
		{
			GmkSalvageLocatorObj->OnEnemyHome();
		}
	}

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_idle";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateFieldHome::SeqWaitIdle;
	Elapsed = 0.0f;
	bDestroy = false;
}

void GfComBehaviorEnemy::StateFieldHome::OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not bDestroy)
	{
		Elapsed += InUpdateInfo.ElapsedGameTime;

		if (Elapsed > 10.0f)
		{
			bDestroy = true;

			GfSmallComDestroyGameObj::Create(InBehaviorComponent->GetObjHandle());
		}
	}

	if (not bDestroy and InBehaviorComponent->IsStateCondMatch(GfEnemyState_FieldIdle) and InBehaviorComponent->IsArrivedToGoal())
	{
		bDestroy = true;

		GfSmallComDestroyGameObj::Create(InBehaviorComponent->GetObjHandle());
	}

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorEnemy::StateFieldHome::SeqWaitIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (ExecCmd.IsEndNow())
	{
		UpdateFunc = &StateFieldHome::SeqInitHomePos;
	}
}

void GfComBehaviorEnemy::StateFieldHome::SeqInitHomePos(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (gmk::RouteNavi* GmkRouteNavi = InBehaviorComponent->GetGmkRouteNavi())
	{
		if (GmkRouteNavi->IsValid())
		{
			GmkRouteNavi->Update(InBehaviorComponent->GetPosition());

			if (GmkRouteNavi->IsValidGoalPoint())
			{
				InBehaviorComponent->GoalPosition = GmkRouteNavi->GetGoalPosition();

				InBehaviorComponent->ExecTurnCmdToGoal();

				UpdateFunc = &StateFieldHome::SeqWaitTurnEnd;
			}
		}
	}
	else
	{
		InBehaviorComponent->GoalPosition = InBehaviorComponent->GetObjSetup()->Position;

		InBehaviorComponent->ExecTurnCmdToGoal();

		UpdateFunc = &StateFieldHome::SeqWaitTurnEnd;
	}
}

void GfComBehaviorEnemy::StateFieldHome::SeqWaitTurnEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Walk);

	UpdateFunc = &StateFieldHome::SeqMoveToHomePos;

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_move";

	ExecCmd.Setup(ExecCmdParams);
}

void GfComBehaviorEnemy::StateFieldHome::SeqMoveToHomePos(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	InBehaviorComponent->MoveToGoal(InUpdateInfo);
}

void GfComBehaviorEnemy::StateFieldSquadMember::OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState)
{
	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_idle";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateFieldSquadMember::SeqUpdateIdle;
}

void GfComBehaviorEnemy::StateFieldSquadMember::OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	bGoalReached = GoalDistance < 0.1f;

	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);

	if (InBehaviorComponent->IsSquadMember())
	{
		mm::Vec3 Position = InBehaviorComponent->GetPosition();

		InBehaviorComponent->SquadNavi.Update(Position);

		mm::Vec3 GoalPosition;
		float GoalRotation;

		if (InBehaviorComponent->SquadNavi.GetGoalPosRot(GoalPosition, GoalRotation))
		{
			InBehaviorComponent->GoalPosition = GoalPosition;

			GoalDistance = mm::Vec3::DistanceXZ(Position, GoalPosition);

			if (not bGoalReached)
			{
				GfEnemyMoveSpeed NewMoveSpeed;

				if (GoalDistance < 0.5f)
				{
					NewMoveSpeed = GfEnemyMoveSpeed_Idle;
				}
				else if (GoalDistance < 1.0f)
				{
					NewMoveSpeed = GfEnemyMoveSpeed_Walk;
				}
				else
				{
					NewMoveSpeed = GfEnemyMoveSpeed_Run;
				}

				InBehaviorComponent->ApplyFieldMoveSpeed(NewMoveSpeed);
			}
		}
	}
	else if (InBehaviorComponent->IsSquadLeader())
	{
		SwitchState(GfEnemyState_FieldIdle);
	}
}

void GfComBehaviorEnemy::StateFieldSquadMember::SeqUpdateIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	mm::Vec3 GoalPosition;
	float GoalRotation;

	if (InBehaviorComponent->SquadNavi.GetGoalPosRot(GoalPosition, GoalRotation))
	{
		InBehaviorComponent->ExecTurnCmd(GoalRotation);

		UpdateFunc = &StateFieldSquadMember::SeqWaitTurnEnd;
	}
}

void GfComBehaviorEnemy::StateFieldSquadMember::SeqUpdateMove(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	mm::Vec3 GoalPosition;
	float GoalRotation;

	if (bGoalReached and InBehaviorComponent->SquadNavi.GetGoalPosRot(GoalPosition, GoalRotation))
	{
		InBehaviorComponent->ExecTurnCmd(GoalRotation);

		UpdateFunc = &StateFieldSquadMember::SeqWaitTurnEnd;
	}
	else
	{
		InBehaviorComponent->ExecTurnCmdToGoal();

		if (InBehaviorComponent->IsTurnEnd())
		{
			InBehaviorComponent->MoveToGoal(InUpdateInfo);
		}
		else
		{
			UpdateFunc = &StateFieldSquadMember::SeqWaitTurnEnd;
		}
	}
}

void GfComBehaviorEnemy::StateFieldSquadMember::SeqWaitTurnEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not InBehaviorComponent->IsTurnEnd())
	{
		return;
	}

	if (bGoalReached)
	{
		InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Idle);

		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = "C_idle";

		ExecCmd.Setup(ExecCmdParams);

		UpdateFunc = &StateFieldSquadMember::SeqUpdateIdle;
	}
	else
	{
		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = "C_move";

		ExecCmd.Setup(ExecCmdParams);

		UpdateFunc = &StateFieldSquadMember::SeqUpdateMove;
	}
}

void GfComBehaviorEnemy::StateFieldBlade::OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState)
{
	InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Idle);

	GfFieldExecCmdParams ExecCmdParams;

	ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
	ExecCmdParams.Command = "C_idle";

	ExecCmd.Setup(ExecCmdParams);

	UpdateFunc = &StateFieldBlade::SeqWaitIdle;
}

void GfComBehaviorEnemy::StateFieldBlade::OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateFunc.TryInvoke(this, InBehaviorComponent, InUpdateInfo);
}

void GfComBehaviorEnemy::StateFieldBlade::SeqWaitIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	if (ExecCmd.IsEndNow())
	{
		UpdateFunc = &StateFieldBlade::SeqIdle;
	}
}

void GfComBehaviorEnemy::StateFieldBlade::SeqIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfObjAcc DriverObjAcc(GfMountManager::GetObjHandle(InBehaviorComponent->GetObjHandle(), GfObjMountSlot_Weapon, GfObjMountType_In));

	if (not DriverObjAcc.IsValidTransform())
	{
		return;
	}

	mm::Vec3 DriverPos = DriverObjAcc.GetWorldTransform().Position;
	mm::Vec3 BladePos = InBehaviorComponent->GetTransform().Position;
	GfDataObjAcc DataAcc(InBehaviorComponent->GetObjHandle());

	if (mm::Vec3::DistanceSqr(BladePos, DriverPos) >= mm::Math::Sqr(RSC_En_EnRadius(DataAcc.GetEnemyResourceId()) + 4.0f))
	{
		InBehaviorComponent->GoalPosition = DriverPos;
		InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Walk);

		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = "C_move";

		ExecCmd.Setup(ExecCmdParams);

		UpdateFunc = &StateFieldBlade::SeqMoveToDriver;
	}
}

void GfComBehaviorEnemy::StateFieldBlade::SeqMoveToDriver(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ExecCmd.Update(InUpdateInfo.ElapsedGameTime);

	if (not ExecCmd.IsEnd())
	{
		return;
	}

	InBehaviorComponent->MoveToGoal(InUpdateInfo);

	bool bGoalReached = true;
	GfObjAcc DriverObjAcc(GfMountManager::GetObjHandle(InBehaviorComponent->GetObjHandle(), GfObjMountSlot_Weapon, GfObjMountType_In));

	if (DriverObjAcc.IsValidTransform())
	{
		mm::Vec3 DriverPos = DriverObjAcc.GetWorldTransform().Position;
		mm::Vec3 BladePos = InBehaviorComponent->GetTransform().Position;
		GfDataObjAcc DataAcc(InBehaviorComponent->GetObjHandle());

		InBehaviorComponent->GoalPosition = DriverPos;

		if (mm::Vec3::DistanceSqr(BladePos, DriverPos) > mm::Math::Sqr(RSC_En_EnRadius(DataAcc.GetEnemyResourceId()) + 1.0f))
		{
			bGoalReached = false;
		}
	}

	if (bGoalReached)
	{
		InBehaviorComponent->ApplyFieldMoveSpeed(GfEnemyMoveSpeed_Idle);

		GfFieldExecCmdParams ExecCmdParams;

		ExecCmdParams.ObjHandle = InBehaviorComponent->GetObjHandle();
		ExecCmdParams.Command = "C_walkend";

		ExecCmd.Setup(ExecCmdParams);

		UpdateFunc = &StateFieldBlade::SeqWaitIdle;
	}
}
