#include "DrMdoSeamLowChunk.h"

#include "DrCalcClipManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoAlphaTableData.h"
#include "DrMdoCtlMat.h"
#include "DrMdoCtlRender.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoSeamLowBinary.h"
#include "DrMdoSeamReadMemManager.h"

ml::DrMdoSeamLowChunk::DrMdoSeamLowChunk(uint16 InIndex)
	: ml::DrMdoSeamResource(InIndex)
{
}

ml::DrMdoSeamLowChunk::~DrMdoSeamLowChunk()
{
	Finalize();
}

void ml::DrMdoSeamLowChunk::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	Finalize();

	ml::DrMdoSeamResource::FinalizeResource(InReadMemManager);
}

void ml::DrMdoSeamLowChunk::Initialize(const ml::bin::DrMdoSeamLowChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, grlib::Buffer3* InModelUniformBlock)
{
	Flags.Clear();
	ReleaseElapsed = 0.0f;
	ReleaseFrameCounter = 0;
	FadeAlpha = 0.0f;

	InMatWork->ModelUniformBlock = InModelUniformBlock;

	MatWork = InMatWork;
	MatWorkBuffer = InMatWorkBuffer;
	BinChunk = InBinChunk;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrMdoSeamLowChunkRenderListItem>(MatWork->BinModelData->RenderListBufferSize);

	ml::DrMdoAlphaTableData::Reserve(Builder, InBinChunk->BasePartsCount);

	uint32 RenderListSize = MatWork->MaterialCount * ml::DrMdoRenderPass_COUNT;

	Builder.Reserve<ml::DrMdoSeamLowChunkRenderListItem*>(RenderListSize);
	Builder.Reserve<ml::DrMdoSeamLowChunkRenderListItem*>(RenderListSize);
	Builder.Reserve<ml::DrMdoSeamLowChunkRenderListItem*>(RenderListSize);
	Builder.Reserve<ml::DrMdoSeamLowChunkRenderListItem*>(RenderListSize);
	Builder.Reserve<uint32>(ml::DrMdoRenderPass_COUNT);
	Builder.Reserve<uint32>(ml::DrMdoRenderPass_COUNT);

	mm::Bitmap32::Reserve(Builder, MatWork->MaterialCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()));

	RenderListBuffer = Builder.AddMany<ml::DrMdoSeamLowChunkRenderListItem>(MatWork->BinModelData->RenderListBufferSize);

	AlphaTable = ml::DrMdoAlphaTableData::Create(Builder, InBinChunk->BasePartsCount);

	uint32 RenderDataOffset = Builder.GetSize();

	RenderListHeads = Builder.AddMany<ml::DrMdoSeamLowChunkRenderListItem*>(RenderListSize);
	RenderListTails = Builder.AddMany<ml::DrMdoSeamLowChunkRenderListItem*>(RenderListSize);
	DepthPrepassRenderListHeads = Builder.AddMany<ml::DrMdoSeamLowChunkRenderListItem*>(RenderListSize);
	DepthPrepassRenderListTails = Builder.AddMany<ml::DrMdoSeamLowChunkRenderListItem*>(RenderListSize);
	RenderListCount = Builder.AddMany<uint32>(ml::DrMdoRenderPass_COUNT);
	DepthPrepassRenderListCount = Builder.AddMany<uint32>(ml::DrMdoRenderPass_COUNT);
	MaterialRenderBitmap.Initialize(Builder, MatWork->MaterialCount);

	RenderDataAddress = mm::Mem::Offset(WorkBuffer, RenderDataOffset);
	RenderDataSize = Builder.GetSize() - RenderDataOffset;
}

void ml::DrMdoSeamLowChunk::Finalize()
{
	mm::SafeDestruct(AlphaTable);
	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), MatWorkBuffer);
	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), WorkBuffer);

	BinChunk = nullptr;
	MatWork = nullptr;
}

