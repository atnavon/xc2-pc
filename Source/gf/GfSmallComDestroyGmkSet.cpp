#include "GfSmallComDestroyGmkSet.h"

#include "GfFieldGimmick.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComDestroyGmkSet::Create(uint32 InMapId)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComDestroyGmkSet>(MM_TAG_ALLOC(GfMem_Program), InMapId));
}

GfSmallComDestroyGmkSet::GfSmallComDestroyGmkSet(uint32 InMapId)
	: GfSmallCom(GfSmallComType_DestroyGmkSet)
{
	MapId = InMapId;
}

bool GfSmallComDestroyGmkSet::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfFieldGimmick::DisposeGmkSet(MapId);

	return true;
}
