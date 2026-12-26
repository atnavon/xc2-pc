#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComCallbackEventSequence : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComCallbackEventSequence, GfPlayCom);

	static GfPlayComCallbackEventSequence* Create(uint32 InEventId, bool bInStart);

	explicit GfPlayComCallbackEventSequence(uint32 InEventId, bool bInStart);
	virtual void Start() override;

private:
	uint32 EventId = 0;
	bool bStart = false;
};

MM_NAMESPACE_END()
