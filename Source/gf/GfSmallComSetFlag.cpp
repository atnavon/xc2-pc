#include "GfSmallComSetFlag.h"

#include "GfDataFlags.h"
#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComSetFlag::Create(uint32 InSize, uint32 InIndex, uint32 InValue)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComSetFlag>(MM_TAG_ALLOC(GfMem_Program), InSize, InIndex, InValue));
}

GfSmallComSetFlag::GfSmallComSetFlag(uint32 InSize, uint32 InIndex, uint32 InValue)
	: GfSmallCom(GfSmallComType_SetFlag)
{
	Size = InSize;
	Index = InIndex;
	Value = InValue;
}

bool GfSmallComSetFlag::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfDataFlags::SetSize(Size, Index, Value);

	return true;
}
