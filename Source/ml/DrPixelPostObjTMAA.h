#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

enum DrPixelPostObjTMAAFlag : uint8
{
	DrPixelPostObjTMAAFlag_ClearHistory,
	DrPixelPostObjTMAAFlag_ClearTargets,
	DrPixelPostObjTMAAFlag_History,
	DrPixelPostObjTMAAFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelPostObjTMAAFlag, DrPixelPostObjTMAAFlags);

class DrPixelPostObjTMAA : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjTMAA(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjTMAA();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Render();
	void RenderResolve();
	void RenderUpscaleSharpen();
	grlib::ColorTarget* GetBloomColorTarget() const;
	float GetSharpness() const;

private:
	grlib::ColorTarget* HDRColorTarget_Dbl[2] = {};
	grlib::ColorTarget* BloomColorTarget_Dbl[2] = {};
	ml::DrPixelPostObjTMAAFlags Flags;
};

MM_NAMESPACE_END()
