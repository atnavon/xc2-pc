#include "DrMdoCtlSeamBase.h"

#include "DrCalcManager.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoGeometryData.h"
#include "DrMdoMaterial.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoSeamBaseBinary.h"
#include "DrMdoSeamBaseChunk.h"
#include "DrPixelManager.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPixelShadowCacheObj.h"
#include "DrPixelShadowObj.h"

#include "grlib/BufferWriter.h"
#include "grlib/ImmediateUniformBlock.h"

ml::DrMdoCtlSeamBase::DrMdoCtlSeamBase(uint8 InViewIndex)
	: ml::DrMdoCtlSeamEnv(InViewIndex)
{
}

ml::DrMdoCtlSeamBase::~DrMdoCtlSeamBase()
{
}

void ml::DrMdoCtlSeamBase::FinalizeBase()
{
	ml::DrMdoSeamBaseChunk* BaseChunk = ActiveBaseChunks.GetHead();

	while (BaseChunk)
	{
		ml::DrMdoSeamBaseChunk* NextBaseChunk = ActiveBaseChunks.GetNext(BaseChunk);

		FreeBaseChunk(BaseChunk);
		BaseChunk = NextBaseChunk;
	}
}

void ml::DrMdoCtlSeamBase::UpdateBase()
{
	UpdateBaseRead();

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen))
	{
		UpdateBaseRenderLists();
	}
}

void ml::DrMdoCtlSeamBase::UpdateBaseRead()
{
	float ReleaseDistance = DrawManager->GetSeamBaseChunkReadDistance();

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

	ml::DrMdoSeamBaseChunk* BaseChunk = ActiveBaseChunks.GetHead();

	while (BaseChunk)
	{
		ml::DrMdoSeamBaseChunk* NextBaseChunk = ActiveBaseChunks.GetNext(BaseChunk);

		if (BaseChunk->Update(ViewManager, ReadManager, bUnload, ReleaseDistance))
		{
			FreeBaseChunk(BaseChunk);
		}

		BaseChunk = NextBaseChunk;
	}

	UpdateBaseReadRequests();
}

