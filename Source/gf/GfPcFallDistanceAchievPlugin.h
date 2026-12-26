#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcFallDistanceAchievPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcFallDistanceAchievPlugin, 21);

	GfPcFallDistanceAchievPlugin();
	virtual ~GfPcFallDistanceAchievPlugin() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void CacheMaxHeight(bool bInForce);

private:
	GfComPropertyPc* PropertyComponent = nullptr;
	float MaxHeight = 0.0f;
};

MM_NAMESPACE_END()
