#include "CameraLayer.h"

#include "Camera.h"
#include "CameraPlugin.h"

#include "ml/Scene.h"
#include "ml/SceneObjCamera.h"

fw::CameraLayer::CameraLayer()
{
}

fw::CameraLayer::~CameraLayer()
{
	Finalize();
}

void fw::CameraLayer::Initialize(ml::Scene* InScene, uint8 InViewIndex)
{
	SceneObj = InScene->GetCameraObj(InViewIndex);
}

void fw::CameraLayer::Finalize()
{
	while (fw::Camera* Camera = Cameras.GetHead())
	{
		Camera->SetEnabled(false);

		Cameras.Remove(Camera);

		mm::Release(Camera);
	}

	while (fw::CameraPlugin* Plugin = Plugins.PopFront())
	{
		mm::Release(Plugin);
	}
}

void fw::CameraLayer::Update(const fw::UpdateInfo& InUpdateInfo)
{
	fw::Camera* Camera = Cameras.GetHead();

	if (not Camera)
	{
		return;
	}

	if (not bBlend)
	{
		Camera->Update(InUpdateInfo);

		if (not Plugins.IsEmpty())
		{
			Plugins.GetHead()->Update(InUpdateInfo, Camera);
		}

		ViewMatrix = Camera->GetViewMatrix();
		SceneObj->SetDistance(mm::Vec3::Distance(Camera->GetEye(), Camera->GetAt()));
		SceneObj->SetFov(Camera->GetFov());
		SceneObj->SetNearFar(Camera->GetNearClip(), Camera->GetFarClip());
		SceneObj->SetViewMatrix(ViewMatrix);
	}
	else
	{
		BlendTime += InUpdateInfo.ElapsedGameTime;

		float BlendAlpha = mm::Math::Min(BlendTime / BlendDuration, 1.0f);

		if (BlendAlpha >= 1.0f)
		{
			bBlend = false;
		}

		mm::Mat44 StartMatrix = mm::Mat44::Invert(BlendViewMatrix);
		mm::Mat44 EndMatrix = mm::Mat44::Invert(Camera->GetViewMatrix());
		mm::Quat BlendRotation = mm::Quat::Slerp(mm::Quat::RotationMatrix(StartMatrix), mm::Quat::RotationMatrix(EndMatrix), BlendAlpha);
		mm::Vec3 BlendTranslation = mm::Vec3::Lerp(mm::Mat44::GetTranslation(StartMatrix), mm::Mat44::GetTranslation(EndMatrix), BlendAlpha);

		ViewMatrix = mm::Mat44::Invert(mm::Mat44::RotationTranslation(BlendRotation, BlendTranslation));

		SceneObj->SetViewMatrix(ViewMatrix);
	}
}

void fw::CameraLayer::PushCamera(fw::Camera* InCamera, float InBlendDuration)
{
	InCamera->AddRef();

	if (Cameras.IsEmpty())
	{
		Cameras.Add(InCamera);
	}
	else
	{
		fw::Camera* PrevActiveCamera = Cameras.GetHead();

		Cameras.InsertWhere([InCamera](const fw::Camera* IterCamera)
		{
			return InCamera->GetPriority() <= IterCamera->GetPriority();
		}, InCamera);

		if (InBlendDuration > 0.0f and InCamera == Cameras.GetHead())
		{
			BlendViewMatrix = PrevActiveCamera->GetViewMatrix();
			BlendDuration = InBlendDuration;
			BlendTime = 0.0f;
			bBlend = true;
		}
	}

	InCamera->SetSceneObj(SceneObj);
	InCamera->SetEnabled(true);

	if (InCamera == Cameras.GetHead())
	{
		InCamera->SetActive(true);
	}
}

void fw::CameraLayer::PopCamera(fw::Camera* InCamera, float InBlendDuration)
{
	fw::Camera* PrevActiveCamera = Cameras.GetHead();

	if (InBlendDuration > 0.0f and InCamera == PrevActiveCamera)
	{
		BlendViewMatrix = InCamera->GetViewMatrix();
		BlendDuration = InBlendDuration;
		BlendTime = 0.0f;
		bBlend = true;
	}

	InCamera->SetActive(false);
	InCamera->SetEnabled(false);

	Cameras.Remove(InCamera);

	InCamera->Release();

	fw::Camera* CurActiveCamera = Cameras.GetHead();

	if (CurActiveCamera and CurActiveCamera != PrevActiveCamera)
	{
		CurActiveCamera->SetActive(true);
	}
}

void fw::CameraLayer::PushPlugin(fw::CameraPlugin* InPlugin)
{
	Plugins.Add(InPlugin);

	InPlugin->AddRef();
}

void fw::CameraLayer::PopPlugin(fw::CameraPlugin* InPlugin)
{
	if (Plugins.Remove(InPlugin))
	{
		InPlugin->Release();
	}
}

mm::Vec3 fw::CameraLayer::GetPosition() const
{
	return mm::Mat44::GetTranslation(mm::Mat44::Invert(ViewMatrix));
}

fw::Camera* fw::CameraLayer::GetCamera() const
{
	return Cameras.GetHead();
}

const mm::IntrusiveList<fw::Camera>& fw::CameraLayer::GetCameras() const
{
	return Cameras;
}

const mm::Mat44& fw::CameraLayer::GetViewMatrix() const
{
	return ViewMatrix;
}

mm::Mat44 fw::CameraLayer::GetInvViewMatrix() const
{
	return mm::Mat44::Invert(ViewMatrix);
}
