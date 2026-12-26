#include "DrPixelPostObjRain.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrIniManager.h"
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

ml::DrPixelPostObjRain::DrPixelPostObjRain(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
}

ml::DrPixelPostObjRain::~DrPixelPostObjRain()
{
}

void ml::DrPixelPostObjRain::Render()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (not PostParams.bRain)
	{
		return;
	}

	if (PostParams.RainStrength <= 0.0f)
	{
		return;
	}

	GRL_DRAW_SCOPE("Rain");

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullMode(grlib::CullMode_Front);

	grlib::ColorTarget* ColorTarget;

	if (PostParams.bRainHalfRes)
	{
		ColorTarget = PixelManager->GetEffectColorTarget();
		ColorTarget->ClearColor(mm::Col4::Transparent.V);

		grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add, grlib::BlendFactor_OneMinusDstAlpha, grlib::BlendFactor_One, grlib::BlendOp_Add);
	}
	else
	{
		ColorTarget = PixelManager->GetActiveColorBufferTarget();

		grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	}

	grlib::State::SetColorTargetOnly(ColorTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrPixelShadowCacheManager& ShadowCacheManager = PixelManager->GetShadowCacheManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_rain_drop_geom);

	grlib::State::BarrierDepthStencilRead(ShadowCacheManager.GetDepthTarget(ml::SCACHE_COVER_MAP_TABLE));

	Shader.SetDeclarationByName("DEB_DISP_ON", 2);
	Shader.SetDeclarationByName("INDOOR_OCC", PostParams.bRainIndoorOcclusion ? 1 : 2);
	Shader.SetDeclarationByName("USE_HW_SHW", 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	float DeltaTime = PostParams.RainSpeed * (DrawManager->GetSpeed() / 30.0f);
	mm::Vec4 LayerScale[6];
	mm::Vec4 LayerRange[3];
	mm::Vec4 LayerColor[3];

	for (uint32 i = 0; i < 3; ++i)
	{
		LayerOffsets[i] = mm::Math::Fmod(LayerOffsets[i] + DeltaTime * PostParams.RainLayerSpeed[i], 1.0f);

		float AngleSin;
		float AngleCos;

		mm::Math::SinCos(mm::Math::DegToRad(PostParams.RainLayerRotation[i]), AngleSin, AngleCos);

		LayerScale[i * 2 + 0] = mm::Vec4(PostParams.RainLayerFrequencyHor[i] * AngleCos, PostParams.RainLayerFrequencyVert[i] * 10.0f * AngleSin, ((AngleCos * -0.5f) + (AngleSin * -0.5f)) + 0.5f, 0.0f);
		LayerScale[i * 2 + 1] = mm::Vec4(PostParams.RainLayerFrequencyHor[i] * -AngleSin, PostParams.RainLayerFrequencyVert[i] * 10.0f * AngleCos, ((AngleSin * 0.5f) + (AngleCos * -0.5f)) + 0.5f - LayerOffsets[i], 0.0f);
		LayerRange[i] = mm::Vec4(PostParams.RainLayerRange[i], PostParams.RainLayerRange[i] * 5.0f, 0.0f, 0.0f);
		LayerColor[i] = mm::Vec4(PostParams.RainLayerColor[i].R, PostParams.RainLayerColor[i].G, PostParams.RainLayerColor[i].B, PostParams.RainLayerColor[i].A);
	}

	float PitchSin;
	float PitchCos;

	mm::Math::SinCos(mm::Math::DegToRad(PostParams.RainPitch), PitchSin, PitchCos);

	float YawSin;
	float YawCos;

	mm::Math::SinCos(mm::Math::DegToRad(PostParams.RainYaw), YawSin, YawCos);

	mm::Vec3 RainDir = -mm::Vec3(PitchSin * YawSin, PitchCos, PitchSin * YawCos);
	float WindStrength = PostParams.RainWindStrength / 100.0f;

	if (WindStrength > 0.0f)
	{
		mm::Vec3 WindDir = DrawManager->GetGlobalWind();

		if (not mm::Vec3::IsNearlyZero(WindDir))
		{
			RainDir.X += WindDir.X * WindStrength;
			RainDir.Z += WindDir.Z * WindStrength;
			RainDir = mm::Vec3::Normalize(RainDir);
		}
	}

	mm::Vec3 MeshDir = mm::Vec3::UnitY;
	float MeshRadius = 0.0f;
	float Angle = mm::Vec3::Dot(RainDir, -mm::Vec3::UnitY);

	if (Angle >= -0.9999f)
	{
		float Diameter = mm::Math::Sqrt((Angle + 1.0f) * 2.0f);

		MeshDir = mm::Vec3::Cross(-mm::Vec3::UnitY, RainDir) / Diameter;
		MeshRadius = Diameter * 0.5f;
	}

	mm::Vec3 MeshDir2 = MeshDir + MeshDir;
	mm::Mat44 MeshMatrix = mm::Mat44::Identity;

	MeshMatrix.S.X = 1.0f - ((MeshDir.Y * MeshDir2.Y) + (MeshDir.Z * MeshDir2.Z));
	MeshMatrix.S.Y = (MeshDir.X * MeshDir2.Y) + (MeshDir2.Z * MeshRadius);
	MeshMatrix.S.Z = (MeshDir.X * MeshDir2.Z) - (MeshDir2.Y * MeshRadius);
	MeshMatrix.U.X = (MeshDir.X * MeshDir2.Y) - (MeshDir2.Z * MeshRadius);
	MeshMatrix.U.Y = 1.0 - ((MeshDir.X * MeshDir2.X) + (MeshDir.Z * MeshDir2.Z));
	MeshMatrix.U.Z = (MeshDir.Y * MeshDir2.Z) + (MeshDir2.X * MeshRadius);
	MeshMatrix.F.X = (MeshDir.X * MeshDir2.Z) + (MeshDir2.Y * MeshRadius);
	MeshMatrix.F.Y = (MeshDir.Y * MeshDir2.Z) - (MeshDir2.X * MeshRadius);
	MeshMatrix.F.Z = 1.0 - ((MeshDir.X * MeshDir2.X) + (MeshDir.Y * MeshDir2.Y));

	mm::Mat44 WorldMatrix = mm::Mat44::Mul(mm::Mat44::Scaling(mm::Vec3(1.0f, 10.0f, 1.0f)), MeshMatrix);
	mm::Mat44 ViewMatrix = mm::Mat44::Mul(WorldMatrix, ViewManager.GetViewRotationMatrix());
	mm::Mat44 ViewProjMatrix = mm::Mat44::Mul(ViewMatrix, ViewManager.GetProjMatrix(true));
	float Brightness = (1.0f - PostParams.RainDarkness) * (1.0f / PixelManager->GetTonemapExposure());

	LayerRange[0].Z = 1.0f / ColorTarget->GetWidth();
	LayerRange[0].W = 1.0f / ColorTarget->GetHeight();

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueMat44("gView", ViewMatrix);
		UniformUtil.SetValueMat44("gViewProj", ViewProjMatrix);
		UniformUtil.SetValueVec4Array("gScal[0]", LayerScale);
		UniformUtil.SetValueVec4Array("gRadius[0]", LayerRange);
		UniformUtil.SetValueVec4Array("gColor[0]", LayerColor);
		UniformUtil.SetValueVec4("gLgtParam", Brightness, PostParams.RainStrength, 2.0f / ColorTarget->GetWidth(), 2.0f / ColorTarget->GetHeight());
		UniformUtil.SetValueVec4("gScreenInfo", 1.0f / ColorTarget->GetWidth(), 1.0f / ColorTarget->GetHeight(), 0.0f, 0.0f);
		UniformUtil.SetValueMat44("gShMat", ShadowCacheManager.GetShadowTextureMatrix(ml::SCACHE_COVER_MAP_TABLE));
		UniformUtil.SetValueVec4("gShOfs", 0.0f, 0.0f, ShadowCacheManager.GetDepthBias(ml::SCACHE_COVER_MAP_TABLE), 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 RainTexLocation = Program->GetTextureLocation("gTRainDrop");
	uint32 RainDepthTexLocation = Program->GetTextureLocation("gTRainDepth");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDep");
	uint32 ShadowTexLocation = Program->GetTextureLocation("gShw");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DrawManager->GetIniManager().GetRainTexture(), RainTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Repeat, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DrawManager->GetIniManager().GetRainDepthTexture(), RainDepthTexLocation);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DepthTexLocation);
	APCache.SetTexture(ShadowCacheManager.GetDepthTarget(ml::SCACHE_COVER_MAP_TABLE), ShadowTexLocation);

	ShaderDataManager.BindRainMesh();
	ShaderDataManager.DrawRainMesh();

	grlib::State::BarrierColorRead(ColorTarget);

	if (PostParams.bRainHalfRes)
	{
		grlib::State::SetCullMode(grlib::CullMode_Back);
		grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);

		grlib::State::SetColorTargetOnly(PixelManager->GetActiveColorBufferTarget(), true);

		ml::DrShdDataShader& CopyShader = ShaderDataManager.GetDebugShader(ml::DrShdDataDebugType_simpleTexture2D);

		CopyShader.SetDeclarationByName("MUL_SAMPLE", 1);
		CopyShader.SetDeclarationByName("TEX_TYPE", 1);
		CopyShader.SetDeclarationByName("DEGAMMA", 2);
		CopyShader.SetDeclarationByName("OUT_ALPHA", 1);
		CopyShader.BindShader(0);

		grlib::ShaderProgram* CopyProgram = CopyShader.GetActiveProgram();
		grlib::UniformUtility CopyUniformUtil(CopyProgram, "U_POST");

		if (CopyUniformUtil.BeginUniformBlock())
		{
			CopyUniformUtil.SetValueVec4("gMul", 1.0f, 1.0f, 1.0f, 1.0f);
			CopyUniformUtil.SetValueVec4("gOfs", 0.0f, 0.0f, 0.0f, 0.0f);
			CopyUniformUtil.SetValueVec4("gUvOfs", 1.0f, 1.0f, 0.0f, 0.0f);
			CopyUniformUtil.SetValueVec4("mulparm", 0.0f, 0.0f, 0.0f, 1.0f);

			CopyUniformUtil.EndUniformBlock();
		}

		uint32 InputTexLocation = CopyProgram->GetTextureLocation("s0");

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
		APCache.SetTexture(ColorTarget, InputTexLocation);

		ShaderDataManager.BindScreenQuadTex();
		ShaderDataManager.DrawScreenQuad();

		grlib::State::BarrierColorRead(PixelManager->GetActiveColorBufferTarget());
	}
}
