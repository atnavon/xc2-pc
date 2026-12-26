#include "DrPixelPostObjBloom.h"

#include "DrAPCache.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjTMAA.h"
#include "DrPixelPostObjVolume.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

#include "mm/InlineString.h"

ml::DrPixelPostObjBloom::DrPixelPostObjBloom(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	DownTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DownIntermediateTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
	{
		BlurTargets[i][0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
		BlurTargets[i][1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	}
}

ml::DrPixelPostObjBloom::~DrPixelPostObjBloom()
{
	mm::Delete(DrawManager->GetSysMem(), DownTarget);
	mm::Delete(DrawManager->GetSysMem(), DownIntermediateTarget);

	for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
	{
		mm::Delete(DrawManager->GetSysMem(), BlurTargets[i][0]);
		mm::Delete(DrawManager->GetSysMem(), BlurTargets[i][1]);
	}
}

void ml::DrPixelPostObjBloom::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;
	uint16 Width = RenderWidth;
	uint16 Height = RenderHeight;

	switch (PostParams.BloomScaleLevel)
	{
		case 1:
			Width /= 2;
			Height /= 2;
			break;
		case 2:
			Width /= 4;
			Height /= 4;
			break;
	}

	uint16 HalfWidth = mm::Math::AlignUp<uint16>(Width / 2, 2);
	uint16 HalfHeight = mm::Math::AlignUp<uint16>(Height / 2, 2);

	if (InState != ml::DrViewResizeState_Odd)
	{
		DownTarget->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownTarget->SetDebugName("Bloom down");

		DownIntermediateTarget->InitializeColorTarget(Width, Height, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownIntermediateTarget->SetDebugName("Bloom down intermediate");

		uint16 BlurPassWidth = HalfWidth;
		uint16 BlurPassHeight = HalfHeight;

		for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
		{
			BlurTargets[i][0]->InitializeColorTarget(BlurPassWidth, BlurPassHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
			BlurTargets[i][0]->SetDebugName(mm::Str32::Format("Bloom gauss hor %d", i));
			BlurTargets[i][1]->InitializeColorTarget(BlurPassWidth, BlurPassHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
			BlurTargets[i][1]->SetDebugName(mm::Str32::Format("Bloom gauss vert %d", i));

			BlurPassWidth = mm::Math::AlignUp<uint16>(BlurPassWidth / 2, 2);
			BlurPassHeight = mm::Math::AlignUp<uint16>(BlurPassHeight / 2, 2);
		}
	}
}

void ml::DrPixelPostObjBloom::Render()
{
	GRL_DRAW_SCOPE("Bloom");

	RenderExtract();
	RenderCollect();
	RenderBloom();
}

void ml::DrPixelPostObjBloom::RenderExtract()
{
	GRL_DRAW_SCOPE("Extract");

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.bTMAA and PostParams.bBloom2PassExtract)
	{
		RenderDownscale(1);
		RenderDownscale(2);
	}
	else
	{
		RenderDownscale(0);
	}

	RenderGaussianBlur();
}

void ml::DrPixelPostObjBloom::RenderCollect()
{
	GRL_DRAW_SCOPE("Collect");

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();

	grlib::State::SetColorTargetOnly(DownTarget, true);

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_blmCollect);

	bool bVolume = PostManager->IsRenderVolume();

	Shader.SetDeclarationByName("DECL_WITH_VOLUME", bVolume ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Scale[4];
		float TargetWidth = DownTarget->GetWidth();
		float TargetHeight = DownTarget->GetHeight();

		Scale[0] = 1.0f - (1.0f / TargetWidth);
		Scale[1] = 1.0f - (1.0f / TargetHeight);
		Scale[2] = 0.5f / TargetWidth;
		Scale[3] = 0.5f / TargetHeight;

		float Ratios[20];
		float TotalWeight = mm::Math::ArraySum(PostParams.BloomWeight);

		if (TotalWeight == 0.0f)
		{
			TotalWeight = 1.0f;
		}

		if (TotalWeight <= 1.0f or not PostParams.bBloomNormalizeWeights)
		{
			for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
			{
				Ratios[i * 4 + 0] = PostParams.BloomWeight[i];
				Ratios[i * 4 + 1] = PostParams.BloomSaturation[i];
				Ratios[i * 4 + 2] = 0.25f / BlurTargets[i][1]->GetWidth();
				Ratios[i * 4 + 3] = 0.25f / BlurTargets[i][1]->GetHeight();
			}
		}
		else
		{
			for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
			{
				Ratios[i * 4 + 0] = PostParams.BloomWeight[i] / TotalWeight;
				Ratios[i * 4 + 1] = PostParams.BloomSaturation[i];
				Ratios[i * 4 + 2] = 0.25f / BlurTargets[i][1]->GetWidth();
				Ratios[i * 4 + 3] = 0.25f / BlurTargets[i][1]->GetHeight();
			}
		}

		UniformUtil.SetValueFloatArray("gScal", Scale);
		UniformUtil.SetValueVec4("gParm", PixelManager->GetTonemapExposure(), 0.0f, 0.0f, 0.0f);
		UniformUtil.SetValueFloatArray("rat[0]", Ratios);

		UniformUtil.EndUniformBlock();
	}

	uint32 Blur0TexLocation = Program->GetTextureLocation("b0");
	uint32 Blur1TexLocation = Program->GetTextureLocation("b1");
	uint32 Blur2TexLocation = Program->GetTextureLocation("b2");
	uint32 Blur3TexLocation = Program->GetTextureLocation("b3");
	uint32 Blur4TexLocation = Program->GetTextureLocation("b4");
	uint32 VolumeTexLocation = Program->GetTextureLocation("vl");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(BlurTargets[0][1], Blur0TexLocation);
	APCache.SetTexture(BlurTargets[1][1], Blur1TexLocation);
	APCache.SetTexture(BlurTargets[2][1], Blur2TexLocation);
	APCache.SetTexture(BlurTargets[3][1], Blur3TexLocation);
	APCache.SetTexture(BlurTargets[4][1], Blur4TexLocation);

	if (bVolume)
	{
		APCache.SetTexture(PostManager->GetVolume().GetVolumeTexture(), VolumeTexLocation);
	}

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(DownTarget);

	if (PostParams.bBloomBlurCollect)
	{
		RenderCollectBlur();
	}
}

void ml::DrPixelPostObjBloom::RenderCollectBlur()
{
	GRL_DRAW_SCOPE("Collect blur");

	grlib::State::SetColorTargetOnly(DownIntermediateTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_blmBlurAfterCollect);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Scale[4];
		float TargetWidth = DownIntermediateTarget->GetWidth();
		float TargetHeight = DownIntermediateTarget->GetHeight();

		Scale[0] = 1.0f - (1.0f / TargetWidth);
		Scale[1] = 1.0f - (1.0f / TargetHeight);
		Scale[2] = 0.5f / TargetWidth;
		Scale[3] = 0.5f / TargetHeight;

		UniformUtil.SetValueFloatArray("gScal", Scale);
		UniformUtil.SetValueVec4("gParm", 0.0f, 0.0f, 1.0f / TargetWidth, 1.0f / TargetHeight);

		UniformUtil.EndUniformBlock();
	}

	uint32 BlurTexLocation = Program->GetTextureLocation("b");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DownTarget, BlurTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(DownIntermediateTarget);
}

void ml::DrPixelPostObjBloom::RenderBloom()
{
	GRL_DRAW_SCOPE("Apply");

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_blmLast);

	grlib::ColorTarget* ColorTarget = PixelManager->GetActiveColorBufferTarget();
	grlib::Texture* BloomTexture;

	if (PostParams.bBloomBlurCollect)
	{
		BloomTexture = DownIntermediateTarget;
	}
	else
	{
		BloomTexture = DownTarget;
	}

	grlib::State::SetColorTargetOnly(ColorTarget, true);
	grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Add);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Scale[4];
		float TargetWidth = ColorTarget->GetWidth();
		float TargetHeight = ColorTarget->GetHeight();

		Scale[0] = 1.0f - (1.0f / TargetWidth);
		Scale[1] = 1.0f - (1.0f / TargetHeight);
		Scale[2] = 0.5f / TargetWidth;
		Scale[3] = 0.5f / TargetHeight;

		UniformUtil.SetValueFloatArray("gScal", Scale);

		UniformUtil.EndUniformBlock();
	}

	uint32 BloomTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(BloomTexture, BloomTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();
}

