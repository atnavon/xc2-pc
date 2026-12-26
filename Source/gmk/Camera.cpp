#include "Camera.h"

#include "Util.h"

#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjCommon.h"
#include "gf/GfPlayFactory.h"

gmk::Camera::Camera()
{
}

gmk::Camera::~Camera()
{
	gmk::Camera::Dispose();
}

void gmk::Camera::Create(const gmk::CameraParams& InParams)
{
	Dispose();

	Params = InParams;

	if (InParams.bLocal)
	{
		GameCamera <<= GfGimmickCamera::Create(InParams.Name, InParams.Position, InParams.Rotation);
	}
	else
	{
		GameCamera <<= GfGimmickCamera::Create(InParams.Name);
	}

	GameCamera->SetAutoPlay(InParams.bAutoPlay);

	UpdateFunc = &gmk::Camera::SeqWaitLoad;

	gmk::Util::SetOpenMainMenuEnable(false);
}

void gmk::Camera::Dispose()
{
	gmk::Util::SetOpenMainMenuEnable(true);

	UpdateFunc = nullptr;

	if (GameCamera and GameCamera->IsLayer(0))
	{
		GameCamera->Pop(0);
	}

	mm::SafeRelease(GameCamera);

	Params = gmk::CameraParams();
}

void gmk::Camera::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::Camera::Play()
{
	UpdateFunc = &gmk::Camera::SeqWaitPlay;
}

void gmk::Camera::ApplyPartyDisp(bool bInDisp)
{
	bool bHidePc = false;

	switch (Params.PartyDisp)
	{
		case gmk::CameraPartyDisp_Hide:
			bHidePc = true;
			break;
		case gmk::CameraPartyDisp_HideExceptPc:
			bHidePc = false;
			break;
		default:
			return;
	}

	GfObjHandle PcObjHandle = GfGameManager::GetControlMover();

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i))
		{
			if (bHidePc or DriverObjHandle != PcObjHandle)
			{
				GfObjAcc(DriverObjHandle).SetDisp(GfObjDispFlag_GimmickCamera, bInDisp);
			}
		}

		if (GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i))
		{
			if (bHidePc or BladeObjHandle != PcObjHandle)
			{
				GfObjAcc(BladeObjHandle).SetDisp(GfObjDispFlag_GimmickCamera, bInDisp);
			}
		}
	}
}

void gmk::Camera::SeqWaitLoad(float InDeltaTime)
{
	if (not GameCamera->IsLoaded())
	{
		return;
	}

	if (Params.bAutoPlay)
	{
		if (Params.bGameSequence)
		{
			if (not GfPlayFactory::CreateGimmickCamera(GameCamera))
			{
				return;
			}
		}

		GameCamera->Push(0);

		ApplyPartyDisp(false);
	}

	UpdateFunc = &gmk::Camera::SeqWaitEnd;
}

void gmk::Camera::SeqWaitEnd(float InDeltaTime)
{
	if (not GameCamera->IsPlayEnd())
	{
		return;
	}

	ApplyPartyDisp(true);

	UpdateFunc = nullptr;

	GameCamera->Pop(0);

	mm::SafeRelease(GameCamera);

	gmk::Util::SetOpenMainMenuEnable(true);
}

void gmk::Camera::SeqWaitPlay(float InDeltaTime)
{
	if (Params.bGameSequence)
	{
		if (not GfPlayFactory::CreateGimmickCamera(GameCamera))
		{
			return;
		}
	}

	GameCamera->Push(0);
	GameCamera->Play();

	ApplyPartyDisp(false);

	UpdateFunc = &gmk::Camera::SeqWaitEnd;
}

bool gmk::Camera::IsValid() const
{
	return not Params.Name.IsEmpty();
}

bool gmk::Camera::IsLoaded() const
{
	return GameCamera->IsLoaded();
}

bool gmk::Camera::IsEnd() const
{
	return not GameCamera or GameCamera->IsPlayEnd();
}
