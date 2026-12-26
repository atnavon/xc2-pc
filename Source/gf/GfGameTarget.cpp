#include "GfGameTarget.h"

#include "GfComTransform.h"
#include "GfEventManager.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameObjSearch.h"
#include "GfGamePlayerCamera.h"
#include "GfGameUtil.h"
#include "GfGameVisible.h"
#include "GfManager.h"
#include "GfMenuManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjPropertyPc.h"
#include "GfObjUtil.h"
#include "GfPcCommon.h"
#include "GfSmallComChangeTarget.h"

#include "btl/BattleChallengeManager.h"
#include "btl/BattleGlobal.h"
#include "btl/UIManager.h"

#include "fw/ParamList.h"
#include "fw/ReferenceFrame.h"

void GfGameTarget::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateImpl(InUpdateInfo);
}

bool GfGameTarget::IsActive()
{
	return This->StateMachine.GetState() != GfGameTargetState_Inactive;
}

bool GfGameTarget::IsLockTarget()
{
	return This->bLock;
}

void GfGameTarget::LockTarget(bool bInEnable)
{
	This->bLock = bInEnable;
}

void GfGameTarget::ChangeTarget(GfObjHandle InObjHandle)
{
	This->SetTarget(InObjHandle);
	This->NotifyTarget();
}

void GfGameTarget::SetTargetModeBattle(bool bInEnable)
{
	if (bInEnable)
	{
		if (This->StateMachine.GetState() != GfGameTargetState_Battle)
		{
			This->StateMachine.SetState(GfGameTargetState_Battle);
		}
	}
	else
	{
		if (This->StateMachine.GetState() == GfGameTargetState_Battle)
		{
			This->StateMachine.SetState(GfGameTargetState_Auto);
		}
	}

	This->NotifyTarget();
}

void GfGameTarget::DisableAccessTarget()
{
	GfGameObjSearch::EnableSearch(This->AccessSearchHandle, false);
}

GfGameTarget::GfGameTarget()
	: StateMachine(GfMem_Program)
{
	Params = GfManager::GetParamList(GfParamList_Target)->GetParam<GfGameTargetParams>(0);

	StateMachine.BeginSetup(this, GfGameTargetState_COUNT);
	StateMachine.AddState<StateInactive>(GfGameTargetState_Inactive);
	StateMachine.AddState<StateAuto>(GfGameTargetState_Auto);
	StateMachine.AddState<StateEnemy>(GfGameTargetState_Enemy);
	StateMachine.AddState<StateBattle>(GfGameTargetState_Battle);
	StateMachine.EndSetup();
	StateMachine.SetState(GfGameTargetState_Inactive);

	PadRelay.Bind(GfPadResource_Target, GfMem_Program);
	PadRelay.BindAction("change_mode", this, &GfGameTarget::ActionChangeMode);
	PadRelay.BindAction("select_right", this, &GfGameTarget::ActionSelectRight);
	PadRelay.BindAction("select_left", this, &GfGameTarget::ActionSelectLeft);
	PadRelay.BindAction("close_target_on", this, &GfGameTarget::ActionStartNearTarget);
	PadRelay.BindAction("close_target_off", this, &GfGameTarget::ActionJudgeNearTarget);

	GfEventManager::AddListener(this);
}

GfGameTarget::~GfGameTarget()
{
	GfEventManager::RemoveListener(this);

	PadRelay.Unbind();

	StateMachine.Cleanup();

	DestroyObjSearch();
}

void GfGameTarget::IGfEvent_PartyLeaderChange(GfObjHandle InObjHandle)
{
	if (StateMachine.GetState() != GfGameTargetState_Inactive)
	{
		ResetTarget();

		StateMachine.SetState(GfGameTargetState_Inactive);
	}
}

void GfGameTarget::IGfEvent_SwapFormation(uint32 InFormationIndex1, uint32 InFormationIndex2)
{
	if (StateMachine.GetState() != GfGameTargetState_Inactive)
	{
		GfObjHandle ControlMover = GfGameManager::GetControlMover();

		if (GfObj* PrevPcObj = GfObjUtil::GetObj(PcObjHandle))
		{
			GfMsgGameChangeTarget ChangeTargetMsg;

			ChangeTargetMsg.ObjHandle = GfObjHandle();

			PrevPcObj->ReceiveMessage(ChangeTargetMsg);
		}

		if (GfObj* NewPcObj = GfObjUtil::GetObj(ControlMover))
		{
			GfMsgGameChangeTarget ChangeTargetMsg;

			ChangeTargetMsg.ObjHandle = TargetObjHandle;

			NewPcObj->ReceiveMessage(ChangeTargetMsg);
		}

		PcObjHandle = ControlMover;

		if (GfObj* PcObj = GfObjUtil::GetObj(ControlMover))
		{
			fw::ReferenceFrame* Frame = PcObj->GetTransformComponent()->GetFrame();

			GfGameObjSearch::GetInfo(EnemySearchHandle)->Params.Frame = Frame;
			GfGameObjSearch::GetInfo(AccessSearchHandle)->Params.Frame = Frame;
		}
	}
}

