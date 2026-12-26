#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/Map.h"

MM_NAMESPACE(gf)

class GfGameInsideBattleLock : public GfSingleton<GfGameInsideBattleLock>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateInfo(GfObjHandle InObjHandle);
	static bool IsInsideBattleLock(GfObjHandle InObjHandle);
	static bool IsInside(GfObjHandle InObjHandle);
	static bool IsInside(const mm::Vec3& InPosition);
	static bool IsActive();

	GfGameInsideBattleLock();
	virtual ~GfGameInsideBattleLock() override;
	void UpdateInfos();

private:
	mm::Map<GfObjHandle, bool> Infos;
	bool bActive = false;
};

MM_NAMESPACE_END()
