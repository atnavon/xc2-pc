#include "GfSmallComAddEtherCube.h"

#include "GfGameArena.h"
#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddEtherCube::Create(uint32 InCount)
{
	if (InCount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddEtherCube>(MM_TAG_ALLOC(GfMem_Program), InCount));
}

GfSmallComAddEtherCube::GfSmallComAddEtherCube(uint32 InCount)
	: GfSmallCom(GfSmallComType_AddEtherCube)
{
	Count = InCount;
}

bool GfSmallComAddEtherCube::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameArena::AddEtherCube(Count);

	return true;
}
