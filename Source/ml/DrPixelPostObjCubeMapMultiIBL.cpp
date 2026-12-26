#include "DrPixelPostObjCubeMapMultiIBL.h"

#include "DrAPCache.h"
#include "DrFogManager.h"
#include "DrLightManager.h"
#include "DrLightObjGlobalIBL.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdLightGlobalIBL.h"
#include "DrShdLightManager.h"
#include "DrShdManager.h"
#include "DrSHUtil.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjCubeMapMultiIBL::DrPixelPostObjCubeMapMultiIBL(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	CubeTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	CubeTarget->InitializeColorTargetCubeArray(64, 64, 32, 6, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	CubeTarget->SetDebugName("Cube map multi IBL");
}

ml::DrPixelPostObjCubeMapMultiIBL::~DrPixelPostObjCubeMapMultiIBL()
{
	mm::Delete(DrawManager->GetSysMem(), CubeTarget);
}

void ml::DrPixelPostObjCubeMapMultiIBL::Render()
{
	for (auto Iter = Requests.Iter(); Iter; ++Iter)
	{
		const ml::DrShdMultiIBLRequest& Request = *Iter;

		if (*Request.StatePtr != ml::DrShdMultiIBLRequestState_Queue)
		{
			Iter.RemoveCurrent();
		}
	}

	if (DrawManager->IsIBLSkip())
	{
		return;
	}

	for (const ml::DrShdMultiIBLRequest& Request : Requests)
	{
		if (*Request.StatePtr == ml::DrShdMultiIBLRequestState_Queue)
		{
			RelightCubeMap(Request);
			GenerateSHMatrices(Request);

			*Request.StatePtr = ml::DrShdMultiIBLRequestState_Completed;
		}
	}

	DrawManager->GetShaderManager().GetLightManager().GetGlobalIBL().UpdateUniformBlock();
}

bool ml::DrPixelPostObjCubeMapMultiIBL::AddRequest(ml::DrLightObjGlobalIBL* InLightObj, uint32 InLayerIndex, mm::Mat44* InSHMatrices, ml::DrShdMultiIBLRequestState* InStatePtr)
{
	if (Requests.IsFull())
	{
		return false;
	}

	uint32 ExistingCount = 0;

	for (const ml::DrShdMultiIBLRequest& Request : Requests)
	{
		if (Request.LightObj == InLightObj)
		{
			if (*Request.StatePtr == ml::DrShdMultiIBLRequestState_Queue)
			{
				return false;
			}

			ExistingCount++;

			if (ExistingCount >= ml::MULTI_IBL_REQ_MAX)
			{
				return false;
			}
		}
	}

	ml::DrShdMultiIBLRequest& Request = Requests.PushBack();

	Request.LightObj = InLightObj;
	Request.LayerIndex = InLayerIndex;
	Request.SHMatrices = InSHMatrices;
	Request.StatePtr = InStatePtr;

	*Request.StatePtr = ml::DrShdMultiIBLRequestState_Queue;

	return true;
}

void ml::DrPixelPostObjCubeMapMultiIBL::CancelRequest(ml::DrLightObjGlobalIBL* InLightObj)
{
	for (const ml::DrShdMultiIBLRequest& Request : Requests)
	{
		if (Request.LightObj == InLightObj)
		{
			*Request.StatePtr = ml::DrShdMultiIBLRequestState_Canceled;
		}
	}
}

