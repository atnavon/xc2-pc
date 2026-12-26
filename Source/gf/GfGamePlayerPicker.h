#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "fw/MessageObj.h"

MM_NAMESPACE(gf)

class GfGamePlayerPicker : public GfSingleton<GfGamePlayerPicker>, public fw::MessageObj
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateWorldDir(GfComTransform* InTransformComponent);
	static void MovePlayer(GfComTransform* InTransformComponent);
	static void SetPickEnable(bool bInEnable);
	static GfObjHandle GetPlayerObjHandle();
	static bool IsEnableChange();
	static bool IsPick();

	GfGamePlayerPicker();
	virtual ~GfGamePlayerPicker() override;

private:
	bool bActive = false;
	int32 SpeedIndex = 1;
	mm::Vec3 UpDir = mm::Vec3::UnitY;
	mm::Vec3 ForwardDir = mm::Vec3::UnitZ;
	mm::Vec3 SideDir = mm::Vec3::UnitX;
};

MM_NAMESPACE_END()
