#include "DrPixelPostObjShadowRaytrace.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjShadowRaytrace::DrPixelPostObjShadowRaytrace(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	RaytraceTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	TemporalRaytraceTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	TemporalRaytraceTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	BlurTargets[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	BlurTargets[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	Flags.Set(ml::DrPixelPostObjShadowRaytraceFlag_ClearHistory);
}

ml::DrPixelPostObjShadowRaytrace::~DrPixelPostObjShadowRaytrace()
{
	mm::Delete(DrawManager->GetSysMem(), RaytraceTarget);
	mm::Delete(DrawManager->GetSysMem(), TemporalRaytraceTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), TemporalRaytraceTarget_Dbl[1]);
	mm::Delete(DrawManager->GetSysMem(), BlurTargets[0]);
	mm::Delete(DrawManager->GetSysMem(), BlurTargets[1]);
}

void ml::DrPixelPostObjShadowRaytrace::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;
	uint16 TemporalWidth = RenderWidth;
	uint16 TemporalHeight = RenderHeight;
	uint16 CalcWidth = RenderWidth;
	uint16 CalcHeight = RenderHeight;

	if (PostParams.bIBLShadowHalfRes)
	{
		TemporalWidth /= 2;
		TemporalHeight /= 2;
	}

	switch (PostParams.ShadowRaytraceScaleLevel)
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
		TemporalRaytraceTarget_Dbl[0]->InitializeColorTarget(TemporalWidth, TemporalHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		TemporalRaytraceTarget_Dbl[0]->SetDebugName("Shadow raytrace temporal");

		TemporalRaytraceTarget_Dbl[1]->InitializeColorTarget(TemporalWidth, TemporalHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		TemporalRaytraceTarget_Dbl[1]->SetDebugName("Shadow raytrace temporal");

		Flags.Set(ml::DrPixelPostObjShadowRaytraceFlag_ClearHistory);
	}
	else
	{
		TemporalRaytraceTarget_Dbl[ml::DrDblNow]->InitializeColorTarget(TemporalWidth, TemporalHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		TemporalRaytraceTarget_Dbl[ml::DrDblNow]->SetDebugName("Shadow raytrace temporal");
	}

	if (InState != ml::DrViewResizeState_Odd)
	{
		RaytraceTarget->InitializeColorTarget(CalcWidth, CalcHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		RaytraceTarget->SetDebugName("Shadow raytrace");

		BlurTargets[0]->InitializeColorTarget(TemporalWidth, TemporalHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		BlurTargets[0]->SetDebugName("Shadow raytrace blur hor");

		BlurTargets[1]->InitializeColorTarget(TemporalWidth, TemporalHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		BlurTargets[1]->SetDebugName("Shadow raytrace blur vert");
	}
}

void ml::DrPixelPostObjShadowRaytrace::Render()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (not PostParams.bShadowRaytrace)
	{
		return;
	}

	GRL_DRAW_SCOPE("Shadow raytrace");

	RaytraceTarget->ClearColor(mm::Col4::Black.V);

	RenderRaytrace();

	if (bBlur)
	{
		BlurTargets[0]->ClearColor(mm::Col4::Black.V);
		BlurTargets[1]->ClearColor(mm::Col4::Black.V);

		RenderBlur(1, RaytraceTarget, BlurTargets[0]);
		RenderBlur(2, BlurTargets[0], BlurTargets[1]);
	}

	if (not PostParams.bIBLShadowTemporal)
	{
		RenderTemporal();
	}
}

void ml::DrPixelPostObjShadowRaytrace::RenderRaytrace()
{
	GRL_DRAW_SCOPE("Raytrace");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetStencilStateOff();

	if (PostParams.bUnbranchToDepth)
	{
		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_Equal);
		grlib::State::SetTargets(RaytraceTarget, PixelManager->GetUnbranchToDepthTarget(PostParams.ShadowRaytraceScaleLevel), true);
	}
	else
	{
		grlib::State::SetDepthStateOff();
		grlib::State::SetColorTargetOnly(RaytraceTarget, true);
	}

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetShadowShader(ml::DrShdDataShadowType_swRaytrace);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Near = ViewManager.GetNear();
		float Far = ViewManager.GetFar();

		mm::Vec3 LightDir;

		float Angle = mm::Math::DegToRad(PostParams.ShadowRaytraceAngle);
		float Pitch = mm::Math::DegToRad(PostParams.ShadowRaytracePitch);

		if (PostParams.ToonDirType == 1)
		{
			LightDir = DrawManager->GetLightManager().GetToonShadingDir();
		}
		else if (PostParams.ShadowRaytraceType == 0)
		{
			LightDir = -DrawManager->GetLightManager().GetSunDirection();
		}
		else if (PostParams.ShadowRaytraceType == 1)
		{
			mm::Vec3 SunDir = PixelManager->GetShadowCacheManager().GetLightDir();

			Pitch += mm::Math::ATan2(-SunDir.Y, mm::Vec3::LengthXZ(-SunDir));

			float PitchSin;
			float PitchCos;

			mm::Math::SinCos(Pitch, PitchSin, PitchCos);

			LightDir = mm::Vec3::Normalize(mm::Vec3(-SunDir.X * PitchCos, PitchSin, -SunDir.Z * PitchCos));
		}
		else if (PostParams.ShadowRaytraceType == 2)
		{
			LightDir = -PixelManager->GetShadowCacheManager().GetLightDir();
		}
		else if (PostParams.ShadowRaytraceType == 3)
		{
			mm::Vec3 SunDir = PixelManager->GetShadowCacheManager().GetLightDir();

			float PitchSin;
			float PitchCos;

			mm::Math::SinCos(Pitch, PitchSin, PitchCos);

			LightDir = mm::Vec3::Normalize(mm::Vec3(-SunDir.X * PitchCos, PitchSin, -SunDir.Z * PitchCos));
		}
		else if (PostParams.ShadowRaytraceType == 4)
		{
			float PitchSin;
			float PitchCos;

			mm::Math::SinCos(Pitch, PitchSin, PitchCos);

			float AngleSin;
			float AngleCos;

			mm::Math::SinCos(Angle, AngleSin, AngleCos);

			LightDir = mm::Vec3::Normalize(mm::Vec3(AngleSin * PitchCos, PitchSin, AngleCos * PitchCos));
		}
		else if (PostParams.ShadowRaytraceType == 5)
		{
			float PitchSin;
			float PitchCos;

			mm::Math::SinCos(Pitch, PitchSin, PitchCos);

			float AngleSin;
			float AngleCos;

			mm::Math::SinCos(Angle, AngleSin, AngleCos);

			LightDir = mm::Vec3::Normalize(mm::Vec3(-AngleSin * PitchCos, PitchSin, -AngleCos * PitchCos));

			mm::Vec3 CameraSide = mm::Vec3::Normalize(mm::Vec3::Cross(mm::Vec3::UnitY, ViewManager.GetCameraDir()));
			mm::Vec3 CameraForward = mm::Vec3::Normalize(mm::Vec3::Cross(CameraSide, mm::Vec3::UnitY));
			mm::Vec3 CameraUp = mm::Vec3::Normalize(mm::Vec3::Cross(CameraForward, CameraSide));

			LightDir = mm::Vec3::Normalize(mm::Mat44::TransformDir(mm::Mat44(CameraSide, CameraUp, CameraForward), LightDir));
		}

		mm::Vec3 LightDirView = mm::Mat44::TransformDir(ViewManager.GetViewRotationMatrix(), LightDir);

		UniformUtil.SetValueMat44("gProjInv", ViewManager.GetInvProjMatrix(true));
		UniformUtil.SetValueVec4("Params", PostParams.ShadowRaytraceDistance, PostParams.ShadowRaytraceMaxDepth, PostParams.ShadowRaytraceDepthBias, mm::ThreadRand::IntExc(0, 8));
		UniformUtil.SetValueVec4("UVToScreenPos", 2.0f, -2.0f, -1.0f, 1.0f);
		UniformUtil.SetValueVec4("LgtInfo", LightDirView.X, LightDirView.Y, LightDirView.Z, 0.0f);
		UniformUtil.SetValueMat44("gProj", ViewManager.GetProjMatrix(true));
		UniformUtil.SetValueVec4("gClipParam", Far - Near, Far * Near, Far, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 DownDepthTexLocation = Program->GetTextureLocation("gTDownDepth");
	uint32 ExportedStencilTexLocation = Program->GetTextureLocation("gTExpStencil");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Stencil), ExportedStencilTexLocation);

	APCache.BeginTextureSamplingBorderDepthMax();
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DownDepthTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(RaytraceTarget);
}

void ml::DrPixelPostObjShadowRaytrace::RenderBlur(uint32 InAxis, grlib::ColorTarget* InInputTarget, grlib::ColorTarget* InOutputTarget)
{
	GRL_DRAW_SCOPE_V("Blur %d", InAxis);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::State::SetColorTargetOnly(InOutputTarget, true);

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetShadowShader(ml::DrShdDataShadowType_swRaytraceBlur);

	Shader.SetDeclarationByName("TAP_AXIS", InAxis);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 InputWidth = InInputTarget->GetWidth();
		uint16 InputHeight = InInputTarget->GetHeight();
		mm::Vec2ui16 ReferenceSize = GetReferenceSize();
		uint16 HalfReferenceWidth = ReferenceSize.X / 2;
		uint16 HalfReferenceHeight = ReferenceSize.Y / 2;
		mm::Vec3 ViewUp = mm::Mat44::GetUp(ViewManager.GetViewMatrix());

		UniformUtil.SetValueVec4("gParam", 0.5f, 0.0f, PostParams.ShadowRaytraceDistance * 0.5f, 0.0f);
		UniformUtil.SetValueVec4("gViewUp", ViewUp.X, ViewUp.Y, ViewUp.Z, 0.0f);
		UniformUtil.SetValueVec4("gCoordToUV", 1.0f / HalfReferenceWidth, 1.0f / HalfReferenceHeight, 0.5f / HalfReferenceWidth, 0.5f / HalfReferenceHeight);
		UniformUtil.SetValueVec4("gScal", 1.0f - (1.0f / InputWidth), 1.0f - (1.0f / InputHeight), 0.5f / InputWidth, 0.5f / InputHeight);

		UniformUtil.EndUniformBlock();
	}

	uint32 SourceTexLocation = Program->GetTextureLocation("gTSource");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDepth");
	uint32 NormalTexLocation = Program->GetTextureLocation("gTNormal");
	uint32 RaytraceTexLocation = Program->GetTextureLocation("gTRaytrace");
	uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DepthTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(InInputTarget, SourceTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_NormalsAO), NormalTexLocation);
	APCache.SetTexture(RaytraceTarget, RaytraceTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(InOutputTarget);
}

