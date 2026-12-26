#include "DrMdoSeamBaseChunk.h"

#include "DrCalcClipManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoAlphaTableData.h"
#include "DrMdoCtlMat.h"
#include "DrMdoCtlRender.h"
#include "DrMdoCtlSeamBase.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoGeometryData.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoSeamBaseBinary.h"
#include "DrMdoSeamReadMemManager.h"
#include "DrMdoSeamTexture.h"
#include "DrMdoSeamTextureBinary.h"
#include "DrMdoSeamTextureList.h"
#include "DrPixelManager.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPixelShadowCacheObj.h"
#include "DrPixelShadowObj.h"

ml::DrMdoSeamBaseChunk::DrMdoSeamBaseChunk(uint16 InIndex)
	: ml::DrMdoSeamResource(InIndex)
{
}

ml::DrMdoSeamBaseChunk::~DrMdoSeamBaseChunk()
{
	Finalize();
}

void ml::DrMdoSeamBaseChunk::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	if (GeometryLists)
	{
		for (uint32 i = 0; i < PartCount; ++i)
		{
			mm::Delete(ml::DrManager::Get().GetClassMem(), GeometryLists[i]);

			if (GeometryListReadBufferObjs[i])
			{
				InReadMemManager.FreeBufferObj(GeometryListReadBufferObjs[i]);
			}
		}

		GeometryLists = nullptr;
		GeometryListReadBufferObjs = nullptr;
	}

	PartReadCombinedBitmap.Clear();
	PartReadBitmap.Clear();
	PartUseBitmap.Clear();
	PartReleaseBitmap.Clear();
	PartCount = 0;

	Finalize();

	ml::DrMdoSeamResource::FinalizeResource(InReadMemManager);
}

void ml::DrMdoSeamBaseChunk::Initialize(const ml::bin::DrMdoSeamBaseChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, grlib::Buffer3* InModelUniformBlock)
{
	Flags.Clear();
	ReleaseElapsed = 0.0f;
	ReleaseFrameCounter = 0;
	FadeAlpha = 0.0f;

	InMatWork->ModelUniformBlock = InModelUniformBlock;

	MatWork = InMatWork;
	MatWorkBuffer = InMatWorkBuffer;
	BinChunk = InBinChunk;

	BinModelTree = mm::Mem::Offset<ml::bin::DrMdoSeamBaseModelTree>(BinChunk, BinChunk->ModelTreeDataOffset);
	BinModelTreeModels = mm::Mem::Offset<ml::bin::DrMdoSeamBaseModelTreeModel>(BinModelTree, BinModelTree->ModelsOffset);
	BinModelTreeNodes = mm::Mem::Offset<ml::bin::DrMdoSeamBaseModelTreeNode>(BinModelTree, BinModelTree->NodesOffset);
	BinModelTreeModelIndices = mm::Mem::Offset<uint16>(BinModelTree, BinModelTree->ModelIndicesOffset);
	BinModelTreeNodeIndices = mm::Mem::Offset<uint16>(BinModelTree, BinModelTree->NodeIndicesOffset);

	if (MatWork->BinModelData->ClipGroupDataOffset)
	{
		BinClipGroupData = mm::Mem::Offset<ml::bin::DrMdoClipGroupData>(MatWork->BinModelData, MatWork->BinModelData->ClipGroupDataOffset);
	}
	else
	{
		BinClipGroupData = nullptr;
	}

	BinPartData = mm::Mem::Offset<ml::bin::DrMdoSeamBasePartData>(BinChunk, BinChunk->PartDataOffset);
	BinPartIndicesByModel = mm::Mem::Offset<uint16>(BinPartData, BinPartData->PartIndicesByModelOffset);

	PartCount = BinPartData->PartCount;

	if (BinPartData->Flags & ml::bin::DrMdoSeamBaseGeometryReadDataFlag_Lod)
	{
		PartCount *= 2;
		Flags.Set(ml::DrMdoSeamBaseChunkFlag_GeometryLod);
	}

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrMdoSeamBaseChunkRenderListItem>(BinModelTree->ModelCount + MatWork->BinModelData->RenderListBufferSize);

	if (BinChunk->TextureListCount)
	{
		Builder.Reserve<ml::DrMdoSeamTextureList*>(BinChunk->TextureListCount);
	}

	Builder.Reserve<mm::Bitmap32>(ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT);

	for (uint32 i = 0; i < (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT); ++i)
	{
		mm::Bitmap32::Reserve(Builder, MatWork->ModelCount);
	}

	Builder.Reserve<ml::DrMdoSeamReadBuffer*>(PartCount);
	Builder.Reserve<ml::DrMdoGeometryData*>(PartCount);

	ml::DrMdoAlphaTableData::Reserve(Builder, BinPartData->PartCount);

	mm::Bitmap32::Reserve(Builder, BinPartData->PartCount);
	mm::Bitmap32::Reserve(Builder, PartCount);
	mm::Bitmap32::Reserve(Builder, PartCount);
	mm::Bitmap32::Reserve(Builder, PartCount);

	uint32 RenderListSize = MatWork->MaterialCount * ml::DrMdoRenderPass_COUNT;

	Builder.Reserve<ml::DrMdoSeamBaseChunkRenderListItem*>(RenderListSize);
	Builder.Reserve<ml::DrMdoSeamBaseChunkRenderListItem*>(RenderListSize);
	Builder.Reserve<ml::DrMdoSeamBaseChunkRenderListItem*>(RenderListSize);
	Builder.Reserve<ml::DrMdoSeamBaseChunkRenderListItem*>(RenderListSize);
	Builder.Reserve<uint32>(ml::DrMdoRenderPass_COUNT);
	Builder.Reserve<uint32>(ml::DrMdoRenderPass_COUNT);
	mm::Bitmap32::Reserve(Builder, MatWork->MaterialCount);
	mm::Bitmap32::Reserve(Builder, MatWork->MaterialCount);
	mm::Bitmap32::Reserve(Builder, MatWork->MaterialCount);
	mm::Bitmap32::Reserve(Builder, BinChunk->TextureCount);
	mm::Bitmap32::Reserve(Builder, BinChunk->TextureCount);

	if (BinClipGroupData)
	{
		mm::Bitmap32::Reserve(Builder, BinClipGroupData->GroupCount + 1);
	}

	mm::Bitmap32::Reserve(Builder, BinChunk->TextureCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()));

	RenderListBuffer = Builder.AddMany<ml::DrMdoSeamBaseChunkRenderListItem>(BinModelTree->ModelCount + MatWork->BinModelData->RenderListBufferSize);

	if (BinChunk->TextureListCount)
	{
		TextureLists = Builder.AddMany<ml::DrMdoSeamTextureList*>(BinChunk->TextureListCount);
	}
	else
	{
		TextureLists = nullptr;
	}

	ShadowCacheModelBitmaps = Builder.AddMany<mm::Bitmap32>(ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT);

	for (uint32 i = 0; i < (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT); ++i)
	{
		ShadowCacheModelBitmaps[i].Initialize(Builder, MatWork->ModelCount);
	}

	GeometryListReadBufferObjs = Builder.AddMany<ml::DrMdoSeamReadBuffer*>(PartCount);
	GeometryLists = Builder.AddMany<ml::DrMdoGeometryData*>(PartCount);

	AlphaTable = ml::DrMdoAlphaTableData::Create(Builder, BinPartData->PartCount);

	PartReadCombinedBitmap.Initialize(Builder, BinPartData->PartCount);
	PartReadBitmap.Initialize(Builder, PartCount);
	PartUseBitmap.Initialize(Builder, PartCount);
	PartReleaseBitmap.Initialize(Builder, PartCount);

	uint32 RenderDataOffset = Builder.GetSize();

	RenderListHeads = Builder.AddMany<ml::DrMdoSeamBaseChunkRenderListItem*>(RenderListSize);
	RenderListTails = Builder.AddMany<ml::DrMdoSeamBaseChunkRenderListItem*>(RenderListSize);
	DepthPrepassRenderListHeads = Builder.AddMany<ml::DrMdoSeamBaseChunkRenderListItem*>(RenderListSize);
	DepthPrepassRenderListTails = Builder.AddMany<ml::DrMdoSeamBaseChunkRenderListItem*>(RenderListSize);
	RenderListCount = Builder.AddMany<uint32>(ml::DrMdoRenderPass_COUNT);
	DepthPrepassRenderListCount = Builder.AddMany<uint32>(ml::DrMdoRenderPass_COUNT);
	MaterialReadMidResBitmap.Initialize(Builder, MatWork->MaterialCount);
	MaterialReadHighResBitmap.Initialize(Builder, MatWork->MaterialCount);
	MaterialRenderBitmap.Initialize(Builder, MatWork->MaterialCount);
	TextureReadMidResBitmap.Initialize(Builder, BinChunk->TextureCount);
	TextureReadHighResBitmap.Initialize(Builder, BinChunk->TextureCount);

	if (BinClipGroupData)
	{
		ClipGroupBitmap.Initialize(Builder, BinClipGroupData->GroupCount + 1);
	}

	RenderDataAddress = mm::Mem::Offset(WorkBuffer, RenderDataOffset);
	RenderDataSize = Builder.GetSize() - RenderDataOffset;

	TextureEnableBitmap.Initialize(Builder, BinChunk->TextureCount);

	if (not BinChunk->TextureListCount)
	{
		Flags.Set(ml::DrMdoSeamBaseChunkFlag_LowResTexturesSet);

		grlib::Texture* DummyTexture = ml::DrManager::Get().GetPixelManager().GetZeroTexture();

		for (uint32 i = 0; i < BinChunk->TextureCount; ++i)
		{
			MatWork->Textures[i] = DummyTexture;
		}
	}
}

