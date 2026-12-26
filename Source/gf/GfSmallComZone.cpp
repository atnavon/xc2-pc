#include "GfSmallComZone.h"

#include "GfDataMap.h"
#include "GfGameManager.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComZone::Create(uint32 InMapId)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComZone>(MM_TAG_ALLOC(GfMem_Program), InMapId));
}

GfSmallComZone::GfSmallComZone(uint32 InMapId)
	: GfSmallCom(GfSmallComType_Zone)
{
	MapId = InMapId;
}

bool GfSmallComZone::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GfGameManager::IsControlFree())
	{
		return false;
	}

	if (GfGameManager::GetMapId() == MapId and not GfDataMap::IsMapComplete(MapId))
	{
		GfDataMap::SetMapComplete(MapId);
	}

	return true;
}
