#include "DrPixelPostObjVolume.h"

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

#ifdef SWITCH2_EDITION
static constexpr float GOD_RAY_STEP_COUNT = 64.0f;
#else
static constexpr float GOD_RAY_STEP_COUNT = 32.0f;
#endif

ml::DrPixelPostObjVolume::DrPixelPostObjVolume(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	DownTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DownTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	VolumeTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	Flags.Set(ml::DrPixelPostObjVolumeFlag_ClearHistory);
}

ml::DrPixelPostObjVolume::~DrPixelPostObjVolume()
{
	mm::Delete(DrawManager->GetSysMem(), DownTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), DownTarget_Dbl[1]);
	mm::Delete(DrawManager->GetSysMem(), VolumeTarget);
}

void ml::DrPixelPostObjVolume::InitializeTargets(ml::DrViewResizeState InState)
{
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;
	uint16 TargetWidth = RenderWidth / 5;
	uint16 TargetHeight = RenderHeight / 5;

	if (InState == ml::DrViewResizeState_Both)
	{
		DownTarget_Dbl[0]->InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownTarget_Dbl[1]->InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownTarget_Dbl[0]->SetDebugName("Volume down");
		DownTarget_Dbl[1]->SetDebugName("Volume down");

		Flags.Set(ml::DrPixelPostObjVolumeFlag_ClearHistory);
	}
	else
	{
		DownTarget_Dbl[ml::DrDblNow]->InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownTarget_Dbl[ml::DrDblNow]->SetDebugName("Volume down");
	}

	if (InState != ml::DrViewResizeState_Odd)
	{
		VolumeTarget->InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		VolumeTarget->SetDebugName("Volume");
	}
}

void ml::DrPixelPostObjVolume::Render()
{
	GRL_DRAW_SCOPE("Volume");

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();

	if (DrawManager->GetPostParams().bTMAA)
	{
		RenderDownscaleTemporal();
	}
	else
	{
		RenderDownscale();
	}

	RenderVolume();
}

void ml::DrPixelPostObjVolume::RenderDownscale()
{
	GRL_DRAW_SCOPE("Downscale");

	grlib::State::BarrierColorRead(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Volume));
	grlib::State::SetColorTargetOnly(DownTarget_Dbl[ml::DrDblNow], true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_pixelRen);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	uint32 VolumeTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Volume), VolumeTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(DownTarget_Dbl[ml::DrDblNow]);
}

void ml::DrPixelPostObjVolume::RenderDownscaleTemporal()
{
	GRL_DRAW_SCOPE("Downscale temporal");

	grlib::State::BarrierColorRead(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Volume));
	grlib::State::SetColorTargetOnly(DownTarget_Dbl[ml::DrDblNow], true);

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_vlmTmss);

	bool bClear = Flags.Test(ml::DrPixelPostObjVolumeFlag_ClearHistory);

	Flags.Clear(ml::DrPixelPostObjVolumeFlag_ClearHistory);

	Shader.SetDeclarationByName("DECL_EXEC_CLEAR", bClear ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float TanHalfFov = mm::Math::Tan(ViewManager.GetFov() * 0.5f);

		UniformUtil.SetValueVec4("gFragCoordToUV", 1.0f / DownTarget_Dbl[ml::DrDblNow]->GetWidth(), 1.0f / DownTarget_Dbl[ml::DrDblNow]->GetHeight(), 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gUVToScreen", 2.0f, 2.0f, -1.0f, -1.0f);
		UniformUtil.SetValueVec4("gScreenToUV", 0.5f, 0.5f, 0.5f, 0.5f);
		UniformUtil.SetValueVec4("gScreenToViewPos", TanHalfFov * ViewManager.GetAspect(), TanHalfFov, 0.0f, 0.0f);
		UniformUtil.SetValueMat44("gInvView", ViewManager.GetInvViewMatrix());
		UniformUtil.SetValueMat44("gPrevView", ViewManager.GetPrevViewMatrix());
		UniformUtil.SetValueMat44("gProj", ViewManager.GetProjMatrix(true));
		UniformUtil.SetValueVec4("gParam", 0.7388f, 100.0f, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 VolumeTexLocation = Program->GetTextureLocation("gTCurrent");
	uint32 PrevVolumeTexLocation = Program->GetTextureLocation("gTPrev");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDepth");
	uint32 PrevDepthTexLocation = Program->GetTextureLocation("gTPrevDepth");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Volume), VolumeTexLocation);
	APCache.SetTexture(DownTarget_Dbl[ml::DrDblNext], PrevVolumeTexLocation);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(false), DepthTexLocation);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(true), PrevDepthTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(DownTarget_Dbl[ml::DrDblNow]);
}

void ml::DrPixelPostObjVolume::RenderVolume()
{
	GRL_DRAW_SCOPE("Calc");

	grlib::State::SetColorTargetOnly(VolumeTarget, true);

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_vlmCalc);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		mm::Vec3 ScreenPos = mm::Mat44::TransformCoord(ViewManager.GetViewProjMatrix(true), VolumePosition);

		ScreenPos.X = mm::Math::Sat(0.5f + (ScreenPos.X * 0.5f));
		ScreenPos.Y = mm::Math::Sat(0.5f - (ScreenPos.Y * 0.5f));

		UniformUtil.SetValueVec4("tarUV", ScreenPos.X, ScreenPos.Y, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("ratio", PostParams.GodRayWeight, PostParams.GodRayDecay, PostParams.GodRayStrength / GOD_RAY_STEP_COUNT, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 VolumeTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DownTarget_Dbl[ml::DrDblNow], VolumeTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(VolumeTarget);
}

void ml::DrPixelPostObjVolume::SetVolumePosition(const mm::Vec3& InPosition)
{
	VolumePosition = InPosition;
}

grlib::Texture* ml::DrPixelPostObjVolume::GetVolumeTexture() const
{
	return VolumeTarget;
}
