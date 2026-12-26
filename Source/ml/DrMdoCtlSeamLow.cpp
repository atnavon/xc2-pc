#include "DrMdoCtlSeamLow.h"

#include "DrCalcManager.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoGeometryData.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoSeamBaseChunk.h"
#include "DrMdoSeamLowBinary.h"
#include "DrMdoSeamLowChunk.h"

ml::DrMdoCtlSeamLow::DrMdoCtlSeamLow(uint8 InViewIndex)
	: ml::DrMdoCtlSeamMpf(InViewIndex)
{
}

ml::DrMdoCtlSeamLow::~DrMdoCtlSeamLow()
{
}

void ml::DrMdoCtlSeamLow::FinalizeLow()
{
	ml::DrMdoSeamLowChunk* LowChunk = ActiveLowChunks.GetHead();

	while (LowChunk)
	{
		ml::DrMdoSeamLowChunk* NextLowChunk = ActiveLowChunks.GetNext(LowChunk);

		FreeLowChunk(LowChunk);
		LowChunk = NextLowChunk;
	}
}

void ml::DrMdoCtlSeamLow::UpdateLow()
{
	UpdateLowRead();

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen))
	{
		UpdateLowRenderLists();
	}
}

void ml::DrMdoCtlSeamLow::UpdateLowRead()
{
	float ReleaseDistance = DrawManager->GetSeamLowChunkReadDistance();

	if (ReadManager.GetExtraReadPosCount() > 0 or SeamFlags.Test(ml::DrMdoCtlSeamFlag_CameraPosReset))
	{
		ReleaseDistance += 0.5f;
	}
	else
	{
		ReleaseDistance += 100.0f;
	}

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	bool bUnload = SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen) or ReleaseFrameCounter >= 3;

	ml::DrMdoSeamLowChunk* LowChunk = ActiveLowChunks.GetHead();

	while (LowChunk)
	{
		ml::DrMdoSeamLowChunk* NextLowChunk = ActiveLowChunks.GetNext(LowChunk);

		if (LowChunk->Update(ViewManager, ReadManager, bUnload, ReleaseDistance))
		{
			FreeLowChunk(LowChunk);
		}

		LowChunk = NextLowChunk;
	}

	UpdateLowReadRequests();
}

