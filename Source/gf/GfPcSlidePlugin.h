#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcSlidePlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcSlidePlugin, 10);

	GfPcSlidePlugin();
	virtual ~GfPcSlidePlugin() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

private:
};

MM_NAMESPACE_END()
