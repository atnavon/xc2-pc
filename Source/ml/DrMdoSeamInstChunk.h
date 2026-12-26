#pragma once

#include "ml.h"

#include "DrMdoCtlSeam.h"
#include "DrMdoSeamResource.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoSeamInstChunkFlag : uint8
{
	DrMdoSeamInstChunkFlag_ReleaseInstanceLists,
	DrMdoSeamInstChunkFlag_LowResTexturesSet,
	DrMdoSeamInstChunkFlag_Release,
	DrMdoSeamInstChunkFlag_Collision,
	DrMdoSeamInstChunkFlag_Render,
	DrMdoSeamInstChunkFlag_ReadingEtcInstanceLists,
	DrMdoSeamInstChunkFlag_InstanceAnimShadow,
	DrMdoSeamInstChunkFlag_RenderThickness,
	DrMdoSeamInstChunkFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoSeamInstChunkFlag, DrMdoSeamInstChunkFlags);

enum DrMdoSeamInstRenderListType : uint32
{
	DrMdoSeamInstRenderListType_LodBlend,
	DrMdoSeamInstRenderListType_Regular,
	DrMdoSeamInstRenderListType_ForceDepthPrepass,
	DrMdoSeamInstRenderListType_COUNT,
};

struct DrMdoSeamInstRenderListEntry
{
	uint16 ModelIndex;
	uint16 GeometryListResourceIndex;
	uint32 InstanceBufferOffset;
	uint16 InstanceCount;
	uint16 AlphaInstanceCount;
	uint16 LodBlendInstanceCount;
	uint16 NonDepthPrepassInstanceCount;
	uint16 NodeAnimEtcBufferIndex;
	uint16 InstanceMoveEtcBufferIndex;
	uint16 OcclusionEtcBufferIndex;
	bool bMaskedLodBlend;
	ml::DrMdoSeamInstRenderListEntry* NextOcclusionEntry;
};

