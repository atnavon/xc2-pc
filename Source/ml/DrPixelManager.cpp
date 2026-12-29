#include "DrPixelManager.h"

#include "DeviceGraphics.h"
#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoManager.h"
#include "DrOccQueryManager.h"
#include "DrPixelDeferredManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjCubeMapIBL.h"
#include "DrPixelPostObjShadowRaytrace.h"
#include "DrPixelPostObjSSR.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPixelShadowManager.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdLightGlobalIBL.h"
#include "DrShdLightManager.h"
#include "DrShdManager.h"

#include "cloud/ObjManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/Display.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"
#include "grlib/Viewport.h"

struct ColorTargetInfo
{
	const char* Name;
	grlib::Format Format;
	uint8 InvScale;
	bool bDoubleBuffered;
	grlib::TextureUsageFlags UsageFlags;
};

static constexpr ColorTargetInfo ColorTargets[] =
{
	{ "LDR color", grlib::Format_RGBA8, 1, false, grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Clear },
	{ "Etc", grlib::Format_RGBA8, 1, false, grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Clear },
	{ "Normals AO", grlib::Format_RGB10A2, 1, false, grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Clear },
#ifdef SWITCH2_EDITION
	{ "Velocity", grlib::Format_RG16F, 1, false, grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Clear },
#else
	{ "Velocity", grlib::Format_RGB10A2, 1, false, grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Clear },
#endif
	{ "Packed depth", grlib::Format_RGBA8, 1, false, grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Clear | grlib::TextureUsageFlag_Copy },
	{ "HDR color", grlib::Format_R11G11B10F, 1, false, grlib::TextureUsageFlag_Clear },
	{ "Bloom", grlib::Format_R11G11B10F, 1, false, grlib::TextureUsageFlag_Clear },
	{ "Volume", grlib::Format_RGBA8, 1, false, grlib::TextureUsageFlag_Clear },
	{ "Specular color", grlib::Format_RGBA8, 1, false, grlib::TextureUsageFlag_Clear },
	{ "Specular IBL temporal", grlib::Format_R11G11B10F, 2, true, grlib::TextureUsageFlag_Clear },
	{ "Diffuse IBL", grlib::Format_R11G11B10F, 2, false, grlib::TextureUsageFlag_Clear },
	{ "Specular IBL", grlib::Format_R11G11B10F, 2, false, grlib::TextureUsageFlag_Clear },
	{ "Stencil", grlib::Format_R8UI, 2, true, grlib::TextureUsageFlag_None },
	{ "Packed depth temporal", grlib::Format_RGBA8, 1, true, grlib::TextureUsageFlag_None },
	{ "Diffuse IBL temporal", grlib::Format_R11G11B10F, 2, true, grlib::TextureUsageFlag_Clear },
	{ "Light accum", grlib::Format_R11G11B10F, 1, false, grlib::TextureUsageFlag_Clear },
	{ "Down color", grlib::Format_RGBA8, 2, false, grlib::TextureUsageFlag_None },
	{ "Velocity weight", grlib::Format_R16F, 1, true, grlib::TextureUsageFlag_Clear },
	{ "Responsive AA mask", grlib::Format_R8, 1, false, grlib::TextureUsageFlag_Clear },
};

ml::DrPixelManager::DrPixelManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	QueryManager = mm::New<ml::DrOccQueryManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), DrawManager, this);
	ShadowCacheManager = mm::New<ml::DrPixelShadowCacheManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), DrawManager, this);

	uint32 OneValue = 0xFFFFFFFF;

	OneTexture = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	OneTexture->Initialize2D(1, 1, 1, grlib::Format_RGBA8, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
	OneTexture->SetData(&OneValue, sizeof(uint32), 0, 1, false);
	OneTexture->SetDebugName("White");

	uint32 ZeroValue = 0x00000000;

	ZeroTexture = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	ZeroTexture->Initialize2D(1, 1, 1, grlib::Format_RGBA8, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
	ZeroTexture->SetData(&ZeroValue, sizeof(uint32), 0, 1, false);
	ZeroTexture->SetDebugName("Transparent");

	ActiveRenderMode = ml::DrPixelRenderMode_None;
	ActiveGBufferTargetFlags = 0;
}

ml::DrPixelManager::~DrPixelManager()
{
	mm::Delete(DrawManager->GetSysMem(), ZeroTexture);
	mm::Delete(DrawManager->GetSysMem(), OneTexture);

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		RemoveView(i);
	}

	mm::Delete(DrawManager->GetSysMem(), QueryManager);
	mm::Delete(DrawManager->GetSysMem(), ShadowCacheManager);
}

void ml::DrPixelManager::EndUpdate()
{
	QueryManager->Update();
}

void ml::DrPixelManager::SetActiveView(uint8 InViewIndex)
{
	ActiveView = &Views[InViewIndex];
	ActiveViewIndex = InViewIndex;
}

void ml::DrPixelManager::BeginUpdateView()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (ActiveViewIndex == 0)
	{
		if (PostParams.bSRGB)
		{
			Gamma = PostParams.Gamma;
		}
		else
		{
			Gamma = 1.0f;
		}

		ShadowCacheManager->BeginUpdateView();
	}

	ActiveView->PostManager->BeginUpdateView();
	ActiveView->ShadowManager->BeginUpdateView();

	ml::DrDrawWorkInfo& WorkInfo = DrawManager->GetWorkInfo();

	WorkInfo.OutputTarget = GetOutputTarget();
	WorkInfo.ColorTarget = GetColorTarget(ml::DrPixelColorTargetType_HDR);
	WorkInfo.PackedDepthTarget = GetColorTarget(ml::DrPixelColorTargetType_PackedDepth);
	WorkInfo.PackedDepthCopyTarget = ActiveView->PackedDepthCopyTarget;
	WorkInfo.DownLinearDepthTarget = ActiveView->PostManager->GetDownLinearDepthTarget();
	WorkInfo.ResponsiveAAMaskTarget = PostParams.bTMAA ? GetColorTarget(ml::DrPixelColorTargetType_ResponsiveAAMask) : nullptr;
	WorkInfo.EffectCaptureTarget = ActiveView->PostManager->GetGlassRefractionTarget();
	WorkInfo.EffectColorTarget = GetEffectColorTarget();
	WorkInfo.EffectBloomTarget = GetEffectBloomTarget();
	WorkInfo.DepthStencilTarget = GetDepthStencilTarget();
	WorkInfo.DownDepthTarget = GetDownDepthTarget();

	for (uint32 i = 0; i < ml::SCACHE_SHADOWMAP_TABLE_COUNT; ++i)
	{
		WorkInfo.ShadowMapDepthTarget[i] = ShadowCacheManager->GetDepthTarget(i);
		WorkInfo.ShadowMapMatrix[i] = ShadowCacheManager->GetShadowTextureMatrix(i);
		WorkInfo.ShadowMapDepthBias[i] = ShadowCacheManager->GetDepthBias(i);
	}

	WorkInfo.CoverMapDepthTarget = ShadowCacheManager->GetDepthTarget(ml::SCACHE_COVER_MAP_TABLE);
	WorkInfo.CoverMapMatrix = ShadowCacheManager->GetShadowTextureMatrix(ml::SCACHE_COVER_MAP_TABLE);
	WorkInfo.CoverMapDepthBias = PostParams.CoverMapDepthBias;

	WorkInfo.BloomTarget = GetColorTarget(ml::DrPixelColorTargetType_Bloom);
	WorkInfo.TonemapExposure = ActiveView->TonemapExposure;

	ml::DrPixelPostObjCubeMapIBL& CubeMapIBL = ActiveView->PostManager->GetCubeMapIBL();

	mm::Mem::CopyN(WorkInfo.SHMatrices, CubeMapIBL.GetSHMatrices(), 3);

	cloud::ObjParams& CloudParams = DrawManager->GetCloudManager().GetObjManager().GetParams();

	WorkInfo.CloudPlaneColor1 = CloudParams.Plane.Color1;
	WorkInfo.CloudPlaneColor2 = CloudParams.Plane.Color2;
}

