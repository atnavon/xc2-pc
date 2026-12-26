#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcAccessPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcAccessPlugin, 4);

	GfPcAccessPlugin();
	virtual ~GfPcAccessPlugin() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void SetTargetEnable(bool bInEnable);
	void SetTargetObjHandle(GfObjHandle InObjHandle);
	GfObjHandle GetTargetObjHandle() const;

private:
	mm::Ref<const fw::ParamList> ParamList;
	GfObjHandle TargetObjHandle;
	bool bTargetEnable = true;
};

MM_NAMESPACE_END()
