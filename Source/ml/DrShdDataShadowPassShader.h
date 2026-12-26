#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrShdDataShadowPassType : uint32
{
	DrShdDataShadowPassType_Default,
	DrShdDataShadowPassType_Instance,
	DrShdDataShadowPassType_Motion,
	DrShdDataShadowPassType_InstanceNodeAnim,
	DrShdDataShadowPassType_FlagWave,
	DrShdDataShadowPassType_COUNT,
};

class DrShdDataShadowPassShader : public mm::NoCopy
{
public:
	explicit DrShdDataShadowPassShader(ml::DrShdDataShader* InShader, ml::DrShdDataShadowPassType InType);
	void BindShader(ml::DrVertexFetch& InFetch);
	void SetTexType(uint32 InType);
	void SetSpotType(uint32 InType);
	uint32 GetShadowUniformBlockLocation();
	uint32 GetAlphaTestUniformBlockLocation();
	uint32 GetModelUniformBlockLocation();
	uint32 GetNodeAnimUniformBlockLocation();
	uint32 GetFlagWaveUniformBlockLocation();
	uint32 GetMotionStorageBufferLocation();
	uint32 GetAlphaTestTextureLocation();
	uint32 GetFlagWaveTexture1Location();
	uint32 GetFlagWaveTexture2Location();

private:
	ml::DrShdDataShader* Shader = nullptr;
	ml::DrShdDataShadowPassType Type;
	uint32 TexTypeDeclarationIndex = NO_INDEX;
	uint32 SpotTypeDeclarationIndex = NO_INDEX;
	uint32 ShadowUniformBlockLocation = NO_INDEX;
	uint32 AlphaTestUniformBlockLocation = NO_INDEX;
	uint32 ModelUniformBlockLocation = NO_INDEX;
	uint32 NodeAnimUniformBlockLocation = NO_INDEX;
	uint32 FlagWaveUniformBlockLocation = NO_INDEX;
	uint32 MotionStorageBufferLocation = NO_INDEX;
	uint32 AlphaTestTextureLocation = NO_INDEX;
	uint32 FlagWaveTexture1Location = NO_INDEX;
	uint32 FlagWaveTexture2Location = NO_INDEX;
};

MM_NAMESPACE_END()
