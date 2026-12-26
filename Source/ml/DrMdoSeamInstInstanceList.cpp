#include "DrMdoSeamInstInstanceList.h"

#include "DrCalcClipList.h"
#include "DrCalcManager.h"
#include "DrManager.h"
#include "DrMdoPosBinary.h"
#include "DrMdoPosInstance.h"
#include "DrMdoPosPart.h"
#include "DrMdoPosPartData.h"
#include "DrMdoSeamGeometryList.h"
#include "DrMdoSeamInstBinary.h"
#include "DrMdoSeamReadManager.h"
#include "DrMdoSeamReadMemManager.h"
#include "DrMdoSeamTexture.h"
#include "DrPixelShadowCacheManager.h"

ml::DrMdoSeamInstInstanceList::DrMdoSeamInstInstanceList()
{
}

ml::DrMdoSeamInstInstanceList::~DrMdoSeamInstInstanceList()
{
	Finalize();
}

void ml::DrMdoSeamInstInstanceList::InitializeBase(const ml::bin::DrMdoSeamInstInstanceListData* InBinInstanceList, const ml::DrMdoPosPartData& InPartData)
{
	Finalize();

	Flags.Clear();
	BinInstanceList = InBinInstanceList;
	InstanceCount = InBinInstanceList->InstanceCount;
	BinInstances = mm::Mem::Offset<ml::bin::DrMdoPosInstance>(InBinInstanceList, InBinInstanceList->InstancesOffset);

	BinRenderTreeNodes = mm::Mem::Offset<ml::bin::DrMdoPosRenderTreeNode>(InBinInstanceList, InBinInstanceList->RenderTreeNodesOffset);
	RenderTreeRootNodeCount = InBinInstanceList->RenderTreeRootNodeCount;

	if (InPartData.IsValid())
	{
		FirstAnimatedInstancePartIndex = InBinInstanceList->FirstAnimatedInstancePartIndex;
		AnimatedInstanceCount = InBinInstanceList->AnimatedInstanceCount;
	}
	else
	{
		FirstAnimatedInstancePartIndex = 0;
		AnimatedInstanceCount = 0;
	}

	if (InBinInstanceList->ReadTreeDataOffset)
	{
		BinReadTree = mm::Mem::Offset<ml::bin::DrMdoSeamInstReadTreeData>(InBinInstanceList, InBinInstanceList->ReadTreeDataOffset);
		BinReadTreeNodes = mm::Mem::Offset<ml::bin::DrMdoSeamInstReadTreeNode>(InBinInstanceList, BinReadTree->NodesOffset);
		BinReadTreeGeometryListResourceIndices = mm::Mem::Offset<uint16>(InBinInstanceList, BinReadTree->GeometryListResourceIndicesOffset);
		BinReadTreeTextureResourceIndices = mm::Mem::Offset<uint16>(InBinInstanceList, BinReadTree->TextureResourceIndicesOffset);
	}
	else
	{
		BinReadTree = nullptr;
		BinReadTreeNodes = nullptr;
		BinReadTreeGeometryListResourceIndices = nullptr;
		BinReadTreeTextureResourceIndices = nullptr;
	}

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrMdoPosInstance>(InstanceCount);

	if (InBinInstanceList->ClipListOffset)
	{
		ml::DrCalcClipList::Reserve(Builder, InBinInstanceList, InBinInstanceList->ClipListOffset);
	}

	Builder.Reserve<mm::Bitmap32>(ml::SCACHE_TABLE_COUNT* ml::SCACHE_TILE_COUNT);

	for (uint32 i = 0; i < (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT); ++i)
	{
		mm::Bitmap32::Reserve(Builder, InstanceCount);
	}

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()));

	Instances = Builder.AddManyFunc<ml::DrMdoPosInstance>(InstanceCount, [this](ml::DrMdoPosInstance* InItem, uint16 InIndex)
	{
		InItem->SetBinInstance(&BinInstances[InIndex]);
	});

	if (InPartData.IsValid())
	{
		uint32 DynamicPartIndex = InBinInstanceList->FirstDynamicPartIndex + InPartData.GetFirstDynamicPartIndex();

		for (uint32 i = 0; i < InBinInstanceList->DynamicPartCount; ++i)
		{
			uint32 InstanceIndex = InPartData.GetPart(DynamicPartIndex + i).GetInstanceIndex();

			Instances[InstanceIndex].SetPartIndex(DynamicPartIndex + i);
		}

		uint32 StaticPartIndex = InBinInstanceList->FirstStaticPartIndex + InPartData.GetFirstStaticPartIndex();

		for (uint32 i = 0; i < InBinInstanceList->StaticPartCount; ++i)
		{
			uint32 InstanceIndex = InPartData.GetPart(StaticPartIndex + i).GetInstanceIndex();

			Instances[InstanceIndex].SetPartIndex(StaticPartIndex + i);
		}
	}

	if (InBinInstanceList->ClipListOffset)
	{
		ClipList = ml::DrCalcClipList::Create(Builder, InBinInstanceList, InBinInstanceList->ClipListOffset);
	}

	ShadowCacheInstanceBitmaps = Builder.AddMany<mm::Bitmap32>(ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT);

	for (uint32 i = 0; i < (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT); ++i)
	{
		ShadowCacheInstanceBitmaps[i].Initialize(Builder, InstanceCount);
	}
}

