#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcDeadColiPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcDeadColiPlugin, 19);

	GfPcDeadColiPlugin();
	virtual ~GfPcDeadColiPlugin() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	bool TestDead(GfComBehavior* InBehaviorComponent);
};

MM_NAMESPACE_END()
