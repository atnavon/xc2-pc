#pragma once

#include "gf.h"

#include "GfComponent.h"
#include "GfPluginManager.h"

MM_NAMESPACE(gf)

class GfComBehavior : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComBehavior, GfComponent);

	GfComBehavior();
	virtual ~GfComBehavior() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) = 0;
	virtual void ProcAsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData);
	void AsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData);
	void EventAnimCallback(GfComEventAnim* InEventAnimComponent, const GfAsmCallbackData& InData);
	bool ProcAsmCallbackCommon(const GfAsmCallbackData& InData);
	GfPluginManager& GetPluginManager();

protected:
	GfPluginManager PluginManager;
};

MM_NAMESPACE_END()
