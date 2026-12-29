#include "DrPixelDeferredManager.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "DrMdoManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjShadowRaytrace.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPixelShadowManager.h"
#include "DrPixelShadowObj.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdLightClustered.h"
#include "DrShdLightManager.h"
#include "DrShdManager.h"

#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelDeferredManager::DrPixelDeferredManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager)
{
	DrawManager = InDrawManager;
	PixelManager = InPixelManager;

	ShadowBufferTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	TemporalShadowBufferTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	TemporalShadowBufferTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
}

ml::DrPixelDeferredManager::~DrPixelDeferredManager()
{
	mm::Delete(DrawManager->GetSysMem(), ShadowBufferTarget);
	mm::Delete(DrawManager->GetSysMem(), TemporalShadowBufferTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), TemporalShadowBufferTarget_Dbl[1]);
}

void ml::DrPixelDeferredManager::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	PixelManager->GetPostManager().SetRenderDownDepth();

	uint16 Width = DrawManager->GetView().RenderWidth;
	uint16 Height = DrawManager->GetView().RenderHeight;

	if (PostParams.bIBLShadowHalfRes)
	{
		Width = Width * 0.5f;
		Height = Height * 0.5f;
	}

	if (InState == ml::DrViewResizeState_Both)
	{
		TemporalShadowBufferTarget_Dbl[0]->InitializeColorTarget(Width, Height, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		TemporalShadowBufferTarget_Dbl[1]->InitializeColorTarget(Width, Height, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		TemporalShadowBufferTarget_Dbl[0]->SetDebugName("Shadow buffer temporal");
		TemporalShadowBufferTarget_Dbl[1]->SetDebugName("Shadow buffer temporal");
	}
	else
	{
		TemporalShadowBufferTarget_Dbl[ml::DrDblNow]->InitializeColorTarget(Width, Height, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		TemporalShadowBufferTarget_Dbl[ml::DrDblNow]->SetDebugName("Shadow buffer temporal");
	}

	if (InState != ml::DrViewResizeState_Odd)
	{
		ShadowBufferTarget->InitializeColorTarget(Width, Height, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		ShadowBufferTarget->SetDebugName("Shadow buffer");
	}

	ShadowBufferWidth = Width;
	ShadowBufferHeight = Height;
}

void ml::DrPixelDeferredManager::RenderDeferredFirst()
{
	ml::DrShdLightManager& ShaderLightManager = DrawManager->GetShaderManager().GetLightManager();

	ShaderLightManager.GetClusteredSubtract().Render();
	ShaderLightManager.GetClustered().Render();

	grlib::State::BarrierColorRead(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_HDR));

	PixelManager->SetRenderViewport();
	PixelManager->ResetRenderTarget();
}

void ml::DrPixelDeferredManager::RenderDeferredLast()
{
	if (PixelManager->IsOffscreenAlpha())
	{
		PixelManager->SetOutputTarget();
		PixelManager->RenderTonemap(false, false);
	}
}

void ml::DrPixelDeferredManager::RenderSunShadow()
{
	ml::DrLightManager& LightManager = DrawManager->GetLightManager();

	if (LightManager.GetSunLightShadowStrength() <= 0.0f or not LightManager.IsSunLight())
	{
		return;
	}

	GRL_DRAW_SCOPE("Sun shadow");

	PixelManager->GetShadowManager().RenderDirectionalShadows();

	bool bClear = false;

	if (DrawManager->GetActiveViewIndex() == 0 and PixelManager->GetShadowCacheManager().IsShadowMap())
	{
		bClear = not RenderShadowMapBuffer();
	}
	else
	{
		bClear = not RenderShadowBuffer();
	}

	if (bClear)
	{
		ShadowBufferTarget->ClearColor(mm::Col4::White.V);
	}
	else
	{
		grlib::State::BarrierColorRead(ShadowBufferTarget);
	}
}

bool ml::DrPixelDeferredManager::RenderShadowBuffer()
{
	ml::DrLightManager& LightManager = DrawManager->GetLightManager();

	float SunShadowStrength = LightManager.GetSunLightShadowStrength();

	if (SunShadowStrength <= 0.0f)
	{
		return false;
	}

	ml::DrPixelShadowObj* SunShadowObj = PixelManager->GetShadowManager().GetSunShadowObj();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	bool bCharShadow = PostParams.bShadowCharacter and SunShadowObj and SunShadowObj->IsRender();
	bool bFullscreenShadow = DrawManager->GetModelManager().GetRenderInfo().bFullscreenShadow;
	bool bShadowRaytrace = PostParams.bShadowRaytrace;

	if (not bShadowRaytrace and not bFullscreenShadow and not bCharShadow)
	{
		return false;
	}

	GRL_DRAW_SCOPE("Shadow buffer");

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::State::SetColorTargetOnly(ShadowBufferTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetShadowShader(ml::DrShdDataShadowType_swTexChar);

	Shader.SetDeclarationByName("ENABLE_FULL_SCREEN_SHADOW", bFullscreenShadow ? 1 : 2);
	Shader.SetDeclarationByName("ENABLE_RAYTRACE_SHADOW", bShadowRaytrace ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueMat44("gProjInv", DrawManager->GetCalcManager().GetViewManager().GetInvProjMatrix());
		UniformUtil.SetValueVec4("gShInv", SunShadowStrength, 1.0f - SunShadowStrength, 0.0f, 0.0f);

		if (PostParams.bIBLShadowHalfRes)
		{
			UniformUtil.SetValueVec4("gDepVal", -1.0f, 0.0f, 0.0f, 0.0f);
		}
		else
		{
			UniformUtil.SetValueVec4("gDepVal", -PACKED_DEPTH_SMALL, -PACKED_DEPTH_MEDIUM, -PACKED_DEPTH_LARGE, 0.0f);
		}

		mm::Mat44 ShadowTextureMatrix;
		float ShadowSampleOffset;
		float ShadowCharParam;
		float ShadowHalfLambertParam;

		if (SunShadowObj)
		{
			ShadowTextureMatrix = SunShadowObj->GetShadowTextureMatrix();
			ShadowSampleOffset = 0.5f / SunShadowObj->GetSharedTarget()->TextureSize;
			ShadowCharParam = PostParams.ShadowCharacterParam;
			ShadowHalfLambertParam = PostParams.ShadowHalfLambertParam;
		}
		else
		{
			ShadowTextureMatrix = mm::Mat44::Translation(mm::Vec3(100000.0f));
			ShadowSampleOffset = 0.0001f;
			ShadowCharParam = 0.0f;
			ShadowHalfLambertParam = 0.0f;
		}

		float Offsets[16];

		Offsets[0] = ShadowSampleOffset;
		Offsets[1] = ShadowSampleOffset;
		Offsets[2] = 0.0f;
		Offsets[3] = ShadowCharParam * 100.0f;
		Offsets[4] = ShadowSampleOffset;
		Offsets[5] = -ShadowSampleOffset;
		Offsets[6] = 0.0f;
		Offsets[7] = ShadowHalfLambertParam * 100.0f;
		Offsets[8] = -ShadowSampleOffset;
		Offsets[9] = -ShadowSampleOffset;
		Offsets[10] = 0.0f;
		Offsets[11] = 0.0f;
		Offsets[12] = -ShadowSampleOffset;
		Offsets[13] = ShadowSampleOffset;
		Offsets[14] = 0.0f;
		Offsets[15] = 0.0f;

		UniformUtil.SetValueMat44("gMat0", ShadowTextureMatrix);
		UniformUtil.SetValueFloatArray("gOfs0[0]", Offsets);

		UniformUtil.EndUniformBlock();
	}

	uint32 DepthTexLocation = Program->GetTextureLocation("gTDep");
	uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");
	uint32 ShadowTexLocation = Program->GetTextureLocation("shw0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);

	if (PostParams.bIBLShadowHalfRes)
	{
		APCache.SetTexture(PixelManager->GetPostManager().GetDownLinearDepthTarget(), DepthTexLocation);
	}
	else
	{
		APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_PackedDepth), DepthTexLocation);
	}

	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);

	if (SunShadowObj)
	{
		APCache.BeginTextureSamplingBorderWhite();
		APCache.SetTexture(&SunShadowObj->GetSharedTarget()->DepthTarget, ShadowTexLocation);
	}
	else
	{
		APCache.BeginTextureSamplingBorderWhite();
		APCache.SetTexture(PixelManager->GetOneTexture(), ShadowTexLocation);
	}

	if (bShadowRaytrace)
	{
		uint32 ShadowRaytraceTexLocation = Program->GetTextureLocation("gTRaytraceShadow");

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
		APCache.SetTexture(PixelManager->GetPostManager().GetShadowRaytrace().GetOutputTexture(), ShadowRaytraceTexLocation);
	}

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	return true;
}

bool ml::DrPixelDeferredManager::RenderShadowMapBuffer()
{
	ml::DrLightManager& LightManager = DrawManager->GetLightManager();

	float SunShadowStrength = LightManager.GetSunLightShadowStrength();

	if (SunShadowStrength <= 0.0f)
	{
		return false;
	}

	ml::DrPixelShadowCacheManager& ShadowCacheManager = PixelManager->GetShadowCacheManager();
	ml::DrPixelShadowObj* SunShadowObj = PixelManager->GetShadowManager().GetSunShadowObj();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	bool bCharShadow = PostParams.bShadowCharacter and SunShadowObj and SunShadowObj->IsRender();
	bool bFullscreenShadow = DrawManager->GetModelManager().GetRenderInfo().bFullscreenShadow;
	bool bShadowCacheDistAlpha = PostParams.bShadowCacheDistAlpha;

	GRL_DRAW_SCOPE("Shadow map buffer");

	grlib::State::BarrierDepthStencilRead(ShadowCacheManager.GetDepthTarget(0));
	grlib::State::BarrierDepthStencilRead(ShadowCacheManager.GetDepthTarget(1));
	grlib::State::BarrierDepthStencilRead(ShadowCacheManager.GetDepthTarget(2));

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::State::SetColorTargetOnly(ShadowBufferTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetShadowShader(ml::DrShdDataShadowType_swTexCacheChar);

	Shader.SetDeclarationByName("ENABLE_FULL_SCREEN_SHADOW", bFullscreenShadow ? 1 : 2);
	Shader.SetDeclarationByName("ENABLE_DIST_ALPHA", bShadowCacheDistAlpha ? 1 : 2);
	Shader.SetDeclarationByName("ENABLE_CHAR_SHADOW", bCharShadow ? 1 : 2);
	Shader.SetDeclarationByName("ENABLE_CLOUD_SHADOW", 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueMat44("gProjInv", DrawManager->GetCalcManager().GetViewManager().GetInvProjMatrix(true));

		if (PostParams.bIBLShadowHalfRes)
		{
			UniformUtil.SetValueVec4("gFullUVOfs", -0.5f / DrawManager->GetView().RenderWidth, -0.5f / DrawManager->GetView().RenderHeight, 0.0f, 0.0f);
		}
		else
		{
			UniformUtil.SetValueVec4("gFullUVOfs", 0.0f, 0.0f, 0.0f, 0.0f);
		}

		float Table1Offsets[16];
		float Table1SamplingOffset = 0.5f / ShadowCacheManager.GetTextureSize(0);
		float Table1DepthBias = ShadowCacheManager.GetDepthBias(0);

		Table1Offsets[0] = Table1SamplingOffset;
		Table1Offsets[1] = Table1SamplingOffset;
		Table1Offsets[2] = -Table1DepthBias;
		Table1Offsets[3] = 0.0;

		Table1Offsets[4] = Table1SamplingOffset;
		Table1Offsets[5] = -Table1SamplingOffset;
		Table1Offsets[6] = -Table1DepthBias;
		Table1Offsets[7] = 0.0f;

		Table1Offsets[8] = -Table1SamplingOffset;
		Table1Offsets[9] = -Table1SamplingOffset;
		Table1Offsets[10] = -Table1DepthBias;
		Table1Offsets[11] = 0.0f;

		Table1Offsets[12] = -Table1SamplingOffset;
		Table1Offsets[13] = Table1SamplingOffset;
		Table1Offsets[14] = -Table1DepthBias;
		Table1Offsets[15] = 0.0f;

		UniformUtil.SetValueFloatArray("gOfs1[0]", Table1Offsets);

		float Table2Offsets[16];
		float Table2SamplingOffset = 0.5f / ShadowCacheManager.GetTextureSize(1);
		float Table2DepthBias = ShadowCacheManager.GetDepthBias(1);

		Table2Offsets[0] = Table2SamplingOffset;
		Table2Offsets[1] = Table2SamplingOffset;
		Table2Offsets[2] = -Table2DepthBias;
		Table2Offsets[3] = 0.0;

		Table2Offsets[4] = Table2SamplingOffset;
		Table2Offsets[5] = -Table2SamplingOffset;
		Table2Offsets[6] = -Table2DepthBias;
		Table2Offsets[7] = 0.0f;

		Table2Offsets[8] = -Table2SamplingOffset;
		Table2Offsets[9] = -Table2SamplingOffset;
		Table2Offsets[10] = -Table2DepthBias;
		Table2Offsets[11] = 0.0f;

		Table2Offsets[12] = -Table2SamplingOffset;
		Table2Offsets[13] = Table2SamplingOffset;
		Table2Offsets[14] = -Table2DepthBias;
		Table2Offsets[15] = 0.0f;

		UniformUtil.SetValueFloatArray("gOfs2[0]", Table2Offsets);

#ifdef SWITCH2_EDITION
		float Table3Offsets[16];
		float Table3SamplingOffset = 0.5f / ShadowCacheManager.GetTextureSize(2);
		float Table3DepthBias = ShadowCacheManager.GetDepthBias(2);

		Table3Offsets[0] = Table3SamplingOffset;
		Table3Offsets[1] = Table3SamplingOffset;
		Table3Offsets[2] = -Table3DepthBias;
		Table3Offsets[3] = 0.0f;

		Table3Offsets[4] = Table3SamplingOffset;
		Table3Offsets[5] = -Table3SamplingOffset;
		Table3Offsets[6] = -Table3DepthBias;
		Table3Offsets[7] = 0.0f;

		Table3Offsets[8] = -Table3SamplingOffset;
		Table3Offsets[9] = -Table3SamplingOffset;
		Table3Offsets[10] = -Table3DepthBias;
		Table3Offsets[11] = 0.0f;

		Table3Offsets[12] = -Table3SamplingOffset;
		Table3Offsets[13] = Table3SamplingOffset;
		Table3Offsets[14] = -Table3DepthBias;
		Table3Offsets[15] = 0.0f;

		UniformUtil.SetValueFloatArray("gOfs3[0]", Table3Offsets);
#else
		float Table3Offsets[4];
		float Table3DepthBias = ShadowCacheManager.GetDepthBias(2);

		Table3Offsets[0] = 0.0f;
		Table3Offsets[1] = 0.0f;
		Table3Offsets[2] = -Table3DepthBias;
		Table3Offsets[3] = 0.0f;

		UniformUtil.SetValueFloatArray("gOfs3", Table3Offsets);
#endif

		if (PostParams.bIBLShadowHalfRes)
		{
			UniformUtil.SetValueVec4("gDepVal", -1.0f, 0.0f, 0.0f, 0.0f);
		}
		else
		{
			UniformUtil.SetValueVec4("gDepVal", -PACKED_DEPTH_SMALL, -PACKED_DEPTH_MEDIUM, -PACKED_DEPTH_LARGE, 0.0f);
		}

		UniformUtil.SetValueVec4("gShInv", SunShadowStrength, 1.0f - SunShadowStrength, 0.0f, 0.0f);
		UniformUtil.SetValueMat44("gMat1", ShadowCacheManager.GetShadowTextureMatrix(0));
		UniformUtil.SetValueMat44("gMat2", ShadowCacheManager.GetShadowTextureMatrix(1));
		UniformUtil.SetValueMat44("gMat3", ShadowCacheManager.GetShadowTextureMatrix(2));

		float DistAlphaParam[16];

		if (bCharShadow)
		{
			DistAlphaParam[0] = PostParams.ShadowCharacterParam * 100.0f;
			DistAlphaParam[1] = PostParams.ShadowHalfLambertParam * 100.0f;
		}
		else
		{
			DistAlphaParam[0] = 0.0f;
			DistAlphaParam[1] = 0.0f;
		}

		DistAlphaParam[2] = 0.0f;
		DistAlphaParam[3] = 0.0f;
		DistAlphaParam[4] = PostParams.ShadowCharacterParam * PostParams.ShadowMapLightRange[0] * 0.5f;
		DistAlphaParam[5] = PostParams.ShadowHalfLambertParam * PostParams.ShadowMapLightRange[0] * 0.5f;
		DistAlphaParam[6] = 0.0f;
		DistAlphaParam[7] = 0.0f;
		DistAlphaParam[8] = PostParams.ShadowCharacterParam * PostParams.ShadowMapLightRange[1] * 0.5f;
		DistAlphaParam[9] = PostParams.ShadowHalfLambertParam * PostParams.ShadowMapLightRange[1] * 0.5f;
		DistAlphaParam[10] = 0.0f;
		DistAlphaParam[11] = 0.0f;
		DistAlphaParam[12] = PostParams.ShadowCharacterParam * PostParams.ShadowMapLightRange[2] * 0.5f;
		DistAlphaParam[13] = PostParams.ShadowHalfLambertParam * PostParams.ShadowMapLightRange[2] * 0.5f;
		DistAlphaParam[14] = 0.0f;
		DistAlphaParam[15] = 0.0f;

		UniformUtil.SetValueFloatArray("gDistAlpha[0]", DistAlphaParam);

		float TexSizeParam[8];

		if (bCharShadow)
		{
			TexSizeParam[0] = SunShadowObj->GetSharedTarget()->TextureSize;
			TexSizeParam[1] = SunShadowObj->GetSharedTarget()->TextureSize;
		}
		else
		{
			TexSizeParam[0] = 0.0f;
			TexSizeParam[1] = 0.0f;
		}

		TexSizeParam[2] = ShadowCacheManager.GetTextureSize(0);
		TexSizeParam[3] = ShadowCacheManager.GetTextureSize(0);
		TexSizeParam[4] = ShadowCacheManager.GetTextureSize(1);
		TexSizeParam[5] = ShadowCacheManager.GetTextureSize(1);
		TexSizeParam[6] = ShadowCacheManager.GetTextureSize(2);
		TexSizeParam[7] = ShadowCacheManager.GetTextureSize(2);

		UniformUtil.SetValueFloatArray("gShwTexSize[0]", TexSizeParam);

		if (bCharShadow)
		{
			float ShadowSampleOffset = 0.5f / SunShadowObj->GetSharedTarget()->TextureSize;
			float Offsets[16];

			Offsets[0] = ShadowSampleOffset;
			Offsets[1] = ShadowSampleOffset;
			Offsets[2] = 0.0f;
			Offsets[3] = 0.0f;
			Offsets[4] = ShadowSampleOffset;
			Offsets[5] = -ShadowSampleOffset;
			Offsets[6] = 0.0f;
			Offsets[7] = 0.0f;
			Offsets[8] = -ShadowSampleOffset;
			Offsets[9] = -ShadowSampleOffset;
			Offsets[10] = 0.0f;
			Offsets[11] = 0.0f;
			Offsets[12] = -ShadowSampleOffset;
			Offsets[13] = ShadowSampleOffset;
			Offsets[14] = 0.0f;
			Offsets[15] = 0.0f;

			UniformUtil.SetValueMat44("gMat0", SunShadowObj->GetShadowTextureMatrix());
			UniformUtil.SetValueFloatArray("gOfs0[0]", Offsets);
		}

		UniformUtil.EndUniformBlock();
	}

	uint32 DepthTexLocation = Program->GetTextureLocation("gTDep");
	uint32 ShadowCache1TexLocation = Program->GetTextureLocation("shw1");
	uint32 ShadowCache2TexLocation = Program->GetTextureLocation("shw2");
	uint32 ShadowCache3TexLocation = Program->GetTextureLocation("shw3");
	uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");
	uint32 StencilTexLocation = Program->GetTextureLocation("gTStencil");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);

	if (PostParams.bIBLShadowHalfRes)
	{
		APCache.SetTexture(PixelManager->GetPostManager().GetDownLinearDepthTarget(), DepthTexLocation);
	}
	else
	{
		APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_PackedDepth), DepthTexLocation);
	}

	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);
	APCache.SetTexture(PixelManager->GetDepthStencilTarget()->GetStencilViewTexture(), StencilTexLocation);

	if (bShadowCacheDistAlpha)
	{
		APCache.BeginTextureSamplingBorderWhite();
	}
	else
	{
		APCache.BeginTextureSamplingDepthCompare();
	}

	APCache.SetTexture(ShadowCacheManager.GetDepthTarget(0), ShadowCache1TexLocation);
	APCache.SetTexture(ShadowCacheManager.GetDepthTarget(1), ShadowCache2TexLocation);
	APCache.SetTexture(ShadowCacheManager.GetDepthTarget(2), ShadowCache3TexLocation);

	if (bCharShadow)
	{
		uint32 CharShadowTexLocation = Program->GetTextureLocation("shw0");

		APCache.BeginTextureSamplingBorderWhite();
		APCache.SetTexture(&SunShadowObj->GetSharedTarget()->DepthTarget, CharShadowTexLocation);
	}

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	return true;
}

