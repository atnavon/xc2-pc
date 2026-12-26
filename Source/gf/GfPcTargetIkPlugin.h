#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcTargetIkPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcTargetIkPlugin, 6);

	GfPcTargetIkPlugin();
	virtual ~GfPcTargetIkPlugin() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void SetTarget(GfObjHandle InObjHandle);
	void SetAxisMS(const mm::Vec3& InAxis);
	bool IsActiveRange(const fw::Transform& InTransform, const mm::Vec3& InLookPoint) const;

private:
	mm::Ref<fw::LookIkSolver> LookIkSolver;
	const GfPcLookParams* Params = nullptr;
	float UpRatio = 1.0f;
	float DownRatio = 1.0f;
	GfObjHandle TargetObjHandle;
	mm::Vec3 AxisMS = mm::Vec3::UnitZ;
};

MM_NAMESPACE_END()
