#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfAppendWireState : uint8
{
	GfAppendWireState_None,
	GfAppendWireState_Shoot,
	GfAppendWireState_Wait,
	GfAppendWireState_Pull,
};

class GfAppendWire
{
public:
	explicit GfAppendWire(GfObjHandle InDriverObjHandle, GfObjHandle InWireObjHandle);
	~GfAppendWire();
	void Start(GfObjHandle InTargetObjHandle, float InShootDuration, float InWaitDuration, float InPullDuration);
	void End(float InPullDuration);
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateState(const fw::UpdateInfo& InUpdateInfo);
	void UpdateWire();
	void UpdateTargetPosition();
	void SetDisp(bool bInDisp);
	GfObjHandle GetDriverObjHandle() const;
	GfObjHandle GetWireObjHandle() const;

private:
	GfAppendWireState State = {};
	GfObjHandle DriverObjHandle;
	GfObjHandle WireObjHandle;
	GfObjHandle TargetObjHandle;
	mm::Vec3 TargetPosition = mm::Vec3::Zero;
	uint16 DriverMountIndex = NO_INDEX;
	uint16 WireNodeIndexA = NO_INDEX;
	uint16 WireNodeIndexB = NO_INDEX;
	uint16 WireBoneIndex = NO_INDEX;
	uint16 TargetBoneIndex = NO_INDEX;
	float ShootElapsed = 0.0f;
	float ShootDuration = 0.0f;
	float WaitRemaining = 0.0f;
	float PullDuration = 0.0f;
	bool bFixedTarget = false;
};

MM_NAMESPACE_END()
