#pragma once

#include "gf.h"

#include "GfQuestCommon.h"
#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComQuestReach : public GfSmallCom
{
public:
	static GfSmallComHandle CreateArriveLandmark(uint32 InId);
	static GfSmallComHandle CreateDiscoverLandmark(uint32 InId);
	static GfSmallComHandle CreateArrivePlace(uint32 InId);

	explicit GfSmallComQuestReach(GfQuestReachType InType, uint32 InPlaceId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfQuestReachType Type = GfQuestReachType_None;
	uint32 PlaceId = 0;
};

MM_NAMESPACE_END()
