#pragma once

#include "event.h"

MM_NAMESPACE(event)

class FadeUpdater : public mm::NoCopy
{
public:
	FadeUpdater();
	~FadeUpdater();
	void Update();
	void Clear();
	void Setup(uint8 InPriority);
	void Request(bool bInOut, uint32 InDuration, const mm::Col4* InColor);
	bool IsFading() const;

private:
	uint8 Priority = 0;
	bool bRequest = false;
	bool bOut = false;
	bool bCustomColor = false;
	uint32 Duration = 0;
	mm::Col4 CustomColor = mm::Col4::Black;
};

MM_NAMESPACE_END()
