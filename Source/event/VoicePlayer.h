#pragma once

#include "event.h"

#include "mm/InlineList.h"
#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(event)

enum VoicePlayerFlag : uint8
{
	VoicePlayerFlag_Delay,
	VoicePlayerFlag_Pause,
	VoicePlayerFlag_MultipleMode,
	VoicePlayerFlag_COUNT,
};

MM_ENUM_BITMAP(VoicePlayerFlag, VoicePlayerFlags);

struct VoicePlayerPreloadVoice
{
	float Frame = 0.0f;
	mm::Str64 Path;
};

struct VoicePlayerVoice
{
	fw::SoundHandle SoundHandle;
	mm::Str64 Path;
};

class VoicePlayer : public mm::NoCopy
{
public:
	VoicePlayer();
	~VoicePlayer();
	void Clear();
	void ClearPreload();
	void Update();
	void SetMultipleMode(bool bInEnable);
	void Preload(float InFrame, const char* InPath);
	bool Play(const char* InPath, float InDelayFrames);
	void Pause(bool bInEnable);
	void Stop(float InFadeFrames);
	void StartWaiting(const char* InPath);
	void StopWaiting();
	bool IsPlay() const;
	bool IsPause() const;
	float GetPlayFrame() const;
	float GetTotalFrame() const;

private:
	event::VoicePlayerFlags Flags;
	mm::InlineList<event::VoicePlayerPreloadVoice, 8> PreloadVoices;
	mm::InlineVector<event::VoicePlayerVoice, 8> Voices;
	mm::Str64 WaitPath;
	fw::SoundHandle WaitSoundHandle;
	float PlayDelayRemaining = 0.0f;
	mm::Str64 PlayPath;
	fw::SoundHandle PlaySoundHandle;
};

MM_NAMESPACE_END()
