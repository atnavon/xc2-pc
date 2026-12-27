#include "DrPixelPostManager.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoManager.h"
#include "DrOccQuery.h"
#include "DrPixelDeferredManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostObjBloom.h"
#include "DrPixelPostObjCubeMapIBL.h"
#include "DrPixelPostObjCubeMapMultiIBL.h"
#include "DrPixelPostObjDepthOfField.h"
#include "DrPixelPostObjGlassBreak.h"
#include "DrPixelPostObjHistogram.h"
#include "DrPixelPostObjLuminance.h"
#include "DrPixelPostObjLut3D.h"
#include "DrPixelPostObjMotionBlur.h"
#include "DrPixelPostObjPersist.h"
#include "DrPixelPostObjRain.h"
#include "DrPixelPostObjShadowRaytrace.h"
#include "DrPixelPostObjSSR.h"
#include "DrPixelPostObjSuperResolution.h"
#include "DrPixelPostObjTMAA.h"
#include "DrPixelPostObjTSSAO.h"
#include "DrPixelPostObjUnbranchToDepth.h"
#include "DrPixelPostObjVolume.h"
#include "DrPixelSkydome.h"
#include "DrPixelToonGrad.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/DepthStencilTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostManager::DrPixelPostManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager)
{
	DrawManager = InDrawManager;
	PixelManager = InPixelManager;

	DownLinearDepthTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DownLinearDepthTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	GlassRefractionTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	SSRRefractionTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DepthSimilarityTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	RefractionOcclusionQuery = mm::New<ml::DrOccQuery>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	Lut3D = mm::New<ml::DrPixelPostObjLut3D>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	Luminance = mm::New<ml::DrPixelPostObjLuminance>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	CubeMapMultiIBL = mm::New<ml::DrPixelPostObjCubeMapMultiIBL>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	CubeMapIBL = mm::New<ml::DrPixelPostObjCubeMapIBL>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	Bloom = mm::New<ml::DrPixelPostObjBloom>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	Volume = mm::New<ml::DrPixelPostObjVolume>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	DepthOfField = mm::New<ml::DrPixelPostObjDepthOfField>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	Skydome = mm::New<ml::DrPixelSkydome>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager);
	Rain = mm::New<ml::DrPixelPostObjRain>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	ToonGrad = mm::New<ml::DrPixelToonGrad>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager);
	TMAA = mm::New<ml::DrPixelPostObjTMAA>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	SuperResolution = mm::New<ml::DrPixelPostObjSuperResolution>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	SSR = mm::New<ml::DrPixelPostObjSSR>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	TSSAO = mm::New<ml::DrPixelPostObjTSSAO>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	MotionBlur = mm::New<ml::DrPixelPostObjMotionBlur>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	Persist = mm::New<ml::DrPixelPostObjPersist>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	GlassBreak = mm::New<ml::DrPixelPostObjGlassBreak>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	Histogram = mm::New<ml::DrPixelPostObjHistogram>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	UnbranchToDepth = mm::New<ml::DrPixelPostObjUnbranchToDepth>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);
	ShadowRaytrace = mm::New<ml::DrPixelPostObjShadowRaytrace>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager, InPixelManager, this);

	Flags.Set(ml::DrPixelPostManagerFlag_ClearHistory);
}

