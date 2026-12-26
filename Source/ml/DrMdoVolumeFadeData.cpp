#include "DrMdoVolumeFadeData.h"

#include "DrMdoModelBinary.h"
#include "DrMdoShaderParamData.h"

#include "grlib/Buffer2.h"
#include "grlib/BufferArray.h"
#include "grlib/BufferWriter.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoVolumeFadeData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	InBuilder.Reserve<ml::DrMdoVolumeFadeData>();
	InBuilder.Reserve<ml::DrMdoVolumeFadeMesh>(InBinModelData->VolumeFadeMeshCount);
}

ml::DrMdoVolumeFadeData* ml::DrMdoVolumeFadeData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData, ml::DrMdoShaderParamData* InShaderParamData)
{
	ml::DrMdoVolumeFadeData* VolumeFadeData = InBuilder.Add<ml::DrMdoVolumeFadeData>();

	VolumeFadeData->MeshCount = InBinModelData->VolumeFadeMeshCount;
	VolumeFadeData->Meshes = InBuilder.AddMany<ml::DrMdoVolumeFadeMesh>(InBinModelData->VolumeFadeMeshCount);
	VolumeFadeData->ShaderParamIndex = InShaderParamData->GetParamIndex("DECL_VOLTEX_CALC");

	return VolumeFadeData;
}

void ml::DrMdoVolumeFadeData::Update()
{
	for (uint32 i = 0; i < MeshCount; ++i)
	{
		ml::DrMdoVolumeFadeMesh& Mesh = Meshes[i];

		if (Mesh.PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoVolumeFadeDirtyFlag_Params))
		{
			Mesh.Params = Mesh.PendingParams_Dbl[ml::DrDblNow];
		}

		if (Mesh.PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoVolumeFadeDirtyFlag_Ratio))
		{
			Mesh.Ratio = Mesh.PendingRatio_Dbl[ml::DrDblNow];
			Mesh.RatioBase = Mesh.PendingRatio_Dbl[ml::DrDblNow];
		}

		Mesh.PendingDirtyFlags_Dbl[ml::DrDblNow].Clear();
	}
}

void ml::DrMdoVolumeFadeData::UpdateUniformBlock(ml::DrMdoShaderParamData* InShaderParamData, grlib::BufferArray2* InUniformBlockArray, float InBoundsRadius)
{
	bool bAnyActive = false;

	for (uint32 i = 0; i < MeshCount; ++i)
	{
		ml::DrMdoVolumeFadeMesh& Mesh = Meshes[i];

		bAnyActive |= Mesh.Ratio > 0.0f;

		float Cutoff = 0.0f;
		float KeepRatios[ml::VOLUME_FADE_COLOR_MAX];
		float BlendRatios[ml::VOLUME_FADE_COLOR_MAX];

		for (uint32 j = 0; j < ml::VOLUME_FADE_COLOR_MAX; ++j)
		{
			KeepRatios[j] = Mesh.Params.KeepRatios[j];
			BlendRatios[j] = Mesh.Params.BlendRatios[j];
			Cutoff += KeepRatios[j];
			Cutoff += BlendRatios[j];
		}

		if (Cutoff > 1.0f)
		{
			for (uint32 j = 0; j < ml::VOLUME_FADE_COLOR_MAX; ++j)
			{
				KeepRatios[j] /= Cutoff;
				BlendRatios[j] /= Cutoff;
			}

			Cutoff = 1.0f;
		}

		grlib::Buffer2* UniformBlock = InUniformBlockArray->Get(i);
		grlib::BufferWriter Writer(UniformBlock->GetBuffer());

		Writer.Vec3(Mesh.Params.Scale);
		Writer.Float(Mesh.Ratio);
		Writer.Vec3(Mesh.Params.Center);
		Writer.Float(Cutoff);

		for (uint32 j = 0; j < ml::VOLUME_FADE_COLOR_MAX; ++j)
		{
			Writer.Float(KeepRatios[j]);
			Writer.Float(BlendRatios[j]);
		}

		Writer.Float(Mesh.Params.Distance * InBoundsRadius);
		Writer.Float(Mesh.Params.Directivity);

		for (uint32 j = 0; j < ml::VOLUME_FADE_COLOR_MAX; ++j)
		{
			Writer.Vec3(Mesh.Params.Colors[j]);
			Writer.Float(Mesh.Params.Alphas[j]);
		}

		UniformBlock->Flush();
	}

	InShaderParamData->SetParam(ShaderParamIndex, bAnyActive ? 1 : 2);
}

void ml::DrMdoVolumeFadeData::SetRatio(uint32 InMeshIndex, float InRatio)
{
	MM_ASSERT(InMeshIndex < MeshCount);

	Meshes[InMeshIndex].PendingRatio_Dbl[ml::DrDblNext] = InRatio;
	Meshes[InMeshIndex].PendingDirtyFlags_Dbl[ml::DrDblNext].Set(ml::DrMdoVolumeFadeDirtyFlag_Ratio);
}

void ml::DrMdoVolumeFadeData::SetAnimAddRatio(uint32 InMeshIndex, float InAddRatio)
{
	MM_ASSERT(InMeshIndex < MeshCount);

	if (InAddRatio > 0.01f)
	{
		Meshes[InMeshIndex].Ratio = mm::Math::Sat(Meshes[InMeshIndex].RatioBase + InAddRatio);
	}
	else
	{
		Meshes[InMeshIndex].Ratio = Meshes[InMeshIndex].RatioBase;
	}
}

void ml::DrMdoVolumeFadeData::SetParams(uint32 InMeshIndex, const ml::DrMdoVolumeFadeParams& InParams)
{
	MM_ASSERT(InMeshIndex < MeshCount);

	Meshes[InMeshIndex].PendingParams_Dbl[ml::DrDblNext] = InParams;
	Meshes[InMeshIndex].PendingDirtyFlags_Dbl[ml::DrDblNext].Set(ml::DrMdoVolumeFadeDirtyFlag_Params);
}

uint32 ml::DrMdoVolumeFadeData::GetMeshCount() const
{
	return MeshCount;
}

float ml::DrMdoVolumeFadeData::GetRatio(uint32 InMeshIndex, bool bInPending) const
{
	MM_ASSERT(InMeshIndex < MeshCount);

	if (bInPending)
	{
		if (Meshes[InMeshIndex].PendingDirtyFlags_Dbl[ml::DrDblNext].Test(ml::DrMdoVolumeFadeDirtyFlag_Ratio))
		{
			return Meshes[InMeshIndex].PendingRatio_Dbl[ml::DrDblNext];
		}

		if (Meshes[InMeshIndex].PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoVolumeFadeDirtyFlag_Ratio))
		{
			return Meshes[InMeshIndex].PendingRatio_Dbl[ml::DrDblNow];
		}
	}

	return Meshes[InMeshIndex].Ratio;
}

const ml::DrMdoVolumeFadeParams& ml::DrMdoVolumeFadeData::GetParams(uint32 InMeshIndex, bool bInPending) const
{
	MM_ASSERT(InMeshIndex < MeshCount);

	if (bInPending)
	{
		if (Meshes[InMeshIndex].PendingDirtyFlags_Dbl[ml::DrDblNext].Test(ml::DrMdoVolumeFadeDirtyFlag_Params))
		{
			return Meshes[InMeshIndex].PendingParams_Dbl[ml::DrDblNext];
		}

		if (Meshes[InMeshIndex].PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoVolumeFadeDirtyFlag_Params))
		{
			return Meshes[InMeshIndex].PendingParams_Dbl[ml::DrDblNow];
		}
	}

	return Meshes[InMeshIndex].Params;
}
