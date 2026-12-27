#include "DrMdoCtlNom.h"

#include "DrAPCache.h"
#include "DrCalcClipManager.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrLightObj.h"
#include "DrManager.h"
#include "DrMdoAlphaTableData.h"
#include "DrMdoClipData.h"
#include "DrMdoCtlNomBinary.h"
#include "DrMdoEtcParamData.h"
#include "DrMdoGeometryBinary.h"
#include "DrMdoGeometryData.h"
#include "DrMdoGeometryManager.h"
#include "DrMdoLightData.h"
#include "DrMdoLodData.h"
#include "DrMdoManager.h"
#include "DrMdoMaterial.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoMorphParamsData.h"
#include "DrMdoOcclusionData.h"
#include "DrMdoPart.h"
#include "DrMdoPartData.h"
#include "DrMdoParticleMesh.h"
#include "DrMdoRimBloomData.h"
#include "DrMdoShaderParamData.h"
#include "DrMdoTextureData.h"
#include "DrMdoTextureManager.h"
#include "DrMdoVolumeFadeData.h"
#include "DrMdoZSortManager.h"
#include "DrMdoZSortObjNom.h"
#include "DrMdoZSortObjNomCloudBackAlpha.h"
#include "DrMdoZSortObjNomEarlyAlpha.h"
#include "DrMdoZSortObjNomLateAlpha.h"
#include "DrOccQueryManager.h"
#include "DrOccQueryObj.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjVolume.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPixelShadowManager.h"
#include "DrPixelShadowObj.h"
#include "DrPostParams.h"
#include "DrShdManager.h"
#include "DrShdModelManager.h"
#include "DrShdModelShaderData.h"
#include "DrShdModelShaderParamTableData.h"
#include "DrStreamingBinary.h"
#include "DrStreamingList.h"
#include "DrStreamingManager.h"
#include "DrTextureBinary.h"
#include "WorkCpu.h"

#include "grlib/Buffer3.h"
#include "grlib/BufferArray.h"
#include "grlib/BufferWriter.h"
#include "grlib/ImmediateUniformBlock.h"
#include "grlib/State.h"

#include "mm/PackedBufferBuilder.h"
#include "mm/Path.h"

ml::DrMdoCtlNom::DrMdoCtlNom(const void* InBinData, const char* InStreamingFilePath, ml::DrManager* InDrawManager, uint8 InViewIndex)
	: ml::DrMdoCtlObj(InViewIndex)
{
	const ml::bin::DrMdoCtlNomData* BinControlData = mm::Cast<ml::bin::DrMdoCtlNomData>(InBinData);

	DrawManager = InDrawManager;
	Type = ml::DrMdoCtlType_Nom;
	BinData = BinControlData;

	if (InStreamingFilePath)
	{
		StreamingFilePath = InStreamingFilePath;

		if (BinControlData->StreamingDataOffset and not StreamingFilePath.IsEmpty())
		{
			MatFlags.Set(ml::DrMdoCtlMatFlag_Streaming);
		}
	}

	const ml::bin::DrMdoTextureData* BinTextureData = nullptr;

	if (MatFlags.Test(ml::DrMdoCtlMatFlag_Streaming))
	{
		const ml::bin::DrStreamingData* BinStreamingData = mm::Mem::Offset<ml::bin::DrStreamingData>(BinControlData, BinControlData->StreamingDataOffset);

		MM_ASSERT(BinStreamingData->Version == ml::bin::STM_VERSION_NEW);

		StreamingList = InDrawManager->GetStreamingManager().CreateStreamingList(StreamingFilePath, BinStreamingData);

		BinTextureData = mm::Mem::Offset<ml::bin::DrMdoTextureData>(BinStreamingData, BinStreamingData->TextureDataOffset);
	}
	else
	{
		StreamingList = nullptr;

		if (BinData->TextureDataOffset)
		{
			BinTextureData = mm::Mem::Offset<ml::bin::DrMdoTextureData>(BinData, BinData->TextureDataOffset);
		}
	}

	const ml::bin::DrMdoMaterialData* BinMaterialData = mm::Mem::Offset<ml::bin::DrMdoMaterialData>(BinData, BinData->MaterialDataOffset);
	const ml::bin::DrMdoGeometryData* BinGeometryData = mm::Mem::Offset<ml::bin::DrMdoGeometryData>(BinData, BinData->GeometryDataOffset);
	const ml::bin::DrMdoModelData* BinModelData = mm::Mem::Offset<ml::bin::DrMdoModelData>(BinData, BinData->ModelDataOffset);

	InitializeNomMaterial(BinMaterialData, BinGeometryData, BinModelData, BinTextureData);

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_Map)
	{
		if (not BinModelData->MapType)
		{
			MatFlags.Set(ml::DrMdoCtlMatFlag_BaseMap);
		}

		MatFlags.Set(ml::DrMdoCtlMatFlag_Static);
	}

	InitializeNom();

	if (BinData->MaterialAnimDataOffset)
	{
		InitMaterialAnim(mm::Mem::Offset<ml::bin::DrMdoMaterialAnimData>(BinData, BinData->MaterialAnimDataOffset));
	}
}

ml::DrMdoCtlNom::~DrMdoCtlNom()
{
	if (bShadowCacheModelRegistered)
	{
		DrawManager->GetPixelManager().GetShadowCacheManager().UnregisterShadowCacheModel();

		bShadowCacheModelRegistered = false;
	}

	FinalizeNom();
}

void ml::DrMdoCtlNom::Release()
{
	ml::DrMdoCtlObj::Release();

	if (LightData)
	{
		LightData->SetDisp(false);
	}
}

void ml::DrMdoCtlNom::SetDisp(bool bInEnable)
{
	ml::DrMdoCtlObj::SetDisp(bInEnable);

	if (LightData)
	{
		LightData->SetDisp(bInEnable);
	}
}

void ml::DrMdoCtlNom::InitResource()
{
	bool bHasStreamingEtcResources;

	if (StreamingList)
	{
		bHasStreamingEtcResources = StreamingList->HasEtcResources();
	}
	else
	{
		bHasStreamingEtcResources = false;
	}

	SetupMaterialResource(bHasStreamingEtcResources);

	if (LightData)
	{
		LightData->Initialize();
	}

	if (not bHasStreamingEtcResources)
	{
		if (Work->BinGeometryData)
		{
			if (Work->TextureCount)
			{
				ml::DrMdoTextureManager& TextureManager = DrawManager->GetModelManager().GetTextureManager();

				if (MatFlags.Test(ml::DrMdoCtlMatFlag_Streaming))
				{
					const ml::bin::DrMdoCtlNomData* BinControlData = mm::BaseCast<ml::bin::DrMdoCtlNomData>(BinData);
					const ml::bin::DrStreamingData* BinStreamingData = mm::Mem::Offset<ml::bin::DrStreamingData>(BinData, BinControlData->StreamingDataOffset);

					MM_ASSERT(BinStreamingData->Version == ml::bin::STM_VERSION_NEW);

					const void* BinLowResTextureData = mm::Mem::Offset(BinStreamingData, BinStreamingData->TextureDataOffset);
					const uint16* BinTextureIndices = mm::Mem::Offset<uint16>(BinStreamingData, BinStreamingData->TextureIndicesOffset);

					Work->TextureData = TextureManager.CreateTextureData(Work->BinTextureData, StreamingList, BinLowResTextureData, BinTextureIndices);
				}
				else
				{
					Work->TextureData = TextureManager.CreateTextureData(Work->BinTextureData);
				}

				for (uint32 i = 0; i < Work->TextureData->GetTextureCount(); ++i)
				{
					Work->Textures[i] = Work->TextureData->GetDefaultTexture(i);
				}

				UpdateTextureStreaming();

				Work->TextureData->Update();
			}

			if (Work->BinGeometryData->MorphDataOffset)
			{
				InitMorphBufferArray(Work->MorphBufferArray, Work->GeometryData);
			}

			if (ParticleMesh)
			{
				ParticleMesh->Initialize(Work->GeometryData);
			}

			if (ShaderParamData)
			{
				ShaderParamData->BindShaderParamTableData(Work->ShaderParamTableData);
			}
		}
	}

	if (ViewIndex == 0 and MatFlags.Test(ml::DrMdoCtlMatFlag_BaseMap))
	{
		if (not bShadowCacheModelRegistered)
		{
			DrawManager->GetPixelManager().GetShadowCacheManager().RegisterShadowCacheModel();

			bShadowCacheModelRegistered = true;
		}
	}

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		const ml::bin::DrMdoModel* BinModel = &Work->BinModels[i];

		for (uint32 j = 0; j < BinModel->MeshCount; ++j)
		{
			const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, j);

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Opacity)
			{
				MatFlags.Set(ml::DrMdoCtlMatFlag_Opacity);
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
			{
				MatFlags.Set(ml::DrMdoCtlMatFlag_Alpha);
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_OpacityAlpha)
			{
				MatFlags.Set(ml::DrMdoCtlMatFlag_OpacityAlpha);
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_GBufferLast)
			{
				MatFlags.Set(ml::DrMdoCtlMatFlag_GBufferLast);
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Refraction)
			{
				MatFlags.Set(ml::DrMdoCtlMatFlag_Refraction);
			}

			if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness)
			{
				MatFlags.Set(ml::DrMdoCtlMatFlag_Thickness);
			}

			if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_DepthPrepass)
			{
				MatFlags.Set(ml::DrMdoCtlMatFlag_DepthPrepass);
			}
		}
	}
}