ml::DrPixelPostManager::~DrPixelPostManager()
{
	mm::Delete(DrawManager->GetSysMem(), DownLinearDepthTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), DownLinearDepthTarget_Dbl[1]);
	mm::Delete(DrawManager->GetSysMem(), GlassRefractionTarget);
	mm::Delete(DrawManager->GetSysMem(), SSRRefractionTarget);
	mm::Delete(DrawManager->GetSysMem(), DepthSimilarityTarget);

	mm::Delete(DrawManager->GetSysMem(), RefractionOcclusionQuery);

	mm::Delete(DrawManager->GetSysMem(), Lut3D);
	mm::Delete(DrawManager->GetSysMem(), Luminance);
	mm::Delete(DrawManager->GetSysMem(), CubeMapMultiIBL);
	mm::Delete(DrawManager->GetSysMem(), CubeMapIBL);
	mm::Delete(DrawManager->GetSysMem(), Bloom);
	mm::Delete(DrawManager->GetSysMem(), Volume);
	mm::Delete(DrawManager->GetSysMem(), DepthOfField);
	mm::Delete(DrawManager->GetSysMem(), Skydome);
	mm::Delete(DrawManager->GetSysMem(), Rain);
	mm::Delete(DrawManager->GetSysMem(), ToonGrad);
	mm::Delete(DrawManager->GetSysMem(), TMAA);
	mm::Delete(DrawManager->GetSysMem(), SuperResolution);
	mm::Delete(DrawManager->GetSysMem(), SSR);
	mm::Delete(DrawManager->GetSysMem(), TSSAO);
	mm::Delete(DrawManager->GetSysMem(), MotionBlur);
	mm::Delete(DrawManager->GetSysMem(), Persist);
	mm::Delete(DrawManager->GetSysMem(), GlassBreak);
	mm::Delete(DrawManager->GetSysMem(), Histogram);
	mm::Delete(DrawManager->GetSysMem(), UnbranchToDepth);
	mm::Delete(DrawManager->GetSysMem(), ShadowRaytrace);
}

void ml::DrPixelPostManager::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrRenderView& RenderView = DrawManager->GetView();

	uint16 HalfWidth = RenderView.RenderWidth / 2;
	uint16 HalfHeight = RenderView.RenderHeight / 2;

	if (InState == ml::DrViewResizeState_Both)
	{
		DownLinearDepthTarget_Dbl[0]->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_R32F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownLinearDepthTarget_Dbl[1]->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_R32F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownLinearDepthTarget_Dbl[0]->SetDebugName("Linear depth half res");
		DownLinearDepthTarget_Dbl[1]->SetDebugName("Linear depth half res");

		Flags.Set(ml::DrPixelPostManagerFlag_ClearHistory);
	}
	else
	{
		DownLinearDepthTarget_Dbl[ml::DrDblNow]->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_R32F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownLinearDepthTarget_Dbl[ml::DrDblNow]->SetDebugName("Linear depth half res");
	}

	if (InState != ml::DrViewResizeState_Odd)
	{
		GlassRefractionTarget->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		GlassRefractionTarget->SetDebugName("Glass refraction map");

		SSRRefractionTarget->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		SSRRefractionTarget->SetDebugName("SSR refraction map");

		DepthSimilarityTarget->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_R32F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DepthSimilarityTarget->SetDebugName("Depth similarity");
	}

	TSSAO->InitializeTargets(InState);
	Bloom->InitializeTargets(InState);
	SSR->InitializeTargets(InState);
	TMAA->InitializeTargets(InState);
	SuperResolution->InitializeTargets(InState);
	ShadowRaytrace->InitializeTargets(InState);
	DepthOfField->InitializeTargets(InState);
	MotionBlur->InitializeTargets(InState);
	Volume->InitializeTargets(InState);
	GlassBreak->InitializeTargets(InState);
	Persist->InitializeTargets(InState);
}

void ml::DrPixelPostManager::BeginUpdateView()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (Flags.Test(ml::DrPixelPostManagerFlag_Refraction) and mm::Math::FDiv(RefractionOcclusionQuery->GetSamplesPassed(), DrawManager->GetView().PixelCount) > 0.001f)
	{
		RefractionAlpha += (1.0f - RefractionAlpha) * mm::Math::RateAlpha(0.5f, DrawManager->GetSpeed());
	}
	else
	{
		RefractionAlpha -= RefractionAlpha * mm::Math::RateAlpha(0.2f, DrawManager->GetSpeed());
	}

	if (PostParams.bGlassBreak)
	{
		GlassBreak->Enable();
	}
	else
	{
		GlassBreak->Disable();
	}
}

void ml::DrPixelPostManager::EndUpdateView()
{
	Flags.Clear(ml::DrPixelPostManagerFlag_Refraction);
	Flags.Clear(ml::DrPixelPostManagerFlag_Volume);

	RefractionOcclusionQuery->Update();

	Skydome->Update();
	DepthOfField->Update();
	Luminance->Update();
	Histogram->Update();
	TSSAO->Update();
	GlassBreak->Update();
	SSR->Update();
	SuperResolution->Update();
}

