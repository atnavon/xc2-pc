#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComExecuteSignal : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComExecuteSignal, GfPlayCom);

	static GfPlayComExecuteSignal* Create(bool bInStart, GfSequentialPlaySignal* InSignal);

	explicit GfPlayComExecuteSignal(bool bInStart, GfSequentialPlaySignal* InSignal);
	virtual void Start() override;

private:
	bool bStart = false;
	GfSequentialPlaySignal* Signal = nullptr;
};

MM_NAMESPACE_END()
