#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcColiVelocityPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcColiVelocityPlugin, 13);

	GfPcColiVelocityPlugin();
	virtual ~GfPcColiVelocityPlugin() override;
	virtual void OnActivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

private:
	bool bLanding = false;
};

MM_NAMESPACE_END()
