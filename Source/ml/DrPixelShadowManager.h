#pragma once

#include "ml.h"

#include "grlib/DepthStencilTarget.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

struct DrPixelShadowSharedTarget
{
	grlib::DepthStencilTarget DepthTarget;
	uint32 LightType = 0;
	uint32 UseCount = 0;
	uint32 TextureSize = 0;
};

class DrPixelShadowManager : public mm::NoCopy
{
public:
	explicit DrPixelShadowManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager);
	~DrPixelShadowManager();
	void Finalize();
	void BeginUpdateView();
	void EndUpdateView();
	ml::DrPixelShadowObjDirectional* CreateDirectionalShadowObj(ml::DrLightObjDirectional* InLightObj, uint32 InQuality);
	void ReleaseShadowObj(ml::DrPixelShadowObj* InShadowObj);
	bool RenderDirectionalShadows();
	void SetSunShadowObj(ml::DrPixelShadowObjDirectional* InShadowObj);
	bool AddSunShadowCaster(const mm::Vec3& InBoundsCenter, float InBoundsRadius);
	bool ClipTestSunShadowCaster(const mm::Vec3& InBoundsCenter, float InBoundsRadius);
	ml::DrPixelShadowObj* GetSunShadowObj();

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrPixelManager* PixelManager = nullptr;
	mm::IntrusiveList<ml::DrPixelShadowObj> ShadowObjs;
	ml::DrPixelShadowObjDirectional* SunShadowObj = nullptr;
	ml::DrPixelShadowSharedTarget SharedTargets[16];
};

MM_NAMESPACE_END()
