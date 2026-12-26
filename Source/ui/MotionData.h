#pragma once

#include "ui.h"

#include "mm/Vector.h"

MM_NAMESPACE(ui)

enum MotionFrameFlag : uint8
{
	MotionFrameFlag_PosX,
	MotionFrameFlag_PosY,
	MotionFrameFlag_ScaleX,
	MotionFrameFlag_ScaleY,
	MotionFrameFlag_Rotation,
	MotionFrameFlag_Alpha,
	MotionFrameFlag_COUNT,
};

MM_ENUM_BITMAP(MotionFrameFlag, MotionFrameFlags);

struct MotionFrame
{
	mm::Vec2 Position = mm::Vec2::Zero;
	mm::Vec2 Scale = mm::Vec2::Zero;
	float Rotation = 0.0f;
	float Alpha = 0.0f;
	ui::MotionFrameFlags Flags;
	bool bDelta = false;
};

struct Motion
{
	uint32 NameIndex = 0;
	mm::Vector<ui::MotionFrame> Frames;
};

class MotionData : public mm::NoCopy
{
public:
	MotionData();
	~MotionData();
	void Initialize(const void* InBinData);
	void Finalize();
	uint32 SearchMotion(const char* InName) const;
	float GetMotionDuration(uint32 InIndex) const;
	bool GetMotionFrame(uint32 InIndex, uint32 InFrameIndex, ui::MotionFrame& OutFrame) const;
	bool GetMotionFrameDefault(uint32 InIndex, ui::MotionFrame& OutFrame) const;
	bool GetMotionFrameDelta(uint32 InIndex, float InStartTime, float InDeltaTime, ui::MotionFrame& OutFrame) const;

private:
	static constexpr float FRAMES_PER_SECOND = 30.0f;

	mm::Vector<ui::Motion> Motions;
	mm::Vector<const char*> Strings;
};

MM_NAMESPACE_END()
