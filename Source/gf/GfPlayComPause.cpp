#include "GfPlayComPause.h"

#include "GfSequentialPlay.h"

GfPlayComPause* GfPlayComPause::Create(GfPauseFlags InPauseFlags)
{
	return mm::New<GfPlayComPause>(MM_TAG_ALLOC(GfMem_Program), InPauseFlags);
}

GfPlayComPause::GfPlayComPause(GfPauseFlags InPauseFlags)
	: GfPlayCom(GfPlayComType_Pause, true)
{
	PauseFlags = InPauseFlags;
}

void GfPlayComPause::Start()
{
	if (PauseFlags)
	{
		GfSequentialPlay::ExecPushPause(PauseFlags);
	}
	else
	{
		GfSequentialPlay::ExecPopPause();
	}
}

GfPauseFlags GfPlayComPause::GetPauseFlags() const
{
	return PauseFlags;
}
