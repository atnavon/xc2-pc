#pragma once

#include "btl.h"

MM_NAMESPACE(btl)

class AIData : mm::NoCopy
{
public:
	explicit AIData(GfObjHandle InObjHandle, uint32 InId);
	~AIData();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void SetFrameCount(float InCount);
	void SetParam(uint32 InIndex, int32 InValue);
	GfObjHandle GetObjHandle() const;
	GfObjHandle GetTargetObjHandle() const;
	uint32 GetId() const;
	int32 GetParam(uint32 InIndex) const;
	float GetRadius(GfObjHandle InObjHandle) const;
	float GetRadius() const;
	float GetRadiusTarget() const;
	mm::Vec3 GetPosition(GfObjHandle InObjHandle) const;
	mm::Vec3 GetPosition() const;
	mm::Vec3 GetPositionTarget() const;
	uint32 GetScoutStartHp() const;
	bool IsValid() const;
	bool IsSleep() const;
	bool IsFrameCountEnd() const;

private:
	GfObjHandle ObjHandle;
	uint32 Id = 0;
	int32 Params[16] = {};
	float FrameRemaining = 0.0f;
	bool bSleep = false;
};

MM_NAMESPACE_END()
