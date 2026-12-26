#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrCalcManager : public mm::NoCopy
{
public:
	explicit DrCalcManager(ml::DrManager* InDrawManager, uint8 InViewIndex);
	~DrCalcManager();
	void BeginUpdateView();
	void EndUpdateView();
	void EndRenderView();
	ml::DrCalcViewManager& GetViewManager();
	ml::DrCalcClipManager& GetClipManager();

private:
	ml::DrManager* DrawManager = nullptr;
	uint8 ViewIndex = 0;
	ml::DrCalcViewManager* ViewManager = nullptr;
	ml::DrCalcClipManager* ClipManager = nullptr;
};

MM_NAMESPACE_END()
