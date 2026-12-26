#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum CharaWalkCalculatorFlag : uint8
{
	CharaWalkCalculatorFlag_Active,
	CharaWalkCalculatorFlag_Run,
	CharaWalkCalculatorFlag_BlendIn,
	CharaWalkCalculatorFlag_BlendOut,
	CharaWalkCalculatorFlag_COUNT,
};

MM_ENUM_BITMAP(CharaWalkCalculatorFlag, CharaWalkCalculatorFlags);

class CharaWalkCalculator : public mm::NoCopy
{
public:
	CharaWalkCalculator();
	~CharaWalkCalculator();
	void Setup(event::CharaWalkType InType, const mm::Vec3& InStartPosition, const mm::Vec3& InEndPosition);
	void Clear();
	void Update(float InDeltaTime);
	void CalcDuration(float InDistance);
	void UpdatePosition();
	void UpdateSpeed();
	float GetTime() const;
	float GetDuration() const;
	float GetBlendDuration(bool bInRun) const;
	float GetTopSpeed(bool bInRun) const;
	float GetAccelerationSpeed(bool bInRun, float InTime) const;
	float GetDecelerationSpeed(bool bInRun, float InTime) const;
	float GetAccelerationDistance(bool bInRun, float InTime) const;
	float GetDecelerationDistance(bool bInRun, float InTime) const;
	const mm::Vec3& GetPosition() const;
	float GetSpeed() const;
	bool IsEnd() const;

private:
	static constexpr uint32 WALK_BLEND_DURATION = 10;
	static constexpr uint32 RUN_BLEND_DURATION = 20;
	static constexpr float WALK_TOP_SPEED = 0.056f;
	static constexpr float RUN_TOP_SPEED = 0.259f;

	event::CharaWalkCalculatorFlags Flags;
	bool bEnd = false;
	float Time = 0.0f;
	float Duration = 0.0f;
	float BlendDuration = 0.0f;
	float Distance = 0.0f;
	float Speed = 0.0f;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 StartPosition = mm::Vec3::Zero;
	mm::Vec3 EndPosition = mm::Vec3::Zero;
	mm::Vec3 Direction = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