void ml::DrMdoCtlNom::Update()
{
	UpdateStreaming();
	UpdateAlpha();
	UpdateRender();

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	UpdateScreenShare(ViewManager);

	if (EtcParamData)
	{
		EtcParamData->Update();
	}

	ml::DrMdoLodUpdateParams LodUpdateParams;

	LodUpdateParams.bReset = UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_BoundsMoved) or ViewManager.IsSceneReset();
	LodUpdateParams.CameraPos = ViewManager.GetCameraPos();
	LodUpdateParams.WorldMatrix = &WorldMatrix;
	LodUpdateParams.ScreenShare = ScreenShare;

	LodData->Update(LodUpdateParams);

	if (LightData)
	{
		LightData->Update(NodeMatrices_Dbl[ml::DrDblPauseNow], WorldMatrix, EtcParamData, Alpha);
	}

	if (Work->VolumeFadeData)
	{
		Work->VolumeFadeData->Update();
	}

	if (Work->RimBloomData)
	{
		Work->RimBloomData->Update();
	}

	if (EtcParamData)
	{
		EtcParamData->UpdateCallbacks(PartData, Work->VolumeFadeData);
	}

	if (PartData)
	{
		bool bCameraOverlap = false;

		if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_CameraOverlapAlpha))
		{
			bCameraOverlap = true;
		}
		else if (MatFlags.Test(ml::DrMdoCtlMatFlag_CameraOverlapClip))
		{
			bCameraOverlap = true;
		}

		PartData->Update(bCameraOverlap);
	}

	float FadedAlpha = Alpha;

	if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_CameraOverlapAlpha))
	{
		float AlphaFactor = mm::Math::Sat((CameraOverlapAlphaFactor - 0.5f) + (CameraOverlapAlphaFactor - 0.5f));

		FadedAlpha = mm::Math::LerpStable(Alpha, Alpha * 0.5f, AlphaFactor);
	}

	AlphaTableData->Update(FadedAlpha, LodData, PartData);

	if (MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
	{
		if (ParticleMesh)
		{
			ParticleMesh->Update(WorldMatrix, BoundsRadius, Speed * DrawManager->GetSpeed(), Alpha);
		}
	}

	UpdateFirstCallbacks();

	bool bRender = UpdateRenderList();

	UpdateShadowRender(bRender);

	if (bRender)
	{
		SetupModelUniformBlock();
		UpdateMaterialAnimLast(Speed * DrawManager->GetSpeed(), Work->MaterialRenderBitmap, EtcParamData);
		UpdateCallbacks(Work->MaterialRenderBitmap);
		UpdateMaterialUniformBlocks(Work->MaterialRenderBitmap);
		UpdateFlagWave();
		UpdateVolumeFadeUniformBlock();
		UpdateRimBloomUniformBlock();
		UpdateBillboard();
		UpdateShaderParams();
		UpdateOcclusion();

		MatFlags.Set(ml::DrMdoCtlMatFlag_RenderListCreated);
	}
	else
	{
		MatFlags.Clear(ml::DrMdoCtlMatFlag_RenderListCreated);
		MatFlags.Clear(ml::DrMdoCtlMatFlag_SceneReset);
	}

	if (ShaderParamData)
	{
		if (MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
		{
			uint32 ClusteredShadingParamIndex = ShaderParamData->GetParamIndex("DECL_CLUSTERED_SHADING");

			if (ClusteredShadingParamIndex != NO_INDEX)
			{
				ShaderParamData->SetParam(ClusteredShadingParamIndex, 1);
			}
		}
	}

	float SampleCountScale = mm::Math::Sqr(DrawManager->GetView().RenderHeight / 720.0f);

	if (OcclusionQuerySamplesPassed >= (uint32)mm::Math::Max(mm::Math::Trunc(DrawManager->GetPostParams().GPURenderSampleCount * SampleCountScale), 1))
	{
		bGpuRender = true;
		GpuRenderRemaining = 10.0f;
	}
	else
	{
		GpuRenderRemaining -= mm::Math::Min(ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime()), 1.0f);

		if (GpuRenderRemaining < 0.0f)
		{
			bGpuRender = false;
			GpuRenderRemaining = 0.0f;
		}
	}

	UpdateAfterImage();

	ml::DrMdoRenderInfo& RenderInfo = DrawManager->GetModelManager().GetRenderInfo();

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

void ml::DrMdoCtlNom::UpdateDispOff()
{
	RenderFlags.Clear();
	UpdateFlags.Clear();
	OcclusionQuerySamplesPassed = 0;
	bGpuRender = false;
	GpuRenderRemaining = 0.0f;
	ScreenShare = 0.0f;

	UpdateStreaming();
	UpdateTextureStreaming();

	if (EtcParamData)
	{
		EtcParamData->Update();
	}

	if (LightData)
	{
		LightData->Update(NodeMatrices_Dbl[ml::DrDblPauseNow], WorldMatrix, EtcParamData, Alpha);
	}

	if (Work->VolumeFadeData)
	{
		Work->VolumeFadeData->Update();
	}

	if (Work->RimBloomData)
	{
		Work->RimBloomData->Update();
	}

	if (EtcParamData)
	{
		EtcParamData->UpdateCallbacks(PartData, Work->VolumeFadeData);
	}

	if (PartData)
	{
		PartData->Update(false);
	}

	if (MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
	{
		if (ParticleMesh)
		{
			ParticleMesh->Update(WorldMatrix, BoundsRadius, Speed * DrawManager->GetSpeed(), 0.0f);
		}
	}

	ClipData->SkipFrame();
	MatFlags.Clear(ml::DrMdoCtlMatFlag_OldMatricesValid);
	MatFlags.Clear(ml::DrMdoCtlMatFlag_SceneReset);
	MatFlags.Clear(ml::DrMdoCtlMatFlag_RenderListCreated);

	UpdateAfterImage();
}

void ml::DrMdoCtlNom::UpdateShadowCache(uint64 InDirtyTileBitmap)
{
	ShadowCacheTileBitmap &= ~InDirtyTileBitmap;
}

void ml::DrMdoCtlNom::RenderShadow(ml::DrPixelShadowObj* InShadowObj)
{
	if (not UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_ShadowRenderList))
	{
		return;
	}

	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
	{
		return;
	}

	if (InShadowObj->GetType() != ml::DrPixelShadowType_Directional)
	{
		return;
	}

	ml::DrLightObj* LightObj = InShadowObj->GetLightObj();

	if (MatFlags.Test(ml::DrMdoCtlMatFlag_BaseMap))
	{
		if (not LightObj->IsBaseMapShadow())
		{
			return;
		}
	}
	else
	{
		if (not LightObj->IsCharShadow())
		{
			return;
		}
	}

	if (not InShadowObj->ClipTest(BoundsCenter, BoundsRadius))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	SetupModelUniformBlock();
	UpdateFlagWave();

	if (NodeCount)
	{
		WaitBeginVertexWeights();
		UpdateVertexWeights(ml::DrMdoWeightsPass_Opacity, LodData->GetDispBitmap(), false);
		WaitEndVertexWeights();
	}

	InShadowObj->RenderBegin();

	BeginRenderPass(ml::DrMdoRenderPass_Shadow);

	ActiveShadowUniformBlock = InShadowObj->GetUniformBlock();

	RenderShadowPass();

	ActiveShadowUniformBlock = nullptr;
}

void ml::DrMdoCtlNom::RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj)
{
	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_BaseMap))
	{
		return;
	}

	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
	{
		return;
	}

	if (ViewIndex != 0)
	{
		return;
	}

	if (ShadowCacheTileBitmap & InShadowCacheObj->GetIdFlag())
	{
		return;
	}

	if (InShadowCacheObj->IsTwoSided())
	{
		UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_ShadowTwoSided);
	}

	BeginRenderPass(ml::DrMdoRenderPass_Shadow);
	ClearActiveRenderState();

	grlib::ImmediateUniformBlock ShadowUniformBlock;
	grlib::BufferWriter Writer(ShadowUniformBlock.Begin(sizeof(DirectX::XMFLOAT4X4)));

	Writer.Mat44Transpose(mm::Mat44::Mul(WorldMatrix, InShadowCacheObj->GetViewProjMatrix()));
	ShadowUniformBlock.Flush();

	ActiveShadowEtcUniformBlock = &ShadowUniformBlock;

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		RenderModelShadow(&Work->BinModels[i]);
	}

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		RenderModelShadowAlphaTest(&Work->BinModels[i]);
	}

	ShadowCacheTileBitmap |= InShadowCacheObj->GetIdFlag();
	UpdateFlags.Clear(ml::DrMdoCtlMatUpdateFlag_ShadowTwoSided);
	ActiveShadowEtcUniformBlock = nullptr;
}

void ml::DrMdoCtlNom::RenderShadowCacheOnly()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_ShadowOnly))
	{
		return;
	}

	if (ViewIndex == 0 and RenderFlags.TestAny(ml::DrMdoRenderFlag_ShadowMapTable1, ml::DrMdoRenderFlag_ShadowMapTable2, ml::DrMdoRenderFlag_ShadowMapTable3))
	{
		if (not RenderFlags.Test(ml::DrMdoRenderFlag_CharShadow) or not DrawManager->GetPixelManager().GetShadowManager().ClipTestSunShadowCaster(BoundsCenter, BoundsRadius))
		{
			GRL_DRAW_SCOPE(Name);

			SetupModelUniformBlock();
			UpdateFlagWave();

			if (NodeCount)
			{
				WaitBeginVertexWeights();
				UpdateVertexWeights(ml::DrMdoWeightsPass_Opacity, LodData->GetDispBitmap(), false);
				WaitEndVertexWeights();
			}

			RenderShadowMap();
		}
	}
}

