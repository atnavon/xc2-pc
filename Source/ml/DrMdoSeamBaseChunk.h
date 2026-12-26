#pragma once

#include "ml.h"

#include "DrMdoCtlSeam.h"
#include "DrMdoSeamResource.h"

#include "mm/Bitmap.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoSeamBaseChunkFlag : uint8
{
	DrMdoSeamBaseChunkFlag_LowResTexturesSet,
	DrMdoSeamBaseChunkFlag_Render,
	DrMdoSeamBaseChunkFlag_ReadingGeometryLists,
	DrMdoSeamBaseChunkFlag_Release,
	DrMdoSeamBaseChunkFlag_GeometryLod,
	DrMdoSeamBaseChunkFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoSeamBaseChunkFlag, DrMdoSeamBaseChunkFlags);

struct DrMdoSeamBaseChunkRenderListItem
{
	uint16 ModelIndex;
	uint16 MeshIndex;
	uint16 GeometryDataIndex;
	uint16 AlphaTableIndex;
	uint16 NextItemIndexPlusOne;
};

struct DrMdoSeamBaseChunkGeometry
{
	uint16 ModelIndex;
	uint16 MeshIndex;
	uint16 GeometryDataIndex;
	uint16 AlphaTableIndex;
	uint16 NextItemIndexPlusOne;
};

