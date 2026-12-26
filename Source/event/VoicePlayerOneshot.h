#pragma once

#include "event.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(event)

enum VoicePlayerOneshotFlag : uint8
{
	VoicePlayerOneshotFlag_Pause,
	VoicePlayerOneshotFlag_COUNT,
};

MM_ENUM_BITMAP(VoicePlayerOneshotFlag, VoicePlayerOneshotFlags);

class VoicePlayerOneshot : public mm::NoCopy
{
public:
	VoicePlayerOneshot();
	~VoicePlayerOneshot();
	void Clear();
	void Update();
	bool Play(const char* InPath, float InVolume);
	void Stop(float InFadeFrames);
	void Pause(bool bInEnable);
	bool IsPause() const;

private:
	event::VoicePlayerOneshotFlags Flags;
	mm::InlineVector<fw::SoundHandle, 4> SoundHandles;
};

MM_NAMESPACE_END()
