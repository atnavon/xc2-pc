#include "GfPlayComWaitArenaStateField.h"

#include "GfGameArena.h"

GfPlayComWaitArenaStateField* GfPlayComWaitArenaStateField::Create()
{
	return mm::New<GfPlayComWaitArenaStateField>(MM_TAG_ALLOC(GfMem_Program));
}

GfPlayComWaitArenaStateField::GfPlayComWaitArenaStateField()
	: GfPlayCom(GfPlayComType_WaitArenaStateField, false)
{
}

bool GfPlayComWaitArenaStateField::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	if (GfGameArena::IsEnableStartBattle())
	{
		return true;
	}

	return false;
}