void ml::DrMdoCtlSeamBase::UpdateBaseRenderLists()
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	const ml::DrCalcClipManager& ClipManager = DrawManager->GetCalcManager().GetClipManager();
	float PartRadius = DrawManager->GetSeamBaseChunkPartRadius();
	float LodPartRadius = DrawManager->GetSeamBaseChunkLodPartRadius();

	for (ml::DrMdoSeamBaseChunk* BaseChunk : ActiveBaseChunks)
	{
		Work = BaseChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		uint32 ChunkIndex = BaseChunk->GetResourceIndex();
		ml::DrMdoRenderFlags ChunkRenderFlags = BaseChunk->UpdateRender(
			ViewManager, ClipManager, ReadManager, ReadMemManager,
			DrawManager->GetSeamBaseForcedDepthPrepassDistance(),
			TextureListResourceTable, TextureListsBuffer,
			TextureResourceTable, TexturesBuffer,
			not SeamFlags.Test(ml::DrMdoCtlSeamFlag_SkipHighResTextures), PartRadius, LodPartRadius);

		if (ChunkRenderFlags)
		{
			RenderedBaseChunksBitmap.Set(ChunkIndex);
			RenderFlags.Set(ChunkRenderFlags);

			UpdateFirstCallbacks();
			UpdateCallbacks(BaseChunk->GetMaterialRenderBitmap());
			UpdateMaterialAnim(Speed * DrawManager->GetSpeed(), BaseChunk->GetMaterialRenderBitmap(), nullptr);
			UpdateBillboard();
			UpdateTimers(&BaseChunk->GetMaterialRenderBitmap());
			UpdateMaterialUniformBlocks(BaseChunk->GetMaterialRenderBitmap());

			if (DrawManager->IsSeparateDepthPrepassEnabled())
			{
				SeamFlags.Set(ml::DrMdoCtlSeamFlag_DepthPrepass);
				SeamFlags.Set(ml::DrMdoCtlSeamFlag_DepthPrepassBase);
			}
		}
		else
		{
			RenderedBaseChunksBitmap.Clear(ChunkIndex);
		}
	}

	BaseShadowCacheReadUpdateFrameCounter++;

	if (BaseShadowCacheReadUpdateFrameCounter >= 2)
	{
		uint64 TileIdFlag = 1ULL << BaseShadowCacheReadUpdateTileId;

		if (ViewIndex == 0 and not (BaseShadowCacheTileBitmap & TileIdFlag))
		{
			DrawManager->GetPixelManager().GetShadowCacheManager().SetUpdateTiles(TileIdFlag);
		}

		BaseShadowCacheReadUpdateTileId = (BaseShadowCacheReadUpdateTileId + 1) % (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT);
		BaseShadowCacheReadUpdateFrameCounter = 0;
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamBase::UpdateBaseReadRequests()
{
	if (LoadedBaseChunkCount > 4)
	{
		return;
	}

	if (SeamFlags.TestAny(ml::DrMdoCtlSeamFlag_ReadQueueFull, ml::DrMdoCtlSeamFlag_ReadOff, ml::DrMdoCtlSeamFlag_OffScreen))
	{
		return;
	}

	for (uint32 i = 0; i < ReadManager.GetReadPosCount(); ++i)
	{
		if (UpdateBaseReadRequests(ReadManager.GetReadPos(i)))
		{
			return;
		}
	}
}

bool ml::DrMdoCtlSeamBase::UpdateBaseReadRequests(const mm::Vec3& InReadPos)
{
	float ReadDistance = DrawManager->GetSeamBaseChunkReadDistance();
	bool bAnyRequested = false;

	for (uint32 i = 0; i < BinSeamData->BaseChunkResourceCount; ++i)
	{
		if (LoadedBaseChunksBitmap.Test(i))
		{
			continue;
		}

		const ml::bin::DrMdoSeamBaseChunkResource* BinBaseChunkResource = mm::Mem::Offset<ml::bin::DrMdoSeamBaseChunkResource>(BinSeamData, BinSeamData->BaseChunkResourcesOffset, i);

		if (ml::DrManager::Get().IsPartIdHide(BinBaseChunkResource->PartId))
		{
			continue;
		}

		if (not mm::Vec3::IsWithin(InReadPos, BinBaseChunkResource->BoundsMin, BinBaseChunkResource->BoundsMax, ReadDistance))
		{
			continue;
		}

		ReadManager.RequestRead_BaseChunk(i);

		bAnyRequested = true;
	}

	return bAnyRequested;
}

void ml::DrMdoCtlSeamBase::UpdateBaseShadowCache(uint64 InDirtyTileBitmap)
{
	BaseShadowCacheTileBitmap &= ~InDirtyTileBitmap;

	for (ml::DrMdoSeamBaseChunk* BaseChunk : ActiveBaseChunks)
	{
		if (BaseChunk->GetMatWork())
		{
			BaseChunk->UpdateShadowCache(InDirtyTileBitmap);
		}
	}
}

void ml::DrMdoCtlSeamBase::RenderBaseShadow(ml::DrPixelShadowObj* InShadowObj)
{
	grlib::ImmediateUniformBlock ShadowUniformBlock;
	grlib::BufferWriter Writer(ShadowUniformBlock.Begin(sizeof(DirectX::XMFLOAT4X4)));

	Writer.Mat44Transpose(InShadowObj->GetViewProjMatrix());
	ShadowUniformBlock.Flush();

	ActiveShadowEtcUniformBlock = &ShadowUniformBlock;

	for (ml::DrMdoSeamBaseChunk* BaseChunk : ActiveBaseChunks)
	{
		Work = BaseChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not BaseChunk->IsRender())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("base[%d]", BaseChunk->GetResourceIndex());

		ClearActiveSeamRenderState();

		BaseChunk->RenderShadow(InShadowObj, this);
	}

	Work = nullptr;
	ActiveShadowEtcUniformBlock = nullptr;
}

void ml::DrMdoCtlSeamBase::RenderBaseShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj)
{
	if (BaseShadowCacheTileBitmap & InShadowCacheObj->GetIdFlag())
	{
		return;
	}

	grlib::ImmediateUniformBlock ShadowUniformBlock;
	grlib::BufferWriter Writer(ShadowUniformBlock.Begin(sizeof(DirectX::XMFLOAT4X4)));

	Writer.Mat44Transpose(InShadowCacheObj->GetViewProjMatrix());
	ShadowUniformBlock.Flush();

	ActiveShadowEtcUniformBlock = &ShadowUniformBlock;

	bool bChunksLeft = false;

	for (ml::DrMdoSeamBaseChunk* BaseChunk : ActiveBaseChunks)
	{
		Work = BaseChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not BaseChunk->IsRender())
		{
			bChunksLeft = true;

			continue;
		}

		GRL_DRAW_SCOPE_V("base[%d]", BaseChunk->GetResourceIndex());

		ClearActiveSeamRenderState();

		if (not BaseChunk->RenderShadowCache(InShadowCacheObj, this))
		{
			bChunksLeft = true;
		}
	}

	Work = nullptr;
	ActiveShadowEtcUniformBlock = nullptr;

	if (not bChunksLeft)
	{
		BaseShadowCacheTileBitmap |= InShadowCacheObj->GetIdFlag();
	}
}

