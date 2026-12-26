#pragma once

#include "gf.h"

#include "GfAssetCommon.h"

#include "mm/Counter.h"
#include "mm/FixedVector.h"

MM_NAMESPACE(gf)

class GfSlotAll : public mm::NoCopy
{
public:
	GfSlotAll();
	~GfSlotAll();
	void CreateSlots(GfAssetType InAssetType, uint32 InCount, const char* InName, uint32 InSize, GfSlotAllocator* InParentAllocator, bool bInDebug);
	void DestroySlots();
	void* Allocate(GfAssetType InAssetType, uint32 InSize);
	void Deallocate(void* InAddress);
	GfSlotHandle SetupSlotSize(GfAssetType InAssetType, uint32 InSize, uint32 InPriority);
	GfSlotHandle SetupSlotCount(GfAssetType InAssetType, uint32 InCount, uint32 InPriority);
	GfSlotHandle SetupSlotCountTail(GfAssetType InAssetType, uint32 InCount, uint32 InPriority);
	void ReleaseSlot(GfSlotHandle InHandle);
	GfSlotBase* GetSlot(GfSlotHandle InHandle, uint32 InIndex = 0);
	uint32 GetBlockSize(GfAssetType InAssetType);
	uint32 GetSlotSize(GfAssetType InAssetType);
	uint32 GetSlotCount(GfAssetType InAssetType);
	uint32 GetSlotCount(GfAssetType InAssetType, uint32 InSize);
	mm::FixedVector<GfSlotBase*>& GetSlots(GfAssetType InAssetType);
	bool IsExistData(GfSlotHandle InHandle);

private:
	mm::FixedVector<GfSlotBase*> AssetTypeSlots[GfAssetType_COUNT];
	mm::FixedCounter<uint32, 1, UINT32_MAX> HandleCounter;
};

MM_NAMESPACE_END()