void ml::DrPixelManager::EndUpdateView()
{
	ActiveView->PostManager->EndUpdateView();

	if (ActiveViewIndex == 0)
	{
		ActiveView->PostManager->SetRenderDownDepth();
	}

	if (DrawManager->GetModelManager().GetRenderInfo().bRefraction)
	{
		ActiveView->PostManager->SetRenderRefraction();
	}

	ActiveView->ShadowManager->EndUpdateView();
}

void ml::DrPixelManager::BeginRenderView()
{
	ActiveView->PostManager->BeginRenderView();

	if (ActiveView->OutputTarget)
	{
		const ml::DrRenderView& RenderView = DrawManager->GetView();

		if (RenderView.bClear)
		{
			ActiveView->OutputTarget->ClearColor(RenderView.ClearColor.V);
		}
		else
		{
			ActiveView->OutputTarget->ClearColor(ml::DeviceGraphics::Get().GetClearColor().V);
		}
	}

	GetColorTarget(ml::DrPixelColorTargetType_Color)->ClearColor(mm::Col4::Transparent.V);
	GetColorTarget(ml::DrPixelColorTargetType_Etc)->ClearColor(mm::Col4::Transparent.V);
	GetColorTarget(ml::DrPixelColorTargetType_NormalsAO)->ClearColor(mm::Col4(0.5f, 0.5f, 1, 1).V);
	GetColorTarget(ml::DrPixelColorTargetType_Velocity)->ClearColor(mm::Col4(0, 0, 0, 1).V);
	GetColorTarget(ml::DrPixelColorTargetType_PackedDepth)->ClearColor(mm::Col4(1, 1, 1, 0).V);
	GetColorTarget(ml::DrPixelColorTargetType_SpecularColor)->ClearColor(mm::Col4::Transparent.V);
	GetColorTarget(ml::DrPixelColorTargetType_ResponsiveAAMask)->ClearColor(mm::Col4::Transparent.V);
	GetThicknessTarget()->ClearColor(mm::Col4(ml::PACKED_DEPTH_MAX, 0, 0, 0).V);
	GetEffectColorTarget()->ClearColor(mm::Col4::Black.V);
	GetEffectBloomTarget()->ClearColor(mm::Col4::Transparent.V);

	GetDepthStencilTarget()->ClearDepthStencil(1.0f, 0);
	GetDownDepthTarget()->ClearDepthStencil(1.0f, 0);

	ActiveView->LDRColorBufferTarget = ActiveView->TonemapTarget->IsInitialized() ? ActiveView->TonemapTarget : GetColorTarget(ml::DrPixelColorTargetType_Etc);
	ActiveView->HDRColorBufferTarget = GetColorTarget(ml::DrPixelColorTargetType_HDR);
	ActiveView->ActiveColorBufferTarget = ActiveView->HDRColorBufferTarget;
}

void ml::DrPixelManager::EndRenderView()
{
	if (ActiveView->OutputTarget)
	{
		grlib::State::BarrierColorRead(ActiveView->OutputTarget);
	}
	else
	{
		grlib::State::BarrierColorRead(grlib::State::GetMainColorTarget());
	}
}

void ml::DrPixelManager::BeginRenderOcclusion(bool bInFullResDepth)
{
	ActiveRenderMode = ml::DrPixelRenderMode_None;

	if (bInFullResDepth)
	{
		grlib::State::SetDepthStencilTargetOnly(GetDepthStencilTarget(), false);
	}
	else
	{
		grlib::State::SetDepthStencilTargetOnly(ActiveView->DownDepthTarget, true);
	}

	QueryManager->Begin();
}

void ml::DrPixelManager::EndRenderOcclusion()
{
	QueryManager->End();
}

void ml::DrPixelManager::BeginRenderQuery(bool bInFullResDepth)
{
	ActiveRenderMode = ml::DrPixelRenderMode_None;

	if (bInFullResDepth)
	{
		grlib::State::SetDepthStencilTargetOnly(GetDepthStencilTarget(), false);
	}
	else
	{
		grlib::State::SetDepthStencilTargetOnly(ActiveView->DownDepthTarget, true);
	}

	grlib::State::SetCullModeOff();
	grlib::State::SetColorWrite(false);
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilStateOff();
}

void ml::DrPixelManager::EndRenderQuery()
{
	grlib::State::SetColorWrite(true);
}

void ml::DrPixelManager::BeginRenderRefraction()
{
	DrawManager->GetAPCache().Begin();

	SetRefractionRenderTarget();

	ActiveView->PostManager->RenderRefractionBegin();
}

void ml::DrPixelManager::EndRenderRefraction()
{
	ActiveView->PostManager->RenderRefractionEnd();

	EndRefractionRenderTarget();
}

void ml::DrPixelManager::RenderFirst()
{
	ActiveView->PostManager->RenderFirst();

	if (ActiveViewIndex == 0)
	{
		ShadowCacheManager->Render();
	}
}

void ml::DrPixelManager::RenderLast()
{
	ActiveView->PostManager->RenderLast();

	RenderDebug();

	ActiveView->DeferredManager->RenderDebug();
	ActiveView->PostManager->GetShadowRaytrace().RenderDebug();
	ActiveView->PostManager->GetSSR().RenderDebug();
}

void ml::DrPixelManager::RenderDeferredFirst()
{
	ActiveView->PostManager->RenderDeferredFirst();
	DrawManager->GetShaderManager().GetLightManager().GetGlobalIBL().Render();
	ActiveView->DeferredManager->RenderSunShadow();
	ActiveView->PostManager->RenderTemporalIBL();
	ActiveView->DeferredManager->RenderDeferredFirst();
}

void ml::DrPixelManager::RenderDeferredLast()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.bTonemap)
	{
		grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Bloom));
	}

	ActiveView->DeferredManager->RenderDeferredLast();
}

void ml::DrPixelManager::RenderDownColor()
{
	GRL_DRAW_SCOPE("Color downscale");

	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Color));

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::State::SetColorTargetOnly(GetColorTarget(ml::DrPixelColorTargetType_DownColor), true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_downScale);

	Shader.SetDeclarationByName("OUTPUT_NUM", 1);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint32 RenderWidth = DrawManager->GetView().RenderWidth;
		uint32 RenderHeight = DrawManager->GetView().RenderHeight;

		UniformUtil.SetValueVec4("gScal", 1.0f - (1.0f / RenderWidth), 1.0f - (1.0f / RenderHeight), 0.5f / RenderWidth, 0.5f / RenderHeight);
		UniformUtil.EndUniformBlock();
	}

	uint32 ColorTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(GetColorTarget(ml::DrPixelColorTargetType_Color), ColorTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_DownColor));
}

