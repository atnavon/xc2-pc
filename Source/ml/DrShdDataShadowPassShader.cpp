#include "DrShdDataShadowPassShader.h"

#include "DrShdDataShader.h"

ml::DrShdDataShadowPassShader::DrShdDataShadowPassShader(ml::DrShdDataShader* InShader, ml::DrShdDataShadowPassType InType)
{
	Shader = InShader;
	Type = InType;
	TexTypeDeclarationIndex = InShader->GetDeclarationIndex("TEX_TYPE");
	SpotTypeDeclarationIndex = InShader->GetDeclarationIndex("SPT_TYPE");

	switch (InType)
	{
		case ml::DrShdDataShadowPassType_Default:
			ModelUniformBlockLocation = 0;
			ShadowUniformBlockLocation = 1;
			AlphaTestUniformBlockLocation = 2;
			AlphaTestTextureLocation = 0;
			break;
		case ml::DrShdDataShadowPassType_Instance:
			ShadowUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			AlphaTestTextureLocation = 0;
			break;
		case ml::DrShdDataShadowPassType_InstanceNodeAnim:
			NodeAnimUniformBlockLocation = 0;
			ShadowUniformBlockLocation = 1;
			AlphaTestUniformBlockLocation = 2;
			AlphaTestTextureLocation = 0;
			break;
		case ml::DrShdDataShadowPassType_Motion:
			MotionStorageBufferLocation = 0;
			ShadowUniformBlockLocation = 1;
			AlphaTestUniformBlockLocation = 2;
			AlphaTestTextureLocation = 0;
			break;
		case ml::DrShdDataShadowPassType_FlagWave:
			ModelUniformBlockLocation = 0;
			ShadowUniformBlockLocation = 1;
			AlphaTestUniformBlockLocation = 2;
			FlagWaveUniformBlockLocation = 3;
			AlphaTestTextureLocation = 0;
			FlagWaveTexture1Location = 1;
			FlagWaveTexture2Location = 2;
			break;
	}
}

void ml::DrShdDataShadowPassShader::BindShader(ml::DrVertexFetch& InFetch)
{
	Shader->BindShader(InFetch);
}

void ml::DrShdDataShadowPassShader::SetTexType(uint32 InType)
{
	Shader->SetDeclaration(TexTypeDeclarationIndex, InType);
}

void ml::DrShdDataShadowPassShader::SetSpotType(uint32 InType)
{
	Shader->SetDeclaration(SpotTypeDeclarationIndex, InType);
}

uint32 ml::DrShdDataShadowPassShader::GetShadowUniformBlockLocation()
{
	return ShadowUniformBlockLocation;
}

uint32 ml::DrShdDataShadowPassShader::GetAlphaTestUniformBlockLocation()
{
	return AlphaTestUniformBlockLocation;
}

uint32 ml::DrShdDataShadowPassShader::GetModelUniformBlockLocation()
{
	return ModelUniformBlockLocation;
}

uint32 ml::DrShdDataShadowPassShader::GetNodeAnimUniformBlockLocation()
{
	return NodeAnimUniformBlockLocation;
}

uint32 ml::DrShdDataShadowPassShader::GetFlagWaveUniformBlockLocation()
{
	return FlagWaveUniformBlockLocation;
}

uint32 ml::DrShdDataShadowPassShader::GetMotionStorageBufferLocation()
{
	return MotionStorageBufferLocation;
}

uint32 ml::DrShdDataShadowPassShader::GetAlphaTestTextureLocation()
{
	return AlphaTestTextureLocation;
}

uint32 ml::DrShdDataShadowPassShader::GetFlagWaveTexture1Location()
{
	return FlagWaveTexture1Location;
}

uint32 ml::DrShdDataShadowPassShader::GetFlagWaveTexture2Location()
{
	return FlagWaveTexture2Location;
}
