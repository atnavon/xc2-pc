#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComAfterEventScript : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComAfterEventScript, GfPlayCom);

	static GfPlayComAfterEventScript* Create(uint32 InEventId);

	explicit GfPlayComAfterEventScript(uint32 InEventId);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	uint32 EventId = 0;
	GfSmallComHandle ScriptCommandHandle;
};

MM_NAMESPACE_END()
