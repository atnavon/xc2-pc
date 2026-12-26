#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

enum GfPcFadeMode : uint32
{
	GfPcFadeMode_None,
	GfPcFadeMode_FadeOut,
	GfPcFadeMode_BlackOut,
	GfPcFadeMode_FadeIn,
};

class GfPcFadePlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcFadePlugin, 11);

	GfPcFadePlugin();
	virtual ~GfPcFadePlugin() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void ChangeMode(GfPcFadeMode InMode);

private:
	GfPcFadeMode Mode = GfPcFadeMode_None;
	float ElapsedTime = 0.0f;
	const GfPcFieldWaterFadeParams* Params = nullptr;
};

MM_NAMESPACE_END()
