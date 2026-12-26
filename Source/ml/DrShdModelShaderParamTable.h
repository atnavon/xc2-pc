#pragma once

#include "ml.h"

#include "grlib/ShaderTable.h"

MM_NAMESPACE(ml)

class DrShdModelShaderParamTable : public mm::NoCopy
{
public:
	void Initialize(ml::DrShdModelShader* InShader, uint8* InDeclarationBuffer, uint32* InParameterBuffer, const void* InBinMaterialDataBase, const ml::bin::DrMdoTechnique* InBinTechnique);
	grlib::ShaderTable& GetShaderTable();
	void BindShaderData();
	void BindTextureData(const ml::bin::DrMdoMaterialTexture* InBinMaterialTextures, grlib::Texture** InTextures, ml::DrMdoSamplerData* InSamplerData);
	uint32 GetLocation(uint32 InIndex) const;
	uint32 GetNodeAnimUniformBlockLocation() const;
	uint32 GetBillboardUniformBlockLocation() const;
	uint32 GetOcclusionUniformBlockLocation() const;
	uint32 GetFlagWaveUniformBlockLocation() const;
	uint32 GetFlagWaveOldUniformBlockLocation() const;
	uint32 GetInstanceMoveStorageBufferLocation() const;

private:
	grlib::ShaderTable ShaderTable;
	ml::DrShdModelShader* Shader = nullptr;
	uint32* TextureParams = nullptr;
	uint32* GlobalParams = nullptr;
	uint32 MaterialTextureCount = 0;
	uint8 NodeAnimUniformBlockParamIndex = NO_INDEX;
	uint8 BillboardUniformBlockParamIndex = NO_INDEX;
	uint8 OcclusionUniformBlockParamIndex = NO_INDEX;
	uint8 FlagWaveUniformBlockParamIndex = NO_INDEX;
	uint8 FlagWaveOldUniformBlockParamIndex = NO_INDEX;
	uint8 InstanceMoveStorageBufferLocation = NO_INDEX;
};

MM_NAMESPACE_END()