void ml::DrPixelManager::RenderSkydome()
{
	ActiveView->PostManager->RenderSkydome();
}

void ml::DrPixelManager::RenderGodRay()
{
	ActiveView->PostManager->RenderGodRay();
}

void ml::DrPixelManager::RenderOffscreenAlpha()
{
	GRL_DRAW_SCOPE("Offscreen alpha");

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::State::CopyColorTarget(ActiveView->OutputTarget, ActiveView->OutputCopyTarget);
	grlib::State::SetColorTargetOnly(ActiveView->OutputTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_offScreeAlpha);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (grlib::BufferWriter Writer = UniformUtil.BeginUniformBlock())
	{
		Writer.Vec4(ActiveView->TonemapExposure, 0.0f, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 Input1TexLocation = Program->GetTextureLocation("s0");
	uint32 Input2TexLocation = Program->GetTextureLocation("s1");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(ActiveView->ActiveColorBufferTarget, Input1TexLocation);
	APCache.SetTexture(ActiveView->OutputCopyTarget, Input2TexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();
}

void ml::DrPixelManager::RenderCapture(grlib::ColorTarget* InTarget, uint32 InWidth, uint32 InHeight)
{
	GRL_DRAW_SCOPE("Capture");

	if (not InTarget->IsInitialized() or InTarget->GetWidth() != InWidth or InTarget->GetHeight() != InHeight)
	{
		InTarget->InitializeColorTarget(InWidth, InHeight, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	}

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::State::BarrierColorRead(grlib::State::GetMainColorTarget());
	grlib::State::SetColorTargetOnly(InTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_pixelScl);

	Shader.SetDeclarationByName("PIXL_TYPE", 1);
	Shader.SetDeclarationByName("MRT_NUM", 1);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint32 RenderWidth = DrawManager->GetView().RenderWidth;
		uint32 RenderHeight = DrawManager->GetView().RenderHeight;

		UniformUtil.SetValueVec4("gScal", 1.0f - (1.0f / RenderWidth), 1.0f - (1.0f / RenderHeight), 0.5f / RenderWidth, 0.5f / RenderHeight);
		UniformUtil.EndUniformBlock();
	}

	uint32 ColorTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(grlib::State::GetMainColorTarget(), ColorTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(InTarget);
	grlib::State::SetMainColorTarget();
}

void ml::DrPixelManager::RenderTonemap(bool bInUpscale, bool bInSRGB)
{
	GRL_DRAW_SCOPE("Tonemap");

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();

	if (bInUpscale)
	{
		grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Always);
	}
	else
	{
		grlib::State::SetDepthStateOff();
	}

	grlib::State::SetStencilStateOff();

	grlib::Texture* DownLinearDepthTexture = GetPostManager().GetDownLinearDepthTarget();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = bInSRGB
		? ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_pixelGamma)
		: ShaderDataManager.GetPostShader(ml::DrShdDataPostType_toneLum);

	Shader.SetDeclarationByName("PIXL_TYPE", bInUpscale ? 2 : 1);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (grlib::BufferWriter Writer = UniformUtil.BeginUniformBlock())
	{
		const mm::Mat44 ProjMatrix = DrawManager->GetCalcManager().GetViewManager().GetProjMatrix();

		Writer.Vec4(ActiveView->TonemapExposure, ProjMatrix.F.Z, ProjMatrix.O.Z, 0.0f);

		if (bInUpscale)
		{
			uint16 ColorWidth = ActiveView->ActiveColorBufferTarget->GetWidth();
			uint16 ColorHeight = ActiveView->ActiveColorBufferTarget->GetHeight();

			Writer.Vec4(1.0f - (1.0f / ColorWidth), 1.0f - (1.0f / ColorHeight), 0.5f / ColorWidth, 0.5f / ColorHeight);

			uint16 DepthWidth = DownLinearDepthTexture->GetWidth();
			uint16 DepthHeight = DownLinearDepthTexture->GetHeight();

			Writer.Vec4(1.0f - (1.0f / DepthWidth), 1.0f - (1.0f / DepthHeight), 0.5f / DepthWidth, 0.5f / DepthHeight);
		}
		else
		{
			Writer.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
		}

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, bInUpscale ? ml::DrAPTextureFilter_Linear : ml::DrAPTextureFilter_Point);
	APCache.SetTexture(ActiveView->ActiveColorBufferTarget, InputTexLocation);

	if (bInUpscale)
	{
		uint32 DepthTexLocation = Program->GetTextureLocation("dep");

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
		APCache.SetTexture(DownLinearDepthTexture, DepthTexLocation);
	}

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();
}

void ml::DrPixelManager::RenderHDROutput(grlib::ColorTarget* InTexture, grlib::ColorTarget* InOutputTarget)
{
	GRL_DRAW_SCOPE("HDR output");

	grlib::State::BarrierColorRead(InTexture);
	grlib::State::SetColorTargetOnly(InOutputTarget, true);
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetColorWrite(true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_HdrOutput);

	APCache.Begin();
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueVec4("gParm", GetHDRPaperWhite(), GetHDRPeakRatio(), 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 TexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(InTexture, TexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();
}

void ml::DrPixelManager::RenderDebug()
{
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;
	uint16 SplitRenderWidth = RenderWidth / 3;
	uint16 SplitRenderHeight = RenderHeight / 3;

	switch (DrawManager->GetDebugRenderMode())
	{
		case ml::DrDebugRenderMode_GBufferOverview:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Color), 0, 0, SplitRenderWidth, SplitRenderHeight);
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Color), SplitRenderWidth, 0, SplitRenderWidth, SplitRenderHeight, 0x8, true);
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Etc), SplitRenderWidth * 2, 0, SplitRenderWidth, SplitRenderHeight, 0x1, true);
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Etc), 0, SplitRenderHeight, SplitRenderWidth, SplitRenderHeight, 0x2, true);
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Etc), SplitRenderWidth, SplitRenderHeight, SplitRenderWidth, SplitRenderHeight, 0x4, true);
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Etc), SplitRenderWidth * 2, SplitRenderHeight, SplitRenderWidth, SplitRenderHeight, 0x8, true);
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_NormalsAO), 0, SplitRenderHeight * 2, SplitRenderWidth, SplitRenderHeight, 0x3);
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_NormalsAO), SplitRenderWidth, SplitRenderHeight * 2, SplitRenderWidth, SplitRenderHeight, 0x4, true);
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_SpecularColor), SplitRenderWidth * 2, SplitRenderHeight * 2, SplitRenderWidth, SplitRenderHeight);
			break;
		case ml::DrDebugRenderMode_GBufferAlbedo:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Color), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_GBufferNormals:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_NormalsAO), 0, 0, RenderWidth, RenderHeight, 0x3);
			break;
		case ml::DrDebugRenderMode_GBufferEtc:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Etc), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_GBufferAO:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_NormalsAO), 0, 0, RenderWidth, RenderHeight, 0x4, true);
			break;
		case ml::DrDebugRenderMode_GBufferSpecular:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_SpecularColor), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_GBufferVelocity:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Velocity), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_GBufferVelocityWeight:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_VelocityWeight), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_GBufferPackedDepth:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_PackedDepth), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_GBufferPackedDepthTemporal:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_PackedDepth_Temporal), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_GBufferBloom:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Bloom), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_GBufferVolume:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_Volume), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_DiffuseIBL:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_DiffuseIBLTemporal:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL_Temporal), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_SpecularIBL:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_SpecularIBLTemporal:
			RenderDebug(GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL_Temporal), 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_Depth:
			RenderDebug(GetDepthStencilTarget(), 0, 0, RenderWidth, RenderHeight, 0x1, true);
			break;
		case ml::DrDebugRenderMode_Hdr:
			RenderDebugHdr();
			break;
	}
}

