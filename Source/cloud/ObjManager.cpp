#include "ObjManager.h"

#include "ModelData.h"
#include "ModelManager.h"
#include "PlaneManager.h"
#include "ReductionManager.h"
#include "SkyManager.h"

#include "grlib/BufferWriter.h"

#include "ml/DrDrawWorkInfo.h"

cloud::ObjManager::ObjManager()
{
	Params = mm::New<cloud::ObjParams>(MM_TAG_ALLOC(cloud::Mem_Work));
	ReductionManager = mm::New<cloud::ReductionManager>(MM_TAG_ALLOC(cloud::Mem_Work));
}

cloud::ObjManager::~ObjManager()
{
	Finalize();
}

void cloud::ObjManager::Initialize()
{
	Params->FogUniformBlock.Initialize(0x70, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	Params->FogUniformBlock.SetDebugName("Cloud fog");

	SkyManager = mm::New<cloud::SkyManager>(MM_TAG_ALLOC(cloud::Mem_Work));
	PlaneManager = mm::New<cloud::PlaneManager>(MM_TAG_ALLOC(cloud::Mem_Work));
	ModelManager = mm::New<cloud::ModelManager>(MM_TAG_ALLOC(cloud::Mem_Work));
}

void cloud::ObjManager::Finalize()
{
	ModelDataList.DeleteAll(cloud::Mem_Work);

	mm::SafeDelete(cloud::Mem_Work, ModelManager);
	mm::SafeDelete(cloud::Mem_Work, PlaneManager);
	mm::SafeDelete(cloud::Mem_Work, SkyManager);
	mm::SafeDelete(cloud::Mem_Work, Params);
	mm::SafeDelete(cloud::Mem_Work, ReductionManager);
}

bool cloud::ObjManager::Update(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	Params->bModelSkipRender = true;
	Params->bSkySkipRender = false;
	Params->bPlaneSkipRender = false;
	Params->bPlaneSideSkipRender = true;
	Params->bHole = false;

	UpdateParams(InDrawWorkInfo);

	if (not IsRender())
	{
		return false;
	}

	ReductionManager->UpdateTargets();

	for (auto Iter = ModelDataList.Iter(); Iter; ++Iter)
	{
		cloud::ModelData* ModelData = *Iter;

		if (not ModelData->Update())
		{
			Iter.DeleteCurrent(cloud::Mem_Work);
		}
	}

	SkyManager->Update();
	PlaneManager->Update();
	ModelManager->Update();

	if (Params->bModelSkipRender and Params->bSkySkipRender and Params->bPlaneSkipRender and Params->bPlaneSideSkipRender)
	{
		return false;
	}

	grlib::BufferWriter Writer(Params->FogUniformBlock.GetBuffer());

	Writer.Vec3(Params->DrawWorkInfo->FogUpViewDir);
	Writer.Float(Params->DrawWorkInfo->FogSkyIntensity);
	Writer.Vec3(Params->DrawWorkInfo->FogSunViewDir);
	Writer.Float(0.0f);
	Writer.Vec3(Params->DrawWorkInfo->FogColor);
	Writer.Float(0.0f);
	Writer.Vec3(Params->DrawWorkInfo->FogHorizonColor);
	Writer.Float(Params->DrawWorkInfo->FogHorizonFalloff);
	Writer.Vec3(Params->DrawWorkInfo->FogSunColor);
	Writer.Float(Params->DrawWorkInfo->FogSunFalloff);
	Writer.Float(Params->DrawWorkInfo->FogNear);
	Writer.Float(1.0f / (Params->DrawWorkInfo->FogFar - Params->DrawWorkInfo->FogNear));
	Writer.Float(Params->DrawWorkInfo->FogFalloff);
	Writer.Float(Params->DrawWorkInfo->FogDensity);
	Writer.Float(Params->PlaneHeight);
	Writer.Float(1.0f / Params->Model.HeightFogRange);
	Writer.Float(Params->Model.HeightFogDensity);
	Writer.Float(0.0f);

	Params->FogUniformBlock.Flush();
	ReductionManager->UpdateUniforms();

	return true;
}

void cloud::ObjManager::UpdateParams(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	Params->DrawWorkInfo = InDrawWorkInfo;
	Params->InvViewMatrix = InDrawWorkInfo->InvViewMatrix;
	Params->ViewMatrix = InDrawWorkInfo->ViewMatrix;
	Params->CameraPos = InDrawWorkInfo->CameraPos;
	Params->CameraDir = InDrawWorkInfo->CameraDir;
	Params->ViewRotationMatrix = mm::Mat44::RotationMatrix(InDrawWorkInfo->ViewMatrix);
	Params->ColorTarget = InDrawWorkInfo->ColorTarget;
	Params->PackedDepthTarget = InDrawWorkInfo->PackedDepthTarget;
	Params->PackedDepthCopyTarget = InDrawWorkInfo->PackedDepthCopyTarget;
	Params->BloomTarget = InDrawWorkInfo->BloomTarget;
	Params->DepthStencilTarget = InDrawWorkInfo->DepthStencilTarget;
	Params->DownDepthTarget = InDrawWorkInfo->DownDepthTarget;
	Params->ShadowDepthTarget = InDrawWorkInfo->ShadowMapDepthTarget[2];
	Params->RenderWidth = InDrawWorkInfo->RenderWidth;
	Params->RenderHeight = InDrawWorkInfo->RenderHeight;
	Params->AspectRatio = InDrawWorkInfo->AspectRatio;
	Params->Fov = InDrawWorkInfo->Fov;
	Params->Near = InDrawWorkInfo->Near;
	Params->Far = InDrawWorkInfo->Far;
	Params->AmbientColor = InDrawWorkInfo->AmbientColor;
	Params->SunColor = InDrawWorkInfo->SunColor;
	Params->SunDirection = InDrawWorkInfo->SunDirection;
	Params->ShadowStrength = InDrawWorkInfo->SunShadowStrength;
	Params->ShadowDepthBias = InDrawWorkInfo->ShadowMapDepthBias[2];
	Params->ShadowMatrix = InDrawWorkInfo->ShadowMapMatrix[2];
	Params->ProjMatrix = InDrawWorkInfo->ProjMatrixNoJitter;
	Params->InvProjMatrix = InDrawWorkInfo->InvProjMatrixNoJitter;
	Params->bInsidePlane = InDrawWorkInfo->CameraPos.Y <= ((Params->PlaneHeight + InDrawWorkInfo->Near) + 0.2f);
}

void cloud::ObjManager::Render()
{
	ReductionManager->Render();

	SkyManager->Render();

	PlaneManager->RenderFirst();
	ModelManager->RenderFirst();

	PlaneManager->RenderLast();
	ModelManager->RenderLast();
}

cloud::ModelData* cloud::ObjManager::CreateModelData(const void* BinData)
{
	cloud::ModelData* Data = mm::New<cloud::ModelData>(MM_TAG_ALLOC(cloud::Mem_Work));

	Data->Initialize(BinData);

	ModelDataList.Add(Data);

	return Data;
}

cloud::SkyManager& cloud::ObjManager::GetSkyManager()
{
	return *SkyManager;
}

cloud::PlaneManager& cloud::ObjManager::GetPlaneManager()
{
	return *PlaneManager;
}

cloud::ModelManager& cloud::ObjManager::GetModelManager()
{
	return *ModelManager;
}

cloud::ObjParams& cloud::ObjManager::GetParams()
{
	return *Params;
}

cloud::ReductionManager& cloud::ObjManager::GetReductionManager()
{
	return *ReductionManager;
}

bool cloud::ObjManager::IsRender() const
{
	return Params->ColorTarget;
}