class DrMdoSeamBaseChunk : public ml::DrMdoSeamResource
{
public:
	explicit DrMdoSeamBaseChunk(uint16 InIndex);
	virtual ~DrMdoSeamBaseChunk();
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager) override;
	void Initialize(const ml::bin::DrMdoSeamBaseChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, grlib::Buffer3* InModelUniformBlock);
	void Finalize();
	bool Update(const ml::DrCalcViewManager& InViewManager, ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance);
	ml::DrMdoRenderFlags UpdateRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager, float InForceDepthPrepassDistance, uint16* InTextureListResourceTable, ml::DrMdoSeamTextureList* InTextureListResources, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources, bool bInHighResTextures, float InPartRadius, float InLodPartRadius);
	bool UpdateLowResTextures(ml::DrMdoSeamReadManager& InReadManager, const uint16* InTextureListResourceTable, ml::DrMdoSeamTextureList* InTextureListResources);
	void UpdateTextures(ml::DrMdoSeamReadManager& InReadManager, const uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources, bool bInHighResTextures);
	void BeginUpdateParts(ml::DrMdoSeamReadMemManager& InReadMemManager);
	void UpdateParts(ml::DrMdoSeamReadManager& InReadManager, const mm::Vec3& InReadPos, float InPartRadius, float InLodPartRadius);
	void EndUpdateParts();
	void UpdateModelRead(const mm::Vec3& InReadPos, const ml::bin::DrMdoSeamBaseModelTreeNode* InBinModelTreeNode);
	void UpdateModelRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, float InForceDepthPrepassDistance, const ml::bin::DrMdoSeamBaseModelTreeNode* InBinModelTreeNode);
	void UpdateMeshRender(uint16 InModelIndex, uint32 InMeshIndex, uint32 InGeometryListIndex, bool bInForceDepthPrepass, uint32 InAlphaTableIndex, bool bInFading);
	void RenderShadow(ml::DrPixelShadowObj* InShadowObj, ml::DrMdoCtlSeamBase* InSeam);
	void RenderShadow(ml::DrPixelShadowObj* InShadowObj, ml::DrMdoCtlSeamBase* InSeam, const ml::bin::DrMdoSeamBaseModelTreeNode* InBinModelTreeNode);
	bool RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj, ml::DrMdoCtlSeamBase* InSeam);
	bool RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj, ml::DrMdoCtlSeamBase* InSeam, const ml::bin::DrMdoSeamBaseModelTreeNode* InBinModelTreeNode);
	void PushRenderList(ml::DrMdoRenderPass InPass, uint16 InModelIndex, uint16 InMeshIndex, uint16 InGeometryListIndex, uint16 InMaterialIndex, uint16 InAlphaTableIndex, bool bInDepthPrepass);
	bool IterRenderList(const ml::DrMdoSeamBaseChunkRenderListItem*& InOutItem);
	const ml::DrMdoSeamBaseChunkRenderListItem* GetRenderListHead(ml::DrMdoRenderPass InPass, uint32 InListIndex, bool bInDepthPrepass);
	uint32 GetRenderListCount(ml::DrMdoRenderPass InPass, bool bInDepthPrepass);
	void BeginRender();
	void EndRender();
	bool EndReadGeometryList(ml::DrMdoSeamReadMemManager& InReadMemManager, uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer);
	void SetReadingGeometryLists();
	void SetActiveGeometryList(uint16 InIndex);
	void UpdateShadowCache(uint64 InDirtyTileBitmap);
	bool IsRender() const;
	ml::DrMdoCtlMatWork* GetMatWork();
	const mm::Bitmap32& GetMaterialRenderBitmap() const;
	const mm::Bitmap32& GetPartReadCombinedBitmap() const;
	ml::DrMdoAlphaTableData* GetAlphaTable();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamBaseChunk);
	ml::DrMdoCtlMatWork* MatWork = nullptr;
	ml::DrMdoSeamBaseChunkFlags Flags;
	ml::DrMdoRenderFlags RenderFlags;
	const ml::bin::DrMdoSeamBaseChunk* BinChunk = nullptr;
	const ml::bin::DrMdoSeamBaseModelTree* BinModelTree = nullptr;
	const ml::bin::DrMdoSeamBaseModelTreeNode* BinModelTreeNodes = nullptr;
	const ml::bin::DrMdoSeamBaseModelTreeModel* BinModelTreeModels = nullptr;
	const uint16* BinModelTreeModelIndices = nullptr;
	const uint16* BinModelTreeNodeIndices = nullptr;
	const ml::bin::DrMdoClipGroupData* BinClipGroupData = nullptr;
	const ml::bin::DrMdoSeamBasePartData* BinPartData = nullptr;
	const uint16* BinPartIndicesByModel = nullptr;
	uint32 PartCount = 0;
	ml::DrMdoSeamTextureList** TextureLists = nullptr;
	ml::DrMdoSeamReadBuffer** GeometryListReadBufferObjs = nullptr;
	ml::DrMdoGeometryData** GeometryLists = nullptr;
	mm::Bitmap32 PartReadCombinedBitmap;
	mm::Bitmap32 PartReadBitmap;
	mm::Bitmap32 PartUseBitmap;
	mm::Bitmap32 PartReleaseBitmap;
	mm::Bitmap32 MaterialReadMidResBitmap;
	mm::Bitmap32 MaterialReadHighResBitmap;
	mm::Bitmap32 MaterialRenderBitmap;
	mm::Bitmap32 TextureReadMidResBitmap;
	mm::Bitmap32 TextureReadHighResBitmap;
	mm::Bitmap32 TextureEnableBitmap;
	mm::Bitmap32 ClipGroupBitmap;
	mm::Bitmap32* ShadowCacheModelBitmaps = nullptr;
	uint64 ShadowCacheTileBitmap = 0;
	float ReleaseElapsed = 0.0f;
	uint16 ReleaseFrameCounter = 0;
	float FadeAlpha = 0.0f;
	uint16 ActiveGeometryListIndex = NO_INDEX;
	ml::DrMdoAlphaTableData* AlphaTable = nullptr;
	ml::DrMdoSeamBaseChunkRenderListItem* RenderListBuffer = nullptr;
	uint32 RenderListBufferIndex = 0;
	void* RenderDataAddress = nullptr;
	uint32 RenderDataSize = 0;
	ml::DrMdoSeamBaseChunkRenderListItem** RenderListTails = nullptr;
	ml::DrMdoSeamBaseChunkRenderListItem** RenderListHeads = nullptr;
	uint32* RenderListCount = 0;
	ml::DrMdoSeamBaseChunkRenderListItem** DepthPrepassRenderListTails = nullptr;
	ml::DrMdoSeamBaseChunkRenderListItem** DepthPrepassRenderListHeads = nullptr;
	uint32* DepthPrepassRenderListCount = 0;
	void* WorkBuffer = nullptr;
	void* MatWorkBuffer = nullptr;
};

MM_NAMESPACE_END()