void ml::DrMdoCtlSeamBase::RenderBaseDepthPrepass()
{
	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_DepthPrepassBase))
	{
		return;
	}

	for (ml::DrMdoSeamBaseChunk* BaseChunk : ActiveBaseChunks)
	{
		Work = BaseChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not BaseChunk->IsRender())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("base[%d]", BaseChunk->GetResourceIndex());

		BaseChunk->BeginRender();
		ClearActiveSeamRenderState();

		uint32 RenderListCount = BaseChunk->GetRenderListCount(ml::DrMdoRenderPass_Opacity, true);

		for (uint32 i = 0; i < RenderListCount; ++i)
		{
			const ml::DrMdoSeamBaseChunkRenderListItem* RenderListItem = BaseChunk->GetRenderListHead(ml::DrMdoRenderPass_Opacity, i, true);

			do
			{
				const ml::bin::DrMdoModel* BinModel = &Work->BinModels[RenderListItem->ModelIndex];
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, RenderListItem->MeshIndex);

				if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness)
				{
					continue;
				}

				BaseChunk->SetActiveGeometryList(RenderListItem->GeometryDataIndex);
				RenderMeshDepth(BinMesh, false, BaseChunk->GetAlphaTable(), RenderListItem->AlphaTableIndex, ml::DrMdoRenderDepthPassType_Depth);
			}
			while (BaseChunk->IterRenderList(RenderListItem));
		}

		BaseChunk->EndRender();
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamBase::RenderBaseThickness(bool bInFirstPass)
{
	ml::DrMdoRenderDepthPassType PassType = bInFirstPass ? ml::DrMdoRenderDepthPassType_ThicknessFirst : ml::DrMdoRenderDepthPassType_ThicknessSecond;

	for (ml::DrMdoSeamBaseChunk* BaseChunk : ActiveBaseChunks)
	{
		Work = BaseChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not BaseChunk->IsRender())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("base[%d]", BaseChunk->GetResourceIndex());

		BaseChunk->BeginRender();
		ClearActiveSeamRenderState();

		uint32 RenderListCount = BaseChunk->GetRenderListCount(ml::DrMdoRenderPass_Thickness, true);

		for (uint32 i = 0; i < RenderListCount; ++i)
		{
			const ml::DrMdoSeamBaseChunkRenderListItem* RenderListItem = BaseChunk->GetRenderListHead(ml::DrMdoRenderPass_Thickness, i, true);

			do
			{
				const ml::bin::DrMdoModel* BinModel = &Work->BinModels[RenderListItem->ModelIndex];
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, RenderListItem->MeshIndex);

				if (not (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness))
				{
					continue;
				}

				BaseChunk->SetActiveGeometryList(RenderListItem->GeometryDataIndex);
				RenderMeshDepth(BinMesh, false, BaseChunk->GetAlphaTable(), RenderListItem->AlphaTableIndex, PassType);
			}
			while (BaseChunk->IterRenderList(RenderListItem));
		}

		BaseChunk->EndRender();
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamBase::RenderBasePass(ml::DrMdoRenderPass InPass)
{
	bool bIsOpacityPass = not mm::OneOf(InPass,
		ml::DrMdoRenderPass_Refraction,
		ml::DrMdoRenderPass_LightPrepass,
		ml::DrMdoRenderPass_Alpha,
		ml::DrMdoRenderPass_SpAlpha);

	for (ml::DrMdoSeamBaseChunk* BaseChunk : ActiveBaseChunks)
	{
		Work = BaseChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not BaseChunk->IsRender())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("base[%d]", BaseChunk->GetResourceIndex());

		BaseChunk->BeginRender();
		ClearActiveSeamRenderState();

		for (uint32 i = 0; i < 2; ++i)
		{
			bool bDepthPrepass = i == 1;
			uint32 RenderListCount = BaseChunk->GetRenderListCount(InPass, bDepthPrepass);

			for (uint32 j = 0; j < RenderListCount; ++j)
			{
				const ml::DrMdoSeamBaseChunkRenderListItem* RenderListItem = BaseChunk->GetRenderListHead(InPass, j, bDepthPrepass);
				const ml::bin::DrMdoModel* BinFirstModel = &Work->BinModels[RenderListItem->ModelIndex];
				const ml::bin::DrMdoMesh* BinFirstMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinFirstModel->MeshesOffset, RenderListItem->MeshIndex);

				if (bIsOpacityPass or Work->Materials[BinFirstMesh->MaterialIndex].GetAlpha() > 0)
				{
					BaseChunk->SetActiveGeometryList(RenderListItem->GeometryDataIndex);
					SetupMeshRender(BinFirstMesh, 0);

					if (InPass == ml::DrMdoRenderPass_Opacity)
					{
						BindMeshBillboard(BinFirstMesh);
						BindMeshOcclusion(BinFirstMesh);

						if (bDepthPrepass)
						{
							SetupMaterialDepthStencil(&Work->BinMaterials[BinFirstMesh->MaterialIndex], ml::DrMdoMaterialDepthStencilMode_OpacityTest);
						}
					}

					do
					{
						const ml::bin::DrMdoModel* BinModel = &Work->BinModels[RenderListItem->ModelIndex];
						const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, RenderListItem->MeshIndex);

						BaseChunk->SetActiveGeometryList(RenderListItem->GeometryDataIndex);
						Work->GeometryData->BindVertexData(BinMesh->VertexBufferIndex);
						DrawMesh(BinMesh, false);
					}
					while (BaseChunk->IterRenderList(RenderListItem));
				}
			}
		}

		BaseChunk->EndRender();
	}

	Work = nullptr;
}

