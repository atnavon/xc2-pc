#include "GfPcFallDistancePlugin.h"

#include "GfComBehavior.h"
#include "GfComPropertyPc.h"
#include "GfObj.h"

GfPcFallDistancePlugin::GfPcFallDistancePlugin()
{
}

GfPcFallDistancePlugin::~GfPcFallDistancePlugin()
{
}

void GfPcFallDistancePlugin::OnActivate()
{
	MaxHeight = PropertyComponent->GetTransform().Position.Y;
}

void GfPcFallDistancePlugin::OnDeactivate()
{
}

bool GfPcFallDistancePlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	return true;
}

void GfPcFallDistancePlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcFallDistancePlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	CacheMaxHeight(false);
}

void GfPcFallDistancePlugin::CacheMaxHeight(bool bInForce)
{
	if (bInForce)
	{
		MaxHeight = PropertyComponent->GetTransform().Position.Y;
	}
	else
	{
		MaxHeight = mm::Math::Max(MaxHeight, PropertyComponent->GetTransform().Position.Y);
	}
}

float GfPcFallDistancePlugin::CalcDistance(const mm::Vec3& InPosition) const
{
	if (bActive)
	{
		return MaxHeight - InPosition.Y;
	}
	else
	{
		return 0.0f;
	}
}
