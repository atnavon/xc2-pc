#include "DrAPCache.h"

#include "DrManager.h"

#include "grlib/Sampler.h"
#include "grlib/State.h"
#include "grlib/Texture.h"

ml::DrAPCache::DrAPCache()
{
	CreateSamplers();
}

ml::DrAPCache::~DrAPCache()
{
	ReleaseSamplers();
}

union SamplerIndexUnion
{
	struct
	{
		uint32 AddressU : 2;
		uint32 AddressV : 2;
		uint32 Filter : 1;
		uint32 Mipmap : 1;
	};
	uint8 Index = 0;
};

void ml::DrAPCache::CreateSamplers()
{
	Samplers = mm::NewN<grlib::Sampler>(MM_TAG_ALLOC(ml::DrManager::Get().GetSysMem()), ml::DrAPSampler_COUNT);

	for (int32 i = 0; i < ml::DrAPTextureAddress_COUNT; ++i)
	{
		for (int32 j = 0; j < ml::DrAPTextureAddress_COUNT; ++j)
		{
			for (int32 k = 0; k < ml::DrAPTextureFilter_COUNT; ++k)
			{
				for (int32 l = 0; l < ml::DrAPTextureMipmap_COUNT; ++l)
				{
					SamplerIndexUnion Union;

					Union.AddressU = (ml::DrAPTextureAddress)i;
					Union.AddressV = (ml::DrAPTextureAddress)j;
					Union.Filter = (ml::DrAPTextureFilter)k;
					Union.Mipmap = (ml::DrAPTextureMipmap)l;

					grlib::Sampler* Sampler = &Samplers[Union.Index];
					grlib::TextureAddress AddressU = grlib::TextureAddress_ClampToEdge;
					grlib::TextureAddress AddressV = grlib::TextureAddress_ClampToEdge;
					grlib::TextureMinFilter MinFilter = grlib::TextureMinFilter_Point;
					grlib::TextureMagFilter MagFilter = grlib::TextureMagFilter_Point;

					switch (Union.AddressU)
					{
						case ml::DrAPTextureAddress_Repeat:
							AddressU = grlib::TextureAddress_Repeat;
							break;
						case ml::DrAPTextureAddress_Mirror:
							AddressU = grlib::TextureAddress_MirrorRepeat;
							break;
						case ml::DrAPTextureAddress_Clamp:
							AddressU = grlib::TextureAddress_ClampToEdge;
							break;
						case ml::DrAPTextureAddress_Border:
							AddressU = grlib::TextureAddress_ClampToBorder;
							break;
					}

					switch (Union.AddressV)
					{
						case ml::DrAPTextureAddress_Repeat:
							AddressV = grlib::TextureAddress_Repeat;
							break;
						case ml::DrAPTextureAddress_Mirror:
							AddressV = grlib::TextureAddress_MirrorRepeat;
							break;
						case ml::DrAPTextureAddress_Clamp:
							AddressV = grlib::TextureAddress_ClampToEdge;
							break;
						case ml::DrAPTextureAddress_Border:
							AddressV = grlib::TextureAddress_ClampToBorder;
							break;
					}

					switch (Union.Filter)
					{
						case ml::DrAPTextureFilter_Point:
							MinFilter = Union.Mipmap == ml::DrAPTextureMipmap_On ? grlib::TextureMinFilter_Point_MipPoint : grlib::TextureMinFilter_Point;
							MagFilter = grlib::TextureMagFilter_Point;
							break;
						case ml::DrAPTextureFilter_Linear:
							MinFilter = Union.Mipmap == ml::DrAPTextureMipmap_On ? grlib::TextureMinFilter_Linear_MipLinear : grlib::TextureMinFilter_Linear;
							MagFilter = grlib::TextureMagFilter_Linear;
							break;
					}

					Sampler->Initialize(AddressU, AddressV, grlib::TextureAddress_ClampToEdge, MinFilter, MagFilter, 1, 0.0f);
				}
			}
		}
	}

	Samplers[ml::DrAPSampler_ClampLinear3D].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[ml::DrAPSampler_ClampPoint3D].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Point, grlib::TextureMagFilter_Point);
	Samplers[ml::DrAPSampler_RepeatLinear3D].Initialize(grlib::TextureAddress_Repeat, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[ml::DrAPSampler_RepeatPoint3D].Initialize(grlib::TextureAddress_Repeat, grlib::TextureMinFilter_Point, grlib::TextureMagFilter_Point);
	Samplers[ml::DrAPSampler_LinearCube].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[ml::DrAPSampler_PointCube].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Point, grlib::TextureMagFilter_Point);
	Samplers[ml::DrAPSampler_LinearMipmapCube].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Linear_MipLinear, grlib::TextureMagFilter_Linear);
	Samplers[ml::DrAPSampler_PointMipmapCube].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Point_MipPoint, grlib::TextureMagFilter_Point);
	Samplers[ml::DrAPSampler_DepthCompare].InitializeComparison(grlib::BorderColor_White, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear, grlib::ComparisonFunc_LessEqual);
	Samplers[ml::DrAPSampler_BorderWhite].InitializeBorder(grlib::BorderColor_White, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[ml::DrAPSampler_BorderBlack].InitializeBorder(grlib::BorderColor_Transparent, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[ml::DrAPSampler_BorderDepthMax].InitializeBorder(mm::Col4(ml::PACKED_DEPTH_MAX, 0, 0, 0), grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[ml::DrAPSampler_BorderDepthMin].InitializeBorder(mm::Col4(-ml::PACKED_DEPTH_MAX, 0, 0, 0), grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
}

void ml::DrAPCache::ReleaseSamplers()
{
	mm::SafeDeleteN(ml::DrManager::Get().GetSysMem(), Samplers, ml::DrAPSampler_COUNT);
}

void ml::DrAPCache::Begin()
{
	DepthTest = ml::DrAPDepthTest(-1);
	DepthWrite = ml::DrAPDepthWrite(-1);
	StencilTest = ml::DrAPStencilMode(-1);
	StencilValue = UINT32_MAX;
	Cull = ml::DrAPCull(-1);
	Blend = ml::DrAPBlend(-1);
	SamplerOverride = 0;
	TextureAddressU = ml::DrAPTextureAddress(-1);
	TextureAddressV = ml::DrAPTextureAddress(-1);
	TextureFilter = ml::DrAPTextureFilter(-1);
	TextureMipmap = ml::DrAPTextureMipmap(-1);
	ColorWriteBitmap = 0;
}

void ml::DrAPCache::EndGBufferRender()
{
	ColorWriteBitmap = UINT32_MAX;

	grlib::State::SetColorWrite(true);
}

void ml::DrAPCache::BeginDepthRender()
{
	DepthTest = ml::DrAPDepthTest_Less;
	DepthWrite = ml::DrAPDepthWrite_Enabled;
	StencilTest = ml::DrAPStencilMode_Disabled;
	Cull = ml::DrAPCull_None;
	ColorWriteBitmap = 0;

	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Less);
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetColorWrite(false);
}

void ml::DrAPCache::EndDepthRender()
{
	ColorWriteBitmap = UINT32_MAX;

	grlib::State::SetColorWrite(true);
}

void ml::DrAPCache::BeginInlineDepthRender()
{
	DepthTest = ml::DrAPDepthTest_Less;
	DepthWrite = ml::DrAPDepthWrite_Enabled;
	StencilTest = ml::DrAPStencilMode_Disabled;
	ColorWriteBitmap = 0;

	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Less);
	grlib::State::SetStencilStateOff();
	grlib::State::SetColorWrite(false);
}

void ml::DrAPCache::EndInlineDepthRender()
{
	ColorWriteBitmap = UINT32_MAX;

	grlib::State::SetColorWrite(true);
}

void ml::DrAPCache::BeginThicknessFirstRender()
{
	DepthTest = ml::DrAPDepthTest_Less;
	DepthWrite = ml::DrAPDepthWrite_Disabled;
	StencilTest = ml::DrAPStencilMode_Disabled;
	Cull = ml::DrAPCull_None;
	Blend = ml::DrAPBlend(-1);

	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_Less);
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetColorWrite(true, false, false, false);
	grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Min, grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Add);
}

