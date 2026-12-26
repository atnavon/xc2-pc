#include "GfGameUtilCloudSea.h"

#include "GfBdat_FLD_maplist.h"
#include "GfDataMap.h"
#include "GfFieldWeather.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"

GfCloudSeaType GfGameUtilCloudSea::GetType()
{
	return GfFieldWeather::GetCloudSea(GfGameManager::GetMapId());
}

void GfGameUtilCloudSea::SetType(GfCloudSeaType InType)
{
	GfDataMap::SetCloudSeaType(GfGameManager::GetMapId(), InType);
	GfFieldWeather::SetCloudSea(InType);
}

bool GfGameUtilCloudSea::IsEnableChangeInn()
{
	uint32 MapId = GfGameManager::GetMapId();

	if (not MapId)
	{
		return false;
	}

	uint32 ConditionId = FLD_maplist_ebb_inn_cndID(MapId);

	return ConditionId and GfGameCondition::IsCondition(ConditionId);
}
