#include "DrMdoCtlSeamInst.h"

#include "DrCalcManager.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoGeometryData.h"
#include "DrMdoGeometryManager.h"
#include "DrMdoManager.h"
#include "DrMdoMaterial.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoPosNodeAnim.h"
#include "DrMdoPosOcclusionData.h"
#include "DrMdoSeamGeometryList.h"
#include "DrMdoSeamInstBinary.h"
#include "DrMdoSeamInstChunk.h"
#include "DrPixelManager.h"
#include "DrPixelShadowCacheManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/ImmediateUniformBlock.h"

ml::DrMdoCtlSeamInst::DrMdoCtlSeamInst(uint8 InViewIndex)
	: ml::DrMdoCtlSeamBase(InViewIndex)
{
}

ml::DrMdoCtlSeamInst::~DrMdoCtlSeamInst()
{
}

void ml::DrMdoCtlSeamInst::FinalizeInst()
{
	ml::DrMdoSeamInstChunk* InstChunk = ActiveInstChunks.GetHead();

	while (InstChunk)
	{
		ml::DrMdoSeamInstChunk* NextInstChunk = ActiveInstChunks.GetNext(InstChunk);

		FreeInstChunk(InstChunk);
		InstChunk = NextInstChunk;
	}
}

void ml::DrMdoCtlSeamInst::UpdateInst()
{
	UpdateInstRead();

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen))
	{
		UpdateInstRenderLists();
		UpdateInstRenderFlags();
	}
}

void ml::DrMdoCtlSeamInst::UpdateInstRead()
{
	float ReleaseDistance;

	if (ReadManager.GetExtraReadPosCount() > 0 or SeamFlags.Test(ml::DrMdoCtlSeamFlag_CameraPosReset))
	{
		ReleaseDistance = 0.5f;
	}
	else
	{
		ReleaseDistance = 20.0f;
	}

	bool bUnload = SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen) or ReleaseFrameCounter >= 3;

	ml::DrMdoSeamInstChunk* InstChunk = ActiveInstChunks.GetHead();

	while (InstChunk)
	{
		ml::DrMdoSeamInstChunk* NextInstChunk = ActiveInstChunks.GetNext(InstChunk);

		if (InstChunk->Update(ReadManager, bUnload, ReleaseDistance))
		{
			FreeInstChunk(InstChunk);
		}

		InstChunk = NextInstChunk;
	}

	UpdateInstReadRequests();
}

void ml::DrMdoCtlSeamInst::UpdateInstRenderLists()
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	const ml::DrCalcClipManager& ClipManager = DrawManager->GetCalcManager().GetClipManager();

	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		Work = InstChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (InstChunk->UpdateRender(
			ViewManager, ClipManager, ReadManager, ReadMemManager, InstPartData,
			Speed * DrawManager->GetSpeed(),
			DrawManager->GetSeamInstForcedDepthPrepassDistance(),
			DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer(),
			GeometryListResourceTable, GeometryListsBuffer,
			TextureListResourceTable, TextureListsBuffer,
			TextureResourceTable, TexturesBuffer,
			not SeamFlags.Test(ml::DrMdoCtlSeamFlag_SkipHighResTextures)))
		{
			UpdateFirstCallbacks();
			UpdateCallbacks(InstChunk->GetMaterialRenderBitmap());
			UpdateMaterialAnim(Speed * DrawManager->GetSpeed(), InstChunk->GetMaterialRenderBitmap(), nullptr);
			UpdateTimers(&InstChunk->GetMaterialRenderBitmap());
			UpdateMaterialUniformBlocks(InstChunk->GetMaterialRenderBitmap());
		}

		if (InstChunk->GetDepthPrepassInstanceCount() > 0 and DrawManager->IsSeparateDepthPrepassEnabled())
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_DepthPrepass);
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_DepthPrepassInst);
		}

		if (InstChunk->GetNodeAnimRenderListEntryCount() > 0 or InstChunk->IsInstanceAnimShadow())
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_InstShadowAnimation);
		}
	}

	InstShadowCacheReadUpdateFrameCounter++;

	if (InstShadowCacheReadUpdateFrameCounter >= 2)
	{
		uint64 TileIdFlag = 1ULL << InstShadowCacheReadUpdateTileId;

		if (ViewIndex == 0 and not (InstShadowCacheTileBitmap & TileIdFlag))
		{
			DrawManager->GetPixelManager().GetShadowCacheManager().SetUpdateTiles(TileIdFlag);
		}

		InstShadowCacheReadUpdateTileId = (InstShadowCacheReadUpdateTileId + 1) % (ml::SCACHE_TABLE_COUNT * ml::SCACHE_TILE_COUNT);
		InstShadowCacheReadUpdateFrameCounter = 0;
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamInst::UpdateInstRenderFlags()
{
	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		if (InstChunk->GetRenderInstanceCount() and InstChunk->IsRender())
		{
			RenderFlags.Set(InstChunk->UpdateRenderFlags());
		}
	}
}