void ml::DrMdoCtlSeamLow::UpdateLowRenderLists()
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	const ml::DrCalcClipManager& ClipManager = DrawManager->GetCalcManager().GetClipManager();

	for (ml::DrMdoSeamLowChunk* LowChunk : ActiveLowChunks)
	{
		Work = LowChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		const mm::Bitmap32* BasePartRenderBitmap = nullptr;
		const ml::DrMdoAlphaTableData* BasePartAlphaTable = nullptr;

		for (ml::DrMdoSeamBaseChunk* BaseChunk : ActiveBaseChunks)
		{
			if (BaseChunk->GetMatWork() and BaseChunk->GetResourceIndex() == LowChunk->GetBaseResourceIndex())
			{
				BasePartRenderBitmap = &BaseChunk->GetPartReadCombinedBitmap();
				BasePartAlphaTable = BaseChunk->GetAlphaTable();

				break;
			}
		}

		if (LowChunk->UpdateRender(ViewManager, ClipManager, RenderedBaseChunksBitmap, BasePartRenderBitmap, BasePartAlphaTable))
		{
			RenderFlags.Set(LowChunk->GetRenderFlags());

			UpdateFirstCallbacks();
			UpdateCallbacks(LowChunk->GetMaterialRenderBitmap());
			UpdateMaterialAnim(Speed * DrawManager->GetSpeed(), LowChunk->GetMaterialRenderBitmap(), nullptr);
			UpdateTimers(&LowChunk->GetMaterialRenderBitmap());
			UpdateMaterialUniformBlocks(LowChunk->GetMaterialRenderBitmap());

			SeamFlags.Set(ml::DrMdoCtlSeamFlag_DepthPrepass);
		}
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamLow::UpdateLowReadRequests()
{
	if (LoadedLowChunkCount > 7)
	{
		return;
	}

	if (SeamFlags.TestAny(ml::DrMdoCtlSeamFlag_ReadQueueFull, ml::DrMdoCtlSeamFlag_ReadOff, ml::DrMdoCtlSeamFlag_OffScreen))
	{
		return;
	}

	for (uint32 i = 0; i < ReadManager.GetReadPosCount(); ++i)
	{
		if (UpdateLowReadRequests(ReadManager.GetReadPos(i)))
		{
			return;
		}
	}
}

bool ml::DrMdoCtlSeamLow::UpdateLowReadRequests(const mm::Vec3& InReadPos)
{
	float ReadDistance = DrawManager->GetSeamLowChunkReadDistance();
	bool bAnyRequested = false;

	for (uint32 i = 0; i < BinSeamData->LowChunkResourceCount; ++i)
	{
		if (LoadedLowChunksBitmap.Test(i))
		{
			continue;
		}

		const ml::bin::DrMdoSeamLowChunkResource* BinLowChunkResource = mm::Mem::Offset<ml::bin::DrMdoSeamLowChunkResource>(BinSeamData, BinSeamData->LowChunkResourcesOffset, i);

		if (DrawManager->IsPartIdHide(BinLowChunkResource->PartId))
		{
			continue;
		}

		if (not mm::Vec3::IsWithin(InReadPos, BinLowChunkResource->BoundsMin, BinLowChunkResource->BoundsMax, ReadDistance))
		{
			continue;
		}

		ReadManager.RequestRead_LowChunk(i);
		bAnyRequested = true;
	}

	return bAnyRequested;
}

void ml::DrMdoCtlSeamLow::RenderLowDepthPrepass()
{
	for (ml::DrMdoSeamLowChunk* LowChunk : ActiveLowChunks)
	{
		Work = LowChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not LowChunk->IsRender())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("Low[%d]", LowChunk->GetResourceIndex());

		ClearActiveRenderState();

		uint32 RenderListCount = LowChunk->GetRenderListCount(ml::DrMdoRenderPass_Opacity, true);

		for (uint32 i = 0; i < RenderListCount; ++i)
		{
			const ml::DrMdoSeamLowChunkRenderListItem* RenderListItem = LowChunk->GetRenderListHead(ml::DrMdoRenderPass_Opacity, i, true);

			do
			{
				const ml::bin::DrMdoModel* BinModel = &Work->BinModels[RenderListItem->ModelIndex];
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, RenderListItem->MeshIndex);

				RenderMeshDepth(BinMesh, false, LowChunk->GetAlphaTable(), RenderListItem->AlphaTableIndex, ml::DrMdoRenderDepthPassType_Depth);
			}
			while (LowChunk->IterRenderList(RenderListItem));
		}
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamLow::RenderLowPass(ml::DrMdoRenderPass InPass)
{
	for (ml::DrMdoSeamLowChunk* LowChunk : ActiveLowChunks)
	{
		Work = LowChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not LowChunk->IsRender())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("low[%d]", LowChunk->GetResourceIndex());

		ClearActiveRenderState();

		for (uint32 i = 0; i < 2; ++i)
		{
			bool bDepthPrepass = i == 1;
			uint32 RenderListCount = LowChunk->GetRenderListCount(InPass, bDepthPrepass);

			for (uint32 j = 0; j < RenderListCount; ++j)
			{
				const ml::DrMdoSeamLowChunkRenderListItem* RenderListItem = LowChunk->GetRenderListHead(InPass, j, bDepthPrepass);
				const ml::bin::DrMdoModel* BinFirstModel = &Work->BinModels[RenderListItem->ModelIndex];
				const ml::bin::DrMdoMesh* BinFirstMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinFirstModel->MeshesOffset, RenderListItem->MeshIndex);

				SetupMeshRender(BinFirstMesh, 0);

				if (InPass == ml::DrMdoRenderPass_Opacity)
				{
					if (bDepthPrepass)
					{
						SetupMaterialDepthStencil(&Work->BinMaterials[BinFirstMesh->MaterialIndex], ml::DrMdoMaterialDepthStencilMode_OpacityTest);
					}
				}

				do
				{
					const ml::bin::DrMdoModel* BinModel = &Work->BinModels[RenderListItem->ModelIndex];
					const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, RenderListItem->MeshIndex);

					Work->GeometryData->BindVertexData(BinMesh->VertexBufferIndex);
					DrawMesh(BinMesh, false);
				}
				while (LowChunk->IterRenderList(RenderListItem));
			}
		}
	}

	Work = nullptr;
}

