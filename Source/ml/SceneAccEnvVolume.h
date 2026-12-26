#pragma once

#include "ml.h"

#include "DrEnvVolumePack.h"

MM_NAMESPACE(ml)

class SceneAccEnvVolume : public mm::NoCopy
{
public:
	explicit SceneAccEnvVolume(uint8 InViewIndex);
	bool Test(const mm::Vec3& InPosition, float InRange);
	uint32 GetBgmId();
	uint32 GetLayerId();
	uint32 GetReverbId();
	uint32 GetCaveId();
	uint32 GetAreaId();
	uint32 GetWindId();
	bool IsRoom() const;

private:
	ml::DrEnvVolumeManager* EnvVolumeManager = nullptr;
};

MM_NAMESPACE_END()
