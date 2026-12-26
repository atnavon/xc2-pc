#include "DrMdoCtlSeamEnv.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoMaterial.h"
#include "DrMdoModelBinary.h"
#include "DrMdoSeamEnvBinary.h"
#include "DrMdoSeamEnvChunk.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjVolume.h"

ml::DrMdoCtlSeamEnv::DrMdoCtlSeamEnv(uint8 InViewIndex)
	: ml::DrMdoCtlSeam(InViewIndex)
{
}

ml::DrMdoCtlSeamEnv::~DrMdoCtlSeamEnv()
{
}

void ml::DrMdoCtlSeamEnv::FinalizeEnv()
{
	ml::DrMdoSeamEnvChunk* EnvChunk = ActiveEnvChunks.GetHead();

	while (EnvChunk)
	{
		ml::DrMdoSeamEnvChunk* NextEnvChunk = ActiveEnvChunks.GetNext(EnvChunk);

		FreeEnvChunk(EnvChunk);
		EnvChunk = NextEnvChunk;
	}
}

void ml::DrMdoCtlSeamEnv::UpdateEnv()
{
	UpdateEnvRead();

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen))
	{
		UpdateEnvRenderLists();
	}
}

void ml::DrMdoCtlSeamEnv::UpdateEnvRead()
{
	bool bUnload = SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen) or ReleaseFrameCounter >= 3;

	ml::DrMdoSeamEnvChunk* EnvChunk = ActiveEnvChunks.GetHead();

	while (EnvChunk)
	{
		ml::DrMdoSeamEnvChunk* NextEnvChunk = ActiveEnvChunks.GetNext(EnvChunk);

		if (EnvChunk->Update(bUnload))
		{
			FreeEnvChunk(EnvChunk);
		}

		EnvChunk = NextEnvChunk;
	}

	UpdateEnvReadRequests();
}

void ml::DrMdoCtlSeamEnv::UpdateEnvRenderLists()
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	for (ml::DrMdoSeamEnvChunk* EnvChunk : ActiveEnvChunks)
	{
		Work = EnvChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		RenderFlags.Set(EnvChunk->GetRenderFlags());

		if (EnvChunk->GetRenderFlags().Test(ml::DrMdoRenderFlag_Volume))
		{
			DrawManager->GetPixelManager().GetPostManager().GetVolume().SetVolumePosition(ViewManager.GetCameraPos() + EnvChunk->GetVolumePos());
		}

		UpdateMaterialAnimFirst(Speed * DrawManager->GetSpeed(), nullptr);
		UpdateTimers(nullptr);

		mm::Bitmap32& MaterialRenderBitmap = EnvChunk->GetMaterialRenderBitmap();

		MaterialRenderBitmap.Clear();

		for (uint32 i = 0; i < Work->MaterialCount; ++i)
		{
			if (Work->Materials[i].GetAlpha() > 0.0f)
			{
				MaterialRenderBitmap.Set(i);
			}
		}

		UpdateMaterialAnimLast(Speed * DrawManager->GetSpeed(), MaterialRenderBitmap, nullptr);
		UpdateFirstCallbacks();
		UpdateCallbacks(MaterialRenderBitmap);
		UpdateMaterialUniformBlocks(MaterialRenderBitmap);
	}

	Work = nullptr;
}

void ml::DrMdoCtlSeamEnv::UpdateEnvReadRequests()
{
	if (LoadedEnvChunkCount > 0)
	{
		return;
	}

	if (SeamFlags.TestAny(ml::DrMdoCtlSeamFlag_ReadQueueFull, ml::DrMdoCtlSeamFlag_ReadOff, ml::DrMdoCtlSeamFlag_OffScreen))
	{
		return;
	}

	for (uint32 i = 0; i < BinSeamData->EnvChunkResourceCount; ++i)
	{
		if (not LoadedEnvChunksBitmap.Test(i))
		{
			ReadManager.RequestRead_EnvChunk(i);
		}
	}
}

