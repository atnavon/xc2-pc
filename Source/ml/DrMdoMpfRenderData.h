#pragma once

#include "ml.h"

#include "mm/Function.h"

MM_NAMESPACE(ml)

class DrMdoMpfRenderData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, uint32 InObjectCount);

	DrMdoMpfRenderData();
	~DrMdoMpfRenderData();
	void Initialize(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoMpfObject* InBinObjects, uint32 InObjectCount, ml::DrMdoMpfManager* InMpfManager);
	void Begin(float InDeltaTime);
	void AddInstance(uint32 InObjectIndex, const ml::bin::DrMdoMpfInstance* InBinInstance);
	void AddInstance(uint32 InObjectIndex, const ml::bin::DrMdoMpfInstance* InBinInstance, float InAlpha);
	void AddPointList(uint32 InObjectIndex, ml::DrMdoMpfAutoPointList* InPointList);
	void CreateInstRenderList(uint32 InObjectIndex, grlib::InstanceBuffer2* InInstanceBuffer);
	void CreateInstRenderList(ml::DrMdoMpfObjectRenderData& InObjectData, grlib::InstanceBuffer2* InInstanceBuffer, float InScale, ml::DrMdoMpfObjectRenderBuffer* InBufferHead, ml::DrMdoMpfObjectAlphaRenderBuffer* InAlphaBufferHead);
	void CreateInstBillboardRenderList(ml::DrMdoMpfObjectRenderData& InObjectData, grlib::InstanceBuffer2* InInstanceBuffer, float InScale, ml::DrMdoMpfObjectRenderBuffer* InBufferHead, ml::DrMdoMpfObjectAlphaRenderBuffer* InAlphaBufferHead);
	void CreateAutoRenderList(uint32 InObjectIndex, const ml::DrCalcViewManager& InViewManager, grlib::InstanceBuffer2* InInstanceBuffer);
	void CreateAutoRenderList(ml::DrMdoMpfObjectRenderData& InObjectData, const ml::DrCalcViewManager& InViewManager, grlib::InstanceBuffer2* InInstanceBuffer, float InScale, ml::DrMdoMpfObjectAutoRenderBuffer* InBufferHead);
	void CreateAutoBillboardRenderList(ml::DrMdoMpfObjectRenderData& InObjectData, const ml::DrCalcViewManager& InViewManager, grlib::InstanceBuffer2* InInstanceBuffer, float InScale, ml::DrMdoMpfObjectAutoRenderBuffer* InBufferHead);
	ml::DrMdoPointerAlphaManager& GetPointerAlphaManager();
	uint32 GetObjectInstanceCount(uint32 InObjectIndex) const;
	const ml::DrMdoMpfObjectRenderData& GetObjectRenderData(uint32 InObjectIndex) const;
	void Callback_InstFirst(uint32 InObjectIndex, ml::DrMdoMpfObjectRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance);
	void Callback_InstAdd(uint32 InObjectIndex, ml::DrMdoMpfObjectRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance);
	void Callback_InstSwap(uint32 InObjectIndex, ml::DrMdoMpfObjectRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance);
	void Callback_InstAlphaFirst(uint32 InObjectIndex, ml::DrMdoMpfObjectAlphaRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance, float InAlpha);
	void Callback_InstAlphaAdd(uint32 InObjectIndex, ml::DrMdoMpfObjectAlphaRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance, float InAlpha);
	void Callback_InstAlphaSwap(uint32 InObjectIndex, ml::DrMdoMpfObjectAlphaRenderBuffer* InBuffer, const ml::bin::DrMdoMpfInstance* InBinInstance, float InAlpha);
	void Callback_AutoFirst(uint32 InObjectIndex, ml::DrMdoMpfObjectAutoRenderBuffer* InBuffer, ml::DrMdoMpfAutoPointList* InPointList);
	void Callback_AutoAdd(uint32 InObjectIndex, ml::DrMdoMpfObjectAutoRenderBuffer* InBuffer, ml::DrMdoMpfAutoPointList* InPointList);
	void Callback_AutoSwap(uint32 InObjectIndex, ml::DrMdoMpfObjectAutoRenderBuffer* InBuffer, ml::DrMdoMpfAutoPointList* InPointList);

