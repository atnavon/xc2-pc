#include "DrPixelPostObjLut3D.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrFilterLutManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjLut3D::DrPixelPostObjLut3D(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	NearVolumeTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	FarVolumeTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	NearVolumeTarget->InitializeColorTargetVolume(LUT_SIZE, LUT_SIZE, LUT_SIZE, 1, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	NearVolumeTarget->SetDebugName("Lut3D near");

	FarVolumeTarget->InitializeColorTargetVolume(LUT_SIZE, LUT_SIZE, LUT_SIZE, 1, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	FarVolumeTarget->SetDebugName("Lut3D far");
}

ml::DrPixelPostObjLut3D::~DrPixelPostObjLut3D()
{
	mm::Delete(DrawManager->GetSysMem(), NearVolumeTarget);
	mm::Delete(DrawManager->GetSysMem(), FarVolumeTarget);
}

void ml::DrPixelPostObjLut3D::RenderUpdate()
{
	GRL_DRAW_SCOPE("Lut3D update");

	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrFilterLutManager& FilterLutManager = DrawManager->GetFilterLutManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_LutBlend);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	uint32 NearTexLocation = Program->GetTextureLocation("t3dCurNear");
	uint32 FarTexLocation = Program->GetTextureLocation("t3dCurFar");
	uint32 PrevNearTexLocation = Program->GetTextureLocation("t3dOldNear");
	uint32 PrevFarTexLocation = Program->GetTextureLocation("t3dOldFar");

	APCache.BeginTextureSamplingClamp3D(ml::DrAPTextureFilter_Point);
	APCache.SetTexture(FilterLutManager.GetTexture(PostParams.ColorFilterIdNear), NearTexLocation);
	APCache.SetTexture(FilterLutManager.GetTexture(PostParams.ColorFilterIdFar), FarTexLocation);
	APCache.SetTexture(FilterLutManager.GetTexture(PostParams.ColorFilterPrevIdNear), PrevNearTexLocation);
	APCache.SetTexture(FilterLutManager.GetTexture(PostParams.ColorFilterPrevIdFar), PrevFarTexLocation);

	if (PostParams.ColorFilterFadeAlpha < 1.0f)
	{
		grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	}
	else
	{
		grlib::State::SetBlendStateOff();
	}

	grlib::UniformUtility UniformUtil(Program, "U_POST");

	uint32 RatioValueOffset = UniformUtil.GetValueOffset("ratio");

	ShaderDataManager.BindScreenQuadTex();

	uint32 PassCount = NearVolumeTarget->GetDepth();

	for (uint32 i = 0; i < PassCount; ++i)
	{
		grlib::State::ClearTargets();

		NearVolumeTarget->BindColorTargetLayer(i);
		FarVolumeTarget->BindColorTargetLayer(i);

		grlib::State::SetViewport(NearVolumeTarget->GetViewport());

		if (grlib::BufferWriter Writer = UniformUtil.BeginUniformBlock())
		{
			Writer.SetCursor(RatioValueOffset);
			Writer.Vec4(PostParams.ColorFilterFadeAlpha, (i + 0.5f) / PassCount, PostParams.ColorFilterBlendAlpha, 0.0f);

			UniformUtil.EndUniformBlock();
		}

		ShaderDataManager.DrawScreenQuad();
	}

	grlib::State::BarrierColorRead(NearVolumeTarget);
	grlib::State::BarrierColorRead(FarVolumeTarget);
}

