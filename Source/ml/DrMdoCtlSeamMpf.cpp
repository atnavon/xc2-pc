#include "DrMdoCtlSeamMpf.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoGeometryManager.h"
#include "DrMdoManager.h"
#include "DrMdoModelBinary.h"
#include "DrMdoMpfManager.h"
#include "DrMdoMpfRenderData.h"
#include "DrMdoSeamMpfBinary.h"
#include "DrMdoSeamMpfChunk.h"
#include "DrPixelManager.h"
#include "DrPostParams.h"

#include "grlib/State.h"

ml::DrMdoCtlSeamMpf::DrMdoCtlSeamMpf(uint8 InViewIndex)
	: ml::DrMdoCtlSeamInst(InViewIndex)
{
}

ml::DrMdoCtlSeamMpf::~DrMdoCtlSeamMpf()
{
}

void ml::DrMdoCtlSeamMpf::FinalizeMpf()
{
	ml::DrMdoSeamMpfChunk* MpfChunk = ActiveMpfChunks.GetHead();

	while (MpfChunk)
	{
		ml::DrMdoSeamMpfChunk* NextMpfChunk = ActiveMpfChunks.GetNext(MpfChunk);

		FreeMpfChunk(MpfChunk);
		MpfChunk = NextMpfChunk;
	}
}

void ml::DrMdoCtlSeamMpf::UpdateMpf()
{
	UpdateMpfRead();

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen))
	{
		UpdateMpfRenderLists();
	}
}

void ml::DrMdoCtlSeamMpf::UpdateMpfRead()
{
	float ReleaseDistance;

	if (ReadManager.GetExtraReadPosCount() > 0 or SeamFlags.Test(ml::DrMdoCtlSeamFlag_CameraPosReset))
	{
		ReleaseDistance = 40.5f;
	}
	else
	{
		ReleaseDistance = 60.0f;
	}

	ReleaseDistance *= DrawManager->GetPostParams().MpfDistanceScale;

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	bool bUnload = SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen) or ReleaseFrameCounter >= 3;

	ml::DrMdoSeamMpfChunk* MpfChunk = ActiveMpfChunks.GetHead();

	while (MpfChunk)
	{
		ml::DrMdoSeamMpfChunk* NextMpfChunk = ActiveMpfChunks.GetNext(MpfChunk);

		if (MpfChunk->Update(ViewManager, ReadManager, bUnload, ReleaseDistance))
		{
			FreeMpfChunk(MpfChunk);
		}

		MpfChunk = NextMpfChunk;
	}

	UpdateMpfReadRequests();
}

void ml::DrMdoCtlSeamMpf::UpdateMpfRenderLists()
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();

	for (ml::DrMdoSeamMpfChunk* MpfChunk : ActiveMpfChunks)
	{
		Work = MpfChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		ml::DrMdoRenderFlags ChunkRenderFlags = MpfChunk->UpdateRender(ViewManager, ReadManager, ReadMemManager, Speed * DrawManager->GetSpeed(), InstanceBuffer);

		if (ChunkRenderFlags)
		{
			RenderFlags.Set(ChunkRenderFlags);
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_Mpf);
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_DepthPrepass);

			DrawManager->GetModelManager().GetMpfManager()->SetUpdateWind();

			UpdateMpfMaterialUniformBlocks();
		}
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamMpf::UpdateMpfReadRequests()
{
	if (LoadedMpfChunkCount > 2)
	{
		return;
	}

	if (SeamFlags.TestAny(ml::DrMdoCtlSeamFlag_ReadQueueFull, ml::DrMdoCtlSeamFlag_ReadOff, ml::DrMdoCtlSeamFlag_OffScreen))
	{
		return;
	}

	for (uint32 i = 0; i < ReadManager.GetReadPosCount(); ++i)
	{
		if (UpdateMpfReadRequests(ReadManager.GetReadPos(i)))
		{
			return;
		}
	}
}

bool ml::DrMdoCtlSeamMpf::UpdateMpfReadRequests(const mm::Vec3& InReadPos)
{
	bool bAnyRequested = false;

	for (uint32 i = 0; i < BinSeamData->MpfChunkResourceCount; ++i)
	{
		if (LoadedMpfChunksBitmap.Test(i))
		{
			continue;
		}

		const ml::bin::DrMdoSeamMpfChunkResource* BinMpfChunkResource = mm::Mem::Offset<ml::bin::DrMdoSeamMpfChunkResource>(BinSeamData, BinSeamData->MpfChunkResourcesOffset, i);

		if (DrawManager->IsPartIdHide(BinMpfChunkResource->PartId))
		{
			continue;
		}

		if (not mm::Vec3::IsWithin(InReadPos, BinMpfChunkResource->BoundsMin, BinMpfChunkResource->BoundsMax, 40.0f * DrawManager->GetPostParams().MpfDistanceScale))
		{
			continue;
		}

		ReadManager.RequestRead_MpfChunk(i);
		bAnyRequested = true;
	}

	return bAnyRequested;
}

