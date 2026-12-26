#pragma once

#include "gf.h"

#include "GfComBehavior.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

using GfSalvageActionCallback = mm::Delegate<void()>;

class GfComBehaviorSalvage : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorSalvage, GfComBehavior);

	GfComBehaviorSalvage();
	virtual ~GfComBehaviorSalvage() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void ProcAsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData) override;
	virtual void Cleanup() override;
	void Setup();
	void SetActionCallback(const GfSalvageActionCallback& InCallback);

private:
	GfSalvageActionCallback Callback;
};

MM_NAMESPACE_END()
