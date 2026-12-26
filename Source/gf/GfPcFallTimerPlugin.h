#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcFallTimerPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcFallTimerPlugin, 8);

	GfPcFallTimerPlugin();
	virtual ~GfPcFallTimerPlugin() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void SetEnable(bool bInEnable);
	const float* GetElapsedTime() const;

private:
	bool bEnable = false;
	float ElapsedTime = 0.0f;
};

MM_NAMESPACE_END()
