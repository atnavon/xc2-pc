#include "GfSmallComCreateMapObj.h"

#include "GfMapManager.h"
#include "GfObjFactory.h"
#include "GfObjSetupMap.h"
#include "GfReqSmallComManager.h"
#include "GfUtil.h"

GfSmallComHandle GfSmallComCreateMapObj::Create(uint32 InMapJumpId, uint32 InMapId)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComCreateMapObj>(MM_TAG_ALLOC(GfMem_Program), InMapJumpId, InMapId));
}

GfSmallComCreateMapObj::GfSmallComCreateMapObj(uint32 InMapJumpId, uint32 InMapId)
	: GfSmallCom(GfSmallComType_CreateMapObj)
{
	MapJumpId = InMapJumpId;
	MapId = InMapId;
}

bool GfSmallComCreateMapObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (MapJumpId != GfMapManager::GetMapJumpId())
	{
		GfObjParamsMap ObjParams;

		ObjParams.Id = MapJumpId;
		ObjParams.bMap = false;

		GfObjFactory::CreateMap(ObjParams);
	}
	else if (MapId)
	{
		GfObjParamsMap ObjParams;

		ObjParams.Id = MapId;
		ObjParams.bMap = true;

		GfObjFactory::CreateMap(ObjParams);
	}

	return true;
}
