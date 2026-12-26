#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrShdDataDepthPassType : uint32
{
	DrShdDataDepthPassType_D,
	DrShdDataDepthPassType_DTA,
	DrShdDataDepthPassType_DTR,
	DrShdDataDepthPassType_DTAF,
	DrShdDataDepthPassType_DTRF,
	DrShdDataDepthPassType_M,
	DrShdDataDepthPassType_MTA,
	DrShdDataDepthPassType_MTR,
	DrShdDataDepthPassType_MTAF,
	DrShdDataDepthPassType_MTRF,
	DrShdDataDepthPassType_I,
	DrShdDataDepthPassType_ITA,
	DrShdDataDepthPassType_ITR,
	DrShdDataDepthPassType_DP,
	DrShdDataDepthPassType_DTAP,
	DrShdDataDepthPassType_DTRP,
	DrShdDataDepthPassType_DTAPF,
	DrShdDataDepthPassType_DTRPF,
	DrShdDataDepthPassType_MP,
	DrShdDataDepthPassType_MTAP,
	DrShdDataDepthPassType_MTRP,
	DrShdDataDepthPassType_MTAPF,
	DrShdDataDepthPassType_MTRPF,
	DrShdDataDepthPassType_IP,
	DrShdDataDepthPassType_ITAP,
	DrShdDataDepthPassType_ITRP,
	DrShdDataDepthPassType_IBP,
	DrShdDataDepthPassType_IBTAP,
	DrShdDataDepthPassType_IBTRP,
	DrShdDataDepthPassType_IYBP,
	DrShdDataDepthPassType_IYBTAP,
	DrShdDataDepthPassType_IYBTRP,
	DrShdDataDepthPassType_FW,
	DrShdDataDepthPassType_FW_TA,
	DrShdDataDepthPassType_FW_TR,
	DrShdDataDepthPassType_FW_TAF,
	DrShdDataDepthPassType_FW_TRF,
	DrShdDataDepthPassType_FW_P,
	DrShdDataDepthPassType_FW_TAP,
	DrShdDataDepthPassType_FW_TRP,
	DrShdDataDepthPassType_FW_TAPF,
	DrShdDataDepthPassType_FW_TRPF,
	DrShdDataDepthPassType_COUNT,
};

class DrShdDataDepthPassShader : public mm::NoCopy
{
public:
	explicit DrShdDataDepthPassShader(ml::DrShdDataShader* InShader, ml::DrShdDataDepthPassType InType);
	void BindShader(uint32 InFetchIndex, ml::DrMdoRenderDepthPassType InDepthType);
	uint32 GetStaticUniformBlockLocation();
	uint32 GetAlphaTestUniformBlockLocation();
	uint32 GetModelUniformBlockLocation();
	uint32 GetDitherUniformBlockLocation();
	uint32 GetBillboardUniformBlockLocation();
	uint32 GetFlagWaveUniformBlockLocation();
	uint32 GetMotionStorageBufferLocation();
	uint32 GetAlphaTestTextureLocation();
	uint32 GetDitherTexture1Location();
	uint32 GetDitherTexture2Location();
	uint32 GetFlagWaveTexture1Location();
	uint32 GetFlagWaveTexture2Location();

private:
	ml::DrShdDataShader* Shader = nullptr;
	ml::DrShdDataDepthPassType Type;
	uint32 PassTypeDeclarationIndex = NO_INDEX;
	uint32 StaticUniformBlockLocation = NO_INDEX;
	uint32 AlphaTestUniformBlockLocation = NO_INDEX;
	uint32 ModelUniformBlockLocation = NO_INDEX;
	uint32 DitherUniformBlockLocation = NO_INDEX;
	uint32 BillboardUniformBlockLocation = NO_INDEX;
	uint32 FlagWaveUniformBlockLocation = NO_INDEX;
	uint32 MotionStorageBufferLocation = NO_INDEX;
	uint32 AlphaTestTextureLocation = NO_INDEX;
	uint32 DitherTexture1Location = NO_INDEX;
	uint32 DitherTexture2Location = NO_INDEX;
	uint32 FlagWaveTexture1Location = NO_INDEX;
	uint32 FlagWaveTexture2Location = NO_INDEX;
};

MM_NAMESPACE_END()
