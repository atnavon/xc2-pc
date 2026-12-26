#include "GfPlayComSalvage.h"

#include "GfGameCondition.h"
#include "GfGameSalvage.h"
#include "GfGameScene.h"
#include "GfGameSpeed.h"
#include "GfObjUtil.h"
#include "GfPauseManager.h"
#include "GfSequentialPlay.h"

#include "gmk/Obj.h"
#include "gmk/ObjSalvage.h"
#include "gmk/Util.h"

GfPlayComSalvage* GfPlayComSalvage::Create(GfObjHandle InObjHandle)
{
	return mm::New<GfPlayComSalvage>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
}

GfPlayComSalvage::GfPlayComSalvage(GfObjHandle InObjHandle)
	: GfPlayCom(GfPlayComType_Salvage, false)
{
	ObjHandle = InObjHandle;
	PlayerPauseHandle = GfGameScene::CreatePlayerPause();
}

void GfPlayComSalvage::End()
{
	GfGameScene::DestroyPlayerPause(PlayerPauseHandle);
}

bool GfPlayComSalvage::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	switch (State)
	{
		case 0:
			return UpdateForWait(InUpdateInfo);
		case 1:
			return UpdateForObjWait(InUpdateInfo);
		case 2:
			return UpdateForSalvage(InUpdateInfo, bInExiting);
	}

	return false;
}

bool GfPlayComSalvage::UpdateForWait(const fw::UpdateInfo& InUpdateInfo)
{
	WaitRemaining -= ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

	if (WaitRemaining > 0.0f)
	{
		return false;
	}

	if (GfSequentialPlay::IsSequenceSpecialAction())
	{
		return true;
	}

	if (GfPauseManager::IsPause(GfPauseFlag_Menu))
	{
		return true;
	}

	gmk::ObjSalvage* GmkSalvageObj = gmk::Util::GetBoundGameObj(ObjHandle)->As<gmk::ObjSalvage>();

	if (not GmkSalvageObj)
	{
		return true;
	}

	uint16 ConditionId = GmkSalvageObj->GetConditionId();

	if (ConditionId and GfGameCondition::HasEnvCondition(ConditionId))
	{
		WaitRemaining = 45.0f;
		State = 1;
	}
	else
	{
		State = 2;

		GfGameSalvage::StartSalvage(ObjHandle);
	}

	return false;
}

bool GfPlayComSalvage::UpdateForObjWait(const fw::UpdateInfo& InUpdateInfo)
{
	WaitRemaining -= ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

	if (WaitRemaining > 0.0f)
	{
		return false;
	}

	if (not GfObjUtil::IsValid(ObjHandle))
	{
		return true;
	}

	State = 2;

	GfGameSalvage::StartSalvage(ObjHandle);

	return false;
}

bool GfPlayComSalvage::UpdateForSalvage(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		GfGameSalvage::CancelSalvage();
	}
	else
	{
		if (not GfGameSalvage::IsStateWait())
		{
			return false;
		}
	}

	GfGameSpeed::SetSalvageSpeed(1.0f);

	return true;
}
