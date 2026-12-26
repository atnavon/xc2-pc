#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfLipSyncPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfLipSyncPlugin, 2);

	GfLipSyncPlugin();
	virtual ~GfLipSyncPlugin() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void SetWeight(float InWeight);
	void SetSpeed(float InSpeed);
	void SetTalkAction(bool bInEnable);

private:
	static constexpr const char* STATE_NAME = "S_lip_talk";

	GfComBehavior* BehaviorComponent = nullptr;
	float Weight = 1.0f;
	float Speed = 1.0f;
	bool bTalking = false;
	bool bTalkAction = false;
};

MM_NAMESPACE_END()
