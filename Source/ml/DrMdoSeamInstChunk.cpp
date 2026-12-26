#include "DrMdoSeamInstChunk.h"

#include "DrCalcClipManager.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoCtlSeamInst.h"
#include "DrMdoEtcBufferManager.h"
#include "DrMdoManager.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoOccMatrixManager.h"
#include "DrMdoPointerAlphaManager.h"
#include "DrMdoPosBinary.h"
#include "DrMdoPosInstance.h"
#include "DrMdoPosInstanceAnim.h"
#include "DrMdoPosNodeAnim.h"
#include "DrMdoPosOcclusionData.h"
#include "DrMdoPosPart.h"
#include "DrMdoPosPartAnim.h"
#include "DrMdoSeamGeometryBinary.h"
#include "DrMdoSeamInstBinary.h"
#include "DrMdoSeamInstInstanceList.h"
#include "DrMdoSeamLodFadeInstanceManager.h"
#include "DrMdoSeamTexture.h"
#include "DrMdoSeamTextureBinary.h"
#include "DrMdoSeamTextureList.h"
#include "DrOccQueryManager.h"
#include "DrOccQueryObj.h"
#include "DrPixelManager.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPixelShadowCacheObj.h"
#include "DrPixelShadowObj.h"

#include "grlib/BufferWriter.h"
#include "grlib/InstanceBuffer2.h"

static constexpr float INSTANCE_FADE_SPEED = 15.0f / 255.0f;

ml::DrMdoSeamInstChunk::DrMdoSeamInstChunk(uint16 InIndex)
	: ml::DrMdoSeamResource(InIndex)
{
}

ml::DrMdoSeamInstChunk::~DrMdoSeamInstChunk()
{
	Finalize();
}

void ml::DrMdoSeamInstChunk::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	if (BinChunk)
	{
		for (uint32 i = 0; i < BinChunk->EtcInstanceListCount; ++i)
		{
			if (EtcInstanceListReadBitmap.Test(i))
			{
				InstanceListBuffer[i + 1].ReleaseReadBuffer(InReadMemManager);
				InstanceListBuffer[i + 1].Finalize();
			}
		}
	}

	Finalize();

	ml::DrMdoSeamResource::FinalizeResource(InReadMemManager);
}

void ml::DrMdoSeamInstChunk::Initialize(const ml::bin::DrMdoSeamInstChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, grlib::Buffer3* InModelUniformBlock, ml::DrMdoSeamLodFadeInstanceManager* InLodFadeInstanceManager, const ml::DrMdoPosPartData& InPartData)
{
	Flags.Clear();
	ReleaseElapsed = 0.0f;
	ReleaseFrameCounter = 0;
	InstanceListCount = 0;

	InMatWork->ModelUniformBlock = InModelUniformBlock;

	MatWork = InMatWork;
	MatWorkBuffer = InMatWorkBuffer;
	BinChunk = InBinChunk;
	BinInstanceList = mm::Mem::Offset<ml::bin::DrMdoSeamInstInstanceListData>(BinChunk, BinChunk->InstanceListOffset);
	BinModelGroups = mm::Mem::Offset<ml::bin::DrMdoPosModelGroup>(BinInstanceList, BinInstanceList->ModelGroupsOffset);
	BinModelLods = mm::Mem::Offset<ml::bin::DrMdoPosModelLod>(BinInstanceList, BinInstanceList->ModelLodsOffset);

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrMdoSeamInstInstanceList>(BinChunk->EtcInstanceListCount + 1);
	Builder.Reserve<ml::DrMdoSeamInstInstanceList*>(BinChunk->EtcInstanceListCount + 1);

	if (BinChunk->TextureListCount)
	{
		Builder.Reserve<ml::DrMdoSeamTextureList*>(BinChunk->TextureListCount);
	}

	ml::DrMdoPointerAlphaManager::Reserve(Builder, 15);

	for (int32 i = 0; i < ml::DrMdoSeamInstRenderListType_COUNT; ++i)
	{
		Builder.Reserve<ml::DrMdoPosInstance*>(MatWork->ModelCount);
		Builder.Reserve<ml::DrMdoPosInstance*>(MatWork->ModelCount);
	}

	Builder.Reserve<uint16>(MatWork->ModelCount);

	Builder.Reserve<ml::DrMdoSeamInstRenderListEntry>(MatWork->ModelCount);
	Builder.Reserve<ml::DrMdoSeamInstRenderListEntry*>(MatWork->ModelCount);

	mm::Bitmap32::Reserve(Builder, MatWork->ModelCount);
	mm::Bitmap32::Reserve(Builder, MatWork->ModelCount);
	mm::Bitmap32::Reserve(Builder, MatWork->ModelCount);
	mm::Bitmap32::Reserve(Builder, MatWork->MaterialCount);
	mm::Bitmap32::Reserve(Builder, MatWork->MaterialCount);
	mm::Bitmap32::Reserve(Builder, MatWork->MaterialCount);
	mm::Bitmap32::Reserve(Builder, BinChunk->TextureCount);
	mm::Bitmap32::Reserve(Builder, InBinChunk->GeometryListCount);

	mm::Bitmap32::Reserve(Builder, BinChunk->TextureCount);
	mm::Bitmap32::Reserve(Builder, BinChunk->EtcInstanceListCount);
	mm::Bitmap32::Reserve(Builder, BinChunk->EtcInstanceListCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()));

	InstanceListBuffer = Builder.AddMany<ml::DrMdoSeamInstInstanceList>(BinChunk->EtcInstanceListCount + 1);
	InstanceLists = Builder.AddMany<ml::DrMdoSeamInstInstanceList*>(BinChunk->EtcInstanceListCount + 1);

	if (BinChunk->TextureListCount)
	{
		TextureLists = Builder.AddMany<ml::DrMdoSeamTextureList*>(BinChunk->TextureListCount);
	}
	else
	{
		TextureLists = nullptr;
	}

	PointerAlphaManager = ml::DrMdoPointerAlphaManager::Create(Builder, 15);

	uint32 RenderDataOffset = Builder.GetSize();

	for (int32 i = 0; i < ml::DrMdoSeamInstRenderListType_COUNT; ++i)
	{
		InstanceRenderListHeads[i] = Builder.AddMany<ml::DrMdoPosInstance*>(MatWork->ModelCount);
		InstanceRenderListTails[i] = Builder.AddMany<ml::DrMdoPosInstance*>(MatWork->ModelCount);
	}

	RenderInstanceByModelCount = Builder.AddMany<uint16>(MatWork->ModelCount);

	RenderListEntries = Builder.AddMany<ml::DrMdoSeamInstRenderListEntry>(MatWork->ModelCount);
	NodeAnimRenderListEntries = Builder.AddMany<ml::DrMdoSeamInstRenderListEntry*>(MatWork->ModelCount);

	ModelRenderBitmap.Initialize(Builder, MatWork->ModelCount);
	ModelReadHighResBitmap.Initialize(Builder, MatWork->ModelCount);
	ModelReadyBitmap.Initialize(Builder, MatWork->ModelCount);
	MaterialRenderBitmap.Initialize(Builder, MatWork->MaterialCount);
	MaterialRenderHighResBitmap.Initialize(Builder, MatWork->MaterialCount);
	MaterialReadyBitmap.Initialize(Builder, MatWork->MaterialCount);
	TextureReadHighResBitmap.Initialize(Builder, BinChunk->TextureCount);
	GeometryListReadBitmap.Initialize(Builder, InBinChunk->GeometryListCount);

	RenderDataAddress = mm::Mem::Offset(WorkBuffer, RenderDataOffset);
	RenderDataSize = Builder.GetSize() - RenderDataOffset;

	TextureEnableBitmap.Initialize(Builder, BinChunk->TextureCount);
	EtcInstanceListReadBitmap.Initialize(Builder, BinChunk->EtcInstanceListCount);
	EtcInstanceListReleaseBitmap.Initialize(Builder, BinChunk->EtcInstanceListCount);

	InstanceLists[0] = &InstanceListBuffer[0];
	InstanceListCount = 1;

	InstanceLists[0]->InitializeBase(BinInstanceList, InPartData);

	if (not BinChunk->TextureListCount)
	{
		Flags.Set(ml::DrMdoSeamInstChunkFlag_LowResTexturesSet);

		grlib::Texture* DummyTexture = ml::DrManager::Get().GetPixelManager().GetZeroTexture();

		for (uint32 i = 0; i < BinChunk->TextureCount; ++i)
		{
			MatWork->Textures[i] = DummyTexture;
		}
	}

	LodFadeInstanceManager = InLodFadeInstanceManager;
}

void ml::DrMdoSeamInstChunk::Finalize()
{
	if (InstanceListBuffer and BinChunk)
	{
		for (uint32 i = 0; i < BinChunk->EtcInstanceListCount + 1; ++i)
		{
			InstanceListBuffer[i].Finalize();
		}

		InstanceListBuffer = nullptr;
	}

	InstanceListCount = 0;

	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), MatWorkBuffer);
	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), WorkBuffer);

	BinChunk = nullptr;
	MatWork = nullptr;
}

