#include "VolumePlayer.h"

#include "gf/GfGameEvent.h"

event::VolumePlayer::VolumePlayer()
{
}

event::VolumePlayer::~VolumePlayer()
{
}

void event::VolumePlayer::Clear()
{
	Update();

	Entries.Clear();
}

void event::VolumePlayer::Update()
{
	for (const event::VolumePlayerEntry& Entry : Entries)
	{
		GfGameEvent::SetCategoryVolume(Entry.SoundCategory, Entry.Volume, ml::FrameToTime(Entry.FadeTime));

		if (Entry.SoundCategory == fw::SoundCategory_Bgm)
		{
			GfGameEvent::SetCategoryVolume(fw::SoundCategory_EventBgm, Entry.Volume, ml::FrameToTime(Entry.FadeTime));
		}
	}

	Entries.Clear();
}

void event::VolumePlayer::Change(fw::SoundCategory InSoundCategory, float InVolume, float InFadeTime)
{
	if (Entries.IsFull())
	{
		Entries.RemoveAt(0);
	}

	event::VolumePlayerEntry& Entry = Entries.Add();

	Entry.SoundCategory = InSoundCategory;
	Entry.Volume = InVolume;
	Entry.FadeTime = InFadeTime;
}