void ml::DrPixelManager::RenderDebugHdr()
{
	GRL_DRAW_SCOPE("HDR debug");

	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_HdrDebug);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueVec4("gParm", GetTonemapExposure(), 1.0f / DrawManager->GetGamma(), 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 TexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(GetActiveColorBufferTarget(), TexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();
}

void ml::DrPixelManager::RenderDebug(grlib::Texture* InTexture, uint32 InX, uint32 InY, uint32 InWidth, uint32 InHeight, uint32 ChannelMask, bool bInCombine, bool bInExposure, float InAlpha, bool bInPointFilter)
{
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	if (InAlpha != 1.0f)
	{
		grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	}
	else
	{
		grlib::State::SetBlendStateOff();
	}

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetDebugShader(ml::DrShdDataDebugType_simpleTexture2D);

	if (bInCombine)
	{
		Shader.SetDeclarationByName("MUL_SAMPLE", 3);
	}
	else if (ChannelMask or bInExposure or InAlpha != 1.0f)
	{
		Shader.SetDeclarationByName("MUL_SAMPLE", 2);
	}
	else
	{
		Shader.SetDeclarationByName("MUL_SAMPLE", 1);
	}

	Shader.SetDeclarationByName("TEX_TYPE", 1);
	Shader.SetDeclarationByName("DEGAMMA", 2);
	Shader.SetDeclarationByName("OUT_ALPHA", (InAlpha != 1.0f) ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Channels[4];
		float TargetWidth = DrawManager->GetView().RenderWidth;
		float TargetHeight = DrawManager->GetView().RenderHeight;
		float ScaleX = InWidth / TargetWidth;
		float ScaleY = InHeight / TargetHeight;

		Channels[0] = 1.0f;
		Channels[1] = 1.0f;
		Channels[2] = 1.0f;
		Channels[3] = 1.0f;

		if (not bInCombine)
		{
			if (bInExposure)
			{
				Channels[0] = ActiveView->TonemapExposure;
				Channels[1] = ActiveView->TonemapExposure;
				Channels[2] = ActiveView->TonemapExposure;
			}

			Channels[3] = InAlpha;
		}

		for (uint32 i = 0; i < 4; ++i)
		{
			if (not mm::Bit::Test(ChannelMask, i))
			{
				Channels[i] = 0.0f;
			}
		}

		UniformUtil.SetValueVec4("gMul", ScaleX, ScaleY, 1.0f, 1.0f);
		UniformUtil.SetValueVec4("gOfs", ((InX / TargetWidth) * 2.0f) - (1.0f - ScaleX), (1.0f - ScaleY) - ((InY / TargetHeight) * 2.0f), 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gUvOfs", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueFloatArray("mulparm", Channels);

		UniformUtil.EndUniformBlock();
	}

	uint32 TexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, bInPointFilter ? ml::DrAPTextureFilter_Point : ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(InTexture, TexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();
}

void ml::DrPixelManager::ResizeView(ml::DrViewResizeState InState)
{
	uint16 OutputWidth = DrawManager->GetView().OutputWidth;
	uint16 OutputHeight = DrawManager->GetView().OutputHeight;
	grlib::Format OutputFormat = DrawManager->GetView().bHDR ? grlib::Format_RGBA16F : grlib::Format_RGBA8;

	InitializeTargets(InState);

	ActiveView->PostManager->InitializeTargets(InState);
	ActiveView->DeferredManager->InitializeTargets(InState);

	if (InState != ml::DrViewResizeState_Odd)
	{
		if (ActiveView->OutputTarget)
		{
			if (ActiveView->OutputTarget->GetWidth() != OutputWidth or ActiveView->OutputTarget->GetHeight() != OutputHeight or ActiveView->OutputTarget->GetFormat() != OutputFormat)
			{
				ActiveView->OutputTarget->InitializeColorTarget(OutputWidth, OutputHeight, OutputFormat, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear | grlib::TextureUsageFlag_Copy);
				ActiveView->OutputTarget->SetDebugName("Output");

				ActiveView->OutputCopyTarget->InitializeColorTarget(OutputWidth, OutputHeight, OutputFormat, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
				ActiveView->OutputCopyTarget->SetDebugName("Output copy");
			}
		}
	}
}

void ml::DrPixelManager::AddView(uint8 InViewIndex)
{
	const ml::DrRenderView& RenderView = DrawManager->GetView(InViewIndex);
	ml::DrPixelManagerView& View = Views[InViewIndex];

	ActiveView = &View;
	ActiveViewIndex = InViewIndex;

	if (InViewIndex != 0)
	{
		ml::DrPostParams& PostParams = DrawManager->GetPostParams(InViewIndex);

		PostParams.RenderScale = mm::Vec2::One;
		PostParams.bTonemap = true;
		PostParams.bSkyRender = false;
		PostParams.bGodRay = false;
		PostParams.bBloom = true;
		PostParams.bShadowCharacter = true;
		PostParams.bIBLShadowHalfRes = false;
		PostParams.bIBLShadowTemporal = false;
	}

	SetTonemapStrength(1.0f, 1.0f, 0.0f);

	View.Flags.Clear();
	View.Flags.Set(ml::DrPixelManagerViewFlag_Active);

	if (RenderView.Flags.Test(ml::DrRenderViewFlag_OffscreenAlpha))
	{
		View.Flags.Set(ml::DrPixelManagerViewFlag_OffscreenAlpha);
	}

	if (InViewIndex != 0)
	{
		View.OutputTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
		View.OutputTarget->InitializeColorTarget(RenderView.OutputWidth, RenderView.OutputHeight, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear | grlib::TextureUsageFlag_Copy);
		View.OutputTarget->SetDebugName("Output");

		View.OutputCopyTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
		View.OutputCopyTarget->InitializeColorTarget(RenderView.OutputWidth, RenderView.OutputHeight, grlib::Format_RGBA8, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
		View.OutputCopyTarget->SetDebugName("Output copy");
	}
	else
	{
		View.OutputTarget = nullptr;
		View.OutputCopyTarget = nullptr;
	}

	for (uint32 i = 0; i < ml::DrPixelColorTargetType_COUNT; ++i)
	{
		ml::DrPixelColorTargetType ColorTargetType = ml::DrPixelColorTargetType(i);

		View.ColorTargets_Dbl[i][0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));

		if (IsDoubleBufferColorTarget(ColorTargetType))
		{
			View.ColorTargets_Dbl[i][1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
		}
	}

	View.PackedDepthCopyTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.ThicknessTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.EffectColorTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.EffectBloomTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.TonemapTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.DepthStencilTarget_Dbl[0] = mm::New<grlib::DepthStencilTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.DepthStencilTarget_Dbl[1] = mm::New<grlib::DepthStencilTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.DownDepthTarget = mm::New<grlib::DepthStencilTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.UnbranchToDepthMaterialsTarget = mm::New<grlib::DepthStencilTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.UnbranchToDepthTargets[0] = mm::New<grlib::DepthStencilTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.UnbranchToDepthTargets[1] = mm::New<grlib::DepthStencilTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.UnbranchToDepthTargets[2] = mm::New<grlib::DepthStencilTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.GlobalIBLFadeTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	View.GlobalIBLIndexTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));

	View.ShadowManager = mm::New<ml::DrPixelShadowManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), DrawManager, this);
	View.PostManager = mm::New<ml::DrPixelPostManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), DrawManager, this);
	View.DeferredManager = mm::New<ml::DrPixelDeferredManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), DrawManager, this);
}

