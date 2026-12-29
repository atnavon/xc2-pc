#include "DrPixelPostObjTSSAO.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"
#include "WorkCpu.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjTSSAO::DrPixelPostObjTSSAO(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	NormalsQuarterTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	AOTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	BlurTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	SimilarityTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	ContinuityTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DilatedContinuityTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	UpscaleTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	AOTemporalTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	AOTemporalTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	SimilarityTemporalTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	SimilarityTemporalTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	Flags.Set(ml::DrPixelPostObjTSSAOFlag_ClearHistory);
}

ml::DrPixelPostObjTSSAO::~DrPixelPostObjTSSAO()
{
	mm::Delete(DrawManager->GetSysMem(), NormalsQuarterTarget);
	mm::Delete(DrawManager->GetSysMem(), AOTarget);
	mm::Delete(DrawManager->GetSysMem(), BlurTarget);
	mm::Delete(DrawManager->GetSysMem(), SimilarityTarget);
	mm::Delete(DrawManager->GetSysMem(), ContinuityTarget);
	mm::Delete(DrawManager->GetSysMem(), DilatedContinuityTarget);
	mm::Delete(DrawManager->GetSysMem(), UpscaleTarget);
	mm::Delete(DrawManager->GetSysMem(), AOTemporalTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), AOTemporalTarget_Dbl[1]);
	mm::Delete(DrawManager->GetSysMem(), SimilarityTemporalTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), SimilarityTemporalTarget_Dbl[1]);
}

void ml::DrPixelPostObjTSSAO::InitializeTargets(ml::DrViewResizeState InState)
{
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;
	uint16 HalfWidth = RenderWidth / 2;
	uint16 HalfHeight = RenderHeight / 2;
	uint16 QuarterWidth = RenderWidth / 4;
	uint16 QuarterHeight = RenderHeight / 4;

	if (InState == ml::DrViewResizeState_Both)
	{
		AOTemporalTarget_Dbl[0]->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		AOTemporalTarget_Dbl[0]->SetDebugName("TSSAO AO temporal");

		AOTemporalTarget_Dbl[1]->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		AOTemporalTarget_Dbl[1]->SetDebugName("TSSAO AO temporal");

		SimilarityTemporalTarget_Dbl[0]->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		SimilarityTemporalTarget_Dbl[0]->SetDebugName("TSSAO similarity temporal");

		SimilarityTemporalTarget_Dbl[1]->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		SimilarityTemporalTarget_Dbl[1]->SetDebugName("TSSAO similarity temporal");

		Flags.Set(ml::DrPixelPostObjTSSAOFlag_ClearHistory);
	}
	else
	{
		AOTemporalTarget_Dbl[ml::DrDblNow]->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		AOTemporalTarget_Dbl[ml::DrDblNow]->SetDebugName("TSSAO AO temporal");

		SimilarityTemporalTarget_Dbl[ml::DrDblNow]->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		SimilarityTemporalTarget_Dbl[ml::DrDblNow]->SetDebugName("TSSAO similarity temporal");
	}

	if (InState != ml::DrViewResizeState_Odd)
	{
		NormalsQuarterTarget->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_RGB10A2, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		NormalsQuarterTarget->SetDebugName("TSSAO normals quarter");

		ContinuityTarget->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		ContinuityTarget->SetDebugName("TSSA continuity");

		DilatedContinuityTarget->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		DilatedContinuityTarget->SetDebugName("TSSA continuity dilated");

		AOTarget->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		AOTarget->SetDebugName("TSSAO AO");

		BlurTarget->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		BlurTarget->SetDebugName("TSSAO Blur");

		SimilarityTarget->InitializeColorTarget(QuarterWidth, QuarterHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		SimilarityTarget->SetDebugName("TSSAO similarity");

		UpscaleTarget->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		UpscaleTarget->SetDebugName("TSSAO upscale");
	}
}

void ml::DrPixelPostObjTSSAO::Update()
{
	PostManager->SetRenderDownDepth();
}

void ml::DrPixelPostObjTSSAO::Render()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (not PostParams.bTSSAO)
	{
		return;
	}

	GRL_DRAW_SCOPE("TSSAO");

	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	if (PostParams.bTSSAONormalsQuarter)
	{
		RenderQuarterNormals();
	}

	RenderSSAO();

	if (PostParams.bTSSAOSelectiveFiltering)
	{
		RenderContinuityDilate();
	}

	RenderBlur(AOTarget, PostParams.TSSAOPreBlurStrength);
	RenderTemporal();

	if (DrawManager->GetDebugRenderMode() == ml::DrDebugRenderMode_TSSAOTemporal)
	{
		return;
	}

	RenderBlur(AOTemporalTarget_Dbl[ml::DrDblNow], PostParams.TSSAOPostBlurStrength);
	RenderUpscale();
}