class DrMdoSeamInstChunk : public ml::DrMdoSeamResource
{
public:
	explicit DrMdoSeamInstChunk(uint16 InIndex);
	virtual ~DrMdoSeamInstChunk();
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager) override;
	void Initialize(const ml::bin::DrMdoSeamInstChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, grlib::Buffer3* InModelUniformBlock, ml::DrMdoSeamLodFadeInstanceManager* InLodFadeInstanceManager, const ml::DrMdoPosPartData& InPartData);
	void Finalize();
	bool Update(ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance);
	bool UpdateRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager, const ml::DrMdoPosPartData& InPartData, float InDeltaTime, float InForceDepthPrepassDistance, grlib::InstanceBuffer2* InInstanceBuffer, uint16* InGeometryListResourceTable, ml::DrMdoSeamGeometryList* InGeometryListResources, uint16* InTextureListResourceTable, ml::DrMdoSeamTextureList* InTextureListResources, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources, bool bInHighResTextures);
	ml::DrMdoRenderFlags UpdateRenderFlags();
	bool UpdateLowResTextures(ml::DrMdoSeamReadManager& InReadManager, const uint16* InTextureListResourceTable, ml::DrMdoSeamTextureList* InTextureListResources);
	void UpdateEtcInstanceLists(ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager, bool bInForceUnload);
	void UpdateInstanceRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, const ml::DrMdoPosPartData& InPartData, float InForceDepthPrepassDistance);
	void UpdateRenderList(const ml::DrCalcViewManager& InViewManager, grlib::InstanceBuffer2* InInstanceBuffer, const ml::DrMdoPosPartData& InPartData);
	void UpdateRenderRead(ml::DrMdoSeamReadManager& InReadManager, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources, bool bInHighResTextures);
	void TraverseTreeNode(uint16 InNodeIndex, const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, const ml::DrMdoPosPartData& InPartData, float InForceDepthPrepassDistance);
	void RenderTreeNode(const ml::bin::DrMdoPosRenderTreeNode* InBinNode, const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, const ml::DrMdoPosPartData& InPartData, float InForceDepthPrepassDistance);
	void RenderInstance(const ml::bin::DrMdoPosInstance* InBinInstance, ml::DrMdoPosInstance* InInstance, const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, float InForceDepthPrepassDistance, float InAlphaOverride);
	void RenderShadow(ml::DrPixelShadowObj* InShadowObj, ml::DrMdoCtlSeamInst* InSeam);
	void RenderShadow(ml::DrPixelShadowObj* InShadowObj, ml::DrMdoCtlSeamInst* InSeam, const ml::bin::DrMdoPosRenderTreeNode* InBinTreeNode, const ml::DrCalcViewManager& InViewManager);
	bool RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj, ml::DrMdoCtlSeamInst* InSeam);
	bool RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj, ml::DrMdoCtlSeamInst* InSeam, const ml::bin::DrMdoPosRenderTreeNode* InBinTreeNode, float InMinSize);
	void RenderShadowCacheAdd(uint32 InTableIndex, ml::DrMdoCtlSeamInst* InSeam, const ml::DrMdoPosPartData& InPartData);
	void RenderOcclusion();
	uint16 UpdateOcclusionBuffer(uint32 InModelIndex, uint32 InInstanceCount);
	void PushRenderListInstance(ml::DrMdoSeamInstRenderListType InType, uint32 InModelIndex, ml::DrMdoPosInstance* InInstance);
	bool EndReadInstanceList(uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer, const ml::DrMdoPosPartData& InPartData);
	void SetReadingInstanceLists();
	void UpdateShadowCache(uint64 InDirtyTileBitmap);
	ml::DrMdoCtlMatWork* GetMatWork();
	const mm::Bitmap32& GetMaterialRenderBitmap() const;
	bool IsRender() const;
	bool IsRenderThickness() const;
	bool IsInstanceAnimShadow() const;
	uint32 GetRenderInstanceCount() const;
	uint32 GetDepthPrepassInstanceCount() const;
	uint32 GetRenderListEntryCount() const;
	uint32 GetNodeAnimRenderListEntryCount() const;
	const ml::DrMdoSeamInstRenderListEntry& GetRenderListEntry(uint32 InIndex) const;
	const ml::DrMdoSeamInstRenderListEntry& GetNodeAnimRenderListEntry(uint32 InIndex) const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamInstChunk);
	ml::DrMdoCtlMatWork* MatWork = nullptr;
	ml::DrMdoSeamInstChunkFlags Flags;
	const ml::bin::DrMdoSeamInstChunk* BinChunk = nullptr;
	const ml::bin::DrMdoSeamInstInstanceListData* BinInstanceList = nullptr;
	const ml::bin::DrMdoPosModelGroup* BinModelGroups = nullptr;
	const ml::bin::DrMdoPosModelLod* BinModelLods = nullptr;
	ml::DrMdoSeamTextureList** TextureLists = nullptr;
	mm::Bitmap32 ModelRenderBitmap;
	mm::Bitmap32 ModelReadHighResBitmap;
	mm::Bitmap32 MaterialRenderBitmap;
	mm::Bitmap32 MaterialRenderHighResBitmap;
	mm::Bitmap32 TextureReadHighResBitmap;
	mm::Bitmap32 TextureEnableBitmap;
	mm::Bitmap32 GeometryListReadBitmap;
	mm::Bitmap32 EtcInstanceListReadBitmap;
	mm::Bitmap32 EtcInstanceListReleaseBitmap;
	mm::Bitmap32 MaterialReadyBitmap;
	mm::Bitmap32 ModelReadyBitmap;
	uint64 ShadowCacheTileBitmap = 0;
	uint32 RenderInstanceCount = 0;
	uint16* RenderInstanceByModelCount = nullptr;
	ml::DrMdoPosInstance** InstanceRenderListHeads[ml::DrMdoSeamInstRenderListType_COUNT];
	ml::DrMdoPosInstance** InstanceRenderListTails[ml::DrMdoSeamInstRenderListType_COUNT];
	ml::DrMdoSeamInstRenderListEntry* RenderListEntries = nullptr;
	ml::DrMdoSeamInstRenderListEntry** NodeAnimRenderListEntries = nullptr;
	ml::DrMdoSeamInstRenderListEntry* OcclusionRenderListHead = nullptr;
	ml::DrMdoSeamInstRenderListEntry* OcclusionRenderListTail = nullptr;
	uint32 RenderListEntryCount = 0;
	uint32 NodeAnimRenderListEntryCount = 0;
	uint32 OcclusionRenderListEntryCount = 0;
	uint32 DepthPrepassInstanceCount = 0;
	uint32 InstanceListCount = 0;
	ml::DrMdoSeamInstInstanceList* ActiveInstanceList = nullptr;
	ml::DrMdoSeamInstInstanceList** InstanceLists = nullptr;
	ml::DrMdoSeamInstInstanceList* InstanceListBuffer = nullptr;
	ml::DrMdoPointerAlphaManager* PointerAlphaManager = nullptr;
	ml::DrMdoSeamLodFadeInstanceManager* LodFadeInstanceManager = nullptr;
	float ReleaseElapsed = 0.0f;
	uint16 ReleaseFrameCounter = 0;
	void* RenderDataAddress = nullptr;
	uint32 RenderDataSize = 0;
	void* WorkBuffer = nullptr;
	void* MatWorkBuffer = nullptr;
};

MM_NAMESPACE_END()
