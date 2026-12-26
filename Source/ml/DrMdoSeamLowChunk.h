#pragma once

#include "ml.h"

#include "DrMdoCtlSeam.h"
#include "DrMdoSeamResource.h"

#include "mm/Bitmap.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoSeamLowChunkFlag : uint8
{
	DrMdoSeamLowChunkFlag_Render,
	DrMdoSeamLowChunkFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoSeamLowChunkFlag, DrMdoSeamLowChunkFlags);

struct DrMdoSeamLowChunkRenderListItem
{
	uint16 ModelIndex;
	uint16 MeshIndex;
	uint16 AlphaTableIndex;
	uint16 NextItemIndexPlusOne;
};

class DrMdoSeamLowChunk : public ml::DrMdoSeamResource
{
public:
	explicit DrMdoSeamLowChunk(uint16 InIndex);
	virtual ~DrMdoSeamLowChunk();
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager) override;
	void Initialize(const ml::bin::DrMdoSeamLowChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, grlib::Buffer3* InModelUniformBlock);
	void Finalize();
	bool Update(const ml::DrCalcViewManager& InViewManager, ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance);
	bool UpdateRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, const mm::Bitmap32& InBaseChunkRenderBitmap, const mm::Bitmap32* InBasePartReadBitmap, const ml::DrMdoAlphaTableData* InBasePartAlphaTable);
	void UpdateMeshRender(uint16 InModelIndex, uint32 InMeshIndex, uint32 InAlphaTableIndex, bool bInFading);
	void PushRenderList(ml::DrMdoRenderPass InPass, uint16 InModelIndex, uint16 InMeshIndex, uint16 InMaterialIndex, uint16 InAlphaTableIndex, bool bInDepthPrepass);
	bool IterRenderList(const ml::DrMdoSeamLowChunkRenderListItem*& InOutItem);
	const ml::DrMdoSeamLowChunkRenderListItem* GetRenderListHead(ml::DrMdoRenderPass InPass, uint32 InListIndex, bool bInDepthPrepass);
	uint32 GetRenderListCount(ml::DrMdoRenderPass InPass, bool bInDepthPrepass);
	bool IsRender() const;
	ml::DrMdoCtlMatWork* GetMatWork();
	const mm::Bitmap32& GetMaterialRenderBitmap() const;
	ml::DrMdoAlphaTableData* GetAlphaTable();
	ml::DrMdoRenderFlags GetRenderFlags() const;
	uint32 GetBaseResourceIndex() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamLowChunk);
	ml::DrMdoCtlMatWork* MatWork = nullptr;
	ml::DrMdoSeamLowChunkFlags Flags;
	ml::DrMdoRenderFlags RenderFlags;
	const ml::bin::DrMdoSeamLowChunk* BinChunk = nullptr;
	mm::Bitmap32 MaterialRenderBitmap;
	float ReleaseElapsed = 0.0f;
	uint16 ReleaseFrameCounter = 0;
	float FadeAlpha = 0.0f;
	ml::DrMdoAlphaTableData* AlphaTable = nullptr;
	ml::DrMdoSeamLowChunkRenderListItem* RenderListBuffer = nullptr;
	uint32 RenderListBufferIndex = 0;
	void* RenderDataAddress = nullptr;
	uint32 RenderDataSize = 0;
	ml::DrMdoSeamLowChunkRenderListItem** RenderListTails = nullptr;
	ml::DrMdoSeamLowChunkRenderListItem** RenderListHeads = nullptr;
	uint32* RenderListCount = 0;
	ml::DrMdoSeamLowChunkRenderListItem** DepthPrepassRenderListTails = nullptr;
	ml::DrMdoSeamLowChunkRenderListItem** DepthPrepassRenderListHeads = nullptr;
	uint32* DepthPrepassRenderListCount = 0;
	void* WorkBuffer = nullptr;
	void* MatWorkBuffer = nullptr;
};

MM_NAMESPACE_END()