ml::DrMdoSeamBaseChunk* ml::DrMdoCtlSeamBase::AllocBaseChunk()
{
	ml::DrMdoSeamBaseChunk* BaseChunk = FreeBaseChunks.PopFront();

	if (BaseChunk)
	{
		ActiveBaseChunks.Add(BaseChunk);
	}

	return BaseChunk;
}

void ml::DrMdoCtlSeamBase::FreeBaseChunk(ml::DrMdoSeamBaseChunk* InChunk)
{
	uint16 ResourceIndex = InChunk->GetResourceIndex();

	if (LoadedBaseChunksBitmap.Test(ResourceIndex))
	{
		LoadedBaseChunksBitmap.Clear(InChunk->GetResourceIndex());
		RenderedBaseChunksBitmap.Clear(InChunk->GetResourceIndex());
		--LoadedBaseChunkCount;
	}

	if (ml::DrMdoCtlMatWork* MatWork = InChunk->GetMatWork())
	{
		FinalizeSeamBaseMaterial(MatWork);
	}

	InChunk->FinalizeResource(ReadMemManager);

	ActiveBaseChunks.Remove(InChunk);
	FreeBaseChunks.Add(InChunk);
}

void ml::DrMdoCtlSeamBase::InitializeBaseChunk(ml::DrMdoSeamBaseChunk& InChunk)
{
	const ml::bin::DrMdoSeamBaseChunk* BinBaseChunk = mm::Cast<ml::bin::DrMdoSeamBaseChunk>(InChunk.GetReadBuffer()->Buffer);
	const ml::bin::DrMdoMaterialData* BinMaterialData = mm::Mem::Offset<ml::bin::DrMdoMaterialData>(BinBaseChunk, BinBaseChunk->MaterialDataOffset);
	const ml::bin::DrMdoGeometryData* BinGeometryData = nullptr;

	if (BinBaseChunk->GeometryDataOffset)
	{
		BinGeometryData = mm::Mem::Offset<ml::bin::DrMdoGeometryData>(BinBaseChunk, BinBaseChunk->GeometryDataOffset);
	}

	const ml::bin::DrMdoModelData* BinModelData = mm::Mem::Offset<ml::bin::DrMdoModelData>(BinBaseChunk, BinBaseChunk->ModelDataOffset);
	const void* BinShaderData = mm::Mem::Offset(BinBaseChunk, BinBaseChunk->ShaderDataOffset);

	InitializeSeamBaseMaterial(BinMaterialData, BinGeometryData, BinModelData, BinShaderData, nullptr, BinBaseChunk->TextureCount);

	if (BinBaseChunk->MaterialAnimDataOffset)
	{
		InitMaterialAnim(mm::Mem::Offset<ml::bin::DrMdoMaterialAnimData>(BinBaseChunk, BinBaseChunk->MaterialAnimDataOffset));
	}

	InChunk.Initialize(BinBaseChunk, Work, MatWorkBuffer, ModelUniformBlock);

	Work = nullptr;
	MatWorkBuffer = nullptr;

	LoadedBaseChunksBitmap.Set(InChunk.GetResourceIndex());
	LoadedBaseChunkCount++;

	if (ViewIndex == 0)
	{
		DrawManager->GetPixelManager().GetShadowCacheManager().SetUpdateTiles(UINT64_MAX);
	}

	BaseShadowCacheTileBitmap = 0;
}