bool ml::DrMdoSeamInstChunk::Update(ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance)
{
	if (not MatWork)
	{
		ReleaseElapsed = 0.0f;
		ReleaseFrameCounter = 0;

		return false;
	}

	if (Flags.Test(ml::DrMdoSeamInstChunkFlag_Release) or ReleaseElapsed >= RELEASE_FRAME or bInUnload)
	{
		Flags.Set(ml::DrMdoSeamInstChunkFlag_Release);

		if (ReleaseElapsed < RELEASE_FRAME)
		{
			ReleaseElapsed += ml::DrManager::Get().GetSpeed();
		}
		else if (ReleaseFrameCounter < RELEASE_FRAME_COUNT)
		{
			ReleaseFrameCounter++;
		}

		if (Flags.Test(ml::DrMdoSeamInstChunkFlag_ReadingEtcInstanceLists))
		{
			Flags.Clear(ml::DrMdoSeamInstChunkFlag_ReadingEtcInstanceLists);
		}
		else if (Flags.Test(ml::DrMdoSeamInstChunkFlag_ReleaseInstanceLists))
		{
			return true;
		}
	}
	else
	{
		const ml::bin::DrMdoSeamInstChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamInstChunkResource>(BinResource);
		bool bRelease = not InReadManager.IsReadPosInBounds(BinChunkResource->BoundsMin, BinChunkResource->BoundsMax, BinChunkResource->ReadDistance + InReleaseDistance);

		if (bRelease)
		{
			ReleaseElapsed += ml::DrManager::Get().GetSpeed();
		}
		else
		{
			ReleaseElapsed = 0.0f;
		}
	}

	return false;
}

bool ml::DrMdoSeamInstChunk::UpdateRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager, const ml::DrMdoPosPartData& InPartData, float InDeltaTime, float InForceDepthPrepassDistance, grlib::InstanceBuffer2* InInstanceBuffer, uint16* InGeometryListResourceTable, ml::DrMdoSeamGeometryList* InGeometryListResources, uint16* InTextureListResourceTable, ml::DrMdoSeamTextureList* InTextureListResources, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources, bool bInHighResTextures)
{
	if (ReleaseFrameCounter >= RELEASE_FRAME_COUNT)
	{
		for (uint32 i = 0; i < InstanceListCount; ++i)
		{
			InstanceLists[i]->SetReleasing();
		}

		Flags.Set(ml::DrMdoSeamInstChunkFlag_ReleaseInstanceLists);
	}

	Flags.Clear(ml::DrMdoSeamInstChunkFlag_Render);
	Flags.Clear(ml::DrMdoSeamInstChunkFlag_RenderThickness);
	Flags.Clear(ml::DrMdoSeamInstChunkFlag_InstanceAnimShadow);

	RenderInstanceCount = 0;
	RenderListEntryCount = 0;
	NodeAnimRenderListEntryCount = 0;
	DepthPrepassInstanceCount = 0;
	OcclusionRenderListHead = nullptr;

	mm::Mem::Zero(RenderDataAddress, RenderDataSize);

	for (uint32 i = 0; i < BinChunk->GeometryListCount; ++i)
	{
		const ml::bin::DrMdoSeamGeometryList* BinGeometryList = mm::Mem::Offset<ml::bin::DrMdoSeamGeometryList>(BinChunk, BinChunk->GeometryListsOffset, i);

		if (BinGeometryList->GeometryListResourceIndex == NO_INDEX or InGeometryListResourceTable[BinGeometryList->GeometryListResourceIndex])
		{
			GeometryListReadBitmap.Set(i);
		}
	}

	bool bLowTexturesReady = UpdateLowResTextures(InReadManager, InTextureListResourceTable, InTextureListResources);
	bool bSkipRead = not bLowTexturesReady or ReleaseElapsed >= RELEASE_FRAME;

	UpdateEtcInstanceLists(InReadManager, InReadMemManager, bSkipRead);

	if (ReleaseElapsed >= RELEASE_FRAME)
	{
		return false;
	}

	for (uint32 i = 0; i < InstanceListCount; ++i)
	{
		InstanceLists[i]->Update();
	}

	PointerAlphaManager->Update(InDeltaTime);

	if (not bSkipRead)
	{
		const ml::bin::DrMdoSeamInstChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamInstChunkResource>(BinResource);

		if (not ml::DrManager::Get().IsPartIdHide(BinChunkResource->PartId))
		{
			Flags.Set(ml::DrMdoSeamInstChunkFlag_Render);

			UpdateInstanceRender(InViewManager, InClipManager, InPartData, InForceDepthPrepassDistance);
			UpdateRenderList(InViewManager, InInstanceBuffer, InPartData);
		}

		for (uint32 i = 0; i < InstanceListCount; ++i)
		{
			InstanceLists[i]->UpdateRead(InReadManager, InGeometryListResourceTable, InGeometryListResources, InTextureResourceTable, InTextureResources);
		}

		UpdateRenderRead(InReadManager, InTextureResourceTable, InTextureResources, bInHighResTextures);
	}

	for (uint32 i = 0; i < InstanceListCount; ++i)
	{
		uint32 FirstAnimatedInstancePartIndex = InstanceLists[i]->GetFirstAnimatedInstancePartIndex();

		for (uint32 j = 0; j < InstanceLists[i]->GetAnimatedInstanceCount(); ++j)
		{
			const ml::DrMdoPosPartAnim& Part = InPartData.GetAnimatedPart(FirstAnimatedInstancePartIndex + j);

			ml::DrMdoPosInstanceAnim* InstanceAnim = Part.GetInstanceAnim();

			if (not InstanceAnim)
			{
				continue;
			}

			if (InstanceAnim->IsShadowRender())
			{
				Flags.Set(ml::DrMdoSeamInstChunkFlag_InstanceAnimShadow);

				break;
			}
		}
	}

	return true;
}

ml::DrMdoRenderFlags ml::DrMdoSeamInstChunk::UpdateRenderFlags()
{
	ml::DrMdoRenderFlags RenderFlags;

	for (uint32 i = 0; i < RenderListEntryCount; ++i)
	{
		const ml::DrMdoSeamInstRenderListEntry& RenderListEntry = RenderListEntries[i];
		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[RenderListEntry.ModelIndex];

		for (uint32 j = 0; j < BinModel->MeshCount; ++j)
		{
			const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(MatWork->BinModelData, BinModel->MeshesOffset, j);
			bool bAlpha = false;

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Opacity)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_Opacity);

				if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness)
				{
					RenderFlags.Set(ml::DrMdoRenderFlag_Thickness);

					Flags.Set(ml::DrMdoSeamInstChunkFlag_RenderThickness);
				}

				if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
				{
					RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);
					bAlpha = true;
				}
			}
			else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);
				bAlpha = true;
			}
			else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_SpAlpha)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_SpAlpha);
				bAlpha = true;
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_GBufferLast)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_GBufferLast);
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Refraction)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_Refraction);
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_LightPrepass)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_LightPrepass);
			}

			if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Bloom)
			{
				if (bAlpha)
				{
					RenderFlags.Set(ml::DrMdoRenderFlag_AlphaBloom);
				}
				else
				{
					RenderFlags.Set(ml::DrMdoRenderFlag_Bloom);
				}
			}

			if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_FullscreenShadow)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_FullscreenShadow);
			}

			const ml::bin::DrMdoMaterial* BinMaterial = &MatWork->BinMaterials[BinMesh->MaterialIndex];

			if (BinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_Monitor)
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_Monitor);
			}

			if (BinMaterial->Flags & ml::bin::DrMdoMaterialFlag_Glass)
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
		}
	}

	return RenderFlags;
}

