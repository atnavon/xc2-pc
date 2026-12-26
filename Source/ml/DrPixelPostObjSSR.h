#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

enum DrPixelPostObjSSRFlag : uint8
{
	DrPixelPostObjSSRFlag_Reset,
	DrPixelPostObjSSRFlag_ClearTargets,
	DrPixelPostObjSSRFlag_ClearHistory,
	DrPixelPostObjSSRFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelPostObjSSRFlag, DrPixelPostObjSSRFlags);

class DrPixelPostObjSSR : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjSSR(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjSSR();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Update();
	void Render();
	void RenderRaymarch();
	void RenderTemporal();
	void RenderDebug();
	grlib::Texture* GetReflectionsTexture();

private:
	ml::DrPixelPostObjSSRFlags Flags;
	grlib::ColorTarget* RaymarchTarget = nullptr;
	grlib::ColorTarget* DepthTarget = nullptr;
	grlib::ColorTarget* TemporalTarget_Dbl[2] = {};
};

MM_NAMESPACE_END()