void ml::DrMdoCtlNom::RenderOcclusion()
{
	ml::DrOccQueryManager& QueryManager = DrawManager->GetPixelManager().GetQueryManager();

	if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_ClipOcclusion))
	{
		QueryManager.RenderBox(ClipData->GetOcclusionQueryGroup(), BoundsCenter, BoundsSize);
	}

	if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_VolumeOcclusion))
	{
		QueryManager.RenderBoxesWithRef(Work->OcclusionData->GetQueryGroup(), Work->OcclusionData->GetVolumeCount(), Work->OcclusionData->GetVolumeMatrices(), Work->OcclusionData->GetActiveVolumeBitmap());
	}
}

void ml::DrMdoCtlNom::InitializeNom()
{
	const ml::bin::DrMdoModelData* BinModelData = Work->BinModelData;

	mm::PackedBufferBuilder WorkBuilder;

	WorkBuilder.Reserve<ml::DrMdoZSortObjNom>();

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_LateAlpha)
	{
		WorkBuilder.Reserve<ml::DrMdoZSortObjNomLateAlpha>();
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_EarlyAlpha)
	{
		WorkBuilder.Reserve<ml::DrMdoZSortObjNomEarlyAlpha>();
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_CloudBackAlpha)
	{
		WorkBuilder.Reserve<ml::DrMdoZSortObjNomCloudBackAlpha>();
	}

	WorkBuilder.Reserve<ml::DrMdoClipData>();

	ml::DrMdoPartData::Reserve(WorkBuilder, BinModelData);

	if (BinModelData->RenderListBufferSize)
	{
		WorkBuilder.Reserve<ml::DrMdoRenderListItem>(BinModelData->RenderListBufferSize);
		WorkBuilder.Reserve<ml::DrMdoRenderListItem*>(BinModelData->ModelCount * ml::DrMdoRenderPass_COUNT);

		if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_LateAlpha)
		{
			WorkBuilder.Reserve<ml::DrMdoRenderListItem*>(BinModelData->ModelCount);
		}

		if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_EarlyAlpha)
		{
			WorkBuilder.Reserve<ml::DrMdoRenderListItem*>(BinModelData->ModelCount);
		}

		if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_CloudBackAlpha)
		{
			WorkBuilder.Reserve<ml::DrMdoRenderListItem*>(BinModelData->ModelCount);
		}
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_EtcParams)
	{
		ml::DrMdoEtcParamData::Reserve(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_AlphaTable)
	{
		ml::DrMdoAlphaTableData::Reserve(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_MorphParams)
	{
		ml::DrMdoMorphParamsData::Reserve(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_ShaderParams)
	{
		ml::DrMdoShaderParamData::Reserve(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_ParticleMesh)
	{
		ml::DrMdoParticleMesh::Reserve(WorkBuilder);
	}

	ml::DrMdoLodData::Reserve(WorkBuilder, BinModelData);

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_VolumeFade)
	{
		ml::DrMdoVolumeFadeData::Reserve(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_RimBloom)
	{
		ml::DrMdoRimBloomData::Reserve(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_Nodes)
	{
		ReserveNodeWork(WorkBuilder);

		if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_Light)
		{
			ml::DrMdoLightData::Reserve(WorkBuilder, BinModelData);
		}
	}

	WorkBuilder.Reserve<grlib::Buffer3>();

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_MorphParams)
	{
		WorkBuilder.Reserve<grlib::BufferArray1>();
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_VolumeFade)
	{
		WorkBuilder.Reserve<grlib::BufferArray2>();
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_RimBloom)
	{
		WorkBuilder.Reserve<grlib::Buffer2>();
	}

	NomWorkBuffer = WorkBuilder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

	SortObj = WorkBuilder.Add<ml::DrMdoZSortObjNom>(this);

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_LateAlpha)
	{
		LateAlphaSortObj = WorkBuilder.Add<ml::DrMdoZSortObjNomLateAlpha>(this);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_EarlyAlpha)
	{
		EarlyAlphaSortObj = WorkBuilder.Add<ml::DrMdoZSortObjNomEarlyAlpha>(this);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_CloudBackAlpha)
	{
		CloudBackAlphaSortObj = WorkBuilder.Add<ml::DrMdoZSortObjNomCloudBackAlpha>(this);
	}

	ClipData = WorkBuilder.Add<ml::DrMdoClipData>();

	if (BinModelData->PartCount)
	{
		PartData = ml::DrMdoPartData::Create(WorkBuilder, BinModelData);
	}

	if (BinModelData->RenderListBufferSize)
	{
		RenderListBuffer = WorkBuilder.AddMany<ml::DrMdoRenderListItem>(BinModelData->RenderListBufferSize);
		ModelRenderListHeads = WorkBuilder.AddMany<ml::DrMdoRenderListItem*>(BinModelData->ModelCount * ml::DrMdoRenderPass_COUNT);

		if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_LateAlpha)
		{
			LateAlphaRenderListHeads = WorkBuilder.AddMany<ml::DrMdoRenderListItem*>(BinModelData->ModelCount);
		}

		if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_EarlyAlpha)
		{
			EarlyAlphaRenderListHeads = WorkBuilder.AddMany<ml::DrMdoRenderListItem*>(BinModelData->ModelCount);
		}

		if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_CloudBackAlpha)
		{
			CloudBackAlphaRenderListHeads = WorkBuilder.AddMany<ml::DrMdoRenderListItem*>(BinModelData->ModelCount);
		}
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_EtcParams)
	{
		EtcParamData = ml::DrMdoEtcParamData::Create(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_AlphaTable)
	{
		AlphaTableData = ml::DrMdoAlphaTableData::Create(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_MorphParams)
	{
		MorphParamsData = ml::DrMdoMorphParamsData::Create(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_ShaderParams)
	{
		ShaderParamData = ml::DrMdoShaderParamData::Create(WorkBuilder, BinModelData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_ParticleMesh)
	{
		ParticleMesh = ml::DrMdoParticleMesh::Create(WorkBuilder);
	}

	LodData = ml::DrMdoLodData::Create(WorkBuilder, BinModelData);

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_VolumeFade)
	{
		Work->VolumeFadeData = ml::DrMdoVolumeFadeData::Create(WorkBuilder, BinModelData, ShaderParamData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_RimBloom)
	{
		Work->RimBloomData = ml::DrMdoRimBloomData::Create(WorkBuilder, BinModelData, ShaderParamData);
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_Nodes)
	{
		InitNodeWork(WorkBuilder);

		if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_Light)
		{
			LightData = ml::DrMdoLightData::Create(WorkBuilder, BinModelData, mm::BaseCast<ml::bin::DrMdoCtlNomData>(BinData));
		}
	}

	Work->ModelUniformBlock = WorkBuilder.Add<grlib::Buffer3>();

	InitModelUniformBlock(Work->ModelUniformBlock);

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_MorphParams)
	{
		Work->MorphBufferArray = WorkBuilder.Add<grlib::BufferArray1>();
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_VolumeFade)
	{
		Work->VolumeFadeUniformBlockArray = WorkBuilder.Add<grlib::BufferArray2>();

		InitVolumeFadeUniformBlockArray(Work->VolumeFadeUniformBlockArray, GetVolumeFadeCount());
	}

	if (BinModelData->Flags & ml::bin::DrMdoModelDataFlag_RimBloom)
	{
		Work->RimBloomUniformBlock = WorkBuilder.Add<grlib::Buffer2>();

		InitRimBloomUniformBlock(Work->RimBloomUniformBlock);
	}
}

void ml::DrMdoCtlNom::FinalizeNom()
{
	mm::SafeDelete(DrawManager->GetSysMem(), AfterImage);
	mm::SafeDelete(DrawManager->GetSysMem(), PendingAfterImage_Dbl[0]);
	mm::SafeDelete(DrawManager->GetSysMem(), PendingAfterImage_Dbl[1]);

	mm::SafeDestruct(LightData);
	mm::SafeDestruct(ParticleMesh);
	mm::SafeDestruct(ShaderParamData);
	mm::SafeDestruct(AlphaTableData);
	mm::SafeDestruct(MorphParamsData);
	mm::SafeDestruct(PartData);
	mm::SafeDestruct(LodData);
	mm::SafeDestruct(EtcParamData);
	mm::SafeDestruct(ClipData);
	mm::SafeDestruct(EarlyAlphaSortObj);
	mm::SafeDestruct(LateAlphaSortObj);
	mm::SafeDestruct(CloudBackAlphaSortObj);

	FinalizeNomMaterial();

	mm::SafeRelease(StreamingList);

	mm::SafeFree(DrawManager->GetWorkMem(), NomWorkBuffer);
}

void ml::DrMdoCtlNom::SetupModelUniformBlock()
{
	if (not UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_MatricesUpdated))
	{
		if (NodeCount)
		{
			UpdateNodesUniformBlock();
		}

		UpdateModelUniformBlock();

		UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_MatricesUpdated);
	}
}

void ml::DrMdoCtlNom::SetupRender()
{
	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
	{
		return;
	}

	if (not MorphParamsData)
	{
		return;
	}

	if (not LodData->IsHighDetail())
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	MorphParamsData->Update(Work->GeometryData, Work->MorphBufferArray, EtcParamData);
}

void ml::DrMdoCtlNom::RenderDepthPrepass()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_DepthPrepass))
	{
		return;
	}

	if (not RenderFlags.Test(ml::DrMdoRenderFlag_DepthPrepassSeparate))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	ClearActiveRenderState();

	if (NodeCount)
	{
		WaitBeginVertexWeights();
		UpdateVertexWeights(ml::DrMdoWeightsPass_DepthPrepass, LodData->GetDispBitmap(), false);
		WaitEndVertexWeights();
	}

	RenderDepthPass();
}

