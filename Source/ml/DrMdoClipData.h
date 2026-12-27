#pragma once

#include "ml.h"

#include "DrOccQueryObjGroup.h"

MM_NAMESPACE(ml)

enum DrMdoClipDataFlag : uint8
{
	DrMdoClipDataFlag_OcclusionQuery,
	DrMdoClipDataFlag_FrustumClip,
	DrMdoClipDataFlag_InsideBounds,
	DrMdoClipDataFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoClipDataFlag, DrMdoClipDataFlags);

class DrMdoClipData : public mm::NoCopy
{
public:
	DrMdoClipData();
	~DrMdoClipData();
	void SkipFrame();
	bool IsClip(const ml::DrCalcViewManager& InViewManager, const mm::Vec3& InBoundsCenter, const mm::Vec3& InBoundsSize, float InBoundsRadius, bool bInReset);
	bool IsClipNoOcclusionQuery(const ml::DrCalcViewManager& InViewManager, const mm::Vec3& InBoundsCenter, float InBoundsRadius);
	bool IsOcclusionQuery() const;
	bool IsFrustumClip() const;
	uint32 GetOcclusionQuerySamplesPassed() const;
	ml::DrOccQueryObjGroup* GetOcclusionQueryGroup();

private:
	ml::DrMdoClipDataFlags Flags;
	uint32 QuerySamplesPassed = 0;
	float ForcePassRemaining = 0.0f;
	uint8 InitialPassCounter = 0;
	uint8 PersistCounter = 0;
	ml::DrOccQueryObjGroup QueryGroup;
};

MM_NAMESPACE_END()