void ml::DrPixelPostObjLut3D::RenderApply(bool bInUpscale, bool bInSRGB)
{
	GRL_DRAW_SCOPE("Lut3D apply");

	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	bool bDepthBlend = true;

	if (PostParams.ColorFilterFadeAlpha == 1.0f and PostParams.ColorFilterIdNear == PostParams.ColorFilterIdFar)
	{
		if (PostParams.ColorFilterBlendAlpha >= 1.0f or (PostParams.ColorFilterPrevIdNear == PostParams.ColorFilterPrevIdFar))
		{
			bDepthBlend = false;
		}
	}

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrFilterLutManager& FilterLutManager = DrawManager->GetFilterLutManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	bool bHDR = DrawManager->GetView().bHDR;
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(bHDR ? ml::DrShdDataPostType_HdrLut : ml::DrShdDataPostType_LutSRGBBldDep);

	Shader.SetDeclarationByName("DEP", bInUpscale ? 1 : 2);
	Shader.SetDeclarationByName("SRGB", bInSRGB ? 1 : 2);
	Shader.SetDeclarationByName("TRANS_Z", bDepthBlend ? 1 : 2);

#ifdef SWITCH2_EDITION
	Shader.SetDeclarationByName("HDR", 2);
#endif

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	UniformUtil.BeginUniformBlock();

	if (bDepthBlend)
	{
		uint32 NearTexLocation = Program->GetTextureLocation("t3dNear");
		uint32 FarTexLocation = Program->GetTextureLocation("t3dFar");

		APCache.BeginTextureSamplingClamp3D(ml::DrAPTextureFilter_Linear);
		APCache.SetTexture(NearVolumeTarget, NearTexLocation);
		APCache.SetTexture(FarVolumeTarget, FarTexLocation);

		float DepthBlendNear = PostParams.ColorFilterDepthBlendNear;
		float DepthBlendFar = PostParams.ColorFilterDepthBlendFar;

		if (DepthBlendFar <= (DepthBlendNear - MM_SMALL_FLOAT))
		{
			DepthBlendFar = DepthBlendNear + MM_SMALL_FLOAT;
		}

		UniformUtil.SetValueVec4("zcoeff", DepthBlendNear, 1.0f / (DepthBlendFar - DepthBlendNear), PostParams.ColorFilterDepthBlendFalloff, PostParams.ColorFilterDepthBlendStrength);
	}
	else
	{
		uint32 TexLocation = Program->GetTextureLocation("t3d");

		APCache.BeginTextureSamplingClamp3D(ml::DrAPTextureFilter_Linear);
		APCache.SetTexture(NearVolumeTarget, TexLocation);
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);

	if (bDepthBlend or bInUpscale)
	{
		if (bInUpscale)
		{
			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
			APCache.SetTexture(PixelManager->GetActiveColorBufferTarget(), InputTexLocation);

			grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Always);
		}
		else
		{
			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
			APCache.SetTexture(PixelManager->GetActiveColorBufferTarget(), InputTexLocation);
		}

		uint32 DepthTexLocation = Program->GetTextureLocation("dep");

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
		APCache.SetTexture(PixelManager->GetColorTarget(PostParams.bTMAA ? ml::DrPixelColorTargetType_PackedDepth_Temporal : ml::DrPixelColorTargetType_PackedDepth), DepthTexLocation);

		UniformUtil.SetValueVec4("uvscl", 1.0f, 1.0f, 0.0f, 0.0f);
	}
	else
	{
		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
		APCache.SetTexture(PixelManager->GetActiveColorBufferTarget(), InputTexLocation);
	}

	const mm::Mat44& ProjMatrix = DrawManager->GetCalcManager().GetViewManager().GetProjMatrix();

	UniformUtil.SetValueVec4("deppam", 1.0f / DrawManager->GetGamma(), ProjMatrix.F.Z, ProjMatrix.O.Z, 0.0f);
	UniformUtil.SetValueVec4("ratio", PixelManager->GetTonemapExposure(), FilterLutManager.GetFadeAlpha(), 1.0f - (1.0f / LUT_SIZE), 0.5f / LUT_SIZE);

	if (bHDR)
	{
		UniformUtil.SetValueVec4("hdrParm", PixelManager->GetHDRPeakRatio(), HDR_SCENE_PEAK_RATIO, DrawManager->GetPostParams(0).HDRHighlightScale, 0.0f);
	}

	UniformUtil.EndUniformBlock();

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	if (bInUpscale)
	{
		grlib::State::SetDepthStateOff();
	}
}
