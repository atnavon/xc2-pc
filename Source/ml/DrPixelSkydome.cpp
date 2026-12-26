#include "DrPixelSkydome.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrFogManager.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "DrMdoManager.h"
#include "DrOccQuery.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjVolume.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelSkydome::DrPixelSkydome(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	GodRayOcclusionQuery = mm::New<ml::DrOccQuery>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
}

ml::DrPixelSkydome::~DrPixelSkydome()
{
	mm::Delete(DrawManager->GetSysMem(), GodRayOcclusionQuery);
}

void ml::DrPixelSkydome::Update()
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	const ml::DrFogManager& FogManager = DrawManager->GetFogManager();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	GodRayOcclusionQuery->Update();

	if (ViewManager.IsSceneReset())
	{
		GodRayIntensity = 1.0f;
		GodRayMaxIntensityFrameCounter = 3.0f;
	}
	else
	{
		if (GodRayOcclusionQuery->GetSamplesPassed() > 0)
		{
			GodRayIntensity += (1.0f - GodRayIntensity) * mm::Math::RateAlpha(0.5f, DrawManager->GetSpeed());
		}
		else
		{
			GodRayIntensity -= GodRayIntensity * mm::Math::RateAlpha(0.2f, DrawManager->GetSpeed());
		}
	}

	GodRayMaxIntensityFrameCounter = mm::Math::Max(GodRayMaxIntensityFrameCounter - DrawManager->GetSpeed(), 0.0f);

	if (GodRayMaxIntensityFrameCounter > 0.0f)
	{
		GodRayIntensity = 1.0f;
	}

	if (FogManager.IsGodRayEnable() and PostParams.bSkyRender and GodRayIntensity >= 0.05f)
	{
		ml::DrMdoRenderInfo& ModelRenderInfo = DrawManager->GetModelManager().GetRenderInfo();

		if (not ModelRenderInfo.bVolume)
		{
			mm::Vec3 VolumePos = ViewManager.GetCameraPos() - (DrawManager->GetLightManager().GetSunDirection() * 1000.0f);

			DrawManager->GetPixelManager().GetPostManager().GetVolume().SetVolumePosition(VolumePos);

			ModelRenderInfo.bVolume = true;
		}
	}
}

void ml::DrPixelSkydome::Render()
{
	GRL_DRAW_SCOPE("Skydome");

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_Equal);
	grlib::State::SetStencilStateOff();

	if (DrawManager->GetFogManager().IsFogEnable())
	{
		RenderAtmosphere();
	}
	else
	{
		RenderBackgroundColor(mm::Col4::Black);
	}
}

void ml::DrPixelSkydome::RenderGodRay()
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	const ml::DrFogManager& FogManager = DrawManager->GetFogManager();

	if (not FogManager.IsGodRayEnable())
	{
		return;
	}

	GRL_DRAW_SCOPE("God ray");

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_Equal);
	grlib::State::SetStencilStateOff();

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_skyVlmRen);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		mm::Vec3 SunViewDir = FogManager.GetSunViewDir();
		float Params[8];

		Params[0] = SunViewDir.X;
		Params[1] = SunViewDir.Y;
		Params[2] = SunViewDir.Z;
		Params[3] = FogManager.GetGodRayFalloff();
		Params[4] = FogManager.GetGodRayColor().R * GodRayIntensity;
		Params[5] = FogManager.GetGodRayColor().G * GodRayIntensity;
		Params[6] = FogManager.GetGodRayColor().B * GodRayIntensity;
		Params[7] = 1.0f;

		UniformUtil.SetValueMat44("proj", ViewManager.GetInvProjMatrix());
		UniformUtil.SetValueFloatArray("gParm[0]", Params);

		UniformUtil.EndUniformBlock();
	}

	GodRayOcclusionQuery->Begin();

	ShaderDataManager.BindScreenQuad();
	ShaderDataManager.DrawScreenQuad();

	GodRayOcclusionQuery->End();
}

void ml::DrPixelSkydome::RenderAtmosphere()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	const ml::DrFogManager& FogManager = DrawManager->GetFogManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_skyRender);

	bool bSolidColor = not PostParams.bSkyRender;

	DrawManager->GetPixelManager().SetSkyRenderTarget();

	Shader.SetDeclarationByName("DEB_SKY_VISIBILITY", 2);
	Shader.SetDeclarationByName("DEB_SKY_AMBIENT", bSolidColor ? 1 : 2);
	Shader.SetDeclarationByName("OUTPUT_VELOCITY", 1);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		mm::Mat44 ToPrevViewMatrix = mm::Mat44::Mul(ViewManager.GetInvViewMatrix(), ViewManager.GetPrevViewMatrix());

		UniformUtil.SetValueMat44("proj", ViewManager.GetInvProjMatrix(true));

		if (grlib::BufferWriter FogWriter = UniformUtil.GetValue("gParm[0]"))
		{
			FogWriter.Vec3(FogManager.GetUpViewDir());
			FogWriter.Float(FogManager.GetSkyIntensity());
			FogWriter.Vec3(FogManager.GetSunViewDir());
			FogWriter.Float(0.0f);
			FogWriter.Vec3(FogManager.GetColor());
			FogWriter.Float(0.0f);
			FogWriter.Vec3(FogManager.GetHorizonColor());
			FogWriter.Float(FogManager.GetHorizonFalloff());
			FogWriter.Vec3(FogManager.GetSunColor());
			FogWriter.Float(FogManager.GetSunFalloff());
		}

		if (bSolidColor)
		{
			UniformUtil.SetValueVec4("cSkyAmbient", 0.0f, 0.0f, 0.0f, 0.0f);
		}

		UniformUtil.SetValueMat44("gToPrevView", ToPrevViewMatrix);
		UniformUtil.SetValueMat44("gPrevProj", ViewManager.GetProjMatrix(true));
		UniformUtil.SetValueVec4("gVelocityParam", ViewManager.GetFar(), 0.0f, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	ShaderDataManager.BindScreenQuad();
	ShaderDataManager.DrawScreenQuad();

	DrawManager->GetPixelManager().EndSkyRenderTarget();
}

void ml::DrPixelSkydome::RenderBackgroundColor(const mm::Col4& InColor)
{
	DrawManager->GetPixelManager().SetRenderViewport();
	DrawManager->GetPixelManager().SetColorTargets(ml::DrPixelGBufferColorTargetFlag_HDR);

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_skyRender);

	Shader.SetDeclarationByName("DEB_SKY_VISIBILITY", 2);
	Shader.SetDeclarationByName("DEB_SKY_AMBIENT", 1);
	Shader.SetDeclarationByName("OUTPUT_VELOCITY", 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueMat44("proj", ViewManager.GetInvProjMatrix());
		UniformUtil.SetValueVec4("cSkyAmbient", InColor.R, InColor.G, InColor.B, InColor.A);
		UniformUtil.EndUniformBlock();
	}

	ShaderDataManager.BindScreenQuad();
	ShaderDataManager.DrawScreenQuad();
}
