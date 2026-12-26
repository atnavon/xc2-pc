#include "DrMdoCtlSeamAll.h"

#include "DrAPCache.h"
#include "DrCalcClipManager.h"
#include "DrCalcManager.h"
#include "DrEnvManager.h"
#include "DrFogManager.h"
#include "DrGlobalIBLManager.h"
#include "DrLightManager.h"
#include "DrLightObj.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoManager.h"
#include "DrMdoZSortManager.h"
#include "DrMdoZSortObjSeam.h"
#include "DrMdoZSortObjSeamEnv.h"
#include "DrPixelManager.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPixelShadowCacheObj.h"
#include "DrPixelShadowObj.h"
#include "DrPostParams.h"

#include "cloud/ObjManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/ImmediateUniformBlock.h"

ml::DrMdoCtlSeamAll::DrMdoCtlSeamAll(const void* InBinData, const char* InStreamingFilePath, ml::DrManager* InDrawManager, uint8 InViewIndex)
	: ml::DrMdoCtlSeamRead(InViewIndex)
{
	DrawManager = InDrawManager;

	Initialize(InBinData, InStreamingFilePath);
}

ml::DrMdoCtlSeamAll::~DrMdoCtlSeamAll()
{
	FinalizeSeamAll();
}

void ml::DrMdoCtlSeamAll::Release()
{
	SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReleasePendingEven + ml::DrDblNext);

	ReleaseResources();
}

void ml::DrMdoCtlSeamAll::InitResource()
{
	SeamFlags.Set(ml::DrMdoCtlSeamFlag_ResourceInitialized);

	if (ViewIndex == 0)
	{
		if (not bShadowCacheModelRegistered)
		{
			DrawManager->GetPixelManager().GetShadowCacheManager().RegisterShadowCacheModel();
			bShadowCacheModelRegistered = true;
		}
	}

	if (not bMpfModelRegistered)
	{
		DrawManager->GetModelManager().RegisterMpfModel();
		bMpfModelRegistered = true;
	}

	if (BinSeamData->EnvLightPackDataOffset)
	{
		DrawManager->GetLightManager().ReleaseAllAmbientLights();
		DrawManager->GetLightManager().ReleaseAllDirectionalLights();

		EnvLightPack = DrawManager->GetEnvManager().CreateLightPack(mm::Mem::Offset(BinSeamData, BinSeamData->EnvLightPackDataOffset));
	}

	if (BinSeamData->ClipVolumeListOffset)
	{
		ClipVolumeList = DrawManager->GetCalcManager(ViewIndex).GetClipManager().CreateVolumeList(mm::Mem::Offset(BinSeamData, BinSeamData->ClipVolumeListOffset));
	}

	if (BinSeamData->ClipPlaneListOffset)
	{
		ClipPlaneList = DrawManager->GetCalcManager(ViewIndex).GetClipManager().CreatePlaneList(mm::Mem::Offset(BinSeamData, BinSeamData->ClipPlaneListOffset));
	}

	if (BinSeamData->CloudModelDataOffset)
	{
		CloudModelData = DrawManager->GetCloudManager().GetObjManager().CreateModelData(mm::Mem::Offset(BinSeamData, BinSeamData->CloudModelDataOffset));
	}

	if (BinIBLPackData)
	{
		ml::DrGlobalIBLManager& GlobalIBLManager = DrawManager->GetGlobalIBLManager();

		for (uint32 i = 0; i < BinIBLPackData->PackCount; ++i)
		{
			const ml::bin::DrMdoSeamIBLPack* BinPack = mm::Mem::Offset<ml::bin::DrMdoSeamIBLPack>(BinIBLPackData, BinIBLPackData->PacksOffset, i);

			if (BinPack->GlobalPackDataSize)
			{
				const void* BinPackData = mm::Mem::Offset(BinIBLPackData, BinPack->GlobalPackDataOffset);

				GlobalIBLPacks.Add(GlobalIBLManager.CreatePack(BinPackData));
			}
		}
	}
}

void ml::DrMdoCtlSeamAll::Update()
{
	UpdateAlpha();

	if (BeginUpdate())
	{
		UpdateFirst();
		UpdateRelease();

		if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_Release))
		{
			UpdateActiveReads();
			UpdateTextures();
			UpdateGeometry();
			UpdateEnv();
			UpdateBase();
			UpdateInst();
			UpdateMpf();
			UpdateLow();
			UpdateLight();

			if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_DepthPrepass))
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_DepthPrepass);
			}

			UpdatePendingReads();

			DrawManager->GetModelManager().GetRenderInfo().bModel = true;
		}
		else
		{
			UpdateTextures();
			UpdateGeometry();
		}

		if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen))
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_Opacity);

			DrawManager->GetModelManager().GetZSortManager().AddObjSeamEnv(EnvSortObj);
			DrawManager->GetModelManager().GetZSortManager().AddObjWorldBack(SortObj);

			ml::DrMdoRenderInfo& RenderInfo = DrawManager->GetModelManager().GetRenderInfo();

			if (RenderFlags.Test(ml::DrMdoRenderFlag_Volume))
			{
				RenderInfo.bVolume = true;
			}

			if (RenderFlags.Test(ml::DrMdoRenderFlag_FullscreenShadow))
			{
				RenderInfo.bFullscreenShadow = true;
			}

			if (RenderFlags.Test(ml::DrMdoRenderFlag_LightPrepass))
			{
				RenderInfo.bLightPrepass = true;
			}

			if (RenderFlags.Test(ml::DrMdoRenderFlag_Refraction))
			{
				RenderInfo.bRefraction = true;
			}

			if (RenderFlags.Test(ml::DrMdoRenderFlag_Glass))
			{
				RenderInfo.bGlass = true;
			}

			if (RenderFlags.Test(ml::DrMdoRenderFlag_SpGlass))
			{
				RenderInfo.bSpGlass = true;
			}
		}

		EndUpdate();
	}
}

