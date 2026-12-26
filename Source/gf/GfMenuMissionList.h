#pragma once

#include "gf.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuMissionInfo
{
	uint32 Id = 0;
};

struct GfMenuMissionListZoneParams : ui::ListInfoParams
{
	uint32 ZoneId = 0;
};

class GfMenuMissionList : public ui::ListInfo<GfMenuMissionInfo>
{
public:
	static GfMenuMissionList* Create(const mm::CallInfo& InCallInfo);

	GfMenuMissionList();
	virtual ~GfMenuMissionList() override;
	void SetupFromZone(const GfMenuMissionListZoneParams& InParams);
};

MM_NAMESPACE_END()
