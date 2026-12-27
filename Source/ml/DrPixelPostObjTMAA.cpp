#include "DrPixelPostObjTMAA.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjBloom.h"
#include "DrPixelPostObjSuperResolution.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjTMAA::DrPixelPostObjTMAA(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	HDRColorTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	HDRColorTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	BloomColorTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	BloomColorTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	Flags.Set(ml::DrPixelPostObjTMAAFlag_ClearHistory);
}

ml::DrPixelPostObjTMAA::~DrPixelPostObjTMAA()
{
	mm::Delete(DrawManager->GetSysMem(), HDRColorTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), HDRColorTarget_Dbl[1]);
	mm::Delete(DrawManager->GetSysMem(), BloomColorTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), BloomColorTarget_Dbl[1]);
}

void ml::DrPixelPostObjTMAA::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrRenderView& RenderView = DrawManager->GetView();

	if (InState == ml::DrViewResizeState_Both)
	{
		HDRColorTarget_Dbl[0]->InitializeColorTarget(RenderView.RenderWidth, RenderView.RenderHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		HDRColorTarget_Dbl[1]->InitializeColorTarget(RenderView.RenderWidth, RenderView.RenderHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		HDRColorTarget_Dbl[0]->SetDebugName("TMAA HDR");
		HDRColorTarget_Dbl[1]->SetDebugName("TMAA HDR");

		BloomColorTarget_Dbl[0]->InitializeColorTarget(RenderView.RenderWidth, RenderView.RenderHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		BloomColorTarget_Dbl[1]->InitializeColorTarget(RenderView.RenderWidth, RenderView.RenderHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		BloomColorTarget_Dbl[0]->SetDebugName("TMAA bloom");
		BloomColorTarget_Dbl[1]->SetDebugName("TMAA bloom");

		Flags.Set(ml::DrPixelPostObjTMAAFlag_ClearHistory);
	}
	else
	{
		HDRColorTarget_Dbl[ml::DrDblNow]->InitializeColorTarget(RenderView.RenderWidth, RenderView.RenderHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		HDRColorTarget_Dbl[ml::DrDblNow]->SetDebugName("TMAA HDR");

		BloomColorTarget_Dbl[ml::DrDblNow]->InitializeColorTarget(RenderView.RenderWidth, RenderView.RenderHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		BloomColorTarget_Dbl[ml::DrDblNow]->SetDebugName("TMAA bloom");
	}
}

void ml::DrPixelPostObjTMAA::Render()
{
	ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (not PostParams.bTMAA)
	{
		PixelManager->GetColorTarget(ml::DrPixelColorTargetType_VelocityWeight)->ClearColor(mm::Col4::Transparent.V);

		return;
	}

	if (Flags.Test(ml::DrPixelPostObjTMAAFlag_ClearTargets))
	{
		HDRColorTarget_Dbl[0]->ClearColor(mm::Col4::Black.V);
		HDRColorTarget_Dbl[1]->ClearColor(mm::Col4::Black.V);
		BloomColorTarget_Dbl[0]->ClearColor(mm::Col4::Black.V);
		BloomColorTarget_Dbl[1]->ClearColor(mm::Col4::Black.V);

		Flags.Clear(ml::DrPixelPostObjTMAAFlag_ClearTargets);
	}

	if (PostParams.bTMAAReset)
	{
		Flags.Set(ml::DrPixelPostObjTMAAFlag_ClearHistory);

		PostParams.bTMAAReset = false;
	}

	if (Flags.Test(ml::DrPixelPostObjTMAAFlag_ClearHistory))
	{
		Flags.Clear(ml::DrPixelPostObjTMAAFlag_History);
	}
	else
	{
		Flags.Set(ml::DrPixelPostObjTMAAFlag_History);
	}

	RenderResolve();
}

void ml::DrPixelPostObjTMAA::RenderResolve()
{
	GRL_DRAW_SCOPE("TMAA resolve");

	grlib::State::BarrierColorRead(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_HDR));
	grlib::State::BarrierColorRead(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Bloom));
	grlib::State::BarrierDepthStencilRead(PixelManager->GetDepthStencilTarget());

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	grlib::ColorTarget* ColorTargets[5];
	uint32 ColorTargetCount = 0;

	ColorTargets[ColorTargetCount++] = HDRColorTarget_Dbl[ml::DrDblNow];
	ColorTargets[ColorTargetCount++] = BloomColorTarget_Dbl[ml::DrDblNow];
	ColorTargets[ColorTargetCount++] = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_PackedDepth_Temporal);
	ColorTargets[ColorTargetCount++] = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_VelocityWeight);
	ColorTargets[ColorTargetCount++] = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_LightAccum);

	grlib::State::SetTargets(ColorTargets, ColorTargetCount, nullptr, true);
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tmaa);

	bool bClear = Flags.Test(ml::DrPixelPostObjTMAAFlag_ClearHistory);

	Flags.Clear(ml::DrPixelPostObjTMAAFlag_ClearHistory);

	Shader.SetDeclarationByName("EXEC_CLEAR", bClear ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility VertexUniformUtil(Program, "U_VS");

	if (VertexUniformUtil.BeginUniformBlock())
	{
		VertexUniformUtil.SetValueVec4("val", 1.0f, 1.0f, 0.0f, 0.0f);
		VertexUniformUtil.SetValueMat44("gProjInv", ViewManager.GetInvProjMatrix(true));
		VertexUniformUtil.EndUniformBlock();
	}

	grlib::UniformUtility PixelUniformUtil(Program, "U_PS");

	if (PixelUniformUtil.BeginUniformBlock())
	{
		uint16 TargetWidth = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_HDR)->GetWidth();
		uint16 TargetHeight = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_HDR)->GetHeight();
		mm::Vec2 HalfPixelJitter = ViewManager.GetHalfPixelJitter();
		mm::Vec2 PrevHalfPixelJitter = ViewManager.GetPrevHalfPixelJitter();
		float Near = ViewManager.GetNear();
		float Far = ViewManager.GetFar();
		float CenterWeight = mm::Math::Clamp(PostParams.TMAACenterWeight, 0.2f, 1.0f);

		float Params[8];

		Params[0] = 0.0f;
		Params[1] = mm::Math::Sqr(PostParams.TMAAVelocityThreshold * (DrawManager->GetView().RenderHeight / 720.0f));
		Params[2] = PostParams.bTonemap ? PixelManager->GetTonemapExposure() : 1.0f;
		Params[3] = 0.0f;
		Params[4] = (1.0f - CenterWeight) * 0.25f;
		Params[5] = CenterWeight;
		Params[6] = 0.0f;
		Params[7] = 0.0f;

		float Exposure = PixelManager->GetTonemapExposure();

		PixelUniformUtil.SetValueFloatArray("gParam[0]", Params);
		PixelUniformUtil.SetValueVec4("gInputSize", TargetWidth, TargetHeight, 1.0f / TargetWidth, 1.0f / TargetHeight);
		PixelUniformUtil.SetValueVec4("gOutputSize", TargetWidth, TargetHeight, 1.0f / TargetWidth, 1.0f / TargetHeight);
		PixelUniformUtil.SetValueVec4("gJitter", HalfPixelJitter.X, HalfPixelJitter.Y, PrevHalfPixelJitter.X, PrevHalfPixelJitter.Y);
		PixelUniformUtil.SetValueVec4("gBlmParm", Exposure, PostParams.BloomBorderThreshold, PostParams.BloomBorderStrength * 0.33333, (1.0f / Exposure) * (1.0f / PostParams.BloomEmissiveStrength));
		PixelUniformUtil.SetValueVec4("gToViewZ", Far - Near, Far * Near, Far, 0.0f);
		PixelUniformUtil.SetValueVec4("gToDepth", -(Far + Near) / (Far - Near), (Far * (Near * -2.0f)) / (Far - Near), 0.0f, 0.0f);
		PixelUniformUtil.EndUniformBlock();
	}

	uint32 HDRTexLocation = Program->GetTextureLocation("gTCurHDRCalc");
	uint32 PrevHDRTexLocation = Program->GetTextureLocation("gTPrevHDRCalc");
	uint32 BloomTexLocation = Program->GetTextureLocation("gTCurBloom");
	uint32 PrevBloomTexLocation = Program->GetTextureLocation("gTPrevBloom");
	uint32 VelocityTexLocation = Program->GetTextureLocation("gTVelocity");
	uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTCurDepth");
	uint32 PrevDepthTexLocation = Program->GetTextureLocation("gTPrevDepth");
	uint32 ResponsiveMaskTexLocation = Program->GetTextureLocation("gTResponsiveMask");
	uint32 VelocityWeightTexLocation = Program->GetTextureLocation("gTVelocityLen");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_HDR), HDRTexLocation);
	APCache.SetTexture(HDRColorTarget_Dbl[ml::DrDblNext], PrevHDRTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Bloom), BloomTexLocation);
	APCache.SetTexture(BloomColorTarget_Dbl[ml::DrDblNext], PrevBloomTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Velocity), VelocityTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_VelocityWeight, true), VelocityWeightTexLocation);
	APCache.SetTexture(PixelManager->GetDepthStencilTarget(), DepthTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_PackedDepth_Temporal, true), PrevDepthTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_ResponsiveAAMask), ResponsiveMaskTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_PackedDepth_Temporal));

	PixelManager->SetHDRColorBufferTarget(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_LightAccum));
}