void ml::DrMdoSeamInstInstanceList::InitializeEtc(ml::DrMdoSeamReadBuffer* InBufferObj, const ml::DrMdoPosPartData& InPartData)
{
	Finalize();

	Flags.Clear();
	ReadBufferObj = InBufferObj;

	const ml::bin::DrMdoSeamInstEtcInstanceListData* BinEtcInstanceList = mm::Cast<ml::bin::DrMdoSeamInstEtcInstanceListData>(InBufferObj->Buffer);

	BinInstanceList = BinEtcInstanceList;
	InstanceCount = BinEtcInstanceList->InstanceCount;
	BinInstances = mm::Mem::Offset<ml::bin::DrMdoPosInstance>(BinEtcInstanceList, BinEtcInstanceList->InstancesOffset);

	BinRenderTreeNodes = mm::Mem::Offset<ml::bin::DrMdoPosRenderTreeNode>(BinEtcInstanceList, BinEtcInstanceList->RenderTreeNodesOffset);
	RenderTreeRootNodeCount = BinEtcInstanceList->RenderTreeRootNodeCount;

	if (InPartData.IsValid())
	{
		FirstAnimatedInstancePartIndex = BinEtcInstanceList->FirstAnimatedInstancePartIndex;
		AnimatedInstanceCount = BinEtcInstanceList->AnimatedInstanceCount;
	}
	else
	{
		FirstAnimatedInstancePartIndex = 0;
		AnimatedInstanceCount = 0;
	}

	if (BinEtcInstanceList->ReadTreeDataOffset)
	{
		BinReadTree = mm::Mem::Offset<ml::bin::DrMdoSeamInstReadTreeData>(BinEtcInstanceList, BinEtcInstanceList->ReadTreeDataOffset);
		BinReadTreeNodes = mm::Mem::Offset<ml::bin::DrMdoSeamInstReadTreeNode>(BinEtcInstanceList, BinReadTree->NodesOffset);
		BinReadTreeGeometryListResourceIndices = mm::Mem::Offset<uint16>(BinEtcInstanceList, BinReadTree->GeometryListResourceIndicesOffset);
		BinReadTreeTextureResourceIndices = mm::Mem::Offset<uint16>(BinEtcInstanceList, BinReadTree->TextureResourceIndicesOffset);
	}
	else
	{
		BinReadTree = nullptr;
		BinReadTreeNodes = nullptr;
		BinReadTreeGeometryListResourceIndices = nullptr;
		BinReadTreeTextureResourceIndices = nullptr;
	}

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrMdoPosInstance>(InstanceCount);

	if (BinEtcInstanceList->ClipListOffset)
	{
		ml::DrCalcClipList::Reserve(Builder, BinEtcInstanceList, BinEtcInstanceList->ClipListOffset);
	}

	Builder.Reserve<mm::Bitmap32>(ml::SCACHE_TABLE_COUNT* ml::SCACHE_TILE_COUNT);

	for (uint32 i = 0; i < (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT); ++i)
	{
		mm::Bitmap32::Reserve(Builder, InstanceCount);
	}

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()));

	Instances = Builder.AddManyFunc<ml::DrMdoPosInstance>(InstanceCount, [this](ml::DrMdoPosInstance* InItem, uint16 InIndex)
	{
		InItem->SetBinInstance(&BinInstances[InIndex]);
	});

	if (InPartData.IsValid())
	{
		uint32 DynamicPartIndex = BinEtcInstanceList->FirstDynamicPartIndex + InPartData.GetFirstDynamicPartIndex();

		for (uint32 i = 0; i < BinEtcInstanceList->DynamicPartCount; ++i)
		{
			uint32 InstanceIndex = InPartData.GetPart(DynamicPartIndex + i).GetInstanceIndex();

			Instances[InstanceIndex].SetPartIndex(DynamicPartIndex + i);
		}

		uint32 StaticPartIndex = BinEtcInstanceList->FirstStaticPartIndex + InPartData.GetFirstStaticPartIndex();

		for (uint32 i = 0; i < BinEtcInstanceList->StaticPartCount; ++i)
		{
			uint32 InstanceIndex = InPartData.GetPart(StaticPartIndex + i).GetInstanceIndex();

			Instances[InstanceIndex].SetPartIndex(StaticPartIndex + i);
		}
	}

	if (BinEtcInstanceList->ClipListOffset)
	{
		ClipList = ml::DrCalcClipList::Create(Builder, BinEtcInstanceList, BinEtcInstanceList->ClipListOffset);
	}

	ShadowCacheInstanceBitmaps = Builder.AddMany<mm::Bitmap32>(ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT);

	for (uint32 i = 0; i < (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT); ++i)
	{
		ShadowCacheInstanceBitmaps[i].Initialize(Builder, InstanceCount);
	}
}

