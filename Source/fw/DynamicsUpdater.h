#pragma once

#include "fw.h"

#include "IDynamicsUpdater.h"
#include "Transform.h"

#include "mm/Function.h"

MM_NAMESPACE(fw)

class DynamicsUpdater : public fw::IDynamicsUpdater
{
public:
	DynamicsUpdater();
	virtual ~DynamicsUpdater() override;
	virtual void IDynamicsUpdater_Update(const fw::UpdateInfo& InUpdateInfo) override;
	void Bind(skd::Dynamics* InDynamics, fw::ReferenceFrame* InFrame, const mm::Delegate<void()>& InCallback);
	void Unbind();
	bool IsBound() const;
	void CacheTransform();
	void SetParentMovement(const fw::Transform& InTransform);
	void Reset();
	void SetEnable(bool bInEnable);
	void SetEnableMovement(bool bInEnable);
	void SetSpeed(float InSpeed);
	skd::Dynamics* GetDynamics();

private:
	skd::Dynamics* Dynamics = nullptr;
	mm::Ref<fw::ReferenceFrame> Frame;
	bool bEnable = true;
	bool bEnableMovement = true;
	bool bReset = false;
	float Speed = 1.0f;
	mm::Delegate<void()> Callback;
	fw::Transform CachedTransform;
	fw::Transform ParentMovementTransform;
};

MM_NAMESPACE_END()