void ml::DrMdoCtlSeamInst::UpdateInstReadRequests()
{
	if (LoadedInstChunkCount > 25)
	{
		return;
	}

	if (SeamFlags.TestAny(ml::DrMdoCtlSeamFlag_ReadQueueFull, ml::DrMdoCtlSeamFlag_ReadOff, ml::DrMdoCtlSeamFlag_OffScreen))
	{
		return;
	}

	for (uint32 i = 0; i < ReadManager.GetReadPosCount(); ++i)
	{
		if (UpdateInstReadRequests(ReadManager.GetReadPos(i)))
		{
			return;
		}
	}
}

bool ml::DrMdoCtlSeamInst::UpdateInstReadRequests(const mm::Vec3& InReadPos)
{
	bool bAnyRequested = false;

	for (uint32 i = 0; i < BinSeamData->InstChunkResourceCount; ++i)
	{
		if (LoadedInstChunksBitmap.Test(i))
		{
			continue;
		}

		const ml::bin::DrMdoSeamInstChunkResource* BinInstChunkResource = mm::Mem::Offset<ml::bin::DrMdoSeamInstChunkResource>(BinSeamData, BinSeamData->InstChunkResourcesOffset, i);

		if (ml::DrManager::Get().IsPartIdHide(BinInstChunkResource->PartId))
		{
			continue;
		}

		if (not mm::Vec3::IsWithin(InReadPos, BinInstChunkResource->BoundsMin, BinInstChunkResource->BoundsMax, BinInstChunkResource->ReadDistance))
		{
			continue;
		}

		ReadManager.RequestRead_InstChunk(i);

		bAnyRequested = true;
	}

	return bAnyRequested;
}

void ml::DrMdoCtlSeamInst::RenderInstShadow(ml::DrPixelShadowObj* InShadowObj)
{
	ClearActiveSeamRenderState();

	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		Work = InstChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not InstChunk->IsRender())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("inst[%d]", InstChunk->GetResourceIndex());

		InstChunk->RenderShadow(InShadowObj, this);
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamInst::UpdateInstShadowCache(uint64 InDirtyTileBitmap)
{
	InstShadowCacheTileBitmap &= ~InDirtyTileBitmap;

	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		if (InstChunk->GetMatWork())
		{
			InstChunk->UpdateShadowCache(InDirtyTileBitmap);
		}
	}
}

void ml::DrMdoCtlSeamInst::RenderInstShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj)
{
	if (InstShadowCacheTileBitmap & InShadowCacheObj->GetIdFlag())
	{
		return;
	}

	ClearActiveSeamRenderState();

	bool bChunksLeft = false;

	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		Work = InstChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not InstChunk->IsRender())
		{
			bChunksLeft = true;

			continue;
		}

		GRL_DRAW_SCOPE_V("inst[%d]", InstChunk->GetResourceIndex());

		if (not InstChunk->RenderShadowCache(InShadowCacheObj, this))
		{
			bChunksLeft = true;
		}
	}

	Work = nullptr;

	if (not bChunksLeft)
	{
		InstShadowCacheTileBitmap |= InShadowCacheObj->GetIdFlag();
	}
}

