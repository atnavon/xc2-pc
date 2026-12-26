#include "DrLightManager.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrLightObjAmbient.h"
#include "DrLightObjDirectional.h"
#include "DrLightObjPoint.h"
#include "DrLightObjSpot.h"
#include "DrManager.h"
#include "DrPostParams.h"
#include "DrShdLightClustered.h"
#include "DrShdLightManager.h"
#include "DrShdManager.h"

#include "mm/Lock.h"

ml::DrLightManager::DrLightManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;
	ShaderLightManager = &InDrawManager->GetShaderManager().GetLightManager();

	AmbientColor = mm::Col3(0.2f);
	SunColor = mm::Col3(0.6f, 0.3f, 0.3f);
	SunDirection = mm::Vec3::Normalize(mm::Vec3(1.0f, -1.0f, -1.0f));
	SunViewDirection = mm::Vec3::UnitY;
	SunShadowStrength = 1.0f;

	DefaultAmbientLight = CreateAmbientLight();
	DefaultAmbientLight->SetColor(mm::Col3::White);

	DefaultSunLight = CreateDirectionalLight();
	DefaultSunLight->SetColor(mm::Col3(MM_PI));
	DefaultSunLight->SetDirection(SunDirection);
}

ml::DrLightManager::~DrLightManager()
{
	ReleaseAllLights();
}

void ml::DrLightManager::BeginUpdateView()
{
	bFallbackSunLight = false;
	bSunLight = false;
	SkyLightCount = 0;

	ShaderLightManager->BeginUpdateClustered();
}

void ml::DrLightManager::EndUpdateView()
{
	EndUpdatePoint();
	EndUpdateSpot();

	ShaderLightManager->EndUpdateClustered();

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.ToonDirType == 1)
	{
		mm::Vec3 CameraDir = ViewManager.GetCameraDir();

		ToonShadingDir = CameraDir;

		if (mm::Math::Abs(ToonShadingDir.Y) < 0.99999f)
		{
			mm::Vec2 ToCameraDir2D = -mm::Vec2::Normalize(mm::Vec2(CameraDir));
			float SunDir2DLength = mm::Vec3::LengthXZ(SunDirection);

			ToonShadingDir = mm::Vec3(ToCameraDir2D.X * SunDir2DLength, -SunDirection.Y, ToCameraDir2D.Y * SunDir2DLength);

			float SunUpAngle = mm::Math::ASin(-SunDirection.Y);
			float ViewUpAngle = mm::Math::ASin(-CameraDir.Y);

			if (SunUpAngle > 0.0f and ViewUpAngle < 0.0f)
			{
				float Elevation = mm::Math::Sat(((ViewUpAngle / MM_HALF_PI) * (PostParams.ToonDirElevation * 10.0f)) + 1.0f);

				ToonShadingDir.Y = Elevation * -SunDirection.Y;
				ToonShadingDir = mm::Vec3::Normalize(ToonShadingDir);
			}
		}
	}
	else
	{
		ToonShadingDir = -SunDirection;
	}

	ml::DrDrawWorkInfo& WorkInfo = DrawManager->GetWorkInfo();

	WorkInfo.AmbientColor = AmbientColor;
	WorkInfo.SunColor = SunColor;
	WorkInfo.SunDirection = SunDirection;
	WorkInfo.SunViewDirection = mm::Mat44::TransformDir(ViewManager.GetViewMatrix(), -SunDirection);

	if (bSunLight)
	{
		WorkInfo.SunShadowStrength = SunShadowStrength;
	}
	else
	{
		WorkInfo.SunShadowStrength = 0.0f;
	}
}

void ml::DrLightManager::UpdateView()
{
	UpdateAmbient();
	UpdateDirectional();
	UpdatePoint();
	UpdateSpot();
}

ml::DrLightObjAmbient* ml::DrLightManager::CreateAmbientLight()
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrLightObjAmbient* LightObj = mm::New<ml::DrLightObjAmbient>(MM_TAG_ALLOC(DrawManager->GetClassMem()), &DrawManager->GetPixelManager());

	PendingAddAmbientLights_Dbl[ml::DrDblNext].Add(LightObj);

	return LightObj;
}

ml::DrLightObjDirectional* ml::DrLightManager::CreateDirectionalLight()
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrLightObjDirectional* LightObj = mm::New<ml::DrLightObjDirectional>(MM_TAG_ALLOC(DrawManager->GetClassMem()), &DrawManager->GetPixelManager());

	PendingAddDirectionalLights_Dbl[ml::DrDblNext].Add(LightObj);

	return LightObj;
}

