#include "DrMdoCtlMat.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoBillboardData.h"
#include "DrMdoCtlMatBinary.h"
#include "DrMdoGeometryBinary.h"
#include "DrMdoGeometryData.h"
#include "DrMdoGeometryManager.h"
#include "DrMdoManager.h"
#include "DrMdoMaterial.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoModelBinary.h"
#include "DrMdoMpfBinary.h"
#include "DrMdoMpfSamplerData.h"
#include "DrMdoOcclusionData.h"
#include "DrMdoPosBillboardData.h"
#include "DrMdoPosNodeAnim.h"
#include "DrMdoPosOcclusionData.h"
#include "DrMdoRimBloomData.h"
#include "DrMdoSamplerManager.h"
#include "DrMdoTextureData.h"
#include "DrMdoTextureManager.h"
#include "DrMdoVolumeFadeData.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPostParams.h"
#include "DrShdManager.h"
#include "DrShdModelManager.h"
#include "DrShdModelShaderData.h"
#include "DrShdModelShaderParamTableData.h"
#include "DrTextureBinary.h"

#include "grlib/Buffer2.h"
#include "grlib/Buffer3.h"
#include "grlib/BufferArray.h"

#include "mm/PackedBufferBuilder.h"

uint32 ml::DrMdoCtlMat::GetMaterialUniformVariableSize(ml::bin::DrMdoTechniqueVariableType InType, uint32 InCount)
{
	uint32 ValueCount = 0;

	switch (InType)
	{
		case ml::bin::DrMdoTechniqueVariableType_DepthRatio:
			ValueCount = 4;
			break;
		case ml::bin::DrMdoTechniqueVariableType_TexMatrix:
			ValueCount = 8;
			break;
		case ml::bin::DrMdoTechniqueVariableType_WorkFloat4:
			ValueCount = 4;
			break;
		case ml::bin::DrMdoTechniqueVariableType_WorkColor:
			ValueCount = 4;
			break;
		case ml::bin::DrMdoTechniqueVariableType_ProjectionMat:
			ValueCount = 12;
			break;
		case ml::bin::DrMdoTechniqueVariableType_AlphaInfo:
			ValueCount = 4;
			break;
		case ml::bin::DrMdoTechniqueVariableType_MatColor:
			ValueCount = 4;
			break;
		case ml::bin::DrMdoTechniqueVariableType_NomProjectionMat:
			ValueCount = 12;
			break;
		case ml::bin::DrMdoTechniqueVariableType_DollTexWork:
			ValueCount = 8;
			break;
		case ml::bin::DrMdoTechniqueVariableType_AvatarMapWork:
			ValueCount = 12;
			break;
	}

	return ValueCount * mm::Math::Max(InCount, 1) * sizeof(float);
}

uint32 ml::DrMdoCtlMat::GetMpfMaterialUniformBlockSize()
{
	return 48;
}

uint32 ml::DrMdoCtlMat::GetStaticUniformBlockSize()
{
	return 656;
}

uint32 ml::DrMdoCtlMat::GetFogUniformBlockSize()
{
	return 112;
}

uint32 ml::DrMdoCtlMat::GetToonUniformBlockSize()
{
	return 112;
}

uint32 ml::DrMdoCtlMat::GetToon2UniformBlockSize()
{
	return 64;
}

uint32 ml::DrMdoCtlMat::GetLightUniformBlockSize()
{
	return 304;
}

uint32 ml::DrMdoCtlMat::GetMpfUniformBlockSize()
{
	return 400;
}

uint32 ml::DrMdoCtlMat::GetDitherUniformBlockSize()
{
	return 272;
}

uint32 ml::DrMdoCtlMat::GetNodesUniformBlockSize(uint32 InNodeCount)
{
	return 48 * InNodeCount;
}

uint32 ml::DrMdoCtlMat::GetModelUniformBlockSize()
{
	return 240;
}

uint32 ml::DrMdoCtlMat::GetVolumeFadeUniformBlockSize()
{
	return 160;
}

uint32 ml::DrMdoCtlMat::GetRimBloomUniformBlockSize()
{
	return 32;
}

uint32 ml::DrMdoCtlMat::GetFlagWaveUniformBlockSize()
{
	return 48;
}

uint32 ml::DrMdoCtlMat::GetInstanceSize()
{
	return 13 * sizeof(float);
}

uint32 ml::DrMdoCtlMat::GetAnimNodeSize()
{
	return 12 * sizeof(float);
}

uint32 ml::DrMdoCtlMat::GetInstanceMoveSize()
{
	return 16 * sizeof(float);
}

uint32 ml::DrMdoCtlMat::GetMpfInstanceSize()
{
	return 52;
}

uint32 ml::DrMdoCtlMat::GetMpfBillboardInstanceSize()
{
	return 20;
}

uint32 ml::DrMdoCtlMat::GetMpfStreamOutSize()
{
	return 24;
}

uint32 ml::DrMdoCtlMat::GetMpfStreamOutWithVertexNormalsSize()
{
	return 52;
}

ml::DrMdoCtlMat::DrMdoCtlMat(uint8 InViewIndex)
	: ml::DrMdoCtl(InViewIndex)
{
}

ml::DrMdoCtlMat::~DrMdoCtlMat()
{
}