void ml::DrPixelManager::RemoveView(uint8 InViewIndex)
{
	ml::DrPixelManagerView& View = Views[InViewIndex];

	SetActiveView(InViewIndex);

	for (uint32 j = 0; j < ml::DrPixelColorTargetType_COUNT; ++j)
	{
		mm::SafeDelete(DrawManager->GetSysMem(), View.ColorTargets_Dbl[j][0]);
		mm::SafeDelete(DrawManager->GetSysMem(), View.ColorTargets_Dbl[j][1]);
	}

	mm::SafeDelete(DrawManager->GetSysMem(), View.DepthStencilTarget_Dbl[0]);
	mm::SafeDelete(DrawManager->GetSysMem(), View.DepthStencilTarget_Dbl[1]);
	mm::SafeDelete(DrawManager->GetSysMem(), View.DownDepthTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.UnbranchToDepthMaterialsTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.UnbranchToDepthTargets[0]);
	mm::SafeDelete(DrawManager->GetSysMem(), View.UnbranchToDepthTargets[1]);
	mm::SafeDelete(DrawManager->GetSysMem(), View.UnbranchToDepthTargets[2]);
	mm::SafeDelete(DrawManager->GetSysMem(), View.ThicknessTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.EffectColorTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.EffectBloomTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.TonemapTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.GlobalIBLFadeTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.GlobalIBLIndexTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.OutputTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.OutputCopyTarget);
	mm::SafeDelete(DrawManager->GetSysMem(), View.PackedDepthCopyTarget);

	mm::SafeDelete(DrawManager->GetSysMem(), View.ShadowManager);
	mm::SafeDelete(DrawManager->GetSysMem(), View.PostManager);
	mm::SafeDelete(DrawManager->GetSysMem(), View.DeferredManager);

	View = ml::DrPixelManagerView();
}

void ml::DrPixelManager::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	uint16 Width = DrawManager->GetView().RenderWidth;
	uint16 Height = DrawManager->GetView().RenderHeight;
	uint16 IBLWidth = Width;
	uint16 IBLHeight = Height;

	if (PostParams.bIBLShadowHalfRes)
	{
		IBLWidth /= 2;
		IBLHeight /= 2;
	}

	for (uint32 i = 0; i < ml::DrPixelColorTargetType_COUNT; ++i)
	{
		const ColorTargetInfo& TargetInfo = ColorTargets[i];
		grlib::Format Format = TargetInfo.Format;
		grlib::TextureUsageFlags UsageFlags = grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | TargetInfo.UsageFlags;
		uint16 ScaledWidth = Width / TargetInfo.InvScale;
		uint16 ScaledHeight = Height / TargetInfo.InvScale;

		switch (i)
		{
			case ml::DrPixelColorTargetType_DiffuseIBL:
			case ml::DrPixelColorTargetType_DiffuseIBL_Temporal:
			case ml::DrPixelColorTargetType_SpecularIBL:
			case ml::DrPixelColorTargetType_SpecularIBL_Temporal:
				ScaledWidth = IBLWidth;
				ScaledHeight = IBLHeight;
				break;
		}

		if (InState == ml::DrViewResizeState_Both)
		{
			ActiveView->ColorTargets_Dbl[i][0]->InitializeColorTarget(ScaledWidth, ScaledHeight, Format, UsageFlags);
			ActiveView->ColorTargets_Dbl[i][0]->SetDebugName(TargetInfo.Name);

			if (TargetInfo.bDoubleBuffered)
			{
				ActiveView->ColorTargets_Dbl[i][1]->InitializeColorTarget(ScaledWidth, ScaledHeight, Format, UsageFlags);
				ActiveView->ColorTargets_Dbl[i][1]->SetDebugName(TargetInfo.Name);
			}
		}
		else
		{
			if (TargetInfo.bDoubleBuffered)
			{
				ActiveView->ColorTargets_Dbl[i][ml::DrDblNow]->InitializeColorTarget(ScaledWidth, ScaledHeight, Format, UsageFlags);
				ActiveView->ColorTargets_Dbl[i][ml::DrDblNow]->SetDebugName(TargetInfo.Name);
			}
			else if (InState == ml::DrViewResizeState_Even)
			{
				ActiveView->ColorTargets_Dbl[i][0]->InitializeColorTarget(ScaledWidth, ScaledHeight, Format, UsageFlags);
				ActiveView->ColorTargets_Dbl[i][0]->SetDebugName(TargetInfo.Name);
			}
		}
	}

	if (InState == ml::DrViewResizeState_Both)
	{
		ActiveView->DepthStencilTarget_Dbl[0]->InitializeDepthStencil(Width, Height, grlib::Format_DEPTH24_STENCIL8, true, grlib::TextureUsageFlag_DepthStencilTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		ActiveView->DepthStencilTarget_Dbl[1]->InitializeDepthStencil(Width, Height, grlib::Format_DEPTH24_STENCIL8, true, grlib::TextureUsageFlag_DepthStencilTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		ActiveView->DepthStencilTarget_Dbl[0]->SetDebugName("Depth");
		ActiveView->DepthStencilTarget_Dbl[1]->SetDebugName("Depth");
	}
	else
	{
		ActiveView->DepthStencilTarget_Dbl[ml::DrDblNow]->InitializeDepthStencil(Width, Height, grlib::Format_DEPTH24_STENCIL8, true, grlib::TextureUsageFlag_DepthStencilTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		ActiveView->DepthStencilTarget_Dbl[ml::DrDblNow]->SetDebugName("Depth");
	}

	if (InState != ml::DrViewResizeState_Odd)
	{
		grlib::ColorTarget* PackedDepthTarget = GetColorTarget(ml::DrPixelColorTargetType_PackedDepth);

		ActiveView->PackedDepthCopyTarget->InitializeColorTarget(PackedDepthTarget->GetWidth(), PackedDepthTarget->GetHeight(), PackedDepthTarget->GetFormat(), grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
		ActiveView->PackedDepthCopyTarget->SetDebugName("Packed depth copy");

		ActiveView->ThicknessTarget->InitializeColorTarget(Width, Height, grlib::Format_R32F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		ActiveView->ThicknessTarget->SetDebugName("Thickness");

		uint16 HalfWidth = Width / 2;
		uint16 HalfHeight = Height / 2;
		uint16 QuarterWidth = Width / 4;
		uint16 QuarterHeight = Height / 4;

		ActiveView->EffectColorTarget->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		ActiveView->EffectColorTarget->SetDebugName("Effect color");

		ActiveView->EffectBloomTarget->InitializeColorTarget(HalfWidth, HalfHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		ActiveView->EffectBloomTarget->SetDebugName("Effect bloom");

		const ml::DrRenderView& RenderView = DrawManager->GetView();

		if (RenderView.bHDR or RenderView.bUpscale)
		{
			uint16 TonemapWidth = RenderView.bUpscale ? RenderView.OutputWidth : Width;
			uint16 TonemapHeight = RenderView.bUpscale ? RenderView.OutputHeight : Height;

			ActiveView->TonemapTarget->InitializeColorTarget(TonemapWidth, TonemapHeight, RenderView.bHDR ? grlib::Format_RGBA16F : grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
			ActiveView->TonemapTarget->SetDebugName("Tonemap");
		}
		else
		{
			ActiveView->TonemapTarget->Finalize();
		}

		ActiveView->DownDepthTarget->InitializeDepthStencil(HalfWidth, HalfHeight, grlib::Format_DEPTH24_STENCIL8, false, grlib::TextureUsageFlag_DepthStencilTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		ActiveView->DownDepthTarget->SetDebugName("Down depth");

		ActiveView->UnbranchToDepthMaterialsTarget->InitializeDepthStencil(Width, Height, grlib::Format_DEPTH16, false, grlib::TextureUsageFlag_DepthStencilTarget);
		ActiveView->UnbranchToDepthMaterialsTarget->SetDebugName("Unbranch to depth (materials)");

		ActiveView->UnbranchToDepthTargets[0]->InitializeDepthStencil(Width, Height, grlib::Format_DEPTH16, false, grlib::TextureUsageFlag_DepthStencilTarget);
		ActiveView->UnbranchToDepthTargets[0]->SetDebugName("Unbranch to depth");

		ActiveView->UnbranchToDepthTargets[1]->InitializeDepthStencil(HalfWidth, HalfHeight, grlib::Format_DEPTH16, false, grlib::TextureUsageFlag_DepthStencilTarget);
		ActiveView->UnbranchToDepthTargets[1]->SetDebugName("Unbranch to depth half");

		ActiveView->UnbranchToDepthTargets[2]->InitializeDepthStencil(QuarterWidth, QuarterHeight, grlib::Format_DEPTH16, false, grlib::TextureUsageFlag_DepthStencilTarget);
		ActiveView->UnbranchToDepthTargets[2]->SetDebugName("Unbranch to depth quarter");

		ActiveView->GlobalIBLFadeTarget->InitializeColorTarget(IBLWidth, IBLHeight, grlib::Format_RG32UI, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		ActiveView->GlobalIBLFadeTarget->SetDebugName("Global IBL fade");

		ActiveView->GlobalIBLIndexTarget->InitializeColorTarget(IBLWidth, IBLHeight, grlib::Format_R32UI, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Clear);
		ActiveView->GlobalIBLIndexTarget->SetDebugName("Global IBL indices");
	}
}

ml::DrOccQueryManager& ml::DrPixelManager::GetQueryManager() const
{
	return *QueryManager;
}

ml::DrPixelShadowCacheManager& ml::DrPixelManager::GetShadowCacheManager() const
{
	return *ShadowCacheManager;
}

ml::DrPixelPostManager& ml::DrPixelManager::GetPostManager(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *ActiveView->PostManager;
	}
	else
	{
		return *Views[InViewIndex].PostManager;
	}
}

ml::DrPixelDeferredManager& ml::DrPixelManager::GetDeferredManager(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *ActiveView->DeferredManager;
	}
	else
	{
		return *Views[InViewIndex].DeferredManager;
	}
}

ml::DrPixelShadowManager& ml::DrPixelManager::GetShadowManager(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *ActiveView->ShadowManager;
	}
	else
	{
		return *Views[InViewIndex].ShadowManager;
	}
}

grlib::ColorTarget* ml::DrPixelManager::GetOutputTarget(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return ActiveView->OutputTarget;
	}
	else
	{
		return Views[InViewIndex].OutputTarget;
	}
}

grlib::ColorTarget* ml::DrPixelManager::GetColorTarget(ml::DrPixelColorTargetType InColorTargetType, bool bInOld)
{
	if (IsDoubleBufferColorTarget(InColorTargetType))
	{
		return ActiveView->ColorTargets_Dbl[InColorTargetType][bInOld ? ml::DrDblNext : ml::DrDblNow];
	}
	else
	{
		MM_ASSERT(not bInOld);

		return ActiveView->ColorTargets_Dbl[InColorTargetType][0];
	}
}

grlib::ColorTarget* ml::DrPixelManager::GetDiffuseIBLTarget()
{
	if (DrawManager->GetPostParams().bIBLShadowTemporal)
	{
		return GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL_Temporal);
	}
	else
	{
		return GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL);
	}
}

grlib::ColorTarget* ml::DrPixelManager::GetSpecularIBLTarget()
{
	if (DrawManager->GetPostParams().bIBLShadowTemporal)
	{
		return GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL_Temporal);
	}
	else
	{
		return GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL);
	}
}