void ml::DrAPCache::EndThicknessFirstRender()
{
	ColorWriteBitmap = UINT32_MAX;

	grlib::State::SetColorWrite(true);
}

void ml::DrAPCache::BeginThicknessSecondRender()
{
	DepthTest = ml::DrAPDepthTest_Less;
	DepthWrite = ml::DrAPDepthWrite_Enabled;
	StencilTest = ml::DrAPStencilMode_Disabled;
	Cull = ml::DrAPCull_None;
	ColorWriteBitmap = 0;

	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Less);
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetColorWrite(false);
}

void ml::DrAPCache::EndThicknessSecondRender()
{
	ColorWriteBitmap = UINT32_MAX;

	grlib::State::SetColorWrite(true);
}

void ml::DrAPCache::BeginShadowRender()
{
	DepthTest = ml::DrAPDepthTest_Less;
	DepthWrite = ml::DrAPDepthWrite_Enabled;
	StencilTest = ml::DrAPStencilMode_Disabled;
	Cull = ml::DrAPCull_None;
	Blend = ml::DrAPBlend_None;
	ColorWriteBitmap = 0;

	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Less);
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetColorWrite(false);
}

void ml::DrAPCache::EndShadowRender()
{
	ColorWriteBitmap = UINT32_MAX;

	grlib::State::SetColorWrite(true);
}