void GfGameTarget::UpdateImpl(const fw::UpdateInfo& InUpdateInfo)
{
	if (bShift)
	{
		ShiftElapsed += InUpdateInfo.ElapsedGameTime;

		if (ShiftElapsed >= Params->ResetTime)
		{
			btl::BattleGlobal::NotifyShiftTimeOver();
		}
	}

	bChangeMode = false;
	bSelectRight = false;
	bSelectLeft = false;
	bSelectNear = false;

	PadRelay.Update();

	if (not GfGameManager::IsEnableFieldBattleTarget())
	{
		if (StateMachine.GetState() != GfGameTargetState_Inactive)
		{
			ResetTarget();
			NotifyTarget();

			StateMachine.SetState(GfGameTargetState_Inactive);
		}
	}

	if (bFade)
	{
		FadeElapsed += InUpdateInfo.ElapsedGameTime;

		if (FadeElapsed >= Params->FadeTime)
		{
			ResetTarget();
		}
	}

	StateMachine.Update(InUpdateInfo);

	NotifyTarget();
}

void GfGameTarget::CreateObjSearch()
{
	MM_ASSERT(not EnemySearchHandle);
	MM_ASSERT(not AccessSearchHandle);

	fw::ReferenceFrame* Frame = nullptr;

	if (GfObj* PcObj = GfObjUtil::GetObj(PcObjHandle))
	{
		Frame = PcObj->GetTransformComponent()->GetFrame();
	}

	GfGameObjSearchParams EnemySearchParams;

	mm::Bit::Set(EnemySearchParams.ObjTypeBitmap, GfObjType_Enemy);

	EnemySearchParams.Frame = Frame;

	EnemySearchHandle = GfGameObjSearch::CreateSearch(EnemySearchParams);

	GfGameObjSearchParams AccessSearchParams;

	mm::Bit::Set(AccessSearchParams.ObjTypeBitmap, GfObjType_Npc);
	mm::Bit::Set(AccessSearchParams.ObjTypeBitmap, GfObjType_Gimmick);

	AccessSearchParams.CondFlags.Set(GfGameObjSearchCondFlag_Radius);
	AccessSearchParams.MaxRadius = Params->NearRadius;
	AccessSearchParams.ExcludeObjHandle = PcObjHandle;
	AccessSearchParams.Frame = Frame;

	AccessSearchHandle = GfGameObjSearch::CreateSearch(AccessSearchParams);
}

void GfGameTarget::DestroyObjSearch()
{
	if (EnemySearchHandle)
	{
		GfGameObjSearch::DestroySearch(EnemySearchHandle);

		EnemySearchHandle = GfObjSearchHandle();
	}

	if (AccessSearchHandle)
	{
		GfGameObjSearch::DestroySearch(AccessSearchHandle);

		AccessSearchHandle = GfObjSearchHandle();
	}
}

void GfGameTarget::SetTarget(GfObjHandle InObjHandle)
{
	if (TargetObjHandle != InObjHandle)
	{
		TargetObjHandle = InObjHandle;
		bNotify = true;
		bFade = false;
	}
}

bool GfGameTarget::SetTargetNearest(const GfGameObjResultList* InResults)
{
	bool bSwim = IsSwim();

	for (GfGameObjSearchResult* SearchResult : *InResults)
	{
		if (GfGameUtil::IsEnableTarget(SearchResult->ObjHandle))
		{
			if (SearchResult->bVisible)
			{
				if (GfObjUtil::GetType(SearchResult->ObjHandle) == GfObjType_Enemy or mm::Math::Abs(SearchResult->Angle) <= Params->NearAngle)
				{
					if (not bSwim or IsWaterHole(SearchResult->ObjHandle))
					{
						SetTarget(SearchResult->ObjHandle);

						return true;
					}
				}
			}
		}
	}

	return false;
}

