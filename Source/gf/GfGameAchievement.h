#pragma once

#include "gf.h"

#include "GfQuestCommon.h"
#include "GfSingleton.h"

MM_NAMESPACE(gf)

class GfGameAchievement : public GfSingleton<GfGameAchievement>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_ItemAdd(uint32 InItemId, int32 InCount);
	static void Event_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState);
	static void Event_BladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType);
	static void IncreaseAchievement(uint32 InStatsId, int32 InCount);
	static void IncreaseAchievementWithBlade(uint32 InStatsId, int32 InCount, const GfBladeIdList& InBladeIds);
	static bool GetBladeByAchievementSet(GfBladeIdList& OutBladeIds, uint32 InSetId);
	static bool IsBladeAchievementSet(uint32 InBladeId, uint32 InSetId);
	static void CheckItem(uint32 InItemId, int32 InCount);
	static void CheckTalk(uint32 InNpcId, GfObjHandle InNpcObjHandle);
	static void CheckBuyItemFromShop(uint32 InItemId, uint32 InCount, uint32 InShopId, uint32 InMoney);
	static void CheckSellItemFromShop(uint32 InItemId, uint32 InCount, uint32 InShopId, uint32 InMoney);
	static void CheckBladeActivate(uint32 InBladeId);

	GfGameAchievement();
	virtual ~GfGameAchievement() override;

private:
	GfObjHandle LastTalkNpcObjHandle;
};

MM_NAMESPACE_END()