void ml::DrMdoSeamBaseChunk::Finalize()
{
	if (GeometryLists)
	{
		for (uint32 i = 0; i < PartCount; ++i)
		{
			mm::Delete(ml::DrManager::Get().GetClassMem(), GeometryLists[i]);
		}

		GeometryLists = nullptr;
		GeometryListReadBufferObjs = nullptr;
	}

	mm::SafeDestruct(AlphaTable);

	PartReadCombinedBitmap.Finalize();
	PartReadBitmap.Finalize();
	PartUseBitmap.Finalize();
	PartReleaseBitmap.Finalize();
	PartCount = 0;

	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), MatWorkBuffer);
	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), WorkBuffer);

	BinChunk = nullptr;
	MatWork = nullptr;
}

bool ml::DrMdoSeamBaseChunk::Update(const ml::DrCalcViewManager& InViewManager, ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance)
{
	Flags.Clear(ml::DrMdoSeamBaseChunkFlag_Render);

	if (not MatWork)
	{
		ReleaseElapsed = 0.0f;
		ReleaseFrameCounter = 0;

		return false;
	}

	if (not Flags.Test(ml::DrMdoSeamBaseChunkFlag_ReadingGeometryLists) and bInUnload)
	{
		return true;
	}

	const ml::bin::DrMdoSeamBaseChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamBaseChunkResource>(BinResource);
	bool bRelease = not InReadManager.IsReadPosInBounds(BinChunkResource->BoundsMin, BinChunkResource->BoundsMax, InReleaseDistance);

	if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_Release) or bRelease)
	{
		if (ReleaseElapsed >= RELEASE_FRAME)
		{
			ReleaseFrameCounter++;
		}
		else
		{
			ReleaseElapsed += ml::DrManager::Get().GetSpeed();
		}

		if (ReleaseElapsed >= RELEASE_FRAME)
		{
			Flags.Set(ml::DrMdoSeamBaseChunkFlag_Release);
		}

		if (InViewManager.IsSceneReset())
		{
			FadeAlpha = 0.0f;
		}
		else
		{
			FadeAlpha = mm::Math::Max(FadeAlpha - (FADE_SPEED * ml::DrManager::Get().GetSpeed()), 0.0f);
		}

		if (ReleaseFrameCounter < RELEASE_FRAME_COUNT)
		{
			if (ReleaseElapsed >= RELEASE_FRAME)
			{
				Flags.Clear(ml::DrMdoSeamBaseChunkFlag_ReadingGeometryLists);
			}
		}
		else if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_ReadingGeometryLists))
		{
			Flags.Clear(ml::DrMdoSeamBaseChunkFlag_ReadingGeometryLists);
			ReleaseFrameCounter = RELEASE_FRAME_COUNT;
		}
		else
		{
			return true;
		}
	}
	else
	{
		Flags.Clear(ml::DrMdoSeamBaseChunkFlag_ReadingGeometryLists);
		ReleaseElapsed = 0.0f;
		ReleaseFrameCounter = 0;

		if (InViewManager.IsSceneReset())
		{
			FadeAlpha = 1.0f;
		}
		else
		{
			FadeAlpha = mm::Math::Min(FadeAlpha + (FADE_SPEED * ml::DrManager::Get().GetSpeed()), 1.0f);
		}
	}

	return false;
}

