#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComWait : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComWait, GfPlayCom);

	static GfPlayComWait* Create(float InDuration);

	explicit GfPlayComWait(float InDuration);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	float Remaining = 0.0f;
};

MM_NAMESPACE_END()
