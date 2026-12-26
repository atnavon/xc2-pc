#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

#include "grlib/ColorTarget.h"

MM_NAMESPACE(ml)

enum DrPixelPostObjPersistFlag : uint8
{
	DrPixelPostObjPersistFlag_Render,
	DrPixelPostObjPersistFlag_Capture,
	DrPixelPostObjPersistFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelPostObjPersistFlag, DrPixelPostObjPersistFlags);

class DrPixelPostObjPersist : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjPersist(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjPersist();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Render();
	void RenderCapture();
	void RenderPresent();
	void SetEnable(bool bInEnable);

private:
	ml::DrPixelPostObjPersistFlags Flags;
	grlib::ColorTarget CaptureTarget;
};

MM_NAMESPACE_END()
