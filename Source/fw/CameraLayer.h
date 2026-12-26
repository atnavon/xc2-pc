#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(fw)

class CameraLayer : public mm::NoCopy
{
public:
	CameraLayer();
	virtual ~CameraLayer();
	void Initialize(ml::Scene* InScene, uint8 InViewIndex);
	void Finalize();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void PushCamera(fw::Camera* InCamera, float InBlendDuration);
	void PopCamera(fw::Camera* InCamera, float InBlendDuration);
	void PushPlugin(fw::CameraPlugin* InPlugin);
	void PopPlugin(fw::CameraPlugin* InPlugin);
	mm::Vec3 GetPosition() const;
	fw::Camera* GetCamera() const;
	const mm::IntrusiveList<fw::Camera>& GetCameras() const;
	const mm::Mat44& GetViewMatrix() const;
	mm::Mat44 GetInvViewMatrix() const;

private:
	ml::SceneObjCamera* SceneObj = nullptr;
	mm::IntrusiveList<fw::Camera> Cameras;
	mm::IntrusiveList<fw::CameraPlugin> Plugins;
	bool bBlend = false;
	float BlendTime = 0.0f;
	float BlendDuration = 1.0f;
	mm::Mat44 BlendViewMatrix = mm::Mat44::Identity;
	mm::Mat44 ViewMatrix = mm::Mat44::Identity;
};

MM_NAMESPACE_END()