bool GfGameTarget::SetTargetNearestEnemy(const GfGameObjResultList* InResults)
{
	GfObjHandle BestObjHandle;

	for (GfGameObjSearchResult* SearchResult : *InResults)
	{
		if (GfGameUtil::IsEnableTarget(SearchResult->ObjHandle))
		{
			if (GfGameVisible::IsVisible(SearchResult->ObjHandle))
			{
				BestObjHandle = SearchResult->ObjHandle;

				break;
			}
			else if (not BestObjHandle)
			{
				BestObjHandle = SearchResult->ObjHandle;
			}
		}
	}

	if (BestObjHandle)
	{
		SetTarget(BestObjHandle);

		return true;
	}
	else
	{
		SetTarget(GfObjHandle());

		return false;
	}
}

bool GfGameTarget::SetTargetNearestEnemyBattle(const GfGameObjResultList* InResults)
{
	GfObjHandle BestObjHandle;

	for (GfGameObjSearchResult* SearchResult : *InResults)
	{
		if (GfGameUtil::IsEnableTargetBattle(SearchResult->ObjHandle) and GfObjUtil::IsBattle(SearchResult->ObjHandle))
		{
			if (GfGameVisible::IsVisible(SearchResult->ObjHandle))
			{
				BestObjHandle = SearchResult->ObjHandle;

				break;
			}
			else if (not BestObjHandle)
			{
				BestObjHandle = SearchResult->ObjHandle;
			}
		}
	}

	if (BestObjHandle)
	{
		SetTarget(BestObjHandle);

		return true;
	}
	else
	{
		SetTarget(GfObjHandle());

		return false;
	}
}

void GfGameTarget::SelectTarget(const GfGameObjResultList* InResults)
{
	if (not bSelectLeft and not bSelectRight)
	{
		return;
	}

	GfGameObjSearchResult* CurResult = nullptr;

	for (GfGameObjSearchResult* SearchResult : *InResults)
	{
		if (SearchResult->ObjHandle == TargetObjHandle)
		{
			CurResult = SearchResult;

			break;
		}
	}

	if (not CurResult)
	{
		return;
	}

	GfGameObjSearchResult* WrapResult = CurResult;
	GfGameObjSearchResult* NextResult = nullptr;

	for (GfGameObjSearchResult* SearchResult : *InResults)
	{
		if (SearchResult->bVisible)
		{
			if (GfObjUtil::GetType(SearchResult->ObjHandle) == GfObjType_Enemy or mm::Math::Abs(SearchResult->Angle) <= Params->NearAngle)
			{
				if (GfGameUtil::IsEnableTarget(SearchResult->ObjHandle))
				{
					if (bSelectLeft)
					{
						if (SearchResult->ViewAngle < WrapResult->ViewAngle)
						{
							WrapResult = SearchResult;
						}

						if (not NextResult or SearchResult->ViewAngle < NextResult->ViewAngle)
						{
							if (SearchResult->ViewAngle > CurResult->ViewAngle)
							{
								NextResult = SearchResult;
							}
						}
					}
					else
					{
						if (SearchResult->ViewAngle > WrapResult->ViewAngle)
						{
							WrapResult = SearchResult;
						}

						if (not NextResult or SearchResult->ViewAngle > NextResult->ViewAngle)
						{
							if (SearchResult->ViewAngle < CurResult->ViewAngle)
							{
								NextResult = SearchResult;
							}
						}
					}
				}
			}
		}
	}

	if (NextResult)
	{
		SetTarget(NextResult->ObjHandle);
	}
	else
	{
		SetTarget(WrapResult->ObjHandle);
	}
}

void GfGameTarget::ResetTarget()
{
	SetTarget(GfObjHandle());
}

void GfGameTarget::FadeOutTarget()
{
	if (TargetObjHandle and not bFade)
	{
		bFade = true;
		FadeElapsed = 0.0f;
	}
}

void GfGameTarget::NotifyTarget()
{
	if (not bNotify)
	{
		return;
	}

	if (GfObj* PcObj = GfObjUtil::GetObj(PcObjHandle))
	{
		GfMsgGameChangeTarget ChangeTargetMsg;

		ChangeTargetMsg.ObjHandle = TargetObjHandle;

		PcObj->ReceiveMessage(ChangeTargetMsg);
	}

	GfGamePlayerCamera::SetTargetObj(TargetObjHandle);
	GfSmallComChangeTarget::Create(TargetObjHandle);

	if (GfObj* TargetObj = GfObjUtil::GetObj(TargetObjHandle))
	{
		if (GfObjUtil::GetType(TargetObjHandle) == GfObjType_Enemy)
		{
			GfMsgFxRimBloomTarget RimBloomTargetMsg;

			TargetObj->ReceiveMessage(RimBloomTargetMsg);
		}
	}

	bNotify = false;
}

