#pragma once

#include "event.h"

#include "fw/SoundCommon.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

struct VolumePlayerEntry
{
	fw::SoundCategory SoundCategory = fw::SoundCategory_None;
	float Volume = 1.0f;
	float FadeTime = 0.0f;
};

class VolumePlayer : public mm::Singleton<event::VolumePlayer>
{
public:
	VolumePlayer();
	virtual ~VolumePlayer() override;
	void Clear();
	void Update();
	void Change(fw::SoundCategory InSoundCategory, float InVolume, float InFadeTime);

private:
	mm::InlineVector<event::VolumePlayerEntry, 40> Entries;
};

MM_NAMESPACE_END()
