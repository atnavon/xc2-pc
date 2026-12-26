#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcWaterSplashPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcWaterSplashPlugin, 18);

	GfPcWaterSplashPlugin();
	virtual ~GfPcWaterSplashPlugin() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void OnEvent(GfComBehavior* InBehaviorComponent);

private:
	GfComBehavior* BehaviorComponent = nullptr;
	bool bSplash = true;
};

MM_NAMESPACE_END()