void ml::DrMdoSeamInstInstanceList::Finalize()
{
	for (uint32 i = 0; i < InstanceCount; ++i)
	{
		Instances[i].GetOcclusionQueryGroup()->Finalize();
	}

	InstanceCount = 0;

	MM_ASSERT(not ReadBufferObj);

	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), WorkBuffer);
}

void ml::DrMdoSeamInstInstanceList::Update()
{
	if (Flags.Test(ml::DrMdoSeamInstInstanceListFlag_Releasing))
	{
		return;
	}

	if (ClipList)
	{
		ClipList->Update(ml::DrManager::Get().GetCalcManager().GetClipManager());
	}
}

void ml::DrMdoSeamInstInstanceList::ReleaseReadBuffer(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	if (ReadBufferObj)
	{
		InReadMemManager.FreeBufferObj(ReadBufferObj);

		ReadBufferObj = nullptr;
	}
}

void ml::DrMdoSeamInstInstanceList::UpdateRead(ml::DrMdoSeamReadManager& InReadManager, uint16* InGeometryListResourceTable, ml::DrMdoSeamGeometryList* InGeometryListResources, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources)
{
	if (not BinReadTree)
	{
		return;
	}

	for (uint32 i = 0; i < InReadManager.GetReadPosCount(); ++i)
	{
		mm::Vec3 ReadPos = InReadManager.GetReadPos(i);

		for (uint32 j = 0; j < BinReadTree->RootNodeCount; ++j)
		{
			const ml::bin::DrMdoSeamInstReadTreeNode* BinNode = &BinReadTreeNodes[j];

			UpdateReadRequests(BinNode, ReadPos, InReadManager, InGeometryListResourceTable, InGeometryListResources, InTextureResourceTable, InTextureResources);
		}
	}
}