ml::DrLightObjPoint* ml::DrLightManager::CreatePointLight()
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrLightObjPoint* LightObj = mm::New<ml::DrLightObjPoint>(MM_TAG_ALLOC(DrawManager->GetClassMem()), &DrawManager->GetPixelManager());

	PendingAddPointLights_Dbl[ml::DrDblNext].Add(LightObj);

	return LightObj;
}

ml::DrLightObjPoint* ml::DrLightManager::CreateInstantPointLight()
{
	ml::DrLightObjPoint* LightObj = mm::New<ml::DrLightObjPoint>(MM_TAG_ALLOC(DrawManager->GetClassMem()), &DrawManager->GetPixelManager());

	PendingAddInstantPointLights.Add(LightObj);

	return LightObj;
}

ml::DrLightObjSpot* ml::DrLightManager::CreateSpotLight()
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrLightObjSpot* LightObj = mm::New<ml::DrLightObjSpot>(MM_TAG_ALLOC(DrawManager->GetClassMem()), &DrawManager->GetPixelManager());

	PendingAddSpotLights_Dbl[ml::DrDblNext].Add(LightObj);

	return LightObj;
}

ml::DrLightObjSpot* ml::DrLightManager::CreateInstantSpotLight()
{
	ml::DrLightObjSpot* LightObj = mm::New<ml::DrLightObjSpot>(MM_TAG_ALLOC(DrawManager->GetClassMem()), &DrawManager->GetPixelManager());

	PendingAddInstantSpotLights.Add(LightObj);

	return LightObj;
}

void ml::DrLightManager::ReleaseAmbientLight(ml::DrLightObjAmbient* InLightObj)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	InLightObj->Release();
}

void ml::DrLightManager::ReleaseDirectionalLight(ml::DrLightObjDirectional* InLightObj)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	InLightObj->Release();
}

void ml::DrLightManager::ReleasePointLight(ml::DrLightObjPoint* InLightObj)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	InLightObj->Release();
}

void ml::DrLightManager::ReleaseInstantPointLight(ml::DrLightObjPoint* InLightObj)
{
	InLightObj->ReleaseInstant();
}

void ml::DrLightManager::ReleaseSpotLight(ml::DrLightObjSpot* InLightObj)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	InLightObj->Release();
}

void ml::DrLightManager::ReleaseInstantSpotLight(ml::DrLightObjSpot* InLightObj)
{
	InLightObj->ReleaseInstant();
}

void ml::DrLightManager::ReleaseAllAmbientLights()
{
	AmbientLights.DeleteAll(DrawManager->GetClassMem());
	PendingAddAmbientLights_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddAmbientLights_Dbl[1].DeleteAll(DrawManager->GetClassMem());

	DefaultAmbientLight = nullptr;
}

void ml::DrLightManager::ReleaseAllDirectionalLights()
{
	DirectionalLights.DeleteAll(DrawManager->GetClassMem());
	PendingAddDirectionalLights_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddDirectionalLights_Dbl[1].DeleteAll(DrawManager->GetClassMem());

	DefaultSunLight = nullptr;
}

void ml::DrLightManager::ReleaseAllPointLights()
{
	PointLights.DeleteAll(DrawManager->GetClassMem());
	PendingAddPointLights_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddPointLights_Dbl[1].DeleteAll(DrawManager->GetClassMem());
	PendingAddInstantPointLights.DeleteAll(DrawManager->GetClassMem());
}

void ml::DrLightManager::ReleaseAllSpotLights()
{
	SpotLights.DeleteAll(DrawManager->GetClassMem());
	PendingAddSpotLights_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddSpotLights_Dbl[1].DeleteAll(DrawManager->GetClassMem());
	PendingAddInstantSpotLights.DeleteAll(DrawManager->GetClassMem());
}

void ml::DrLightManager::ReleaseAllLights()
{
	ReleaseAllAmbientLights();
	ReleaseAllDirectionalLights();
	ReleaseAllPointLights();
	ReleaseAllSpotLights();
}

void ml::DrLightManager::ReleaseDefaultLights()
{
	if (DefaultAmbientLight)
	{
		ReleaseAmbientLight(DefaultAmbientLight);

		DefaultAmbientLight = nullptr;
	}

	if (DefaultSunLight)
	{
		ReleaseDirectionalLight(DefaultSunLight);

		DefaultSunLight = nullptr;
	}
}