grlib::ColorTarget* ml::DrPixelManager::GetThicknessTarget()
{
	return ActiveView->ThicknessTarget;
}

grlib::ColorTarget* ml::DrPixelManager::GetEffectColorTarget()
{
	return ActiveView->EffectColorTarget;
}

grlib::ColorTarget* ml::DrPixelManager::GetEffectBloomTarget()
{
	return ActiveView->EffectBloomTarget;
}

grlib::ColorTarget* ml::DrPixelManager::GetGlobalIBLFadeTarget()
{
	return ActiveView->GlobalIBLFadeTarget;
}

grlib::ColorTarget* ml::DrPixelManager::GetGlobalIBLIndexTarget()
{
	return ActiveView->GlobalIBLIndexTarget;
}

grlib::DepthStencilTarget* ml::DrPixelManager::GetDepthStencilTarget(bool bInOld)
{
	return ActiveView->DepthStencilTarget_Dbl[bInOld ? ml::DrDblNext : ml::DrDblNow];
}

grlib::DepthStencilTarget* ml::DrPixelManager::GetDownDepthTarget()
{
	return ActiveView->DownDepthTarget;
}

grlib::DepthStencilTarget* ml::DrPixelManager::GetUnbranchToDepthMaterialsTarget()
{
	return ActiveView->UnbranchToDepthMaterialsTarget;
}

grlib::DepthStencilTarget* ml::DrPixelManager::GetUnbranchToDepthTarget(uint8 InScaleLevel)
{
	return ActiveView->UnbranchToDepthTargets[InScaleLevel];
}

grlib::Texture* ml::DrPixelManager::GetOneTexture()
{
	return OneTexture;
}

grlib::Texture* ml::DrPixelManager::GetZeroTexture()
{
	return ZeroTexture;
}

bool ml::DrPixelManager::IsDoubleBufferColorTarget(ml::DrPixelColorTargetType InColorTargetType)
{
	return ColorTargets[InColorTargetType].bDoubleBuffered;
}

grlib::ColorTarget* ml::DrPixelManager::GetActiveColorBufferTarget()
{
	return ActiveView->ActiveColorBufferTarget;
}

grlib::ColorTarget* ml::DrPixelManager::GetInactiveColorBufferTarget()
{
	if (ActiveView->ActiveColorBufferTarget == ActiveView->HDRColorBufferTarget)
	{
		return ActiveView->LDRColorBufferTarget;
	}
	else
	{
		return ActiveView->HDRColorBufferTarget;
	}
}

float ml::DrPixelManager::GetHDRPaperWhite() const
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams(0);
	float PaperWhite = PostParams.HDRPaperWhite;

	if (not PostParams.bHDRAuto and PaperWhite > 0.0f)
	{
		return PaperWhite;
	}

	return grlib::Display::Get().GetSDRWhiteLevel();
}

