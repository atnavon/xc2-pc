#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcLookAxisPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcLookAxisPlugin, 20);

	GfPcLookAxisPlugin();
	virtual ~GfPcLookAxisPlugin() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void ChangeAxisYaw(float InYaw);
	void SetYaw(float InYaw);

private:
	GfComBehavior* BehaviorComponent = nullptr;
	const GfPcLookParams* Params = nullptr;
	float Elapsed = 0.0f;
	float StartYaw = 0.0f;
	float EndYaw = 0.0f;
	float Yaw = 0.0f;
	bool bYawChange = false;
};

MM_NAMESPACE_END()