bool ml::DrMdoSeamLowChunk::Update(const ml::DrCalcViewManager& InViewManager, ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance)
{
	if (not MatWork)
	{
		ReleaseElapsed = 0.0f;
		ReleaseFrameCounter = 0;

		return false;
	}

	if (bInUnload)
	{
		return true;
	}

	const ml::bin::DrMdoSeamLowChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamLowChunkResource>(BinResource);
	bool bRelease = not InReadManager.IsReadPosInBounds(BinChunkResource->BoundsMin, BinChunkResource->BoundsMax, InReleaseDistance);

	if (ml::DrManager::Get().IsPartIdHide(BinChunkResource->PartId))
	{
		ReleaseElapsed = RELEASE_FRAME;
		bRelease = true;
	}

	if (bRelease)
	{
		if (ReleaseElapsed >= RELEASE_FRAME)
		{
			ReleaseFrameCounter++;
		}
		else
		{
			ReleaseElapsed += ml::DrManager::Get().GetSpeed();
		}

		if (InViewManager.IsSceneReset())
		{
			FadeAlpha = 0.0f;
		}
		else
		{
			FadeAlpha = mm::Math::Max(FadeAlpha - (FADE_SPEED * ml::DrManager::Get().GetSpeed()), 0.0f);
		}

		if (ReleaseFrameCounter >= RELEASE_FRAME_COUNT)
		{
			return true;
		}
	}
	else
	{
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

bool ml::DrMdoSeamLowChunk::UpdateRender(const ml::DrCalcViewManager& InViewManager, const ml::DrCalcClipManager& InClipManager, const mm::Bitmap32& InBaseChunkRenderBitmap, const mm::Bitmap32* InBasePartReadBitmap, const ml::DrMdoAlphaTableData* InBasePartAlphaTable)
{
	Flags.Clear(ml::DrMdoSeamLowChunkFlag_Render);
	RenderFlags.Clear();

	if (ReleaseElapsed >= RELEASE_FRAME)
	{
		return false;
	}

	if (InClipManager.IsClipSeamBase() or InClipManager.IsClipSeamLow())
	{
		return false;
	}

	const ml::bin::DrMdoSeamLowChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamLowChunkResource>(BinResource);

	if (not InViewManager.GetFrustumClipper().ClipTestSphere(BinChunkResource->BoundsCenter, BinChunkResource->BoundsRadius))
	{
		return false;
	}

	RenderListBufferIndex = 0;

	mm::Mem::Zero(RenderDataAddress, RenderDataSize);

	if (InBaseChunkRenderBitmap.Test(BinChunkResource->BaseResourceIndex))
	{
		if (not InBasePartReadBitmap)
		{
			return false;
		}

		for (uint32 i = 0; i < MatWork->ModelCount; ++i)
		{
			const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[i];
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinChunk, BinChunk->ModelToBasePartIndicesOffset, i);

			float BasePartAlpha = InBasePartAlphaTable->GetAlpha(PartIndex);

			if (BasePartAlpha >= 1.0f and InBasePartReadBitmap->Test(PartIndex))
			{
				continue;
			}

			bool bFading;

			if (BasePartAlpha < 1.0f)
			{
				AlphaTable->SetAlpha(PartIndex, 1.0f - (FadeAlpha * BasePartAlpha));
				AlphaTable->SetFadingOut(PartIndex, true);

				bFading = true;
			}
			else
			{
				if (FadeAlpha == 1.0f)
				{
					AlphaTable->SetAlpha(PartIndex, 1.0f);

					bFading = false;
				}
				else
				{
					AlphaTable->SetAlpha(PartIndex, FadeAlpha);

					bFading = true;
				}

				AlphaTable->SetFadingOut(PartIndex, false);
			}

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				UpdateMeshRender(i, j, PartIndex, bFading);
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < MatWork->ModelCount; ++i)
		{
			const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[i];
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinChunk, BinChunk->ModelToBasePartIndicesOffset, i);

			bool bFading;

			if (FadeAlpha == 1.0f)
			{
				AlphaTable->SetAlpha(PartIndex, 1.0f);

				bFading = false;
			}
			else
			{
				AlphaTable->SetAlpha(PartIndex, FadeAlpha);

				bFading = true;
			}

			AlphaTable->SetFadingOut(PartIndex, false);

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				UpdateMeshRender(i, j, PartIndex, bFading);
			}
		}
	}

	if (Flags.Test(ml::DrMdoSeamLowChunkFlag_Render))
	{
		AlphaTable->Update();

		return true;
	}
	else
	{
		return false;
	}
}

