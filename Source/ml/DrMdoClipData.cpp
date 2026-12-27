#include "DrMdoClipData.h"

#include "DrCalcViewManager.h"
#include "WorkCpu.h"

ml::DrMdoClipData::DrMdoClipData()
{
	InitialPassCounter = 2;
}

ml::DrMdoClipData::~DrMdoClipData()
{
}

void ml::DrMdoClipData::SkipFrame()
{
	InitialPassCounter = 0;
	PersistCounter = 3;
	ForcePassRemaining = 0.0f;
}

bool ml::DrMdoClipData::IsClip(const ml::DrCalcViewManager& InViewManager, const mm::Vec3& InBoundsCenter, const mm::Vec3& InBoundsSize, float InBoundsRadius, bool bInReset)
{
	Flags.Clear(ml::DrMdoClipDataFlag_FrustumClip);
	Flags.Clear(ml::DrMdoClipDataFlag_OcclusionQuery);

	if (mm::Vec3::IsWithin(InViewManager.GetCameraPos() - InBoundsCenter, -InBoundsSize, InBoundsSize, InViewManager.GetNear() + 0.2f))
	{
		QuerySamplesPassed = 800000;
		Flags.Set(ml::DrMdoClipDataFlag_InsideBounds);

		InitialPassCounter = 0;
		PersistCounter = 3;
		ForcePassRemaining = 4.0f;

		return false;
	}

	if (not InViewManager.GetFrustumClipper().ClipTestBox(InBoundsCenter, InBoundsSize))
	{
		QuerySamplesPassed = 0;
		Flags.Clear(ml::DrMdoClipDataFlag_InsideBounds);
		Flags.Set(ml::DrMdoClipDataFlag_FrustumClip);

		InitialPassCounter = 0;
		PersistCounter = 3;
		ForcePassRemaining = 0.0f;

		return true;
	}

	Flags.Set(ml::DrMdoClipDataFlag_OcclusionQuery);

	if (bInReset)
	{
		if (Flags.Test(ml::DrMdoClipDataFlag_InsideBounds))
		{
			QuerySamplesPassed = 800000;
		}

		InitialPassCounter = 0;
		PersistCounter = 3;
		ForcePassRemaining = 3.0f;

		return false;
	}

	if (PersistCounter > 0)
	{
		if (Flags.Test(ml::DrMdoClipDataFlag_InsideBounds))
		{
			QuerySamplesPassed = 800000;
		}

		PersistCounter--;

		if (PersistCounter == 0)
		{
			Flags.Clear(ml::DrMdoClipDataFlag_InsideBounds);
		}

		return false;
	}

	if (InitialPassCounter > 0)
	{
		QuerySamplesPassed = 0;
		Flags.Clear(ml::DrMdoClipDataFlag_InsideBounds);

		InitialPassCounter--;
		ForcePassRemaining = 0.0f;

		return false;
	}

	QuerySamplesPassed = QueryGroup.GetSamplesPassed();

	if (QuerySamplesPassed)
	{
		ForcePassRemaining = 5.0f;

		return false;
	}

	if (ForcePassRemaining > 0.0f)
	{
		ForcePassRemaining -= mm::Math::Min(ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime()), 1.0f);

		return false;
	}

	return true;
}

bool ml::DrMdoClipData::IsClipNoOcclusionQuery(const ml::DrCalcViewManager& InViewManager, const mm::Vec3& InBoundsCenter, float InBoundsRadius)
{
	QuerySamplesPassed = 0;
	InitialPassCounter = 0;
	Flags.Clear(ml::DrMdoClipDataFlag_FrustumClip);
	Flags.Clear(ml::DrMdoClipDataFlag_OcclusionQuery);

	if (mm::Vec3::DistanceSqr(InViewManager.GetCameraPos(), InBoundsCenter) <= mm::Math::Sqr(InBoundsRadius))
	{
		ForcePassRemaining = 0.0f;
		PersistCounter = 3;

		return false;
	}
	else if (not InViewManager.GetFrustumClipper().ClipTestSphere(InBoundsCenter, InBoundsRadius))
	{
		Flags.Clear();

		return true;
	}

	return false;
}

bool ml::DrMdoClipData::IsOcclusionQuery() const
{
	return Flags.Test(ml::DrMdoClipDataFlag_OcclusionQuery);
}

bool ml::DrMdoClipData::IsFrustumClip() const
{
	return Flags.Test(ml::DrMdoClipDataFlag_FrustumClip);
}

uint32 ml::DrMdoClipData::GetOcclusionQuerySamplesPassed() const
{
	return QuerySamplesPassed;
}

ml::DrOccQueryObjGroup* ml::DrMdoClipData::GetOcclusionQueryGroup()
{
	return &QueryGroup;
}