void ml::DrMdoCtlSeamInst::RenderInstOcclusion()
{
	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		Work = InstChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		InstChunk->RenderOcclusion();
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamInst::RenderInstShadowCacheAdd(uint32 InTableIndex)
{
	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_InstShadowAnimation))
	{
		return;
	}

	ClearActiveSeamRenderState();

	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		Work = InstChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not InstChunk->IsRender())
		{
			continue;
		}

		InstChunk->RenderShadowCacheAdd(InTableIndex, this, InstPartData);
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamInst::RenderInstDepthPrepass()
{
	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_DepthPrepassInst))
	{
		return;
	}

	uint32 InstanceSize = ml::DrMdoCtlMat::GetInstanceSize();

	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		Work = InstChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not InstChunk->IsRender())
		{
			continue;
		}

		if (not InstChunk->GetDepthPrepassInstanceCount())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("inst[%d]", InstChunk->GetResourceIndex());

		for (uint32 i = 0; i < InstChunk->GetRenderListEntryCount(); ++i)
		{
			const ml::DrMdoSeamInstRenderListEntry& Entry = InstChunk->GetRenderListEntry(i);

			uint32 DepthPrepassInstanceCount = Entry.InstanceCount - Entry.NonDepthPrepassInstanceCount;

			if (not DepthPrepassInstanceCount)
			{
				continue;
			}

			uint32 OpacityInstanceCount = DepthPrepassInstanceCount - Entry.AlphaInstanceCount;
			uint32 InstanceBufferOffset = Entry.InstanceBufferOffset + InstanceSize * Entry.NonDepthPrepassInstanceCount;

			const ml::bin::DrMdoModel* BinModel = &Work->BinModels[Entry.ModelIndex];

			Work->GeometryData = GeometryListsBuffer[GeometryListResourceTable[Entry.GeometryListResourceIndex] - 1].GetGeometryData();

			ClearActiveRenderState();

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, j);

				if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness)
				{
					continue;
				}

				if (Work->Materials[BinMesh->MaterialIndex].GetAlpha() <= 0.0f)
				{
					continue;
				}

				if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_NodeAnim)
				{
					continue;
				}

				if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Depth)
				{
					RenderMeshDepthInstanced(BinMesh, InstanceBufferOffset, InstanceSize, OpacityInstanceCount, Entry.AlphaInstanceCount, Entry.LodBlendInstanceCount, Entry.bMaskedLodBlend, ml::DrMdoRenderDepthPassType_Depth);
				}
				else if ((BinMesh->Flags & ml::bin::DrMdoMeshFlag_Billboard) and (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Opacity))
				{
					RenderMeshBillboardDepthInstanced(BinMesh, InstanceBufferOffset, InstanceSize, OpacityInstanceCount, Entry.AlphaInstanceCount, Entry.LodBlendInstanceCount, ml::DrMdoRenderDepthPassType_Depth);
				}
			}
		}

		Work->GeometryData = nullptr;
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamInst::RenderInstThickness(bool bInFirstPass)
{
	ml::DrMdoRenderDepthPassType PassType = bInFirstPass ? ml::DrMdoRenderDepthPassType_ThicknessFirst : ml::DrMdoRenderDepthPassType_ThicknessSecond;
	uint32 InstanceSize = ml::DrMdoCtlMat::GetInstanceSize();

	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		Work = InstChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not InstChunk->IsRender())
		{
			continue;
		}

		if (not InstChunk->IsRenderThickness())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("inst[%d]", InstChunk->GetResourceIndex());

		for (uint32 i = 0; i < InstChunk->GetRenderListEntryCount(); ++i)
		{
			const ml::DrMdoSeamInstRenderListEntry& Entry = InstChunk->GetRenderListEntry(i);

			if (not Entry.InstanceCount)
			{
				continue;
			}

			const ml::bin::DrMdoModel* BinModel = &Work->BinModels[Entry.ModelIndex];

			Work->GeometryData = GeometryListsBuffer[GeometryListResourceTable[Entry.GeometryListResourceIndex] - 1].GetGeometryData();

			ClearActiveRenderState();

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, j);

				if (not (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness))
				{
					continue;
				}

				if (Work->Materials[BinMesh->MaterialIndex].GetAlpha() <= 0.0f)
				{
					continue;
				}

				if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_NodeAnim)
				{
					continue;
				}

				if (not (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Depth))
				{
					continue;
				}

				RenderMeshDepthInstanced(BinMesh, Entry.InstanceBufferOffset, InstanceSize, Entry.InstanceCount, 0, 0, false, PassType);
			}
		}

		Work->GeometryData = nullptr;
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamInst::RenderInstPass(ml::DrMdoRenderPass InPass)
{
	uint32 InstanceSize = ml::DrMdoCtlMat::GetInstanceSize();

	static constexpr const ml::bin::DrMdoMeshRenderFlags PassToMeshRenderFlagTable[] =
	{
		ml::bin::DrMdoMeshRenderFlag_Opacity,
		ml::bin::DrMdoMeshRenderFlag_GBufferLast,
		ml::bin::DrMdoMeshRenderFlag_Refraction,
		ml::bin::DrMdoMeshRenderFlag_LightPrepass,
		ml::bin::DrMdoMeshRenderFlag_Alpha,
		ml::bin::DrMdoMeshRenderFlag_SpAlpha,
		ml::bin::DrMdoMeshRenderFlag_Shadow,
		ml::bin::DrMdoMeshRenderFlag_None,
	};

	for (ml::DrMdoSeamInstChunk* InstChunk : ActiveInstChunks)
	{
		Work = InstChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not InstChunk->GetRenderInstanceCount() or not InstChunk->IsRender())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("inst[%d]", InstChunk->GetResourceIndex());

		for (uint32 i = 0; i < InstChunk->GetRenderListEntryCount(); ++i)
		{
			const ml::DrMdoSeamInstRenderListEntry& Entry = InstChunk->GetRenderListEntry(i);
			const ml::bin::DrMdoModel* BinModel = &Work->BinModels[Entry.ModelIndex];
			ml::DrMdoRenderInstanceDepthStencilMode DepthStencilMode = ml::DrMdoRenderInstanceDepthStencilMode_None;

			if (InPass == ml::DrMdoRenderPass_GBufferLast or Entry.bMaskedLodBlend)
			{
				DepthStencilMode = ml::DrMdoRenderInstanceDepthStencilMode_EqualLodBlend;
			}
			else
			{
				DepthStencilMode = ml::DrMdoRenderInstanceDepthStencilMode_Equal;
			}

			Work->GeometryData = GeometryListsBuffer[GeometryListResourceTable[Entry.GeometryListResourceIndex] - 1].GetGeometryData();

			ClearActiveRenderState();

			uint32 InstanceMoveEtcBufferIndex = NO_INDEX;

			if (BinModel->OcclusionVolumeCount > 0)
			{
				Work->InstanceOcclusionData->SetEtcBufferIndex(Entry.OcclusionEtcBufferIndex);
			}

			if (BinModel->Flags & ml::bin::DrMdoModelFlag_NodeAnim)
			{
				Work->NodeAnimData->SetEtcBufferIndex(Entry.NodeAnimEtcBufferIndex);
			}

			if (BinModel->Flags & ml::bin::DrMdoModelFlag_InstanceMove)
			{
				InstanceMoveEtcBufferIndex = Entry.InstanceMoveEtcBufferIndex;
			}

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, j);

				if (not (BinMesh->RenderFlags & PassToMeshRenderFlagTable[InPass]))
				{
					continue;
				}

				if (Work->Materials[BinMesh->MaterialIndex].GetAlpha() <= 0)
				{
					continue;
				}

				if (InPass > ml::DrMdoRenderPass_LightPrepass or InPass == ml::DrMdoRenderPass_Refraction)
				{
					uint32 InstanceCount = Entry.InstanceCount - Entry.LodBlendInstanceCount;

					if (InstanceCount)
					{
						RenderMeshInstanced(BinMesh, Entry.InstanceBufferOffset, InstanceSize, Entry.InstanceCount - Entry.LodBlendInstanceCount, Entry.NonDepthPrepassInstanceCount, Entry.AlphaInstanceCount - Entry.LodBlendInstanceCount, 0, ml::DrMdoRenderInstanceDepthStencilMode_None, InstanceMoveEtcBufferIndex);
					}
				}
				else if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_GBufferBlend)
				{
					uint32 OpacityInstanceCount = Entry.InstanceCount - Entry.AlphaInstanceCount;
					uint32 NonLodBlendAlphaInstanceCount = Entry.AlphaInstanceCount - Entry.LodBlendInstanceCount;

					if (OpacityInstanceCount)
					{
						ClearActiveSeamRenderState();

						ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_GBufferLast;

						RenderMeshInstancedGBufferBlend(BinMesh, Entry.InstanceBufferOffset, InstanceSize, OpacityInstanceCount, InstanceMoveEtcBufferIndex);
					}

					if (NonLodBlendAlphaInstanceCount)
					{
						ClearActiveSeamRenderState();

						ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_GBufferBlend;

						RenderMeshInstancedGBufferBlend(BinMesh, Entry.InstanceBufferOffset + InstanceSize * OpacityInstanceCount, InstanceSize, NonLodBlendAlphaInstanceCount, InstanceMoveEtcBufferIndex);
					}

					if (Entry.LodBlendInstanceCount)
					{
						ClearActiveSeamRenderState();

						ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_GBufferBlend;
						RenderFlags.Set(ml::DrMdoRenderFlag_GBufferBlend);

						RenderMeshInstancedGBufferBlend(BinMesh, Entry.InstanceBufferOffset + InstanceSize * (Entry.InstanceCount - Entry.LodBlendInstanceCount), InstanceSize, Entry.LodBlendInstanceCount, InstanceMoveEtcBufferIndex);

						RenderFlags.Clear(ml::DrMdoRenderFlag_GBufferBlend);
					}

					ClearActiveSeamRenderState();

					ActiveRenderTechnique = ml::bin::DrMdoTechniqueType_GBufferLast;
				}
				else if ((BinMesh->Flags & ml::bin::DrMdoMeshFlag_NodeAnim) or (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness))
				{
					RenderMeshInstanced(BinMesh, Entry.InstanceBufferOffset, InstanceSize, Entry.InstanceCount, Entry.InstanceCount, 0, 0, ml::DrMdoRenderInstanceDepthStencilMode_None, InstanceMoveEtcBufferIndex);
				}
				else
				{
					RenderMeshInstanced(BinMesh, Entry.InstanceBufferOffset, InstanceSize, Entry.InstanceCount, Entry.NonDepthPrepassInstanceCount, Entry.AlphaInstanceCount, Entry.LodBlendInstanceCount, DepthStencilMode, InstanceMoveEtcBufferIndex);
				}
			}
		}

		Work->GeometryData = nullptr;
	}
}

