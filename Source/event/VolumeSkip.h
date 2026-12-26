#pragma once

#include "event.h"

#include "mm/InlineArray.h"

MM_NAMESPACE(event)

enum VolumeSkipCategory : uint32
{
	VolumeSkipCategory_Bgm,
	VolumeSkipCategory_Voice,
	VolumeSkipCategory_Battle,
	VolumeSkipCategory_Field,
	VolumeSkipCategory_Gimmick,
	VolumeSkipCategory_Env,
	VolumeSkipCategory_Weather,
	VolumeSkipCategory_EventCutscene,
	VolumeSkipCategory_EventVoice,
	VolumeSkipCategory_EventSe,
	VolumeSkipCategory_Character,
	VolumeSkipCategory_CharacterNoSlow,
	VolumeSkipCategory_EnemyVoice,
	VolumeSkipCategory_NarratorVoice,
	VolumeSkipCategory_COUNT,
};

enum VolumeSkipFlag : uint8
{
	VolumeSkipFlag_Enable,
	VolumeSkipFlag_Active,
	VolumeSkipFlag_COUNT,
};

MM_ENUM_BITMAP(VolumeSkipFlag, VolumeSkipFlags);

class VolumeSkip : public mm::NoCopy
{
public:
	VolumeSkip();
	~VolumeSkip();
	void Clear();
	void Start();
	void End();
	void Set(bool bInEnable, float InVolume, float InFadeInDuration, float InFadeOutDuration, const mm::InlineArray<float, event::VolumeSkipCategory_COUNT>* InResetVolume = nullptr);
	void SetResetVolume(event::VolumeSkipCategory InCategory, float InResetVolume);
	bool IsActive() const;

private:
	event::VolumeSkipFlags Flags;
	float Volume = 0.0f;
	float FadeInDuration = 0.0f;
	float FadeOutDuration = 0.0f;
	mm::InlineArray<float, event::VolumeSkipCategory_COUNT> ResetVolume;
};

MM_NAMESPACE_END()
