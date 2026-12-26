#pragma once

#include "ml.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

enum DrAPDepthTest : uint32
{
	DrAPDepthTest_Disabled,
	DrAPDepthTest_LessEqual,
	DrAPDepthTest_Less,
	DrAPDepthTest_Equal,
	DrAPDepthTest_COUNT,
};

enum DrAPDepthWrite : uint32
{
	DrAPDepthWrite_Disabled,
	DrAPDepthWrite_Enabled,
	DrAPDepthWrite_COUNT,
};

enum DrAPStencilMode : uint32
{
	DrAPStencilMode_Disabled,
	DrAPStencilMode_Write,
	DrAPStencilMode_Test,
	DrAPStencilMode_Clear,
	DrAPStencilMode_Fill,
	DrAPStencilMode_TestLodBlend,
	DrAPStencilMode_TestFaceDetail,
	DrAPStencilMode_WriteFaceDetail,
	DrAPStencilMode_TestMotion,
	DrAPStencilMode_COUNT,
};

enum DrAPBlend : uint32
{
	DrAPBlend_None,
	DrAPBlend_AlphaBlend,
	DrAPBlend_AlphaAdd,
	DrAPBlend_Multiply,
	DrAPBlend_MultiplyRcp,
	DrAPBlend_Add,
	DrAPBlend_InvBlend,
	DrAPBlend_AlphaBlendTarget0,
	DrAPBlend_COUNT,
};

enum DrAPCull : uint32
{
	DrAPCull_Back,
	DrAPCull_Front,
	DrAPCull_None,
	DrAPCull_Both,
	DrAPCull_COUNT,
};

enum DrAPTextureAddress : uint32
{
	DrAPTextureAddress_Repeat,
	DrAPTextureAddress_Mirror,
	DrAPTextureAddress_Clamp,
	DrAPTextureAddress_Border,
	DrAPTextureAddress_COUNT,
};

enum DrAPTextureFilter : uint32
{
	DrAPTextureFilter_Point,
	DrAPTextureFilter_Linear,
	DrAPTextureFilter_COUNT,
};

enum DrAPTextureMipmap : uint32
{
	DrAPTextureMipmap_Off,
	DrAPTextureMipmap_On,
	DrAPTextureMipmap_COUNT,
};

enum DrAPSampler : uint32
{
	DrAPSampler_ClampLinear3D = 64,
	DrAPSampler_ClampPoint3D,
	DrAPSampler_RepeatLinear3D,
	DrAPSampler_RepeatPoint3D,
	DrAPSampler_LinearCube,
	DrAPSampler_PointCube,
	DrAPSampler_LinearMipmapCube,
	DrAPSampler_PointMipmapCube,
	DrAPSampler_DepthCompare,
	DrAPSampler_BorderWhite,
	DrAPSampler_BorderBlack,
	DrAPSampler_BorderDepthMax,
	DrAPSampler_BorderDepthMin,
	DrAPSampler_COUNT,
};

class DrAPCache : public mm::PtrSingleton<ml::DrAPCache>
{
public:
	DrAPCache();
	virtual ~DrAPCache() override;
	void CreateSamplers();
	void ReleaseSamplers();
	void Begin();
	void EndGBufferRender();
	void BeginDepthRender();
	void EndDepthRender();
	void BeginInlineDepthRender();
	void EndInlineDepthRender();
	void BeginThicknessFirstRender();
	void EndThicknessFirstRender();
	void BeginThicknessSecondRender();
	void EndThicknessSecondRender();
	void BeginShadowRender();
	void EndShadowRender();
	void BeginRefractionRender();
	void EndRefractionRender();
	void SetDepthStencil(ml::DrAPDepthTest InDepthTest, ml::DrAPDepthWrite InDepthWrite, ml::DrAPStencilMode InStencilMode, uint8 InStencilValue);
	void SetBlend(ml::DrAPBlend InBlend);
	void SetCull(ml::DrAPCull InCull);
	void BeginTextureSampling(ml::DrAPTextureAddress InAddress, ml::DrAPTextureFilter InFilter);
	void BeginTextureSamplingBorderWhite();
	void BeginTextureSamplingBorderBlack();
	void BeginTextureSamplingBorderDepthMax();
	void BeginTextureSamplingBorderDepthMin();
	void BeginTextureSamplingDepthCompare();
	void BeginTextureSamplingRepeat3D(ml::DrAPTextureFilter InFilter);
	void BeginTextureSamplingClamp3D(ml::DrAPTextureFilter InFilter);
	void BeginTextureSamplingCube(ml::DrAPTextureFilter InFilter, bool bMipmap);
	void SetMipmap(bool bInEnable);
	void SetTexture(const grlib::Texture* InTexture, uint32 InLocation);
	void SetTexture(const grlib::Texture* InTexture, const grlib::Sampler* InSampler, uint32 InLocation);
	void SetColorWrite(uint32 InBitmap);

private:
	grlib::Sampler* Samplers = nullptr;
	ml::DrAPDepthTest DepthTest;
	ml::DrAPDepthWrite DepthWrite;
	ml::DrAPStencilMode StencilTest;
	uint32 StencilValue;
	ml::DrAPBlend Blend;
	ml::DrAPCull Cull;
	uint8 SamplerOverride;
	ml::DrAPTextureAddress TextureAddressU;
	ml::DrAPTextureAddress TextureAddressV;
	ml::DrAPTextureFilter TextureFilter;
	ml::DrAPTextureMipmap TextureMipmap;
	uint32 ColorWriteBitmap;
};

MM_NAMESPACE_END()
