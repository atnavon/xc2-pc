#pragma once

#include "event.h"

#include "CameraFree.h"
#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum CameraManagerFlag : uint8
{
	CameraManagerFlag_Stream,
	CameraManagerFlag_Offscreen,
	CameraManagerFlag_Focal,
	CameraManagerFlag_FreeCamera,
	CameraManagerFlag_COUNT,
};

MM_ENUM_BITMAP(CameraManagerFlag, CameraManagerFlags);

struct CameraView
{
	mm::Ref<fw::Camera> Camera;
	bool bEnable = false;
};

class CameraManager : public event::IManager, public mm::Singleton<event::CameraManager>
{
public:
	CameraManager();
	virtual ~CameraManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Init();
	void Clear();
	void Update();
	void LoadResource(const char* InPath);
	event::Camera* CreateCamera(uint32 InViewIndex);
	void DestroyCamera(event::Camera* InCamera);
	void SetFocal(bool bInFocal);
	void SetCameraEnable(uint32 InViewIndex, bool bInEnable);
	void SetCameraPositionTarget(uint32 InViewIndex, const mm::Vec3& InPosition, const mm::Vec3& InTarget, float InRoll);
	void SetCameraFov(uint32 InViewIndex, float InFov);
	void SetCameraNearFar(uint32 InViewIndex, float InNear, float InFar);
	void SetStreamMode(bool bInEnable);
	bool IsStreamMode() const;
	void SetOffscreenViewIndex(uint32 InViewIndex);
	uint32 GetOffscreenViewIndex() const;
	void SetOffscreenMode(bool bInEnable);
	bool IsOffscreenMode() const;
	void SetFreeCamera(bool bInEnable);
	bool IsFreeCamera() const;
	fw::Camera* GetViewCamera(uint32 InViewIndex);

private:
	event::CameraManagerFlags Flags;
	uint32 OffscreenViewIndex = 0;
	mm::InlineVector<event::Camera*, 8> Cameras;
	event::Camera* MainCamera = nullptr;
	event::CameraView Views[ml::RENDER_VIEW_MAX];
	event::CameraFree FreeCamera;
};

MM_NAMESPACE_END()
