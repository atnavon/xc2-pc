#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

struct GfEyeBlinkParams
{
	float IntervalMin;
	float IntervalMax;
	float CloseTime;
	float OpenTime;
	float WaitTime;
	float DoubleBlink;
};

enum GfEyeBlinkState : uint32
{
	GfEyeBlinkState_Wait,
	GfEyeBlinkState_Close,
	GfEyeBlinkState_Open,
	GfEyeBlinkState_DoubleClose,
	GfEyeBlinkState_DoubleOpen,
};

class GfEyeBlinkPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfEyeBlinkPlugin, 1);

	GfEyeBlinkPlugin();
	virtual ~GfEyeBlinkPlugin() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void SetState(GfEyeBlinkState InState);
	void ResetTimer();

private:
	static constexpr const char* STATE_NAME = "S_eye_close";

	GfComBehavior* BehaviorComponent = nullptr;
	const GfEyeBlinkParams* Params = nullptr;
	GfEyeBlinkState State = GfEyeBlinkState_Wait;
	float Timer = 0.0f;
};

MM_NAMESPACE_END()
