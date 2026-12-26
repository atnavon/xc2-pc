#pragma once

#include "event.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(event)

enum AnmFlag : uint8
{
	AnmFlag_Clear,
	AnmFlag_Active,
	AnmFlag_KeyFrameChanged,
	AnmFlag_COUNT,
};

MM_ENUM_BITMAP(AnmFlag, AnmFlags);

class AnmBase : public mm::NoCopy
{
public:
	AnmBase();
	void Clear();
	void Replay();
	void Update(float InDeltaTime);
	void Append(float InTime);
	void SetTimeCurve(event::Curve InCurve);
	bool IsActive() const;
	bool IsEnd() const;
	uint32 GetCount() const;
	float GetTime() const;
	float GetTime(uint32 InIndex) const;
	event::Curve GetTimeCurve() const;
	uint32 MoveIndex(int32 InDir);

protected:
	event::AnmFlags Flags;
	mm::InlineVector<float, 16> KeyFrameTimes;
	event::Curve TimeCurve = event::Curve_Linear;
	float ElapsedTime = 0.0f;
	float Duration = 0.0f;
	uint32 KeyFrameIndex = 0;
	float KeyFrameAlpha = 0.0f;
};

MM_NAMESPACE_END()
