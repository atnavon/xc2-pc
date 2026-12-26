#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfArenaJingle : mm::NoCopy
{
public:
	GfArenaJingle();
	~GfArenaJingle();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void Play(uint32 InBgmId, float InVolume, float InDelay);
	void Stop();

private:
	GfSoundHandle SoundHandle;
	GfSoundCategoryHandle CategoryHandle;
	float Delay = 0.0f;
	float Volume = 0.0f;
	uint32 BgmId = 0;
};

MM_NAMESPACE_END()
