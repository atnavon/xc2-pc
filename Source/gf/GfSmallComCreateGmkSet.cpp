#include "GfSmallComCreateGmkSet.h"

#include "GfAutoTalkManager.h"
#include "GfFieldGimmick.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComCreateGmkSet::Create(uint32 InMapId)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComCreateGmkSet>(MM_TAG_ALLOC(GfMem_Program), InMapId));
}

GfSmallComCreateGmkSet::GfSmallComCreateGmkSet(uint32 InMapId)
	: GfSmallCom(GfSmallComType_CreateGmkSet)
{
	MapId = InMapId;
}

bool GfSmallComCreateGmkSet::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfFieldGimmick::CreateGmkSet(MapId);
	GfAutoTalkManager::Create();

	return true;
}