void ml::DrMdoCtlSeamInst::RenderInstModelShadowCache(const ml::bin::DrMdoModel* InBinModel, const mm::Mat44& InWorldViewProjMatrix, uint32 InGeometryListResourceIndex)
{
	Work->GeometryData = GeometryListsBuffer[GeometryListResourceTable[InGeometryListResourceIndex] - 1].GetGeometryData();
	Work->GeometryData->ClearBoundVertexData();

	grlib::ImmediateUniformBlock ShadowUniformBlock;
	grlib::BufferWriter Writer(ShadowUniformBlock.Begin(sizeof(DirectX::XMFLOAT4X4)));

	Writer.Mat44Transpose(InWorldViewProjMatrix);
	ShadowUniformBlock.Flush();

	ActiveShadowEtcUniformBlock = &ShadowUniformBlock;

	RenderModelShadow(InBinModel);
	RenderModelShadowAlphaTest(InBinModel);

	ActiveShadowEtcUniformBlock = nullptr;
}

void ml::DrMdoCtlSeamInst::RenderInstModelShadowCacheNodeAnim(const ml::bin::DrMdoModel* InBinModel, uint32 InGeometryListResourceIndex, uint32 InInstanceOffset, uint32 InInstanceCount, grlib::Buffer2* InShadowUniformBlock)
{
	Work->GeometryData = GeometryListsBuffer[GeometryListResourceTable[InGeometryListResourceIndex] - 1].GetGeometryData();
	Work->GeometryData->ClearBoundVertexData();

	ActiveShadowUniformBlock = InShadowUniformBlock;

	RenderModelShadowNodeAnim(InBinModel, InInstanceOffset, ml::DrMdoCtlMat::GetInstanceSize(), InInstanceCount);

	ActiveShadowUniformBlock = nullptr;
}

