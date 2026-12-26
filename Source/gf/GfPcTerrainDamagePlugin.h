#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcTerrainDamagePlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcTerrainDamagePlugin, 16);

	GfPcTerrainDamagePlugin();
	virtual ~GfPcTerrainDamagePlugin() override;
	virtual void OnActivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

private:
	float Elapsed = 0.0f;
	bool bDamage = false;
};

MM_NAMESPACE_END()
