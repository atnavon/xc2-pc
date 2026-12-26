#pragma once

#include "gf.h"

#include "GfGameObjSearch.h"
#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcFallIntoColiPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcFallIntoColiPlugin, 9);

	GfPcFallIntoColiPlugin();
	virtual ~GfPcFallIntoColiPlugin() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	float GetHeight(GfComBehavior* InBehaviorComponent) const;

private:
	GfObjSearchHandle SearchHandle;
	float DelayElapsed = 0.0f;
	float StayElapsed = 0.0f;
	float StayHeight = 0.0f;
};

MM_NAMESPACE_END()
