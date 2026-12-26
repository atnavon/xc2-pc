#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"
#include "mm/RTTI.h"

MM_NAMESPACE(fw)

class Camera : public mm::RefObj
{
public:
	MM_RTTI(fw::Camera);

	explicit Camera(mm::MemHandle InMemHandle, uint32 InPriority = 55);
	virtual ~Camera() override;
	virtual void OnPush();
	virtual void OnPop();
	virtual void OnActivate();
	virtual void OnDeactivate();
	virtual void Update(const fw::UpdateInfo& InUpdateInfo);
	virtual void UpdateViewMatrix();
	bool Push(uint32 InLayerIndex, float InBlendDuration = 0.0f);
	bool Pop(uint32 InLayerIndex, float InBlendDuration = 0.0f);
	void SetEnabled(bool bInEnable);
	void SetActive(bool bInActive);
	void SetLookAt(const mm::Vec3& InEye, const mm::Vec3& InAt, float InRoll);
	void SetFov(float InFov);
	void SetClip(float InNear, float InFar);
	void SetSceneObj(ml::SceneObjCamera* InSceneObj);
	uint32 GetPriority() const;
	float GetFov() const;
	float GetNearClip() const;
	float GetFarClip() const;
	float GetRoll() const;
	const mm::Vec3& GetEye() const;
	const mm::Vec3& GetAt() const;
	const mm::Mat44& GetViewMatrix() const;
	ml::SceneObjCamera* GetSceneObj() const;
	bool IsEnabled() const;
	bool IsLayer(uint32 InLayerIndex) const;

protected:
	MM_INTRUSIVE_LIST_OBJ(fw::Camera);
	uint32 Priority = 0;
	bool bEnable = false;
	ml::SceneObjCamera* SceneObj = nullptr;
	mm::Vec3 Eye = mm::Vec3::Zero;
	mm::Vec3 At = mm::Vec3::UnitZ;
	float Roll = 0.0f;
	float Fov = 40.0f;
	float NearClip = 0.01f;
	float FarClip = 40000.0f;
	mm::Mat44 ViewMatrix = mm::Mat44::Identity;
};

MM_NAMESPACE_END()