void ml::DrPixelPostObjShadowRaytrace::RenderTemporal()
{
	GRL_DRAW_SCOPE("Temporal");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::State::SetColorTargetOnly(TemporalRaytraceTarget_Dbl[ml::DrDblNow], true);

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetShadowShader(ml::DrShdDataShadowType_swRaytraceTmss);

	bool bClear = Flags.Test(ml::DrPixelPostObjShadowRaytraceFlag_ClearHistory);

	Flags.Clear(ml::DrPixelPostObjShadowRaytraceFlag_ClearHistory);

	Shader.SetDeclarationByName("EXEC_CLEAR", bClear ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float TargetWidth = TemporalRaytraceTarget_Dbl[ml::DrDblNow]->GetWidth();
		float TargetHeight = TemporalRaytraceTarget_Dbl[ml::DrDblNow]->GetHeight();
		float TanHalfFov = mm::Math::Tan(ViewManager.GetFov() * 0.5f);
		float Aspect = ViewManager.GetAspect();

		UniformUtil.SetValueVec4("gFragCoordToUV", 1.0f / TargetWidth, 1.0f / TargetHeight, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gUVToScreen", 2.0f, 2.0f, -1.0f, -1.0f);
		UniformUtil.SetValueVec4("gScreenToUV", 0.5f, 0.5f, 0.5f, 0.5f);
		UniformUtil.SetValueVec4("gScreenToViewPos", TanHalfFov * Aspect, TanHalfFov, 0.0f, 0.0f);
		UniformUtil.SetValueMat44("gInvView", ViewManager.GetInvViewMatrix());
		UniformUtil.SetValueMat44("gPrevView", ViewManager.GetPrevViewMatrix());
		UniformUtil.SetValueMat44("gProj", ViewManager.GetProjMatrix(true));
		UniformUtil.SetValueVec4("gParam", 0.7388f, 0.71f, 1.0f / PostParams.ShadowRaytraceDistance, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 ShadowTexLocation = Program->GetTextureLocation("gTShadow");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDepth");
	uint32 PrevShadowTexLocation = Program->GetTextureLocation("gTPrevShadow");
	uint32 PrevDepthTexLocation = Program->GetTextureLocation("gTPrevDepth");
	uint32 VelocityTexLocation = Program->GetTextureLocation("gTVelocity");

	APCache.BeginTextureSamplingBorderWhite();
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DepthTexLocation);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(true), PrevDepthTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(GetRaytraceTarget(), ShadowTexLocation);
	APCache.SetTexture(TemporalRaytraceTarget_Dbl[ml::DrDblNext], PrevShadowTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Velocity), VelocityTexLocation);

	ShaderDataManager.BindScreenTriangle();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(TemporalRaytraceTarget_Dbl[ml::DrDblNow]);
}

void ml::DrPixelPostObjShadowRaytrace::RenderDebug()
{
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;

	switch (DrawManager->GetDebugRenderMode())
	{
		case ml::DrDebugRenderMode_ShadowRaytraceRayMarch:
			PixelManager->RenderDebug(RaytraceTarget, 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_ShadowRaytraceBlur:
			PixelManager->RenderDebug(BlurTargets[1], 0, 0, RenderWidth, RenderHeight);
			break;
		case ml::DrDebugRenderMode_ShadowRaytraceTemporal:
			PixelManager->RenderDebug(TemporalRaytraceTarget_Dbl[ml::DrDblNow], 0, 0, RenderWidth, RenderHeight);
			break;
	}
}

grlib::Texture* ml::DrPixelPostObjShadowRaytrace::GetOutputTexture()
{
	return TemporalRaytraceTarget_Dbl[ml::DrDblNow];
}

grlib::ColorTarget* ml::DrPixelPostObjShadowRaytrace::GetRaytraceTarget()
{
	if (bBlur)
	{
		return BlurTargets[1];
	}
	else
	{
		return RaytraceTarget;
	}
}

grlib::ColorTarget* ml::DrPixelPostObjShadowRaytrace::GetTemporalRaytraceTarget(bool bInOld)
{
	return TemporalRaytraceTarget_Dbl[bInOld ? ml::DrDblNext : ml::DrDblNow];
}
