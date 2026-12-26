#include "DrPixelPostObjUnbranchToDepth.h"

#include "DrAPCache.h"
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

ml::DrPixelPostObjUnbranchToDepth::DrPixelPostObjUnbranchToDepth(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
}

void ml::DrPixelPostObjUnbranchToDepth::Render()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	RenderMaterials();

	if (PostParams.bUnbranchToDepth)
	{
		uint8 ScaleBitmap = 0;

		if (PostParams.bShadowRaytrace)
		{
			mm::Bit::Set(ScaleBitmap, PostParams.ShadowRaytraceScaleLevel);
		}

		if (PostParams.bTSSAO)
		{
			mm::Bit::Set(ScaleBitmap, 2);
		}

		if (PostParams.bSSR)
		{
			mm::Bit::Set(ScaleBitmap, PostParams.SSRScaleLevel);
		}

		if (ScaleBitmap)
		{
			GRL_DRAW_SCOPE("Unbranch to depth");

			for (uint32 i = 0; i < 3; ++i)
			{
				if (mm::Bit::Test(ScaleBitmap, i))
				{
					Render(i);
				}
			}
		}
	}
}

void ml::DrPixelPostObjUnbranchToDepth::RenderMaterials()
{
	GRL_DRAW_SCOPE("Unbranch to depth materials");

	grlib::State::SetDepthStencilTargetOnly(PixelManager->GetUnbranchToDepthMaterialsTarget(), true);
	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Always);
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetColorWrite(false);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_unbranch_to_depth);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	uint32 ColorTexLocation = Program->GetTextureLocation("gTCol");
	uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");
	uint32 StencilTexLocation = Program->GetTextureLocation("gTStencil");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Color), ColorTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);
	APCache.SetTexture(PixelManager->GetDepthStencilTarget()->GetStencilViewTexture(), StencilTexLocation);

	ShaderDataManager.BindScreenTriangle();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::SetColorWrite(true);
}

void ml::DrPixelPostObjUnbranchToDepth::Render(uint32 InScaleLevel)
{
	grlib::State::SetDepthStencilTargetOnly(PixelManager->GetUnbranchToDepthTarget(InScaleLevel), true);
	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Always);
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetColorWrite(false);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_quater_unbranch_to_depth);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gParam", DrawManager->GetPostParams().ShadowRaytraceMaxDepth, 0.0f, 0.0f, 0.0f);
		UniformUtil.EndUniformBlock();
	}

	uint32 ColorTexLocation = Program->GetTextureLocation("gTCol");
	uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");
	uint32 DownDepthTexLocation = Program->GetTextureLocation("gTDownDepth");
	uint32 StencilTexLocation = Program->GetTextureLocation("gTStencil");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Color), ColorTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DownDepthTexLocation);
	APCache.SetTexture(PixelManager->GetDepthStencilTarget()->GetStencilViewTexture(), StencilTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::SetColorWrite(true);
}