void ml::DrMdoCtlSeamEnv::RenderEnvPass(ml::DrMdoRenderPass InPass)
{
	static ml::DrMdoRenderFlag PassToRenderFlagTable[] =
	{
		ml::DrMdoRenderFlag_Opacity,
		ml::DrMdoRenderFlag_GBufferLast,
		ml::DrMdoRenderFlag_Refraction,
		ml::DrMdoRenderFlag_LightPrepass,
		ml::DrMdoRenderFlag_Alpha,
		ml::DrMdoRenderFlag_SpAlpha,
		ml::DrMdoRenderFlag_Opacity,
		ml::DrMdoRenderFlag_Thickness,
	};

	static ml::bin::DrMdoMeshRenderFlags PassToMeshRenderFlagTable[] =
	{
		ml::bin::DrMdoMeshRenderFlag_Opacity,
		ml::bin::DrMdoMeshRenderFlag_GBufferLast,
		ml::bin::DrMdoMeshRenderFlag_Refraction,
		ml::bin::DrMdoMeshRenderFlag_LightPrepass,
		ml::bin::DrMdoMeshRenderFlag_Alpha,
		ml::bin::DrMdoMeshRenderFlag_SpAlpha,
		ml::bin::DrMdoMeshRenderFlag_Shadow,
		ml::bin::DrMdoMeshRenderFlag_Thickness,
	};

	for (ml::DrMdoSeamEnvChunk* EnvChunk : ActiveEnvChunks)
	{
		Work = EnvChunk->GetMatWork();

		if (not Work)
		{
			continue;
		}

		if (not EnvChunk->GetRenderFlags().Test(PassToRenderFlagTable[InPass]))
		{
			continue;
		}

		GRL_DRAW_SCOPE_V("env[%d]", EnvChunk->GetResourceIndex());

		BeginRenderPass(InPass);
		ClearActiveRenderState();

		for (uint32 i = 0; i < Work->ModelCount; ++i)
		{
			const ml::bin::DrMdoModel* BinModel = &Work->BinModels[i];

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, j);

				if (not (BinMesh->RenderFlags & PassToMeshRenderFlagTable[InPass]))
				{
					continue;
				}

				if (Work->Materials[BinMesh->MaterialIndex].GetAlpha() <= 0.0f)
				{
					continue;
				}

				RenderMesh(BinMesh, 0, false);
			}
		}
	}

	Work = nullptr;
}

ml::DrMdoSeamEnvChunk* ml::DrMdoCtlSeamEnv::AllocEnvChunk()
{
	ml::DrMdoSeamEnvChunk* EnvChunk = FreeEnvChunks.PopFront();

	if (EnvChunk)
	{
		ActiveEnvChunks.Add(EnvChunk);
	}

	return EnvChunk;
}

void ml::DrMdoCtlSeamEnv::FreeEnvChunk(ml::DrMdoSeamEnvChunk* InChunk)
{
	uint16 ResourceIndex = InChunk->GetResourceIndex();

	if (LoadedEnvChunksBitmap.Test(ResourceIndex))
	{
		LoadedEnvChunksBitmap.Clear(InChunk->GetResourceIndex());
		--LoadedEnvChunkCount;
	}

	if (ml::DrMdoCtlMatWork* MatWork = InChunk->GetMatWork())
	{
		FinalizeSeamBaseMaterial(MatWork);
	}

	InChunk->FinalizeResource(ReadMemManager);

	ActiveEnvChunks.Remove(InChunk);
	FreeEnvChunks.Add(InChunk);
}

void ml::DrMdoCtlSeamEnv::InitializeEnvChunk(ml::DrMdoSeamEnvChunk& InChunk)
{
	const ml::bin::DrMdoSeamEnvChunk* BinEnvChunk = mm::Cast<ml::bin::DrMdoSeamEnvChunk>(InChunk.GetReadBuffer()->Buffer);
	const ml::bin::DrMdoMaterialData* BinMaterialData = mm::Mem::Offset<ml::bin::DrMdoMaterialData>(BinEnvChunk, BinEnvChunk->MaterialDataOffset);
	const ml::bin::DrMdoGeometryData* BinGeometryData = mm::Mem::Offset<ml::bin::DrMdoGeometryData>(BinEnvChunk, BinEnvChunk->GeometryDataOffset);
	const ml::bin::DrMdoTextureData* BinTextureData = mm::Mem::Offset<ml::bin::DrMdoTextureData>(BinEnvChunk, BinEnvChunk->TextureDataOffset);
	const ml::bin::DrMdoModelData* BinModelData = mm::Mem::Offset<ml::bin::DrMdoModelData>(BinEnvChunk, BinEnvChunk->ModelDataOffset);
	const void* BinShaderData = mm::Mem::Offset(BinEnvChunk, BinEnvChunk->ShaderDataOffset);

	InitializeSeamBaseMaterial(BinMaterialData, BinGeometryData, BinModelData, BinShaderData, BinTextureData, 0);

	if (BinEnvChunk->MaterialAnimDataOffset)
	{
		InitMaterialAnim(mm::Mem::Offset<ml::bin::DrMdoMaterialAnimData>(BinEnvChunk, BinEnvChunk->MaterialAnimDataOffset));
	}

	InChunk.Initialize(BinEnvChunk, Work, MatWorkBuffer, ModelUniformBlock);

	Work = nullptr;
	MatWorkBuffer = nullptr;

	LoadedEnvChunksBitmap.Set(InChunk.GetResourceIndex());
	LoadedEnvChunkCount++;
}
