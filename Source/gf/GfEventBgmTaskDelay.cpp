#include "GfEventBgmTaskDelay.h"

#include "GfGameScene.h"

GfEventBgmTaskDelay* GfEventBgmTaskDelay::Create(const GfEventBgmParams& InParams)
{
	GfEventBgmTaskDelay* Task = mm::New<GfEventBgmTaskDelay>(MM_TAG_ALLOC(GfMem_Program));

	Task->Params = InParams;

	return Task;
}

bool GfEventBgmTaskDelay::IsPlayTask() const
{
	return true;
}

void GfEventBgmTaskDelay::Start()
{
	if (Params.bTakeOver)
	{
		GfEventBgm::SetPlayState(GfEventBgmState_TakeOver);
		GfEventBgm::SetTakeOverPath("");
	}
	else
	{
		GfEventBgm::SetPlayState(GfEventBgmState_Delay);
	}
}

void GfEventBgmTaskDelay::Cancel()
{
	bCancel = true;
}

bool GfEventBgmTaskDelay::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not bCancel)
	{
		Params.DelayDuration -= InUpdateInfo.ElapsedGameTime;

		if (Params.DelayDuration > 0.0f)
		{
			return false;
		}

		GfEventBgm::SetPlayState(GfEventBgmState_Play);
		GfEventBgm::SetPlayParams(Params);

		if (Params.DelayStopDuration > 0.0f)
		{
			GfGameScene::SetForceEventBgm(Params.DelayStopDuration);
		}
	}

	return true;
}