void ml::DrPixelPostManager::BeginRenderView()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.bBloom)
	{
		const ml::DrMdoRenderInfo& ModelRenderInfo = DrawManager->GetModelManager().GetRenderInfo();

		if (PostParams.bGodRay and ModelRenderInfo.bVolume)
		{
			Flags.Set(ml::DrPixelPostManagerFlag_Volume);
		}
	}
}

void ml::DrPixelPostManager::RenderRefractionBegin()
{
	if (not Flags.Test(ml::DrPixelPostManagerFlag_Refraction))
	{
		return;
	}

	RefractionOcclusionQuery->Begin();
}

void ml::DrPixelPostManager::RenderRefractionEnd()
{
	RefractionOcclusionQuery->End();
}

void ml::DrPixelPostManager::RenderFirst()
{
	CubeMapMultiIBL->Render();
	CubeMapIBL->Render();
	ToonGrad->Render();
}

void ml::DrPixelPostManager::RenderLast()
{
	if (DrawManager->IsViewRenderSkip(DrawManager->GetActiveViewIndex()))
	{
		PixelManager->SetOutputTarget();

		return;
	}

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	Luminance->Render();
	Histogram->Render();
	TMAA->Render();
	SuperResolution->Render();
	Rain->Render();

	if (PostParams.bDepthOfField)
	{
		DepthOfField->Render();
	}

	if (PostParams.bMotionBlur)
	{
		MotionBlur->Render();
	}

	if (PostParams.bBloom)
	{
		if (Flags.Test(ml::DrPixelPostManagerFlag_Volume))
		{
			Volume->Render();
		}

		Bloom->Render();
	}

	grlib::State::BarrierColorRead(PixelManager->GetActiveColorBufferTarget());

	if (PixelManager->IsOffscreenAlpha())
	{
		PixelManager->RenderOffscreenAlpha();

		grlib::State::SetColorWrite(true, true, true, false);
	}

	if (PostParams.bColorFilter)
	{
		Lut3D->RenderUpdate();
	}

	if (DrawManager->GetDebugRenderMode() != ml::DrDebugRenderMode_None)
	{
		PixelManager->SetOutputTarget();

		Bloom->RenderDebug();
		TSSAO->RenderDebug();
	}
	else if (PostParams.bTMAA)
	{
		if (PostParams.bColorFilter)
		{
			grlib::State::SetColorTargetOnly(PixelManager->GetInactiveColorBufferTarget(), true);

			Lut3D->RenderApply(false, PostParams.bSRGB);

			grlib::State::BarrierColorRead(PixelManager->GetInactiveColorBufferTarget());

			PixelManager->SwapColorBufferTargets();
		}
		else if (PostParams.bTonemap)
		{
			grlib::State::SetColorTargetOnly(PixelManager->GetInactiveColorBufferTarget(), true);

			PixelManager->RenderTonemap(false, PostParams.bSRGB);

			grlib::State::BarrierColorRead(PixelManager->GetInactiveColorBufferTarget());

			PixelManager->SwapColorBufferTargets();
		}

		TMAA->RenderUpscaleSharpen();
	}
	else
	{
		PixelManager->SetOutputTarget();

		bool bUpscale = DrawManager->GetView().RenderScale != mm::Vec2::One;

		if (PostParams.bColorFilter)
		{
			Lut3D->RenderApply(bUpscale, PostParams.bSRGB);
		}
		else
		{
			PixelManager->RenderTonemap(bUpscale, PostParams.bSRGB);
		}
	}

	if (PixelManager->IsOffscreenAlpha())
	{
		grlib::State::SetColorWrite(true);
	}

	GlassBreak->Render();
}

void ml::DrPixelPostManager::RenderDeferredFirst()
{
	bool bExportStencil = not DrawManager->IsIBLSkip() or DrawManager->GetPostParams().bTMAA;

	RenderDownDepth(true, bExportStencil, true);

	UnbranchToDepth->Render();
	TSSAO->Render();
	ShadowRaytrace->Render();
	SSR->Render();
}

