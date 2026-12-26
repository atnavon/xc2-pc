#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcLurePlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcLurePlugin, 15);

	GfPcLurePlugin();
	virtual ~GfPcLurePlugin() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void SetTargetObjHandle(GfObjHandle InObjHandle);
	GfObjHandle GetTargetObjHandle() const;

private:
	mm::Ref<const fw::ParamList> ParamList;
	GfObjHandle TargetObjHandle;
};

MM_NAMESPACE_END()