void ml::DrPixelPostObjTSSAO::RenderQuarterNormals()
{
	GRL_DRAW_SCOPE("Quarter normals");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	if (PostParams.bUnbranchToDepth)
	{
		float ClearColor[] = { 0.5f, 0.5f, 0.0f, 1.0f };

		NormalsQuarterTarget->ClearColor(ClearColor);

		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
		grlib::State::SetTargets(NormalsQuarterTarget, PixelManager->GetUnbranchToDepthTarget(2), true);
	}
	else
	{
		grlib::State::SetColorTargetOnly(NormalsQuarterTarget, true);
	}

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tssao_out_normal);

	Shader.SetDeclarationByName("OUTPUT_CLASSIFICATION", PostParams.bTSSAOSelectiveFiltering ? 1 : 2);
	Shader.SetDeclarationByName("BRANCH_LESS", PostParams.bUnbranchToDepth ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		static float Offsets[] = { 0.0f, 100.0f, -100.0f };

		uint16 TargetWidth = NormalsQuarterTarget->GetWidth();
		uint16 TargetHeight = NormalsQuarterTarget->GetHeight();
		float TanHalfFov = mm::Math::Tan(ViewManager.GetFov() * 0.5f);
		float Aspect = ViewManager.GetAspect();
		float Near = ViewManager.GetNear();
		float Radius = PostParams.TSSAORadius * ((TargetHeight * Near) / (Near * TanHalfFov));
		float Offset = Offsets[ml::WorkCpu::GetFrameCount() % 3];

		UniformUtil.SetValueVec4("gParam", Radius, mm::Math::Sqr(PostParams.TSSAORadius), Offset, Offset);
		UniformUtil.SetValueVec4("gParam2", PostParams.TSSAOIntensityPow * 100.0f, PostParams.TSSAOContinuityThreshold, mm::Math::Min(mm::Math::Sqr(1.0f - PostParams.TSSAOWeakenRatio), 1.0f), 0.0f);
		UniformUtil.SetValueVec4("gCoordToUV", 1.0f / TargetWidth, 1.0f / TargetHeight, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gCoordToScreenPos", 2.0f / TargetWidth, 2.0f / TargetHeight, -1.0f, -1.0f);
		UniformUtil.SetValueVec4("gScreenToViewPos", TanHalfFov * Aspect, TanHalfFov, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 DepthTexLocation = Program->GetTextureLocation("gTDepth");

	APCache.BeginTextureSamplingBorderDepthMax();
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DepthTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(NormalsQuarterTarget);
}

void ml::DrPixelPostObjTSSAO::RenderSSAO()
{
	GRL_DRAW_SCOPE("SSAO");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	grlib::ColorTarget* ColorTargets[3];
	uint32 ColorTargetCount = 0;

	ColorTargets[ColorTargetCount++] = AOTarget;
	ColorTargets[ColorTargetCount++] = SimilarityTarget;

	if (PostParams.bTSSAOSelectiveFiltering)
	{
		ColorTargets[ColorTargetCount++] = ContinuityTarget;
	}

	if (PostParams.bUnbranchToDepth)
	{
		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
		grlib::State::SetTargets(ColorTargets, ColorTargetCount, PixelManager->GetUnbranchToDepthTarget(2), true);
	}
	else
	{
		grlib::State::SetTargets(ColorTargets, ColorTargetCount, nullptr, true);
	}

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tssao_ssao);

	Shader.SetDeclarationByName("OUTPUT_CLASSIFICATION", PostParams.bTSSAOSelectiveFiltering ? 1 : 2);
	Shader.SetDeclarationByName("USE_QUATER_NORMAL", PostParams.bTSSAONormalsQuarter ? 1 : 2);
	Shader.SetDeclarationByName("BRANCH_LESS", PostParams.bUnbranchToDepth ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		static float Offsets[] = { 0.0f, 100.0f, -100.0f };

		uint16 TargetWidth = AOTarget->GetWidth();
		uint16 TargetHeight = AOTarget->GetHeight();
		float TanHalfFov = mm::Math::Tan(ViewManager.GetFov() * 0.5f);
		float Aspect = ViewManager.GetAspect();
		float Near = ViewManager.GetNear();
		float Radius = PostParams.TSSAORadius * ((TargetHeight * Near) / (Near * TanHalfFov));
		float Offset = Offsets[ml::WorkCpu::GetFrameCount() % 3];
		float RotationJitter = ViewManager.GetTemporalJitterOffset(ml::WorkCpu::GetFrameCount() % 8).Y * MM_PI * 2.0f;

		UniformUtil.SetValueVec4("gParam", Radius, mm::Math::Sqr(PostParams.TSSAORadius), Offset, Offset);
		UniformUtil.SetValueVec4("gParam2", PostParams.TSSAOIntensityPow * 100.0f, PostParams.TSSAOContinuityThreshold, mm::Math::Min(mm::Math::Sqr(1.0f - PostParams.TSSAOWeakenRatio), 1.0f), RotationJitter);
		UniformUtil.SetValueVec4("gCoordToUV", 1.0f / TargetWidth, 1.0f / TargetHeight, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gCoordToScreenPos", 2.0f / TargetWidth, 2.0f / TargetHeight, -1.0f, -1.0f);
		UniformUtil.SetValueVec4("gScreenToViewPos", TanHalfFov * Aspect, TanHalfFov, 0.0f, 0.0f);
		UniformUtil.SetValueMat44("gDither", ViewManager.GetTSSAODitherMatrix());

#ifdef SWITCH2_EDITION
		UniformUtil.SetValueVec4("gCoordToDepthUV", PostManager->GetDepthSimilarityTarget()->GetWidth(), PostManager->GetDepthSimilarityTarget()->GetHeight(), 0.0f, 0.0f);
#endif

		UniformUtil.EndUniformBlock();
	}

	uint32 DepthTexLocation = Program->GetTextureLocation("gTDepth");
	uint32 NormalsTexLocation = Program->GetTextureLocation("gTNom");
	uint32 StencilTexLocation = Program->GetTextureLocation("gTStencil");
	uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");
	uint32 PrevSimilarityTexLocation = Program->GetTextureLocation("gTPrevSimilarity");

	APCache.BeginTextureSamplingBorderDepthMin();
	APCache.SetTexture(PostManager->GetDepthSimilarityTarget(), DepthTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetDepthStencilTarget()->GetStencilViewTexture(), StencilTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);
	APCache.SetTexture(NormalsQuarterTarget, NormalsTexLocation);

	APCache.BeginTextureSamplingBorderWhite();
	APCache.SetTexture(SimilarityTemporalTarget_Dbl[ml::DrDblNext], PrevSimilarityTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(ColorTargets, ColorTargetCount);
}

void ml::DrPixelPostObjTSSAO::RenderContinuityDilate()
{
	GRL_DRAW_SCOPE("SSAO continuity dilate");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.bUnbranchToDepth)
	{
		DilatedContinuityTarget->ClearColor(mm::Col4::Transparent.V);

		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
		grlib::State::SetTargets(DilatedContinuityTarget, PixelManager->GetUnbranchToDepthTarget(2), true);
	}
	else
	{
		grlib::State::SetTargets(DilatedContinuityTarget, nullptr, true);
	}

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tssao_dilate_continuity_mask);

	Shader.SetDeclarationByName("BRANCH_LESS", PostParams.bUnbranchToDepth ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 InputWidth = ContinuityTarget->GetWidth();
		uint16 InputHeight = ContinuityTarget->GetHeight();

		UniformUtil.SetValueVec4("gCoordToUV", 1.0f / InputWidth, 1.0f / InputHeight, 0.5f / InputWidth, 0.5f / InputHeight);

		UniformUtil.EndUniformBlock();
	}

	uint32 ContinuityTexLocation = Program->GetTextureLocation("gTSource");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(ContinuityTarget, ContinuityTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(DilatedContinuityTarget);
}

void ml::DrPixelPostObjTSSAO::RenderBlur(grlib::ColorTarget* InColorTarget, float InStrength)
{
	GRL_DRAW_SCOPE("Blur");

	RenderBlur(1, InStrength, InColorTarget, BlurTarget, false);
	RenderBlur(2, InStrength, BlurTarget, InColorTarget, false);
}

void ml::DrPixelPostObjTSSAO::RenderBlur(uint32 InAxis, float InStrength, grlib::ColorTarget* InInputTarget, grlib::ColorTarget* InOutputTarget, bool bInBranchless)
{
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	if (bInBranchless)
	{
		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
		grlib::State::SetTargets(InOutputTarget, PixelManager->GetUnbranchToDepthTarget(2), true);
	}
	else
	{
		grlib::State::SetColorTargetOnly(InOutputTarget, true);
	}

	grlib::Texture* DepthTexture = PostManager->GetDownLinearDepthTarget();

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tssao_blur);

	Shader.SetDeclarationByName("BRANCH_LESS", bInBranchless ? 1 : 2);
	Shader.SetDeclarationByName("TAP_AXIS", InAxis);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 TargetWidth = InOutputTarget->GetWidth();
		uint16 TargetHeight = InOutputTarget->GetHeight();
		uint16 DepthWidth = DepthTexture->GetWidth();
		uint16 DepthHeight = DepthTexture->GetHeight();

		UniformUtil.SetValueVec4("gParam", InStrength, 0.0f, mm::ThreadRand::IntExc(TargetWidth), mm::ThreadRand::IntExc(TargetHeight));
		UniformUtil.SetValueVec4("gCoordToGBUV", 1.0f / TargetWidth, 1.0f / TargetHeight, 0.5f / TargetWidth, 0.5f / TargetHeight);
		UniformUtil.SetValueVec4("gCoordToUV", 1.0f / TargetWidth, 1.0f / TargetHeight, -0.5f / DepthWidth, -0.5f / DepthHeight);

		UniformUtil.EndUniformBlock();
	}

	uint32 SourceTexLocation = Program->GetTextureLocation("gTSource");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDepth");
	uint32 SimilarityTexLocation = Program->GetTextureLocation("gTSimilarity");
	uint32 PrevSimilarityTexLocation = Program->GetTextureLocation("gTPrevSimilarity");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(InInputTarget, SourceTexLocation);
	APCache.SetTexture(DepthTexture, DepthTexLocation);

	APCache.BeginTextureSamplingBorderWhite();
	APCache.SetTexture(SimilarityTarget, SimilarityTexLocation);
	APCache.SetTexture(SimilarityTemporalTarget_Dbl[ml::DrDblNext], PrevSimilarityTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(InOutputTarget);
}

void ml::DrPixelPostObjTSSAO::RenderTemporal()
{
	GRL_DRAW_SCOPE("Temporal");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	grlib::ColorTarget* DepthSimilarityTarget = PostManager->GetDepthSimilarityTarget();
	grlib::ColorTarget* ColorTargets[] =
	{
		AOTemporalTarget_Dbl[ml::DrDblNow],
		SimilarityTemporalTarget_Dbl[ml::DrDblNow],
	};

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), nullptr, true);

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tssao_tmss);

	bool bClear = Flags.Test(ml::DrPixelPostObjTSSAOFlag_ClearHistory) or ViewManager.IsCameraPosResetLarge() or ViewManager.IsSceneAutoReset();

	Flags.Clear(ml::DrPixelPostObjTSSAOFlag_ClearHistory);

	Shader.SetDeclarationByName("EXEC_CLEAR", bClear ? 1 : 2);
	Shader.SetDeclarationByName("SELECTIVE_FILTERING", PostParams.bTSSAOSelectiveFiltering ? 1 : 2);
	Shader.SetDeclarationByName("DEB_OUTPUT", 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 TargetWidth = AOTemporalTarget_Dbl[ml::DrDblNow]->GetWidth();
		uint16 TargetHeight = AOTemporalTarget_Dbl[ml::DrDblNow]->GetHeight();
		float TanHalfFov = mm::Math::Tan(ViewManager.GetFov() * 0.5f);
		float Aspect = ViewManager.GetAspect();

		UniformUtil.SetValueVec4("gFragCoordToUV", 1.0f / TargetWidth, 1.0f / TargetHeight, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gUVToScreen", 2.0f, -2.0f, -1.0f, 1.0f);
		UniformUtil.SetValueVec4("gScreenToUV", 0.5f, -0.5f, 0.5f, 0.5f);
		UniformUtil.SetValueVec4("gScreenToViewPos", TanHalfFov * Aspect, TanHalfFov, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gScreenToGBUV", 0.5f, -0.5f, 0.5f, 0.5f);
		UniformUtil.SetValueMat44("gInvView", ViewManager.GetInvViewMatrix());
		UniformUtil.SetValueMat44("gPrevView", ViewManager.GetPrevViewMatrix());
		UniformUtil.SetValueMat44("gProj", ViewManager.GetProjMatrix(true));
		UniformUtil.SetValueVec4("gParam", DepthSimilarityTarget->GetWidth(), DepthSimilarityTarget->GetHeight(), 0.0f, 0.0f);
		UniformUtil.SetValueMat44("gProjInv", ViewManager.GetInvProjMatrix(true));
		UniformUtil.SetValueMat44("gToPrevScreen", ViewManager.GetViewToPrevProjMatrix(true));

		UniformUtil.EndUniformBlock();
	}

	uint32 AOTexLocation = Program->GetTextureLocation("gTAO");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDepth");
	uint32 PrevAOTexLocation = Program->GetTextureLocation("gTPrevAO");
	uint32 PrevDepthTexLocation = Program->GetTextureLocation("gTPrevDepth");
	uint32 VelocityTexLocation = Program->GetTextureLocation("gTVelocity");
	uint32 SimilarityTexLocation = Program->GetTextureLocation("gTSimilarity");
	uint32 PrevSimilarityTexLocation = Program->GetTextureLocation("gTPrevSimilarity");
	uint32 ContinuityTexLocation = Program->GetTextureLocation("gTContinuityMask");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(true), PrevDepthTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Velocity), VelocityTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(AOTarget, AOTexLocation);
	APCache.SetTexture(AOTemporalTarget_Dbl[ml::DrDblNext], PrevAOTexLocation);

	if (PostParams.bTSSAOSelectiveFiltering)
	{
		APCache.SetTexture(DilatedContinuityTarget, ContinuityTexLocation);
	}

	APCache.BeginTextureSamplingBorderDepthMin();
	APCache.SetTexture(DepthSimilarityTarget, DepthTexLocation);

	APCache.BeginTextureSamplingBorderWhite();
	APCache.SetTexture(SimilarityTarget, SimilarityTexLocation);
	APCache.SetTexture(SimilarityTemporalTarget_Dbl[ml::DrDblNext], PrevSimilarityTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(AOTemporalTarget_Dbl[ml::DrDblNow]);
}

void ml::DrPixelPostObjTSSAO::RenderUpscale()
{
	GRL_DRAW_SCOPE("Upscale");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	grlib::ColorTarget* AOTarget = AOTemporalTarget_Dbl[ml::DrDblNow];

	grlib::State::SetColorTargetOnly(UpscaleTarget, true);

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tssao_upscale_middle);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 InputWidth = AOTarget->GetWidth();
		uint16 InputHeight = AOTarget->GetHeight();
		uint16 TargetWidth = UpscaleTarget->GetWidth();
		uint16 TargetHeight = UpscaleTarget->GetHeight();
		float UpscaleFactor = mm::Math::FDiv(InputWidth, TargetWidth);

		UniformUtil.SetValueVec4("gSampleOffset", 1.5f / TargetWidth, 1.5f / TargetHeight, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gParam", PostParams.TSSAOIntensityMul, UpscaleFactor, mm::Math::Sat(1.0f - PostParams.TSSAOWeakenRatio), PostParams.TSSAOOutputStrength);
		UniformUtil.SetValueVec4("gFragCoordToGBUV", 1.0f / InputWidth, 1.0f / InputHeight, 0.5f / InputWidth, 0.5f / InputHeight);

		UniformUtil.EndUniformBlock();
	}

	uint32 AOTexLocation = Program->GetTextureLocation("gTAO");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDepth");
	uint32 PrevDepthTexLocation = Program->GetTextureLocation("gTHalfDepth");

	APCache.BeginTextureSamplingBorderDepthMax();
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DepthTexLocation);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(true), PrevDepthTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(AOTarget, AOTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(UpscaleTarget);
}

void ml::DrPixelPostObjTSSAO::RenderDebug()
{
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;

	switch (DrawManager->GetDebugRenderMode())
	{
		case ml::DrDebugRenderMode_TSSAOSource:
			PixelManager->RenderDebug(AOTarget, 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_TSSAOTemporal:
			PixelManager->RenderDebug(AOTemporalTarget_Dbl[ml::DrDblNow], 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_TSSAOBlur:
			PixelManager->RenderDebug(BlurTarget, 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_TSSAOUpscale:
			PixelManager->RenderDebug(UpscaleTarget, 0, 0, RenderWidth, RenderHeight);
			break;
	}
}

grlib::Texture* ml::DrPixelPostObjTSSAO::GetAOTexture()
{
	return UpscaleTarget;
}