void ml::DrMdoCtlNom::RenderThickness(bool bInFirstPass)
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Thickness))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	ClearActiveRenderState();

	if (NodeCount)
	{
		WaitBeginVertexWeights();
		UpdateVertexWeights(ml::DrMdoWeightsPass_Thickness, LodData->GetDispBitmap(), false);
		WaitEndVertexWeights();
	}

	RenderThicknessPass(bInFirstPass);
}

void ml::DrMdoCtlNom::RenderOpacity()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Opacity))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	RenderPass(ml::DrMdoRenderPass_Opacity);

	if (ParticleMesh)
	{
		ParticleMesh->RenderStreamOut(NodeCount != 0);
	}

	if (ViewIndex == 0 and RenderFlags.TestAny(ml::DrMdoRenderFlag_ShadowMapTable1, ml::DrMdoRenderFlag_ShadowMapTable2, ml::DrMdoRenderFlag_ShadowMapTable3))
	{
		if (not RenderFlags.Test(ml::DrMdoRenderFlag_CharShadow) or not DrawManager->GetPixelManager().GetShadowManager().ClipTestSunShadowCaster(BoundsCenter, BoundsRadius))
		{
			RenderShadowMap();
		}
	}
}

void ml::DrMdoCtlNom::RenderGBufferLast()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_GBufferLast))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	RenderPass(ml::DrMdoRenderPass_GBufferLast);
}

void ml::DrMdoCtlNom::RenderRefraction()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Refraction))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	RenderPass(ml::DrMdoRenderPass_Refraction);
}

void ml::DrMdoCtlNom::RenderAlpha()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_Alpha) and not ParticleMesh)
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	if (RenderFlags.Test(ml::DrMdoRenderFlag_Alpha))
	{
		RenderPass(ml::DrMdoRenderPass_Alpha);
	}

	if (ParticleMesh)
	{
		ParticleMesh->RenderAlpha();
	}
}

void ml::DrMdoCtlNom::RenderSpAlpha()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_SpAlpha))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	RenderPass(ml::DrMdoRenderPass_SpAlpha);
}

void ml::DrMdoCtlNom::RenderEarlyAlpha()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_EarlyAlpha))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	RenderEarlyAlphaPass();
}

void ml::DrMdoCtlNom::RenderLateAlpha()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_LateAlpha))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	RenderLateAlphaPass();
}

void ml::DrMdoCtlNom::RenderCloudBackAlpha()
{
	if (not RenderFlags.Test(ml::DrMdoRenderFlag_CloudBackAlpha))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	RenderCloudBackAlphaPass();
}

void ml::DrMdoCtlNom::UpdateScreenShare(const ml::DrCalcViewManager& InViewManager)
{
	mm::Vec3 WorldBoundCorners[8];

	mm::Math::GetBoxCornersCenterSize(WorldBoundCorners, BoundsCenter, mm::Vec3::Max(BoundsSize, mm::Vec3::One));

	mm::Vec2 ScreenMin(10000);
	mm::Vec2 ScreenMax(-10000);
	const mm::Mat44& ViewProjMatrix = InViewManager.GetViewProjMatrix(true);

	for (int32 i = 0; i < 8; ++i)
	{
		mm::Vec3 NdcBoundsCorner = mm::Mat44::TransformCoord(ViewProjMatrix, WorldBoundCorners[i]);
		mm::Vec2 ScreenBoundsCorner((NdcBoundsCorner.X * 0.5f) + 0.5f, 0.5f - (NdcBoundsCorner.Y * 0.5f));

		ScreenMax = mm::Vec2::Max(ScreenMax, ScreenBoundsCorner);
		ScreenMin = mm::Vec2::Min(ScreenMin, ScreenBoundsCorner);
	}

	if (mm::Vec2::IsOutside(ScreenMin, ScreenMax, mm::Vec2::Zero, mm::Vec2::One))
	{
		ScreenShare = 0.0f;
	}
	else
	{
		ScreenShare = (ScreenMax.Y - ScreenMin.Y) * (ScreenMax.X - ScreenMin.X);
	}
}

void ml::DrMdoCtlNom::UpdateStreaming()
{
	if (LightData)
	{
		LightData->Initialize();
	}

	if (StreamingList and StreamingList->HasEtcResources())
	{
		if (StreamingList->AreEtcResourcesReady())
		{
			if (StreamingList->HasLowResTexturesResource())
			{
				if (not Work->TextureData)
				{
					const ml::bin::DrMdoCtlNomData* BinControlData = mm::BaseCast<ml::bin::DrMdoCtlNomData>(BinData);
					const ml::bin::DrStreamingData* BinStreamingDataV2 = mm::Mem::Offset<ml::bin::DrStreamingData>(BinData, BinControlData->StreamingDataOffset);
					const ml::bin::DrMdoTextureData* BinTextureData = mm::Mem::Offset<ml::bin::DrMdoTextureData>(BinStreamingDataV2, BinStreamingDataV2->TextureDataOffset);
					const uint16* BinTextureIndices = mm::Mem::Offset<uint16>(BinStreamingDataV2, BinStreamingDataV2->TextureIndicesOffset);

					Work->TextureData = DrawManager->GetModelManager().GetTextureManager().CreateTextureData(BinTextureData, StreamingList, StreamingList->GetLowResTexturesResource().Buffer, BinTextureIndices);

					for (uint32 i = 0; i < Work->TextureData->GetTextureCount(); ++i)
					{
						Work->Textures[i] = Work->TextureData->GetDefaultTexture(i);
					}

					UpdateTextureStreaming();

					Work->TextureData->Update();
				}
			}

			if (StreamingList->HasGeometryResource())
			{
				if (not Work->GeometryData)
				{
					Work->GeometryData = DrawManager->GetModelManager().GetGeometryManager().CreateGeometryData(StreamingList);

					if (Work->GeometryData->GetBinGeometryData()->MorphDataOffset)
					{
						InitMorphBufferArray(Work->MorphBufferArray, Work->GeometryData);
					}

					if (ParticleMesh)
					{
						ParticleMesh->Initialize(Work->GeometryData);
					}
				}
			}

			if (StreamingList->HasShadersResource())
			{
				if (not Work->ShaderData)
				{
					mm::PackedBufferBuilder Builder;

					ml::DrShdModelShaderParamTableData::Reserve(Builder, Work->BinMaterialData->ShaderParamCount, StreamingList->GetShadersResource().Buffer);

					ShaderWorkBuffer = Builder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

					Work->ShaderData = DrawManager->GetShaderManager().GetModelManager().CreateShaderData(StreamingList, Work->BinMaterialData, Work->BinTechniques);
					Work->ShaderParamTableData = ml::DrShdModelShaderParamTableData::Create(Builder, Work->ShaderData, Work->BinMaterialData->ShaderParamCount, Work->BinMaterialData, Work->BinTechniques);

					if (ShaderParamData)
					{
						ShaderParamData->BindShaderParamTableData(Work->ShaderParamTableData);
					}
				}

				if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
				{
					if (Work->ShaderData->CheckCompiled())
					{
						MatFlags.Set(ml::DrMdoCtlMatFlag_Ready);
					}
				}
			}
			else
			{
				MatFlags.Set(ml::DrMdoCtlMatFlag_Ready);
			}
		}
		else if (ViewIndex == 0 and MatFlags.Test(ml::DrMdoCtlMatFlag_BaseMap))
		{
			DrawManager->GetPixelManager().GetShadowCacheManager().SetUpdateTiles(UINT64_MAX);
		}
	}
	else if (Work->GeometryData)
	{
		MatFlags.Set(ml::DrMdoCtlMatFlag_Ready);
	}
}

void ml::DrMdoCtlNom::UpdateOcclusion()
{
	if (not Work->OcclusionData)
	{
		return;
	}

	bool bAnyDisp = false;
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	mm::Bitmap32& ActiveVolumeBitmap = Work->OcclusionData->GetActiveVolumeBitmap();
	grlib::BufferArray2* UniformBlockArray = Work->OcclusionData->GetUniformBlockArray();

	for (uint32 i = 0; i < Work->OcclusionData->GetVolumeCount(); ++i)
	{
		const ml::bin::DrMdoOcclusionVolume* BinVolume = Work->OcclusionData->GetBinVolume(i);

		mm::Mat44 VolumeWorldMatrix = BinVolume->Matrix;

		if (BinVolume->Flags & ml::bin::DrMdoOcclusionBoxFlag_Node)
		{
			const mm::Mat44& NodeMatrix = NodeMatrices_Dbl[ml::DrDblPauseNow][BinVolume->NodeIndex];

			VolumeWorldMatrix = mm::Mat44::Mul(VolumeWorldMatrix, NodeMatrix);
		}

		VolumeWorldMatrix = mm::Mat44::Mul(VolumeWorldMatrix, WorldMatrix);

		float OcclusionRatio = Work->OcclusionData->GetVolumeOcclusionRatio(i);
		float CameraDistanceSqr = mm::Vec3::LengthSqr(mm::Mat44::GetTranslation(VolumeWorldMatrix) - ViewManager.GetCameraPos());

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
				float CosViewAngle = mm::Vec3::Dot(mm::Vec3::Normalize(-mm::Mat44::GetForward(VolumeWorldMatrix)), ViewManager.GetCameraDir());

				if (CosViewAngle >= BinVolume->CosViewAngleMin)
				{
					float ViewAngle = mm::Math::ACos(CosViewAngle);

					if (ViewAngle >= (BinVolume->ViewAngleMin * 0.3f))
					{
						OcclusionRatio *= 1.0f - ((ViewAngle - (BinVolume->ViewAngleMin * 0.3f)) / (BinVolume->ViewAngleMin * 0.7f));
					}

					ActiveVolumeBitmap.Set(i);
					bAnyDisp = true;
				}
				else
				{
					ActiveVolumeBitmap.Clear(i);
					OcclusionRatio = 0.0f;
				}
			}
			else
			{
				ActiveVolumeBitmap.Set(i);
				bAnyDisp = true;
			}
		}
		else
		{
			ActiveVolumeBitmap.Clear(i);
			OcclusionRatio = 0.0f;
		}

		grlib::Buffer2* UniformBlock = UniformBlockArray->Get(i);
		grlib::BufferWriter Writer(UniformBlock->GetBuffer());

		Writer.Float(OcclusionRatio);
		UniformBlock->Flush();

		Work->OcclusionData->SetVolumeMatrix(i, mm::Mat44::Mul(VolumeWorldMatrix, ViewManager.GetViewProjMatrix()));
	}

	if (bAnyDisp)
	{
		UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_VolumeOcclusion);
	}
}