bool ml::DrMdoSeamInstChunk::UpdateLowResTextures(ml::DrMdoSeamReadManager& InReadManager, const uint16* InTextureListResourceTable, ml::DrMdoSeamTextureList* InTextureListResources)
{
	if (not BinChunk->TextureListCount)
	{
		return true;
	}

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

	if (not Flags.Test(ml::DrMdoSeamInstChunkFlag_LowResTexturesSet))
	{
		Flags.Set(ml::DrMdoSeamInstChunkFlag_LowResTexturesSet);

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

void ml::DrMdoSeamInstChunk::UpdateEtcInstanceLists(ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager, bool bInForceUnload)
{
	for (uint32 i = 0; i < BinChunk->EtcInstanceListCount; ++i)
	{
		const ml::bin::DrMdoSeamInstEtcInstanceList* BinEtcInstanceList = mm::Mem::Offset<ml::bin::DrMdoSeamInstEtcInstanceList>(BinChunk, BinChunk->EtcInstanceListsOffset, i);

		if (EtcInstanceListReleaseBitmap.Test(i))
		{
			EtcInstanceListReleaseBitmap.Clear(i);
			EtcInstanceListReadBitmap.Clear(i);

			InstanceListBuffer[i + 1].SetReleasing();
			InstanceListBuffer[i + 1].ReleaseReadBuffer(InReadMemManager);
			InstanceListBuffer[i + 1].Finalize();

			for (uint32 j = 1; j < InstanceListCount; ++j)
			{
				if (InstanceLists[j] == &InstanceListBuffer[i + 1])
				{
					for (uint32 k = j; k < InstanceListCount - 1; ++k)
					{
						InstanceLists[k] = InstanceLists[k + 1];
					}

					InstanceListCount--;

					break;
				}
			}
		}
		else if (EtcInstanceListReadBitmap.Test(i))
		{
			if (bInForceUnload or not InReadManager.IsReadPosInBounds(BinEtcInstanceList->BoundsMin, BinEtcInstanceList->BoundsMax))
			{
				EtcInstanceListReleaseBitmap.Set(i);
				InstanceListBuffer[i + 1].SetReleasing();
			}
		}
		else if (not bInForceUnload)
		{
			if (InReadManager.IsReadPosInBounds(BinEtcInstanceList->BoundsMin, BinEtcInstanceList->BoundsMax))
			{
				InReadManager.RequestRead_InstInstanceList(BinEtcInstanceList->ResourceIndex, this);
			}
		}
	}
}

void ml::DrMdoSeamInstChunk::UpdateInstanceRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, const ml::DrMdoPosPartData& InPartData, float InForceDepthPrepassDistance)
{
	for (uint32 i = 0; i < InstanceListCount; ++i)
	{
		ActiveInstanceList = InstanceLists[i];

		for (uint32 j = 0; j < ActiveInstanceList->GetRenderTreeRootNodeCount(); ++j)
		{
			TraverseTreeNode(j, InViewManager, InClipManager, InPartData, InForceDepthPrepassDistance);
		}
	}

	for (uint32 i = 0; i < InstanceListCount; ++i)
	{
		ActiveInstanceList = InstanceLists[i];

		uint32 FirstAnimatedInstancePartIndex = ActiveInstanceList->GetFirstAnimatedInstancePartIndex();

		for (uint32 j = 0; j < ActiveInstanceList->GetAnimatedInstanceCount(); ++j)
		{
			const ml::DrMdoPosPartAnim& Part = InPartData.GetAnimatedPart(FirstAnimatedInstancePartIndex + j);
			ml::DrMdoPosInstanceAnim* InstanceAnim = Part.GetInstanceAnim();

			if (not InstanceAnim)
			{
				continue;
			}

			if (not InstanceAnim->IsRender())
			{
				continue;
			}

			ml::DrMdoPosInstance* Instance = Part.GetAnimatedInstance();
			const ml::bin::DrMdoPosInstance* BinInstance = Instance->GetBinInstance();

			if (ml::DrManager::Get().IsPartIdHide(BinInstance->PartId))
			{
				continue;
			}

			float AlphaOverride = 0.0f;
			float PartAlpha = InPartData.GetPart(Instance->GetPartIndex()).GetAlpha();

			if (PartAlpha == 0.0f)
			{
				continue;
			}
			else if (PartAlpha < 1.0f)
			{
				AlphaOverride = PartAlpha;
			}

			RenderInstance(BinInstance, Instance, InViewManager, InClipManager, InForceDepthPrepassDistance, AlphaOverride);
		}
	}

	ActiveInstanceList = nullptr;
}

void ml::DrMdoSeamInstChunk::UpdateRenderList(const ml::DrCalcViewManager& InViewManager, grlib::InstanceBuffer2* InInstanceBuffer, const ml::DrMdoPosPartData& InPartData)
{
	ml::DrMdoEtcBufferManager& EtcBufferManager = ml::DrManager::Get().GetModelManager().GetEtcBufferManager();
	uint32 InstanceSize = ml::DrMdoCtlMat::GetInstanceSize();
	uint32 AnimNodeSize = ml::DrMdoCtlMat::GetAnimNodeSize();
	uint32 InstanceMoveSize = ml::DrMdoCtlMat::GetInstanceMoveSize();
	grlib::BufferWriter BufferWriter;

	uint32 InstanceDataOffset;
	void* InstanceData = InInstanceBuffer->BeginWrite(&InstanceDataOffset, 32);
	uint32 InstanceDataCursor = 0;

	for (uint32 i = 0; i < MatWork->ModelCount; ++i)
	{
		uint32 ModelInstanceCount = RenderInstanceByModelCount[i];

		if (not ModelInstanceCount)
		{
			continue;
		}

		const ml::bin::DrMdoSeamGeometryList* BinGeometryList = mm::Mem::Offset<ml::bin::DrMdoSeamGeometryList>(BinChunk, BinChunk->GeometryListsOffset, i);
		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[i];
		ml::DrMdoSeamInstRenderListEntry& RenderListEntry = RenderListEntries[RenderListEntryCount++];

		RenderListEntry.ModelIndex = i;
		RenderListEntry.GeometryListResourceIndex = BinGeometryList->GeometryListResourceIndex;
		RenderListEntry.InstanceBufferOffset = InstanceDataOffset + InstanceDataCursor;

		uint32 ForwardInstanceOffset = InstanceDataCursor;
		uint32 BackwardInstanceOffset = InstanceDataCursor + InstanceSize * ModelInstanceCount;

		if (BinModel->Flags & ml::bin::DrMdoModelFlag_NodeAnim)
		{
			for (int32 j = 0; j < ml::DrMdoSeamInstRenderListType_COUNT; ++j)
			{
				if (ml::DrMdoPosInstance* IterInstance = InstanceRenderListHeads[j][i])
				{
					do
					{
						const ml::bin::DrMdoPosInstance* BinInstance = IterInstance->GetBinInstance();
						mm::Mat44 WorldViewMatrix = mm::Mat44::Mul(BinInstance->Matrix, InViewManager.GetViewMatrix());
						float Alpha = IterInstance->GetAlpha();

						if (Alpha == 1.0f)
						{
							BufferWriter.SetBuffer(InstanceData, ForwardInstanceOffset);
							BufferWriter.Mat34Transpose(WorldViewMatrix);
							BufferWriter.Float(0.5f);
							ForwardInstanceOffset += InstanceSize;

							IterInstance->SetIsAlpha(false);
						}
						else
						{
							BackwardInstanceOffset -= InstanceSize;
							BufferWriter.SetBuffer(InstanceData, BackwardInstanceOffset);
							BufferWriter.Mat34Transpose(WorldViewMatrix);
							BufferWriter.Float(Alpha);

							IterInstance->SetIsAlpha(true);

							RenderListEntry.AlphaInstanceCount++;
						}

						RenderListEntry.InstanceCount++;

						IterInstance = IterInstance->GetRenderNextInstance();
					}
					while (IterInstance);
				}

				switch (j)
				{
					case ml::DrMdoSeamInstRenderListType_LodBlend:
						RenderListEntry.LodBlendInstanceCount = RenderListEntry.InstanceCount;
						break;
					case ml::DrMdoSeamInstRenderListType_Regular:
						RenderListEntry.NonDepthPrepassInstanceCount = RenderListEntry.InstanceCount - RenderListEntry.AlphaInstanceCount;
						break;
				}
			}

			uint32 NodeMatrixCount = MatWork->NodeAnimData->GetMatrixCount(BinModel->NodeAnimIndex);
			void* NodeData = nullptr;
			uint32 HeaderSize = 4 * sizeof(float);
			uint32 InstanceNodeSize = NodeMatrixCount * AnimNodeSize;
			uint32 InstanceNodesSize = InstanceNodeSize * RenderListEntry.InstanceCount;
			uint32 ForwardNodesOffset = HeaderSize;
			uint32 BackwardNodesOffset = ForwardNodesOffset + InstanceNodesSize;
			uint32 ForwardOldNodesOffset = BackwardNodesOffset;
			uint32 BackwardOldNodesOffset = ForwardOldNodesOffset + InstanceNodesSize;

			RenderListEntry.NodeAnimEtcBufferIndex = EtcBufferManager.AllocUniformBlock(HeaderSize + 2 * InstanceNodesSize, NodeData);
			BufferWriter.SetBuffer(NodeData);
			BufferWriter.Float(NodeMatrixCount);
			BufferWriter.Float(NodeMatrixCount * RenderListEntry.InstanceCount);

			for (int32 j = 0; j < ml::DrMdoSeamInstRenderListType_COUNT; ++j)
			{
				if (ml::DrMdoPosInstance* IterInstance = InstanceRenderListHeads[j][i])
				{
					do
					{
						void* MatrixBuffer;
						void* OldMatrixBuffer;

						if (IterInstance->GetAlpha() == 1.0f)
						{
							MatrixBuffer = mm::Mem::Offset(NodeData, ForwardNodesOffset);
							OldMatrixBuffer = mm::Mem::Offset(NodeData, ForwardOldNodesOffset);
							ForwardNodesOffset += InstanceNodeSize;
							ForwardOldNodesOffset += InstanceNodeSize;
						}
						else
						{
							BackwardNodesOffset -= InstanceNodeSize;
							BackwardOldNodesOffset -= InstanceNodeSize;
							MatrixBuffer = mm::Mem::Offset(NodeData, BackwardNodesOffset);
							OldMatrixBuffer = mm::Mem::Offset(NodeData, BackwardOldNodesOffset);
						}

						const ml::DrMdoPosPartAnim& Part = InPartData.GetAnimatedPart(IterInstance->GetPartIndex());

						MatWork->NodeAnimData->Eval(BinModel->NodeAnimIndex, Part.GetNodeAnimEvalTime(), MatrixBuffer);
						MatWork->NodeAnimData->Eval(BinModel->NodeAnimIndex, Part.GetPrevNodeAnimEvalTime(), OldMatrixBuffer);

						IterInstance = IterInstance->GetRenderNextInstance();
					}
					while (IterInstance);
				}
			}

			NodeAnimRenderListEntries[NodeAnimRenderListEntryCount++] = &RenderListEntry;
		}
		else if (BinModel->Flags & ml::bin::DrMdoModelFlag_ProximityFade)
		{
			float ProximityFadeDistanceSqr = mm::Math::Sqr(BinModel->ProximityFadeDistance);
			float ProximityFadeForceInDistanceSqr = mm::Math::Sqr(BinModel->ProximityFadeDistance * 1.3f);
			float ProximityFadeForceOutDistanceSqr = mm::Math::Sqr(BinModel->ProximityFadeDistance * 0.5f);

			for (int32 j = 0; j < ml::DrMdoSeamInstRenderListType_COUNT; ++j)
			{
				if (ml::DrMdoPosInstance* IterInstance = InstanceRenderListHeads[j][i])
				{
					do
					{
						const ml::bin::DrMdoPosInstance* BinInstance = IterInstance->GetBinInstance();

						mm::Mat44 WorldViewMatrix = mm::Mat44::Mul(BinInstance->Matrix, InViewManager.GetViewMatrix());
						mm::Vec3 CameraPos = InViewManager.GetCameraPos();
						float CameraDistanceHorSqr = mm::Vec3::DistanceSqrXZ(CameraPos, BinInstance->BoundsCenter);
						float CameraDistanceVert = mm::Math::Abs(CameraPos.Y - BinInstance->BoundsCenter.y);

						if (CameraDistanceHorSqr <= ProximityFadeForceInDistanceSqr and CameraDistanceVert < (BinInstance->BoundsRadius * 1.1f))
						{
							float Alpha;

							if (CameraDistanceHorSqr <= ProximityFadeDistanceSqr)
							{
								if (InViewManager.IsSceneReset())
								{
									Alpha = PointerAlphaManager->ResetAlpha(BinInstance, false);
								}
								else
								{
									Alpha = PointerAlphaManager->UpdateAlpha(BinInstance, false);
								}

								if (CameraDistanceHorSqr <= ProximityFadeForceOutDistanceSqr)
								{
									Alpha = 0.0f;
								}
							}
							else
							{
								if (InViewManager.IsSceneReset())
								{
									Alpha = PointerAlphaManager->ResetAlpha(BinInstance, true);
								}
								else
								{
									Alpha = PointerAlphaManager->UpdateAlpha(BinInstance, true);
								}
							}

							BackwardInstanceOffset -= InstanceSize;
							BufferWriter.SetBuffer(InstanceData, BackwardInstanceOffset);

							if (Alpha == 0.0f)
							{
								static mm::Mat44 OutOfViewMatrix = mm::Mat44::Translation(mm::Vec3(20000, 20000, -20000));

								BufferWriter.Mat34Transpose(OutOfViewMatrix);
							}
							else
							{
								BufferWriter.Mat34Transpose(WorldViewMatrix);
							}

							BufferWriter.Float(Alpha);

							IterInstance->SetIsAlpha(true);

							RenderListEntry.AlphaInstanceCount++;
						}
						else
						{
							float Alpha = IterInstance->GetAlpha();

							if (Alpha == 1.0f)
							{
								BufferWriter.SetBuffer(InstanceData, ForwardInstanceOffset);
								BufferWriter.Mat34Transpose(WorldViewMatrix);
								BufferWriter.Float(1.0f);
								ForwardInstanceOffset += InstanceSize;

								IterInstance->SetIsAlpha(false);
							}
							else
							{
								BackwardInstanceOffset -= InstanceSize;
								BufferWriter.SetBuffer(InstanceData, BackwardInstanceOffset);
								BufferWriter.Mat34Transpose(WorldViewMatrix);
								BufferWriter.Float(Alpha);

								IterInstance->SetIsAlpha(true);

								RenderListEntry.AlphaInstanceCount++;
							}
						}

						if (IterInstance->HasLodBlendInstance())
						{
							RenderListEntry.bMaskedLodBlend = true;
						}

						RenderListEntry.InstanceCount++;

						IterInstance = IterInstance->GetRenderNextInstance();
					}
					while (IterInstance);
				}

				switch (j)
				{
					case ml::DrMdoSeamInstRenderListType_LodBlend:
						RenderListEntry.LodBlendInstanceCount = RenderListEntry.InstanceCount;
						break;
					case ml::DrMdoSeamInstRenderListType_Regular:
						RenderListEntry.NonDepthPrepassInstanceCount = RenderListEntry.InstanceCount - RenderListEntry.AlphaInstanceCount;
						break;
				}
			}
		}
		else
		{
			for (int32 j = 0; j < ml::DrMdoSeamInstRenderListType_COUNT; ++j)
			{
				if (ml::DrMdoPosInstance* IterInstance = InstanceRenderListHeads[j][i])
				{
					do
					{
						const ml::bin::DrMdoPosInstance* BinInstance = IterInstance->GetBinInstance();
						mm::Mat44 WorldViewMatrix = mm::Mat44::Mul(BinInstance->Matrix, InViewManager.GetViewMatrix());
						float Alpha = IterInstance->GetAlpha();

						if (Alpha == 1.0f)
						{
							BufferWriter.SetBuffer(InstanceData, ForwardInstanceOffset);
							BufferWriter.Mat34Transpose(WorldViewMatrix);
							BufferWriter.Float(1.0f);
							ForwardInstanceOffset += InstanceSize;

							IterInstance->SetIsAlpha(false);
						}
						else
						{
							BackwardInstanceOffset -= InstanceSize;
							BufferWriter.SetBuffer(InstanceData, BackwardInstanceOffset);
							BufferWriter.Mat34Transpose(WorldViewMatrix);
							BufferWriter.Float(Alpha);

							IterInstance->SetIsAlpha(true);

							RenderListEntry.AlphaInstanceCount++;
						}

						if (IterInstance->HasLodBlendInstance())
						{
							RenderListEntry.bMaskedLodBlend = true;
						}

						RenderListEntry.InstanceCount++;

						IterInstance = IterInstance->GetRenderNextInstance();
					}
					while (IterInstance);
				}

				switch (j)
				{
					case ml::DrMdoSeamInstRenderListType_LodBlend:
						RenderListEntry.LodBlendInstanceCount = RenderListEntry.InstanceCount;
						break;
					case ml::DrMdoSeamInstRenderListType_Regular:
						RenderListEntry.NonDepthPrepassInstanceCount = RenderListEntry.InstanceCount - RenderListEntry.AlphaInstanceCount;
						break;
				}
			}
		}

		InstanceDataCursor += InstanceSize * ModelInstanceCount;

		DepthPrepassInstanceCount += RenderListEntry.InstanceCount - RenderListEntry.NonDepthPrepassInstanceCount;

		if (BinModel->Flags & ml::bin::DrMdoModelFlag_InstanceMove)
		{
			void* MoveData = nullptr;
			uint32 InstancesMoveSize = RenderListEntry.InstanceCount * InstanceMoveSize;
			uint32 ForwardMoveOffset = 0;
			uint32 BackwardMoveOffset = ForwardMoveOffset + InstancesMoveSize;

			RenderListEntry.InstanceMoveEtcBufferIndex = EtcBufferManager.AllocStorageBuffer(InstancesMoveSize, MoveData);

			for (int32 j = 0; j < ml::DrMdoSeamInstRenderListType_COUNT; ++j)
			{
				if (ml::DrMdoPosInstance* IterInstance = InstanceRenderListHeads[j][i])
				{
					do
					{
						const ml::bin::DrMdoPosInstance* BinInstance = IterInstance->GetBinInstance();

						if (IterInstance->IsAlpha())
						{
							BackwardMoveOffset -= InstanceMoveSize;
							BufferWriter.SetBuffer(MoveData, BackwardMoveOffset);
						}
						else
						{
							BufferWriter.SetBuffer(MoveData, ForwardMoveOffset);
							ForwardMoveOffset += InstanceMoveSize;
						}

						mm::Mat44 WorldMatrix;

						if (IterInstance->IsAnimated())
						{
							const ml::DrMdoPosPart& Part = InPartData.GetPart(IterInstance->GetPartIndex());

							Part.GetPrevMatrix(WorldMatrix);
						}
						else
						{
							WorldMatrix = BinInstance->Matrix;
						}

						mm::Mat44 WorldViewMatrix = mm::Mat44::Mul(WorldMatrix, InViewManager.GetPrevViewMatrix());

						BufferWriter.Mat44Transpose(WorldViewMatrix);

						IterInstance = IterInstance->GetRenderNextInstance();
					}
					while (IterInstance);
				}
			}
		}

		if (BinModel->OcclusionVolumeCount)
		{
			if (OcclusionRenderListHead)
			{
				OcclusionRenderListTail->NextOcclusionEntry = &RenderListEntry;
			}
			else
			{
				OcclusionRenderListHead = &RenderListEntry;
			}

			OcclusionRenderListTail = &RenderListEntry;

			RenderListEntry.NextOcclusionEntry = nullptr;
			RenderListEntry.OcclusionEtcBufferIndex = UpdateOcclusionBuffer(i, RenderListEntry.InstanceCount - RenderListEntry.LodBlendInstanceCount);
		}
	}

	InInstanceBuffer->EndWrite(InstanceDataCursor);
}

void ml::DrMdoSeamInstChunk::UpdateRenderRead(ml::DrMdoSeamReadManager& InReadManager, uint16* InTextureResourceTable, ml::DrMdoSeamTexture* InTextureResources, bool bInHighResTextures)
{
	for (uint32 i = 0; i < MatWork->ModelCount; ++i)
	{
		if (ModelRenderBitmap.Test(i))
		{
			bool bHighResTextures = bInHighResTextures and ModelReadHighResBitmap.Test(i);
			const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[i];

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(MatWork->BinModelData, BinModel->MeshesOffset, j);

				MaterialRenderBitmap.Set(BinMesh->MaterialIndex);

				if (bHighResTextures)
				{
					MaterialRenderHighResBitmap.Set(BinMesh->MaterialIndex);
				}
			}
		}
	}

	for (uint32 i = 0; i < MatWork->MaterialCount; ++i)
	{
		if (MaterialRenderBitmap.Test(i) and MaterialRenderHighResBitmap.Test(i))
		{
			const ml::bin::DrMdoMaterial* BinMaterial = &MatWork->BinMaterials[i];

			for (uint32 j = 0; j < BinMaterial->TextureCount; ++j)
			{
				const ml::bin::DrMdoMaterialTexture* BinMaterialTexture = mm::Mem::Offset<ml::bin::DrMdoMaterialTexture>(MatWork->BinMaterialData, BinMaterial->TexturesOffset, j);

				TextureReadHighResBitmap.Set(BinMaterialTexture->TextureIndex);
			}
		}
	}

	grlib::Texture* DummyTexture = ml::DrManager::Get().GetPixelManager().GetZeroTexture();

	for (uint32 i = 0; i < BinChunk->TextureCount; ++i)
	{
		const ml::bin::DrMdoSeamTexture* BinTexture = mm::Mem::Offset<ml::bin::DrMdoSeamTexture>(BinChunk, BinChunk->TexturesOffset, i);

		if (BinTexture->Flags & ml::bin::DrMdoSeamTextureFlag_Texture)
		{
			uint16 TextureIndex = InTextureResourceTable[BinTexture->TextureResourceIndex];

			if (TextureIndex > 0)
			{
				ml::DrMdoSeamTexture* Texture = &InTextureResources[TextureIndex - 1];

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

	for (uint32 i = 0; i < MatWork->MaterialCount; ++i)
	{
		const ml::bin::DrMdoMaterial* BinMaterial = &MatWork->BinMaterials[i];
		bool bTexturesLoaded = true;

		for (uint32 j = 0; j < BinMaterial->TextureCount; ++j)
		{
			const ml::bin::DrMdoMaterialTexture* BinMaterialTexture = mm::Mem::Offset<ml::bin::DrMdoMaterialTexture>(MatWork->BinMaterialData, BinMaterial->TexturesOffset, j);
			const ml::bin::DrMdoSeamTexture* BinTexture = mm::Mem::Offset<ml::bin::DrMdoSeamTexture>(BinChunk, BinChunk->TexturesOffset, BinMaterialTexture->TextureIndex);

			if ((BinTexture->Flags & ml::bin::DrMdoSeamTextureFlag_Texture) and not InTextureResourceTable[BinTexture->TextureResourceIndex])
			{
				bTexturesLoaded = false;

				break;
			}
		}

		if (bTexturesLoaded)
		{
			MaterialReadyBitmap.Set(i);
		}
	}

	for (uint32 i = 0; i < MatWork->ModelCount; ++i)
	{
		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[i];
		bool bTexturesLoaded = true;

		for (uint32 j = 0; j < BinModel->MeshCount; ++j)
		{
			const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(MatWork->BinModelData, BinModel->MeshesOffset, j);

			if (not MaterialReadyBitmap.Test(BinMesh->MaterialIndex))
			{
				bTexturesLoaded = false;

				break;
			}
		}

		if (bTexturesLoaded)
		{
			ModelReadyBitmap.Set(i);
		}
	}
}

void ml::DrMdoSeamInstChunk::TraverseTreeNode(uint16 InNodeIndex, const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, const ml::DrMdoPosPartData& InPartData, float InForceDepthPrepassDistance)
{
	const ml::bin::DrMdoPosRenderTreeNode* BinNode = ActiveInstanceList->GetBinRenderTreeNode(InNodeIndex);
	float CameraDistanceSqr = mm::Vec3::DistanceSqr(InViewManager.GetCameraPos(), BinNode->BoundsCenter);

	if (CameraDistanceSqr > BinNode->ViewDistanceSqr)
	{
		return;
	}

	if (not InViewManager.GetFrustumClipper().ClipTestSphere(BinNode->BoundsCenter, BinNode->BoundsRadius))
	{
		return;
	}

	for (uint32 i = 0; i < BinNode->ChildNodeCount; ++i)
	{
		uint16 ChildNodeIndex = ActiveInstanceList->GetRenderTreeNodeChildIndex(BinNode, i);

		TraverseTreeNode(ChildNodeIndex, InViewManager, InClipManager, InPartData, InForceDepthPrepassDistance);
	}

	if (BinNode->InstanceCount)
	{
		RenderTreeNode(BinNode, InViewManager, InClipManager, InPartData, InForceDepthPrepassDistance);
	}
}

void ml::DrMdoSeamInstChunk::RenderTreeNode(const ml::bin::DrMdoPosRenderTreeNode* InBinNode, const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, const ml::DrMdoPosPartData& InPartData, float InForceDepthPrepassDistance)
{
	for (uint32 i = 0; i < InBinNode->InstanceCount; ++i)
	{
		uint16 InstanceIndex = ActiveInstanceList->GetRenderTreeNodeInstanceIndex(InBinNode, i);
		const ml::bin::DrMdoPosInstance* BinInstance = ActiveInstanceList->GetBinInstance(InstanceIndex);

		if (not BinInstance->ClipGroup or not ActiveInstanceList->IsClipGroupActive(BinInstance->ClipGroup - 1))
		{
			ml::DrMdoPosInstance* Instance = ActiveInstanceList->GetInstance(InstanceIndex);

			if (not BinInstance->PartId)
			{
				RenderInstance(BinInstance, Instance, InViewManager, InClipManager, InForceDepthPrepassDistance, 0.0f);
			}
			else if (not ml::DrManager::Get().IsPartIdHide(BinInstance->PartId))
			{
				float AlphaOverride = 0.0f;

				if (InPartData.IsValid())
				{
					float PartAlpha = InPartData.GetPart(Instance->GetPartIndex()).GetAlpha();

					if (PartAlpha == 0.0f)
					{
						continue;
					}
					else if (PartAlpha < 1.0f)
					{
						AlphaOverride = PartAlpha;
					}
				}

				RenderInstance(BinInstance, Instance, InViewManager, InClipManager, InForceDepthPrepassDistance, AlphaOverride);
			}
		}
	}
}

void ml::DrMdoSeamInstChunk::RenderInstance(const ml::bin::DrMdoPosInstance* InBinInstance, ml::DrMdoPosInstance* InInstance, const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, float InForceDepthPrepassDistance, float InAlphaOverride)
{
	bool bAnyRendered = false;
	const ml::bin::DrMdoPosModelGroup* BinModelGroup = &BinModelGroups[InBinInstance->ModelGroupIndex];

	if (BinModelGroup->LodCount >= 1)
	{
		uint32 LastLodIndex = BinModelGroup->LodCount - 1;
		mm::Vec3 InstancePos = mm::Mat44::GetTranslation(InBinInstance->Matrix);
		float CameraDistanceSqr = mm::Vec3::DistanceSqr(InViewManager.GetCameraPos(), InstancePos);

		for (uint32 i = 0; i < BinModelGroup->LodCount; ++i)
		{
			const ml::bin::DrMdoPosModelLod* BinModelLod = &BinModelLods[BinModelGroup->FirstLodIndex + i];
			uint32 LodIndex = i;
			uint32 ModelIndex = BinModelLod->ModelIndex;
			float LodViewDistance = BinModelLod->ViewDistance;

			if (CameraDistanceSqr > mm::Math::Sqr(LodViewDistance))
			{
				continue;
			}

			bAnyRendered = true;

			if (not GeometryListReadBitmap.Test(ModelIndex))
			{
				continue;
			}

			float FadeOutDistanceSqr = mm::Math::Sqr(LodViewDistance - mm::Math::Min(LodViewDistance - (LodViewDistance * 0.8771f), 60.0f));

			if (InViewManager.GetFrustumClipper().ClipTestSphere(InBinInstance->BoundsCenter, InBinInstance->BoundsRadius) and InClipManager.ClipTestPlanes(InBinInstance->BoundsCenter, InBinInstance->BoundsRadius))
			{
				ModelRenderBitmap.Set(ModelIndex);

				if (i == 0)
				{
					ModelReadHighResBitmap.Set(ModelIndex);
				}

				bool bOpaque = true;

				if (i == LastLodIndex and InAlphaOverride == 0.0f and (not InInstance->IsLodBlend() or InViewManager.IsSceneReset()))
				{
					if (CameraDistanceSqr > FadeOutDistanceSqr)
					{
						InInstance->DecreaseAlpha(INSTANCE_FADE_SPEED * ml::DrManager::Get().GetSpeed());

						if (InInstance->GetAlpha() == 0.0f or InViewManager.IsSceneReset())
						{
							InInstance->SetIsLodBlend(false);
							InInstance->SetIsRender(false);

							break;
						}

						bOpaque = false;
					}
					else if (InViewManager.IsSceneReset())
					{
						InInstance->SetIsLodBlend(false);
						InInstance->SetIsRender(false);

						bOpaque = true;
					}
					else
					{
						InInstance->IncreaseAlpha(INSTANCE_FADE_SPEED * ml::DrManager::Get().GetSpeed());

						bOpaque = InInstance->GetAlpha() == 1.0f;
					}
				}

				if (InAlphaOverride > 0.0f or not InInstance->IsRender() or InViewManager.IsSceneReset())
				{
					InInstance->SetLodIndex(LodIndex);
					InInstance->SetIsLodBlend(false);
				}
				else if (not InInstance->IsLodBlend() and InInstance->GetLodIndex() != LodIndex)
				{
					InInstance->SetAlpha(0.0f);
					InInstance->SetIsLodBlend(true);
				}

				if (not InInstance->IsLodBlend())
				{
					InInstance->SetModelIndex(ModelIndex);
					InInstance->SetLodIndex(LodIndex);

					if (bOpaque)
					{
						InInstance->SetAlpha(1.0f);
					}

					InInstance->SetHasLodBlendInstance(false);
				}
				else
				{
					InInstance->SetModelIndex(ModelIndex);

					if (InViewManager.IsSceneReset())
					{
						InInstance->SetAlpha(1.0f);
					}
					else
					{
						InInstance->IncreaseAlpha(INSTANCE_FADE_SPEED * ml::DrManager::Get().GetSpeed());
					}

					if (InInstance->GetAlpha() != 1.0f)
					{
						uint32 BlendLodIndex = InInstance->GetLodIndex();

						if (BlendLodIndex != NO_INDEX)
						{
							const ml::bin::DrMdoPosModelLod* BinBlendLod = &BinModelLods[BinModelGroup->FirstLodIndex + BlendLodIndex];
							uint32 BlendModelIndex = BinBlendLod->ModelIndex;

							if (not GeometryListReadBitmap.Test(BlendModelIndex))
							{
								InInstance->SetLodIndex(LodIndex);
								InInstance->SetAlpha(1.0f);
								InInstance->SetIsLodBlend(false);
								InInstance->SetHasLodBlendInstance(false);

								bOpaque = true;
							}
							else if (ml::DrMdoPosInstance* BlendInstance = LodFadeInstanceManager->GetInstance())
							{
								InInstance->SetHasLodBlendInstance(true);

								ModelRenderBitmap.Set(BlendModelIndex);

								BlendInstance->SetBinInstance(InBinInstance);
								BlendInstance->SetModelIndex(BlendModelIndex);
								BlendInstance->SetLodIndex(BlendLodIndex);
								BlendInstance->SetPartIndex(InInstance->GetPartIndex());
								BlendInstance->SetAlpha(InInstance->GetAlpha());
								BlendInstance->SetIsRender(true);

								PushRenderListInstance(ml::DrMdoSeamInstRenderListType_LodBlend, BlendModelIndex, BlendInstance);

								bOpaque = false;
							}
							else
							{
								InInstance->SetLodIndex(LodIndex);
								InInstance->SetAlpha(1.0f);
								InInstance->SetIsLodBlend(false);
								InInstance->SetHasLodBlendInstance(false);

								bOpaque = true;
							}
						}
						else
						{
							InInstance->SetHasLodBlendInstance(false);

							bOpaque = false;
						}
					}
					else
					{
						InInstance->SetLodIndex(LodIndex);
						InInstance->SetIsLodBlend(false);
						InInstance->SetHasLodBlendInstance(false);
					}
				}

				ml::DrMdoSeamInstRenderListType RenderListType;

				if (InAlphaOverride > 0.0f)
				{
					RenderListType = ml::DrMdoSeamInstRenderListType_ForceDepthPrepass;

					InInstance->SetAlpha(InAlphaOverride);
				}
				else
				{
					RenderListType = ml::DrMdoSeamInstRenderListType_Regular;

					if (bOpaque and CameraDistanceSqr <= mm::Math::Sqr(InBinInstance->BoundsRadius + InForceDepthPrepassDistance))
					{
						RenderListType = ml::DrMdoSeamInstRenderListType_ForceDepthPrepass;
					}
				}

				InInstance->SetIsRender(true);

				PushRenderListInstance(RenderListType, ModelIndex, InInstance);

				break;
			}
			else
			{
				InInstance->SetLodIndex(LodIndex);

				if (InAlphaOverride > 0.0f or LodIndex != LastLodIndex or CameraDistanceSqr <= FadeOutDistanceSqr)
				{
					InInstance->SetAlpha(1.0f);
				}
				else
				{
					InInstance->SetAlpha(0.0f);
				}

				InInstance->SetIsLodBlend(false);
				InInstance->SetIsRender(false);

				break;
			}
		}
	}

	if (not bAnyRendered)
	{
		InInstance->SetLodIndex(NO_INDEX);
		InInstance->SetAlpha(0.0f);
		InInstance->SetIsLodBlend(false);
		InInstance->SetIsRender(false);
	}
}

void ml::DrMdoSeamInstChunk::RenderShadow(ml::DrPixelShadowObj* InShadowObj, ml::DrMdoCtlSeamInst* InSeam)
{
	const ml::bin::DrMdoSeamInstChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamInstChunkResource>(BinResource);

	if (BinChunkResource->Flags & ml::bin::DrMdoSeamInstChunkResourceFlag_NoShadow)
	{
		return;
	}

	if (not (BinChunk->Flags & ml::bin::DrMdoSeamInstChunkFlag_NoShadow))
	{
		const ml::DrCalcViewManager& ViewManager = ml::DrManager::Get().GetCalcManager().GetViewManager();

		for (uint32 i = 0; i < InstanceListCount; ++i)
		{
			ActiveInstanceList = InstanceLists[i];

			for (uint32 j = 0; j < ActiveInstanceList->GetRenderTreeRootNodeCount(); ++j)
			{
				RenderShadow(InShadowObj, InSeam, ActiveInstanceList->GetBinRenderTreeNode(j), ViewManager);
			}
		}

		ActiveInstanceList = nullptr;
	}
}

void ml::DrMdoSeamInstChunk::RenderShadow(ml::DrPixelShadowObj* InShadowObj, ml::DrMdoCtlSeamInst* InSeam, const ml::bin::DrMdoPosRenderTreeNode* InBinTreeNode, const ml::DrCalcViewManager& InViewManager)
{
	if (not InShadowObj->ClipTest(InBinTreeNode->BoundsCenter, InBinTreeNode->BoundsRadius))
	{
		return;
	}

	for (uint32 i = 0; i < InBinTreeNode->ChildNodeCount; ++i)
	{
		uint16 ChildNodeIndex = ActiveInstanceList->GetRenderTreeNodeChildIndex(InBinTreeNode, i);

		RenderShadow(InShadowObj, InSeam, ActiveInstanceList->GetBinRenderTreeNode(ChildNodeIndex), InViewManager);
	}

	for (uint32 i = 0; i < InBinTreeNode->InstanceCount; ++i)
	{
		uint16 InstanceIndex = ActiveInstanceList->GetRenderTreeNodeInstanceIndex(InBinTreeNode, i);
		const ml::bin::DrMdoPosInstance* BinInstance = ActiveInstanceList->GetBinInstance(InstanceIndex);

		if (ml::DrManager::Get().IsPartIdHide(BinInstance->PartId))
		{
			continue;
		}

		float CameraDistanceSqr = mm::Vec3::DistanceSqr(InViewManager.GetCameraPos(), BinInstance->ShadowLodPos);

		const ml::bin::DrMdoPosModelGroup* BinModelGroup = &BinModelGroups[BinInstance->ModelGroupIndex];

		for (uint32 j = 0; j < BinModelGroup->LodCount; ++j)
		{
			const ml::bin::DrMdoPosModelLod* BinModelLod = &BinModelLods[BinModelGroup->FirstLodIndex + j];

			if (not GeometryListReadBitmap.Test(BinModelLod->ModelIndex))
			{
				continue;
			}

			if (not ModelReadyBitmap.Test(BinModelLod->ModelIndex))
			{
				continue;
			}

			if (CameraDistanceSqr > mm::Math::Sqr(BinModelLod->ViewDistance))
			{
				continue;
			}

			if (not InShadowObj->ClipTest(BinInstance->BoundsCenter, BinInstance->BoundsRadius))
			{
				continue;
			};

			const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[BinModelLod->ModelIndex];
			const ml::bin::DrMdoSeamGeometryList* BinGeometryList = mm::Mem::Offset<ml::bin::DrMdoSeamGeometryList>(BinChunk, BinChunk->GeometryListsOffset, BinModelLod->ModelIndex);

			mm::Mat44 WorldViewProjMatrix = mm::Mat44::Mul(BinInstance->Matrix, InShadowObj->GetViewProjMatrix());

			InShadowObj->RenderBegin();
			InSeam->RenderInstModelShadowCache(BinModel, WorldViewProjMatrix, BinGeometryList->GeometryListResourceIndex);

			break;
		}
	}
}

bool ml::DrMdoSeamInstChunk::RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj, ml::DrMdoCtlSeamInst* InSeam)
{
	const ml::bin::DrMdoSeamInstChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamInstChunkResource>(BinResource);

	if (BinChunkResource->Flags & ml::bin::DrMdoSeamInstChunkResourceFlag_NoShadow)
	{
		return true;
	}

	if (ShadowCacheTileBitmap & InShadowCacheObj->GetIdFlag())
	{
		return true;
	}

	bool bAllRender = true;

	if (not (BinChunk->Flags & ml::bin::DrMdoSeamInstChunkFlag_NoShadow))
	{
		static constexpr float ShadowCacheTableMinSizes[] = { 0.0f, 2.0f, 15.0f, 5.0f };

		uint32 TableIndex = InShadowCacheObj->GetTableIndex();
		float MinSize = ShadowCacheTableMinSizes[TableIndex];

		if (TableIndex != 0 and InShadowCacheObj->IsBigMode())
		{
			bAllRender = false;
			MinSize = 15.0f;
		}

		for (uint32 i = 0; i < InstanceListCount; ++i)
		{
			ActiveInstanceList = InstanceLists[i];

			for (uint32 j = 0; j < ActiveInstanceList->GetRenderTreeRootNodeCount(); ++j)
			{
				if (not RenderShadowCache(InShadowCacheObj, InSeam, ActiveInstanceList->GetBinRenderTreeNode(j), MinSize))
				{
					bAllRender = false;
				}
			}
		}

		ActiveInstanceList = nullptr;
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

bool ml::DrMdoSeamInstChunk::RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj, ml::DrMdoCtlSeamInst* InSeam, const ml::bin::DrMdoPosRenderTreeNode* InBinTreeNode, float InMinSize)
{
	if (not InShadowCacheObj->ClipTest(InBinTreeNode->BoundsCenter, InBinTreeNode->BoundsRadius))
	{
		return true;
	}

	bool bAllRender = true;

	for (uint32 i = 0; i < InBinTreeNode->ChildNodeCount; ++i)
	{
		uint16 ChildNodeIndex = ActiveInstanceList->GetRenderTreeNodeChildIndex(InBinTreeNode, i);

		if (not RenderShadowCache(InShadowCacheObj, InSeam, ActiveInstanceList->GetBinRenderTreeNode(ChildNodeIndex), InMinSize))
		{
			bAllRender = false;
		}
	}

	for (uint32 i = 0; i < InBinTreeNode->InstanceCount; ++i)
	{
		uint16 InstanceIndex = ActiveInstanceList->GetRenderTreeNodeInstanceIndex(InBinTreeNode, i);
		const ml::bin::DrMdoPosInstance* BinInstance = ActiveInstanceList->GetBinInstance(InstanceIndex);

		if (ActiveInstanceList->GetShadowCacheInstanceBitmap(InShadowCacheObj->GetId()).Test(InstanceIndex))
		{
			continue;
		}

		if (ml::DrManager::Get().IsPartIdHide(BinInstance->PartId))
		{
			continue;
		}

		if (BinInstance->BoundsRadius <= InMinSize)
		{
			continue;
		}

		const ml::bin::DrMdoPosModelGroup* BinModelGroup = &BinModelGroups[BinInstance->ModelGroupIndex];

		uint32 LodIndex = 0;

		if (BinModelGroup->LodCount > 1)
		{
			switch (InShadowCacheObj->GetTableIndex())
			{
				case 2:
					LodIndex = BinModelGroup->LodCount - 1;
					break;
				case 3:
					LodIndex = 1;
					break;
			}
		}

		const ml::bin::DrMdoPosModelLod* BinModelLod = &BinModelLods[BinModelGroup->FirstLodIndex + LodIndex];

		if (not GeometryListReadBitmap.Test(BinModelLod->ModelIndex))
		{
			bAllRender = false;

			continue;
		}

		if (not ModelReadyBitmap.Test(BinModelLod->ModelIndex))
		{
			bAllRender = false;

			continue;
		}

		if (not InShadowCacheObj->ClipTest(BinInstance->BoundsCenter, BinInstance->BoundsRadius))
		{
			continue;
		};

		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[BinModelLod->ModelIndex];
		const ml::bin::DrMdoSeamGeometryList* BinGeometryList = mm::Mem::Offset<ml::bin::DrMdoSeamGeometryList>(BinChunk, BinChunk->GeometryListsOffset, BinModelLod->ModelIndex);

		mm::Mat44 WorldViewProjMatrix = mm::Mat44::Mul(BinInstance->Matrix, InShadowCacheObj->GetViewProjMatrix());

		InSeam->RenderInstModelShadowCache(BinModel, WorldViewProjMatrix, BinGeometryList->GeometryListResourceIndex);

		ActiveInstanceList->GetShadowCacheInstanceBitmap(InShadowCacheObj->GetId()).Set(InstanceIndex);
	}

	return bAllRender;
}

void ml::DrMdoSeamInstChunk::RenderShadowCacheAdd(uint32 InTableIndex, ml::DrMdoCtlSeamInst* InSeam, const ml::DrMdoPosPartData& InPartData)
{
	const ml::DrCalcViewManager& ViewManager = ml::DrManager::Get().GetCalcManager().GetViewManager();
	ml::DrPixelShadowCacheManager& ShadowCacheManager = ml::DrManager::Get().GetPixelManager().GetShadowCacheManager();
	grlib::Buffer2* InTableUniformBlock = ShadowCacheManager.GetUniformBlock(InTableIndex);

	for (uint32 i = 0; i < NodeAnimRenderListEntryCount; ++i)
	{
		const ml::DrMdoSeamInstRenderListEntry& Entry = *NodeAnimRenderListEntries[i];
		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[Entry.ModelIndex];

		if (not (BinModel->Flags & ml::bin::DrMdoModelFlag_NodeAnim))
		{
			continue;
		}

		MatWork->NodeAnimData->SetEtcBufferIndex(Entry.NodeAnimEtcBufferIndex);

		InSeam->RenderInstModelShadowCacheNodeAnim(BinModel, Entry.GeometryListResourceIndex, Entry.InstanceBufferOffset, Entry.InstanceCount, InTableUniformBlock);
	}

	for (uint32 i = 0; i < InstanceListCount; ++i)
	{
		ActiveInstanceList = InstanceLists[i];

		for (uint32 j = 0; j < ActiveInstanceList->GetAnimatedInstanceCount(); ++j)
		{
			const ml::DrMdoPosPartAnim& Part = InPartData.GetAnimatedPart(ActiveInstanceList->GetFirstAnimatedInstancePartIndex() + j);

			ml::DrMdoPosInstanceAnim* InstanceAnim = Part.GetInstanceAnim();

			if (not InstanceAnim)
			{
				continue;
			}

			if (not InstanceAnim->IsShadowRender(InTableIndex))
			{
				continue;
			}

			ml::DrMdoPosInstance* Instance = Part.GetAnimatedInstance();
			const ml::bin::DrMdoPosInstance* BinInstance = Instance->GetBinInstance();

			if (ml::DrManager::Get().IsPartIdHide(BinInstance->PartId))
			{
				continue;
			}

			float PartAlpha = InPartData.GetPart(Instance->GetPartIndex()).GetAlpha();

			if (PartAlpha <= 0.0f)
			{
				continue;
			}

			const ml::bin::DrMdoPosModelGroup* BinModelGroup = &BinModelGroups[BinInstance->ModelGroupIndex];
			float CameraDistanceSqr = mm::Vec3::DistanceSqr(ViewManager.GetCameraPos(), mm::Mat44::GetTranslation(BinInstance->Matrix));

			uint32 LodIndex = NO_INDEX;

			for (uint32 k = 0; k < BinModelGroup->LodCount; ++k)
			{
				const ml::bin::DrMdoPosModelLod* BinModelLod = &BinModelLods[BinModelGroup->FirstLodIndex + k];

				if (CameraDistanceSqr > mm::Math::Sqr(BinModelLod->ViewDistance))
				{
					continue;
				}

				if (not GeometryListReadBitmap.Test(BinModelLod->ModelIndex))
				{
					continue;
				}

				LodIndex = k;

				break;
			}

			if (LodIndex == NO_INDEX)
			{
				continue;
			}

			const ml::bin::DrMdoPosModelLod* BinModelLod = &BinModelLods[BinModelGroup->FirstLodIndex + LodIndex];
			const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[BinModelLod->ModelIndex];
			const ml::bin::DrMdoSeamGeometryList* BinGeometryList = mm::Mem::Offset<ml::bin::DrMdoSeamGeometryList>(BinChunk, BinChunk->GeometryListsOffset, BinModelLod->ModelIndex);

			mm::Mat44 WorldViewProjMatrix = mm::Mat44::Mul(BinInstance->Matrix, ShadowCacheManager.GetViewProjMatrix(InTableIndex));

			InSeam->RenderInstModelShadowCache(BinModel, WorldViewProjMatrix, BinGeometryList->GeometryListResourceIndex);
		}
	}

	ActiveInstanceList = nullptr;
}

void ml::DrMdoSeamInstChunk::RenderOcclusion()
{
	if (not OcclusionRenderListHead)
	{
		return;
	}

	ml::DrManager& DrawManager = ml::DrManager::Get();
	ml::DrOccQueryManager& QueryManager = DrawManager.GetPixelManager().GetQueryManager();
	ml::DrMdoOccMatrixManager& OccMatrixManager = DrawManager.GetModelManager().GetOccMatrixManager();
	uint32 InstanceBitmapBuffer;
	mm::Bitmap32 InstanceBitmap;

	InstanceBitmap.Initialize(&InstanceBitmapBuffer, 4);

	ml::DrMdoSeamInstRenderListEntry* Entry = OcclusionRenderListHead;

	while (Entry)
	{
		const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[Entry->ModelIndex];

		for (uint32 i = 0; i < 2; ++i)
		{
			ml::DrMdoSeamInstRenderListType RenderListType;

			if (i == 0)
			{
				RenderListType = ml::DrMdoSeamInstRenderListType_Regular;
			}
			else
			{
				RenderListType = ml::DrMdoSeamInstRenderListType_ForceDepthPrepass;
			}

			if (ml::DrMdoPosInstance* IterInstance = InstanceRenderListHeads[RenderListType][Entry->ModelIndex])
			{
				do
				{
					if (IterInstance->IsAnyOcclusionQuery())
					{
						InstanceBitmap.Clear();

						for (uint32 j = 0; j < BinModel->OcclusionVolumeCount; ++j)
						{
							if (IterInstance->IsOcclusionQuery(j))
							{
								InstanceBitmap.Set(j);
							}
						}

						const mm::Mat44* Matrices = OccMatrixManager.GetMatrix(IterInstance->GetFirstOcclusionMatrixIndex());

						QueryManager.RenderBoxesWithRef(IterInstance->GetOcclusionQueryGroup(), BinModel->OcclusionVolumeCount, Matrices, InstanceBitmap);
					}

					IterInstance = IterInstance->GetRenderNextInstance();
				}
				while (IterInstance);
			}
		}

		Entry = Entry->NextOcclusionEntry;
	}
}

uint16 ml::DrMdoSeamInstChunk::UpdateOcclusionBuffer(uint32 InModelIndex, uint32 InInstanceCount)
{
	ml::DrManager& DrawManager = ml::DrManager::Get();
	const ml::DrCalcViewManager& ViewManager = DrawManager.GetCalcManager().GetViewManager();
	ml::DrMdoEtcBufferManager& EtcBufferManager = DrawManager.GetModelManager().GetEtcBufferManager();
	ml::DrMdoOccMatrixManager& OccMatrixManager = DrawManager.GetModelManager().GetOccMatrixManager();
	const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[InModelIndex];
	uint16 FirstEtcBufferIndex = EtcBufferManager.GetEntryCount();
	void* BufferAddresses[4];
	uint32 ForwardOffsets[4];
	uint32 BackwardOffsets[4];
	uint32 InstanceDataSize = sizeof(DirectX::XMFLOAT4);

	for (uint32 i = 0; i < BinModel->OcclusionVolumeCount; ++i)
	{
		EtcBufferManager.AllocUniformBlock(InstanceDataSize * InInstanceCount, BufferAddresses[i]);

		ForwardOffsets[i] = 0;
		BackwardOffsets[i] = InstanceDataSize * InInstanceCount;
	}

	grlib::BufferWriter BufferWriter;

	for (uint32 i = 0; i < 2; ++i)
	{
		ml::DrMdoSeamInstRenderListType RenderListType;

		if (i == 0)
		{
			RenderListType = ml::DrMdoSeamInstRenderListType_Regular;
		}
		else
		{
			RenderListType = ml::DrMdoSeamInstRenderListType_ForceDepthPrepass;
		}

		if (ml::DrMdoPosInstance* IterInstance = InstanceRenderListHeads[RenderListType][InModelIndex])
		{
			do
			{
				IterInstance->SetFirstOcclusionMatrixIndex(OccMatrixManager.GetMatrixCount());

				const ml::bin::DrMdoPosInstance* BinInstance = IterInstance->GetBinInstance();
				bool bAnyDisp = false;
				ml::DrOccQueryObjGroup* QueryGroup = IterInstance->GetOcclusionQueryGroup();
				ml::DrOccQueryObj* CurQuery = QueryGroup->GetFirstQuery();

				for (uint32 j = 0; j < BinModel->OcclusionVolumeCount; ++j)
				{
					const ml::bin::DrMdoOcclusionVolume* BinVolume = MatWork->InstanceOcclusionData->GetBinVolume(BinModel->FirstOcclusionVolumeIndex + j);
					float OcclusionRatio = 0.0f;
					bool bNewPass = false;

					if (IterInstance->IsOcclusionQuery(j) and CurQuery)
					{
						if (ViewManager.IsSceneReset())
						{
							CurQuery->Reset();
							CurQuery = CurQuery->GetNextGroupQuery();

							if (CurQuery)
							{
								CurQuery->Reset();
								CurQuery = CurQuery->GetNextGroupQuery();
							}
						}
						else
						{
							uint32 ReferenceSamplesPassed = CurQuery->GetSamplesPassed();

							CurQuery = CurQuery->GetNextGroupQuery();

							if (CurQuery)
							{
								uint32 OcclusionSamplesPassed = CurQuery->GetSamplesPassed();

								if (ReferenceSamplesPassed != 0)
								{
									bNewPass = OcclusionSamplesPassed != 0;
									OcclusionRatio = mm::Math::FDiv(OcclusionSamplesPassed, ReferenceSamplesPassed);
								}
								else if (IterInstance->IsOcclusionQueryPass(j))
								{
									OcclusionRatio = 1.0f;
								}

								CurQuery = CurQuery->GetNextGroupQuery();
							}
						}
					}

					if (mm::Mat44* OccMatrix = OccMatrixManager.AllocMatrix())
					{
						mm::Mat44 WorldMatrix = mm::Mat44::Mul(BinVolume->Matrix, BinInstance->Matrix);
						float CameraDistanceSqr = mm::Vec3::LengthSqr(mm::Mat44::GetTranslation(WorldMatrix) - ViewManager.GetCameraPos());

						if (CameraDistanceSqr <= mm::Math::Sqr(BinVolume->ViewDistance))
						{
							if (OcclusionRatio != 0.0f)
							{
								float CameraDistance = mm::Math::Sqrt(CameraDistanceSqr);

								if (CameraDistance >= (BinVolume->ViewDistance * 0.8f))
								{
									OcclusionRatio *= 1.0f - ((CameraDistance - (BinVolume->ViewDistance * 0.8f)) / (BinVolume->ViewDistance * 0.2f));
								}
							}

							if (BinVolume->Flags & ml::bin::DrMdoOcclusionBoxFlag_AngleFade)
							{
								float CosViewAngle = mm::Vec3::Dot(mm::Vec3::Normalize(-mm::Mat44::GetForward(WorldMatrix)), ViewManager.GetCameraDir());

								if (CosViewAngle >= BinVolume->CosViewAngleMin)
								{
									float ViewAngle = mm::Math::ACos(CosViewAngle);

									if (ViewAngle >= (BinVolume->ViewAngleMin * 0.3f))
									{
										OcclusionRatio *= 1.0f - ((ViewAngle - (BinVolume->ViewAngleMin * 0.3f)) / (BinVolume->ViewAngleMin * 0.7f));
									}

									bAnyDisp = true;
								}
								else
								{
									OcclusionRatio = 0.0f;
								}
							}
							else
							{
								bAnyDisp = true;
							}
						}
						else
						{
							OcclusionRatio = 0.0f;
						}

						*OccMatrix = mm::Mat44::Mul(WorldMatrix, ViewManager.GetViewProjMatrix());
					}

					IterInstance->SetOcclusionQuery(j, false);
					IterInstance->SetOcclusionQueryPass(j, OcclusionRatio > 0.0f and bNewPass);

					if (IterInstance->IsAlpha())
					{
						BackwardOffsets[j] -= InstanceDataSize;
						BufferWriter.SetBuffer(BufferAddresses[j], BackwardOffsets[j]);
					}
					else
					{
						BufferWriter.SetBuffer(BufferAddresses[j], ForwardOffsets[j]);
						ForwardOffsets[j] += InstanceDataSize;
					}

					BufferWriter.Float(OcclusionRatio);
				}

				if (bAnyDisp)
				{
					for (uint32 j = 0; j < BinModel->OcclusionVolumeCount; ++j)
					{
						IterInstance->SetOcclusionQuery(j, true);
					}
				}

				IterInstance = IterInstance->GetRenderNextInstance();
			}
			while (IterInstance);
		}
	}

	return FirstEtcBufferIndex;
}

void ml::DrMdoSeamInstChunk::PushRenderListInstance(ml::DrMdoSeamInstRenderListType InType, uint32 InModelIndex, ml::DrMdoPosInstance* InInstance)
{
	if (InstanceRenderListHeads[InType][InModelIndex])
	{
		InstanceRenderListTails[InType][InModelIndex]->SetRenderNextInstance(InInstance);
	}
	else
	{
		InstanceRenderListHeads[InType][InModelIndex] = InInstance;
	}

	InInstance->SetRenderNextInstance(nullptr);

	InstanceRenderListTails[InType][InModelIndex] = InInstance;
	RenderInstanceByModelCount[InModelIndex]++;
	RenderInstanceCount++;
}

bool ml::DrMdoSeamInstChunk::EndReadInstanceList(uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer, const ml::DrMdoPosPartData& InPartData)
{
	if (Flags.TestAny(ml::DrMdoSeamInstChunkFlag_Release, ml::DrMdoSeamInstChunkFlag_ReleaseInstanceLists))
	{
		return false;
	}

	uint32 EtcInstanceListIndex = NO_INDEX;

	for (uint32 i = 0; i < BinChunk->EtcInstanceListCount; ++i)
	{
		const ml::bin::DrMdoSeamInstEtcInstanceList* BinEtcInstanceList = mm::Mem::Offset<ml::bin::DrMdoSeamInstEtcInstanceList>(BinChunk, BinChunk->EtcInstanceListsOffset, i);

		if (BinEtcInstanceList->ResourceIndex == InResourceIndex)
		{
			EtcInstanceListIndex = i;

			break;
		}
	}

	if (EtcInstanceListIndex == NO_INDEX)
	{
		return false;
	}

	EtcInstanceListReadBitmap.Set(EtcInstanceListIndex);
	InstanceListBuffer[EtcInstanceListIndex + 1].InitializeEtc(InReadBuffer, InPartData);
	InstanceLists[InstanceListCount] = &InstanceListBuffer[EtcInstanceListIndex + 1];
	InstanceListCount++;

	ShadowCacheTileBitmap = 0;

	return true;
}

void ml::DrMdoSeamInstChunk::SetReadingInstanceLists()
{
	Flags.Set(ml::DrMdoSeamInstChunkFlag_ReadingEtcInstanceLists);
}

void ml::DrMdoSeamInstChunk::UpdateShadowCache(uint64 InDirtyTileBitmap)
{
	for (uint32 i = 0; i < InstanceListCount; ++i)
	{
		InstanceLists[i]->UpdateShadowCache(InDirtyTileBitmap);
	}

	ShadowCacheTileBitmap &= ~InDirtyTileBitmap;
}

ml::DrMdoCtlMatWork* ml::DrMdoSeamInstChunk::GetMatWork()
{
	return MatWork;
}

const mm::Bitmap32& ml::DrMdoSeamInstChunk::GetMaterialRenderBitmap() const
{
	return MaterialRenderBitmap;
}

bool ml::DrMdoSeamInstChunk::IsRender() const
{
	return Flags.Test(ml::DrMdoSeamInstChunkFlag_Render);
}

bool ml::DrMdoSeamInstChunk::IsRenderThickness() const
{
	return Flags.Test(ml::DrMdoSeamInstChunkFlag_RenderThickness);
}

bool ml::DrMdoSeamInstChunk::IsInstanceAnimShadow() const
{
	return Flags.Test(ml::DrMdoSeamInstChunkFlag_InstanceAnimShadow);
}

uint32 ml::DrMdoSeamInstChunk::GetRenderInstanceCount() const
{
	return RenderInstanceCount;
}

uint32 ml::DrMdoSeamInstChunk::GetDepthPrepassInstanceCount() const
{
	return DepthPrepassInstanceCount;
}

uint32 ml::DrMdoSeamInstChunk::GetRenderListEntryCount() const
{
	return RenderListEntryCount;
}

uint32 ml::DrMdoSeamInstChunk::GetNodeAnimRenderListEntryCount() const
{
	return NodeAnimRenderListEntryCount;
}

const ml::DrMdoSeamInstRenderListEntry& ml::DrMdoSeamInstChunk::GetRenderListEntry(uint32 InIndex) const
{
	MM_ASSERT(InIndex < RenderListEntryCount);

	return RenderListEntries[InIndex];
}

const ml::DrMdoSeamInstRenderListEntry& ml::DrMdoSeamInstChunk::GetNodeAnimRenderListEntry(uint32 InIndex) const
{
	MM_ASSERT(InIndex < NodeAnimRenderListEntryCount);

	return *NodeAnimRenderListEntries[InIndex];
}
