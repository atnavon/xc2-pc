#pragma once

#include "gf.h"

#include "GfPlugin.h"

MM_NAMESPACE(gf)

class GfPcFallDamagePlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcFallDamagePlugin, 7);

	GfPcFallDamagePlugin();
	virtual ~GfPcFallDamagePlugin() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void ProcMsgPcFieldGetFallMaxHeight(fw::MessageObj* InSender, GfMsgPcFieldGetFallMaxHeight& InMsg);
	void ProcMsgPcFieldSetFallMaxHeight(fw::MessageObj* InSender, GfMsgPcFieldSetFallMaxHeight& InMsg);
	void CacheMaxHeight(bool bInForce);
	void SetDisableDamage(bool bInDisable);
	bool IsDisableDamage() const;

private:
	GfObjHandle GetAttachObjHandle() const;

	GfComPropertyPc* PropertyComponent = nullptr;
	float MaxHeight = 0.0f;
	bool bDisableDamage = false;
	GfObjHandle AttachObjHandle;
};

MM_NAMESPACE_END()
