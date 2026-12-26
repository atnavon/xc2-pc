#pragma once

#include "event.h"

#include "AnmScalar.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum SeObjFlag : uint8
{
	SeObjFlag_Play,
	SeObjFlag_End,
	SeObjFlag_Pause,
	SeObjFlag_Life,
	SeObjFlag_FadeIn,
	SeObjFlag_FadeOut,
	SeObjFlag_VolumeAnim,
	SeObjFlag_PanAnim,
	SeObjFlag_Pan,
	SeObjFlag_COUNT,
};

MM_ENUM_BITMAP(SeObjFlag, SeObjFlags);

class SeObj : public mm::NoCopy
{
public:
	SeObj();
	void Clear();
	void Update(const event::FrameInfo& InFrameInfo);
	void Play(const char* InSoundName, float InDuration, float InFadeIn, float InFadeOut, float InVolume);
	void Stop();
	void ChangePan(float InPan, float InDuration, event::Curve InCurve);
	void ChangeVolume(float InVolume, float InDuration);
	bool IsPlay() const;
	bool IsPause() const;
	bool IsEnd() const;

private:
	event::SeObjFlags Flags;
	GfSoundHandle SoundHandle;
	float Volume = 0.0f;
	float Pan = 0.0f;
	float Life = 0.0f;
	float Elapsed = 0.0f;
	float FadeIn = 0.0f;
	float FadeOut = 0.0f;
	event::AnmScalar PanAnim;
	event::AnmScalar VolumeAnim;
	mm::Str64 SoundName;
};

MM_NAMESPACE_END()
