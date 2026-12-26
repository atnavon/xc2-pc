#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

enum SoundType : uint32
{
	SoundType_None,
	SoundType_Bgm,
	SoundType_Voice,
	SoundType_Se,
};

enum SoundCategory : uint8
{
	SoundCategory_None,
	SoundCategory_Bgm,
	SoundCategory_Voice,
	SoundCategory_System,
	SoundCategory_Battle,
	SoundCategory_Field,
	SoundCategory_Gimmick,
	SoundCategory_Env,
	SoundCategory_Weather,
	SoundCategory_EventCutscene,
	SoundCategory_EventBgm,
	SoundCategory_EventVoice,
	SoundCategory_EventSe,
	SoundCategory_Character,
	SoundCategory_CharacterNoSlow,
	SoundCategory_EnemyVoice,
	SoundCategory_NarratorVoice,
	SoundCategory_MenuBgm,
	SoundCategory_COUNT,
};

enum SoundVolumeType : uint32
{
	SoundVolumeType_User,
	SoundVolumeType_3D,
	SoundVolumeType_Output,
};

enum SoundPitchType : uint32
{
	SoundPitchType_User,
	SoundPitchType_3D,
	SoundPitchType_Output,
};

enum SoundPanType : uint32
{
	SoundPanType_User,
	SoundPanType_3D,
	SoundPanType_Output,
};

inline constexpr uint32 SOUND_PRIO_VOICE = 254;
inline constexpr uint32 SOUND_PRIO_BGM = 255;

MM_NAMESPACE_END()