void ml::DrMdoCtlSeamAll::UpdateDispOff()
{
	UpdateAlpha();

	if (BeginUpdate())
	{
		UpdateRelease();
		EndUpdate();
	}
}

void ml::DrMdoCtlSeamAll::UpdateOffScreen()
{
	ReleaseFrameCounter++;

	if (not ReadFileManager.IsReading())
	{
		ReadFileManager.Finalize();

		if (ReleaseFrameCounter >= 4)
		{
			Flags.Set(ml::DrMdoCtlFlag_PendingReleaseEven);
			Flags.Set(ml::DrMdoCtlFlag_PendingReleaseOdd);
		}
	}

	SeamFlags.Set(ml::DrMdoCtlSeamFlag_OffScreen);

	if (bShadowCacheModelRegistered)
	{
		DrawManager->GetPixelManager().GetShadowCacheManager().UnregisterShadowCacheModel();
		bShadowCacheModelRegistered = false;
	}
}

void ml::DrMdoCtlSeamAll::UpdateShadowCache(uint64 InDirtyTileBitmap)
{
	UpdateBaseShadowCache(InDirtyTileBitmap);
	UpdateInstShadowCache(InDirtyTileBitmap);
}

void ml::DrMdoCtlSeamAll::RenderShadow(ml::DrPixelShadowObj* InShadowObj)
{
	if (ReleaseFrameCounter >= 1)
	{
		return;
	}

	BeginRenderPass(ml::DrMdoRenderPass_Shadow);
	ClearActiveSeamRenderState();

	ml::DrLightObj* LightObj = InShadowObj->GetLightObj();

	if (LightObj->IsInstMapShadow())
	{
		RenderInstShadow(InShadowObj);
	}

	if (LightObj->IsBaseMapShadow())
	{
		RenderBaseShadow(InShadowObj);
	}
}

void ml::DrMdoCtlSeamAll::RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj)
{
	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_Release))
	{
		return;
	}

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_ShadowCacheReset))
	{
		DrawManager->GetPostParams(ViewIndex).bShadowCacheReset = true;

		SeamFlags.Set(ml::DrMdoCtlSeamFlag_ShadowCacheReset);
	}

	if ((BaseShadowCacheTileBitmap & InShadowCacheObj->GetIdFlag()) and (InstShadowCacheTileBitmap & InShadowCacheObj->GetIdFlag()))
	{
		return;
	}

	BeginRenderPass(ml::DrMdoRenderPass_Shadow);
	ClearActiveSeamRenderState();

	if (InShadowCacheObj->IsTwoSided())
	{
		UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_ShadowTwoSided);
	}

	RenderBaseShadowCache(InShadowCacheObj);
	RenderInstShadowCache(InShadowCacheObj);

	UpdateFlags.Clear(ml::DrMdoCtlMatUpdateFlag_ShadowTwoSided);

	ActiveShadowEtcUniformBlock = nullptr;
}

void ml::DrMdoCtlSeamAll::RenderShadowCacheAdd(uint32 InTableIndex)
{
	if (not Flags.Test(ml::DrMdoCtlFlag_Disp))
	{
		return;
	}

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_Release))
	{
		return;
	}

	RenderInstShadowCacheAdd(InTableIndex);
}

void ml::DrMdoCtlSeamAll::RenderOcclusion()
{
	if (not Flags.Test(ml::DrMdoCtlFlag_Disp))
	{
		return;
	}

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_Release))
	{
		return;
	}

	RenderInstOcclusion();
}

void ml::DrMdoCtlSeamAll::FinalizeSeamAll()
{
	if (bShadowCacheModelRegistered)
	{
		DrawManager->GetPixelManager().GetShadowCacheManager().UnregisterShadowCacheModel();
		bShadowCacheModelRegistered = false;
	}

	FinalizeBase();
	FinalizeLow();
	FinalizeInst();
	FinalizeMpf();
	FinalizeEnv();
	FinalizeLight();

	FinalizeSeam();
}