void ml::DrMdoCtlNom::UpdateModelUniformBlock()
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	mm::Mat44 WorldViewMatrix = mm::Mat44::Mul(WorldMatrix, ViewManager.GetViewMatrix());
	mm::Mat44 WorldViewProjMatrix = mm::Mat44::Mul(WorldViewMatrix, ViewManager.GetProjMatrix(RenderFlags.Test(ml::DrMdoRenderFlag_Monitor)));
	mm::Vec4 ModelParams(Alpha, ModelScale, 0, 0);

	grlib::BufferWriter Writer;

	Writer.SetBuffer(Work->ModelUniformBlock->GetBuffer());
	Writer.Mat44Transpose(WorldViewProjMatrix);
	Writer.Mat34Transpose(WorldMatrix);
	Writer.Mat34Transpose(WorldViewMatrix);
	Writer.Vec4(ModelParams);

	Work->ModelUniformBlock->Flush();

	bool bUpdateOldData = not MatFlags.Test(ml::DrMdoCtlMatFlag_OldMatricesValid);

	if (bUpdateOldData)
	{
		Writer.SetBuffer(Work->ModelUniformBlock->GetOldBuffer());
		Writer.Mat44Transpose(WorldViewProjMatrix);
		Writer.Mat34Transpose(WorldMatrix);
		Writer.Mat34Transpose(WorldViewMatrix);
		Writer.Vec4(ModelParams);

		Work->ModelUniformBlock->FlushOld();
	}
}

void ml::DrMdoCtlNom::UpdateVolumeFadeUniformBlock()
{
	if (not Work->VolumeFadeData)
	{
		return;
	}

	float BoundsRadius = mm::Vec3::Distance(mm::Vec3(Work->BinModelData->BoundsMin) * ModelScale, mm::Vec3(Work->BinModelData->BoundsMax) * ModelScale);

	Work->VolumeFadeData->UpdateUniformBlock(ShaderParamData, Work->VolumeFadeUniformBlockArray, BoundsRadius);
}

void ml::DrMdoCtlNom::UpdateRimBloomUniformBlock()
{
	if (not Work->RimBloomData)
	{
		return;
	}

	Work->RimBloomData->UpdateUniformBlock(ShaderParamData, Work->RimBloomUniformBlock, UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_CameraOverlapAlpha), CameraOverlapAlphaFactor);
}

void ml::DrMdoCtlNom::UpdateShaderParams()
{
	if (not ShaderParamData)
	{
		return;
	}

	ShaderParamData->Update(Work->ShaderParamTableData);
}

void ml::DrMdoCtlNom::UpdateAfterImage()
{
	if (AfterImage and AfterImage->IsRelease())
	{
		mm::SafeDelete(DrawManager->GetSysMem(), AfterImage);
	}

	if (PendingAfterImage_Dbl[ml::DrDblPauseNow])
	{
		mm::SafeDelete(DrawManager->GetSysMem(), AfterImage);

		AfterImage = PendingAfterImage_Dbl[ml::DrDblPauseNow];
		PendingAfterImage_Dbl[ml::DrDblPauseNow] = nullptr;
	}

	if (AfterImage)
	{
		AfterImage->Update(Speed * DrawManager->GetSpeed());
	}
}

