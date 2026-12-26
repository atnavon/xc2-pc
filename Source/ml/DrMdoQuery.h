#pragma once

#include "ml.h"

#include "grlib/OcclusionQuery.h"

#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoQueryFlag : uint8
{
	DrMdoQueryFlag_PendingParamsEven,
	DrMdoQueryFlag_PendingParamsOdd,
	DrMdoQueryFlag_RenderedEven,
	DrMdoQueryFlag_RenderedOdd,
	DrMdoQueryFlag_Pass,
	DrMdoQueryFlag_Render,
	DrMdoQueryFlag_Effect,
	DrMdoQueryFlag_Pause,
	DrMdoQueryFlag_PendingReleaseEven,
	DrMdoQueryFlag_PendingReleaseOdd,
	DrMdoQueryFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoQueryFlag, DrMdoQueryFlags);

class DrMdoQuery : public mm::NoCopy
{
public:
	explicit DrMdoQuery(uint8 InViewIndex, bool bInEffect);
	~DrMdoQuery();
	void Release();
	void Render();
	bool Update();
	void SetParams(const mm::Vec3& InPosition, float InRadius);
	void SetName(const char* InName);
	uint8 GetViewIndex() const;
	bool IsPendingRelease() const;
	bool IsRender() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoQuery);
	uint8 ViewIndex = NO_INDEX;
	ml::DrMdoQueryFlags Flags;
	mm::Vec4 PendingParams_Dbl[2] = { mm::Vec4::UnitW, mm::Vec4::UnitW };
	mm::Vec4 Params = mm::Vec4::UnitW;
	float VisibleRemaining = 0.0f;
	uint32 InstanceBufferOffset = 0;
	grlib::OcclusionQuery OcclusionQuery;
	mm::Str128 Name;
};

MM_NAMESPACE_END()