void ml::DrPixelPostManager::RenderTemporalIBL()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (not PostParams.bIBLShadowTemporal)
	{
		return;
	}

	GRL_DRAW_SCOPE("Temporal IBL");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();

	grlib::ColorTarget* ColorTargets[5];
	uint32 ColorTargetCount = 0;

	ColorTargets[ColorTargetCount++] = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL_Temporal);
	ColorTargets[ColorTargetCount++] = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL_Temporal);

	if (PostParams.bShadowRaytrace)
	{
		ColorTargets[ColorTargetCount++] = ShadowRaytrace->GetTemporalRaytraceTarget();
	}

	ColorTargets[ColorTargetCount++] = PixelManager->GetDeferredManager().GetTemporalShadowBufferTarget();

	grlib::State::SetTargets(ColorTargets, ColorTargetCount, nullptr, true);

	uint16 TargetWidth = ColorTargets[0]->GetWidth();
	uint16 TargetHeight = ColorTargets[0]->GetHeight();

	bool bClear = Flags.Test(ml::DrPixelPostManagerFlag_ClearHistory)
		or (DrawManager->IsAutoResetScene() and ViewManager.IsSceneAutoReset())
		or DrawManager->IsIBLSkip();

	Flags.Clear(ml::DrPixelPostManagerFlag_ClearHistory);

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tmss_spec_ibl);

	Shader.SetDeclarationByName("EXEC_CLEAR", bClear ? 1 : 2);
	Shader.SetDeclarationByName("OUT_SHW_RAYTRACE", PostParams.bShadowRaytrace ? 1 : 2);
	Shader.SetDeclarationByName("OUT_SHW_HALF", 1);
	Shader.SetDeclarationByName("DEBUG_DISP", 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	grlib::UniformUtility VertexUniformUtil(Program, "U_VS");

	if (VertexUniformUtil.BeginUniformBlock())
	{
		VertexUniformUtil.SetValueVec4("val", 1.0f - (1.0f / TargetWidth), 1.0f - (1.0f / TargetHeight), 0.5f / TargetWidth, 0.5f / TargetHeight);
		VertexUniformUtil.SetValueMat44("gProjInv", ViewManager.GetInvProjMatrix(true));
		VertexUniformUtil.EndUniformBlock();
	}

	grlib::UniformUtility PixelUniformUtil(Program, "U_PS");

	if (PixelUniformUtil.BeginUniformBlock())
	{
		float Params[8];
		float CenterWeight = mm::Math::Clamp(PostParams.TMAACenterWeight, 0.2f, 1.0f);

		Params[0] = 0.0f;
		Params[1] = mm::Math::Sqr(PostParams.TMAAVelocityThreshold * (DrawManager->GetView().RenderHeight / 720.0f));
		Params[2] = PostParams.bTonemap ? PixelManager->GetTonemapExposure() : 1.0f;
		Params[3] = 0.0f;
		Params[4] = (1.0f - CenterWeight) * 0.25f;
		Params[5] = CenterWeight;
		Params[6] = 0.0f;
		Params[7] = 0.0f;

		mm::Vec2 HalfPixelJitter = ViewManager.GetHalfPixelJitter();
		mm::Vec2 PrevHalfPixelJitter = ViewManager.GetPrevHalfPixelJitter();

		PixelUniformUtil.SetValueFloatArray("gParam[0]", Params);
		PixelUniformUtil.SetValueVec4("gScreenInfo", TargetWidth, TargetHeight, 1.0f / TargetWidth, 1.0f / TargetHeight);
		PixelUniformUtil.SetValueMat44("gToPrevScreen", ViewManager.GetViewToPrevProjMatrix(true));
		PixelUniformUtil.SetValueVec4("gJitter", HalfPixelJitter.X - PrevHalfPixelJitter.X, -(HalfPixelJitter.Y - PrevHalfPixelJitter.Y), 0.0f, 0.0f);
		PixelUniformUtil.EndUniformBlock();
	}

	uint32 SpecularIBLTexLocation = Program->GetTextureLocation("gTCurHDRCalc");
	uint32 PrevSpecularIBLTexLocation = Program->GetTextureLocation("gTPrevHDRCalc");
	uint32 DiffuseIBLTexLocation = Program->GetTextureLocation("gTCurHDRCalc2");
	uint32 PrevDiffuseIBLTexLocation = Program->GetTextureLocation("gTPrevHDRCalc2");
	uint32 VelocityTexLocation = Program->GetTextureLocation("gTVelocity");
	uint32 VelocityWeightTexLocation = Program->GetTextureLocation("gTVelocityLen");
	uint32 StencilTexLocation = Program->GetTextureLocation("gTCurStencil");
	uint32 PrevStencilTexLocation = Program->GetTextureLocation("gTPrevStencil");
	uint32 ShadowRaytraceTexLocation = Program->GetTextureLocation("gTCurShwRaytrace");
	uint32 PrevShadowRaytraceTexLocation = Program->GetTextureLocation("gTPrevShwRaytrace");
	uint32 ShadowBufferTexLocation = Program->GetTextureLocation("gTCurShwHalf");
	uint32 PrevShadowBufferTexLocation = Program->GetTextureLocation("gTPrevShwHalf");
	uint32 DownDepthTexLocation = Program->GetTextureLocation("gTDownDepth");
	uint32 PrevDownDepthTexLocation = Program->GetTextureLocation("gTPrevDownDepth");
	uint32 DepthSimilarityTexLocation = Program->GetTextureLocation("gTDepthWithSimilarity");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL), SpecularIBLTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL_Temporal, true), PrevSpecularIBLTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL), DiffuseIBLTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL_Temporal, true), PrevDiffuseIBLTexLocation);

	if (PostParams.bShadowRaytrace)
	{
		APCache.SetTexture(ShadowRaytrace->GetRaytraceTarget(), ShadowRaytraceTexLocation);
		APCache.SetTexture(ShadowRaytrace->GetTemporalRaytraceTarget(true), PrevShadowRaytraceTexLocation);
	}

	APCache.SetTexture(PixelManager->GetDeferredManager().GetShadowBufferTarget(), ShadowBufferTexLocation);
	APCache.SetTexture(PixelManager->GetDeferredManager().GetTemporalShadowBufferTarget(true), PrevShadowBufferTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Velocity), VelocityTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_VelocityWeight, true), VelocityWeightTexLocation);
	APCache.SetTexture(PixelManager->GetDepthStencilTarget()->GetStencilViewTexture(), StencilTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Stencil, true), PrevStencilTexLocation);
	APCache.SetTexture(DownLinearDepthTarget_Dbl[ml::DrDblNow], DownDepthTexLocation);
	APCache.SetTexture(DownLinearDepthTarget_Dbl[ml::DrDblNext], PrevDownDepthTexLocation);
	APCache.SetTexture(DepthSimilarityTarget, DepthSimilarityTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(ColorTargets, ColorTargetCount);
}