bool GfGameTarget::IsSwim()
{
	if (GfObjPropertyPc* ObjPropertyPc = GfObjUtil::GetPropertyPc(GfGameManager::GetControlMover()))
	{
		if (ObjPropertyPc->State == GfPropertyPcState_Water)
		{
			return true;
		}
	}

	return false;
}

bool GfGameTarget::IsWaterHole(GfObjHandle InObjHandle)
{
	GfMsgPcFieldGetAccessType GetAccessTypeMsg;

	GfObjUtil::GetObj(InObjHandle)->ReceiveMessage(GetAccessTypeMsg);

	return GetAccessTypeMsg.Type == GfPcAccessType_Warp;
}

bool GfGameTarget::IsEnableActionTarget()
{
	if (btl::UIManager::IsPlayerBattle() and btl::BattleGlobal::IsPlayerAutoOperate())
	{
		return false;
	}

	if (btl::BattleGlobal::IsPause())
	{
		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	return true;
}

bool GfGameTarget::IsEnableActionSelectTarget()
{
	if (btl::BattleGlobal::IsPause())
	{
		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (btl::UIManager::IsPlayerBattle() and not btl::BattleGlobal::IsShift())
	{
		return false;
	}

	if (IsLockTarget())
	{
		return false;
	}

	if (btl::BattleGlobal::IsPlayerAutoOperate())
	{
		return false;
	}

	return true;
}

void GfGameTarget::ActionChangeMode()
{
	if (not btl::UIManager::IsPlayerBattle())
	{
		bChangeMode = true;
		bShift = false;
	}
}

void GfGameTarget::ActionSelectRight()
{
	if (IsEnableActionSelectTarget())
	{
		if (TargetObjHandle)
		{
			bSelectRight = true;
		}
		else
		{
			bSelectNear = true;
		}

		bShift = false;

		btl::UIManager::NotifyInput(btl::UIInputType_TargetRight);
	}
}

void GfGameTarget::ActionSelectLeft()
{
	if (IsEnableActionSelectTarget())
	{
		if (TargetObjHandle)
		{
			bSelectLeft = true;
		}
		else
		{
			bSelectNear = true;
		}

		bShift = false;

		btl::UIManager::NotifyInput(btl::UIInputType_TargetLeft);
	}
}

void GfGameTarget::ActionStartNearTarget()
{
	if (IsEnableActionTarget())
	{
		if (not bChangeMode)
		{
			ShiftElapsed = 0.0f;
			bShift = true;
		}
	}
}

void GfGameTarget::ActionJudgeNearTarget()
{
	if (bShift)
	{
		if (ShiftElapsed < Params->ResetTime)
		{
			if (IsEnableActionTarget())
			{
				bSelectNear = true;
			}
		}

		bShift = false;
	}

	btl::BattleGlobal::NotifyShiftNone();
}

void GfGameTarget::StateInactive::OnEnter(GfGameTarget* InGameTarget, GfGameTargetStateBase* InPrevState)
{
	InGameTarget->DestroyObjSearch();

	InGameTarget->PcObjHandle = GfObjHandle();
}

void GfGameTarget::StateInactive::OnLeave(GfGameTarget* InGameTarget, GfGameTargetStateBase* InNextState)
{
	if (InNextState)
	{
		InGameTarget->CreateObjSearch();
	}
}

void GfGameTarget::StateInactive::OnUpdate(GfGameTarget* InGameTarget, const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameManager::IsEnableFieldBattleTarget())
	{
		GfObjHandle ControlObjHandle = GfGameManager::GetControlMover();

		if (GfObj* ControlObj = GfObjUtil::GetObj(ControlObjHandle))
		{
			if (ControlObj->GetTransformComponent())
			{
				InGameTarget->PcObjHandle = ControlObjHandle;

				SwitchState(GfGameTargetState_Auto);
			}
		}
	}
}

void GfGameTarget::StateAuto::OnEnter(GfGameTarget* InGameTarget, GfGameTargetStateBase* InPrevState)
{
	GfGameObjSearch::EnableSearch(InGameTarget->AccessSearchHandle, true);

	if (not InGameTarget->SetTargetNearest(GfGameObjSearch::GetResults(InGameTarget->AccessSearchHandle)))
	{
		InGameTarget->ResetTarget();
	}
}

void GfGameTarget::StateAuto::OnLeave(GfGameTarget* InGameTarget, GfGameTargetStateBase* InNextState)
{
	GfGameObjSearch::EnableSearch(InGameTarget->AccessSearchHandle, false);

	InGameTarget->ResetTarget();
}

void GfGameTarget::StateAuto::OnUpdate(GfGameTarget* InGameTarget, const fw::UpdateInfo& InUpdateInfo)
{
	if (InGameTarget->bSelectRight or InGameTarget->bSelectLeft or InGameTarget->bSelectNear)
	{
		InGameTarget->SetTargetNearestEnemy(GfGameObjSearch::GetResults(InGameTarget->EnemySearchHandle));

		if (InGameTarget->TargetObjHandle)
		{
			SwitchState(GfGameTargetState_Enemy);

			return;
		}
	}

	if (not InGameTarget->SetTargetNearest(GfGameObjSearch::GetResults(InGameTarget->AccessSearchHandle)))
	{
		if (InGameTarget->TargetObjHandle)
		{
			bool bFade = false;

			if (not GfGameUtil::IsDisableTarget(InGameTarget->TargetObjHandle))
			{
				if (InGameTarget->IsSwim() and InGameTarget->IsWaterHole(InGameTarget->TargetObjHandle))
				{
					bFade = true;
				}
			}

			if (bFade)
			{
				InGameTarget->FadeOutTarget();
			}
			else
			{
				InGameTarget->ResetTarget();
			}
		}
	}
}

void GfGameTarget::StateEnemy::OnEnter(GfGameTarget* InGameTarget, GfGameTargetStateBase* InPrevState)
{
	if (not InGameTarget->TargetObjHandle)
	{
		const GfGameObjResultList* EnemyResults = GfGameObjSearch::GetResults(InGameTarget->EnemySearchHandle);

		if (not InGameTarget->SetTargetNearestEnemyBattle(EnemyResults))
		{
			InGameTarget->SetTargetNearestEnemy(EnemyResults);
		}
	}
}

void GfGameTarget::StateEnemy::OnUpdate(GfGameTarget* InGameTarget, const fw::UpdateInfo& InUpdateInfo)
{
	if (InGameTarget->bChangeMode)
	{
		SwitchState(GfGameTargetState_Auto);

		return;
	}

	const GfGameObjResultList* EnemyResults = GfGameObjSearch::GetResults(InGameTarget->EnemySearchHandle);

	if (InGameTarget->bSelectNear)
	{
		InGameTarget->SetTargetNearestEnemy(EnemyResults);
	}

	InGameTarget->SelectTarget(EnemyResults);

	if (GfGameUtil::IsDisableTargetBattle(InGameTarget->TargetObjHandle))
	{
		SwitchState(GfGameTargetState_Auto);
	}
}

void GfGameTarget::StateBattle::OnEnter(GfGameTarget* InGameTarget, GfGameTargetStateBase* InPrevState)
{
	if (not InGameTarget->TargetObjHandle)
	{
		const GfGameObjResultList* EnemyResults = GfGameObjSearch::GetResults(InGameTarget->EnemySearchHandle);

		if (not InGameTarget->SetTargetNearestEnemyBattle(EnemyResults))
		{
			InGameTarget->SetTargetNearestEnemy(EnemyResults);
		}
	}

	InGameTarget->bLock = false;
}

void GfGameTarget::StateBattle::OnLeave(GfGameTarget* InGameTarget, GfGameTargetStateBase* InNextState)
{
	InGameTarget->ResetTarget();

	InGameTarget->bLock = false;
}

void GfGameTarget::StateBattle::OnUpdate(GfGameTarget* InGameTarget, const fw::UpdateInfo& InUpdateInfo)
{
	if (InGameTarget->bLock)
	{
		return;
	}

	const GfGameObjResultList* EnemyResults = GfGameObjSearch::GetResults(InGameTarget->EnemySearchHandle);

	if (GfGameUtil::IsDisableTargetBattle(InGameTarget->TargetObjHandle))
	{
		InGameTarget->SetTargetNearestEnemyBattle(EnemyResults);

		if (btl::BattleChallengeManager::IsProc())
		{
			if (btl::BattleChallengeManager::IsWin())
			{
				InGameTarget->ResetTarget();
			}
			else if (not btl::BattleChallengeManager::IsResult())
			{
				if (GfGameUtil::IsDisableTargetBattle(InGameTarget->TargetObjHandle))
				{
					InGameTarget->SetTargetNearestEnemy(EnemyResults);
				}
			}
		}
	}
	else if (InGameTarget->bSelectNear)
	{
		InGameTarget->SetTargetNearestEnemy(EnemyResults);
	}

	InGameTarget->SelectTarget(EnemyResults);
}