void ml::DrPixelPostObjCubeMapMultiIBL::RelightCubeMap(const ml::DrShdMultiIBLRequest& InRequest)
{
	GRL_DRAW_SCOPE("Cube map multi IBL");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrLightManager& LightManager = DrawManager->GetLightManager();
	const ml::DrFogManager& FogManager = DrawManager->GetFogManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_reLightCubeMap2);

	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	ml::DrLightObjGlobalIBL* LightObj = InRequest.LightObj;
	uint32 ChannelTextureCount = LightObj->GetTextureCount();
	bool bFog = FogManager.IsFogEnable();
	bool bStaticIBL = DrawManager->IsStaticIBL() and (ChannelTextureCount > ml::DrGlobalIBLSHChannel_Static);

	Shader.SetDeclarationByName("ENABLE_FOG", bFog ? 1 : 2);
	Shader.SetDeclarationByName("ENABLE_STATIC", bStaticIBL ? 1 : 2);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	static constexpr const char* ChannelTextureNames[] =
	{
		"gTWhiteDir",
		"gTWhiteDirWithShadow",
		"gTFogSky",
		"gTFogSun",
		"gTFogSide",
		"gTAmbient",
		"gTStatic",
	};

	APCache.BeginTextureSamplingCube(ml::DrAPTextureFilter_Linear, true);

	for (uint32 i = 0; i < ChannelTextureCount; ++i)
	{
		uint32 TexLocation = Program->GetTextureLocation(ChannelTextureNames[i]);

		APCache.SetTexture(LightObj->GetTexture(i), TexLocation);
	}

	uint32 SkyLightCount = LightManager.GetSkyLightCount();
	mm::Col3 AmbientColor = LightManager.GetAmbientColor() + LightObj->GetAmbientColor();
	mm::Col3 SunLightColor;
	mm::Vec3 SunLightDir;
	float SunLightShadowStrength = LightManager.GetSunLightShadowStrength();
	mm::Col3 SkyLightColor;
	mm::Vec3 SkyLightDir;

	if (SkyLightCount > 0)
	{
		SunLightColor = LightManager.GetSkyLightColor(0);
		SunLightDir = LightManager.GetSkyLightDirection(0);
	}
	else
	{
		SunLightColor = mm::Col3::Black;
		SunLightDir = mm::Vec3::UnitZ;
	}

	if (SkyLightCount > 1)
	{
		SkyLightColor = LightManager.GetSkyLightColor(1);
		SkyLightDir = LightManager.GetSkyLightDirection(1);
	}
	else
	{
		SkyLightColor = mm::Col3::Black;
		SkyLightDir = mm::Vec3::UnitZ;
	}

	grlib::UniformUtility CommonUniformUtil(Program, "U_CMN");

	if (CommonUniformUtil.BeginUniformBlock())
	{
		if (grlib::BufferWriter Writer = CommonUniformUtil.GetValue("gLgt[0]"))
		{
			Writer.Vec3(AmbientColor);
			Writer.Float(mm::Math::Rcp(MM_PI));

			Writer.Vec3(SunLightColor);
			Writer.Float(SunLightShadowStrength);
			Writer.Vec3(-SunLightDir);
			Writer.Float(1.0f);

			Writer.Vec3(SkyLightColor);
			Writer.Float(PixelManager->GetGamma());
			Writer.Vec3(-SkyLightDir);
			Writer.Float(0.0f);
		}

		if (bFog)
		{
			if (grlib::BufferWriter Writer = CommonUniformUtil.GetValue("gParm[0]"))
			{
				Writer.Vec3(mm::Vec3::UnitY);
				Writer.Float(FogManager.GetSkyIntensity() * LightObj->GetSkyIntensity());
				Writer.Vec3(-LightManager.GetSunDirection());
				Writer.Float(0.0f);
				Writer.Vec3(FogManager.GetColor());
				Writer.Float(0.0f);
				Writer.Vec3(FogManager.GetHorizonColor());
				Writer.Float(FogManager.GetHorizonFalloff());
				Writer.Vec3(FogManager.GetSunColor());
				Writer.Float(FogManager.GetSunFalloff());
			}
		}

		CommonUniformUtil.EndUniformBlock();
	}

	grlib::UniformUtility PassUniformUtil(Program, "U_PASS");

	uint32 MatrixValueOffset = PassUniformUtil.GetValueOffset("gmat");
	uint32 LevelValueOffset = PassUniformUtil.GetValueOffset("glod");

	ShaderDataManager.BindScreenQuadTex();

	uint32 LevelCount = CubeTarget->GetLevelCount();

	for (uint32 i = 0; i < grlib::CubeFace_COUNT; ++i)
	{
		grlib::CubeFace Face = grlib::CubeFace(i);

		for (uint32 j = 0; j < LevelCount; ++j)
		{
			grlib::State::ClearTargets();

			CubeTarget->BindColorTargetLayer((InRequest.LayerIndex* grlib::CubeFace_COUNT) + Face, j);

			grlib::State::SetViewport(CubeTarget->GetViewport(j));

			if (grlib::BufferWriter PassWriter = PassUniformUtil.BeginUniformBlock())
			{
				PassWriter.SetCursor(MatrixValueOffset);
				PassWriter.Mat44(GetCubeFaceMatrix(Face));

				PassWriter.SetCursor(LevelValueOffset);
				PassWriter.Vec4(j, 0, 0, 0);

				PassUniformUtil.EndUniformBlock();
			}

			ShaderDataManager.DrawScreenQuad();
		}
	}

	grlib::State::BarrierColorRead(CubeTarget);
}