void ml::DrPixelPostManager::RenderDownDepth(bool bInExportNonLinearDepth, bool bInExportStencil, bool bInEncodeSimilarity)
{
	if (not Flags.Test(ml::DrPixelPostManagerFlag_DownDepth))
	{
		return;
	}

	GRL_DRAW_SCOPE("Depth downscale");

	grlib::State::BarrierDepthStencilRead(PixelManager->GetDepthStencilTarget());
	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();

	grlib::ColorTarget* ColorTargets[3];
	uint32 ColorTargetCount = 0;
	grlib::DepthStencilTarget* DepthStencilTarget = nullptr;

	ColorTargets[ColorTargetCount++] = DownLinearDepthTarget_Dbl[ml::DrDblNow];

	if (bInExportNonLinearDepth)
	{
		DepthStencilTarget = PixelManager->GetDownDepthTarget();

		if (bInExportStencil)
		{
			ColorTargets[ColorTargetCount++] = PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Stencil);
		}

		if (bInEncodeSimilarity)
		{
			ColorTargets[ColorTargetCount++] = DepthSimilarityTarget;
		}

		grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Always);
	}
	else
	{
		grlib::State::SetDepthStateOff();
	}

	grlib::State::SetStencilStateOff();
	grlib::State::SetTargets(ColorTargets, ColorTargetCount, DepthStencilTarget, true);

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_depthDown);

	Shader.SetDeclarationByName("OUT_NON_LINEAR_DEPTH", bInExportNonLinearDepth ? 1 : 2);
	Shader.SetDeclarationByName("OUT_EXP_STENCIL", bInExportStencil ? 1 : 2);
	Shader.SetDeclarationByName("ENCODE_SIMILARITY", bInEncodeSimilarity ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 TargetWidth = ColorTargets[0]->GetWidth();
		uint16 TargetHeight = ColorTargets[0]->GetHeight();
		float Near = ViewManager.GetNear();
		float Far = ViewManager.GetFar();
		mm::Vec2 HalfPixelJitter = ViewManager.GetHalfPixelJitter();
		mm::Vec2 PrevHalfPixelJitter = ViewManager.GetPrevHalfPixelJitter();

		UniformUtil.SetValueVec4("gFragToUV", 1.0f / TargetWidth, 1.0f / TargetHeight, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gClParms", Far - Near, Far * Near, Far, 0.0f);
		UniformUtil.SetValueMat44("gProjInv", ViewManager.GetInvProjMatrix(true));
		UniformUtil.SetValueMat44("gToPrevScreen", ViewManager.GetViewToPrevProjMatrix(true));
		UniformUtil.SetValueVec4("gJitter", HalfPixelJitter.X - PrevHalfPixelJitter.X, -(HalfPixelJitter.Y - PrevHalfPixelJitter.Y), 0.0f, 0.0f);
		UniformUtil.EndUniformBlock();
	}

	uint32 DepthTexLocation = Program->GetTextureLocation("s0");
	uint32 StencilTexLocation = Program->GetTextureLocation("gTStencil");
	uint32 PrevDownDepthTexLocation = Program->GetTextureLocation("gTPrevDownDepth");
	uint32 VelocityTexLocation = Program->GetTextureLocation("gTVelocity");
	uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);

	APCache.SetTexture(PixelManager->GetDepthStencilTarget(), DepthTexLocation);

	if (bInExportStencil)
	{
		APCache.SetTexture(PixelManager->GetDepthStencilTarget()->GetStencilViewTexture(), StencilTexLocation);
	}

	APCache.SetTexture(DownLinearDepthTarget_Dbl[ml::DrDblNext], PrevDownDepthTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Velocity), VelocityTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(ColorTargets, ColorTargetCount);

	if (bInExportNonLinearDepth)
	{
		grlib::State::BarrierDepthStencilRead(DepthStencilTarget);
	}

	Flags.Clear(ml::DrPixelPostManagerFlag_DownDepth);
}

