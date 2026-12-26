#include "DrShdDataDepthPassShader.h"

#include "DrShdDataShader.h"

ml::DrShdDataDepthPassShader::DrShdDataDepthPassShader(ml::DrShdDataShader* InShader, ml::DrShdDataDepthPassType InType)
{
	Shader = InShader;
	Type = InType;
	PassTypeDeclarationIndex = InShader->GetDeclarationIndex("DECL_PASS_TYPE");

	switch (InType)
	{
		case ml::DrShdDataDepthPassType_D:
			ModelUniformBlockLocation = 2;
			break;
		case ml::DrShdDataDepthPassType_DP:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			DitherUniformBlockLocation = 4;
			DitherTexture1Location = 1;
			break;
		case ml::DrShdDataDepthPassType_DTA:
		case ml::DrShdDataDepthPassType_DTR:
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			AlphaTestTextureLocation = 0;
			break;
		case ml::DrShdDataDepthPassType_DTAF:
		case ml::DrShdDataDepthPassType_DTRF:
		case ml::DrShdDataDepthPassType_DTAP:
		case ml::DrShdDataDepthPassType_DTRP:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			DitherUniformBlockLocation = 4;
			AlphaTestTextureLocation = 0;
			DitherTexture1Location = 1;
			break;
		case ml::DrShdDataDepthPassType_DTAPF:
		case ml::DrShdDataDepthPassType_DTRPF:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			DitherUniformBlockLocation = 4;
			AlphaTestTextureLocation = 0;
			DitherTexture1Location = 1;
			DitherTexture2Location = 5;
			break;
		case ml::DrShdDataDepthPassType_M:
			StaticUniformBlockLocation = 0;
			MotionStorageBufferLocation = 0;
			break;
		case ml::DrShdDataDepthPassType_MP:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			DitherUniformBlockLocation = 4;
			MotionStorageBufferLocation = 0;
			DitherTexture1Location = 1;
			break;
		case ml::DrShdDataDepthPassType_MTA:
		case ml::DrShdDataDepthPassType_MTR:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			MotionStorageBufferLocation = 0;
			AlphaTestTextureLocation = 0;
			break;
		case ml::DrShdDataDepthPassType_MTAF:
		case ml::DrShdDataDepthPassType_MTRF:
		case ml::DrShdDataDepthPassType_MTAP:
		case ml::DrShdDataDepthPassType_MTRP:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			DitherUniformBlockLocation = 4;
			MotionStorageBufferLocation = 0;
			AlphaTestTextureLocation = 0;
			DitherTexture1Location = 1;
			break;
		case ml::DrShdDataDepthPassType_MTAPF:
		case ml::DrShdDataDepthPassType_MTRPF:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			DitherUniformBlockLocation = 4;
			MotionStorageBufferLocation = 0;
			AlphaTestTextureLocation = 0;
			DitherTexture1Location = 1;
			DitherTexture2Location = 5;
			break;
		case ml::DrShdDataDepthPassType_FW:
			ModelUniformBlockLocation = 2;
			FlagWaveUniformBlockLocation = 3;
			FlagWaveTexture1Location = 3;
			FlagWaveTexture2Location = 4;
			break;
		case ml::DrShdDataDepthPassType_FW_P:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			FlagWaveUniformBlockLocation = 3;
			DitherUniformBlockLocation = 4;
			DitherTexture1Location = 1;
			FlagWaveTexture1Location = 3;
			FlagWaveTexture2Location = 4;
			break;
		case ml::DrShdDataDepthPassType_FW_TA:
		case ml::DrShdDataDepthPassType_FW_TR:
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			FlagWaveUniformBlockLocation = 3;
			AlphaTestTextureLocation = 0;
			FlagWaveTexture1Location = 3;
			FlagWaveTexture2Location = 4;
			break;
		case ml::DrShdDataDepthPassType_FW_TAF:
		case ml::DrShdDataDepthPassType_FW_TRF:
		case ml::DrShdDataDepthPassType_FW_TAP:
		case ml::DrShdDataDepthPassType_FW_TRP:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			FlagWaveUniformBlockLocation = 3;
			DitherUniformBlockLocation = 4;
			AlphaTestTextureLocation = 0;
			DitherTexture1Location = 1;
			FlagWaveTexture1Location = 3;
			FlagWaveTexture2Location = 4;
			break;
		case ml::DrShdDataDepthPassType_FW_TAPF:
		case ml::DrShdDataDepthPassType_FW_TRPF:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			ModelUniformBlockLocation = 2;
			FlagWaveUniformBlockLocation = 3;
			DitherUniformBlockLocation = 4;
			AlphaTestTextureLocation = 0;
			DitherTexture1Location = 1;
			FlagWaveTexture1Location = 3;
			FlagWaveTexture2Location = 4;
			DitherTexture2Location = 5;
			break;
		case ml::DrShdDataDepthPassType_I:
			StaticUniformBlockLocation = 0;
			break;
		case ml::DrShdDataDepthPassType_IP:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			DitherUniformBlockLocation = 4;
			DitherTexture1Location = 1;
			break;
		case ml::DrShdDataDepthPassType_ITA:
		case ml::DrShdDataDepthPassType_ITR:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			AlphaTestTextureLocation = 0;
			break;
		case ml::DrShdDataDepthPassType_ITAP:
		case ml::DrShdDataDepthPassType_ITRP:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			DitherUniformBlockLocation = 4;
			AlphaTestTextureLocation = 0;
			DitherTexture1Location = 1;
			break;
		case ml::DrShdDataDepthPassType_IBP:
		case ml::DrShdDataDepthPassType_IYBP:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			DitherUniformBlockLocation = 4;
			BillboardUniformBlockLocation = 3;
			DitherTexture1Location = 1;
			break;
		case ml::DrShdDataDepthPassType_IBTAP:
		case ml::DrShdDataDepthPassType_IBTRP:
		case ml::DrShdDataDepthPassType_IYBTAP:
		case ml::DrShdDataDepthPassType_IYBTRP:
			StaticUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 1;
			DitherUniformBlockLocation = 4;
			BillboardUniformBlockLocation = 3;
			AlphaTestTextureLocation = 0;
			DitherTexture1Location = 1;
			break;
	}
}

