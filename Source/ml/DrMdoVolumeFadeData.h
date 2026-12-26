#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

static constexpr uint32 VOLUME_FADE_COLOR_MAX = 5;

class DrMdoVolumeFadeData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoVolumeFadeData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData, ml::DrMdoShaderParamData* InShaderParamData);
	void Update();
	void UpdateUniformBlock(ml::DrMdoShaderParamData* InShaderParamData, grlib::BufferArray2* InUniformBlockArray, float InBoundsRadius);
	void SetRatio(uint32 InMeshIndex, float InRatio);
	void SetAnimAddRatio(uint32 InMeshIndex, float InAddRatio);
	void SetParams(uint32 InMeshIndex, const ml::DrMdoVolumeFadeParams& InParams);
	uint32 GetMeshCount() const;
	float GetRatio(uint32 InMeshIndex, bool bInPending = false) const;
	const ml::DrMdoVolumeFadeParams& GetParams(uint32 InMeshIndex, bool bInPending = false) const;

private:
	ml::DrMdoVolumeFadeMesh* Meshes = nullptr;
	uint32 MeshCount = 0;
	uint32 ShaderParamIndex = NO_INDEX;
};

struct DrMdoVolumeFadeParams
{
	mm::Col3 Colors[ml::VOLUME_FADE_COLOR_MAX] = { mm::Col3::Black, mm::Col3::Red, mm::Col3(1.0f, 1.0f, 0.5f), mm::Col3::Red, mm::Col3(0.05f) };
	float Alphas[ml::VOLUME_FADE_COLOR_MAX] = { 0.0f, 1.0f, 1.0f, 1.0f, 0.0f };
	mm::Vec3 Scale = mm::Vec3::One;
	mm::Vec3 Center = mm::Vec3::Zero;
	float BlendRatios[ml::VOLUME_FADE_COLOR_MAX] = { 0.01f , 0.02f, 0.03f, 0.04f, 0.05f };
	float KeepRatios[ml::VOLUME_FADE_COLOR_MAX] = { 0.06f , 0.07f, 0.08f, 0.09f, 0.1f };
	float Distance = 1.0f;
	float Directivity = 0.5f;
	uint32 TextureIndex = 0;
};

enum DrMdoVolumeFadeDirtyFlag : uint8
{
	DrMdoVolumeFadeDirtyFlag_Params,
	DrMdoVolumeFadeDirtyFlag_Ratio,
	DrMdoVolumeFadeDirtyFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoVolumeFadeDirtyFlag, DrMdoVolumeFadeDirtyFlags);

struct DrMdoVolumeFadeMesh
{
	ml::DrMdoVolumeFadeParams Params;
	float RatioBase = 0.0f;
	float Ratio = 0.0f;
	ml::DrMdoVolumeFadeParams PendingParams_Dbl[2];
	float PendingRatio_Dbl[2];
	ml::DrMdoVolumeFadeDirtyFlags PendingDirtyFlags_Dbl[2];
};

MM_NAMESPACE_END()