ml::DrMdoSeamLowChunk* ml::DrMdoCtlSeamLow::AllocLowChunk()
{
	ml::DrMdoSeamLowChunk* LowChunk = FreeLowChunks.PopFront();

	if (LowChunk)
	{
		ActiveLowChunks.Add(LowChunk);
	}

	return LowChunk;
}

void ml::DrMdoCtlSeamLow::FreeLowChunk(ml::DrMdoSeamLowChunk* InChunk)
{
	uint16 ResourceIndex = InChunk->GetResourceIndex();

	if (LoadedLowChunksBitmap.Test(ResourceIndex))
	{
		LoadedLowChunksBitmap.Clear(ResourceIndex);
		--LoadedLowChunkCount;
	}

	if (ml::DrMdoCtlMatWork* MatWork = InChunk->GetMatWork())
	{
		FinalizeSeamBaseMaterial(MatWork);
	}

	InChunk->FinalizeResource(ReadMemManager);

	ActiveLowChunks.Remove(InChunk);
	FreeLowChunks.Add(InChunk);
}

void ml::DrMdoCtlSeamLow::InitializeLowChunk(ml::DrMdoSeamLowChunk& InChunk)
{
	const ml::bin::DrMdoSeamLowChunk* BinLowChunk = mm::Cast<ml::bin::DrMdoSeamLowChunk>(InChunk.GetReadBuffer()->Buffer);
	const ml::bin::DrMdoMaterialData* BinMaterialData = mm::Mem::Offset<ml::bin::DrMdoMaterialData>(BinLowChunk, BinLowChunk->MaterialDataOffset);
	const ml::bin::DrMdoGeometryData* BinGeometryData = mm::Mem::Offset<ml::bin::DrMdoGeometryData>(BinLowChunk, BinLowChunk->GeometryDataOffset);
	const ml::bin::DrMdoModelData* BinModelData = mm::Mem::Offset<ml::bin::DrMdoModelData>(BinLowChunk, BinLowChunk->ModelDataOffset);
	const ml::bin::DrMdoTextureData* BinTextureData = mm::Mem::Offset<ml::bin::DrMdoTextureData>(BinLowChunk, BinLowChunk->TextureDataOffset);
	const void* BinShaderData = mm::Mem::Offset(BinLowChunk, BinLowChunk->ShaderDataOffset);

	InitializeSeamBaseMaterial(BinMaterialData, BinGeometryData, BinModelData, BinShaderData, BinTextureData, 0);

	if (BinLowChunk->MaterialAnimDataOffset)
	{
		InitMaterialAnim(mm::Mem::Offset<ml::bin::DrMdoMaterialAnimData>(BinLowChunk, BinLowChunk->MaterialAnimDataOffset));
	}

	InChunk.Initialize(BinLowChunk, Work, MatWorkBuffer, ModelUniformBlock);

	Work = nullptr;
	MatWorkBuffer = nullptr;

	LoadedLowChunksBitmap.Set(InChunk.GetResourceIndex());
	LoadedLowChunkCount++;
}