private:
	static constexpr uint32 CLUSTER_MAX = 16;
	static constexpr uint32 BUFFER_INSTANCE_COUNT = 64;
	static constexpr uint32 BUFFER_ALPHA_INSTANCE_COUNT = 16;
	static constexpr uint32 BUFFER_POINT_LIST_COUNT = 16;

	const ml::bin::DrMdoMpfObject* BinObjects = nullptr;
	ml::DrMdoPointerAlphaManager* PointerAlphaManager = nullptr;
	ml::DrMdoMpfObjectRenderData* ObjectRenderData = nullptr;
	ml::DrMdoMpfObjectRenderBuffer** BufferHeads = nullptr;
	ml::DrMdoMpfObjectAlphaRenderBuffer** AlphaBufferHeads = nullptr;
	ml::DrMdoMpfObjectAutoRenderBuffer** AutoBufferHeads = nullptr;
	ml::DrMdoMpfManager* MpfManager = nullptr;
	uint32* InstanceCounts = nullptr;
	uint32 ObjectCount = 0;
};

enum DrMdoMpfObjectRenderDataFlag : uint8
{
	DrMdoMpfObjectRenderDataFlag_NoBillboard,
	DrMdoMpfObjectRenderDataFlag_Billboard,
	DrMdoMpfObjectRenderDataFlag_Wind,
	DrMdoMpfObjectRenderDataFlag_Alpha,
	DrMdoMpfObjectRenderDataFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoMpfObjectRenderDataFlag, DrMdoMpfObjectRenderDataFlags);

struct DrMdoMpfObjectRenderData
{
	uint32* ClusterInstanceCount;
	uint32* ClusterInstanceOffsets;
	uint32* ClusterAlphaInstanceCount;
	uint32* ClusterAlphaInstanceOffsets;
	uint32 InstanceCount;
	ml::DrMdoMpfObjectRenderDataFlags Flags;
	uint16 ObjectIndex;
	uint16 ClusterCount;
	uint16 ClusterListSize;
	uint16 ClusterListStride;
	uint32 ClusterListOffset;
	ml::DrMdoMpfObjectRenderBuffer* Buffer;
	ml::DrMdoMpfObjectAlphaRenderBuffer* AlphaBuffer;
	ml::DrMdoMpfObjectAutoRenderBuffer* AutoBuffer;
};

struct DrMdoMpfObjectRenderBuffer
{
	uint32 InstanceCount;
	const ml::bin::DrMdoMpfInstance** InstanceList;
	mm::MemberFunction<void (ml::DrMdoMpfRenderData::*)(uint32, ml::DrMdoMpfObjectRenderBuffer*, const ml::bin::DrMdoMpfInstance*)> Callback;
	ml::DrMdoMpfObjectRenderBuffer* Next;
};

struct DrMdoMpfObjectAlphaRenderBuffer
{
	uint32 InstanceCount;
	const ml::bin::DrMdoMpfInstance** InstanceList;
	uint8* AlphaList;
	mm::MemberFunction<void (ml::DrMdoMpfRenderData::*)(uint32, ml::DrMdoMpfObjectAlphaRenderBuffer*, const ml::bin::DrMdoMpfInstance*, float)> Callback;
	ml::DrMdoMpfObjectAlphaRenderBuffer* Next;
};

struct DrMdoMpfObjectAutoRenderBuffer
{
	uint32 PointListCount;
	ml::DrMdoMpfAutoPointList** PointListList;
	mm::MemberFunction<void (ml::DrMdoMpfRenderData::*)(uint32, ml::DrMdoMpfObjectAutoRenderBuffer*, ml::DrMdoMpfAutoPointList*)> Callback;
	ml::DrMdoMpfObjectAutoRenderBuffer* Next;
};

MM_NAMESPACE_END()
