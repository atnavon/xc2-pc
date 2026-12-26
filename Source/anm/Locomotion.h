#pragma once

#include "anm.h"

#include "mm/BinaryArray.h"

MM_NAMESPACE(anm)

class Locomotion : public mm::NoCopy
{
public:
	explicit Locomotion(mm::BinarySerialize);
	bool GetReference(float InTime, anm::Transform& OutTransform) const;
	bool GetDeltaReference(float InTime, float InDuration, float InAnimStartTime, float InAnimEndTime, bool bInLoop, anm::Transform& OutTransform) const;

private:
	mm::Vec3 Axis;
	float InvFPS;
	mm::BinaryArray<mm::Vec4> Frames;
};

MM_NAMESPACE_END()