void ml::DrPixelPostObjTMAA::RenderUpscaleSharpen()
{
	GRL_DRAW_SCOPE("TMAA upscale/sharpen");

	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(DrawManager->GetView().bHDR ? ml::DrShdDataPostType_HdrResolve : ml::DrShdDataPostType_tmaaResolve);

	PixelManager->SetOutputTarget();

	grlib::Texture* ColorTexture = PixelManager->GetActiveColorBufferTarget();
	float Sharpness = GetSharpness();
	bool bSharpen = Sharpness > 0.0f;
	bool bSampleBloom = PostParams.bTMAASampleBloom;

	Shader.SetDeclarationByName("ENABLE_SHARPEN", bSharpen ? 1 : 2);
	Shader.SetDeclarationByName("ENABLE_SAMPLE_BLOOM", bSampleBloom ? 1 : 2);
	Shader.SetDeclarationByName("ENABLE_DEPTH_OUT", 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		const mm::Mat44& ProjMatrix = ViewManager.GetProjMatrix();
		float TargetHalfPixelWidth;
		float TargetHalfPixelHeight;

		if (PostParams.bTMAASharpenAwareUpscale)
		{
			TargetHalfPixelWidth = PostParams.TMAAUpscaleSharpenFactor * (0.5f / ColorTexture->GetWidth());
			TargetHalfPixelHeight = PostParams.TMAAUpscaleSharpenFactor * (0.5f / ColorTexture->GetHeight());
		}
		else
		{
			TargetHalfPixelWidth = 0.5f / ColorTexture->GetWidth();
			TargetHalfPixelHeight = 0.5f / ColorTexture->GetHeight();
		}

		UniformUtil.SetValueVec4("gParam", (Sharpness * 4.0f) + 1.0f, Sharpness, PixelManager->GetTonemapExposure(), PixelManager->GetTonemapExposure() * PostParams.TMAABloomThreshold);
		UniformUtil.SetValueVec4("gOfs", 0.0f, 0.0f, TargetHalfPixelWidth, TargetHalfPixelHeight);
		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gDepScal", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gRatio", 0.0f, ProjMatrix.F.Z, ProjMatrix.O.Z, 0.0f);
		UniformUtil.EndUniformBlock();
	}

	uint32 ColorTexLocation = Program->GetTextureLocation("gTColor");
	uint32 BloomTexLocation = Program->GetTextureLocation("gTBloom");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDep");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(ColorTexture, ColorTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_PackedDepth_Temporal), DepthTexLocation);
	APCache.SetTexture(PostManager->GetBloom().GetDownTexture(), BloomTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();
}

grlib::ColorTarget* ml::DrPixelPostObjTMAA::GetBloomColorTarget() const
{
	return BloomColorTarget_Dbl[ml::DrDblNow];
}

float ml::DrPixelPostObjTMAA::GetSharpness() const
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (DrawManager->IsUpscaleView(DrawManager->GetActiveViewIndex())
		and PostParams.TMAAUpscaleQuality != 0
		and PostManager->GetSuperResolution().GetValidUpscaleMethod(PostParams.TMAAUpscaleMethod) == ml::DrUpscaleMethod_TAA)
	{
		return PostParams.TMAASharpness[PostParams.TMAAUpscaleQuality - 1];
	}

	return PostParams.TMAASharpness[4];
}
