#pragma once

#include "event.h"

#include "mm/InlineArray.h"

MM_NAMESPACE(event)

enum VolumeSeamlessCategory : uint32
{
	VolumeSeamlessCategory_Bgm,
	VolumeSeamlessCategory_Voice,
	VolumeSeamlessCategory_Battle,
	VolumeSeamlessCategory_Field,
	VolumeSeamlessCategory_Gimmick,
	VolumeSeamlessCategory_Env,
	VolumeSeamlessCategory_Weather,
	VolumeSeamlessCategory_EventVoice,
	VolumeSeamlessCategory_EventSe,
	VolumeSeamlessCategory_Character,
	VolumeSeamlessCategory_CharacterNoSlow,
	VolumeSeamlessCategory_EnemyVoice,
	VolumeSeamlessCategory_NarratorVoice,
	VolumeSeamlessCategory_COUNT,
};

MM_ENUM_BITMAP(VolumeSeamlessCategory, VolumeSeamlessCategoryBitmap);

enum VolumeSeamlessFlag : uint8
{
	VolumeSeamlessFlag_Enable,
	VolumeSeamlessFlag_Start,
	VolumeSeamlessFlag_End,
	VolumeSeamlessFlag_COUNT,
};

MM_ENUM_BITMAP(VolumeSeamlessFlag, VolumeSeamlessFlags);

class VolumeSeamless : public mm::NoCopy
{
public:
	VolumeSeamless();
	~VolumeSeamless();
	void Clear();
	void Update();
	void Start(float InDuration);
	void End(float InDuration);
	void Set(bool bInEnable, float InVolume, event::VolumeSeamlessCategoryBitmap InTargetBitmap, const mm::InlineArray<float, event::VolumeSeamlessCategory_COUNT>* InResetVolume = nullptr);
	void Mask(event::VolumeSeamlessCategory InCategory, bool bInEnable);

private:
	event::VolumeSeamlessFlags Flags;
	event::VolumeSeamlessCategoryBitmap TargetBitmap;
	event::VolumeSeamlessCategoryBitmap MaskBitmap;
	float Life = 0.0f;
	float Volume = 0.0f;
	mm::InlineArray<float, event::VolumeSeamlessCategory_COUNT> ResetVolume;
};

MM_NAMESPACE_END()