void ml::DrPixelPostObjCubeMapMultiIBL::GenerateSHMatrices(const ml::DrShdMultiIBLRequest& InRequest)
{
	const ml::DrLightManager& LightManager = DrawManager->GetLightManager();
	const ml::DrFogManager& FogManager = DrawManager->GetFogManager();
	ml::DrLightObjGlobalIBL* LightObj = InRequest.LightObj;
	uint32 ChannelTextureCount = LightObj->GetTextureCount();

	bool bFog = FogManager.IsFogEnable();
	bool bStaticIBL = DrawManager->IsStaticIBL() and (ChannelTextureCount > ml::DrGlobalIBLSHChannel_Static);

	mm::Col3 AmbientColor = LightManager.GetAmbientColor() + LightObj->GetAmbientColor();
	mm::Col3 SunColor = LightManager.GetSkyLightColor(0) * mm::Col3(LightObj->GetSunIntensity());
	float SunShadowStrength = LightManager.GetSunLightShadowStrength();

	mm::Col3 FogColor = FogManager.GetColor() * mm::Col3(FogManager.GetSkyIntensity() * LightObj->GetSkyIntensity());
	mm::Col3 FogHorizonColor = FogManager.GetHorizonColor();
	mm::Col3 FogSunColor = FogManager.GetSunColor() * mm::Col3(FogManager.GetDensity());

	mm::Mem::ZeroN(InRequest.SHMatrices, 3);

	for (uint32 i = 0; i < 3; ++i)
	{
		mm::Mat44& SHMatrix = InRequest.SHMatrices[i];

		mm::Mat44 SunSHMatrix = ml::DrSHUtil::Lerp(LightObj->GetSHMatrix(ml::DrGlobalIBLSHChannel_Sun, i), LightObj->GetSHMatrix(ml::DrGlobalIBLSHChannel_SunShadow, i), SunShadowStrength);
		mm::Mat44 AmbientSHMatrix = LightObj->GetSHMatrix(ml::DrGlobalIBLSHChannel_Ambient, i);

		SHMatrix = ml::DrSHUtil::Add(SHMatrix, ml::DrSHUtil::Mul(SunSHMatrix, SunColor[i]));
		SHMatrix = ml::DrSHUtil::Add(SHMatrix, ml::DrSHUtil::Mul(AmbientSHMatrix, AmbientColor[i]));

		if (bStaticIBL)
		{
			mm::Mat44 StaticSHMatrix = LightObj->GetSHMatrix(ml::DrGlobalIBLSHChannel_Static, i);

			SHMatrix = ml::DrSHUtil::Add(SHMatrix, StaticSHMatrix);
		}

		if (bFog)
		{
			mm::Mat44 FogSkySHMatrix = LightObj->GetSHMatrix(ml::DrGlobalIBLSHChannel_FogSky, i);
			mm::Mat44 FogHorizonSHMatrix = LightObj->GetSHMatrix(ml::DrGlobalIBLSHChannel_FogHorizon, i);
			mm::Mat44 FogSunSHMatrix = LightObj->GetSHMatrix(ml::DrGlobalIBLSHChannel_FogSun, i);

			SHMatrix = ml::DrSHUtil::Add(SHMatrix, ml::DrSHUtil::Mul(FogSkySHMatrix, FogColor[i]));
			SHMatrix = ml::DrSHUtil::Add(SHMatrix, ml::DrSHUtil::Mul(FogHorizonSHMatrix, FogHorizonColor[i]));
			SHMatrix = ml::DrSHUtil::Add(SHMatrix, ml::DrSHUtil::Mul(FogSunSHMatrix, FogSunColor[i]));
		}
	}
}

mm::Mat44 ml::DrPixelPostObjCubeMapMultiIBL::GetCubeFaceMatrix(grlib::CubeFace InFace) const
{
	switch (InFace)
	{
		case grlib::CubeFace_XP:
			return mm::Mat44::Yaw(mm::Math::DegToRad(90));
		case grlib::CubeFace_XN:
			return mm::Mat44::Yaw(mm::Math::DegToRad(-90));
		case grlib::CubeFace_YP:
			return mm::Mat44::Pitch(mm::Math::DegToRad(90));
		case grlib::CubeFace_YN:
			return mm::Mat44::Pitch(mm::Math::DegToRad(-90));
		case grlib::CubeFace_ZP:
			return mm::Mat44::Identity;
		case grlib::CubeFace_ZN:
			return mm::Mat44::Yaw(mm::Math::DegToRad(180));
	}

	MM_UNREACHABLE();
}

grlib::Texture* ml::DrPixelPostObjCubeMapMultiIBL::GetCubeTexture() const
{
	return CubeTarget;
}