float ml::DrPixelManager::GetHDRPeakRatio() const
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams(0);
	float PeakLuminance = PostParams.HDRPeakLuminance;

	if (PostParams.bHDRAuto or PeakLuminance <= 0.0f)
	{
		PeakLuminance = grlib::Display::Get().GetPeakLuminance();
	}

	return mm::Math::Max(PeakLuminance / GetHDRPaperWhite(), 1.0f);
}

bool ml::DrPixelManager::IsOffscreenAlpha() const
{
	return ActiveView->Flags.Test(ml::DrPixelManagerViewFlag_OffscreenAlpha);
}

float ml::DrPixelManager::GetGamma() const
{
	return Gamma;
}

float ml::DrPixelManager::GetTonemapExposure() const
{
	return ActiveView->TonemapExposure;
}

float ml::DrPixelManager::GetTonemapBloomStrength() const
{
	return ActiveView->TonemapBloomStrength;
}

float ml::DrPixelManager::GetTonemapAvgLuminance() const
{
	return ActiveView->TonemapAvgLuminance;
}

float ml::DrPixelManager::GetTonemapAvgLuminanceMin() const
{
	return ActiveView->TonemapAvgLuminanceMin;
}

float ml::DrPixelManager::GetTonemapAvgLuminanceMax() const
{
	return ActiveView->TonemapAvgLuminanceMax;
}

float ml::DrPixelManager::GetBloomEmissiveStrength() const
{
	return ActiveView->BloomEmissiveStrength;
}

void ml::DrPixelManager::SetRenderViewport()
{
	const ml::DrRenderView& View = DrawManager->GetView();

	grlib::Viewport Viewport;

	Viewport.X = 0;
	Viewport.Y = 0;
	Viewport.Width = View.RenderWidth;
	Viewport.Height = View.RenderHeight;

	grlib::State::SetViewport(Viewport);
}

void ml::DrPixelManager::SetOutputViewport()
{
	const ml::DrRenderView& View = DrawManager->GetView();

	grlib::Viewport Viewport;

	Viewport.X = 0;
	Viewport.Y = 0;
	Viewport.Width = View.OutputWidth;
	Viewport.Height = View.OutputHeight;

	grlib::State::SetViewport(Viewport);
}

void ml::DrPixelManager::SetOutputTarget()
{
	if (ActiveView->OutputTarget)
	{
		grlib::State::SetColorTargetOnly(ActiveView->OutputTarget, true);
	}
	else
	{
		grlib::State::SetMainColorTarget();
	}
}

bool ml::DrPixelManager::SetColorTargets(ml::DrPixelGBufferColorTargetFlags InFlags)
{
	if (ActiveRenderMode == ml::DrPixelRenderMode_Color and ActiveColorTargetFlags == InFlags)
	{
		return false;
	}

	ActiveRenderMode = ml::DrPixelRenderMode_Color;
	ActiveColorTargetFlags = InFlags;

	grlib::State::ClearTargets();

	for (int32 i = 0; i < ml::DrPixelGBufferColorTarget_COUNT; ++i)
	{
		if (mm::Bit::Test(InFlags, i))
		{
			ml::DrPixelColorTargetType ColorTargetType = ml::DrPixelColorTargetType_Color;

			switch (ml::DrPixelGBufferColorTarget(i))
			{
				case ml::DrPixelGBufferColorTarget_Color:
					ColorTargetType = ml::DrPixelColorTargetType_Color;
					break;
				case ml::DrPixelGBufferColorTarget_Etc:
					ColorTargetType = ml::DrPixelColorTargetType_Etc;
					break;
				case ml::DrPixelGBufferColorTarget_NormalsAO:
					ColorTargetType = ml::DrPixelColorTargetType_NormalsAO;
					break;
				case ml::DrPixelGBufferColorTarget_Velocity:
					ColorTargetType = ml::DrPixelColorTargetType_Velocity;
					break;
				case ml::DrPixelGBufferColorTarget_PackedDepth:
					ColorTargetType = ml::DrPixelColorTargetType_PackedDepth;
					break;
				case ml::DrPixelGBufferColorTarget_SpecularColor:
					ColorTargetType = ml::DrPixelColorTargetType_SpecularColor;
					break;
				case ml::DrPixelGBufferColorTarget_HDR:
					ColorTargetType = ml::DrPixelColorTargetType_HDR;
					break;
				case ml::DrPixelGBufferColorTarget_Bloom:
					ColorTargetType = ml::DrPixelColorTargetType_Bloom;
					break;
				case ml::DrPixelGBufferColorTarget_Volume:
					ColorTargetType = ml::DrPixelColorTargetType_Volume;
					break;
				case ml::DrPixelGBufferColorTarget_LightAccum:
					ColorTargetType = ml::DrPixelColorTargetType_LightAccum;
					break;
				case ml::DrPixelGBufferColorTarget_ResponsiveAAMask:
					ColorTargetType = ml::DrPixelColorTargetType_ResponsiveAAMask;
					break;
			}

			GetColorTarget(ColorTargetType)->BindColorTarget();
		}
	}

	GetDepthStencilTarget()->BindDepthStencilTarget();

	return true;
}

void ml::DrPixelManager::SetGBufferRenderTarget()
{
	SetColorTargets(ml::DrPixelGBufferColorTargetFlag_Default);
}

void ml::DrPixelManager::EndGBufferRenderTarget()
{
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Color));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Etc));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_NormalsAO));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Velocity));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_PackedDepth));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_HDR));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Bloom));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_SpecularColor));
	grlib::State::BarrierDepthStencilRead(GetDepthStencilTarget());
}

void ml::DrPixelManager::SetDepthPrepassRenderTarget()
{
	ActiveRenderMode = ml::DrPixelRenderMode_Color;
	ActiveColorTargetFlags = ml::DrPixelGBufferColorTargetFlag_None;

	grlib::State::SetDepthStencilTargetOnly(GetDepthStencilTarget(), false);
}

void ml::DrPixelManager::SetThicknessRenderTarget()
{
	ActiveRenderMode = ml::DrPixelRenderMode_Thickness;

	grlib::State::SetTargets(GetThicknessTarget(), GetDepthStencilTarget(), false);
}

void ml::DrPixelManager::EndThicknessRenderTarget()
{
	grlib::State::BarrierColorRead(GetThicknessTarget());
}

void ml::DrPixelManager::SetRefractionRenderTarget()
{
	if (ActiveRenderMode == ml::DrPixelRenderMode_Refraction)
	{
		return;
	}

	ActiveRenderMode = ml::DrPixelRenderMode_Refraction;

	grlib::State::SetDepthStencilTargetOnly(GetDepthStencilTarget(), true);
}

void ml::DrPixelManager::EndRefractionRenderTarget()
{
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Color));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Etc));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_NormalsAO));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Velocity));
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_PackedDepth));
}

void ml::DrPixelManager::SetAlphaRenderTarget()
{
	if (SetColorTargets(ml::DrPixelGBufferColorTargetFlag_HDR | ml::DrPixelGBufferColorTargetFlag_Bloom | ml::DrPixelGBufferColorTargetFlag_Volume))
	{
		SetRenderViewport();
	}
}

