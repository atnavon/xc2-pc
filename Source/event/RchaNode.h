#pragma once

#include "event.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(event)

enum RchaNodeSampleFlags : uint32
{
	RchaNodeSampleFlag_None = 0x0,
	RchaNodeSampleFlag_RotationAxis = 0x1,
};

enum RchaHoldFlags : uint32
{
	RchaHoldFlag_None = 0x0,
	RchaHoldFlag_Position = 0x1,
	RchaHoldFlag_Rotation = 0x2,
	RchaHoldFlag_WeaponPosition = 0x4,
	RchaHoldFlag_WeaponRotation = 0x8,
	RchaHoldFlag_Target = 0x10,
};

struct RchaTrack
{
	void* FrameData = nullptr;
	uint32 FrameCount = 0;
	float ConstantValue = 0.0f;
	bool bVariableFrameRate = false;
	uint32 NameHash = 0;
	mm::Str64 Name;
};

class RchaNode : public mm::NoCopy
{
public:
	RchaNode();
	virtual ~RchaNode();
	virtual bool Initialize(const void* InBinData);
	virtual void Finalize();
	uint32 HashString(const char* InStr) const;
	float GetTrackValue(uint32 InTrackIndex, float InFrame, event::RchaNodeSampleFlags InFlags) const;
	int32 GetTrackValueInt(uint32 InTrackIndex, float InFrame, event::RchaNodeSampleFlags InFlags) const;
	mm::Vec3 GetTrackVector(const uint32* InTrackIndices, float InFrame, event::RchaNodeSampleFlags InFlags) const;
	mm::Quat GetTrackRotation(const uint32* InTrackIndices, float InFrame) const;
	float HoldFrame(float InFrame, event::RchaHoldFlags InFlags) const;
	uint32 GetFrameCount() const;

protected:
	uint32 FrameCount = 0;
	uint32 FrameMin = 0;
	uint32 FrameMax = 0;
	uint32 HoldTrackIndex = NO_INDEX;
	mm::InlineVector<event::RchaTrack, 48> Tracks;
};

MM_NAMESPACE_END()