ml::DrMdoRenderFlags ml::DrMdoSeamBaseChunk::UpdateRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager, float InForceDepthPrepassDistance, uint16* InTextureListResourceTable, ml::DrMdoSeamTextureList* InTextureListResources, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources, bool bInHighResTextures, float InPartRadius, float InLodPartRadius)
{
	RenderListBufferIndex = 0;
	RenderFlags.Clear();

	mm::Mem::Zero(RenderDataAddress, RenderDataSize);

	if (not UpdateLowResTextures(InReadManager, InTextureListResourceTable, InTextureListResources))
	{
		return RenderFlags;
	}

	if (ReleaseElapsed >= RELEASE_FRAME)
	{
		return RenderFlags;
	}

	BeginUpdateParts(InReadMemManager);

	for (uint32 i = 0; i < InReadManager.GetReadPosCount(); ++i)
	{
		UpdateParts(InReadManager, InReadManager.GetReadPos(i), InPartRadius, InLodPartRadius);
	}

	EndUpdateParts();

	for (uint32 i = 0; i < InReadManager.GetReadPosCount(); ++i)
	{
		UpdateModelRead(InReadManager.GetReadPos(i), BinModelTreeNodes);
	}

	if (BinClipGroupData)
	{
		if (InClipManager.IsClipSeamBase())
		{
			ClipGroupBitmap.Set(0);

			for (uint32 i = 0; i < BinClipGroupData->GroupCount; ++i)
			{
				const ml::bin::DrMdoClipGroup* BinGroup = mm::Mem::Offset<ml::bin::DrMdoClipGroup>(BinClipGroupData, BinClipGroupData->GroupsOffset, i);

				for (uint32 j = 0; j < BinGroup->VolumeGroupCount; ++j)
				{
					uint16 VolumeGroupIndex = *mm::Mem::Offset<uint16>(BinClipGroupData, BinClipGroupData->VolumeGroupIndicesOffset, BinGroup->FirstVolumeGroupIndex + j);

					if (not InClipManager.GetVolumeGroupsBitmap().Test(VolumeGroupIndex))
					{
						ClipGroupBitmap.Set(i + 1);

						break;
					}
				}
			}
		}
	}

	const ml::bin::DrMdoSeamBaseChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamBaseChunkResource>(BinResource);

	if (not ml::DrManager::Get().IsPartIdHide(BinChunkResource->PartId))
	{
		if (InViewManager.GetFrustumClipper().ClipTestSphere(BinChunkResource->BoundsCenter, BinChunkResource->BoundsRadius))
		{
			UpdateModelRender(InViewManager, InClipManager, InForceDepthPrepassDistance, BinModelTreeNodes);
		}
	}

	UpdateTextures(InReadManager, InTextureResourceTable, InTextureResources, bInHighResTextures);

	AlphaTable->Update();

	return RenderFlags;
}

bool ml::DrMdoSeamBaseChunk::UpdateLowResTextures(ml::DrMdoSeamReadManager& InReadManager, const uint16* InTextureListResourceTable, ml::DrMdoSeamTextureList* InTextureListResources)
{
	bool bWaitingRead = false;

	for (uint32 i = 0; i < BinChunk->TextureListCount; ++i)
	{
		const ml::bin::DrMdoSeamTextureList* BinTextureList = mm::Mem::Offset<ml::bin::DrMdoSeamTextureList>(BinChunk, BinChunk->TextureListsOffset, i);
		uint16 TextureListIndex = InTextureListResourceTable[BinTextureList->TextureListResourceIndex];

		if (TextureListIndex > 0)
		{
			TextureLists[i] = &InTextureListResources[TextureListIndex - 1];
			TextureLists[i]->ResetReleaseElapsed();
		}
		else
		{
			InReadManager.RequestRead_TextureList(BinTextureList->TextureListResourceIndex);

			bWaitingRead = true;
		}
	}

	if (bWaitingRead)
	{
		return false;
	}

	if (not Flags.Test(ml::DrMdoSeamBaseChunkFlag_LowResTexturesSet))
	{
		Flags.Set(ml::DrMdoSeamBaseChunkFlag_LowResTexturesSet);

		grlib::Texture* DummyTexture = ml::DrManager::Get().GetPixelManager().GetZeroTexture();

		for (uint32 i = 0; i < BinChunk->TextureCount; ++i)
		{
			const ml::bin::DrMdoSeamTexture* BinTexture = mm::Mem::Offset<ml::bin::DrMdoSeamTexture>(BinChunk, BinChunk->TexturesOffset, i);

			if (BinTexture->Flags & ml::bin::DrMdoSeamTextureFlag_TextureList)
			{
				MatWork->Textures[i] = TextureLists[BinTexture->TextureListIndex]->GetTexture(BinTexture->TextureListTextureIndex);
			}
			else
			{
				MatWork->Textures[i] = DummyTexture;
			}
		}
	}

	return true;
}