void ml::DrMdoCtlSeamAll::UpdateRelease()
{
	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_Release))
	{
		return;
	}

	if (ReleaseFrameCounter >= 2)
	{
		ReleaseResources();

		if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_ResourceInitialized))
		{
			FinalizeBase();
			FinalizeLow();
			FinalizeInst();
			FinalizeMpf();
			FinalizeEnv();
			FinalizeLight();

			SeamFlags.Clear(ml::DrMdoCtlSeamFlag_ResourceInitialized);
		}
	}

	if (CloudModelData)
	{
		CloudModelData->SetDisp(false);
	}
}

void ml::DrMdoCtlSeamAll::RenderDepthPrepass()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_DepthPrepass))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_Opacity);
	ClearActiveSeamRenderState();

	ml::DrAPCache::Get().SetCull(ml::DrAPCull_None);

	RenderBaseDepthPrepass();
	RenderInstDepthPrepass();
	RenderMpfDepthPrepass();
	RenderLowDepthPrepass();
}

void ml::DrMdoCtlSeamAll::RenderThickness(bool bInFirstPass)
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Thickness))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_Opacity);
	ClearActiveSeamRenderState();

	if (bInFirstPass)
	{
		ml::DrAPCache::Get().BeginThicknessFirstRender();
		ml::DrAPCache::Get().SetCull(ml::DrAPCull_Front);
	}
	else
	{
		ml::DrAPCache::Get().BeginThicknessSecondRender();
		ml::DrAPCache::Get().SetCull(ml::DrAPCull_Back);
	}

	RenderBaseThickness(bInFirstPass);
	RenderInstThickness(bInFirstPass);
}

void ml::DrMdoCtlSeamAll::RenderOpacity()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Opacity))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_Opacity);
	ClearActiveSeamRenderState();

	RenderInstPass(ml::DrMdoRenderPass_Opacity);
	RenderBasePass(ml::DrMdoRenderPass_Opacity);
	RenderMpf();
	RenderLowPass(ml::DrMdoRenderPass_Opacity);
}

void ml::DrMdoCtlSeamAll::RenderGBufferLast()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_GBufferLast))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_GBufferLast);
	ClearActiveSeamRenderState();

	RenderInstPass(ml::DrMdoRenderPass_GBufferLast);
	RenderBasePass(ml::DrMdoRenderPass_GBufferLast);
	RenderLowPass(ml::DrMdoRenderPass_GBufferLast);
}

void ml::DrMdoCtlSeamAll::RenderRefraction()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Refraction))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_Refraction);
	ClearActiveSeamRenderState();

	RenderInstPass(ml::DrMdoRenderPass_Refraction);
	RenderBasePass(ml::DrMdoRenderPass_Refraction);
	RenderLowPass(ml::DrMdoRenderPass_Refraction);
}

void ml::DrMdoCtlSeamAll::RenderAlpha()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Alpha))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_Alpha);
	ClearActiveSeamRenderState();

	RenderLowPass(ml::DrMdoRenderPass_Alpha);
	RenderBasePass(ml::DrMdoRenderPass_Alpha);
	RenderInstPass(ml::DrMdoRenderPass_Alpha);
}

void ml::DrMdoCtlSeamAll::RenderSpAlpha()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_SpAlpha))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_SpAlpha);
	ClearActiveSeamRenderState();

	RenderLowPass(ml::DrMdoRenderPass_SpAlpha);
	RenderBasePass(ml::DrMdoRenderPass_SpAlpha);
	RenderInstPass(ml::DrMdoRenderPass_SpAlpha);
}

void ml::DrMdoCtlSeamAll::RenderEnvOpacity()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Opacity))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_Opacity);
	ClearActiveSeamRenderState();

	RenderEnvPass(ml::DrMdoRenderPass_Opacity);
}

void ml::DrMdoCtlSeamAll::RenderEnvGBufferLast()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_GBufferLast))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_GBufferLast);
	ClearActiveSeamRenderState();

	RenderEnvPass(ml::DrMdoRenderPass_GBufferLast);
}

void ml::DrMdoCtlSeamAll::RenderEnvRefraction()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Refraction))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_Refraction);
	ClearActiveSeamRenderState();

	RenderEnvPass(ml::DrMdoRenderPass_Refraction);
}

void ml::DrMdoCtlSeamAll::RenderEnvAlpha()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Alpha))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_Alpha);
	ClearActiveSeamRenderState();

	RenderEnvPass(ml::DrMdoRenderPass_Alpha);
}

void ml::DrMdoCtlSeamAll::RenderEnvSpAlpha()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_SpAlpha))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	BeginRenderPass(ml::DrMdoRenderPass_SpAlpha);
	ClearActiveSeamRenderState();

	RenderEnvPass(ml::DrMdoRenderPass_SpAlpha);
}

bool ml::DrMdoCtlSeamAll::IsReadSafe() const
{
	return SeamFlags.Test(ml::DrMdoCtlSeamFlag_ReadSafe);
}

bool ml::DrMdoCtlSeamAll::IsRenderSafe() const
{
	return SeamFlags.Test(ml::DrMdoCtlSeamFlag_RenderReadSafe);
}
