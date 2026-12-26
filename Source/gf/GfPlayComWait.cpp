#include "GfPlayComWait.h"

GfPlayComWait* GfPlayComWait::Create(float InDuration)
{
	return mm::New<GfPlayComWait>(MM_TAG_ALLOC(GfMem_Program), InDuration);
}

GfPlayComWait::GfPlayComWait(float InDuration)
	: GfPlayCom(GfPlayComType_Wait, false)
{
	Remaining = InDuration;
}

bool GfPlayComWait::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	Remaining -= InUpdateInfo.ElapsedGameTime;

	return Remaining <= 0.0f;
}
