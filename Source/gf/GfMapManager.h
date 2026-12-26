#pragma once

#include "gf.h"

#include "GfMapCollision.h"
#include "GfMapEffect.h"
#include "GfMapNavi.h"
#include "GfSingleton.h"
#include "IGfEvent.h"
#include "IGfObjListener.h"

MM_NAMESPACE(gf)

class GfMapManager : public GfSingleton<GfMapManager>, public IGfEvent, public IGfObjListener
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void SetEnvTime(uint32 InHour, uint32 InMinute);
	static void SetEnvWeather(GfWeatherType InWeatherType, float InFadeDuration);
	static void DestroyObj();
	static void BuildMapData(GfObjHandle InObjHandle);
	static void DestroyMapData(GfObjHandle InObjHandle);
	static void CreateWind();
	static void DestroyWind();
	static bool IsMapReady();
	static bool IsExistDestroyObj();
	static uint32 GetMapId();
	static uint32 GetMapJumpId();
	static GfObjHandle GetObjHandle();
	static fw::ModelObj* GetModelObj();
	static fw::ColiObj* GetColiObj();
	static fw::EffectPack* GetEffectPack();

	GfMapManager();
	virtual ~GfMapManager() override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;

private:
	uint32 MapId = 0;
	uint32 MapJumpId = 0;
	GfObjHandle MapObjHandle;
	GfAssetHandle MapAssetHandle;
	GfMapCollision Collision;
	GfMapNavi Navi;
	GfMapEffect Effect;
	mm::Ref<fw::WindResource> WindResource;
};

MM_NAMESPACE_END()