void ml::DrMdoCtlSeamMpf::RenderMpfDepthPrepass()
{
	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_Mpf))
	{
		return;
	}

	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	DrawManager->GetPixelManager().SetColorTargets(ml::DrPixelGBufferColorTargetFlag_Base);

	APCache.SetCull(ml::DrAPCull_None);

	for (ml::DrMdoSeamMpfChunk* MpfChunk : ActiveMpfChunks)
	{
		Work = MpfChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not MpfChunk->GetRenderObjectCount())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("mpf[%d]", MpfChunk->GetResourceIndex());

		ClearActiveRenderState();

		uint32 ObjectCount = MpfChunk->GetObjectCount();

		for (uint32 i = 0; i < ObjectCount; ++i)
		{
			const ml::DrMdoMpfObjectRenderData& ObjectRenderData = MpfChunk->GetObjectRenderData(i);

			if (not ObjectRenderData.InstanceCount)
			{
				continue;
			}

			const ml::bin::DrMdoModel* BinModel = &Work->BinModels[i];

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, j);

				RenderMeshDepthMpf(BinMesh, ObjectRenderData, InstanceBuffer);
			}
		}
	}

	Work = nullptr;

	APCache.SetBlend(ml::DrAPBlend_None);
}

void ml::DrMdoCtlSeamMpf::RenderMpf()
{
	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_Mpf))
	{
		return;
	}

	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	DrawManager->GetPixelManager().SetColorTargets(ml::DrPixelGBufferColorTargetFlag_Base);

	APCache.SetCull(ml::DrAPCull_None);
	APCache.SetBlend(ml::DrAPBlend_None);
	APCache.SetDepthStencil(ml::DrAPDepthTest_Equal, ml::DrAPDepthWrite_Disabled, ml::DrAPStencilMode_Write, ml::DrStencilFlag_Mpf | ml::DrStencilFlag_AmbientOcclusion);

	for (ml::DrMdoSeamMpfChunk* MpfChunk : ActiveMpfChunks)
	{
		Work = MpfChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not MpfChunk->GetRenderObjectCount())
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("mpf[%d]", MpfChunk->GetResourceIndex());

		ClearActiveRenderState();

		uint32 ObjectCount = MpfChunk->GetObjectCount();

		for (uint32 i = 0; i < ObjectCount; ++i)
		{
			const ml::DrMdoMpfObjectRenderData& ObjectRenderData = MpfChunk->GetObjectRenderData(i);

			if (not ObjectRenderData.InstanceCount)
			{
				continue;
			}

			const ml::bin::DrMdoModel* BinModel = &Work->BinModels[i];

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, j);

				RenderMeshMpf(BinMesh, ObjectRenderData, InstanceBuffer);
			}
		}
	}

	Work = nullptr;

	APCache.SetBlend(ml::DrAPBlend_None);
}

ml::DrMdoSeamMpfChunk* ml::DrMdoCtlSeamMpf::AllocMpfChunk()
{
	ml::DrMdoSeamMpfChunk* MpfChunk = FreeMpfChunks.PopFront();

	if (MpfChunk)
	{
		ActiveMpfChunks.Add(MpfChunk);
	}

	return MpfChunk;
}

void ml::DrMdoCtlSeamMpf::FreeMpfChunk(ml::DrMdoSeamMpfChunk* InChunk)
{
	uint16 ResourceIndex = InChunk->GetResourceIndex();

	if (LoadedMpfChunksBitmap.Test(ResourceIndex))
	{
		LoadedMpfChunksBitmap.Clear(ResourceIndex);
		--LoadedMpfChunkCount;
	}

	if (ml::DrMdoCtlMatWork* MatWork = InChunk->GetMatWork())
	{
		FinalizeSeamMpfMaterial(MatWork);
	}

	InChunk->FinalizeResource(ReadMemManager);

	ActiveMpfChunks.Remove(InChunk);
	FreeMpfChunks.Add(InChunk);
}

void ml::DrMdoCtlSeamMpf::InitializeMpfChunk(ml::DrMdoSeamMpfChunk& InChunk)
{
	const ml::bin::DrMdoSeamMpfChunk* BinMpfChunk = mm::Cast<ml::bin::DrMdoSeamMpfChunk>(InChunk.GetReadBuffer()->Buffer);
	const ml::bin::DrMdoMpfMaterialData* BinMaterialData = mm::Mem::Offset<ml::bin::DrMdoMpfMaterialData>(BinMpfChunk, BinMpfChunk->MaterialDataOffset);
	const ml::bin::DrMdoGeometryData* BinGeometryData = mm::Mem::Offset<ml::bin::DrMdoGeometryData>(BinMpfChunk, BinMpfChunk->GeometryDataOffset);
	const ml::bin::DrMdoModelData* BinModelData = mm::Mem::Offset<ml::bin::DrMdoModelData>(BinMpfChunk, BinMpfChunk->ModelDataOffset);
	const ml::bin::DrMdoTextureData* BinTextureData = mm::Mem::Offset<ml::bin::DrMdoTextureData>(BinMpfChunk, BinMpfChunk->TextureDataOffset);

	InitializeSeamMpfMaterial(BinMaterialData, BinGeometryData, BinModelData, BinTextureData);

	InChunk.Initialize(BinMpfChunk, Work, MatWorkBuffer, DrawManager->GetModelManager().GetMpfManager());

	Work = nullptr;
	MatWorkBuffer = nullptr;

	LoadedMpfChunksBitmap.Set(InChunk.GetResourceIndex());
	LoadedMpfChunkCount++;
}
