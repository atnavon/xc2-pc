#include "GfPlayComEventPlayerStop.h"

#include "GfGameScene.h"

GfPlayComEventPlayerStop* GfPlayComEventPlayerStop::Create(bool bInEnable)
{
	return mm::New<GfPlayComEventPlayerStop>(MM_TAG_ALLOC(GfMem_Program), bInEnable);
}

GfPlayComEventPlayerStop::GfPlayComEventPlayerStop(bool bInEnable)
	: GfPlayCom(GfPlayComType_WaitPlayer, true)
{
	bEnable = bInEnable;

	if (bInEnable)
	{
		GfGameScene::SetEventPlayerStop(true);

		ActiveCount++;
	}
}

void GfPlayComEventPlayerStop::Start()
{
	if (not bEnable)
	{
		ActiveCount--;

		if (not ActiveCount)
		{
			GfGameScene::SetEventPlayerStop(false);
		}
	}
}