void ml::DrMdoSeamLowChunk::UpdateMeshRender(uint16 InModelIndex, uint32 InMeshIndex, uint32 InAlphaTableIndex, bool bInFading)
{
	const ml::bin::DrMdoModel* BinModel = &MatWork->BinModels[InModelIndex];
	const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(MatWork->BinModelData, BinModel->MeshesOffset, InMeshIndex);

	if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Opacity)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_Opacity);

		PushRenderList(ml::DrMdoRenderPass_Opacity, InModelIndex, InMeshIndex, BinMesh->MaterialIndex, InAlphaTableIndex, bInFading);

		if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);

			PushRenderList(ml::DrMdoRenderPass_Alpha, InModelIndex, InMeshIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
		}
	}
	else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);

		PushRenderList(ml::DrMdoRenderPass_Alpha, InModelIndex, InMeshIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
	}
	else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_SpAlpha)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_SpAlpha);

		PushRenderList(ml::DrMdoRenderPass_SpAlpha, InModelIndex, InMeshIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
	}
	else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_GBufferLast)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_GBufferLast);

		PushRenderList(ml::DrMdoRenderPass_GBufferLast, InModelIndex, InMeshIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
	}

	if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_LightPrepass)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_LightPrepass);

		PushRenderList(ml::DrMdoRenderPass_LightPrepass, InModelIndex, InMeshIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
	}

	if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Refraction)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_Refraction);

		PushRenderList(ml::DrMdoRenderPass_Refraction, InModelIndex, InMeshIndex, BinMesh->MaterialIndex, InAlphaTableIndex, false);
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
	Flags.Set(ml::DrMdoSeamLowChunkFlag_Render);
}

void ml::DrMdoSeamLowChunk::PushRenderList(ml::DrMdoRenderPass InPass, uint16 InModelIndex, uint16 InMeshIndex, uint16 InMaterialIndex, uint16 InAlphaTableIndex, bool bInDepthPrepass)
{
	ml::DrMdoSeamLowChunkRenderListItem* Item = &RenderListBuffer[RenderListBufferIndex++];

	Item->ModelIndex = InModelIndex;
	Item->MeshIndex = InMeshIndex;
	Item->AlphaTableIndex = InAlphaTableIndex;
	Item->NextItemIndexPlusOne = 0;

	uint32 ListOffset = InPass * MatWork->MaterialCount;
	uint32 TailIndex = ListOffset + InMaterialIndex;

	if (bInDepthPrepass)
	{
		if (ml::DrMdoSeamLowChunkRenderListItem* TailItem = DepthPrepassRenderListTails[TailIndex])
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
		if (ml::DrMdoSeamLowChunkRenderListItem* TailItem = RenderListTails[TailIndex])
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

bool ml::DrMdoSeamLowChunk::IterRenderList(const ml::DrMdoSeamLowChunkRenderListItem*& InOutItem)
{
	if (not InOutItem->NextItemIndexPlusOne)
	{
		InOutItem = nullptr;

		return false;
	}

	InOutItem = &RenderListBuffer[InOutItem->NextItemIndexPlusOne - 1];

	return true;
}

const ml::DrMdoSeamLowChunkRenderListItem* ml::DrMdoSeamLowChunk::GetRenderListHead(ml::DrMdoRenderPass InPass, uint32 InListIndex, bool bInDepthPrepass)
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

uint32 ml::DrMdoSeamLowChunk::GetRenderListCount(ml::DrMdoRenderPass InPass, bool bInDepthPrepass)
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

bool ml::DrMdoSeamLowChunk::IsRender() const
{
	return Flags.Test(ml::DrMdoSeamLowChunkFlag_Render);
}

ml::DrMdoCtlMatWork* ml::DrMdoSeamLowChunk::GetMatWork()
{
	return MatWork;
}

const mm::Bitmap32& ml::DrMdoSeamLowChunk::GetMaterialRenderBitmap() const
{
	return MaterialRenderBitmap;
}

ml::DrMdoAlphaTableData* ml::DrMdoSeamLowChunk::GetAlphaTable()
{
	return AlphaTable;
}

ml::DrMdoRenderFlags ml::DrMdoSeamLowChunk::GetRenderFlags() const
{
	return RenderFlags;
}

uint32 ml::DrMdoSeamLowChunk::GetBaseResourceIndex() const
{
	const ml::bin::DrMdoSeamLowChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamLowChunkResource>(BinResource);

	return BinChunkResource->BaseResourceIndex;
}