void ml::DrPixelDeferredManager::RenderDebug()
{
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;

	switch (DrawManager->GetDebugRenderMode())
	{
		case ml::DrDebugRenderMode_ShadowBuffer:
			PixelManager->RenderDebug(ShadowBufferTarget, 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_ShadowBufferTemporal:
			PixelManager->RenderDebug(TemporalShadowBufferTarget_Dbl[ml::DrDblNow], 0, 0, RenderWidth, RenderHeight);
			break;
	}
}

grlib::Texture* ml::DrPixelDeferredManager::GetShadowBufferOutputTexture()
{
	ml::DrLightManager& LightManager = DrawManager->GetLightManager();

	if (not LightManager.IsSunLight() or LightManager.GetSunLightShadowStrength() <= 0.0f)
	{
		return PixelManager->GetOneTexture();
	}

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.bIBLShadowTemporal)
	{
		return TemporalShadowBufferTarget_Dbl[ml::DrDblNow];
	}
	else
	{
		return ShadowBufferTarget;
	}
}

grlib::ColorTarget* ml::DrPixelDeferredManager::GetShadowBufferTarget()
{
	return ShadowBufferTarget;
}

grlib::ColorTarget* ml::DrPixelDeferredManager::GetTemporalShadowBufferTarget(bool bInOld)
{
	return TemporalShadowBufferTarget_Dbl[bInOld ? ml::DrDblNext : ml::DrDblNow];
}
