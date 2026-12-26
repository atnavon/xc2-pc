#pragma once

#include "gf.h"

#include "mm/RTTI.h"

MM_NAMESPACE(gf)

#define GF_PLUGIN(type, index) \
	MM_RTTI_CHILD(type, GfPlugin); \
	static inline uint32 PluginIndex = index;

class GfPlugin : public mm::NoCopy
{
public:
	MM_RTTI(GfPlugin);

	GfPlugin();
	virtual ~GfPlugin();
	virtual void OnActivate();
	virtual void OnDeactivate();
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) = 0;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) = 0;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) = 0;
	void SetActive(bool bInActive);
	bool IsActive() const;

protected:
	bool bActive = false;
};

MM_NAMESPACE_END()
