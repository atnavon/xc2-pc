#include "GfEventBgmTaskDelayStop.h"

#include "GfGameScene.h"

GfEventBgmTaskDelayStop* GfEventBgmTaskDelayStop::Create(const GfEventBgmParams& InParams)
{
	GfEventBgmTaskDelayStop* Task = mm::New<GfEventBgmTaskDelayStop>(MM_TAG_ALLOC(GfMem_Program));

	Task->Params = InParams;
	Task->Duration = InParams.DelayStopDuration;

	return Task;
}

void GfEventBgmTaskDelayStop::Start()
{
	GfEventBgm::SetPlayState(GfEventBgmState_DelayStop);
}

void GfEventBgmTaskDelayStop::Cancel()
{
	bCancel = true;
}

bool GfEventBgmTaskDelayStop::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not bCancel)
	{
		Duration -= InUpdateInfo.ElapsedGameTime;

		if (Duration > 0.0f)
		{
			return false;
		}

		GfEventBgm::SetPlayState(GfEventBgmState_None);
		GfEventBgm::SetPlayParams(Params);
		GfGameScene::SetForceEventBgm(0.0f);
	}

	return true;
}