void ml::DrMdoCtlMat::InitializeNomMaterial(const ml::bin::DrMdoMaterialData* InBinMaterialData, const ml::bin::DrMdoGeometryData* InBinGeometryData, const ml::bin::DrMdoModelData* InBinModelData, const ml::bin::DrMdoTextureData* InBinTextureData)
{
	mm::PackedBufferBuilder WorkBuilder;

	WorkBuilder.Reserve<ml::DrMdoCtlMatWork>();
	WorkBuilder.Reserve<ml::DrMdoMaterial>(InBinMaterialData->MaterialCount);

	if (InBinMaterialData->WorkValueCount)
	{
		WorkBuilder.Reserve<float, 16>(InBinMaterialData->WorkValueCount);
	}

	if (InBinMaterialData->MaterialAnimChannelCount)
	{
		WorkBuilder.Reserve<float>(InBinMaterialData->MaterialAnimChannelCount);
	}

	if (InBinMaterialData->TimerDataOffset)
	{
		InitTimersWork(InBinMaterialData, InBinMaterialData->TimerDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_DisplayListDirty)
	{
		InitDisplayListDirtyWork(InBinMaterialData, InBinMaterialData->DisplayListDirtyDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_FurShaders)
	{
		InitFurShaderWork(InBinMaterialData, InBinMaterialData->FurShaderDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_FlagWave)
	{
		InitFlagWaveWork(InBinMaterialData, InBinMaterialData->FlagWaveDataOffset, WorkBuilder);
		MatFlags.Set(ml::DrMdoCtlMatFlag_FlagWave);
	}

	uint32 TextureCount = 0;

	if (InBinTextureData)
	{
		TextureCount = InBinTextureData->TextureCount;
	}

	if (TextureCount)
	{
		WorkBuilder.Reserve<grlib::Texture*>(TextureCount);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_UserParams)
	{
		InitUserParamWork(WorkBuilder);
	}

	mm::Bitmap32::Reserve(WorkBuilder, InBinMaterialData->MaterialCount);

	ml::DrMdoBillboardData::Reserve(WorkBuilder, InBinModelData);
	ml::DrMdoOcclusionData::Reserve(WorkBuilder, InBinModelData);

	WorkBuilder.Reserve<grlib::BufferArray2>();

	MatWorkBuffer = WorkBuilder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

	Work = WorkBuilder.Add<ml::DrMdoCtlMatWork>();
	Work->BinModelData = InBinModelData;
	Work->ModelCount = InBinModelData->ModelCount;
	Work->BinModels = mm::Mem::Offset<ml::bin::DrMdoModel>(InBinModelData, InBinModelData->ModelsOffset);

	if (InBinModelData->VolumeLightCount)
	{
		Work->BinVolumeLights = mm::Mem::Offset<ml::bin::DrMdoVolumeLight>(InBinModelData, InBinModelData->VolumeLightsOffset);
	}

	if (BinData->GeometryDataOffset)
	{
		Work->BinGeometryData = InBinGeometryData;
	}

	Work->BinTextureData = InBinTextureData;
	Work->TextureCount = TextureCount;

	Work->BinMaterialData = InBinMaterialData;
	Work->MaterialCount = InBinMaterialData->MaterialCount;
	Work->BinMaterials = mm::Mem::Offset<ml::bin::DrMdoMaterial>(InBinMaterialData, InBinMaterialData->MaterialsOffset);
	Work->BinTechniques = mm::Mem::Offset<ml::bin::DrMdoTechnique>(InBinMaterialData, InBinMaterialData->TechniquesOffset);

	if (InBinMaterialData->WorkCallbackDataOffset)
	{
		Work->BinCallbackData = mm::Mem::Offset<ml::bin::DrMdoMaterialCallbackData>(InBinMaterialData, InBinMaterialData->WorkCallbackDataOffset);
	}

	if (InBinMaterialData->MaterialCount)
	{
		Work->Materials = WorkBuilder.AddMany<ml::DrMdoMaterial>(InBinMaterialData->MaterialCount);

		for (uint32 i = 0; i < InBinMaterialData->MaterialCount; ++i)
		{
			const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[i];
			ml::DrMdoMaterial& Material = Work->Materials[i];

			Material.SetColor(BinMaterial->Color);
			Material.SetAlpha(BinMaterial->Alpha);
			Material.SetAlphaTestRef(BinMaterial->AlphaTestRef);
			Material.SetName(mm::Mem::Offset<char>(InBinMaterialData, BinMaterial->NameOffset));
		}
	}

	if (InBinMaterialData->WorkValueCount)
	{
		Work->WorkValues = WorkBuilder.AddManyUninitialized<float, 16>(InBinMaterialData->WorkValueCount);
		Work->WorkValueCount = InBinMaterialData->WorkValueCount;
		Work->BinWorkValues = mm::Mem::Offset<float>(InBinMaterialData, InBinMaterialData->WorkValuesOffset);

		mm::Mem::CopyN(Work->WorkValues, Work->BinWorkValues, Work->WorkValueCount);
	}

	if (InBinMaterialData->MaterialAnimChannelCount)
	{
		Work->MaterialAnimChannelTimes = WorkBuilder.AddManyUninitialized<float>(InBinMaterialData->MaterialAnimChannelCount);

		mm::Mem::ZeroN(Work->MaterialAnimChannelTimes, InBinMaterialData->MaterialAnimChannelCount);
	}

	if (InBinMaterialData->TimerDataOffset)
	{
		InitTimersWork(InBinMaterialData, InBinMaterialData->TimerDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_DisplayListDirty)
	{
		InitDisplayListDirtyWork(InBinMaterialData, InBinMaterialData->DisplayListDirtyDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_FurShaders)
	{
		InitFurShaderWork(InBinMaterialData, InBinMaterialData->FurShaderDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_FlagWave)
	{
		InitFlagWaveWork(InBinMaterialData, InBinMaterialData->FlagWaveDataOffset, WorkBuilder);
	}

	if (TextureCount)
	{
		Work->Textures = WorkBuilder.AddMany<grlib::Texture*>(TextureCount);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_UserParams)
	{
		InitUserParamWork(WorkBuilder);
	}

	Work->MaterialRenderBitmap.Initialize(WorkBuilder, InBinMaterialData->MaterialCount);

	Work->BillboardData = ml::DrMdoBillboardData::Create(WorkBuilder, InBinModelData);
	Work->OcclusionData = ml::DrMdoOcclusionData::Create(WorkBuilder, InBinModelData);

	Work->MaterialUniformBlockArray = WorkBuilder.Add<grlib::BufferArray2>();

	InitMaterialsUniformBlockArray(Work->MaterialUniformBlockArray, Work->BinMaterialData, Work->BinTechniques, Work->BinMaterials, Work->MaterialCount);
}

void ml::DrMdoCtlMat::InitializeSeamBaseMaterial(const ml::bin::DrMdoMaterialData* InBinMaterialData, const ml::bin::DrMdoGeometryData* InBinGeometryData, const ml::bin::DrMdoModelData* InBinModelData, const void* InBinShaderData, const ml::bin::DrMdoTextureData* InBinTextureData, uint32 InTextureCount)
{
	mm::PackedBufferBuilder WorkBuilder;

	WorkBuilder.Reserve<ml::DrMdoCtlMatWork>();
	WorkBuilder.Reserve<ml::DrMdoMaterial>(InBinMaterialData->MaterialCount);

	if (InBinMaterialData->WorkValueCount)
	{
		WorkBuilder.Reserve<float, 16>(InBinMaterialData->WorkValueCount);
	}

	if (InBinMaterialData->MaterialAnimChannelCount)
	{
		WorkBuilder.Reserve<float>(InBinMaterialData->MaterialAnimChannelCount);
	}

	if (InBinMaterialData->TimerDataOffset)
	{
		InitTimersWork(InBinMaterialData, InBinMaterialData->TimerDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_DisplayListDirty)
	{
		InitDisplayListDirtyWork(InBinMaterialData, InBinMaterialData->DisplayListDirtyDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_FurShaders)
	{
		InitFurShaderWork(InBinMaterialData, InBinMaterialData->FurShaderDataOffset, WorkBuilder);
	}

	uint32 TextureCount = 0;

	if (InTextureCount)
	{
		TextureCount = InTextureCount;
	}
	else if (InBinTextureData)
	{
		TextureCount = InBinTextureData->TextureCount;
	}

	if (TextureCount)
	{
		WorkBuilder.Reserve<grlib::Texture*>(TextureCount);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_UserParams)
	{
		InitUserParamWork(WorkBuilder);
	}

	WorkBuilder.Reserve<ml::DrShdModelShaderData>();
	ml::DrShdModelShaderParamTableData::Reserve(WorkBuilder, InBinMaterialData->ShaderParamCount, InBinShaderData);

	ml::DrMdoBillboardData::Reserve(WorkBuilder, InBinModelData);
	ml::DrMdoOcclusionData::Reserve(WorkBuilder, InBinModelData);

	WorkBuilder.Reserve<grlib::BufferArray2>();

	if (not InTextureCount and TextureCount)
	{
		WorkBuilder.Reserve<ml::DrMdoTextureData>();
	}

	if (InBinGeometryData)
	{
		WorkBuilder.Reserve<ml::DrMdoGeometryData>();
	}

	MatWorkBuffer = WorkBuilder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

	Work = WorkBuilder.Add<ml::DrMdoCtlMatWork>();
	Work->BinModelData = InBinModelData;
	Work->ModelCount = InBinModelData->ModelCount;
	Work->BinModels = mm::Mem::Offset<ml::bin::DrMdoModel>(InBinModelData, InBinModelData->ModelsOffset);

	if (InBinModelData->VolumeLightCount)
	{
		Work->BinVolumeLights = mm::Mem::Offset<ml::bin::DrMdoVolumeLight>(InBinModelData, InBinModelData->VolumeLightsOffset);
	}

	Work->BinGeometryData = InBinGeometryData;

	Work->BinTextureData = InBinTextureData;
	Work->TextureCount = TextureCount;

	Work->BinMaterialData = InBinMaterialData;
	Work->MaterialCount = InBinMaterialData->MaterialCount;
	Work->BinMaterials = mm::Mem::Offset<ml::bin::DrMdoMaterial>(InBinMaterialData, InBinMaterialData->MaterialsOffset);
	Work->BinTechniques = mm::Mem::Offset<ml::bin::DrMdoTechnique>(InBinMaterialData, InBinMaterialData->TechniquesOffset);

	if (InBinMaterialData->WorkCallbackDataOffset)
	{
		Work->BinCallbackData = mm::Mem::Offset<ml::bin::DrMdoMaterialCallbackData>(InBinMaterialData, InBinMaterialData->WorkCallbackDataOffset);
	}

	if (InBinMaterialData->MaterialCount)
	{
		Work->Materials = WorkBuilder.AddMany<ml::DrMdoMaterial>(InBinMaterialData->MaterialCount);

		for (uint32 i = 0; i < InBinMaterialData->MaterialCount; ++i)
		{
			const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[i];
			ml::DrMdoMaterial& Material = Work->Materials[i];

			Material.SetColor(BinMaterial->Color);
			Material.SetAlpha(BinMaterial->Alpha);
			Material.SetAlphaTestRef(BinMaterial->AlphaTestRef);
			Material.SetName(mm::Mem::Offset<char>(InBinMaterialData, BinMaterial->NameOffset));
		}
	}

	if (InBinMaterialData->WorkValueCount)
	{
		Work->WorkValues = WorkBuilder.AddManyUninitialized<float, 16>(InBinMaterialData->WorkValueCount);
		Work->WorkValueCount = InBinMaterialData->WorkValueCount;
		Work->BinWorkValues = mm::Mem::Offset<float>(InBinMaterialData, InBinMaterialData->WorkValuesOffset);

		mm::Mem::CopyN(Work->WorkValues, Work->BinWorkValues, Work->WorkValueCount);
	}

	if (InBinMaterialData->MaterialAnimChannelCount)
	{
		Work->MaterialAnimChannelTimes = WorkBuilder.AddManyUninitialized<float>(InBinMaterialData->MaterialAnimChannelCount);

		mm::Mem::ZeroN(Work->MaterialAnimChannelTimes, InBinMaterialData->MaterialAnimChannelCount);
	}

	if (InBinMaterialData->TimerDataOffset)
	{
		InitTimersWork(InBinMaterialData, InBinMaterialData->TimerDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_DisplayListDirty)
	{
		InitDisplayListDirtyWork(InBinMaterialData, InBinMaterialData->DisplayListDirtyDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_FurShaders)
	{
		InitFurShaderWork(InBinMaterialData, InBinMaterialData->FurShaderDataOffset, WorkBuilder);
	}

	if (TextureCount)
	{
		Work->Textures = WorkBuilder.AddMany<grlib::Texture*>(TextureCount);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_UserParams)
	{
		InitUserParamWork(WorkBuilder);
	}

	Work->ShaderData = WorkBuilder.Add<ml::DrShdModelShaderData>(InBinShaderData, InBinMaterialData, Work->BinTechniques);
	Work->ShaderParamTableData = ml::DrShdModelShaderParamTableData::Create(WorkBuilder, Work->ShaderData, InBinMaterialData->ShaderParamCount, InBinMaterialData, Work->BinTechniques);
	Work->BillboardData = ml::DrMdoBillboardData::Create(WorkBuilder, InBinModelData);
	Work->OcclusionData = ml::DrMdoOcclusionData::Create(WorkBuilder, InBinModelData);

	Work->MaterialUniformBlockArray = WorkBuilder.Add<grlib::BufferArray2>();

	InitMaterialsUniformBlockArray(Work->MaterialUniformBlockArray, Work->BinMaterialData, Work->BinTechniques, Work->BinMaterials, Work->MaterialCount);

	if (not InTextureCount and TextureCount)
	{
		Work->TextureData = WorkBuilder.Add<ml::DrMdoTextureData>(InBinTextureData);

		for (uint32 i = 0; i < Work->TextureData->GetTextureCount(); ++i)
		{
			Work->Textures[i] = Work->TextureData->GetDefaultTexture(i);
		}
	}

	if (InBinGeometryData)
	{
		Work->GeometryData = WorkBuilder.Add<ml::DrMdoGeometryData>(InBinGeometryData);
	}
	else
	{
		Work->GeometryData = nullptr;
	}

	if (InBinMaterialData->SamplerDataOffset)
	{
		const void* BinSamplerData = mm::Mem::Offset(Work->BinMaterialData, InBinMaterialData->SamplerDataOffset);

		Work->SamplerData = DrawManager->GetModelManager().GetSamplerManager().CreateSamplerData(BinSamplerData, ViewIndex);
	}

	MatFlags.Set(ml::DrMdoCtlMatFlag_Static);
}

void ml::DrMdoCtlMat::InitializeSeamInstMaterial(const ml::bin::DrMdoMaterialData* InBinMaterialData, const ml::bin::DrMdoModelData* InBinModelData, const void* InBinShaderData, const ml::bin::DrMdoTextureData* InBinTextureData, uint32 InTextureCount)
{
	mm::PackedBufferBuilder WorkBuilder;

	WorkBuilder.Reserve<ml::DrMdoCtlMatWork>();
	WorkBuilder.Reserve<ml::DrMdoMaterial>(InBinMaterialData->MaterialCount);

	if (InBinMaterialData->WorkValueCount)
	{
		WorkBuilder.Reserve<float, 16>(InBinMaterialData->WorkValueCount);
	}

	if (InBinMaterialData->MaterialAnimChannelCount)
	{
		WorkBuilder.Reserve<float>(InBinMaterialData->MaterialAnimChannelCount);
	}

	if (InBinMaterialData->TimerDataOffset)
	{
		InitTimersWork(InBinMaterialData, InBinMaterialData->TimerDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_DisplayListDirty)
	{
		InitDisplayListDirtyWork(InBinMaterialData, InBinMaterialData->DisplayListDirtyDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_FurShaders)
	{
		InitFurShaderWork(InBinMaterialData, InBinMaterialData->FurShaderDataOffset, WorkBuilder);
	}

	uint32 TextureCount = 0;

	if (InTextureCount)
	{
		TextureCount = InTextureCount;
	}
	else if (InBinTextureData)
	{
		TextureCount = InBinTextureData->TextureCount;
	}

	if (TextureCount)
	{
		WorkBuilder.Reserve<grlib::Texture*>(TextureCount);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_UserParams)
	{
		InitUserParamWork(WorkBuilder);
	}

	WorkBuilder.Reserve<ml::DrShdModelShaderData>();
	ml::DrShdModelShaderParamTableData::Reserve(WorkBuilder, InBinMaterialData->ShaderParamCount, InBinShaderData);

	if (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_NodeAnim)
	{
		WorkBuilder.Reserve<ml::DrMdoPosNodeAnim>();
	}

	ml::DrMdoPosBillboardData::Reserve(WorkBuilder, InBinModelData);
	ml::DrMdoPosOcclusionData::Reserve(WorkBuilder, InBinModelData);

	WorkBuilder.Reserve<grlib::BufferArray2>();

	if (not InTextureCount and TextureCount)
	{
		WorkBuilder.Reserve<ml::DrMdoTextureData>();
	}

	MatWorkBuffer = WorkBuilder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

	Work = WorkBuilder.Add<ml::DrMdoCtlMatWork>();
	Work->BinModelData = InBinModelData;
	Work->ModelCount = InBinModelData->ModelCount;
	Work->BinModels = mm::Mem::Offset<ml::bin::DrMdoModel>(InBinModelData, InBinModelData->ModelsOffset);

	if (InBinModelData->VolumeLightCount)
	{
		Work->BinVolumeLights = mm::Mem::Offset<ml::bin::DrMdoVolumeLight>(InBinModelData, InBinModelData->VolumeLightsOffset);
	}

	Work->BinTextureData = InBinTextureData;
	Work->TextureCount = TextureCount;

	Work->BinMaterialData = InBinMaterialData;
	Work->MaterialCount = InBinMaterialData->MaterialCount;
	Work->BinMaterials = mm::Mem::Offset<ml::bin::DrMdoMaterial>(InBinMaterialData, InBinMaterialData->MaterialsOffset);
	Work->BinTechniques = mm::Mem::Offset<ml::bin::DrMdoTechnique>(InBinMaterialData, InBinMaterialData->TechniquesOffset);

	if (InBinMaterialData->WorkCallbackDataOffset)
	{
		Work->BinCallbackData = mm::Mem::Offset<ml::bin::DrMdoMaterialCallbackData>(InBinMaterialData, InBinMaterialData->WorkCallbackDataOffset);
	}

	if (InBinMaterialData->MaterialCount)
	{
		Work->Materials = WorkBuilder.AddMany<ml::DrMdoMaterial>(InBinMaterialData->MaterialCount);

		for (uint32 i = 0; i < InBinMaterialData->MaterialCount; ++i)
		{
			const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[i];
			ml::DrMdoMaterial& Material = Work->Materials[i];

			Material.SetColor(BinMaterial->Color);
			Material.SetAlpha(BinMaterial->Alpha);
			Material.SetAlphaTestRef(BinMaterial->AlphaTestRef);
			Material.SetName(mm::Mem::Offset<char>(InBinMaterialData, BinMaterial->NameOffset));
		}
	}

	if (InBinMaterialData->WorkValueCount)
	{
		Work->WorkValues = WorkBuilder.AddManyUninitialized<float, 16>(InBinMaterialData->WorkValueCount);
		Work->WorkValueCount = InBinMaterialData->WorkValueCount;
		Work->BinWorkValues = mm::Mem::Offset<float>(InBinMaterialData, InBinMaterialData->WorkValuesOffset);

		mm::Mem::CopyN(Work->WorkValues, Work->BinWorkValues, Work->WorkValueCount);
	}

	if (InBinMaterialData->MaterialAnimChannelCount)
	{
		Work->MaterialAnimChannelTimes = WorkBuilder.AddManyUninitialized<float>(InBinMaterialData->MaterialAnimChannelCount);

		mm::Mem::ZeroN(Work->MaterialAnimChannelTimes, InBinMaterialData->MaterialAnimChannelCount);
	}

	if (InBinMaterialData->TimerDataOffset)
	{
		InitTimersWork(InBinMaterialData, InBinMaterialData->TimerDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_DisplayListDirty)
	{
		InitDisplayListDirtyWork(InBinMaterialData, InBinMaterialData->DisplayListDirtyDataOffset, WorkBuilder);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_FurShaders)
	{
		InitFurShaderWork(InBinMaterialData, InBinMaterialData->FurShaderDataOffset, WorkBuilder);
	}

	if (TextureCount)
	{
		Work->Textures = WorkBuilder.AddMany<grlib::Texture*>(TextureCount);
	}

	if (InBinMaterialData->ExtFlags & ml::bin::DrMdoMaterialDataExtFlag_UserParams)
	{
		InitUserParamWork(WorkBuilder);
	}

	Work->ShaderData = WorkBuilder.Add<ml::DrShdModelShaderData>(InBinShaderData, InBinMaterialData, Work->BinTechniques);
	Work->ShaderParamTableData = ml::DrShdModelShaderParamTableData::Create(WorkBuilder, Work->ShaderData, InBinMaterialData->ShaderParamCount, InBinMaterialData, Work->BinTechniques);

	if (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_NodeAnim)
	{
		Work->NodeAnimData = WorkBuilder.Add<ml::DrMdoPosNodeAnim>();
		Work->NodeAnimData->Initialize(mm::Mem::Offset<ml::bin::DrMdoPosNodeAnimData>(InBinModelData, InBinModelData->NodeAnimDataOffset));
	}

	Work->InstanceBillboardData = ml::DrMdoPosBillboardData::Create(WorkBuilder, InBinModelData);
	Work->InstanceOcclusionData = ml::DrMdoPosOcclusionData::Create(WorkBuilder, InBinModelData);

	Work->MaterialUniformBlockArray = WorkBuilder.Add<grlib::BufferArray2>();

	InitMaterialsUniformBlockArray(Work->MaterialUniformBlockArray, Work->BinMaterialData, Work->BinTechniques, Work->BinMaterials, Work->MaterialCount);

	if (not InTextureCount and TextureCount)
	{
		Work->TextureData = WorkBuilder.Add<ml::DrMdoTextureData>(InBinTextureData);

		for (uint32 i = 0; i < Work->TextureData->GetTextureCount(); ++i)
		{
			Work->Textures[i] = Work->TextureData->GetDefaultTexture(i);
		}
	}

	if (InBinMaterialData->SamplerDataOffset)
	{
		const void* BinSamplerData = mm::Mem::Offset(Work->BinMaterialData, InBinMaterialData->SamplerDataOffset);

		Work->SamplerData = DrawManager->GetModelManager().GetSamplerManager().CreateSamplerData(BinSamplerData, ViewIndex);
	}

	MatFlags.Set(ml::DrMdoCtlMatFlag_Static);
}

void ml::DrMdoCtlMat::InitializeSeamMpfMaterial(const ml::bin::DrMdoMpfMaterialData* InBinMaterialData, const ml::bin::DrMdoGeometryData* InBinGeometryData, const ml::bin::DrMdoModelData* InBinModelData, const ml::bin::DrMdoTextureData* InBinTextureData)
{
	mm::PackedBufferBuilder WorkBuilder;

	WorkBuilder.Reserve<ml::DrMdoCtlMatWork>();

	uint32 TextureCount = 0;

	if (InBinTextureData)
	{
		TextureCount = InBinTextureData->TextureCount;
	}

	if (TextureCount)
	{
		WorkBuilder.Reserve<grlib::Texture*>(TextureCount);
		WorkBuilder.Reserve<ml::DrMdoTextureData>();
	}

	mm::Bitmap32::Reserve(WorkBuilder, InBinMaterialData->MaterialCount);

	if (InBinMaterialData->UniformBlockCount)
	{
		WorkBuilder.Reserve<grlib::BufferArray2>();
	}

	WorkBuilder.Reserve<ml::DrMdoMpfSamplerData>(InBinMaterialData->MaterialCount);
	WorkBuilder.Reserve<ml::DrMdoGeometryData>();

	MatWorkBuffer = WorkBuilder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

	Work = WorkBuilder.Add<ml::DrMdoCtlMatWork>();
	Work->BinModelData = InBinModelData;
	Work->ModelCount = InBinModelData->ModelCount;
	Work->BinModels = mm::Mem::Offset<ml::bin::DrMdoModel>(InBinModelData, InBinModelData->ModelsOffset);

	if (InBinModelData->VolumeLightCount)
	{
		Work->BinVolumeLights = mm::Mem::Offset<ml::bin::DrMdoVolumeLight>(InBinModelData, InBinModelData->VolumeLightsOffset);
	}

	Work->BinGeometryData = InBinGeometryData;

	Work->BinTextureData = InBinTextureData;
	Work->TextureCount = TextureCount;

	Work->BinMpfMaterialData = InBinMaterialData;
	Work->MpfMaterialCount = InBinMaterialData->MaterialCount;
	Work->BinMpfMaterials = mm::Mem::Offset<ml::bin::DrMdoMpfMaterial>(InBinMaterialData, InBinMaterialData->MaterialsOffset);
	Work->BinMpfUniformBlocks = mm::Mem::Offset<ml::bin::DrMdoMpfUniformBlock>(InBinMaterialData, InBinMaterialData->UniformBlocksOffset);

	if (TextureCount)
	{
		Work->Textures = WorkBuilder.AddMany<grlib::Texture*>(TextureCount);
		Work->TextureData = WorkBuilder.Add<ml::DrMdoTextureData>(InBinTextureData);

		for (uint32 i = 0; i < Work->TextureData->GetTextureCount(); ++i)
		{
			Work->Textures[i] = Work->TextureData->GetDefaultTexture(i);
		}
	}

	Work->MaterialRenderBitmap.Initialize(WorkBuilder, InBinMaterialData->MaterialCount);

	if (InBinMaterialData->UniformBlockCount)
	{
		Work->MaterialUniformBlockArray = WorkBuilder.Add<grlib::BufferArray2>();

		InitMpfMaterialsUniformBlockArray(Work->MaterialUniformBlockArray, InBinMaterialData->MaterialCount);
	}

	if (InBinMaterialData->MaterialCount)
	{
		Work->MpfSamplers = WorkBuilder.AddMany<ml::DrMdoMpfSamplerData>(InBinMaterialData->MaterialCount);

		for (uint32 i = 0; i < InBinMaterialData->MaterialCount; ++i)
		{
			Work->MpfSamplers[i].Initialize(&Work->BinMpfMaterials[i]);
		}
	}

	Work->GeometryData = WorkBuilder.Add<ml::DrMdoGeometryData>(InBinGeometryData);
}

void ml::DrMdoCtlMat::FinalizeNomMaterial()
{
	if (not Work)
	{
		return;
	}

	if (Work->SamplerData)
	{
		DrawManager->GetModelManager().GetSamplerManager().ReleaseSamplerData(Work->SamplerData, ViewIndex);

		Work->SamplerData = nullptr;
	}

	mm::SafeDestruct(Work->NodesUniformBlock);
	mm::SafeDestruct(Work->MaterialUniformBlockArray);
	mm::SafeDestruct(Work->ModelUniformBlock);
	mm::SafeDestruct(Work->MorphBufferArray);
	mm::SafeDestruct(Work->VolumeFadeUniformBlockArray);
	mm::SafeDestruct(Work->RimBloomUniformBlock);
	mm::SafeDestruct(Work->BillboardData);
	mm::SafeDestruct(Work->OcclusionData);
	mm::SafeDestruct(Work->VolumeFadeData);
	mm::SafeDestruct(Work->RimBloomData);

	if (Work->FlagWaveData)
	{
		mm::SafeDestruct(Work->FlagWaveData->UniformBlockArray);
	}

	mm::SafeFree(DrawManager->GetWorkMem(), ShaderWorkBuffer);

	if (Work->TextureData)
	{
		DrawManager->GetModelManager().GetTextureManager().ReleaseTextureData(Work->TextureData);
		Work->TextureData = nullptr;
	}

	if (Work->GeometryData)
	{
		DrawManager->GetModelManager().GetGeometryManager().ReleaseGeometryData(Work->GeometryData);
		Work->GeometryData = nullptr;
	}

	if (Work->ShaderData)
	{
		DrawManager->GetShaderManager().GetModelManager().ReleaseShaderData(Work->ShaderData);
		Work->ShaderData = nullptr;
	}

	mm::SafeFree(DrawManager->GetWorkMem(), MatWorkBuffer);

	Work = nullptr;
}

void ml::DrMdoCtlMat::FinalizeSeamBaseMaterial(ml::DrMdoCtlMatWork* InWork)
{
	if (not InWork)
	{
		return;
	}

	mm::SafeDestruct(InWork->GeometryData);
	mm::SafeDestruct(InWork->TextureData);

	if (InWork->SamplerData)
	{
		DrawManager->GetModelManager().GetSamplerManager().ReleaseSamplerData(InWork->SamplerData, ViewIndex);

		InWork->SamplerData = nullptr;
	}

	mm::SafeDestruct(InWork->ShaderData);
	mm::SafeDestruct(InWork->MaterialUniformBlockArray);
	mm::SafeDestruct(InWork->VolumeFadeUniformBlockArray);
	mm::SafeDestruct(InWork->RimBloomUniformBlock);
	mm::SafeDestruct(InWork->BillboardData);
	mm::SafeDestruct(InWork->OcclusionData);
}

void ml::DrMdoCtlMat::FinalizeSeamInstMaterial(ml::DrMdoCtlMatWork* InWork)
{
	if (not InWork)
	{
		return;
	}

	mm::SafeDestruct(InWork->TextureData);

	if (InWork->SamplerData)
	{
		DrawManager->GetModelManager().GetSamplerManager().ReleaseSamplerData(InWork->SamplerData, ViewIndex);

		InWork->SamplerData = nullptr;
	}

	mm::SafeDestruct(InWork->ShaderData);
	mm::SafeDestruct(InWork->MaterialUniformBlockArray);
	mm::SafeDestruct(InWork->VolumeFadeUniformBlockArray);
	mm::SafeDestruct(InWork->RimBloomUniformBlock);
	mm::SafeDestruct(InWork->NodeAnimData);
	mm::SafeDestruct(InWork->InstanceBillboardData);
	mm::SafeDestruct(InWork->InstanceOcclusionData);
}

void ml::DrMdoCtlMat::FinalizeSeamMpfMaterial(ml::DrMdoCtlMatWork* InWork)
{
	if (not InWork)
	{
		return;
	}

	mm::SafeDestruct(InWork->GeometryData);
	mm::SafeDestructN(InWork->MpfSamplers, InWork->MpfMaterialCount);
	mm::SafeDestruct(InWork->TextureData);
	mm::SafeDestruct(InWork->MaterialUniformBlockArray);
}

void ml::DrMdoCtlMat::SetupMaterialResource(bool bInStreaming)
{
	if (not Work)
	{
		return;
	}

	if (Work->BinMaterialData->SamplerDataOffset)
	{
		const void* BinSamplerData = mm::Mem::Offset(Work->BinMaterialData, Work->BinMaterialData->SamplerDataOffset);

		Work->SamplerData = DrawManager->GetModelManager().GetSamplerManager().CreateSamplerData(BinSamplerData, ViewIndex);
	}

	if (not bInStreaming)
	{
		Work->GeometryData = DrawManager->GetModelManager().GetGeometryManager().CreateGeometryData(Work->BinGeometryData);

		if (BinData->ShaderDataOffset)
		{
			const void* BinShaderData = mm::Mem::Offset(BinData, BinData->ShaderDataOffset);

			mm::PackedBufferBuilder Builder;

			ml::DrShdModelShaderParamTableData::Reserve(Builder, Work->BinMaterialData->ShaderParamCount, BinShaderData);

			ShaderWorkBuffer = Builder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

			Work->ShaderData = DrawManager->GetShaderManager().GetModelManager().CreateShaderData(BinShaderData, Work->BinMaterialData, Work->BinTechniques);
			Work->ShaderParamTableData = ml::DrShdModelShaderParamTableData::Create(Builder, Work->ShaderData, Work->BinMaterialData->ShaderParamCount, Work->BinMaterialData, Work->BinTechniques);
		}
	}
}

void ml::DrMdoCtlMat::InitUserParamWork(mm::PackedBufferBuilder& InBuilder)
{
	if (InBuilder.IsPreparing())
	{
		InBuilder.Reserve<ml::DrMdoCtlMatWorkUserParamData>();
	}
	else
	{
		ml::DrMdoCtlMatWorkUserParamData* UserParamData = InBuilder.Add<ml::DrMdoCtlMatWorkUserParamData>();

		for (uint32 i = 0; i < 4; ++i)
		{
			UserParamData->Colors[i] = mm::Col3::White;
			UserParamData->Values[i] = 1.0f;
		}

		Work->UserParamData = UserParamData;
	}
}

void ml::DrMdoCtlMat::InitTimersWork(const void* InBase, uint32 InOffset, mm::PackedBufferBuilder& InBuilder)
{
	if (InBuilder.IsPreparing())
	{
		InBuilder.Reserve<ml::DrMdoCtlMatWorkTimerData>();
	}
	else
	{
		const ml::bin::DrMdoMaterialTimerData* BinTimerData = mm::Mem::Offset<ml::bin::DrMdoMaterialTimerData>(InBase, InOffset);
		ml::DrMdoCtlMatWorkTimerData* TimerData = InBuilder.Add<ml::DrMdoCtlMatWorkTimerData>();

		TimerData->BinData = BinTimerData;
		TimerData->BinTimers = mm::Mem::Offset<ml::bin::DrMdoMaterialTimer>(Work->BinMaterialData, BinTimerData->TimersOffset);
		TimerData->TimerCount = BinTimerData->TimerCount;
		TimerData->Weather = 0;
		TimerData->WeatherFadeTime = 0.0f;

		Work->TimerData = TimerData;
	}
}

void ml::DrMdoCtlMat::InitDisplayListDirtyWork(const void* InBase, uint32 InOffset, mm::PackedBufferBuilder& InBuilder)
{
	const ml::bin::DrMdoMaterialDisplayListDirtyData* BinDisplayListDirtyData = mm::Mem::Offset<ml::bin::DrMdoMaterialDisplayListDirtyData>(InBase, InOffset);
	uint32 ConditionCount = BinDisplayListDirtyData->ConditionCount;

	if (InBuilder.IsPreparing())
	{
		InBuilder.Reserve<ml::DrMdoCtlMatWorkDisplayListDirtyData>();
	}
	else
	{
		const ml::bin::DrMdoMaterialDisplayListDirtyCondition* BinDisplayListDirtyConditions = mm::Mem::Offset<ml::bin::DrMdoMaterialDisplayListDirtyCondition>(InBase, BinDisplayListDirtyData->ConditionsOffset);
		ml::DrMdoCtlMatWorkDisplayListDirtyData* DisplayListDirtyData = InBuilder.Add<ml::DrMdoCtlMatWorkDisplayListDirtyData>();

		DisplayListDirtyData->ConditionCount = ConditionCount;
		DisplayListDirtyData->BinConditions = BinDisplayListDirtyConditions;

		Work->DisplayListDirtyData = DisplayListDirtyData;
	}
}

void ml::DrMdoCtlMat::InitFurShaderWork(const void* InBase, uint32 InOffset, mm::PackedBufferBuilder& InBuilder)
{
	const ml::bin::DrMdoFurShaderData* BinFurShaderData = mm::Mem::Offset<ml::bin::DrMdoFurShaderData>(InBase, InOffset);
	uint32 MaterialCount = BinFurShaderData->MaterialCount;

	if (InBuilder.IsPreparing())
	{
		InBuilder.Reserve<ml::DrMdoCtlMatWorkFurShaderData>();
		InBuilder.Reserve<ml::DrMdoCtlMatWorkFurShaderMaterial>(MaterialCount);
	}
	else
	{
		const ml::bin::DrMdoFurShaderMaterial* BinFurShaderMaterials = mm::Mem::Offset<ml::bin::DrMdoFurShaderMaterial>(InBase, BinFurShaderData->MaterialsOffset);
		ml::DrMdoCtlMatWorkFurShaderData* FurShaderData = InBuilder.Add<ml::DrMdoCtlMatWorkFurShaderData>();
		ml::DrMdoCtlMatWorkFurShaderMaterial* FurShaderMaterials = InBuilder.AddMany<ml::DrMdoCtlMatWorkFurShaderMaterial>(MaterialCount);

		FurShaderData->Materials = FurShaderMaterials;
		FurShaderData->BinMaterials = BinFurShaderMaterials;
		FurShaderData->BinMaterialIndices = mm::Mem::Offset<uint16>(InBase, BinFurShaderData->MaterialIndicesOffset);

		for (uint32 i = 0; i < MaterialCount; ++i)
		{
			FurShaderMaterials[i].PassMax = BinFurShaderMaterials[i].PassMax;
			FurShaderMaterials[i].PassCount = BinFurShaderMaterials[i].PassMax;
			FurShaderMaterials[i].MaxDistance = BinFurShaderMaterials[i].MaxDistance;
			FurShaderMaterials[i].Length = BinFurShaderMaterials[i].Length;
			FurShaderMaterials[i].Offset = BinFurShaderMaterials[i].Offset;
			FurShaderMaterials[i].Thickness = BinFurShaderMaterials[i].Thickness;
		}

		Work->FurShaderData = FurShaderData;
	}
}

void ml::DrMdoCtlMat::InitFlagWaveWork(const void* InBase, uint32 InOffset, mm::PackedBufferBuilder& InBuilder)
{
	const ml::bin::DrMdoFlagWaveData* BinFlagWaveData = mm::Mem::Offset<ml::bin::DrMdoFlagWaveData>(InBase, InOffset);
	uint32 MaterialCount = BinFlagWaveData->MaterialCount;

	if (InBuilder.IsPreparing())
	{
		InBuilder.Reserve<ml::DrMdoCtlMatWorkFlagWaveData>();
		InBuilder.Reserve<float>(MaterialCount);
		InBuilder.Reserve<grlib::BufferArray3>();
	}
	else
	{
		const ml::bin::DrMdoFlagWaveMaterial* BinFlagWaveMaterials = mm::Mem::Offset<ml::bin::DrMdoFlagWaveMaterial>(InBase, BinFlagWaveData->MaterialsOffset);
		ml::DrMdoCtlMatWorkFlagWaveData* FlagWaveData = InBuilder.Add<ml::DrMdoCtlMatWorkFlagWaveData>();

		FlagWaveData->BinMaterials = BinFlagWaveMaterials;
		FlagWaveData->BinMaterialIndices = mm::Mem::Offset<uint16>(InBase, BinFlagWaveData->MaterialIndicesOffset);
		FlagWaveData->MaterialCount = MaterialCount;
		FlagWaveData->bReset = true;
		FlagWaveData->Times = InBuilder.AddMany<float>(MaterialCount);
		FlagWaveData->UniformBlockArray = InBuilder.Add<grlib::BufferArray3>();
		FlagWaveData->UniformBlockArray->Initialize(MaterialCount, ml::DrMdoCtlMat::GetFlagWaveUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
		FlagWaveData->UniformBlockArray->SetDebugName("Flag wave");

		for (uint32 i = 0; i < MaterialCount; ++i)
		{
			FlagWaveData->Times[i] = mm::ThreadRand::Float(0.0f, 100.0f);
		}

		Work->FlagWaveData = FlagWaveData;
	}
}

void ml::DrMdoCtlMat::InitMaterialsUniformBlockArray(grlib::BufferArray2* InUniformBlockArray, const void* InBinData, const ml::bin::DrMdoTechnique* InBinTechniques, const ml::bin::DrMdoMaterial* InBinMaterials, uint32 InMaterialCount)
{
	uint32 BufferCount = 0;

	for (uint32 i = 0; i < InMaterialCount; ++i)
	{
		const ml::bin::DrMdoMaterial* BinMaterial = &InBinMaterials[i];

		for (uint32 j = 0; j < BinMaterial->TechniqueCount; ++j)
		{
			const ml::bin::DrMdoMaterialTechnique* BinMaterialTechnique = mm::Mem::Offset<ml::bin::DrMdoMaterialTechnique>(InBinData, BinMaterial->TechniquesOffset, j);

			if (BinMaterialTechnique->Flags & ml::bin::DrMdoMaterialTechniqueFlag_WorkBuffer)
			{
				uint32 UniformBlockSize = 0;
				const ml::bin::DrMdoTechnique* Technique = &InBinTechniques[BinMaterialTechnique->ShaderIndex];

				for (uint32 k = 0; k < Technique->VariableCount; ++k)
				{
					const ml::bin::DrMdoTechniqueVariable* BinVariable = mm::Mem::Offset<ml::bin::DrMdoTechniqueVariable>(InBinData, Technique->VariablesOffset, k);

					UniformBlockSize += GetMaterialUniformVariableSize(BinVariable->Type, BinVariable->ValueCount);
				}

				InUniformBlockArray->ReserveBuffer(UniformBlockSize, grlib::BufferUsageFlag_Uniform);
				BufferCount++;
			}
		}
	}

	InUniformBlockArray->BeginInitialize(BufferCount, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);

	for (uint32 i = 0; i < InMaterialCount; ++i)
	{
		const ml::bin::DrMdoMaterial* BinMaterial = &InBinMaterials[i];

		for (uint32 j = 0; j < BinMaterial->TechniqueCount; ++j)
		{
			const ml::bin::DrMdoMaterialTechnique* BinMaterialTechnique = mm::Mem::Offset<ml::bin::DrMdoMaterialTechnique>(InBinData, BinMaterial->TechniquesOffset, j);

			if (BinMaterialTechnique->Flags & ml::bin::DrMdoMaterialTechniqueFlag_WorkBuffer)
			{
				uint32 UniformBlockSize = 0;
				const ml::bin::DrMdoTechnique* Technique = &InBinTechniques[BinMaterialTechnique->ShaderIndex];

				for (uint32 k = 0; k < Technique->VariableCount; ++k)
				{
					const ml::bin::DrMdoTechniqueVariable* BinVariable = mm::Mem::Offset<ml::bin::DrMdoTechniqueVariable>(InBinData, Technique->VariablesOffset, k);

					UniformBlockSize += GetMaterialUniformVariableSize(BinVariable->Type, BinVariable->ValueCount);
				}

				InUniformBlockArray->AddBuffer(UniformBlockSize, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
			}
		}
	}

	InUniformBlockArray->EndInitialize();
	InUniformBlockArray->SetDebugName("Material");
}

void ml::DrMdoCtlMat::InitMpfMaterialsUniformBlockArray(grlib::BufferArray2* InUniformBlockArray, uint32 InMaterialCount)
{
	InUniformBlockArray->Initialize(InMaterialCount, ml::DrMdoCtlMat::GetMpfMaterialUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	InUniformBlockArray->SetDebugName("Mpf material");
}

void ml::DrMdoCtlMat::InitNodesUniformBlock(grlib::Buffer3* InUniformBlock, uint32 InNodeCount)
{
	InUniformBlock->Initialize(ml::DrMdoCtlMat::GetNodesUniformBlockSize(InNodeCount), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	InUniformBlock->SetDebugName("Node");
}

void ml::DrMdoCtlMat::InitModelUniformBlock(grlib::Buffer3* InUniformBlock)
{
	InUniformBlock->Initialize(ml::DrMdoCtlMat::GetModelUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	InUniformBlock->SetDebugName("Model");
}

void ml::DrMdoCtlMat::InitMorphBufferArray(grlib::BufferArray1* InBufferArray, ml::DrMdoGeometryData* InGeometryData)
{
	const ml::bin::DrMdoGeometryData* BinGeometryData = InGeometryData->GetBinGeometryData();
	const ml::bin::DrMdoMorphData* BinMorphData = mm::Mem::Offset<ml::bin::DrMdoMorphData>(BinGeometryData, BinGeometryData->MorphDataOffset);

	for (uint32 i = 0; i < BinMorphData->BufferCount; ++i)
	{
		const ml::bin::DrMdoMorphBuffer* BinMorphBuffer = mm::Mem::Offset<ml::bin::DrMdoMorphBuffer>(BinGeometryData, BinMorphData->BuffersOffset, i);

		if (BinMorphBuffer->Flags & ml::bin::DrMdoMorphBufferFlag_BlendTargetBuffer)
		{
			InBufferArray->ReserveBuffer(BinMorphBuffer->DataCount * BinMorphBuffer->DataStride, grlib::BufferUsageFlag_Storage);
		}
	}

	InBufferArray->BeginInitialize(BinMorphData->BufferCount, grlib::BufferUsageFlag_Storage | grlib::BufferUsageFlag_Vertex, grlib::BufferAccessFlag_Write);

	for (uint32 i = 0; i < BinMorphData->BufferCount; ++i)
	{
		const ml::bin::DrMdoMorphBuffer* BinMorphBuffer = mm::Mem::Offset<ml::bin::DrMdoMorphBuffer>(BinGeometryData, BinMorphData->BuffersOffset, i);

		if (BinMorphBuffer->Flags & ml::bin::DrMdoMorphBufferFlag_BlendTargetBuffer)
		{
			const void* BinRawData = mm::Mem::Offset(BinGeometryData, BinGeometryData->DataOffset + BinMorphBuffer->DataOffset);

			InBufferArray->AddBuffer(BinRawData, BinMorphBuffer->DataCount * BinMorphBuffer->DataStride, grlib::BufferUsageFlag_Storage | grlib::BufferUsageFlag_Vertex, grlib::BufferAccessFlag_None);
		}
		else
		{
			grlib::Buffer1* Buffer = InBufferArray->AddBufferUninitialized();

			Buffer->Initialize(InGeometryData->GetBaseBuffer(), BinMorphBuffer->DataOffset, BinMorphBuffer->DataCount * BinMorphBuffer->DataStride, grlib::BufferUsageFlag_Vertex, grlib::BufferAccessFlag_None);
		}
	}

	InBufferArray->EndInitialize();
}

void ml::DrMdoCtlMat::InitVolumeFadeUniformBlockArray(grlib::BufferArray2* InUniformBlockArray, uint32 InVolumeFadeCount)
{
	InUniformBlockArray->Initialize(InVolumeFadeCount, ml::DrMdoCtlMat::GetVolumeFadeUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	InUniformBlockArray->SetDebugName("Volume fade");
}

void ml::DrMdoCtlMat::InitRimBloomUniformBlock(grlib::Buffer2* InUniformBlock)
{
	InUniformBlock->Initialize(GetRimBloomUniformBlockSize(), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	InUniformBlock->SetDebugName("Rim bloom");
}

void ml::DrMdoCtlMat::UpdateAlpha()
{
	if (MatFlags.Test(ml::DrMdoCtlMatFlag_NoDoubleBufferAlpha))
	{
		MatFlags.Clear(ml::DrMdoCtlMatFlag_PendingAlphaEven);
		MatFlags.Clear(ml::DrMdoCtlMatFlag_PendingAlphaOdd);
	}
	else
	{
		if (MatFlags.Test(ml::DrMdoCtlMatFlag_PendingAlphaEven + ml::DrDblNow))
		{
			MatFlags.Clear(ml::DrMdoCtlMatFlag_PendingAlphaEven + ml::DrDblNow);
			Alpha = PendingAlpha_Dbl[ml::DrDblNow];
		}
	}
}

void ml::DrMdoCtlMat::UpdateTextureStreaming()
{
	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Streaming))
	{
		return;
	}

	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_Ready))
	{
		return;
	}

	if (not Work->TextureData)
	{
		return;
	}

	if (not DrawManager->IsSkipModelHighResTextures()
		and (MatFlags.Test(ml::DrMdoCtlMatFlag_ForceHighResTextures) or (ScreenShare >= 0.1f and mm::Math::FDiv(OcclusionQuerySamplesPassed, DrawManager->GetView().PixelCount) >= 0.01f)))
	{
		Work->TextureData->SetStreamHighResTextures();
	}
	else if (MatFlags.Test(ml::DrMdoCtlMatFlag_ForceMidResTextures)
		or ScreenShare >= 0.007f
		or mm::Vec3::DistanceSqr(BoundsCenter, DrawManager->GetCalcManager().GetViewManager().GetCameraPos()) <= mm::Math::Sqr(BoundsRadius + 10.0f))
	{
		Work->TextureData->SetStreamMidResTextures();
	}

	if (Work->TextureData->AreTexturesStreamed())
	{
		if (not MatFlags.Test(ml::DrMdoCtlMatFlag_TexturesStreamed))
		{
			MatFlags.Set(ml::DrMdoCtlMatFlag_TexturesStreamed);

			for (uint32 i = 0; i < Work->TextureData->GetTextureCount(); ++i)
			{
				Work->Textures[i] = Work->TextureData->GetStreamedTexture(i);
			}
		}
	}
	else
	{
		if (MatFlags.Test(ml::DrMdoCtlMatFlag_TexturesStreamed))
		{
			MatFlags.Clear(ml::DrMdoCtlMatFlag_TexturesStreamed);

			for (uint32 i = 0; i < Work->TextureData->GetTextureCount(); ++i)
			{
				Work->Textures[i] = Work->TextureData->GetDefaultTexture(i);
			}
		}
	}
}

void ml::DrMdoCtlMat::UpdateTimers(const mm::Bitmap32* InMaterialRenderBitmap)
{
	if (not Work->TimerData)
	{
		return;
	}

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	uint32 Weather = PostParams.Weather;
	float DayTime = DrawManager->GetDayTime();

	if (PostParams.bPendingEndWeatherFade_Dbl[ml::DrDblNow])
	{
		Work->TimerData->WeatherFadeTime = 0.0f;
	}
	else if (Work->TimerData->Weather != Weather)
	{
		Work->TimerData->WeatherFadeTime = PostParams.PendingWeatherFadeDuration_Dbl[ml::DrDblNow];
	}
	else
	{
		Work->TimerData->WeatherFadeTime = mm::Math::Max(Work->TimerData->WeatherFadeTime - (Speed * DrawManager->GetSpeed()), 0.0f);
	}

	float WeatherFadeAlpha;

	if (Work->TimerData->WeatherFadeTime == 0.0f)
	{
		WeatherFadeAlpha = 1.0f;
	}
	else
	{
		WeatherFadeAlpha = mm::Math::Min((Speed * DrawManager->GetSpeed()) / Work->TimerData->WeatherFadeTime, 1.0f);
	}

	Work->TimerData->Weather = Weather;

	for (uint32 i = 0; i < Work->TimerData->TimerCount; ++i)
	{
		const ml::bin::DrMdoMaterialTimer* BinTimer = &Work->TimerData->BinTimers[i];

		if (InMaterialRenderBitmap and not InMaterialRenderBitmap->Test(BinTimer->MaterialIndex))
		{
			continue;
		}

		const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[BinTimer->MaterialIndex];
		uint32 WorkValueIndex = BinMaterial->FirstWorkValueIndex + BinTimer->FirstWorkValueIndex;
		const ml::bin::DrMdoMaterialTimerWeather* BinWeathers = mm::Mem::Offset<ml::bin::DrMdoMaterialTimerWeather>(Work->BinMaterialData, BinTimer->WeathersOffset);
		const ml::bin::DrMdoMaterialTimerWeather* BinWeather = &BinWeathers[0];

		if (Weather)
		{
			for (uint32 j = 0; j < BinTimer->WeatherCount; ++j)
			{
				if (mm::Bit::Test(BinWeathers[j].WeatherBitmap, Weather))
				{
					BinWeather = &BinWeathers[j];

					break;
				}
			}
		}

		uint32 IntervalCount = BinWeather->IntervalCount;
		const ml::bin::DrMdoMaterialTimerInterval* BinIntervals = mm::Mem::Offset<ml::bin::DrMdoMaterialTimerInterval>(Work->BinMaterialData, BinWeather->IntervalsOffset);
		const ml::bin::DrMdoMaterialTimerInterval* BinInterval = BinIntervals;
		const ml::bin::DrMdoMaterialTimerInterval* BinPrevInterval = &BinIntervals[IntervalCount - 1];
		float IntervalDayTime = DayTime;

		if (IntervalCount > 1)
		{
			if (DayTime < BinIntervals[0].StartDayTime)
			{
				BinInterval += IntervalCount - 1;
				BinPrevInterval -= 1;
				IntervalDayTime += 1.0f;
			}
			else if (DayTime >= BinIntervals[IntervalCount - 1].StartDayTime)
			{
				BinInterval += IntervalCount - 1;
				BinPrevInterval -= 1;
			}
			else
			{
				for (uint32 j = 0; j < IntervalCount - 1; ++j)
				{
					if (IntervalDayTime < BinIntervals[j + 1].StartDayTime)
					{
						BinInterval = &BinIntervals[j];

						if (j == 0)
						{
							BinPrevInterval = &BinIntervals[IntervalCount - 1];
						}
						else
						{
							BinPrevInterval = &BinIntervals[j - 1];
						}

						break;
					}
				}
			}
		}

		float Value = BinInterval->Value;
		float ElapsedDayTime = IntervalDayTime - BinInterval->StartDayTime;

		if (BinInterval != BinPrevInterval and ElapsedDayTime < BinInterval->BlendDayTime)
		{
			Value = mm::Math::LerpStable(BinPrevInterval->Value, Value, ElapsedDayTime / BinInterval->BlendDayTime);
		}

		if (Work->TimerData->WeatherFadeTime != 0.0f)
		{
			Value = mm::Math::LerpStable(Work->WorkValues[WorkValueIndex], Value, WeatherFadeAlpha);
		}

		Work->WorkValues[WorkValueIndex] = Value;

		if (BinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_TimerColor)
		{
			Work->Materials[BinTimer->MaterialIndex].SetColor(mm::Col3(BinMaterial->Color) * mm::Col3(Value));
		}

		if (BinMaterial->RenderFlags & ml::bin::DrMdoMaterialRenderFlag_TimerAlpha)
		{
			Work->Materials[BinTimer->MaterialIndex].SetAlpha(BinMaterial->Alpha * Value);
		}
	}
}

void ml::DrMdoCtlMat::UpdateFirstCallbacks()
{
	if (not Work->BinCallbackData)
	{
		return;
	}

	for (uint32 i = 0; i < Work->BinCallbackData->FirstCallbackCount; ++i)
	{
		const ml::bin::DrMdoMaterialFirstCallback* BinFirstCallback = mm::Mem::Offset<ml::bin::DrMdoMaterialFirstCallback>(Work->BinMaterialData, Work->BinCallbackData->FirstCallbacksOffset, i);

		for (uint32 j = 0; j < BinFirstCallback->CallbackCount; ++j)
		{
			ml::DrMdoMaterial* Material = &Work->Materials[BinFirstCallback->MaterialIndex];
			const ml::bin::DrMdoMaterialCallback* BinCallback = mm::Mem::Offset<ml::bin::DrMdoMaterialCallback>(Work->BinMaterialData, Work->BinCallbackData->CallbacksOffset, BinFirstCallback->FirstCallbackIndex + j);

			switch (ml::bin::DrMdoMaterialFirstCallbackType(BinCallback->Type))
			{
				case ml::bin::DrMdoMaterialFirstCallbackType_TransVal:
					Material->SetAlpha(Work->UserParamData->Values[BinCallback->Value]);
					break;
			}
		}
	}
}

void ml::DrMdoCtlMat::UpdateCallbacks(const mm::Bitmap32& InMaterialRenderBitmap)
{
	if (not Work->BinCallbackData)
	{
		return;
	}

	for (uint32 i = 0; i < Work->BinCallbackData->MaterialIndexCount; ++i)
	{
		uint16 MaterialIndex = *mm::Mem::Offset<uint16>(Work->BinMaterialData, Work->BinCallbackData->MaterialIndicesOffset, i);

		if (InMaterialRenderBitmap.Test(MaterialIndex))
		{
			const ml::bin::DrMdoMaterial* BinMaterial = &Work->BinMaterials[MaterialIndex];

			for (uint32 j = 0; j < BinMaterial->CallbackCount; ++j)
			{
				const ml::bin::DrMdoMaterialCallback* BinCallback = mm::Mem::Offset<ml::bin::DrMdoMaterialCallback>(Work->BinMaterialData, Work->BinCallbackData->CallbacksOffset, BinMaterial->FirstCallbackIndex + j);

				switch (ml::bin::DrMdoMaterialCallbackType(BinCallback->Type))
				{
					case ml::bin::DrMdoMaterialCallbackType_MatxView:
						Callback_ViewMatrix(BinMaterial, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_EmissiveTime:
						Callback_Time(BinMaterial, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_RgbTime:
						Callback_Time3(BinMaterial, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_RTime:
						Callback_Time(BinMaterial, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccRgb1:
						Callback_AccRgb(BinMaterial, BinCallback->Value, 0);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccRgb2:
						Callback_AccRgb(BinMaterial, BinCallback->Value, 1);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccRgb3:
						Callback_AccRgb(BinMaterial, BinCallback->Value, 2);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccRgb4:
						Callback_AccRgb(BinMaterial, BinCallback->Value, 3);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccMulRgb1:
						Callback_AccMulRgb(BinMaterial, BinCallback->Value, 0);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccMulRgb2:
						Callback_AccMulRgb(BinMaterial, BinCallback->Value, 1);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccMulRgb3:
						Callback_AccMulRgb(BinMaterial, BinCallback->Value, 2);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccMulRgb4:
						Callback_AccMulRgb(BinMaterial, BinCallback->Value, 3);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccVal1:
						Callback_AccVal(BinMaterial, BinCallback->Value, 0);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccVal2:
						Callback_AccVal(BinMaterial, BinCallback->Value, 1);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccVal3:
						Callback_AccVal(BinMaterial, BinCallback->Value, 2);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccVal4:
						Callback_AccVal(BinMaterial, BinCallback->Value, 3);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccMulVal1:
						Callback_AccMulVal(BinMaterial, BinCallback->Value, 0);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccMulVal2:
						Callback_AccMulVal(BinMaterial, BinCallback->Value, 1);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccMulVal3:
						Callback_AccMulVal(BinMaterial, BinCallback->Value, 2);
						break;
					case ml::bin::DrMdoMaterialCallbackType_AccMulVal4:
						Callback_AccMulVal(BinMaterial, BinCallback->Value, 3);
						break;
					case ml::bin::DrMdoMaterialCallbackType_WaterFog:
						Callback_WaterFog(BinMaterial, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_MatxInvView:
						Callback_InvViewMatrix(BinMaterial, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_FurShader:
						Callback_FurShader(BinMaterial, MaterialIndex, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_OutLineVal:
						Callback_OutlineVal(BinMaterial, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_ToonId:
						Callback_ToonId(BinMaterial, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_VolumeTest:
						break;
					case ml::bin::DrMdoMaterialCallbackType_BaseColor:
						Callback_BaseColor(MaterialIndex, BinCallback->Value);
						break;
					case ml::bin::DrMdoMaterialCallbackType_BaseVal:
						Callback_BaseVal(MaterialIndex, BinCallback->Value);
						break;
					default:
						MM_UNREACHABLE();
				}
			}
		}
	}
}

void ml::DrMdoCtlMat::UpdateBillboard()
{
	if (not Work->BillboardData)
	{
		return;
	}

	Work->BillboardData->Update(WorldMatrix, NodeMatrices_Dbl[ml::DrDblPauseNow]);
}

void ml::DrMdoCtlMat::UpdateFlagWave()
{
	if (not Work->FlagWaveData)
	{
		return;
	}

	if (UpdateFlags.Test(ml::DrMdoCtlMatUpdateFlag_FlagWave))
	{
		return;
	}

	UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_FlagWave);

	float Elapsed = Speed * DrawManager->GetSpeed() * 0.033333f;

	for (uint32 i = 0; i < Work->FlagWaveData->MaterialCount; ++i)
	{
		const ml::bin::DrMdoFlagWaveMaterial* BinMaterial = &Work->FlagWaveData->BinMaterials[i];
		grlib::Buffer3* UniformBlock = Work->FlagWaveData->UniformBlockArray->Get(i);

		float Data[12];
		float Time = Work->FlagWaveData->Times[i];
		float Rotation = mm::Math::DegToRad(BinMaterial->Phase) + (mm::Math::Sin(Time * 0.1f) * 0.01f);
		float Sin;
		float Cos;

		mm::Math::SinCos(Rotation, Sin, Cos);

		Data[0] = Cos * BinMaterial->Frequency;
		Data[1] = -Sin * BinMaterial->Frequency;
		Data[2] = Time * BinMaterial->Speed * 0.25f;
		Data[3] = 0.0f;
		Data[4] = Cos * BinMaterial->Frequency;
		Data[5] = Sin * BinMaterial->Frequency;
		Data[6] = Time * BinMaterial->Speed;

		if (MatFlags.Test(ml::DrMdoCtlMatFlag_FlagWave))
		{
			Data[7] = BinMaterial->Strength;
		}
		else
		{
			Data[7] = 0.0f;
		}

		Data[8] = BinMaterial->Direction.x;
		Data[9] = BinMaterial->Direction.y;
		Data[10] = BinMaterial->Direction.z;
		Data[11] = 0.0f;

		mm::Mem::Copy(UniformBlock->GetBuffer(), Data, sizeof(Data));
		UniformBlock->Flush();

		if (Work->FlagWaveData->bReset)
		{
			mm::Mem::Copy(UniformBlock->GetOldBuffer(), Data, sizeof(Data));
			UniformBlock->FlushOld();

			Work->FlagWaveData->bReset = false;
		}

		Work->FlagWaveData->Times[i] += Elapsed;
	}
}

void ml::DrMdoCtlMat::Callback_ViewMatrix(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex)
{
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;
	const DirectX::XMFLOAT4X4* BinMatrix = mm::PtrCast<DirectX::XMFLOAT4X4>(&Work->BinWorkValues[WorkValueIndex]);
	mm::Mat44 Matrix = mm::Mat44::Mul(DrawManager->GetCalcManager().GetViewManager().GetInvViewMatrix(), *BinMatrix);

	DirectX::XMStoreFloat4x4(mm::PtrCast<DirectX::XMFLOAT4X4>(&Work->WorkValues[WorkValueIndex]), Matrix.XM);
}

void ml::DrMdoCtlMat::Callback_InvViewMatrix(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex)
{
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;
	const DirectX::XMFLOAT4X4* BinMatrix = mm::PtrCast<DirectX::XMFLOAT4X4>(&Work->BinWorkValues[WorkValueIndex]);
	mm::Mat44 Matrix = mm::Mat44::Mul(*BinMatrix, DrawManager->GetCalcManager().GetViewManager().GetViewMatrix());

	DirectX::XMStoreFloat4x4(mm::PtrCast<DirectX::XMFLOAT4X4>(&Work->WorkValues[WorkValueIndex]), Matrix.XM);
}

void ml::DrMdoCtlMat::Callback_Time(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex)
{
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;
	uint32 TimeWorkValueIndex = InBinMaterial->FirstWorkValueIndex + InBinMaterial->TimeWorkValueIndex;

	Work->WorkValues[WorkValueIndex] = Work->BinWorkValues[WorkValueIndex] * Work->WorkValues[TimeWorkValueIndex];
}

void ml::DrMdoCtlMat::Callback_Time3(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex)
{
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;
	uint32 TimeWorkValueIndex = InBinMaterial->FirstWorkValueIndex + InBinMaterial->TimeWorkValueIndex;

	Work->WorkValues[WorkValueIndex + 0] = Work->BinWorkValues[WorkValueIndex + 0] * Work->WorkValues[TimeWorkValueIndex];
	Work->WorkValues[WorkValueIndex + 1] = Work->BinWorkValues[WorkValueIndex + 1] * Work->WorkValues[TimeWorkValueIndex];
	Work->WorkValues[WorkValueIndex + 2] = Work->BinWorkValues[WorkValueIndex + 2] * Work->WorkValues[TimeWorkValueIndex];
}

void ml::DrMdoCtlMat::Callback_WaterFog(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex)
{
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;

	Work->WorkValues[WorkValueIndex + 0] = Work->BinWorkValues[WorkValueIndex + 0];
	Work->WorkValues[WorkValueIndex + 1] = Work->BinWorkValues[WorkValueIndex + 1];
	Work->WorkValues[WorkValueIndex + 2] = Work->BinWorkValues[WorkValueIndex + 2];
	Work->WorkValues[WorkValueIndex + 4] = Work->BinWorkValues[WorkValueIndex + 4];
	Work->WorkValues[WorkValueIndex + 5] = Work->BinWorkValues[WorkValueIndex + 5];
	Work->WorkValues[WorkValueIndex + 6] = Work->BinWorkValues[WorkValueIndex + 6];
	Work->WorkValues[WorkValueIndex + 9] = mm::Math::Sat(mm::Math::Max(DrawManager->GetPixelManager().GetPostManager().GetRefractionAlpha() - 0.05f, 0.0f) / 0.95f);
}

void ml::DrMdoCtlMat::Callback_FurShader(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InMaterialIndex, uint32 InFirstWorkValueIndex)
{
	ml::DrMdoCtlMatWorkFurShaderMaterial& FurShaderMaterial = Work->FurShaderData->Materials[Work->FurShaderData->BinMaterialIndices[InMaterialIndex]];

	float CameraDistanceSqr = mm::Vec3::DistanceSqr(DrawManager->GetCalcManager().GetViewManager().GetCameraPos(), BoundsCenter);

	if (CameraDistanceSqr > mm::Math::Sqr(FurShaderMaterial.MaxDistance))
	{
		FurShaderMaterial.PassCount = 0;

		return;
	}

	if (Alpha < 0.6f)
	{
		FurShaderMaterial.PassCount = 0;

		return;
	}

	float CameraDistance = mm::Math::Sqrt(CameraDistanceSqr);
	float FadeStartDistance = FurShaderMaterial.MaxDistance * 0.2f;
	float FadeRange = FurShaderMaterial.MaxDistance - FadeStartDistance;
	uint32 PassCount;

	if (CameraDistance > FadeStartDistance)
	{
		PassCount = mm::Math::Trunc(mm::Math::Max(((CameraDistance - FadeStartDistance) / -FadeRange) + 1.0f, 0.0f) * (FurShaderMaterial.PassMax + 1));
	}
	else
	{
		PassCount = FurShaderMaterial.PassMax;
	}

	float PassCountRcp = mm::Math::RcpSafe(PassCount);

	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;
	float* WorkValues = &Work->WorkValues[WorkValueIndex];

	WorkValues[0] = 0.0f;
	WorkValues[1] = FurShaderMaterial.Length * FurShaderMaterial.Offset;
	WorkValues[2] = 0.0f;
	WorkValues[3] = PassCountRcp;
	WorkValues[4] = FurShaderMaterial.Length * PassCountRcp;
	WorkValues[5] = (1.0f - FurShaderMaterial.Thickness) * PassCountRcp * mm::Math::Alpha(Alpha, 0.6f, 1.0f);

	FurShaderMaterial.PassCount = PassCount;
}

void ml::DrMdoCtlMat::Callback_OutlineVal(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex)
{
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	float OffScreenShare = PostParams.ToonOutlineOffScreenShare;
	float FullscreenShare = mm::Math::Max(PostParams.ToonOutlineFullscreenShare, PostParams.ToonOutlineOffScreenShare);
	float ToonOutlineRatio = mm::Math::Sat((ScreenShare - OffScreenShare) / mm::Math::Max(FullscreenShare - OffScreenShare, 0.01));

	Work->WorkValues[WorkValueIndex] = PostParams.ToonOutlineWidth * ToonOutlineRatio;
}

void ml::DrMdoCtlMat::Callback_ToonId(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex)
{
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;

	Work->WorkValues[WorkValueIndex] = Work->WorkValues[WorkValueIndex + 1] / 255.0f;
}

void ml::DrMdoCtlMat::Callback_BaseColor(uint32 InMaterialIndex, uint32 InIndex)
{
	mm::Col3 Color = Work->UserParamData->Colors[InIndex];

	Work->Materials[InMaterialIndex].SetColor(Color);
}

void ml::DrMdoCtlMat::Callback_BaseVal(uint32 InMaterialIndex, uint32 InIndex)
{
	float Value = Work->UserParamData->Values[InIndex];

	Work->Materials[InMaterialIndex].SetColor(mm::Col3(Value));
}

void ml::DrMdoCtlMat::Callback_AccRgb(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex, uint32 InIndex)
{
	mm::Col3 Color = Work->UserParamData->Colors[InIndex];
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;

	Work->WorkValues[WorkValueIndex + 0] = Color.R;
	Work->WorkValues[WorkValueIndex + 1] = Color.G;
	Work->WorkValues[WorkValueIndex + 2] = Color.B;
}

void ml::DrMdoCtlMat::Callback_AccVal(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex, uint32 InIndex)
{
	float Value = Work->UserParamData->Values[InIndex];
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;

	Work->WorkValues[WorkValueIndex] = Value;
}

void ml::DrMdoCtlMat::Callback_AccMulRgb(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex, uint32 InIndex)
{
	mm::Col3 Color = Work->UserParamData->Colors[InIndex];
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;

	Work->WorkValues[WorkValueIndex + 0] *= Color.R;
	Work->WorkValues[WorkValueIndex + 1] *= Color.G;
	Work->WorkValues[WorkValueIndex + 2] *= Color.B;
}

void ml::DrMdoCtlMat::Callback_AccMulVal(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex, uint32 InIndex)
{
	float Value = Work->UserParamData->Values[InIndex];
	uint32 WorkValueIndex = InBinMaterial->FirstWorkValueIndex + InFirstWorkValueIndex;

	Work->WorkValues[WorkValueIndex + 0] *= Value;
	Work->WorkValues[WorkValueIndex + 1] *= Value;
	Work->WorkValues[WorkValueIndex + 2] *= Value;
}

const void* ml::DrMdoCtlMat::GetBinData() const
{
	return BinData;
}

uint32 ml::DrMdoCtlMat::GetVolumeFadeCount() const
{
	if (not Work)
	{
		return 0;
	}

	if (not Work->BinModelData)
	{
		return 0;
	}

	if (not (Work->BinModelData->Flags & ml::bin::DrMdoModelDataFlag_VolumeFade))
	{
		return 0;
	}

	return mm::Math::Max(Work->BinModelData->VolumeFadeMeshCount, 1);
}

ml::DrMdoVolumeFadeData* ml::DrMdoCtlMat::GetVolumeFadeData() const
{
	return Work->VolumeFadeData;
}

ml::DrMdoRimBloomData* ml::DrMdoCtlMat::GetRimBloomData() const
{
	return Work->RimBloomData;
}