void ml::DrShdDataDepthPassShader::BindShader(uint32 InFetchIndex, ml::DrMdoRenderDepthPassType InDepthType)
{
	Shader->SetDeclaration(PassTypeDeclarationIndex, InDepthType);
	Shader->BindShader(InFetchIndex);
}

uint32 ml::DrShdDataDepthPassShader::GetStaticUniformBlockLocation()
{
	return StaticUniformBlockLocation;
}

uint32 ml::DrShdDataDepthPassShader::GetAlphaTestUniformBlockLocation()
{
	return AlphaTestUniformBlockLocation;
}

uint32 ml::DrShdDataDepthPassShader::GetModelUniformBlockLocation()
{
	return ModelUniformBlockLocation;
}

uint32 ml::DrShdDataDepthPassShader::GetDitherUniformBlockLocation()
{
	return DitherUniformBlockLocation;
}

uint32 ml::DrShdDataDepthPassShader::GetBillboardUniformBlockLocation()
{
	return BillboardUniformBlockLocation;
}

uint32 ml::DrShdDataDepthPassShader::GetFlagWaveUniformBlockLocation()
{
	return FlagWaveUniformBlockLocation;
}

uint32 ml::DrShdDataDepthPassShader::GetMotionStorageBufferLocation()
{
	return MotionStorageBufferLocation;
}

uint32 ml::DrShdDataDepthPassShader::GetAlphaTestTextureLocation()
{
	return AlphaTestTextureLocation;
}

uint32 ml::DrShdDataDepthPassShader::GetDitherTexture1Location()
{
	return DitherTexture1Location;
}

uint32 ml::DrShdDataDepthPassShader::GetDitherTexture2Location()
{
	return DitherTexture2Location;
}

uint32 ml::DrShdDataDepthPassShader::GetFlagWaveTexture1Location()
{
	return FlagWaveTexture1Location;
}

uint32 ml::DrShdDataDepthPassShader::GetFlagWaveTexture2Location()
{
	return FlagWaveTexture2Location;
}
