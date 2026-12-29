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

#ifdef SWITCH2_EDITION
static constexpr float SAMPLE_WEIGHT = 1.0f;
#else
static constexpr float SAMPLE_WEIGHT = 0.25f;
#endif

ml::DrPixelPostObjBloom::DrPixelPostObjBloom(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	DownTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DownIntermediateTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	for (uint32 i = 0; i < EXTRACT_PASS_COUNT; ++i)
	{
		ExtractTargets[i] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	}

	for (uint32 i = 0; i < DOWN_SOURCE_MAX; ++i)
	{
		DownSourceTargets[i] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	}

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

	for (uint32 i = 0; i < EXTRACT_PASS_COUNT; ++i)
	{
		mm::Delete(DrawManager->GetSysMem(), ExtractTargets[i]);
	}

	for (uint32 i = 0; i < DOWN_SOURCE_MAX; ++i)
	{
		mm::Delete(DrawManager->GetSysMem(), DownSourceTargets[i]);
	}

	for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
	{
		mm::Delete(DrawManager->GetSysMem(), BlurTargets[i][0]);
		mm::Delete(DrawManager->GetSysMem(), BlurTargets[i][1]);
	}
}

void ml::DrPixelPostObjBloom::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrRenderView& View = DrawManager->GetView();
	mm::Vec2ui16 ReferenceSize = GetReferenceSize();

	SizeScale = 1 << (2 - DrawManager->GetPostParams().BloomScaleLevel);

	uint16 BaseWidth = mm::Math::AlignUp<uint16>(ReferenceSize.X / 4, 2);
	uint16 BaseHeight = mm::Math::AlignUp<uint16>(ReferenceSize.Y / 4, 2);
	uint32 ExtractScale = SizeScale > 1 ? 4 : 2;
	uint16 ExtractWidth = BaseWidth * ExtractScale;
	uint16 ExtractHeight = BaseHeight * ExtractScale;
	uint32 IntermediateScale = mm::Math::Min(SizeScale * 2, 4);

	if (InState != ml::DrViewResizeState_Odd)
	{
		DownTarget->InitializeColorTarget(BaseWidth * SizeScale, BaseHeight * SizeScale, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownTarget->SetDebugName("Bloom down");

		DownIntermediateTarget->InitializeColorTarget(BaseWidth * IntermediateScale, BaseHeight * IntermediateScale, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownIntermediateTarget->SetDebugName("Bloom down intermediate");

		uint16 SourceWidth = View.RenderWidth;
		uint16 SourceHeight = View.RenderHeight;
		uint16 SourceMaxHeight = ExtractHeight * (SizeScale > 2 ? 3 : 2);

		DownSourceCount = 0;

		while (SourceHeight >= SourceMaxHeight and DownSourceCount < DOWN_SOURCE_MAX)
		{
			SourceWidth = (SourceWidth + 1) / 2;
			SourceHeight = (SourceHeight + 1) / 2;

			DownSourceTargets[DownSourceCount]->InitializeColorTarget(SourceWidth, SourceHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
			DownSourceTargets[DownSourceCount]->SetDebugName(mm::Str32::Format("Bloom down source %d", DownSourceCount));

			DownSourceCount++;
		}

		ExtractTargets[0]->InitializeColorTarget(ExtractWidth, SourceHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		ExtractTargets[0]->SetDebugName("Bloom extract hor");
		ExtractTargets[1]->InitializeColorTarget(ExtractWidth, ExtractHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		ExtractTargets[1]->SetDebugName("Bloom extract vert");

		uint16 BlurPassWidth = BaseWidth;
		uint16 BlurPassHeight = BaseHeight;

		for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
		{
			BlurTargets[i][0]->InitializeColorTarget(BlurPassWidth * SizeScale, BlurPassHeight * SizeScale, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
			BlurTargets[i][0]->SetDebugName(mm::Str32::Format("Bloom gauss hor %d", i));
			BlurTargets[i][1]->InitializeColorTarget(BlurPassWidth * SizeScale, BlurPassHeight * SizeScale, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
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

	if (not PostParams.bTMAA)
	{
		RenderSource();
	}

	RenderDownscaleSource();
	RenderDownscaleBlur();
	RenderDownscale();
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
				Ratios[i * 4 + 2] = 0.25f * SizeScale / BlurTargets[i][1]->GetWidth();
				Ratios[i * 4 + 3] = 0.25f * SizeScale / BlurTargets[i][1]->GetHeight();
			}
		}
		else
		{
			for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
			{
				Ratios[i * 4 + 0] = PostParams.BloomWeight[i] / TotalWeight;
				Ratios[i * 4 + 1] = PostParams.BloomSaturation[i];
				Ratios[i * 4 + 2] = 0.25f * SizeScale / BlurTargets[i][1]->GetWidth();
				Ratios[i * 4 + 3] = 0.25f * SizeScale / BlurTargets[i][1]->GetHeight();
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
		UniformUtil.SetValueVec4("gParm", 0.0f, 0.0f, 0.5f * SizeScale / DownTarget->GetWidth(), 0.5f * SizeScale / DownTarget->GetHeight());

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

void ml::DrPixelPostObjBloom::RenderSource()
{
	GRL_DRAW_SCOPE("Source");

	grlib::ColorTarget* BloomTarget = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Bloom);
	grlib::ColorTarget* ColorTarget = PixelManager->GetActiveColorBufferTarget();

	grlib::State::BarrierColorRead(BloomTarget);
	grlib::State::BarrierColorRead(ColorTarget);
	grlib::State::SetColorTargetOnly(PostManager->GetTMAA().GetBloomColorTarget(), true);

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_toneBlm);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		constexpr float ColorScale = 0.00001f;

		float ExposureScale = PixelManager->GetTonemapExposure() / ColorScale;
		float Params[8] = {};
		float Offsets[8] = {};

		Params[0] = PostParams.BloomBorderThreshold / ExposureScale;
		Params[1] = (PostParams.BloomBorderStrength / 3.0f) * ExposureScale;
		Params[2] = SAMPLE_WEIGHT;
		Params[3] = ColorScale;
		Params[7] = 1.0f / (ColorScale * PostParams.BloomEmissiveStrength);

		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueFloatArray("ratio[0]", Params);
		UniformUtil.SetValueFloatArray("ofs[0]", Offsets);

		UniformUtil.EndUniformBlock();
	}

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(BloomTarget, Program->GetTextureLocation("s0"));
	APCache.SetTexture(ColorTarget, Program->GetTextureLocation("s1"));

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();
}

void ml::DrPixelPostObjBloom::RenderDownscaleSource()
{
	GRL_DRAW_SCOPE("Downscale source");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_blmDown2Pass);
	grlib::ColorTarget* InputTarget = PostManager->GetTMAA().GetBloomColorTarget();

	for (uint32 i = 0; i < DownSourceCount; ++i)
	{
		grlib::State::BarrierColorRead(InputTarget);
		grlib::State::SetColorTargetOnly(DownSourceTargets[i], true);

		Shader.SetDeclarationByName("DECL_PASS", 1);
		Shader.BindShader(0);

		grlib::ShaderProgram* Program = Shader.GetActiveProgram();
		grlib::UniformUtility UniformUtil(Program, "U_POST");

		if (UniformUtil.BeginUniformBlock())
		{
			float Params[8] = { 0.0f, 0.0f, SAMPLE_WEIGHT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

			UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
			UniformUtil.SetValueFloatArray("ratio[0]", Params);

			UniformUtil.EndUniformBlock();
		}

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
		APCache.SetTexture(InputTarget, Program->GetTextureLocation("s0"));

		ShaderDataManager.BindScreenQuadTex();
		ShaderDataManager.DrawScreenQuad();

		InputTarget = DownSourceTargets[i];
	}
}

void ml::DrPixelPostObjBloom::RenderDownscale()
{
	GRL_DRAW_SCOPE("Downscale");

	grlib::State::SetColorTargetOnly(DownTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_blmDown2Pass);

	Shader.SetDeclarationByName("DECL_PASS", 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Params[8] = { 0.0f, 0.0f, 0.0f, PixelManager->GetTonemapExposure(), 0.0f, 0.0f, 0.0f, 0.0f };

		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueFloatArray("ratio[0]", Params);

		UniformUtil.EndUniformBlock();
	}

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(ExtractTargets[1], Program->GetTextureLocation("s0"));

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(DownTarget);
}

void ml::DrPixelPostObjBloom::RenderDownscaleBlur()
{
	GRL_DRAW_SCOPE("Downscale blur");

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	grlib::ColorTarget* InputTarget = DownSourceCount > 0 ? DownSourceTargets[DownSourceCount - 1] : PostManager->GetTMAA().GetBloomColorTarget();

	grlib::State::BarrierColorRead(InputTarget);

	DrawManager->GetAPCache().BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);

	float PassWidth = mm::Math::FDiv(DownTarget->GetWidth() * 2, SizeScale);
	float PassHeight = mm::Math::FDiv(DownTarget->GetHeight() * 2, SizeScale);
	mm::Vec4 Offsets[5];

	MakeGaussKernelHor(Offsets, 2, PassWidth, 1.0f, 1.0f);
	RenderBlur(InputTarget, ExtractTargets[0], Offsets, true, mm::Vec4(mm::Math::Max(InputTarget->GetWidth(), ExtractTargets[0]->GetWidth()), 1.0f, 1.0f / DownTarget->GetWidth(), 0.0f));

	MakeGaussKernelVert(Offsets, 2, PassHeight, PostParams.BloomEmissiveStrength, 1.0f);
	RenderBlur(ExtractTargets[0], ExtractTargets[1], Offsets, true, mm::Vec4(1.0f, mm::Math::Max(ExtractTargets[0]->GetHeight(), ExtractTargets[1]->GetHeight()), 0.0f, 1.0f / DownTarget->GetHeight()));
}

void ml::DrPixelPostObjBloom::RenderGaussianBlur()
{
	GRL_DRAW_SCOPE("Gaussian blur");

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	DrawManager->GetAPCache().BeginTextureSamplingBorderBlack();

	float PassWidth = mm::Math::FDiv(DownTarget->GetWidth(), SizeScale);
	float PassHeight = mm::Math::FDiv(DownTarget->GetHeight(), SizeScale);
	int32 KernelSide = PostParams.BloomBlurKernelSize / 2;

	for (uint32 i = 0; i < BLUR_PASS_COUNT; ++i)
	{
		mm::Vec4 Offsets[5];

		MakeGaussKernelHor(Offsets, KernelSide, PassWidth * PostParams.BloomBlurOffset[i], PostParams.BloomBlurStrength[i], PostParams.BloomBlurDeviation[i]);
		RenderBlur(i == 0 ? DownTarget : BlurTargets[i - 1][1], BlurTargets[i][0], Offsets, SizeScale > 1, mm::Vec4(BlurTargets[i][0]->GetWidth(), 1.0f, 0.0f, 0.0f));

		MakeGaussKernelVert(Offsets, KernelSide, PassHeight * PostParams.BloomBlurOffset[i], PostParams.BloomBlurStrength[i], PostParams.BloomBlurDeviation[i]);
		RenderBlur(BlurTargets[i][0], BlurTargets[i][1], Offsets, SizeScale > 1, mm::Vec4(1.0f, BlurTargets[i][1]->GetHeight(), 0.0f, 0.0f));

		PassWidth *= 0.5f;
		PassHeight *= 0.5f;
	}
}

void ml::DrPixelPostObjBloom::RenderBlur(grlib::ColorTarget* InInputTarget, grlib::ColorTarget* InOutputTarget, mm::Vec4(&InOffsets)[5], bool bInWide, const mm::Vec4& InSize)
{
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(bInWide ? ml::DrShdDataPostType_blmBlurWide : ml::DrShdDataPostType_blmBlur);

	grlib::State::SetColorTargetOnly(InOutputTarget, true);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		if (bInWide)
		{
			UniformUtil.SetValueVec4("gSize", InSize);
		}
		else
		{
			UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
		}

		UniformUtil.SetValueVec4Array("ofs[0]", InOffsets);

		UniformUtil.EndUniformBlock();
	}

	DrawManager->GetAPCache().SetTexture(InInputTarget, Program->GetTextureLocation("s0"));

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(InOutputTarget);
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