void ml::DrMdoSeamInstInstanceList::UpdateReadRequests(const ml::bin::DrMdoSeamInstReadTreeNode* InBinNode, const mm::Vec3& InReadPos, ml::DrMdoSeamReadManager& InReadManager, uint16* InGeometryListResourceTable, ml::DrMdoSeamGeometryList* InGeometryListResources, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources)
{
	if (mm::Vec3::AnyGreaterEqualThan(mm::Vec3::Abs(InReadPos - InBinNode->Position), InBinNode->Size))
	{
		return;
	}

	if (InBinNode->Flags & ml::bin::DrMdoSeamInstReadTreeNodeFlag_GeometryLists)
	{
		for (uint32 i = 0; i < InBinNode->GeometryListCount; ++i)
		{
			const uint16* BinGeometryListIndex = mm::Mem::Offset<uint16>(BinInstanceList, InBinNode->GeometryListIndicesOffset, i);
			uint16 GeometryListResourceIndex = BinReadTreeGeometryListResourceIndices[*BinGeometryListIndex];
			uint16 GeometryListIndex = InGeometryListResourceTable[GeometryListResourceIndex];

			if (GeometryListIndex > 0)
			{
				InGeometryListResources[GeometryListIndex - 1].ResetReleaseElapsed();
			}
			else
			{
				InReadManager.RequestRead_GeometryList(GeometryListResourceIndex);
			}
		}
	}

	if (InBinNode->Flags & ml::bin::DrMdoSeamInstReadTreeNodeFlag_Textures)
	{
		for (uint32 i = 0; i < InBinNode->TextureCount; ++i)
		{
			const uint16* BinTextureIndex = mm::Mem::Offset<uint16>(BinInstanceList, InBinNode->TextureIndicesOffset, i);
			uint16 TextureResourceIndex = BinReadTreeTextureResourceIndices[*BinTextureIndex];
			uint16 TextureIndex = InTextureResourceTable[TextureResourceIndex];

			if (TextureIndex > 0)
			{
				InTextureResources[TextureIndex - 1].ResetMidResReleaseElapsed();
			}
			else
			{
				InReadManager.RequestRead_MidResTexture(TextureResourceIndex);
			}
		}
	}

	if (InBinNode->Flags & ml::bin::DrMdoSeamInstReadTreeNodeFlag_ChildNodes)
	{
		for (uint32 i = 0; i < InBinNode->ChildNodeCount; ++i)
		{
			const uint16* BinChildNodeIndex = mm::Mem::Offset<uint16>(BinInstanceList, InBinNode->ChildNodeIndicesOffset, i);

			UpdateReadRequests(&BinReadTreeNodes[*BinChildNodeIndex], InReadPos, InReadManager, InGeometryListResourceTable, InGeometryListResources, InTextureResourceTable, InTextureResources);
		}
	}
}

void ml::DrMdoSeamInstInstanceList::UpdateShadowCache(uint64 InDirtyTileBitmap)
{
	for (uint32 i = 0; i < (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT); ++i)
	{
		if (mm::Bit::Test(InDirtyTileBitmap, i))
		{
			ShadowCacheInstanceBitmaps[i].Clear();
		}
	}
}

const ml::bin::DrMdoPosRenderTreeNode* ml::DrMdoSeamInstInstanceList::GetBinRenderTreeNode(uint32 InIndex) const
{
	return &BinRenderTreeNodes[InIndex];
}

const ml::bin::DrMdoPosInstance* ml::DrMdoSeamInstInstanceList::GetBinInstance(uint32 InIndex) const
{
	MM_ASSERT(InIndex < InstanceCount);

	return &BinInstances[InIndex];
}

ml::DrMdoPosInstance* ml::DrMdoSeamInstInstanceList::GetInstance(uint32 InIndex)
{
	MM_ASSERT(InIndex < InstanceCount);

	return &Instances[InIndex];
}

uint32 ml::DrMdoSeamInstInstanceList::GetRenderTreeNodeChildIndex(const ml::bin::DrMdoPosRenderTreeNode* InBinNode, uint32 InIndex)
{
	return *mm::Mem::Offset<uint16>(BinInstanceList, InBinNode->ChildNodeIndicesOffset, InIndex);
}

uint32 ml::DrMdoSeamInstInstanceList::GetRenderTreeNodeInstanceIndex(const ml::bin::DrMdoPosRenderTreeNode* InBinNode, uint32 InIndex)
{
	return *mm::Mem::Offset<uint32>(BinInstanceList, InBinNode->InstanceIndicesOffset, InIndex);
}

uint32 ml::DrMdoSeamInstInstanceList::GetRenderTreeRootNodeCount() const
{
	return RenderTreeRootNodeCount;
}

uint32 ml::DrMdoSeamInstInstanceList::GetAnimatedInstanceCount() const
{
	return AnimatedInstanceCount;
}

uint32 ml::DrMdoSeamInstInstanceList::GetFirstAnimatedInstancePartIndex() const
{
	return FirstAnimatedInstancePartIndex;
}

mm::Bitmap32& ml::DrMdoSeamInstInstanceList::GetShadowCacheInstanceBitmap(uint32 InIndex)
{
	return ShadowCacheInstanceBitmaps[InIndex];
}

bool ml::DrMdoSeamInstInstanceList::IsClipGroupActive(uint32 InGroup) const
{
	return ClipList->IsGroupActive(InGroup);
}

void ml::DrMdoSeamInstInstanceList::SetReleasing()
{
	Flags.Set(ml::DrMdoSeamInstInstanceListFlag_Releasing);
}
