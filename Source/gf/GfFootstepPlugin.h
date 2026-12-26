#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

struct GfFootstepParams
{
	float RapidSpeed;
	uint32 AnkleHeight;
};

class GfFootstepPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfFootstepPlugin, 0);

	GfFootstepPlugin();
	virtual ~GfFootstepPlugin() override;
	virtual void OnActivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void NotifyStep(GfComBehavior* InBehaviorComponent, const char* InFootName);
	void PlayEffect(GfComBehavior* InBehaviorComponent, uint32 InGroundIndex);
	void PlaySound(GfComBehavior* InBehaviorComponent, uint32 InGroundIndex);

private:
	bool bRapidMove = false;
	const GfFootstepParams* Params = nullptr;
};

MM_NAMESPACE_END()
