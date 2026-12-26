#pragma once

#include "gf.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuIdInfo
{
	uint32 Id;
	uint32 UserData = 0;
};

struct GfMenuIdListShopExchangeParams : ui::ListInfoParams
{
	uint32 ShopId = 0;
};

struct GfMenuIdListMercenaryZoneParams : ui::ListInfoParams
{
	bool bCheckCondition = false;
};

struct GfMenuIdListMercenaryMissionParams : ui::ListInfoParams
{
	uint32 ZoneId = 0;
};

class GfMenuIdList : public ui::ListInfo<GfMenuIdInfo>
{
public:
	static GfMenuIdList* Create(const mm::CallInfo& InCallInfo);

	GfMenuIdList();
	void SetupShopExchangeTask(const GfMenuIdListShopExchangeParams& InParams);
	void SetupMercenaryZone(const GfMenuIdListMercenaryZoneParams& InParams);
	void SetupMercenaryMission(const GfMenuIdListMercenaryMissionParams& InParams);
	void SortByUserData(bool bInDescending);
	void AddId(uint32 InId, uint32 InSortKey = 0);
	uint32 GetSelectId() const;
	uint32 GetId(uint32 InIndex, bool bInPageRelative = false) const;
};

MM_NAMESPACE_END()