ml::DrMdoSeamInstChunk* ml::DrMdoCtlSeamInst::AllocInstChunk()
{
	ml::DrMdoSeamInstChunk* InstChunk = FreeInstChunks.PopFront();

	if (InstChunk)
	{
		ActiveInstChunks.Add(InstChunk);
	}

	return InstChunk;
}

void ml::DrMdoCtlSeamInst::FreeInstChunk(ml::DrMdoSeamInstChunk* InChunk)
{
	uint16 ResourceIndex = InChunk->GetResourceIndex();

	if (LoadedInstChunksBitmap.Test(ResourceIndex))
	{
		LoadedInstChunksBitmap.Clear(ResourceIndex);
		--LoadedInstChunkCount;
	}

	if (ml::DrMdoCtlMatWork* MatWork = InChunk->GetMatWork())
	{
		FinalizeSeamInstMaterial(MatWork);
	}

	InChunk->FinalizeResource(ReadMemManager);

	ActiveInstChunks.Remove(InChunk);
	FreeInstChunks.Add(InChunk);
}

void ml::DrMdoCtlSeamInst::InitializeInstChunk(ml::DrMdoSeamInstChunk& InChunk)
{
	const ml::bin::DrMdoSeamInstChunk* BinInstChunk = mm::Cast<ml::bin::DrMdoSeamInstChunk>(InChunk.GetReadBuffer()->Buffer);
	const ml::bin::DrMdoMaterialData* BinMaterialData = mm::Mem::Offset<ml::bin::DrMdoMaterialData>(BinInstChunk, BinInstChunk->MaterialDataOffset);
	const ml::bin::DrMdoModelData* BinModelData = mm::Mem::Offset<ml::bin::DrMdoModelData>(BinInstChunk, BinInstChunk->ModelDataOffset);
	const void* BinShaderData = mm::Mem::Offset(BinInstChunk, BinInstChunk->ShaderDataOffset);

	InitializeSeamInstMaterial(BinMaterialData, BinModelData, BinShaderData, nullptr, BinInstChunk->TextureCount);

	if (BinInstChunk->MaterialAnimDataOffset)
	{
		InitMaterialAnim(mm::Mem::Offset<ml::bin::DrMdoMaterialAnimData>(BinInstChunk, BinInstChunk->MaterialAnimDataOffset));
	}

	InChunk.Initialize(BinInstChunk, Work, MatWorkBuffer, ModelUniformBlock, LodFadeInstanceManager, InstPartData);

	Work = nullptr;
	MatWorkBuffer = nullptr;

	LoadedInstChunksBitmap.Set(InChunk.GetResourceIndex());
	LoadedInstChunkCount++;

	if (ViewIndex == 0)
	{
		DrawManager->GetPixelManager().GetShadowCacheManager().SetUpdateTiles(UINT64_MAX);
	}

	InstShadowCacheTileBitmap = 0;
}