void ml::DrPixelPostObjBloom::RenderDownscale(uint32 InPass)
{
	GRL_DRAW_SCOPE_V("Downscale pass %d", InPass);

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	grlib::ColorTarget* OutputTarget = nullptr;
	grlib::ColorTarget* InputTarget = nullptr;
	grlib::Texture* ColorTexture = PixelManager->GetActiveColorBufferTarget();

	if (InPass == 2)
	{
		InputTarget = DownIntermediateTarget;
	}
	else
	{
		if (PostParams.bTMAA)
		{
			InputTarget = PostManager->GetTMAA().GetBloomColorTarget();
		}
		else
		{
			InputTarget = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Bloom);
		}
	}

	if (InPass == 1)
	{
		OutputTarget = DownIntermediateTarget;
	}
	else
	{
		OutputTarget = DownTarget;
	}

	grlib::State::BarrierColorRead(InputTarget);
	grlib::State::BarrierColorRead(PixelManager->GetActiveColorBufferTarget());
	grlib::State::SetColorTargetOnly(OutputTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(InPass == 0 ? ml::DrShdDataPostType_toneBlm : ml::DrShdDataPostType_blmDown2Pass);

	if (InPass == 1)
	{
		Shader.SetDeclarationByName("DECL_PASS", 1);
	}
	else if (InPass == 2)
	{
		Shader.SetDeclarationByName("DECL_PASS", 2);
	}

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Scale[4];

		if (mm::OneOf(InPass, 0, 1))
		{
			float TargetWidth = OutputTarget->GetWidth();
			float TargetHeight = OutputTarget->GetHeight();

			Scale[0] = (2.0f / TargetWidth) + 1.0f;
			Scale[1] = (2.0f / TargetHeight) + 1.0f;
			Scale[2] = (0.5f - (Scale[0] * 0.5f));
			Scale[3] = (0.5f - (Scale[1] * 0.5f));
		}
		else
		{
			Scale[0] = 1.0f;
			Scale[1] = 1.0f;
			Scale[2] = 0.0f;
			Scale[3] = 0.0f;
		}

		float Params[8];

		Params[0] = PostParams.BloomBorderThreshold;
		Params[1] = PostParams.BloomBorderStrength / 3.0f;
		Params[2] = PostParams.BloomEmissiveStrength * 0.25f;
		Params[3] = PixelManager->GetTonemapExposure();
		Params[4] = PostParams.BloomBorderThreshold2;
		Params[5] = PostParams.BloomBorderStrength2 / 3.0f;
		Params[6] = PixelManager->GetTonemapBloomStrength();
		Params[7] = 1.0f / PixelManager->GetTonemapExposure();

		float Offsets[8];

		if (mm::OneOf(InPass, 0, 1))
		{
			float ColorTextureWidth = ColorTexture->GetWidth();
			float ColorTextureHeight = ColorTexture->GetHeight();
			float WidthOffset = 1.0f / ColorTextureWidth;
			float HeightOffset = 1.0f / ColorTextureHeight;

			Offsets[0] = -WidthOffset;
			Offsets[1] = -HeightOffset;
			Offsets[2] = -WidthOffset;
			Offsets[3] = HeightOffset;
			Offsets[4] = WidthOffset;
			Offsets[5] = -HeightOffset;
			Offsets[6] = WidthOffset;
			Offsets[7] = HeightOffset;
		}
		else
		{
			float TargetWidth = OutputTarget->GetWidth();
			float TargetHeight = OutputTarget->GetHeight();
			float WidthOffset = (1.0f / TargetWidth) / TargetWidth;
			float HeightOffset = (1.0f / TargetHeight) / TargetHeight;

			Offsets[0] = WidthOffset;
			Offsets[1] = HeightOffset;
			Offsets[2] = WidthOffset * 3.0f;
			Offsets[3] = HeightOffset;
			Offsets[4] = WidthOffset * 3.0f;
			Offsets[5] = HeightOffset * 3.0f;
			Offsets[6] = WidthOffset;
			Offsets[7] = HeightOffset * 3.0f;
		}

		UniformUtil.SetValueFloatArray("gScal", Scale);
		UniformUtil.SetValueFloatArray("ratio[0]", Params);
		UniformUtil.SetValueFloatArray("ofs[0]", Offsets);

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");
	uint32 ColorTexLocation = Program->GetTextureLocation("s1");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(InputTarget, InputTexLocation);
	APCache.SetTexture(ColorTexture, ColorTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(OutputTarget);
}

void ml::DrPixelPostObjBloom::RenderGaussianBlur()
{
	GRL_DRAW_SCOPE("Gaussian blur");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_blmBlur);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtility(Program, "U_POST");

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSamplingBorderBlack();

	ShaderDataManager.BindScreenQuadTex();

	float PassWidth = DownTarget->GetWidth() / DrawManager->GetView().RenderScale.X;
	float PassHeight = DownTarget->GetHeight() / DrawManager->GetView().RenderScale.Y;
	int32 KernelSide = PostParams.BloomBlurKernelSize / 2;

	for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
	{
		mm::Vec4 Offsets[5];

		grlib::State::SetColorTargetOnly(BlurTargets[i][0], true);

		if (i == 0)
		{
			APCache.SetTexture(DownTarget, InputTexLocation);
		}
		else
		{
			APCache.SetTexture(BlurTargets[i - 1][1], InputTexLocation);
		}

		MakeGaussKernelHor(Offsets, KernelSide, PassWidth * PostParams.BloomBlurOffset[i], PostParams.BloomBlurStrength[i], PostParams.BloomBlurDeviation[i]);

		if (UniformUtility.BeginUniformBlock())
		{
			UniformUtility.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
			UniformUtility.SetValueVec4Array("ofs[0]", Offsets);

			UniformUtility.EndUniformBlock();
		}

		ShaderDataManager.DrawScreenQuad();

		grlib::State::BarrierColorRead(BlurTargets[i][0]);
		grlib::State::SetColorTargetOnly(BlurTargets[i][1], true);

		APCache.SetTexture(BlurTargets[i][0], InputTexLocation);

		MakeGaussKernelVert(Offsets, KernelSide, PassHeight * PostParams.BloomBlurOffset[i], PostParams.BloomBlurStrength[i], PostParams.BloomBlurDeviation[i]);

		if (UniformUtility.BeginUniformBlock())
		{
			UniformUtility.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
			UniformUtility.SetValueVec4Array("ofs[0]", Offsets);

			UniformUtility.EndUniformBlock();
		}

		ShaderDataManager.DrawScreenQuad();

		grlib::State::BarrierColorRead(BlurTargets[i][1]);

		PassWidth *= 0.5f;
		PassHeight *= 0.5f;
	}
}

void ml::DrPixelPostObjBloom::RenderDebug()
{
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;

	switch (DrawManager->GetDebugRenderMode())
	{
		case ml::DrDebugRenderMode_BloomCollect:
			PixelManager->RenderDebug(DownTarget, 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_BloomBlurPass1:
			PixelManager->RenderDebug(BlurTargets[0][1], 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_BloomBlurPass2:
			PixelManager->RenderDebug(BlurTargets[1][1], 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_BloomBlurPass3:
			PixelManager->RenderDebug(BlurTargets[2][1], 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_BloomBlurPass4:
			PixelManager->RenderDebug(BlurTargets[3][1], 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_BloomBlurPass5:
			PixelManager->RenderDebug(BlurTargets[4][1], 0, 0, RenderWidth, RenderHeight);
			break;
	}
}

grlib::Texture* ml::DrPixelPostObjBloom::GetDownTexture()
{
	return DownTarget;
}