void ml::DrMdoSeamBaseChunk::UpdateTextures(ml::DrMdoSeamReadManager& InReadManager, const uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources, bool bInHighResTextures)
{
	for (uint32 i = 0; i < MatWork->MaterialCount; ++i)
	{
		if (MaterialReadMidResBitmap.Test(i))
		{
			const ml::bin::DrMdoMaterial* BinMaterial = &MatWork->BinMaterials[i];
			bool bReadHighResTextures = bInHighResTextures and MaterialReadHighResBitmap.Test(i);

			for (uint32 j = 0; j < BinMaterial->TextureCount; ++j)
			{
				const ml::bin::DrMdoMaterialTexture* BinMaterialTexture = mm::Mem::Offset<ml::bin::DrMdoMaterialTexture>(MatWork->BinMaterialData, BinMaterial->TexturesOffset, j);

				TextureReadMidResBitmap.Set(BinMaterialTexture->TextureIndex);

				if (bReadHighResTextures)
				{
					TextureReadHighResBitmap.Set(BinMaterialTexture->TextureIndex);
				}
			}

			if ((BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Masked) or (BinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_MaskTexture))
			{
				const ml::bin::DrMdoMaterialTexture* BinMaterialTexture = mm::Mem::Offset<ml::bin::DrMdoMaterialTexture>(MatWork->BinMaterialData, MatWork->BinMaterialData->AlphaTestTexturesOffset, BinMaterial->MaskTextureIndex);

				TextureReadMidResBitmap.Set(BinMaterialTexture->TextureIndex);

				if (bReadHighResTextures)
				{
					TextureReadHighResBitmap.Set(BinMaterialTexture->TextureIndex);
				}
			}
		}
	}

	grlib::Texture* DummyTexture = ml::DrManager::Get().GetPixelManager().GetZeroTexture();

	for (uint32 i = 0; i < BinChunk->TextureCount; ++i)
	{
		const ml::bin::DrMdoSeamTexture* BinTexture = mm::Mem::Offset<ml::bin::DrMdoSeamTexture>(BinChunk, BinChunk->TexturesOffset, i);

		if (BinTexture->Flags & ml::bin::DrMdoSeamTextureFlag_Texture)
		{
			if (TextureReadMidResBitmap.Test(i))
			{
				uint16 TextureIndex = InTextureResourceTable[BinTexture->TextureResourceIndex];

				if (TextureIndex > 0)
				{
					ml::DrMdoSeamTexture* Texture = &InTextureResources[TextureIndex - 1];

					Texture->ResetMidResReleaseElapsed();

					if (not TextureEnableBitmap.Test(i))
					{
						TextureEnableBitmap.Set(i);
						MatWork->Textures[i] = Texture->GetTexture();
					}

					bool bTextureHighRes = Texture->IsHighRes();

					if (Texture->SupportsHighRes() and TextureReadHighResBitmap.Test(i))
					{
						if (bTextureHighRes)
						{
							Texture->ResetHighResReleaseElapsed();
						}
						else if (Texture->HasHighResData())
						{
							Texture->SetHighRes(true);
						}
						else
						{
							InReadManager.RequestRead_HighResTexture(BinTexture->TextureResourceIndex);
						}
					}
				}
				else
				{
					InReadManager.RequestRead_MidResTexture(BinTexture->TextureResourceIndex);

					if (TextureEnableBitmap.Test(i))
					{
						TextureEnableBitmap.Clear(i);

						if (BinTexture->Flags & ml::bin::DrMdoSeamTextureFlag_TextureList)
						{
							MatWork->Textures[i] = TextureLists[BinTexture->TextureListIndex]->GetTexture(BinTexture->TextureListTextureIndex);
						}
						else
						{
							MatWork->Textures[i] = DummyTexture;
						}
					}
				}
			}
			else
			{
				if (TextureEnableBitmap.Test(i))
				{
					TextureEnableBitmap.Clear(i);

					if (BinTexture->Flags & ml::bin::DrMdoSeamTextureFlag_TextureList)
					{
						MatWork->Textures[i] = TextureLists[BinTexture->TextureListIndex]->GetTexture(BinTexture->TextureListTextureIndex);
					}
					else
					{
						MatWork->Textures[i] = DummyTexture;
					}
				}
			}
		}
	}
}

void ml::DrMdoSeamBaseChunk::BeginUpdateParts(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	for (uint32 i = 0; i < PartCount; ++i)
	{
		if (PartReleaseBitmap.Test(i))
		{
			mm::SafeDelete(ml::DrManager::Get().GetClassMem(), GeometryLists[i]);

			if (GeometryListReadBufferObjs[i])
			{
				InReadMemManager.FreeBufferObj(GeometryListReadBufferObjs[i]);

				GeometryListReadBufferObjs[i] = nullptr;
			}

			PartReleaseBitmap.Clear(i);

			uint32 AlphaTableIndex;

			if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod))
			{
				if (i < BinPartData->PartCount)
				{
					if (PartReadBitmap.Test(BinPartData->PartCount + i))
					{
						continue;
					}

					AlphaTableIndex = i;
				}
				else
				{
					if (PartReadBitmap.Test(i - BinPartData->PartCount))
					{
						continue;
					}

					AlphaTableIndex = i - BinPartData->PartCount;
				}
			}
			else
			{
				AlphaTableIndex = i;
			}

			AlphaTable->SetAlpha(AlphaTableIndex, 0);
		}
		else if (PartReadBitmap.Test(i))
		{
			if (PartUseBitmap.Test(i))
			{
				uint32 AlphaTableIndex;

				if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod))
				{
					if (i < BinPartData->PartCount)
					{
						AlphaTableIndex = i;
					}
					else
					{
						if (PartReadBitmap.Test(i - BinPartData->PartCount))
						{
							continue;
						}

						AlphaTableIndex = i - BinPartData->PartCount;
					}
				}
				else
				{
					AlphaTableIndex = i;
				}

				float NewAlpha = AlphaTable->GetAlpha(AlphaTableIndex) + (FADE_SPEED * ml::DrManager::Get().GetSpeed());

				NewAlpha = mm::Math::Min(NewAlpha, FadeAlpha);

				AlphaTable->SetAlpha(AlphaTableIndex, NewAlpha);
			}
			else
			{
				uint32 AlphaTableIndex;

				if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod))
				{
					if (i < BinPartData->PartCount)
					{
						if (PartReadBitmap.Test(BinPartData->PartCount + i))
						{
							PartReadBitmap.Clear(i);
							PartReleaseBitmap.Set(i);

							continue;
						}

						AlphaTableIndex = i;
					}
					else
					{
						if (PartReadBitmap.Test(i - BinPartData->PartCount))
						{
							PartReadBitmap.Clear(i);
							PartReleaseBitmap.Set(i);

							continue;
						}

						AlphaTableIndex = i - BinPartData->PartCount;
					}
				}
				else
				{
					AlphaTableIndex = i;
				}

				float NewAlpha = AlphaTable->GetAlpha(AlphaTableIndex) - (FADE_SPEED * ml::DrManager::Get().GetSpeed());

				NewAlpha = mm::Math::Min(NewAlpha, FadeAlpha);

				if (NewAlpha >= 0.0f)
				{
					AlphaTable->SetAlpha(AlphaTableIndex, NewAlpha);
				}
				else
				{
					PartReadBitmap.Clear(i);
					PartReleaseBitmap.Set(i);
					AlphaTable->SetAlpha(AlphaTableIndex, 0);
				}
			}
		}
	}

	PartUseBitmap.Clear();
}

