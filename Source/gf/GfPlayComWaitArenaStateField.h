#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComWaitArenaStateField : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComWaitArenaStateField, GfPlayCom);

	static GfPlayComWaitArenaStateField* Create();

	GfPlayComWaitArenaStateField();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
};

MM_NAMESPACE_END()