void ml::DrPixelPostManager::RenderSkydome()
{
	Skydome->Render();
}

void ml::DrPixelPostManager::RenderGodRay()
{
	if (Flags.Test(ml::DrPixelPostManagerFlag_Volume))
	{
		PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Volume)->ClearColor(mm::Col4::Transparent.V);
	}

	Skydome->RenderGodRay();
}

void ml::DrPixelPostManager::RenderRefractionMap(bool bInGlass, bool bInSSR)
{
	GRL_DRAW_SCOPE("Refraction");

	grlib::State::BarrierColorRead(PixelManager->GetActiveColorBufferTarget());

	grlib::ColorTarget* ColorTargets[2];
	uint32 ColorTargetCount = 0;

	if (bInGlass)
	{
		ColorTargets[ColorTargetCount++] = GlassRefractionTarget;
	}

	if (bInSSR)
	{
		ColorTargets[ColorTargetCount++] = SSRRefractionTarget;
	}

	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();

	grlib::State::SetTargets(ColorTargets, ColorTargetCount, nullptr, true);

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_downScale);

	Shader.SetDeclarationByName("OUTPUT_NUM", ColorTargetCount);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 RenderWidth = DrawManager->GetView().RenderWidth;
		uint16 RenderHeight = DrawManager->GetView().RenderHeight;

		UniformUtil.SetValueVec4("gScal", 1.0f - (1.0f / RenderWidth), 1.0f - (1.0f / RenderHeight), 0.5f / RenderWidth, 0.5f / RenderHeight);

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(PixelManager->GetActiveColorBufferTarget(), InputTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(ColorTargets, ColorTargetCount);

	PixelManager->SetRenderViewport();
	PixelManager->ResetRenderTarget();
}

void ml::DrPixelPostManager::SetRenderDownDepth()
{
	Flags.Set(ml::DrPixelPostManagerFlag_DownDepth);
}

