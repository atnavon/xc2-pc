#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

enum GfFootIkControllerMode : uint32
{
	GfFootIkControllerMode_None,
	GfFootIkControllerMode_Placement,
	GfFootIkControllerMode_Slope,
	GfFootIkControllerMode_TwoChara,
};

class GfFootIkControllerPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfFootIkControllerPlugin, 3);

	GfFootIkControllerPlugin();
	virtual ~GfFootIkControllerPlugin() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void SwitchMode(GfFootIkControllerMode InMode);
	void SetEnableGroundPlacement(bool bInEnable);
	void SetEnableDownIk(bool bInEnable);
	void SetTwoCharaSyncDown(bool bInEnable);
	uint64 GetAsmAttribute() const;
	bool IsEnableSwitch() const;

private:
	GfComBehavior* BehaviorComponent = nullptr;
	GfFootIkControllerMode Mode = GfFootIkControllerMode_None;
	bool bGroundPlacementAsmAttribute = true;
	bool bGroundPlacement = false;
	bool bDownIk = false;
	bool bEnableSwitch = false;
	bool bTwoCharaSyncDown = false;
};

MM_NAMESPACE_END()