void ml::DrMdoSeamBaseChunk::UpdateParts(ml::DrMdoSeamReadManager& InReadManager, const mm::Vec3& InReadPos, float InPartRadius, float InLodPartRadius)
{
	if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod))
	{
		float LoadRadius = InPartRadius;
		float UnloadRadius = LoadRadius + 10;
		float LodLoadRadius = InLodPartRadius;
		float LodUnloadRadius = LodLoadRadius + 10;

		for (uint32 i = 0; i < BinPartData->PartCount; ++i)
		{
			const ml::bin::DrMdoSeamBasePart* BinPart = mm::Mem::Offset< ml::bin::DrMdoSeamBasePart>(BinPartData, BinPartData->PartsOffset, i);
			mm::Vec3 BoundsMin = BinPart->BoundsMin;
			mm::Vec3 BoundsMax = BinPart->BoundsMax;

			uint32 PartIndex = i;
			uint32 LodPartIndex = i + BinPartData->PartCount;

			if (PartReadBitmap.Test(PartIndex))
			{
				if (mm::Vec3::IsWithin(InReadPos, BoundsMin, BoundsMax, UnloadRadius))
				{
					PartUseBitmap.Set(PartIndex);
				}
				else if (PartReadBitmap.Test(LodPartIndex))
				{
					if (mm::Vec3::IsWithin(InReadPos, BoundsMin, BoundsMax, LodUnloadRadius))
					{
						PartUseBitmap.Set(LodPartIndex);
					}
				}
				else
				{
					if (mm::Vec3::IsWithin(InReadPos, BoundsMin, BoundsMax, LodLoadRadius))
					{
						if (not PartReleaseBitmap.Test(LodPartIndex))
						{
							InReadManager.RequestRead_BaseGeometryList(BinPart->LodGeometryListResourceIndex, this);
						}

						if (PartReadBitmap.Test(PartIndex))
						{
							PartUseBitmap.Set(PartIndex);
						}
					}
				}
			}
			else
			{
				if (mm::Vec3::IsWithin(InReadPos, BoundsMin, BoundsMax, LoadRadius))
				{
					if (not PartReleaseBitmap.Test(PartIndex))
					{
						InReadManager.RequestRead_BaseGeometryList(BinPart->GeometryListResourceIndex, this);
					}

					if (PartReadBitmap.Test(LodPartIndex))
					{
						PartUseBitmap.Set(LodPartIndex);
					}
				}
				else if (PartReadBitmap.Test(LodPartIndex))
				{
					if (mm::Vec3::IsWithin(InReadPos, BoundsMin, BoundsMax, LodUnloadRadius))
					{
						PartUseBitmap.Set(LodPartIndex);
					}
				}
				else
				{
					if (mm::Vec3::IsWithin(InReadPos, BoundsMin, BoundsMax, LodLoadRadius))
					{
						if (not PartReleaseBitmap.Test(LodPartIndex))
						{
							InReadManager.RequestRead_BaseGeometryList(BinPart->LodGeometryListResourceIndex, this);
						}

						if (PartReadBitmap.Test(PartIndex))
						{
							PartUseBitmap.Set(PartIndex);
						}
					}
				}
			}
		}
	}
	else
	{
		float LoadRadius = InLodPartRadius;
		float UnloadRadius = LoadRadius + 10;

		for (uint32 i = 0; i < BinPartData->PartCount; ++i)
		{
			const ml::bin::DrMdoSeamBasePart* BinPart = mm::Mem::Offset< ml::bin::DrMdoSeamBasePart>(BinPartData, BinPartData->PartsOffset, i);
			mm::Vec3 BoundsMin = BinPart->BoundsMin;
			mm::Vec3 BoundsMax = BinPart->BoundsMax;

			if (PartReadBitmap.Test(i))
			{
				if (mm::Vec3::IsWithin(InReadPos, BoundsMin, BoundsMax, UnloadRadius))
				{
					PartUseBitmap.Set(i);
				}
			}
			else
			{
				if (mm::Vec3::IsWithin(InReadPos, BoundsMin, BoundsMax, LoadRadius))
				{
					if (not PartReleaseBitmap.Test(i))
					{
						InReadManager.RequestRead_BaseGeometryList(BinPart->GeometryListResourceIndex, this);
					}
				}
			}
		}
	}
}

void ml::DrMdoSeamBaseChunk::EndUpdateParts()
{
	for (uint32 i = 0; i < BinPartData->PartCount; ++i)
	{
		if (PartReadBitmap.Test(i) or (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod) and PartReadBitmap.Test(i + BinPartData->PartCount)))
		{
			PartReadCombinedBitmap.Set(i);
		}
		else
		{
			PartReadCombinedBitmap.Clear(i);
		}
	}
}

void ml::DrMdoSeamBaseChunk::UpdateModelRead(const mm::Vec3& InReadPos, const ml::bin::DrMdoSeamBaseModelTreeNode* InBinModelTreeNode)
{
	float ModelReadDistance = 3000;
	float ReadDistanceSqr = mm::Vec3::DistanceSqr(InReadPos, InBinModelTreeNode->BoundsCenter);

	if (ReadDistanceSqr > mm::Math::Sqr(InBinModelTreeNode->BoundsRadius + ModelReadDistance))
	{
		return;
	}

	for (uint32 i = 0; i < InBinModelTreeNode->ModelCount; ++i)
	{
		const ml::bin::DrMdoSeamBaseModelTreeModel* BinTreeModel = &BinModelTreeModels[BinModelTreeModelIndices[InBinModelTreeNode->FirstModelIndex + i]];
		uint32 ModelIndex = BinTreeModel->ModelIndex;
		uint32 PartIndex = BinPartIndicesByModel[ModelIndex];
		uint32 AlphaTableIndex = PartIndex;

		if (not PartReadBitmap.Test(PartIndex))
		{
			if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod))
			{
				ModelIndex = BinTreeModel->LodModelIndex;
				PartIndex = BinPartIndicesByModel[ModelIndex];

				if (not PartReadBitmap.Test(PartIndex))
				{
					continue;
				}
			}
			else
			{
				continue;
			}
		}

		float Alpha = AlphaTable->GetAlpha(AlphaTableIndex);

		if (Alpha <= 0.0f)
		{
			continue;
		}

		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[ModelIndex];
		float ModelDistanceSqr = mm::Vec3::DistanceSqr(BinTreeModel->BoundsCenter, InReadPos);

		if (ModelDistanceSqr <= mm::Math::Sqr(BinTreeModel->BoundsRadius + 100))
		{
			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(MatWork->BinModelData, BinModel->MeshesOffset, j);

				MaterialReadMidResBitmap.Set(BinMesh->MaterialIndex);
				MaterialReadHighResBitmap.Set(BinMesh->MaterialIndex);
			}
		}
		else if (ModelDistanceSqr <= mm::Math::Sqr(BinTreeModel->BoundsRadius + ModelReadDistance))
		{
			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(MatWork->BinModelData, BinModel->MeshesOffset, j);

				MaterialReadMidResBitmap.Set(BinMesh->MaterialIndex);
			}
		}
	}

	for (uint32 i = 0; i < InBinModelTreeNode->ChildNodeCount; ++i)
	{
		const ml::bin::DrMdoSeamBaseModelTreeNode* BinChildNode = &BinModelTreeNodes[BinModelTreeNodeIndices[InBinModelTreeNode->FirstChildNodeIndex + i]];

		UpdateModelRead(InReadPos, BinChildNode);
	}
}