void ml::DrLightManager::UpdateAmbient()
{
	for (auto Iter = PendingAddAmbientLights_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrLightObjAmbient* LightObj = *Iter;

		Iter.RemoveCurrent();

		AmbientLights.Add(LightObj);
	}

	AmbientColor = mm::Col3(0.2f);

	bool bAmbientColorSet = false;

	for (auto Iter = AmbientLights.Iter(); Iter; ++Iter)
	{
		ml::DrLightObjAmbient* LightObj = *Iter;

		if (LightObj->IsPendingRelease())
		{
			Iter.DeleteCurrent(DrawManager->GetClassMem());
		}
		else
		{
			LightObj->Update(this);

			if (not bAmbientColorSet)
			{
				AmbientColor = LightObj->GetColor();

				bAmbientColorSet = true;
			}
		}
	}
}

void ml::DrLightManager::UpdateDirectional()
{
	for (auto Iter = PendingAddDirectionalLights_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrLightObjDirectional* LightObj = *Iter;

		Iter.RemoveCurrent();

		DirectionalLights.Add(LightObj);
	}

	SunColor = mm::Col3::Black;
	SunDirection = mm::Vec3::Normalize(mm::Vec3(1.0f, -1.0f, -1.0f));
	SunShadowStrength = 1.0f;

	for (auto Iter = DirectionalLights.Iter(); Iter; ++Iter)
	{
		ml::DrLightObjDirectional* LightObj = *Iter;

		if (LightObj->IsPendingRelease())
		{
			Iter.DeleteCurrent(DrawManager->GetClassMem());
		}
		else
		{
			LightObj->Update(this);

			RegisterDirectionalLight(LightObj);
		}
	}
}

void ml::DrLightManager::UpdatePoint()
{
	for (auto Iter = PendingAddPointLights_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrLightObjPoint* LightObj = *Iter;

		Iter.RemoveCurrent();

		PointLights.Add(LightObj);
	}
}

void ml::DrLightManager::UpdateSpot()
{
	for (auto Iter = PendingAddSpotLights_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrLightObjSpot* LightObj = *Iter;

		Iter.RemoveCurrent();

		SpotLights.Add(LightObj);
	}
}

void ml::DrLightManager::EndUpdatePoint()
{
	for (auto Iter = PendingAddInstantPointLights.Iter(); Iter; ++Iter)
	{
		ml::DrLightObjPoint* LightObj = *Iter;

		Iter.RemoveCurrent();

		PointLights.Add(LightObj);
	}

	const ml::DrCalcViewFrustumClipper& FrustumClipper = DrawManager->GetCalcManager().GetViewManager().GetFrustumClipper();

	for (auto Iter = PointLights.Iter(); Iter; ++Iter)
	{
		ml::DrLightObjPoint* LightObj = *Iter;

		if (LightObj->IsPendingRelease())
		{
			Iter.DeleteCurrent(DrawManager->GetClassMem());
		}
		else
		{
			LightObj->Update(this);
			LightObj->SetCulled(false);

			mm::Col3 Color = LightObj->GetColor();

			if (LightObj->IsSubtract())
			{
				if (Color.R >= 1.0f and Color.G >= 1.0f and Color.B >= 1.0f)
				{
					LightObj->SetCulled(true);
				}
			}
			else
			{
				if (Color.R <= 0.0f and Color.G <= 0.0f and Color.B <= 0.0f)
				{
					LightObj->SetCulled(true);
				}
			}

			if (not LightObj->IsCulled())
			{
				if (FrustumClipper.ClipTestSphere(LightObj->GetPosition(), LightObj->GetSize()))
				{
					LightObj->SetCulled(false);

					RegisterPointLight(LightObj);
				}
				else
				{
					LightObj->SetCulled(true);
				}
			}
		}
	}
}

void ml::DrLightManager::EndUpdateSpot()
{
	for (auto Iter = PendingAddInstantSpotLights.Iter(); Iter; ++Iter)
	{
		ml::DrLightObjSpot* LightObj = *Iter;

		Iter.RemoveCurrent();

		SpotLights.Add(LightObj);
	}

	const ml::DrCalcViewFrustumClipper& FrustumClipper = DrawManager->GetCalcManager().GetViewManager().GetFrustumClipper();

	for (auto Iter = SpotLights.Iter(); Iter; ++Iter)
	{
		ml::DrLightObjSpot* LightObj = *Iter;

		if (LightObj->IsPendingRelease())
		{
			Iter.DeleteCurrent(DrawManager->GetClassMem());
		}
		else
		{
			LightObj->Update(this);
			LightObj->SetCulled(false);

			mm::Col3 Color = LightObj->GetColor();

			if (LightObj->IsSubtract())
			{
				if (Color.R >= 1.0f and Color.G >= 1.0f and Color.B >= 1.0f)
				{
					LightObj->SetCulled(true);
				}
			}
			else
			{
				if (Color.R <= 0.0f and Color.G <= 0.0f and Color.B <= 0.0f)
				{
					LightObj->SetCulled(true);
				}
			}

			if (not LightObj->IsCulled())
			{
				if (FrustumClipper.ClipTestSphere(LightObj->GetPosition(), LightObj->GetSize()))
				{
					LightObj->SetCulled(false);

					RegisterSpotLight(LightObj);
				}
				else
				{
					LightObj->SetCulled(true);
				}
			}
		}
	}
}

