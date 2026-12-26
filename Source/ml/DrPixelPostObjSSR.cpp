#include "DrPixelPostObjSSR.h"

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

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjSSR::DrPixelPostObjSSR(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	RaymarchTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DepthTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	TemporalTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	TemporalTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	Flags.Set(ml::DrPixelPostObjSSRFlag_Reset);
	Flags.Set(ml::DrPixelPostObjSSRFlag_ClearTargets);
	Flags.Set(ml::DrPixelPostObjSSRFlag_ClearHistory);
}

ml::DrPixelPostObjSSR::~DrPixelPostObjSSR()
{
	mm::Delete(DrawManager->GetSysMem(), RaymarchTarget);
	mm::Delete(DrawManager->GetSysMem(), DepthTarget);
	mm::Delete(DrawManager->GetSysMem(), TemporalTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), TemporalTarget_Dbl[1]);
}

void ml::DrPixelPostObjSSR::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;
	uint16 CalcWidth = RenderWidth;
	uint16 CalcHeight = RenderHeight;
	uint16 TemporalWidth = RenderWidth;
	uint16 TemporalHeight = RenderHeight;

	if (PostParams.bIBLShadowHalfRes)
	{
		TemporalWidth /= 2;
		TemporalHeight /= 2;
	}

	switch (PostParams.SSRScaleLevel)
	{
		case 1:
			CalcWidth /= 2;
			CalcHeight /= 2;
			break;
		case 2:
			CalcWidth /= 4;
			CalcHeight /= 4;
			break;
	}

	if (InState == ml::DrViewResizeState_Both)
	{
		TemporalTarget_Dbl[0]->InitializeColorTarget(TemporalWidth, TemporalHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		TemporalTarget_Dbl[0]->SetDebugName("SSR temporal");

		TemporalTarget_Dbl[1]->InitializeColorTarget(TemporalWidth, TemporalHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		TemporalTarget_Dbl[1]->SetDebugName("SSR temporal");

		Flags.Set(ml::DrPixelPostObjSSRFlag_ClearHistory);
	}
	else
	{
		TemporalTarget_Dbl[ml::DrDblNow]->InitializeColorTarget(TemporalWidth, TemporalHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		TemporalTarget_Dbl[ml::DrDblNow]->SetDebugName("SSR temporal");
	}

	if (InState != ml::DrViewResizeState_Odd)
	{
		RaymarchTarget->InitializeColorTarget(CalcWidth, CalcHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		RaymarchTarget->SetDebugName("SSR ray march");

		DepthTarget->InitializeColorTarget(CalcWidth, CalcHeight, grlib::Format_R32F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DepthTarget->SetDebugName("SSR depth");
	}

	Flags.Set(ml::DrPixelPostObjSSRFlag_ClearTargets);
}

void ml::DrPixelPostObjSSR::Update()
{
	ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (not DrawManager->IsAutoResetScene())
	{
		PostParams.SSRFadeAlpha = 1.0f;
	}
	else if (DrawManager->GetCalcManager().GetViewManager().IsSceneReset())
	{
		if (PostParams.SSRFadeDuration > 0.0f)
		{
			PostParams.SSRFadeAlpha = 0.0f;
		}
		else
		{
			PostParams.SSRFadeAlpha = 1.0f;
		}
	}
	else
	{
		float FadeDurationFrames;

		if (PostParams.SSRFadeDuration > 0.0f)
		{
			FadeDurationFrames = PostParams.SSRFadeDuration * 30.0f;
		}
		else
		{
			FadeDurationFrames = 1.0f;
		}

		PostParams.SSRFadeAlpha = mm::Math::Sat(PostParams.SSRFadeAlpha + (DrawManager->GetSpeed() / FadeDurationFrames));
	}
}

void ml::DrPixelPostObjSSR::Render()
{
	if (not PostManager->IsRenderSSR())
	{
		Flags.Set(ml::DrPixelPostObjSSRFlag_ClearTargets);

		return;
	}

	if (Flags.Test(ml::DrPixelPostObjSSRFlag_ClearTargets))
	{
		TemporalTarget_Dbl[0]->ClearColor(mm::Col4::Transparent.V);
		TemporalTarget_Dbl[1]->ClearColor(mm::Col4::Transparent.V);

		Flags.Clear(ml::DrPixelPostObjSSRFlag_ClearTargets);
	}

	if (Flags.Test(ml::DrPixelPostObjSSRFlag_Reset))
	{
		TemporalTarget_Dbl[ml::DrDblNow]->ClearColor(mm::Col4::Transparent.V);

		Flags.Set(ml::DrPixelPostObjSSRFlag_ClearHistory);
		Flags.Clear(ml::DrPixelPostObjSSRFlag_Reset);
	}
	else
	{
		GRL_DRAW_SCOPE("SSR");

		grlib::State::SetDepthStateOff();
		grlib::State::SetStencilStateOff();
		grlib::State::SetBlendStateOff();
		grlib::State::SetCullModeOff();

		RenderRaymarch();
		RenderTemporal();
	}
}

void ml::DrPixelPostObjSSR::RenderRaymarch()
{
	GRL_DRAW_SCOPE("Raymarch");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	RaymarchTarget->ClearColor(mm::Col4::Transparent.V);

	grlib::ColorTarget* ColorTargets[] =
	{
		RaymarchTarget,
		DepthTarget,
	};

	if (PostParams.bUnbranchToDepth)
	{
		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_Equal);
		grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), PixelManager->GetUnbranchToDepthTarget(PostParams.SSRScaleLevel), true);
	}
	else
	{
		grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), nullptr, true);
	}

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_ssr2);

	Shader.SetDeclarationByName("BRANCH_LESS", PostParams.bUnbranchToDepth ? 1 : 2);
	Shader.SetDeclarationByName("REFLECT_FAR_MAX", PostParams.bSSRReflectFarMax ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Near = ViewManager.GetNear();
		float Far = ViewManager.GetFar();
		mm::Vec3 ViewUp = ViewManager.GetViewUp();
		float WetnessRoughness = mm::Math::Min(1.0f - PostParams.WetnessShininessMax, 0.99f);
		mm::Vec4 WetnessParam[] =
		{
			mm::Vec4(PostParams.WetnessOutdoorStrength, WetnessRoughness, PostParams.WetnessDarkness, PostParams.WetnessOutdoorStrength * PostParams.WetnessShininessScale),
			mm::Vec4(1.25f / (1.0f - WetnessRoughness), PostParams.WetnessPuddlesStrength, 0.0f, 0.0f),
		};

		UniformUtil.SetValueMat44("gProjInv", ViewManager.GetInvProjMatrix(true));
		UniformUtil.SetValueVec4("gParams", PostParams.SSRStrength, mm::ThreadRand::Float(0.0f, 8.0f), PostParams.SSRGroundness, 0.0f);
		UniformUtil.SetValueMat34("gInvView", ViewManager.GetInvViewMatrix());
		UniformUtil.SetValueVec4("gScreenToUV", 0.5f, -0.5f, 0.5f, 0.5f);
		UniformUtil.SetValueMat44("gProj", ViewManager.GetProjMatrix(true));
		UniformUtil.SetValueVec4("gViewYVec", ViewUp.X, ViewUp.Y, ViewUp.Z, 0.0f);
		UniformUtil.SetValueMat44("gToPrevScreen", mm::Mat44::Mul(ViewManager.GetInvProjMatrix(true), ViewManager.GetViewToPrevProjMatrix(true)));
		UniformUtil.SetValueVec4Array("gWetParm[0]", WetnessParam);
		UniformUtil.SetValueVec4("gClipParam", Far - Near, Near * Far, Far, Near);

		UniformUtil.EndUniformBlock();
	}

	uint32 PrevHDRTexLocation = Program->GetTextureLocation("gTPrevHDR");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDownDepth");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PostManager->GetSSRRefractionTexture(), PrevHDRTexLocation);

	APCache.BeginTextureSamplingBorderDepthMax();
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DepthTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(ColorTargets, mm::CountOf(ColorTargets));
}