void ml::DrPixelManager::SetLightRenderTarget()
{
	if (ActiveRenderMode == ml::DrPixelRenderMode_Light)
	{
		return;
	}

	ActiveRenderMode = ml::DrPixelRenderMode_Light;

	grlib::ColorTarget* ColorTargets[] =
	{
		GetColorTarget(ml::DrPixelColorTargetType_HDR),
		GetColorTarget(ml::DrPixelColorTargetType_Bloom),
	};

	grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), GetUnbranchToDepthMaterialsTarget(), true);
}

void ml::DrPixelManager::SetSubtractLightRenderTarget()
{
	if (ActiveRenderMode == ml::DrPixelRenderMode_SubtractLight)
	{
		return;
	}

	ActiveRenderMode = ml::DrPixelRenderMode_SubtractLight;

	grlib::State::SetTargets(GetColorTarget(ml::DrPixelColorTargetType_NormalsAO), GetDepthStencilTarget(), true);
}

void ml::DrPixelManager::SetSkyRenderTarget()
{
	if (ActiveRenderMode == ml::DrPixelRenderMode_Sky)
	{
		return;
	}

	ActiveRenderMode = ml::DrPixelRenderMode_Sky;

	grlib::ColorTarget* ColorTargets[] =
	{
		GetColorTarget(ml::DrPixelColorTargetType_HDR),
		GetColorTarget(ml::DrPixelColorTargetType_Velocity),
	};

	grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), GetDepthStencilTarget(), true);
	grlib::State::SetColorWrite(1, true, true, false, true);
}

void ml::DrPixelManager::EndSkyRenderTarget()
{
	grlib::State::BarrierColorRead(GetColorTarget(ml::DrPixelColorTargetType_Velocity));
	grlib::State::SetColorWrite(1, true, true, true, true);
}

void ml::DrPixelManager::SetGodRayRenderTarget()
{
	if (SetColorTargets(ml::DrPixelGBufferColorTargetFlag_Volume))
	{
		SetRenderViewport();
	}
}

void ml::DrPixelManager::ResetRenderTarget()
{
	ActiveRenderMode = ml::DrPixelRenderMode_None;
}

void ml::DrPixelManager::SetHDRColorBufferTarget(grlib::ColorTarget* InColorTarget)
{
	if (ActiveView->ActiveColorBufferTarget == ActiveView->HDRColorBufferTarget)
	{
		ActiveView->ActiveColorBufferTarget = InColorTarget;
	}

	ActiveView->HDRColorBufferTarget = InColorTarget;
}

void ml::DrPixelManager::SwapColorBufferTargets()
{
	if (ActiveView->ActiveColorBufferTarget == ActiveView->HDRColorBufferTarget)
	{
		ActiveView->ActiveColorBufferTarget = ActiveView->LDRColorBufferTarget;
	}
	else
	{
		ActiveView->ActiveColorBufferTarget = ActiveView->HDRColorBufferTarget;
	}
}

void ml::DrPixelManager::SetTonemapStrength(float InExposure, float InBloomStrength, float InAvgLuminance)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	ActiveView->TonemapExposure = InExposure;
	ActiveView->TonemapBloomStrength = InBloomStrength;
	ActiveView->TonemapAvgLuminance = InAvgLuminance;

	float BloomEmissiveStrength = PostParams.BloomEmissiveStrength;

	if (PostParams.BloomEmissiveTonemapScale < 1.0f)
	{
		float ScaledBloomEmissiveStrength = mm::Math::LerpStable(BloomEmissiveStrength / InExposure, BloomEmissiveStrength, PostParams.BloomEmissiveTonemapScale);

		BloomEmissiveStrength = mm::Math::Clamp(ScaledBloomEmissiveStrength, PostParams.BloomEmissiveStrengthMin, PostParams.BloomEmissiveStrengthMax);
	}

	ActiveView->BloomEmissiveStrength = BloomEmissiveStrength;
}

void ml::DrPixelManager::SetTonemapAvgLuminanceRange(float InMin, float InMax)
{
	ActiveView->TonemapAvgLuminanceMin = InMin;
	ActiveView->TonemapAvgLuminanceMax = InMax;
}

void ml::DrPixelManager::ClearAccumBuffers()
{
	GRL_DRAW_SCOPE("Clear accum");

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	if (DrawManager->GetModelManager().GetRenderInfo().bLightEmissive)
	{
		SetColorTargets(ml::DrPixelGBufferColorTargetFlag_HDR);

		grlib::State::SetBlendStateOff();
		grlib::State::SetCullModeOff();
		grlib::State::SetDepthStateOff();
		grlib::State::SetStencilState(true, grlib::ComparisonFunc_NotEqual, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, grlib::StencilOp_Zero, grlib::StencilOp_Zero, grlib::StencilOp_Zero);

		ml::DrShdDataShader& Shader = ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_pixelScl);

		Shader.SetDeclarationByName("PIXL_TYPE", 2);
		Shader.SetDeclarationByName("MRT_NUM", 1);
		Shader.BindShader(0);

		grlib::UniformUtility UniformUtil(Shader.GetActiveProgram(), "U_POST");

		if (UniformUtil.BeginUniformBlock())
		{
			UniformUtil.SetValueVec4("col[0]", 0.0f, 0.0f, 0.0f, 0.0f);
			UniformUtil.EndUniformBlock();
		}

		ShaderDataManager.BindScreenTriangle();
		ShaderDataManager.DrawScreenTriangle();
	}
	else
	{
		GetColorTarget(ml::DrPixelColorTargetType_HDR)->ClearColor(mm::Col4::Transparent.V);
	}

	if (DrawManager->GetModelManager().GetRenderInfo().bLightBloom)
	{
		SetColorTargets(ml::DrPixelGBufferColorTargetFlag_Bloom);

		grlib::State::SetBlendStateOff();
		grlib::State::SetCullModeOff();
		grlib::State::SetDepthStateOff();
		grlib::State::SetStencilState(true, grlib::ComparisonFunc_NotEqual, ml::DrStencilFlag_Bloom, ml::DrStencilFlag_Bloom, ml::DrStencilFlag_Bloom, grlib::StencilOp_Zero, grlib::StencilOp_Zero, grlib::StencilOp_Zero);

		ml::DrShdDataShader& Shader = ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_pixelScl);

		Shader.SetDeclarationByName("PIXL_TYPE", 2);
		Shader.SetDeclarationByName("MRT_NUM", 1);
		Shader.BindShader(0);

		grlib::UniformUtility UniformUtility(Shader.GetActiveProgram(), "U_POST");

		if (UniformUtility.BeginUniformBlock())
		{
			UniformUtility.SetValueVec4("col[0]", 0.0f, 0.0f, 0.0f, 0.0f);
			UniformUtility.EndUniformBlock();
		}

		ShaderDataManager.BindScreenTriangle();
		ShaderDataManager.DrawScreenTriangle();
	}
	else
	{
		GetColorTarget(ml::DrPixelColorTargetType_Bloom)->ClearColor(mm::Col4::Transparent.V);
	}

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL_Temporal)->ClearColor(mm::Col4::Transparent.V);
	GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL_Temporal)->ClearColor(mm::Col4::Transparent.V);
	GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL)->ClearColor(mm::Col4::Black.V);
	GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL)->ClearColor(mm::Col4::Black.V);
	GetColorTarget(ml::DrPixelColorTargetType_LightAccum)->ClearColor(mm::Col4::Black.V);
}