bool ml::DrMdoCtlNom::UpdateRenderList()
{
	ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	if (Work->OcclusionData)
	{
		const mm::Bitmap32& ActiveVolumeBitmap = Work->OcclusionData->GetActiveVolumeBitmap();
		ml::DrOccQueryObj* CurQuery = Work->OcclusionData->GetQueryGroup()->GetFirstQuery();

		for (uint32 i = 0; i < Work->OcclusionData->GetVolumeCount(); ++i)
		{
			float OcclusionRatio = 0.0f;

			if (ActiveVolumeBitmap.Test(i) and CurQuery)
			{
				uint32 ReferenceSamplesPassed = CurQuery->GetSamplesPassed();

				CurQuery = CurQuery->GetNextGroupQuery();

				if (CurQuery)
				{
					uint32 OcclusionSamplesPassed = CurQuery->GetSamplesPassed();

					if (ReferenceSamplesPassed != 0)
					{
						OcclusionRatio = mm::Math::FDiv(OcclusionSamplesPassed, ReferenceSamplesPassed);
					}
					else
					{
						OcclusionRatio = 1.0f;
					}

					CurQuery = CurQuery->GetNextGroupQuery();
				}
			}

			Work->OcclusionData->SetVolumeOcclusionRatio(i, OcclusionRatio);
		}
	}

	if (not MatFlags.TestAny(ml::DrMdoCtlMatFlag_NoVolumeClip, ml::DrMdoCtlMatFlag_BaseMap))
	{
		if (not DrawManager->GetCalcManager().GetClipManager().ClipTestVolumes(BoundsCenter, BoundsRadius))
		{
			UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_VolumeClip);
		}
	}

	UpdateMaterialAnimFirst(Speed * DrawManager->GetSpeed(), EtcParamData);
	UpdateTimers(nullptr);

	Work->MaterialRenderBitmap.Clear();

	bool bAnyRenderList = false;
	bool bAnyDepth = false;
	bool bAnyAlphaDepth = false;
	bool bLateAlphaRenderList = false;
	bool bEarlyAlphaRenderList = false;
	bool bCloudBackAlphaRenderList = false;

	RenderListBufferIndex = 0;

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		ml::DrMdoRenderListItem** RenderListHeads = &ModelRenderListHeads[i * ml::DrMdoRenderPass_COUNT];
		ml::DrMdoRenderListItem* RenderListTails[ml::DrMdoRenderPass_COUNT];
		ml::DrMdoRenderListItem** LateAlphaRenderListHead = nullptr;
		ml::DrMdoRenderListItem* LateAlphaRenderListTail = nullptr;
		ml::DrMdoRenderListItem** EarlyAlphaRenderListHead = nullptr;
		ml::DrMdoRenderListItem* EarlyAlphaRenderListTail = nullptr;
		ml::DrMdoRenderListItem** CloudBackAlphaRenderListHead = nullptr;
		ml::DrMdoRenderListItem* CloudBackAlphaRenderListTail = nullptr;

		for (uint32 j = 0; j < ml::DrMdoRenderPass_COUNT; ++j)
		{
			RenderListHeads[j] = nullptr;
			RenderListTails[j] = nullptr;
		}

		if (LateAlphaSortObj)
		{
			LateAlphaRenderListHead = &LateAlphaRenderListHeads[i];
			*LateAlphaRenderListHead = nullptr;
		}

		if (EarlyAlphaSortObj)
		{
			EarlyAlphaRenderListHead = &EarlyAlphaRenderListHeads[i];
			*EarlyAlphaRenderListHead = nullptr;
		}

		if (CloudBackAlphaSortObj)
		{
			CloudBackAlphaRenderListHead = &CloudBackAlphaRenderListHeads[i];
			*CloudBackAlphaRenderListHead = nullptr;
		}

		if (Alpha > 0.02f)
		{
			const ml::bin::DrMdoModel* BinModel = &Work->BinModels[i];
			const ml::bin::DrMdoMesh* BinMeshes = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset);

			for (uint32 j = 0; j < BinModel->MeshCount; ++j)
			{
				bool bAlpha = false;
				const ml::bin::DrMdoMesh* BinMesh = &BinMeshes[j];
				float AlphaTableValue = AlphaTableData->GetAlpha(BinMesh->AlphaTableIndex);
				float VolumeFadeRatio = 0.0f;

				if (Work->VolumeFadeData)
				{
					uint32 VolumeFadeMeshIndex;

					if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Part)
					{
						VolumeFadeMeshIndex = PartData->GetPart(BinMesh->PartIndex).GetVolumeFadeMeshIndex();
					}
					else
					{
						VolumeFadeMeshIndex = 0;
					}

					VolumeFadeRatio = Work->VolumeFadeData->GetRatio(VolumeFadeMeshIndex);
				}

				if ((Work->Materials[BinMesh->MaterialIndex].GetAlpha() * AlphaTableValue) > 0.001f and VolumeFadeRatio < 1.0f)
				{
					bool bLodFadingOut = AlphaTableData->IsFadingOut(BinMesh->AlphaTableIndex);

					if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Opacity)
					{
						PushRenderList(RenderListHeads[ml::DrMdoRenderPass_Opacity], RenderListTails[ml::DrMdoRenderPass_Opacity], j);

						RenderFlags.Set(ml::DrMdoRenderFlag_Opacity);

						bAnyRenderList = true;

						if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_OpacityAlpha)
						{
							if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
							{
								PushRenderList(RenderListHeads[ml::DrMdoRenderPass_Alpha], RenderListTails[ml::DrMdoRenderPass_Alpha], j);

								RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);
							}
						}
						else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness)
						{
							PushRenderList(RenderListHeads[ml::DrMdoRenderPass_Thickness], RenderListTails[ml::DrMdoRenderPass_Thickness], j);

							RenderFlags.Set(ml::DrMdoRenderFlag_Thickness);
						}

						if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Depth)
						{
							bAnyDepth = true;

							if (AlphaTableValue <= 0.99f)
							{
								bAnyAlphaDepth = true;
							}
						}

						if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Shadow and not bLodFadingOut)
						{
							if (VolumeFadeRatio < 0.5f and Alpha >= 0.5f)
							{
								UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_ShadowRenderList);

								PushRenderList(RenderListHeads[ml::DrMdoRenderPass_Shadow], RenderListTails[ml::DrMdoRenderPass_Shadow], j);
							}
						}
					}
					else
					{
						if (bLodFadingOut)
						{
							continue;
						}

						if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_GBufferLast)
						{
							PushRenderList(RenderListHeads[ml::DrMdoRenderPass_GBufferLast], RenderListTails[ml::DrMdoRenderPass_GBufferLast], j);

							RenderFlags.Set(ml::DrMdoRenderFlag_GBufferLast);

							bAnyRenderList = true;
						}
						else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Alpha)
						{
							if (BinMesh->Flags & (ml::bin::DrMdoMeshFlag_LateAlpha | ml::bin::DrMdoMeshFlag_EarlyAlpha | ml::bin::DrMdoMeshFlag_CloudBackAlpha))
							{
								if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_LateAlpha)
								{
									PushRenderList(*LateAlphaRenderListHead, LateAlphaRenderListTail, j);

									RenderFlags.Set(ml::DrMdoRenderFlag_LateAlpha);

									bLateAlphaRenderList = true;
								}
								else if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_EarlyAlpha)
								{
									PushRenderList(*EarlyAlphaRenderListHead, EarlyAlphaRenderListTail, j);

									RenderFlags.Set(ml::DrMdoRenderFlag_EarlyAlpha);

									bEarlyAlphaRenderList = true;
								}
								else
								{
									PushRenderList(*CloudBackAlphaRenderListHead, CloudBackAlphaRenderListTail, j);

									RenderFlags.Set(ml::DrMdoRenderFlag_CloudBackAlpha);

									bCloudBackAlphaRenderList = true;
								}
							}
							else
							{
								PushRenderList(RenderListHeads[ml::DrMdoRenderPass_Alpha], RenderListTails[ml::DrMdoRenderPass_Alpha], j);

								RenderFlags.Set(ml::DrMdoRenderFlag_Alpha);

								bAnyRenderList = true;
							}

							bAlpha = true;
						}
						else if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_SpAlpha)
						{
							PushRenderList(RenderListHeads[ml::DrMdoRenderPass_SpAlpha], RenderListTails[ml::DrMdoRenderPass_SpAlpha], j);

							RenderFlags.Set(ml::DrMdoRenderFlag_SpAlpha);

							bAnyRenderList = true;
							bAlpha = true;
						}
					}

					Work->MaterialRenderBitmap.Set(BinMesh->MaterialIndex);

					if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_LightPrepass)
					{
						PushRenderList(RenderListHeads[ml::DrMdoRenderPass_LightPrepass], RenderListTails[ml::DrMdoRenderPass_LightPrepass], j);

						RenderFlags.Set(ml::DrMdoRenderFlag_LightPrepass);

						bAnyRenderList = true;
					}

					if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Refraction)
					{
						PushRenderList(RenderListHeads[ml::DrMdoRenderPass_Refraction], RenderListTails[ml::DrMdoRenderPass_Refraction], j);

						RenderFlags.Set(ml::DrMdoRenderFlag_Refraction);

						bAnyRenderList = true;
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

					if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Volume)
					{
						RenderFlags.Set(ml::DrMdoRenderFlag_Volume);

						mm::Vec3 VolumePos = mm::Mat44::TransformPos(WorldMatrix, Work->BinVolumeLights[BinMesh->VolumePosIndex].Position);

						DrawManager->GetPixelManager().GetPostManager().GetVolume().SetVolumePosition(VolumePos);
						DrawManager->GetModelManager().GetRenderInfo().bVolume = true;
					}

					if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_FullscreenShadow)
					{
						RenderFlags.Set(ml::DrMdoRenderFlag_FullscreenShadow);
					}

					const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[BinMesh->MaterialIndex];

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
		}
	}

	bool bClipped = false;

	if (MatFlags.Test(ml::DrMdoCtlMatFlag_NoOcclusionQuery))
	{
		if (ClipData->IsClipNoOcclusionQuery(ViewManager, BoundsCenter, BoundsRadius))
		{
			OcclusionQuerySamplesPassed = 0;

			bClipped = true;
		}
		else
		{
			OcclusionQuerySamplesPassed = 80000000;
		}
	}
	else
	{
		if (ClipData->IsClip(ViewManager, BoundsCenter, BoundsSize, BoundsRadius, MatFlags.Test(ml::DrMdoCtlMatFlag_SceneReset) or ViewManager.IsSceneReset()))
		{
			if (Flags.Test(ml::DrMdoCtlFlag_Clip))
			{
				OcclusionQuerySamplesPassed = 0;

				if (ClipData->IsFrustumClip())
				{
					bGpuRender = false;
					GpuRenderRemaining = 0.0f;

					bClipped = true;
				}
				else
				{
					if (ClipData->IsOcclusionQuery())
					{
						UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_ClipOcclusion);
					}

					if (not MatFlags.Test(ml::DrMdoCtlMatFlag_NoGpuClip))
					{
						bGpuRender = false;
						GpuRenderRemaining = 0.0f;

						bClipped = true;
					}
				}
			}
			else
			{
				if (ClipData->IsFrustumClip())
				{
					OcclusionQuerySamplesPassed = 0;

					bClipped = true;
				}
				else
				{
					OcclusionQuerySamplesPassed = ClipData->GetOcclusionQuerySamplesPassed();

					if (ClipData->IsOcclusionQuery())
					{
						UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_ClipOcclusion);
					}
				}
			}
		}
		else
		{
			if (ClipData->IsOcclusionQuery())
			{
				OcclusionQuerySamplesPassed = ClipData->GetOcclusionQuerySamplesPassed();
				UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_ClipOcclusion);
			}
			else
			{
				OcclusionQuerySamplesPassed = 80000000;
			}
		}
	}

	UpdateTextureStreaming();

	if (bClipped)
	{
		return false;
	}

	if (Alpha <= 0.02f)
	{
		return false;
	}

	if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_VolumeClip))
	{
		return false;
	}

	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
	{
		return false;
	}

	if (ViewManager.IsSceneReset())
	{
		MatFlags.Set(ml::DrMdoCtlMatFlag_SceneReset);
	}
	else
	{
		MatFlags.Clear(ml::DrMdoCtlMatFlag_SceneReset);
	}

	if (bAnyDepth and (Alpha < 1.0f or bAnyAlphaDepth))
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_AlphaDepth);
	}

	if (bAnyDepth and not MatFlags.Test(ml::DrMdoCtlMatFlag_BaseMap))
	{
		if (OcclusionQuerySamplesPassed >= DrawManager->GetSeparateDepthPrepassSampleCount(ViewIndex) and DrawManager->IsSeparateDepthPrepassEnabled())
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_DepthPrepassSeparate);
			RenderFlags.Set(ml::DrMdoRenderFlag_DepthPrepassForced);
		}
		else if (RenderFlags.Test(ml::DrMdoRenderFlag_AlphaDepth))
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_DepthPrepassForced);
		}
	}

	if (Work->VolumeFadeData)
	{
		for (uint32 i = 0; i < Work->VolumeFadeData->GetMeshCount(); ++i)
		{
			float VolumeFadeRatio = Work->VolumeFadeData->GetRatio(i);

			if (VolumeFadeRatio > 0.0f and VolumeFadeRatio < 1.0f)
			{
				RenderFlags.Clear(ml::DrMdoRenderFlag_DepthPrepassForced);

				break;
			}
		}
	}

	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_RenderListCreated))
	{
		UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_OldRenderStale);
	}

	if (MatFlags.Test(ml::DrMdoCtlMatFlag_DepthPrepass))
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_DepthPrepass);
	}

	if (RenderFlags.Test(ml::DrMdoRenderFlag_DepthPrepassForced))
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_DepthPrepass);
		MatFlags.Set(ml::DrMdoCtlMatFlag_DepthPrepassForced);
	}
	else
	{
		MatFlags.Clear(ml::DrMdoCtlMatFlag_DepthPrepassForced);
	}

	if (RenderFlags.Test(ml::DrMdoRenderFlag_AlphaDepth))
	{
		MatFlags.Set(ml::DrMdoCtlMatFlag_AlphaDepth);
	}
	else
	{
		MatFlags.Clear(ml::DrMdoCtlMatFlag_AlphaDepth);
	}

	if (bAnyRenderList)
	{
		RenderFlags.Set(ml::DrMdoRenderFlag_RenderList);

		if (not Flags.Test(ml::DrMdoCtlFlag_Group))
		{
			if (MatFlags.Test(ml::DrMdoCtlMatFlag_BaseMap))
			{
				DrawManager->GetModelManager().GetZSortManager().AddObjWorldBack(SortObj);
			}
			else
			{
				DrawManager->GetModelManager().GetZSortManager().AddObjWorld(SortObj, BoundsCenter);
			}
		}
	}

	if (bLateAlphaRenderList)
	{
		DrawManager->GetModelManager().GetZSortManager().AddObjLateAlpha(LateAlphaSortObj, BoundsCenter);
	}

	if (bEarlyAlphaRenderList)
	{
		DrawManager->GetModelManager().GetZSortManager().AddObjEarlyAlpha(EarlyAlphaSortObj, BoundsCenter);
	}

	if (bCloudBackAlphaRenderList)
	{
		DrawManager->GetModelManager().GetZSortManager().AddObjCloudBack(CloudBackAlphaSortObj);
	}

	if (bAnyRenderList or bLateAlphaRenderList or bEarlyAlphaRenderList or bCloudBackAlphaRenderList)
	{
		DrawManager->GetModelManager().GetRenderInfo().bModel = true;
	}

	return true;
}