void ml::DrLightManager::SetAmbientColor(const mm::Col3& InColor)
{
	AmbientColor = InColor;
}

void ml::DrLightManager::RegisterDirectionalLight(ml::DrLightObjDirectional* InLightObj)
{
	if (SkyLightCount >= SKY_LIGHT_MAX)
	{
		return;
	}

	float ShadowStrength = InLightObj->GetShadowStrength() * DrawManager->GetPostParams().SunShadowStrength;

	if (not bFallbackSunLight)
	{
		bFallbackSunLight = true;

		SunDirection = InLightObj->GetDirection();
		SunColor = InLightObj->GetColor();
		SunShadowStrength = ShadowStrength;
	}

	if (not bSunLight and ShadowStrength > 0.0f and InLightObj->IsShadow())
	{
		bSunLight = true;

		SunDirection = InLightObj->GetDirection();
		SunColor = InLightObj->GetColor();
		SunShadowStrength = ShadowStrength;

		for (uint32 i = SkyLightCount; i > 0; --i)
		{
			SkyLightDirections[i] = SkyLightDirections[i - 1];
			SkyLightColors[i] = SkyLightColors[i - 1];
		}

		SkyLightDirections[0] = InLightObj->GetDirection();
		SkyLightColors[0] = InLightObj->GetColor();
	}
	else
	{
		SkyLightDirections[SkyLightCount] = InLightObj->GetDirection();
		SkyLightColors[SkyLightCount] = InLightObj->GetColor();
	}

	SkyLightCount++;
}

void ml::DrLightManager::RegisterPointLight(ml::DrLightObjPoint* InLightObj)
{
	if (InLightObj->IsSubtract())
	{
		ShaderLightManager->GetClusteredSubtract().RegisterPointLight(InLightObj);
	}
	else
	{
		ShaderLightManager->GetClustered().RegisterPointLight(InLightObj);
	}
}

void ml::DrLightManager::RegisterSpotLight(ml::DrLightObjSpot* InLightObj)
{
	if (InLightObj->IsSubtract())
	{
		ShaderLightManager->GetClusteredSubtract().RegisterSpotLight(InLightObj);
	}
	else
	{
		ShaderLightManager->GetClustered().RegisterSpotLight(InLightObj);
	}
}

bool ml::DrLightManager::IsSunLight() const
{
	return bSunLight;
}

mm::Col3 ml::DrLightManager::GetAmbientColor() const
{
	return AmbientColor;
}

uint32 ml::DrLightManager::GetSkyLightCount() const
{
	return SkyLightCount;
}

mm::Col3 ml::DrLightManager::GetSkyLightColor(uint32 InIndex) const
{
	MM_ASSERT(InIndex < SkyLightCount);

	return SkyLightColors[InIndex];
}

mm::Vec3 ml::DrLightManager::GetSkyLightDirection(uint32 InIndex) const
{
	MM_ASSERT(InIndex < SkyLightCount);

	return SkyLightDirections[InIndex];
}

mm::Col3 ml::DrLightManager::GetSunColor() const
{
	return SunColor;
}

mm::Vec3 ml::DrLightManager::GetSunDirection() const
{
	return SunDirection;
}

float ml::DrLightManager::GetSunLightShadowStrength() const
{
	return SunShadowStrength;
}

float ml::DrLightManager::GetSkyLuminance() const
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	mm::Col3 ColorLuminance(0.299f, 0.587f, 0.114f);
	mm::Col3 SkyColor = (AmbientColor * mm::Col3(PostParams.SkyLuminanceAmbientIntensity)) + (SunColor * mm::Col3(PostParams.SkyLuminanceSunIntensity));

	return SkyColor.R * ColorLuminance.R + SkyColor.G * ColorLuminance.G + SkyColor.B * ColorLuminance.B;
}

mm::Vec3 ml::DrLightManager::GetToonShadingDir() const
{
	return ToonShadingDir;
}