void ml::DrPixelPostManager::SetRenderRefraction()
{
	Flags.Set(ml::DrPixelPostManagerFlag_Refraction);
}

ml::DrPixelPostObjLuminance& ml::DrPixelPostManager::GetLuminance()
{
	return *Luminance;
}

ml::DrPixelPostObjCubeMapMultiIBL& ml::DrPixelPostManager::GetCubeMapMultiIBL()
{
	return *CubeMapMultiIBL;
}

ml::DrPixelPostObjCubeMapIBL& ml::DrPixelPostManager::GetCubeMapIBL()
{
	return *CubeMapIBL;
}

ml::DrPixelPostObjHistogram& ml::DrPixelPostManager::GetHistogram()
{
	return *Histogram;
}

ml::DrPixelPostObjRain& ml::DrPixelPostManager::GetRain()
{
	return *Rain;
}

ml::DrPixelPostObjTMAA& ml::DrPixelPostManager::GetTMAA()
{
	return *TMAA;
}

ml::DrPixelPostObjSuperResolution& ml::DrPixelPostManager::GetSuperResolution()
{
	return *SuperResolution;
}

ml::DrPixelPostObjBloom& ml::DrPixelPostManager::GetBloom()
{
	return *Bloom;
}

ml::DrPixelPostObjVolume& ml::DrPixelPostManager::GetVolume()
{
	return *Volume;
}

ml::DrPixelPostObjDepthOfField& ml::DrPixelPostManager::GetDepthOfField()
{
	return *DepthOfField;
}

ml::DrPixelPostObjShadowRaytrace& ml::DrPixelPostManager::GetShadowRaytrace()
{
	return *ShadowRaytrace;
}

ml::DrPixelPostObjSSR& ml::DrPixelPostManager::GetSSR()
{
	return *SSR;
}

ml::DrPixelPostObjTSSAO& ml::DrPixelPostManager::GetTSSAO()
{
	return *TSSAO;
}

ml::DrPixelPostObjGlassBreak& ml::DrPixelPostManager::GetGlassBreak()
{
	return *GlassBreak;
}

ml::DrPixelPostObjPersist& ml::DrPixelPostManager::GetPersist()
{
	return *Persist;
}

grlib::ColorTarget* ml::DrPixelPostManager::GetDownLinearDepthTarget(bool bInOld)
{
	return DownLinearDepthTarget_Dbl[bInOld ? ml::DrDblNext : ml::DrDblNow];
}

grlib::ColorTarget* ml::DrPixelPostManager::GetDepthSimilarityTarget()
{
	return DepthSimilarityTarget;
}

grlib::ColorTarget* ml::DrPixelPostManager::GetGlassRefractionTarget()
{
	return GlassRefractionTarget;
}

grlib::Texture* ml::DrPixelPostManager::GetGlassRefractionTexture()
{
	return GlassRefractionTarget;
}

grlib::Texture* ml::DrPixelPostManager::GetSSRRefractionTexture()
{
	return SSRRefractionTarget;
}

grlib::Texture* ml::DrPixelPostManager::GetToonLightGradTexture()
{
	return ToonGrad->GetLightGradTexture();
}

grlib::Texture* ml::DrPixelPostManager::GetToonDarkGradTexture()
{
	return ToonGrad->GetDarkGradTexture();
}

bool ml::DrPixelPostManager::IsRenderDownDepth() const
{
	return Flags.Test(ml::DrPixelPostManagerFlag_DownDepth);
}

bool ml::DrPixelPostManager::IsRenderRefraction() const
{
	return Flags.Test(ml::DrPixelPostManagerFlag_Refraction);
}

bool ml::DrPixelPostManager::IsRenderVolume() const
{
	return Flags.Test(ml::DrPixelPostManagerFlag_Volume);
}

bool ml::DrPixelPostManager::IsRenderSSR() const
{
	if (RefractionAlpha < 0.01f)
	{
		return false;
	}

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (not PostParams.bSSR)
	{
		return false;
	}

	if (DrawManager->GetCalcManager().GetViewManager().IsSceneReset() and PostParams.bSceneReset)
	{
		return false;
	}

	return true;
}

float ml::DrPixelPostManager::GetRefractionAlpha() const
{
	return RefractionAlpha;
}
