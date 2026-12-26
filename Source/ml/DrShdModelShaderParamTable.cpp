#include "DrShdModelShaderParamTable.h"

#include "DrAPCache.h"
#include "DrMdoMaterialBinary.h"
#include "DrMdoSamplerData.h"
#include "DrShdModelShader.h"
#include "DrShdVertexFetch.h"

#include "grlib/Texture.h"

void ml::DrShdModelShaderParamTable::Initialize(ml::DrShdModelShader* InShader, uint8* InDeclarationBuffer, uint32* InParameterBuffer, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechnique)
{
	Shader = InShader;

	ShaderTable.SetValueTable(InDeclarationBuffer);
	ShaderTable.SetShader(InShader);

	TextureParams = InParameterBuffer + InBinTechnique->FirstTextureParamIndex;
	GlobalParams = InParameterBuffer + InBinTechnique->FirstGlobalParamIndex;

	for (uint32 i = 0; i < InBinTechnique->BufferCount; ++i)
	{
		const ml::bin::DrMdoTechniqueBuffer* BinBuffer = mm::Mem::Offset<ml::bin::DrMdoTechniqueBuffer>(InBinMaterialDataBase, InBinTechnique->BuffersOffset, i);

		GlobalParams[i] = BinBuffer->Location;

		switch (BinBuffer->Type)
		{
			case ml::bin::DrMdoTechniqueBufferType_Billboard:
				BillboardUniformBlockParamIndex = i;
				break;
			case ml::bin::DrMdoTechniqueBufferType_Occlusion:
				OcclusionUniformBlockParamIndex = i;
				break;
			case ml::bin::DrMdoTechniqueBufferType_NodeAnim:
				NodeAnimUniformBlockParamIndex = i;
				break;
			case ml::bin::DrMdoTechniqueBufferType_FlagWave:
				FlagWaveUniformBlockParamIndex = i;
				break;
			case ml::bin::DrMdoTechniqueBufferType_FlagWaveOld:
				FlagWaveOldUniformBlockParamIndex = i;
				break;
			case ml::bin::DrMdoTechniqueBufferType_MovePos:
				InstanceMoveStorageBufferLocation = i;
				break;
		}
	}

	MaterialTextureCount = InBinTechnique->MaterialTextureCount;

	for (uint32 i = 0; i < InBinTechnique->TextureCount; ++i)
	{
		GlobalParams[InBinTechnique->BufferCount + i] = InBinTechnique->MaterialTextureCount + i;
	}

	for (uint32 i = 0; i < InBinTechnique->MaterialTextureCount; ++i)
	{
		TextureParams[i] = i;
	}

	for (uint32 i = 0; i < InBinTechnique->ImageCount; ++i)
	{
		GlobalParams[InBinTechnique->BufferCount + InBinTechnique->TextureCount + i] = i;
	}
}

grlib::ShaderTable& ml::DrShdModelShaderParamTable::GetShaderTable()
{
	return ShaderTable;
}

void ml::DrShdModelShaderParamTable::BindShaderData()
{
	Shader->GetVertexFetch()->Bind();
	ShaderTable.BindProgram();
}

void ml::DrShdModelShaderParamTable::BindTextureData(const ml::bin::DrMdoMaterialTexture* InBinMaterialTextures, grlib::Texture** InTextures, ml::DrMdoSamplerData* InSamplerData)
{
	ml::DrAPCache& APCache = ml::DrAPCache::Get();

	for (uint32 i = 0; i < MaterialTextureCount; ++i)
	{
		const ml::bin::DrMdoMaterialTexture* BinMaterialTexture = &InBinMaterialTextures[i];
		grlib::Texture* Texture = InTextures[BinMaterialTexture->TextureIndex];
		grlib::Sampler* Sampler;

		if (Texture->GetLevelCount() > 1)
		{
			Sampler = InSamplerData->GetSampler(BinMaterialTexture->MipmapSamplerIndex);
		}
		else
		{
			Sampler = InSamplerData->GetSampler(BinMaterialTexture->SamplerIndex);
		}

		APCache.SetTexture(Texture, Sampler, TextureParams[i]);
	}
}

uint32 ml::DrShdModelShaderParamTable::GetLocation(uint32 InIndex) const
{
	return GlobalParams[InIndex];
}

uint32 ml::DrShdModelShaderParamTable::GetNodeAnimUniformBlockLocation() const
{
	return GlobalParams[NodeAnimUniformBlockParamIndex];
}

uint32 ml::DrShdModelShaderParamTable::GetBillboardUniformBlockLocation() const
{
	return GlobalParams[BillboardUniformBlockParamIndex];
}

uint32 ml::DrShdModelShaderParamTable::GetOcclusionUniformBlockLocation() const
{
	return GlobalParams[OcclusionUniformBlockParamIndex];
}

uint32 ml::DrShdModelShaderParamTable::GetFlagWaveUniformBlockLocation() const
{
	return GlobalParams[FlagWaveUniformBlockParamIndex];
}

uint32 ml::DrShdModelShaderParamTable::GetFlagWaveOldUniformBlockLocation() const
{
	return GlobalParams[FlagWaveOldUniformBlockParamIndex];
}

uint32 ml::DrShdModelShaderParamTable::GetInstanceMoveStorageBufferLocation() const
{
	return GlobalParams[InstanceMoveStorageBufferLocation];
}
