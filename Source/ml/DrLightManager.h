#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrLightManager : public mm::NoCopy
{
public:
	explicit DrLightManager(ml::DrManager* InDrawManager);
	~DrLightManager();
	void BeginUpdateView();
	void EndUpdateView();
	void UpdateView();
	ml::DrLightObjAmbient* CreateAmbientLight();
	ml::DrLightObjDirectional* CreateDirectionalLight();
	ml::DrLightObjPoint* CreatePointLight();
	ml::DrLightObjPoint* CreateInstantPointLight();
	ml::DrLightObjSpot* CreateSpotLight();
	ml::DrLightObjSpot* CreateInstantSpotLight();
	void ReleaseAmbientLight(ml::DrLightObjAmbient* InLightObj);
	void ReleaseDirectionalLight(ml::DrLightObjDirectional* InLightObj);
	void ReleasePointLight(ml::DrLightObjPoint* InLightObj);
	void ReleaseInstantPointLight(ml::DrLightObjPoint* InLightObj);
	void ReleaseSpotLight(ml::DrLightObjSpot* InLightObj);
	void ReleaseInstantSpotLight(ml::DrLightObjSpot* InLightObj);
	void ReleaseAllAmbientLights();
	void ReleaseAllDirectionalLights();
	void ReleaseAllPointLights();
	void ReleaseAllSpotLights();
	void ReleaseAllLights();
	void ReleaseDefaultLights();
	void UpdateAmbient();
	void UpdateDirectional();
	void UpdatePoint();
	void UpdateSpot();
	void EndUpdatePoint();
	void EndUpdateSpot();
	void SetAmbientColor(const mm::Col3& InColor);
	void RegisterDirectionalLight(ml::DrLightObjDirectional* InLightObj);
	void RegisterPointLight(ml::DrLightObjPoint* InLightObj);
	void RegisterSpotLight(ml::DrLightObjSpot* InLightObj);
	bool IsSunLight() const;
	mm::Col3 GetAmbientColor() const;
	uint32 GetSkyLightCount() const;
	mm::Col3 GetSkyLightColor(uint32 InIndex) const;
	mm::Vec3 GetSkyLightDirection(uint32 InIndex) const;
	mm::Col3 GetSunColor() const;
	mm::Vec3 GetSunDirection() const;
	float GetSunLightShadowStrength() const;
	float GetSkyLuminance() const;
	mm::Vec3 GetToonShadingDir() const;

private:
	static constexpr uint32 SKY_LIGHT_MAX = 2;

	ml::DrManager* DrawManager = nullptr;
	ml::DrShdLightManager* ShaderLightManager = nullptr;
	mm::IntrusiveList<ml::DrLightObjAmbient> AmbientLights;
	mm::IntrusiveList<ml::DrLightObjDirectional> DirectionalLights;
	mm::IntrusiveList<ml::DrLightObjPoint> PointLights;
	mm::IntrusiveList<ml::DrLightObjSpot> SpotLights;
	mm::IntrusiveList<ml::DrLightObjAmbient> PendingAddAmbientLights_Dbl[2];
	mm::IntrusiveList<ml::DrLightObjDirectional> PendingAddDirectionalLights_Dbl[2];
	mm::IntrusiveList<ml::DrLightObjPoint> PendingAddPointLights_Dbl[2];
	mm::IntrusiveList<ml::DrLightObjPoint> PendingAddInstantPointLights;
	mm::IntrusiveList<ml::DrLightObjSpot> PendingAddSpotLights_Dbl[2];
	mm::IntrusiveList<ml::DrLightObjSpot> PendingAddInstantSpotLights;
	mm::Col3 AmbientColor;
	mm::Col3 SunColor;
	mm::Vec3 SunDirection;
	mm::Vec3 SunViewDirection;
	float SunShadowStrength;
	mm::Col3 SkyLightColors[SKY_LIGHT_MAX];
	mm::Vec3 SkyLightDirections[SKY_LIGHT_MAX];
	uint32 SkyLightCount = 0;
	bool bFallbackSunLight = false;
	bool bSunLight = false;
	mm::Vec3 ToonShadingDir = mm::Vec3::Zero;
	ml::DrLightObjAmbient* DefaultAmbientLight = nullptr;
	ml::DrLightObjDirectional* DefaultSunLight = nullptr;
};

MM_NAMESPACE_END()
