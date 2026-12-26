#include "GfPlayComGimmickCamera.h"

#include "GfGameManager.h"
#include "GfGameScene.h"

#include "fw/Camera.h"

GfPlayComGimmickCamera* GfPlayComGimmickCamera::Create(fw::Camera* InCamera)
{
	return mm::New<GfPlayComGimmickCamera>(MM_TAG_ALLOC(GfMem_Program), InCamera);
}

GfPlayComGimmickCamera::GfPlayComGimmickCamera(fw::Camera* InCamera)
	: GfPlayCom(GfPlayComType_GimmickCamera, false)
{
	Camera = InCamera;
	PlayerPauseHandle = GfGameScene::CreatePlayerPause();
}

GfPlayComGimmickCamera::~GfPlayComGimmickCamera()
{
}

void GfPlayComGimmickCamera::End()
{
	GfGameScene::DestroyPlayerPause(PlayerPauseHandle);
}

bool GfPlayComGimmickCamera::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (not bInExiting and Camera->IsEnabled())
	{
		return false;
	}

	GfGameManager::SetGmkTutorialSequenceOk(false);
	GfGameManager::SetGmkTutorialMoverOk(false);

	return true;
}
