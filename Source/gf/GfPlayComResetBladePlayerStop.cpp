#include "GfPlayComResetBladePlayerStop.h"

#include "GfGameScene.h"

GfPlayComResetBladePlayerStop* GfPlayComResetBladePlayerStop::Create(bool bInEnable)
{
	return mm::New<GfPlayComResetBladePlayerStop>(MM_TAG_ALLOC(GfMem_Program), bInEnable);
}

GfPlayComResetBladePlayerStop::GfPlayComResetBladePlayerStop(bool bInEnable)
	: GfPlayCom(GfPlayComType_WaitPlayer, true)
{
	bEnable = bInEnable;

	if (bInEnable)
	{
		GfGameScene::SetResetBladePlayerStop(true);
	}
}

void GfPlayComResetBladePlayerStop::Start()
{
	if (not bEnable)
	{
		GfGameScene::SetResetBladePlayerStop(false);
	}
}
