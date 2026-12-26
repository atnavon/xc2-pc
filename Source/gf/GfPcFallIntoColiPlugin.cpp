#include "GfPcFallIntoColiPlugin.h"

#include "GfComBehavior.h"
#include "GfComBehaviorPc.h"
#include "GfComTransform.h"
#include "GfObj.h"

#include "fw/ReferenceFrame.h"

GfPcFallIntoColiPlugin::GfPcFallIntoColiPlugin()
{
}

GfPcFallIntoColiPlugin::~GfPcFallIntoColiPlugin()
{
}

void GfPcFallIntoColiPlugin::OnActivate()
{
	DelayElapsed = 0.0f;
	StayElapsed = 0.0f;
}

void GfPcFallIntoColiPlugin::OnDeactivate()
{
	GfGameObjSearch::EnableSearch(SearchHandle, false);
}

bool GfPcFallIntoColiPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	GfGameObjSearchParams ObjSearchParams;

	mm::Bit::Set(ObjSearchParams.ObjTypeBitmap, GfObjType_Enemy);

	ObjSearchParams.CondFlags.Set(GfGameObjSearchCondFlag_Radius);
	ObjSearchParams.CondFlags.Set(GfGameObjSearchCondFlag_Height);
	ObjSearchParams.MaxRadius = 1.0f;
	ObjSearchParams.MaxLower = 30.0f;
	ObjSearchParams.Frame = InBehaviorComponent->GetObj()->GetTransformComponent()->GetFrame();

	SearchHandle = GfGameObjSearch::CreateSearch(ObjSearchParams);

	GfGameObjSearch::EnableSearch(SearchHandle, false);

	return true;
}

void GfPcFallIntoColiPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	if (SearchHandle)
	{
		GfGameObjSearch::DestroySearch(SearchHandle);

		SearchHandle = GfObjSearchHandle();
	}
}

void GfPcFallIntoColiPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	DelayElapsed += InUpdateInfo.ElapsedGameTime;

	if (DelayElapsed < 10.0f)
	{
		return;
	}

	if (not GfGameObjSearch::IsSearchEnable(SearchHandle))
	{
		GfGameObjSearch::EnableSearch(SearchHandle, true);

		StayHeight = GetHeight(InBehaviorComponent);
	}

	if (mm::Math::Abs(GetHeight(InBehaviorComponent) - StayHeight) <= 1.0f)
	{
		StayElapsed += InUpdateInfo.ElapsedGameTime;

		if (StayElapsed >= 5.0f and not GfGameObjSearch::GetResults(SearchHandle)->IsEmpty())
		{
			InBehaviorComponent->GetObj()->GetBehaviorPcComponent()->NotifyDead(GfDeadType_FallIntoColi, true);
		}
	}
	else
	{
		StayHeight = GetHeight(InBehaviorComponent);
		StayElapsed = 0.0f;
	}
}

float GfPcFallIntoColiPlugin::GetHeight(GfComBehavior* InBehaviorComponent) const
{
	return InBehaviorComponent->GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldPosition().Y;
}