void ml::DrMdoSeamBaseChunk::UpdateModelRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, float InForceDepthPrepassDistance, const ml::bin::DrMdoSeamBaseModelTreeNode* InBinModelTreeNode)
{
	if (not InViewManager.GetFrustumClipper().ClipTestSphere(InBinModelTreeNode->BoundsCenter, InBinModelTreeNode->BoundsRadius))
	{
		return;
	}

	mm::Vec3 CameraPos = InViewManager.GetCameraPos();

	for (uint32 i = 0; i < InBinModelTreeNode->ModelCount; ++i)
	{
		const ml::bin::DrMdoSeamBaseModelTreeModel* BinTreeModel = &BinModelTreeModels[BinModelTreeModelIndices[InBinModelTreeNode->FirstModelIndex + i]];
		uint32 ModelIndex = BinTreeModel->ModelIndex;
		uint32 PartIndex = BinPartIndicesByModel[ModelIndex];
		uint32 AlphaTableIndex = PartIndex;

		if (not PartReadBitmap.Test(PartIndex))
		{
			if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod))
			{
				ModelIndex = BinTreeModel->LodModelIndex;
				PartIndex = BinPartIndicesByModel[ModelIndex];

				if (not PartReadBitmap.Test(PartIndex))
				{
					continue;
				}
			}
			else
			{
				continue;
			}
		}

		float Alpha = AlphaTable->GetAlpha(AlphaTableIndex);

		if (Alpha <= 0.0f)
		{
			continue;
		}

		if (not InViewManager.GetFrustumClipper().ClipTestBox(BinTreeModel->BoundsCenter, BinTreeModel->BoundsSize))
		{
			continue;
		}

		if (not InClipManager.ClipTestPlanes(BinTreeModel->BoundsCenter, BinTreeModel->BoundsRadius))
		{
			continue;
		}

		bool bFading;

		if (Alpha == 1)
		{
			bFading = false;
		}
		else if (InViewManager.IsSceneReset())
		{
			bFading = false;
			AlphaTable->SetAlpha(AlphaTableIndex, 1);
		}
		else
		{
			bFading = true;
		}

		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[ModelIndex];

		if (BinModel->Flags & ml::bin::DrMdoModelFlag_ClipGroup)
		{
			if (ClipGroupBitmap.Test(BinModel->ClipGroupIndex))
			{
				continue;
			}
		}

		Flags.Set(ml::DrMdoSeamBaseChunkFlag_Render);

		float CameraDistanceSqr = mm::Vec3::DistanceSqr(CameraPos, BinTreeModel->BoundsCenter);
		float ForcePrepassDistanceSqr = mm::Math::Sqr(BinTreeModel->BoundsRadius + InForceDepthPrepassDistance);
		bool bForceDepthPrepass = CameraDistanceSqr <= ForcePrepassDistanceSqr;

		for (uint32 j = 0; j < BinModel->MeshCount; ++j)
		{
			UpdateMeshRender(ModelIndex, j, PartIndex, bForceDepthPrepass, AlphaTableIndex, bFading);
		}
	}

	for (uint32 i = 0; i < InBinModelTreeNode->ChildNodeCount; ++i)
	{
		const ml::bin::DrMdoSeamBaseModelTreeNode* BinChildNode = &BinModelTreeNodes[BinModelTreeNodeIndices[InBinModelTreeNode->FirstChildNodeIndex + i]];

		UpdateModelRender(InViewManager, InClipManager, InForceDepthPrepassDistance, BinChildNode);
	}
}

void ml::DrMdoSeamBaseChunk::UpdateMeshRender(uint16 InModelIndex, uint32 InMeshIndex, uint32 InGeometryListIndex, bool bInForceDepthPrepass, uint32 InAlphaTableIndex, bool bInFading)
{
	const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[InModelIndex];
	const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(MatWork->BinModelData, BinModel->MeshesOffset, InMeshIndex);

	if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Opacity)
	{
		bool bDepthPrepass = false;

		if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Depth)
		{
			bDepthPrepass = bInForceDepthPrepass or bInFading or (BinMesh->Flags & ml::bin::DrMdoMeshFlag_DepthPrepass);
		}

		RenderFlags.Set(ml::DrMdoRenderFlag_Opacity);

		PushRenderList(ml::DrMdoRenderPass_Opacity, InModelIndex, InMeshIndex, InGeometryListIndex, BinMesh->MaterialIndex, InAlphaTableIndex, bDepthPrepass);

		if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);

			PushRenderList(ml::DrMdoRenderPass_Alpha, InModelIndex, InMeshIndex, InGeometryListIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
		}

		if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness)
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_Thickness);

			PushRenderList(ml::DrMdoRenderPass_Thickness, InModelIndex, InMeshIndex, InGeometryListIndex, BinMesh->MaterialIndex, InAlphaTableIndex, true);
		}
	}
	else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);

		PushRenderList(ml::DrMdoRenderPass_Alpha, InModelIndex, InMeshIndex, InGeometryListIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
	}
	else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_SpAlpha)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_SpAlpha);

		PushRenderList(ml::DrMdoRenderPass_SpAlpha, InModelIndex, InMeshIndex, InGeometryListIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
	}
	else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_GBufferLast)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_GBufferLast);

		PushRenderList(ml::DrMdoRenderPass_GBufferLast, InModelIndex, InMeshIndex, InGeometryListIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
	}

	if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_LightPrepass)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_LightPrepass);

		PushRenderList(ml::DrMdoRenderPass_LightPrepass, InModelIndex, InMeshIndex, InGeometryListIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
	}

	if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Refraction)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_Refraction);

		PushRenderList(ml::DrMdoRenderPass_Refraction, InModelIndex, InMeshIndex, InGeometryListIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
	}

	if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_FullscreenShadow)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_FullscreenShadow);
	}

	if (MatWork->BinMaterials[BinMesh->MaterialIndex].Flags & ml::bin::DrMdoMaterialFlag_Glass)
	{
		if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_SpAlpha)
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_SpGlass);
		}
		else
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_Glass);
		}
	}

	MaterialRenderBitmap.Set(BinMesh->MaterialIndex);
}

