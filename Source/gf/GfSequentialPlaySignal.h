#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfSequentialPlaySignal : public mm::NoCopy
{
public:
	GfSequentialPlaySignal();
	~GfSequentialPlaySignal();
	void SetSignaled(bool bInEnable);
	bool IsSignaled() const;

private:
	bool bSignaled = false;
};

MM_NAMESPACE_END()
