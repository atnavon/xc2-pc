#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrMdoSeamInstInstanceListFlag : uint8
{
	DrMdoSeamInstInstanceListFlag_Releasing = 1,
	DrMdoSeamInstInstanceListFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoSeamInstInstanceListFlag, DrMdoSeamInstInstanceListFlags);

class DrMdoSeamInstInstanceList : public mm::NoCopy
{
public:
	DrMdoSeamInstInstanceList();
	~DrMdoSeamInstInstanceList();
	void InitializeBase(const ml::bin::DrMdoSeamInstInstanceListData* InBinInstanceList, const ml::DrMdoPosPartData& InPartData);
	void InitializeEtc(ml::DrMdoSeamReadBuffer* InBufferObj, const ml::DrMdoPosPartData& InPartData);
	void Finalize();
	void Update();
	void ReleaseReadBuffer(ml::DrMdoSeamReadMemManager& InReadMemManager);
	void UpdateRead(ml::DrMdoSeamReadManager& InReadManager, uint16* InGeometryListResourceTable, ml::DrMdoSeamGeometryList* InGeometryListResources, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources);
	void UpdateReadRequests(const ml::bin::DrMdoSeamInstReadTreeNode* InBinNode, const mm::Vec3& InReadPos, ml::DrMdoSeamReadManager& InReadManager, uint16* InGeometryListResourceTable, ml::DrMdoSeamGeometryList* InGeometryListResources, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources);
	void UpdateShadowCache(uint64 InDirtyTileBitmap);
	const ml::bin::DrMdoPosRenderTreeNode* GetBinRenderTreeNode(uint32 InIndex) const;
	const ml::bin::DrMdoPosInstance* GetBinInstance(uint32 InIndex) const;
	ml::DrMdoPosInstance* GetInstance(uint32 InIndex);
	uint32 GetRenderTreeNodeChildIndex(const ml::bin::DrMdoPosRenderTreeNode* InBinNode, uint32 InIndex);
	uint32 GetRenderTreeNodeInstanceIndex(const ml::bin::DrMdoPosRenderTreeNode* InBinNode, uint32 InIndex);
	uint32 GetRenderTreeRootNodeCount() const;
	uint32 GetAnimatedInstanceCount() const;
	uint32 GetFirstAnimatedInstancePartIndex() const;
	mm::Bitmap32& GetShadowCacheInstanceBitmap(uint32 InIndex);
	bool IsClipGroupActive(uint32 InGroup) const;
	void SetReleasing();

private:
	ml::DrMdoSeamInstInstanceListFlags Flags;
	const void* BinInstanceList = nullptr;
	uint32 InstanceCount = 0;
	ml::DrMdoPosInstance* Instances = nullptr;
	const ml::bin::DrMdoPosInstance* BinInstances = nullptr;
	const ml::bin::DrMdoSeamInstReadTreeData* BinReadTree = nullptr;
	const ml::bin::DrMdoSeamInstReadTreeNode* BinReadTreeNodes = nullptr;
	const uint16* BinReadTreeGeometryListResourceIndices = nullptr;
	const uint16* BinReadTreeTextureResourceIndices = nullptr;
	const ml::bin::DrMdoPosRenderTreeNode* BinRenderTreeNodes = nullptr;
	mm::Bitmap32* ShadowCacheInstanceBitmaps = nullptr;
	uint32 RenderTreeRootNodeCount = 0;
	uint32 FirstAnimatedInstancePartIndex = 0;
	uint32 AnimatedInstanceCount = 0;
	ml::DrCalcClipList* ClipList = nullptr;
	ml::DrMdoSeamReadBuffer* ReadBufferObj = nullptr;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