void ml::DrMdoSeamBaseChunk::RenderShadow(ml::DrPixelShadowObj* InShadowObj, ml::DrMdoCtlSeamBase* InSeam)
{
	if (not (BinChunk->Flags & ml::bin::DrMdoSeamBaseChunkFlag_NoShadow))
	{
		BeginRender();
		RenderShadow(InShadowObj, InSeam, BinModelTreeNodes);
		EndRender();
	}
}

void ml::DrMdoSeamBaseChunk::RenderShadow(ml::DrPixelShadowObj* InShadowObj, ml::DrMdoCtlSeamBase* InSeam, const ml::bin::DrMdoSeamBaseModelTreeNode* InBinModelTreeNode)
{
	if (not InShadowObj->ClipTest(InBinModelTreeNode->BoundsCenter, InBinModelTreeNode->BoundsRadius))
	{
		return;
	}

	for (uint32 i = 0; i < InBinModelTreeNode->ModelCount; ++i)
	{
		const ml::bin::DrMdoSeamBaseModelTreeModel* BinTreeModel = &BinModelTreeModels[BinModelTreeModelIndices[InBinModelTreeNode->FirstModelIndex + i]];
		uint32 ModelIndex = BinTreeModel->ModelIndex;
		uint32 PartIndex = BinPartIndicesByModel[ModelIndex];
		uint32 AlphaTableIndex = PartIndex;

		if (not PartReadBitmap.Test(PartIndex))
		{
			if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod))
			{
				ModelIndex = BinTreeModel->LodModelIndex;
				PartIndex = BinPartIndicesByModel[ModelIndex];

				if (not PartReadBitmap.Test(PartIndex))
				{
					continue;
				}
			}
			else
			{
				continue;
			}
		}

		if (AlphaTable->GetAlpha(AlphaTableIndex) <= 0.0f)
		{
			continue;
		}

		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[ModelIndex];

		if (not InShadowObj->ClipTest(BinTreeModel->BoundsCenter, BinTreeModel->BoundsRadius))
		{
			continue;
		}

		SetActiveGeometryList(PartIndex);
		InShadowObj->RenderBegin();
		InSeam->RenderModelShadow(BinModel);
		InSeam->RenderModelShadowAlphaTest(BinModel);
	}

	for (uint32 i = 0; i < InBinModelTreeNode->ChildNodeCount; ++i)
	{
		const ml::bin::DrMdoSeamBaseModelTreeNode* BinChildNode = &BinModelTreeNodes[BinModelTreeNodeIndices[InBinModelTreeNode->FirstChildNodeIndex + i]];

		RenderShadow(InShadowObj, InSeam, BinChildNode);
	}
}

bool ml::DrMdoSeamBaseChunk::RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj, ml::DrMdoCtlSeamBase* InSeam)
{
	if (ShadowCacheTileBitmap & InShadowCacheObj->GetIdFlag())
	{
		return true;
	}

	bool bAllRender = true;

	if (not (BinChunk->Flags & ml::bin::DrMdoSeamBaseChunkFlag_NoShadow))
	{
		BeginRender();
		bAllRender = RenderShadowCache(InShadowCacheObj, InSeam, BinModelTreeNodes);
		EndRender();
	}

	if (bAllRender)
	{
		ShadowCacheTileBitmap |= InShadowCacheObj->GetIdFlag();

		return true;
	}
	else
	{
		return false;
	}
}

bool ml::DrMdoSeamBaseChunk::RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj, ml::DrMdoCtlSeamBase* InSeam, const ml::bin::DrMdoSeamBaseModelTreeNode* InBinModelTreeNode)
{
	if (not InShadowCacheObj->ClipTest(InBinModelTreeNode->BoundsCenter, InBinModelTreeNode->BoundsRadius))
	{
		return true;
	}

	bool bAllRender = true;

	for (uint32 i = 0; i < InBinModelTreeNode->ModelCount; ++i)
	{
		const ml::bin::DrMdoSeamBaseModelTreeModel* BinTreeModel = &BinModelTreeModels[BinModelTreeModelIndices[InBinModelTreeNode->FirstModelIndex + i]];
		uint32 ModelIndex = BinTreeModel->ModelIndex;
		uint32 PartIndex = BinPartIndicesByModel[ModelIndex];

		if (ShadowCacheModelBitmaps[InShadowCacheObj->GetId()].Test(ModelIndex))
		{
			continue;
		}

		if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod))
		{
			uint32 LodModelIndex = BinTreeModel->LodModelIndex;
			uint32 LodPartIndex = BinPartIndicesByModel[LodModelIndex];

			if (PartReadBitmap.Test(LodPartIndex))
			{
				ModelIndex = LodModelIndex;
				PartIndex = LodPartIndex;
			}
		}

		if (not PartReadBitmap.Test(PartIndex))
		{
			bAllRender = false;

			continue;
		}

		ShadowCacheModelBitmaps[InShadowCacheObj->GetId()].Set(ModelIndex);

		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[ModelIndex];

		if (not InShadowCacheObj->ClipTest(BinTreeModel->BoundsCenter, BinTreeModel->BoundsRadius))
		{
			continue;
		}

		SetActiveGeometryList(PartIndex);
		InSeam->RenderModelShadow(BinModel);
	}

	for (uint32 i = 0; i < InBinModelTreeNode->ChildNodeCount; ++i)
	{
		const ml::bin::DrMdoSeamBaseModelTreeNode* BinChildNode = &BinModelTreeNodes[BinModelTreeNodeIndices[InBinModelTreeNode->FirstChildNodeIndex + i]];

		if (not RenderShadowCache(InShadowCacheObj, InSeam, BinChildNode))
		{
			bAllRender = false;
		}
	}

	return bAllRender;
}