void ml::DrAPCache::BeginRefractionRender()
{
	ColorWriteBitmap = 0;

	grlib::State::SetColorWrite(false);
}

void ml::DrAPCache::EndRefractionRender()
{
	ColorWriteBitmap = UINT32_MAX;

	grlib::State::SetColorWrite(true);
}

void ml::DrAPCache::SetDepthStencil(ml::DrAPDepthTest InDepthTest, ml::DrAPDepthWrite InDepthWrite, ml::DrAPStencilMode InStencilMode, uint8 InStencilValue)
{
	if (DepthTest != InDepthTest or DepthWrite != InDepthWrite or StencilTest != InStencilMode or StencilValue != InStencilValue)
	{
		DepthTest = InDepthTest;
		DepthWrite = InDepthWrite;
		StencilTest = InStencilMode;
		StencilValue = InStencilValue;

		bool bDepthTest = false;
		bool bDepthWrite = false;
		grlib::ComparisonFunc DepthFunc = grlib::ComparisonFunc_Always;

		switch (InDepthTest)
		{
			case ml::DrAPDepthTest_Disabled:
				bDepthTest = false;
				DepthFunc = grlib::ComparisonFunc_Always;
				break;
			case ml::DrAPDepthTest_Equal:
				bDepthTest = true;
				DepthFunc = grlib::ComparisonFunc_Equal;
				break;
			case ml::DrAPDepthTest_Less:
				bDepthTest = true;
				DepthFunc = grlib::ComparisonFunc_Less;
				break;
			case ml::DrAPDepthTest_LessEqual:
				bDepthTest = true;
				DepthFunc = grlib::ComparisonFunc_LessEqual;
				break;
		}

		switch (InDepthWrite)
		{
			case ml::DrAPDepthWrite_Enabled:
				bDepthWrite = true;
				break;
			case ml::DrAPDepthWrite_Disabled:
				bDepthWrite = false;
				break;
		}

		bool bStencilTest = false;
		grlib::ComparisonFunc StencilFunc = grlib::ComparisonFunc_Always;
		uint8 StencilValue = InStencilValue;
		uint8 StencilTestMask = 0xFF;
		uint8 StencilWriteMask = 0xFF;
		grlib::StencilOp StencilOp = grlib::StencilOp_Replace;

		switch (InStencilMode)
		{
			case ml::DrAPStencilMode_Disabled:
				bStencilTest = false;
				break;
			case ml::DrAPStencilMode_Write:
				bStencilTest = true;
				StencilFunc = grlib::ComparisonFunc_Always;
				StencilTestMask = 0xFF;
				StencilWriteMask = 0xFF;
				StencilOp = grlib::StencilOp_Replace;
				break;
			case ml::DrAPStencilMode_Test:
				bStencilTest = true;
				StencilFunc = grlib::ComparisonFunc_Equal;
				StencilTestMask = StencilValue;
				StencilWriteMask = StencilValue;
				StencilOp = grlib::StencilOp_Keep;
				break;
			case ml::DrAPStencilMode_Clear:
				bStencilTest = true;
				StencilFunc = grlib::ComparisonFunc_Always;
				StencilValue = 0;
				StencilTestMask = 0xFF;
				StencilWriteMask = 0xFF;
				StencilOp = grlib::StencilOp_Replace;
				break;
			case ml::DrAPStencilMode_Fill:
				bStencilTest = true;
				StencilFunc = grlib::ComparisonFunc_NotEqual;
				StencilTestMask = StencilValue;
				StencilWriteMask = StencilValue;
				StencilOp = grlib::StencilOp_Replace;
				break;
			case ml::DrAPStencilMode_TestLodBlend:
				bStencilTest = true;
				StencilFunc = grlib::ComparisonFunc_Equal;
				StencilTestMask = StencilValue | ml::DrStencilFlag_LodBlend;
				StencilWriteMask = StencilValue | ml::DrStencilFlag_LodBlend;
				StencilOp = grlib::StencilOp_Keep;
				break;
			case ml::DrAPStencilMode_TestFaceDetail:
				bStencilTest = true;
				StencilFunc = grlib::ComparisonFunc_Equal;
				StencilTestMask = ml::DrStencilFlag_FaceDetail;
				StencilWriteMask = StencilValue;
				StencilOp = grlib::StencilOp_Replace;
				break;
			case ml::DrAPStencilMode_WriteFaceDetail:
				bStencilTest = true;
				StencilFunc = grlib::ComparisonFunc_Always;
				StencilTestMask = ml::DrStencilFlag_FaceDetail;
				StencilWriteMask = StencilValue | ml::DrStencilFlag_FaceDetail;
				StencilOp = grlib::StencilOp_Replace;
				break;
			case ml::DrAPStencilMode_TestMotion:
				bStencilTest = true;
				StencilFunc = grlib::ComparisonFunc_Equal;
				StencilTestMask = StencilValue | ml::DrStencilFlag_Motion;
				StencilWriteMask = StencilValue;
				StencilOp = grlib::StencilOp_Keep;
				break;
		}

		grlib::State::SetDepthState(bDepthTest, bDepthWrite, DepthFunc);
		grlib::State::SetStencilState(bStencilTest, StencilFunc, StencilValue, StencilTestMask, StencilWriteMask, StencilOp, grlib::StencilOp_Keep, grlib::StencilOp_Keep);
	}
}