void ml::DrPixelPostObjSSR::RenderTemporal()
{
	GRL_DRAW_SCOPE("Temporal");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::State::SetColorTargetOnly(TemporalTarget_Dbl[ml::DrDblNow], true);

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tmss_ssr2);

	bool bClear = Flags.Test(ml::DrPixelPostObjSSRFlag_ClearHistory);

	Flags.Clear(ml::DrPixelPostObjSSRFlag_ClearHistory);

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
		uint16 InputWidth = RaymarchTarget->GetWidth();
		uint16 InputHeight = RaymarchTarget->GetHeight();
		uint16 OutputWidth = TemporalTarget_Dbl[ml::DrDblNow]->GetWidth();
		uint16 OutputHeight = TemporalTarget_Dbl[ml::DrDblNow]->GetHeight();

		PixelUniformUtil.SetValueVec4("gParam", PostParams.bTonemap ? PixelManager->GetTonemapExposure() : 1.0f, 0.0f, 0.0f, 0.0f);
		PixelUniformUtil.SetValueVec4("gInputSize", InputWidth, InputHeight, 1.0f / InputWidth, 1.0f / InputHeight);
		PixelUniformUtil.SetValueVec4("gOutputSize", OutputWidth, OutputHeight, 1.0f / OutputWidth, 1.0f / OutputHeight);
		PixelUniformUtil.SetValueMat44("gToPrevScreen", mm::Mat44::Mul(ViewManager.GetInvProjMatrix(true), ViewManager.GetViewToPrevProjMatrix(true)));
		PixelUniformUtil.SetValueVec4("gScreenToUV", 0.5f, -0.5f, 0.5f, 0.5f);

		PixelUniformUtil.EndUniformBlock();
	}

	uint32 HDRTexLocation = Program->GetTextureLocation("gTCurHDRCalc");
	uint32 PrevHDRTexLocation = Program->GetTextureLocation("gTPrevHDRCalc");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTCurDepth");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(RaymarchTarget, HDRTexLocation);
	APCache.SetTexture(TemporalTarget_Dbl[ml::DrDblNext], PrevHDRTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DepthTarget, DepthTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(TemporalTarget_Dbl[ml::DrDblNow]);
}

void ml::DrPixelPostObjSSR::RenderDebug()
{
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;

	switch (DrawManager->GetDebugRenderMode())
	{
		case ml::DrDebugRenderMode_SSRRayMarch:
			PixelManager->RenderDebug(RaymarchTarget, 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_SSRTemporal:
			PixelManager->RenderDebug(TemporalTarget_Dbl[ml::DrDblNow], 0, 0, RenderWidth, RenderHeight);
			break;
	}
}

grlib::Texture* ml::DrPixelPostObjSSR::GetReflectionsTexture()
{
	return TemporalTarget_Dbl[ml::DrDblNow];
}