void ml::DrMdoSeamBaseChunk::PushRenderList(ml::DrMdoRenderPass InPass, uint16 InModelIndex, uint16 InMeshIndex, uint16 InGeometryListIndex, uint16 InMaterialIndex, uint16 InAlphaTableIndex, bool bInDepthPrepass)
{
	ml::DrMdoSeamBaseChunkRenderListItem* Item = &RenderListBuffer[RenderListBufferIndex++];

	Item->ModelIndex = InModelIndex;
	Item->MeshIndex = InMeshIndex;
	Item->GeometryDataIndex = InGeometryListIndex;
	Item->AlphaTableIndex = InAlphaTableIndex;
	Item->NextItemIndexPlusOne = 0;

	uint32 ListOffset = InPass * MatWork->MaterialCount;
	uint32 TailIndex = ListOffset + InMaterialIndex;

	if (bInDepthPrepass)
	{
		if (ml::DrMdoSeamBaseChunkRenderListItem* TailItem = DepthPrepassRenderListTails[TailIndex])
		{
			TailItem->NextItemIndexPlusOne = RenderListBufferIndex;
		}
		else
		{
			DepthPrepassRenderListHeads[ListOffset + DepthPrepassRenderListCount[InPass]++] = Item;
		}

		DepthPrepassRenderListTails[TailIndex] = Item;
	}
	else
	{
		if (ml::DrMdoSeamBaseChunkRenderListItem* TailItem = RenderListTails[TailIndex])
		{
			TailItem->NextItemIndexPlusOne = RenderListBufferIndex;
		}
		else
		{
			RenderListHeads[ListOffset + RenderListCount[InPass]++] = Item;
		}

		RenderListTails[TailIndex] = Item;
	}
}

bool ml::DrMdoSeamBaseChunk::IterRenderList(const ml::DrMdoSeamBaseChunkRenderListItem*& InOutItem)
{
	if (not InOutItem->NextItemIndexPlusOne)
	{
		InOutItem = nullptr;

		return false;
	}

	InOutItem = &RenderListBuffer[InOutItem->NextItemIndexPlusOne - 1];

	return true;
}

const ml::DrMdoSeamBaseChunkRenderListItem* ml::DrMdoSeamBaseChunk::GetRenderListHead(ml::DrMdoRenderPass InPass, uint32 InListIndex, bool bInDepthPrepass)
{
	uint32 ListOffset = InPass * MatWork->MaterialCount;

	if (bInDepthPrepass)
	{
		return DepthPrepassRenderListHeads[ListOffset + InListIndex];
	}
	else
	{
		return RenderListHeads[ListOffset + InListIndex];
	}
}

uint32 ml::DrMdoSeamBaseChunk::GetRenderListCount(ml::DrMdoRenderPass InPass, bool bInDepthPrepass)
{
	if (bInDepthPrepass)
	{
		return DepthPrepassRenderListCount[InPass];
	}
	else
	{
		return RenderListCount[InPass];
	}
}

void ml::DrMdoSeamBaseChunk::BeginRender()
{
	ActiveGeometryListIndex = NO_INDEX;
	MatWork->GeometryData = nullptr;
}

void ml::DrMdoSeamBaseChunk::EndRender()
{
	MatWork->GeometryData = nullptr;
}

bool ml::DrMdoSeamBaseChunk::EndReadGeometryList(ml::DrMdoSeamReadMemManager& InReadMemManager, uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer)
{
	uint32 PartIndex = NO_INDEX;

	if (Flags.Test(ml::DrMdoSeamBaseChunkFlag_GeometryLod))
	{
		for (uint32 i = 0; i < BinPartData->PartCount; ++i)
		{
			const ml::bin::DrMdoSeamBasePart* BinPart = mm::Mem::Offset< ml::bin::DrMdoSeamBasePart>(BinPartData, BinPartData->PartsOffset, i);

			if (BinPart->GeometryListResourceIndex == InResourceIndex)
			{
				PartIndex = i;

				break;
			}
			else if (BinPart->LodGeometryListResourceIndex == InResourceIndex)
			{
				PartIndex = i + BinPartData->PartCount;

				break;
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < BinPartData->PartCount; ++i)
		{
			const ml::bin::DrMdoSeamBasePart* BinPart = mm::Mem::Offset< ml::bin::DrMdoSeamBasePart>(BinPartData, BinPartData->PartsOffset, i);

			if (BinPart->GeometryListResourceIndex == InResourceIndex)
			{
				PartIndex = i;

				break;
			}
		}
	}

	if (PartIndex == NO_INDEX)
	{
		return false;
	}

	if (GeometryListReadBufferObjs[PartIndex])
	{
		InReadMemManager.FreeBufferObj(GeometryListReadBufferObjs[PartIndex]);
	}

	mm::Delete(ml::DrManager::Get().GetClassMem(), GeometryLists[PartIndex]);

	PartReadBitmap.Set(PartIndex);
	PartUseBitmap.Set(PartIndex);

	GeometryListReadBufferObjs[PartIndex] = InReadBuffer;
	GeometryLists[PartIndex] = mm::New<ml::DrMdoGeometryData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), mm::Cast<ml::bin::DrMdoGeometryData>(InReadBuffer->Buffer));

	ShadowCacheTileBitmap = 0;

	return true;
}

void ml::DrMdoSeamBaseChunk::SetReadingGeometryLists()
{
	Flags.Set(ml::DrMdoSeamBaseChunkFlag_ReadingGeometryLists);
}

void ml::DrMdoSeamBaseChunk::SetActiveGeometryList(uint16 InIndex)
{
	if (mm::Mem::Update(ActiveGeometryListIndex, InIndex))
	{
		MatWork->GeometryData = GeometryLists[InIndex];
		MatWork->GeometryData->ClearBoundVertexData();
	}
}

void ml::DrMdoSeamBaseChunk::UpdateShadowCache(uint64 InDirtyTileBitmap)
{
	for (uint32 i = 0; i < (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT); ++i)
	{
		if (mm::Bit::Test(InDirtyTileBitmap, i))
		{
			ShadowCacheModelBitmaps[i].Clear();
		}
	}

	ShadowCacheTileBitmap &= ~InDirtyTileBitmap;
}

bool ml::DrMdoSeamBaseChunk::IsRender() const
{
	return Flags.Test(ml::DrMdoSeamBaseChunkFlag_Render);
}

ml::DrMdoCtlMatWork* ml::DrMdoSeamBaseChunk::GetMatWork()
{
	return MatWork;
}

const mm::Bitmap32& ml::DrMdoSeamBaseChunk::GetMaterialRenderBitmap() const
{
	return MaterialRenderBitmap;
}

const mm::Bitmap32& ml::DrMdoSeamBaseChunk::GetPartReadCombinedBitmap() const
{
	return PartReadCombinedBitmap;
}

ml::DrMdoAlphaTableData* ml::DrMdoSeamBaseChunk::GetAlphaTable()
{
	return AlphaTable;
}
