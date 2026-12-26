#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class ManualResetEvent : public mm::NoCopy
{
public:
	explicit ManualResetEvent(bool bInInitiallySignaled = false);
	~ManualResetEvent();
	void SetSignaled(bool bInSignal);
	void WaitSignal() const;
	bool WaitSignal(float InTimeoutSec) const;

private:
	mutable bool bSignaled = false;
};

MM_NAMESPACE_END()