void ml::DrMdoCtlNom::UpdateShadowRender(bool bInAnyRender)
{
	if (MatFlags.Test(ml::DrMdoCtlMatFlag_BaseMap))
	{
		return;
	}

	if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_VolumeClip))
	{
		return;
	}

	if (not UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_ShadowRenderList))
	{
		return;
	}

	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
	{
		return;
	}

	if (Alpha <= 0.2f)
	{
		return;
	}

	ml::DrPixelShadowCacheManager& ShadowCacheManager = DrawManager->GetPixelManager().GetShadowCacheManager();
	ml::DrPixelShadowManager& ShadowManager = DrawManager->GetPixelManager().GetShadowManager();

	if (ViewIndex == 0)
	{
		uint32 TableBitmap = ShadowCacheManager.ClipTestShadowMap(BoundsCenter, BoundsRadius, bInAnyRender);

		if (mm::Bit::Test(TableBitmap, 0))
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_ShadowMapTable1);
		}

		if (mm::Bit::Test(TableBitmap, 1))
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_ShadowMapTable2);
		}

		if (mm::Bit::Test(TableBitmap, 2))
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_ShadowMapTable3);
		}

		if (TableBitmap)
		{
			if (ShadowManager.AddSunShadowCaster(BoundsCenter, BoundsRadius))
			{
				RenderFlags.Set(ml::DrMdoRenderFlag_CharShadow);
			}
		}

		if (MatFlags.Test(ml::DrMdoCtlMatFlag_ExpressDraw))
		{
			RenderFlags.Clear(ml::DrMdoRenderFlag_ShadowMapTable3);
			RenderFlags.Clear(ml::DrMdoRenderFlag_ShadowMapTable2);

			if (not bInAnyRender)
			{
				RenderFlags.Clear(ml::DrMdoRenderFlag_ShadowMapTable1);
			}
		}
		else
		{
			if (BoundsRadius <= 20.0f)
			{
				RenderFlags.Clear(ml::DrMdoRenderFlag_ShadowMapTable3);
			}

			if (BoundsRadius <= 2.0f)
			{
				RenderFlags.Clear(ml::DrMdoRenderFlag_ShadowMapTable2);
			}
		}

		if (RenderFlags.TestAny(ml::DrMdoRenderFlag_ShadowMapTable1, ml::DrMdoRenderFlag_ShadowMapTable2, ml::DrMdoRenderFlag_ShadowMapTable3) and not bInAnyRender)
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_ShadowOnly);
		}
	}
	else
	{
		ShadowManager.AddSunShadowCaster(BoundsCenter, BoundsRadius);
	}
}

void ml::DrMdoCtlNom::RenderPass(ml::DrMdoRenderPass InPass)
{
	if (NodeCount)
	{
		WaitBeginVertexWeights();

		uint32 DispLodBitmap = LodData->GetDispBitmap();

		static ml::DrMdoWeightsPass RenderPassToWeightPass[] =
		{
			ml::DrMdoWeightsPass_Opacity,
			ml::DrMdoWeightsPass_GBufferLast,
			ml::DrMdoWeightsPass_Refraction,
			ml::DrMdoWeightsPass_LightPrepass,
			ml::DrMdoWeightsPass_Alpha,
			ml::DrMdoWeightsPass_Alpha,
			ml::DrMdoWeightsPass_Opacity,
			ml::DrMdoWeightsPass_Opacity,
		};

		if (InPass == ml::DrMdoRenderPass_Opacity)
		{
			if (ParticleMesh and ParticleMesh->IsRender())
			{
				DispLodBitmap |= 1;
			}

			UpdateVertexWeights(RenderPassToWeightPass[InPass], DispLodBitmap, false);
			UpdateVertexWeights(RenderPassToWeightPass[InPass], DispLodBitmap, true);
		}
		else
		{
			UpdateVertexWeights(RenderPassToWeightPass[InPass], DispLodBitmap, false);
		}

		WaitEndVertexWeights();
	}

	if (InPass == ml::DrMdoRenderPass_Opacity and not RenderFlags.Test(ml::DrMdoRenderFlag_DepthPrepassSeparate))
	{
		ml::DrAPCache& APCache = DrawManager->GetAPCache();

		ClearActiveRenderState();
		APCache.BeginInlineDepthRender();
		RenderDepthPass();
		APCache.EndInlineDepthRender();
	}

	BeginRenderPass(InPass);
	ClearActiveRenderState();

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		if (const ml::DrMdoRenderListItem* RenderListHead = ModelRenderListHeads[i * ml::DrMdoRenderPass_COUNT + InPass])
		{
			RenderModel(&Work->BinModels[i], RenderListHead);
		}
	}
}

void ml::DrMdoCtlNom::RenderEarlyAlphaPass()
{
	if (NodeCount)
	{
		WaitBeginVertexWeights();
		UpdateVertexWeights(ml::DrMdoWeightsPass_Alpha, LodData->GetDispBitmap(), false);
		WaitEndVertexWeights();
	}

	BeginRenderPass(ml::DrMdoRenderPass_Alpha);
	ClearActiveRenderState();

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		if (const ml::DrMdoRenderListItem* RenderListHead = EarlyAlphaRenderListHeads[i])
		{
			RenderModel(&Work->BinModels[i], RenderListHead);
		}
	}
}

void ml::DrMdoCtlNom::RenderLateAlphaPass()
{
	if (NodeCount)
	{
		WaitBeginVertexWeights();
		UpdateVertexWeights(ml::DrMdoWeightsPass_Alpha, LodData->GetDispBitmap(), false);
		WaitEndVertexWeights();
	}

	BeginRenderPass(ml::DrMdoRenderPass_Alpha);
	ClearActiveRenderState();

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		if (const ml::DrMdoRenderListItem* RenderListHead = LateAlphaRenderListHeads[i])
		{
			RenderModel(&Work->BinModels[i], RenderListHead);
		}
	}
}

void ml::DrMdoCtlNom::RenderCloudBackAlphaPass()
{
	if (NodeCount)
	{
		WaitBeginVertexWeights();
		UpdateVertexWeights(ml::DrMdoWeightsPass_Alpha, LodData->GetDispBitmap(), false);
		WaitEndVertexWeights();
	}

	BeginRenderPass(ml::DrMdoRenderPass_Alpha);
	ClearActiveRenderState();

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		if (const ml::DrMdoRenderListItem* RenderListHead = CloudBackAlphaRenderListHeads[i])
		{
			RenderModel(&Work->BinModels[i], RenderListHead);
		}
	}
}

void ml::DrMdoCtlNom::RenderDepthPass()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrMdoRenderDepthPassType DepthPassType = ml::DrMdoRenderDepthPassType_Depth;

	BeginDepthPass();

	bool bSkipToonOutline = not PostParams.bToonOutline or ScreenShare < PostParams.ToonOutlineOffScreenShare;

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		if (const ml::DrMdoRenderListItem* RenderListItem = ModelRenderListHeads[i * ml::DrMdoRenderPass_COUNT + ml::DrMdoRenderPass_Opacity])
		{
			do
			{
				const ml::bin::DrMdoModel* BinModel = &Work->BinModels[i];
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, RenderListItem->MeshIndex);

				if (not (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Depth))
				{
					continue;
				}

				if (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness)
				{
					continue;
				}

				if (not (BinMesh->Flags & ml::bin::DrMdoMeshFlag_DepthPrepass))
				{
					if ((BinMesh->Flags & ml::bin::DrMdoMeshFlag_NoForcedDepthPrepass) or not MatFlags.Test(ml::DrMdoCtlMatFlag_DepthPrepassForced))
					{
						continue;
					}
				}

				if (Work->VolumeFadeData)
				{
					uint32 VolumeFadeMeshIndex;

					if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Part)
					{
						VolumeFadeMeshIndex = PartData->GetPart(BinMesh->PartIndex).GetVolumeFadeMeshIndex();
					}
					else
					{
						VolumeFadeMeshIndex = 0;
					}

					if (Work->VolumeFadeData->GetRatio(VolumeFadeMeshIndex) > 0.0f)
					{
						continue;
					}
				}

				if ((BinMesh->Flags & ml::bin::DrMdoMeshFlag_ToonOutline))
				{
					if (bSkipToonOutline or AlphaTableData->GetAlpha(BinMesh->AlphaTableIndex) < 1.0f)
					{
						continue;
					}
				}

				RenderMeshDepth(BinMesh, NodeCount >= 1, AlphaTableData, BinMesh->AlphaTableIndex, DepthPassType);
			}
			while (IterRenderList(RenderListItem));
		}
	}
}