void ml::DrAPCache::SetBlend(ml::DrAPBlend InBlend)
{
	if (Blend != InBlend)
	{
		Blend = InBlend;

		switch (InBlend)
		{
			case ml::DrAPBlend_None:
				grlib::State::SetBlendStateOff();
				break;
			case ml::DrAPBlend_AlphaBlend:
				grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
				break;
			case ml::DrAPBlend_AlphaAdd:
				grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_One, grlib::BlendOp_Add);
				break;
			case ml::DrAPBlend_Multiply:
				grlib::State::SetBlendState(grlib::BlendFactor_Zero, grlib::BlendFactor_SrcColor, grlib::BlendOp_Add);
				break;
			case ml::DrAPBlend_MultiplyRcp:
				grlib::State::SetBlendState(grlib::BlendFactor_OneMinusDstColor, grlib::BlendFactor_Zero, grlib::BlendOp_Add);
				break;
			case ml::DrAPBlend_Add:
				grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Add);
				break;
			case ml::DrAPBlend_InvBlend:
				grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_SrcAlpha, grlib::BlendOp_Add);
				break;
			case ml::DrAPBlend_AlphaBlendTarget0:
				grlib::State::SetBlendStateOff();
				grlib::State::SetBlendState(0, grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
				break;
		}
	}
}

void ml::DrAPCache::SetCull(ml::DrAPCull InCull)
{
	if (Cull != InCull)
	{
		Cull = InCull;

		grlib::CullMode CullMode = grlib::CullMode_None;

		switch (InCull)
		{
			case ml::DrAPCull_None:
				CullMode = grlib::CullMode_None;
				break;
			case ml::DrAPCull_Front:
				CullMode = grlib::CullMode_Front;
				break;
			case ml::DrAPCull_Back:
				CullMode = grlib::CullMode_Back;
				break;
			case ml::DrAPCull_Both:
				CullMode = grlib::CullMode_Both;
				break;
		}

		grlib::State::SetCullMode(CullMode);
	}
}

