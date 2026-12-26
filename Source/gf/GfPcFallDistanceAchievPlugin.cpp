#include "GfPcFallDistanceAchievPlugin.h"

#include "GfComBehavior.h"
#include "GfComPropertyPc.h"
#include "GfObj.h"
#include "GfSmallComAchievement.h"

GfPcFallDistanceAchievPlugin::GfPcFallDistanceAchievPlugin()
{
}

GfPcFallDistanceAchievPlugin::~GfPcFallDistanceAchievPlugin()
{
}

void GfPcFallDistanceAchievPlugin::OnActivate()
{
	MaxHeight = PropertyComponent->GetTransform().Position.Y;
}

void GfPcFallDistanceAchievPlugin::OnDeactivate()
{
	float Distance = MaxHeight - PropertyComponent->GetTransform().Position.Y;

	if (Distance >= 10.0f)
	{
		GfSmallComAchievement::Create(GfStatsId_Dive, mm::Math::Trunc(Distance));
	}
}

bool GfPcFallDistanceAchievPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	return true;
}

void GfPcFallDistanceAchievPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcFallDistanceAchievPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	CacheMaxHeight(false);
}

void GfPcFallDistanceAchievPlugin::CacheMaxHeight(bool bInForce)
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
