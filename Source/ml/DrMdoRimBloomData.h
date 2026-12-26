#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrMdoRimBloomDirtyFlag : uint8
{
	DrMdoRimBloomDirtyFlag_None,
	DrMdoRimBloomDirtyFlag_Color,
	DrMdoRimBloomDirtyFlag_Power,
	DrMdoRimBloomDirtyFlag_BlackRatio,
	DrMdoRimBloomDirtyFlag_Emissive,
	DrMdoRimBloomDirtyFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoRimBloomDirtyFlag, DrMdoRimBloomDirtyFlags);

class DrMdoRimBloomData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoRimBloomData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData, ml::DrMdoShaderParamData* InShaderParamData);
	void Update();
	void UpdateUniformBlock(ml::DrMdoShaderParamData* InShaderParamData, grlib::Buffer2* InUniformBlock, bool bInCameraOverlapFade, float InCameraOverlapFadeFactor);
	void SetColor(const mm::Col3& InColor, bool bInDoubleBuffer = true);
	void SetPower(float InPower, bool bInDoubleBuffer = true);
	void SetBlackRatio(float InRatio, bool bInDoubleBuffer = true);
	void SetEmissive(float InEmissive, bool bInDoubleBuffer = true);
	mm::Col3 GetColor(bool bInPending = false) const;
	float GetPower(bool bInPending = false) const;
	float GetBlackRatio(bool bInPending = false) const;
	float GetEmissive(bool bInPending = false) const;

private:
	uint32 ShaderParamIndex = NO_INDEX;
	mm::Col3 Color = mm::Col3::Orange;
	float Power = 0.3f;
	float BlackRatio = 0.0f;
	float Emissive = 0.0f;
	mm::Col3 PendingColor_Dbl[2] = {};
	float PendingPower_Dbl[2] = {};
	float PendingBlackRatio_Dbl[2] = {};
	float PendingEmissive_Dbl[2] = {};
	ml::DrMdoRimBloomDirtyFlags PendingDirtyFlags_Dbl[2];
};

MM_NAMESPACE_END()
