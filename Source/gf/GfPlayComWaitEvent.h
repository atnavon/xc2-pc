#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComWaitEvent : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComWaitEvent, GfPlayCom);

	static GfPlayComWaitEvent* Create(float InDuration);
	static bool IsActive();

	explicit GfPlayComWaitEvent(float InDuration);
	virtual ~GfPlayComWaitEvent() override;
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 ActiveCount = 0;

	float Duration = 0.0f;
	GfReqHandle ReqHandle;
};

MM_NAMESPACE_END()
