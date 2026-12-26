#include "GfPlayComCollect.h"

#include "GfComAsm.h"
#include "GfFieldCollect.h"
#include "GfGameManager.h"
#include "GfGameScene.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfSmallComFieldVoice.h"
#include "GfVoiceUtil.h"

GfPlayComCollect* GfPlayComCollect::Create(GfObjHandle InObjHandle)
{
	return mm::New<GfPlayComCollect>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
}

GfPlayComCollect::GfPlayComCollect(GfObjHandle InObjHandle)
	: GfPlayCom(GfPlayComType_Collect, false)
{
	ObjHandle = InObjHandle;
	PlayerPauseHandle = GfGameScene::CreatePlayerPause();
}

void GfPlayComCollect::Start()
{
	GfFieldCollect::Get().Start(ObjHandle);

	GfSmallComFieldVoice::Create(GfFieldVoiceType_Collect, 1);
}

void GfPlayComCollect::End()
{
	GfGameScene::DestroyPlayerPause(PlayerPauseHandle);
}

bool GfPlayComCollect::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	if (not GfFieldCollect::Get().IsUIEnd())
	{
		return false;
	}

	if (GfObj* ControlMoverObj = GfObjUtil::GetObj(GfGameManager::GetControlMover()))
	{
		if (GfComAsm* AsmComponent = ControlMoverObj->GetAsmComponent())
		{
			if (not mm::String::Equals(AsmComponent->GetState(), "S_idle"))
			{
				return false;
			}
		}
	}

	return true;
}
