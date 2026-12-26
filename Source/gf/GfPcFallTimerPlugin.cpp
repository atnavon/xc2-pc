#include "GfPcFallTimerPlugin.h"

GfPcFallTimerPlugin::GfPcFallTimerPlugin()
{
}

GfPcFallTimerPlugin::~GfPcFallTimerPlugin()
{
}

bool GfPcFallTimerPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	return true;
}

void GfPcFallTimerPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcFallTimerPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (bEnable)
	{
		ElapsedTime += InUpdateInfo.ElapsedGameTime;
	}
}

void GfPcFallTimerPlugin::SetEnable(bool bInEnable)
{
	if (bEnable != bInEnable)
	{
		bEnable = bInEnable;
		ElapsedTime = 0.0f;
	}
}

const float* GfPcFallTimerPlugin::GetElapsedTime() const
{
	if (bEnable)
	{
		return &ElapsedTime;
	}
	else
	{
		return nullptr;
	}
}
