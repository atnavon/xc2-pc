#pragma once

#include "gf.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuZoneMapInfo
{
	uint32 Id = 0;
	uint32 TextId = 0;
	uint32 OffConditionId = 0;
	uint32 IconType = 0;
	uint32 IconIndex = 0;
	uint16 Priority = 0;
};

class GfMenuZoneMapList : public ui::ListInfo<GfMenuZoneMapInfo>
{
public:
	static GfMenuZoneMapList* Create(const mm::CallInfo& InCallInfo);

	GfMenuZoneMapList();
	void SortByPriority();
	void SetGroupMode(bool bInEnable);
	bool IsGroupMode() const;
	uint32 GetSelectId() const;
	uint32 GetId(uint32 InIndex, bool bInPageRelative = false) const;

private:
	bool bGroupMode = false;
};

MM_NAMESPACE_END()
