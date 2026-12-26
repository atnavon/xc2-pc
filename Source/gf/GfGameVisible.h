#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/InlineQueue.h"
#include "mm/Map.h"

MM_NAMESPACE(gf)

struct GfGameVisibleInfo
{
	bool bVisible = false;
	bool bActive = false;
	bool bModel = false;
	uint32 DelayFrameCount = 0;
};

class GfGameVisible : public GfSingleton<GfGameVisible>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static bool IsVisible(GfObjHandle InObjHandle);

	GfGameVisible();
	virtual ~GfGameVisible() override;
	void UpdateObj();
	void SearchObj(GfObjType InObjType, const mm::Vec3& InCameraPos);
	bool CheckVisible(GfObjHandle InObjHandle, const mm::Vec3& InCameraPos, bool bInModel);

private:
	mm::Map<GfObjHandle, GfGameVisibleInfo*> InfoMap;
	mm::InlineQueue<GfGameVisibleInfo*, 1024> FreeInfoQueue;
	GfGameVisibleInfo InfoBuffer[1024];
};

MM_NAMESPACE_END()