void ml::DrMdoCtlNom::RenderThicknessPass(bool bInFirstPass)
{
	ml::DrMdoRenderDepthPassType DepthPassType = bInFirstPass ? ml::DrMdoRenderDepthPassType_ThicknessFirst : ml::DrMdoRenderDepthPassType_ThicknessSecond;

	BeginDepthPass();

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		if (const ml::DrMdoRenderListItem* RenderListItem = ModelRenderListHeads[i * ml::DrMdoRenderPass_COUNT + ml::DrMdoRenderPass_Thickness])
		{
			do
			{
				const ml::bin::DrMdoModel* BinModel = &Work->BinModels[i];
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, RenderListItem->MeshIndex);

				if (not (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Depth))
				{
					continue;
				}

				if (not (BinMesh->RenderFlags & ml::bin::DrMdoMeshRenderFlag_Thickness))
				{
					continue;
				}

				if (Work->VolumeFadeData)
				{
					uint32 VolumeFadeMeshIndex;

					if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Part)
					{
						VolumeFadeMeshIndex = PartData->GetPart(BinMesh->PartIndex).GetVolumeFadeMeshIndex();
					}
					else
					{
						VolumeFadeMeshIndex = 0;
					}

					if (Work->VolumeFadeData->GetRatio(VolumeFadeMeshIndex) > 0.43f)
					{
						continue;
					}
				}

				RenderMeshDepth(BinMesh, NodeCount >= 1, AlphaTableData, BinMesh->AlphaTableIndex, DepthPassType);
			}
			while (IterRenderList(RenderListItem));
		}
	}
}

void ml::DrMdoCtlNom::RenderShadowMap()
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrPixelShadowCacheManager& ShadowCacheManager = DrawManager->GetPixelManager().GetShadowCacheManager();

	APCache.BeginShadowRender();

	if (RenderFlags.Test(ml::DrMdoRenderFlag_ShadowMapTable1))
	{
		grlib::State::SetDepthStencilTargetOnly(ShadowCacheManager.GetDepthTarget(0), true);

		ActiveShadowUniformBlock = ShadowCacheManager.GetUniformBlock(0);

		RenderShadowPass();
	}

	if (RenderFlags.Test(ml::DrMdoRenderFlag_ShadowMapTable2))
	{
		grlib::State::SetDepthStencilTargetOnly(ShadowCacheManager.GetDepthTarget(1), true);

		ActiveShadowUniformBlock = ShadowCacheManager.GetUniformBlock(1);

		RenderShadowPass();
	}

	if (RenderFlags.Test(ml::DrMdoRenderFlag_ShadowMapTable3))
	{
		grlib::State::SetDepthStencilTargetOnly(ShadowCacheManager.GetDepthTarget(2), true);

		ActiveShadowUniformBlock = ShadowCacheManager.GetUniformBlock(2);

		RenderShadowPass();
	}

	ActiveShadowUniformBlock = nullptr;

	APCache.EndShadowRender();

	DrawManager->GetPixelManager().ResetRenderTarget();
	DrawManager->GetPixelManager().SetColorTargets(ml::DrPixelGBufferColorTargetFlag_Base);
	DrawManager->GetPixelManager().SetRenderViewport();
}

void ml::DrMdoCtlNom::RenderShadowPass()
{
	ClearActiveRenderState();

	for (uint32 i = 0; i < Work->ModelCount; ++i)
	{
		if (const ml::DrMdoRenderListItem* RenderListItem = ModelRenderListHeads[i * ml::DrMdoRenderPass_COUNT + ml::DrMdoRenderPass_Shadow])
		{
			do
			{
				const ml::bin::DrMdoModel* BinModel = &Work->BinModels[i];
				const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, BinModel->MeshesOffset, RenderListItem->MeshIndex);

				RenderMeshShadow(BinMesh, NodeCount >= 1);
			}
			while (IterRenderList(RenderListItem));
		}
	}
}

void ml::DrMdoCtlNom::RenderModel(const ml::bin::DrMdoModel* InBinModel, const ml::DrMdoRenderListItem* InRenderListHead)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	float StoredAlpha = Alpha;
	bool bSkipToonOutline = not PostParams.bToonOutline or ScreenShare < PostParams.ToonOutlineOffScreenShare;

	const ml::DrMdoRenderListItem* RenderListItem = InRenderListHead;

	do
	{
		const ml::bin::DrMdoMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoMesh>(Work->BinModelData, InBinModel->MeshesOffset, RenderListItem->MeshIndex);
		bool bVolumeFade = false;

		if (Work->VolumeFadeData)
		{
			uint32 VolumeFadeMeshIndex;

			if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Part)
			{
				VolumeFadeMeshIndex = PartData->GetPart(BinMesh->PartIndex).GetVolumeFadeMeshIndex();
			}
			else
			{
				VolumeFadeMeshIndex = 0;
			}

			bVolumeFade = Work->VolumeFadeData->GetRatio(VolumeFadeMeshIndex) > 0.0f;
		}

		if ((BinMesh->Flags & ml::bin::DrMdoMeshFlag_ToonOutline))
		{
			if (bSkipToonOutline or bVolumeFade or AlphaTableData->GetAlpha(BinMesh->AlphaTableIndex) < 1.0f)
			{
				continue;
			}
		}

		bool bLodBlend = false;

		if (ActiveRenderPass == ml::DrMdoRenderPass_Opacity)
		{
			bLodBlend = AlphaTableData->IsFadingOut(BinMesh->AlphaTableIndex);
		}

		if (bVolumeFade)
		{
			RenderFlags.Set(ml::DrMdoRenderFlag_MaskedDepthWrite);
		}

		if (BinMesh->Flags & ml::bin::DrMdoMeshFlag_Part)
		{
			const ml::DrMdoPart& Part = PartData->GetPart(BinMesh->PartIndex);

			RenderMesh(BinMesh, Part.GetVolumeFadeMeshIndex(), bLodBlend);
		}
		else
		{
			RenderMesh(BinMesh, 0, bLodBlend);
		}

		if (bVolumeFade)
		{
			RenderFlags.Clear(ml::DrMdoRenderFlag_MaskedDepthWrite);
		}
	}
	while (IterRenderList(RenderListItem));

	Alpha = StoredAlpha;
}

void ml::DrMdoCtlNom::CreateAfterImage(const ml::DrMdoAfterImageParams& InParams)
{
	mm::SafeRelease(AfterImage);

	PendingAfterImage_Dbl[ml::DrDblNext] = mm::New<ml::DrMdoAfterImage>(MM_TAG_ALLOC(DrawManager->GetSysMem()), this, InParams);
}

void ml::DrMdoCtlNom::RemoveAfterImage()
{
	mm::SafeRelease(AfterImage);
	mm::SafeRelease(PendingAfterImage_Dbl[ml::DrDblPauseNow]);
	mm::SafeDelete(DrawManager->GetSysMem(), PendingAfterImage_Dbl[ml::DrDblNext]);
}

void ml::DrMdoCtlNom::Clone(ml::DrMdoCtlNom* InCloneModel)
{
	for (uint32 i = 0; i < Work->MaterialCount; ++i)
	{
		ml::DrMdoMaterial& Material = Work->Materials[i];
		ml::DrMdoMaterial& CloneMaterial = InCloneModel->Work->Materials[i];

		Material.SetColor(CloneMaterial.GetColor());
		Material.SetAlphaTestRef(CloneMaterial.GetAlphaTestRef());
	}

	if (PartData)
	{
		for (uint32 i = 0; i < PartData->GetPartCount(); ++i)
		{
			ml::DrMdoPart& Part = PartData->GetPart(i);
			ml::DrMdoPart& ClonePart = InCloneModel->PartData->GetPart(i);

			Part.ResetAlpha(ClonePart.GetAlpha(true));
		}
	}

	PendingAlpha_Dbl[0] = InCloneModel->PendingAlpha_Dbl[0];
	PendingAlpha_Dbl[1] = InCloneModel->PendingAlpha_Dbl[1];
	Alpha = InCloneModel->Alpha;
	Speed = InCloneModel->Speed;
	MatFlags = InCloneModel->MatFlags;
	WorldMatrix = InCloneModel->WorldMatrix;
	mm::Mem::CopyN(NodeMatrices_Dbl[0], InCloneModel->NodeMatrices_Dbl[ml::DrDblPauseNow], NodeCount);
	mm::Mem::CopyN(NodeMatrices_Dbl[1], InCloneModel->NodeMatrices_Dbl[ml::DrDblPauseNow], NodeCount);

	if (MorphParamsData)
	{
		for (uint32 i = 0; i < MorphParamsData->GetParamCount(); ++i)
		{
			MorphParamsData->SetParamValue(i, InCloneModel->MorphParamsData->GetParamValue(i));
		}
	}

	if (EtcParamData)
	{
		for (uint32 i = 0; i < EtcParamData->GetParamCount(); ++i)
		{
			EtcParamData->ResetParamValue(i, InCloneModel->EtcParamData->GetParamValue(i));
		}
	}
}

ml::DrMdoPartData* ml::DrMdoCtlNom::GetPartData() const
{
	return PartData;
}

ml::DrMdoEtcParamData* ml::DrMdoCtlNom::GetEtcParamData() const
{
	return EtcParamData;
}

ml::DrMdoParticleMesh* ml::DrMdoCtlNom::GetParticleMesh() const
{
	return ParticleMesh;
}

const char* ml::DrMdoCtlNom::GetStreamingFilePath() const
{
	return StreamingFilePath;
}
