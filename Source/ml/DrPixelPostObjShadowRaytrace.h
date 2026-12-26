#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

enum DrPixelPostObjShadowRaytraceFlag : uint8
{
	DrPixelPostObjShadowRaytraceFlag_ClearHistory,
	DrPixelPostObjShadowRaytraceFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelPostObjShadowRaytraceFlag, DrPixelPostObjShadowRaytraceFlags);

class DrPixelPostObjShadowRaytrace : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjShadowRaytrace(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjShadowRaytrace();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Render();
	void RenderRaytrace();
	void RenderBlur(uint32 InAxis, grlib::ColorTarget* InInputTarget, grlib::ColorTarget* InOutputTarget);
	void RenderTemporal();
	void RenderDebug();
	grlib::Texture* GetOutputTexture();
	grlib::ColorTarget* GetRaytraceTarget();
	grlib::ColorTarget* GetTemporalRaytraceTarget(bool bInOld = false);

private:
	ml::DrPixelPostObjShadowRaytraceFlags Flags;
	bool bBlur = true;
	grlib::ColorTarget* RaytraceTarget = nullptr;
	grlib::ColorTarget* TemporalRaytraceTarget_Dbl[2] = {};
	grlib::ColorTarget* BlurTargets[2] = {};
};

MM_NAMESPACE_END()
