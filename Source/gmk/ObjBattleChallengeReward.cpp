#include "ObjBattleChallengeReward.h"

#include "Util.h"

#include "gf/GfBdat_BTL_ChBtl.h"
#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfBdat_RSC_TboxList.h"
#include "gf/GfComBehaviorGmk.h"
#include "gf/GfObj.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjBattleChallengeReward::ObjBattleChallengeReward()
{
}

gmk::ObjBattleChallengeReward::~ObjBattleChallengeReward()
{
	gmk::ObjBattleChallengeReward::Dispose();
}

void gmk::ObjBattleChallengeReward::Dispose()
{
	bAccessed = false;

	DisposeGameObj(false);

	gmk::Obj::Dispose();
}

void gmk::ObjBattleChallengeReward::Update(float InDeltaTime)
{
	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjBattleChallengeReward::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		DisposeGameObj(false);
	}
}

void gmk::ObjBattleChallengeReward::OnPlayerAccessed(GfObjHandle InGameObjHandle)
{
	bAccessed = true;
}

void gmk::ObjBattleChallengeReward::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjBattleChallengeReward::ApplyDisp()
{
	if (not GameObjHandle)
	{
		return;
	}

	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);

	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (GfComBehaviorGmk* BehaviorComponent = GameObj->GetBehaviorGmkComponent())
		{
			BehaviorComponent->SetActivateCollision(bDisp);
		}
	}
}

uint32 gmk::ObjBattleChallengeReward::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjBattleChallengeReward::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjBattleChallengeReward::SetChallenge(uint32 InChallengeId, uint32 InRewardIndex)
{
	ChallengeId = InChallengeId;
	RewardIndex = InRewardIndex;
}

void gmk::ObjBattleChallengeReward::InitWaitPopTime(float InWaitTime)
{
	WaitPopTime = InWaitTime;
	Elapsed = 0.0f;
	UpdateFunc = &gmk::ObjBattleChallengeReward::SeqWaitPop;
}

void gmk::ObjBattleChallengeReward::SetTargetable(bool bInEnable)
{
	if (GameObjHandle)
	{
		gmk::Util::SetGameObjAccess(GameObjHandle, bInEnable);
	}
}

void gmk::ObjBattleChallengeReward::CreateGameObj()
{
	bAccessed = false;

	DisposeGameObj(false);

	GfObjParamsGimmick ObjParams;

	ObjParams.Id = GetTreasureBoxResourceId();
	ObjParams.Sheet = RSC_TboxList;

	GameObjHandle = GfObjFactory::CreateGmkMapObj(ObjParams);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjDisp(GameObjHandle, true);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();
	GameObjSetup->AsmState = "S_drop";

	SetTargetable(true);
}

void gmk::ObjBattleChallengeReward::DisposeGameObj(bool bInFadeOut)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (bInFadeOut)
	{
		gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);
	}
	else
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

void gmk::ObjBattleChallengeReward::SeqWaitPop(float InDeltaTime)
{
	Elapsed += InDeltaTime;

	if (Elapsed > WaitPopTime)
	{
		if (not GameObjHandle)
		{
			CreateGameObj();
		}

		UpdateFunc = &gmk::ObjBattleChallengeReward::SeqWait;
	}
}

void gmk::ObjBattleChallengeReward::SeqWait(float InDeltaTime)
{
	if (bAccessed)
	{
		Elapsed = 0.0f;
		UpdateFunc = &gmk::ObjBattleChallengeReward::SeqDepopWait;
	}
}

void gmk::ObjBattleChallengeReward::SeqDepopWait(float InDeltaTime)
{
	Elapsed += InDeltaTime;

	if (Elapsed > FLD_wildcardData_valueF4(GfFieldWildcardId_BattleChallengeRewardDepopWait))
	{
		DisposeGameObj(true);

		UpdateFunc = nullptr;
	}
}

uint16 gmk::ObjBattleChallengeReward::GetTreasureBoxResourceId() const
{
	return BTL_ChBtl_TresureResource(ChallengeId, RewardIndex);
}

uint16 gmk::ObjBattleChallengeReward::GetRewardSetId() const
{
	return BTL_ChBtl_TresureSet(ChallengeId, RewardIndex);
}
