#include "GfSmallComSetMercenariesLevel.h"

#include "GfGameMercenaries.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComSetMercenariesLevel::Create(uint32 InLevel)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComSetMercenariesLevel>(MM_TAG_ALLOC(GfMem_Program), InLevel));
}

GfSmallComSetMercenariesLevel::GfSmallComSetMercenariesLevel(uint32 InLevel)
	: GfSmallCom(GfSmallComType_SetMercenariesLevel)
{
	Level = InLevel;
}

bool GfSmallComSetMercenariesLevel::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameMercenaries::SetLevel(Level);

	return true;
}
