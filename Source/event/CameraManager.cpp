#include "CameraManager.h"

#include "Camera.h"
#include "Extend.h"
#include "FrameManager.h"
#include "ResourceManager.h"

#include "fw/Camera.h"

event::CameraManager::CameraManager()
	: FreeCamera(false, false)
{
}

event::CameraManager::~CameraManager()
{
}

void event::CameraManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		{
			Init();

			break;
		}
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::CameraManager::Init()
{
	Flags.Clear();

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		Views[i].Camera <<= mm::New<fw::Camera>(MM_TAG_ALLOC(event::Mem_System), event::Mem_System, 15);
		Views[i].Camera->SetLookAt(mm::Vec3(4.0f, 5.0f, 5.0f), mm::Vec3(0.0f, 1.0f, 0.0f), 0.0f);
	}
}

void event::CameraManager::Clear()
{
	while (not Cameras.IsEmpty())
	{
		DestroyCamera(Cameras[0]);
	}

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		Views[i] = event::CameraView();
	}

	Flags.Clear();
	MainCamera = nullptr;
	OffscreenViewIndex = 0;
}

void event::CameraManager::Update()
{
	if (not Flags.Test(event::CameraManagerFlag_FreeCamera))
	{
		return;
	}

	FreeCamera.Update(event::FrameManager::Get().GetFrameInfo());

	if (fw::Camera* Camera = Views[0].Camera)
	{
		Camera->SetLookAt(FreeCamera.GetPosition(), FreeCamera.GetTarget(), FreeCamera.GetRoll());

		float Fov = FreeCamera.GetFov();

		if (FreeCamera.IsFocal())
		{
			Fov = event::CameraBase::FocalToFov(Fov);
		}

		Camera->SetFov(mm::Math::Max(Fov, 5.0f));
	}
}

void event::CameraManager::LoadResource(const char* InPath)
{
	if (Flags.Test(event::CameraManagerFlag_Stream))
	{
		return;
	}

	event::ResourceManager::Get().Load(event::Extend::Eva(InPath), nullptr, false);
}

event::Camera* event::CameraManager::CreateCamera(uint32 InViewIndex)
{
	event::Camera* Camera = mm::New<event::Camera>(MM_TAG_ALLOC(event::Mem_System), InViewIndex, Flags.Test(event::CameraManagerFlag_Focal), Flags.Test(event::CameraManagerFlag_Stream));

	Cameras.Add(Camera);

	if (InViewIndex == 0)
	{
		MainCamera = Camera;
	}

	return Camera;
}

void event::CameraManager::DestroyCamera(event::Camera* InCamera)
{
	for (uint32 i = 0; i < Cameras.GetSize(); ++i)
	{
		if (Cameras[i] == InCamera)
		{
			if (InCamera->GetViewIndex() == 0)
			{
				MainCamera = nullptr;
			}

			mm::Delete(event::Mem_System, InCamera);

			Cameras.RemoveAt(i);

			break;
		}
	}
}

void event::CameraManager::SetFocal(bool bInFocal)
{
	if (bInFocal)
	{
		Flags.Set(event::CameraManagerFlag_Focal);
	}
	else
	{
		Flags.Clear(event::CameraManagerFlag_Focal);
	}
}

void event::CameraManager::SetCameraEnable(uint32 InViewIndex, bool bInEnable)
{
	event::CameraView& View = Views[InViewIndex];

	if (View.bEnable == bInEnable)
	{
		return;
	}

	if (bInEnable)
	{
		View.Camera->Push(InViewIndex);
	}
	else
	{
		View.Camera->Pop(InViewIndex);
	}

	View.bEnable = bInEnable;
}

void event::CameraManager::SetCameraPositionTarget(uint32 InViewIndex, const mm::Vec3& InPosition, const mm::Vec3& InTarget, float InRoll)
{
	event::CameraView& View = Views[InViewIndex];

	View.Camera->SetLookAt(InPosition, InTarget, InRoll);
}

void event::CameraManager::SetCameraFov(uint32 InViewIndex, float InFov)
{
	event::CameraView& View = Views[InViewIndex];

	View.Camera->SetFov(InFov);
}

void event::CameraManager::SetCameraNearFar(uint32 InViewIndex, float InNear, float InFar)
{
	event::CameraView& View = Views[InViewIndex];

	View.Camera->SetClip(InNear, InFar);
}

void event::CameraManager::SetStreamMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::CameraManagerFlag_Stream);
	}
	else
	{
		Flags.Clear(event::CameraManagerFlag_Stream);
	}
}

bool event::CameraManager::IsStreamMode() const
{
	return Flags.Test(event::CameraManagerFlag_Stream);
}

void event::CameraManager::SetOffscreenViewIndex(uint32 InViewIndex)
{
	OffscreenViewIndex = InViewIndex;
}

uint32 event::CameraManager::GetOffscreenViewIndex() const
{
	return OffscreenViewIndex;
}

void event::CameraManager::SetOffscreenMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::CameraManagerFlag_Offscreen);
	}
	else
	{
		Flags.Clear(event::CameraManagerFlag_Offscreen);
	}
}

bool event::CameraManager::IsOffscreenMode() const
{
	return Flags.Test(event::CameraManagerFlag_Offscreen);
}

void event::CameraManager::SetFreeCamera(bool bInEnable)
{
	if (bInEnable)
	{
		if (not Flags.Test(event::CameraManagerFlag_FreeCamera))
		{
			if (MainCamera)
			{
				FreeCamera.SetFocal(MainCamera->IsFocal());
				FreeCamera.SetPosition(MainCamera->GetPosition());
				FreeCamera.SetTarget(MainCamera->GetTarget());
				FreeCamera.SetFov(MainCamera->GetFov());
				FreeCamera.SetRoll(MainCamera->GetRoll());

				Flags.Set(event::CameraManagerFlag_FreeCamera);
			}
		}
	}
	else
	{
		Flags.Clear(event::CameraManagerFlag_FreeCamera);
	}
}

bool event::CameraManager::IsFreeCamera() const
{
	return Flags.Test(event::CameraManagerFlag_FreeCamera);
}

fw::Camera* event::CameraManager::GetViewCamera(uint32 InViewIndex)
{
	return Views[InViewIndex].Camera;
}
