#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class AutoResetEvent : public mm::NoCopy
{
public:
	explicit AutoResetEvent(bool bInInitiallySignaled = false);
	~AutoResetEvent();
	void SetSignaled(bool bInSignal);
	void WaitSignal() const;
	bool WaitSignal(float InTimeoutSec) const;

private:
	mutable bool bSignaled = false;
};

MM_NAMESPACE_END()