void ml::DrAPCache::BeginTextureSampling(ml::DrAPTextureAddress InAddress, ml::DrAPTextureFilter InFilter)
{
	SamplerOverride = 0;
	TextureAddressU = InAddress;
	TextureAddressV = InAddress;
	TextureFilter = InFilter;
	TextureMipmap = ml::DrAPTextureMipmap_Off;
}

void ml::DrAPCache::BeginTextureSamplingBorderWhite()
{
	SamplerOverride = ml::DrAPSampler_BorderWhite + 1;
}

void ml::DrAPCache::BeginTextureSamplingBorderBlack()
{
	SamplerOverride = ml::DrAPSampler_BorderBlack + 1;
}

void ml::DrAPCache::BeginTextureSamplingBorderDepthMax()
{
	SamplerOverride = ml::DrAPSampler_BorderDepthMax + 1;
}

void ml::DrAPCache::BeginTextureSamplingBorderDepthMin()
{
	SamplerOverride = ml::DrAPSampler_BorderDepthMin + 1;
}

void ml::DrAPCache::BeginTextureSamplingDepthCompare()
{
	SamplerOverride = ml::DrAPSampler_DepthCompare + 1;
}

void ml::DrAPCache::BeginTextureSamplingRepeat3D(ml::DrAPTextureFilter InFilter)
{
	if (InFilter == ml::DrAPTextureFilter_Point)
	{
		SamplerOverride = ml::DrAPSampler_RepeatPoint3D + 1;
	}
	else
	{
		SamplerOverride = ml::DrAPSampler_RepeatLinear3D + 1;
	}
}

void ml::DrAPCache::BeginTextureSamplingClamp3D(ml::DrAPTextureFilter InFilter)
{
	if (InFilter == ml::DrAPTextureFilter_Point)
	{
		SamplerOverride = ml::DrAPSampler_ClampPoint3D + 1;
	}
	else
	{
		SamplerOverride = ml::DrAPSampler_ClampLinear3D + 1;
	}
}

void ml::DrAPCache::BeginTextureSamplingCube(ml::DrAPTextureFilter InFilter, bool bMipmap)
{
	if (InFilter == ml::DrAPTextureFilter_Point)
	{
		if (bMipmap)
		{
			SamplerOverride = ml::DrAPSampler_PointMipmapCube + 1;
		}
		else
		{
			SamplerOverride = ml::DrAPSampler_PointCube + 1;
		}
	}
	else
	{
		if (bMipmap)
		{
			SamplerOverride = ml::DrAPSampler_LinearMipmapCube + 1;
		}
		else
		{
			SamplerOverride = ml::DrAPSampler_LinearCube + 1;
		}
	}
}

void ml::DrAPCache::SetMipmap(bool bInEnable)
{
	if (bInEnable)
	{
		TextureMipmap = ml::DrAPTextureMipmap_On;
	}
	else
	{
		TextureMipmap = ml::DrAPTextureMipmap_Off;
	}
}

void ml::DrAPCache::SetTexture(const grlib::Texture* InTexture, uint32 InLocation)
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	grlib::Sampler* Sampler;

	if (SamplerOverride)
	{
		Sampler = &Samplers[SamplerOverride - 1];
	}
	else
	{
		SamplerIndexUnion IndexUnion;

		IndexUnion.AddressU = TextureAddressU;
		IndexUnion.AddressV = TextureAddressV;
		IndexUnion.Filter = TextureFilter;
		IndexUnion.Mipmap = TextureMipmap;

		Sampler = &Samplers[IndexUnion.Index];
	}

	Sampler->BindSampler(InLocation);

	InTexture->BindTexture(InLocation);
}

void ml::DrAPCache::SetTexture(const grlib::Texture* InTexture, const grlib::Sampler* InSampler, uint32 InLocation)
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	InSampler->BindSampler(InLocation);
	InTexture->BindTexture(InLocation);
}

void ml::DrAPCache::SetColorWrite(uint32 InBitmap)
{
	if (ColorWriteBitmap != InBitmap)
	{
		ColorWriteBitmap = InBitmap;

		grlib::State::SetColorWriteBitmap(ColorWriteBitmap);
	}
}
