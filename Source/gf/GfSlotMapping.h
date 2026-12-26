#pragma once

#include "gf.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfSlotLoadRequest
{
	GfAssetHandle AssetHandle;
	GfAssetPack* AssetPack = nullptr;
	float TimeoutTime = 0.5f;
	uint32 LoadFailFrameCounter = 0;
};

class GfSlotMapping : public mm::NoCopy
{
public:
	GfSlotMapping();
	~GfSlotMapping();
	void Initialize(mm::MemHandle InMemHandle, uint64 InSize);
	void Finalize();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void RequestSlotLoad(GfAssetHandle InAssetHandle, GfAssetPack* InAssetPack);
	void ReleaseSlot(GfSlotHandle InHandle);
	bool SetupFreeSlot(GfSlotLoadRequest& InRequest);
	void* Allocate(uint32 InSize);
	bool Deallocate(void* InAddress);
	bool IsExistData(GfSlotHandle InHandle) const;
	bool IsRequest(GfAssetPack* InAssetPack) const;

private:
	void* TempMemoryBottom = nullptr;
	void* TempMemoryTop = nullptr;
	GfSlotAllocator* MasterAllocator = nullptr;
	GfSlotAll* SlotAll = nullptr;
	mm::InlineVector<GfSlotLoadRequest, 256> LoadRequests;
};

MM_NAMESPACE_END()
