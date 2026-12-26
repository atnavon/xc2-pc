#include "SceneAccEnvVolume.h"

#include "DrEnvManager.h"
#include "DrEnvVolumeManager.h"
#include "DrManager.h"

ml::SceneAccEnvVolume::SceneAccEnvVolume(uint8 InViewIndex)
{
	EnvVolumeManager = &ml::DrManager::Get().GetEnvManager(InViewIndex).GetVolumeManager();
}

bool ml::SceneAccEnvVolume::Test(const mm::Vec3& InPosition, float InRange)
{
	return EnvVolumeManager->Query(nullptr, InPosition, InRange);
}

uint32 ml::SceneAccEnvVolume::GetBgmId()
{
	return EnvVolumeManager->GetLastQueryResult().BgmId;
}

uint32 ml::SceneAccEnvVolume::GetLayerId()
{
	return EnvVolumeManager->GetLastQueryResult().LayerId;
}

uint32 ml::SceneAccEnvVolume::GetReverbId()
{
	return EnvVolumeManager->GetLastQueryResult().ReverbId;
}

uint32 ml::SceneAccEnvVolume::GetCaveId()
{
	return EnvVolumeManager->GetLastQueryResult().CaveId;
}

uint32 ml::SceneAccEnvVolume::GetAreaId()
{
	return EnvVolumeManager->GetLastQueryResult().AreaId;
}

uint32 ml::SceneAccEnvVolume::GetWindId()
{
	return EnvVolumeManager->GetLastQueryResult().WindId;
}

bool ml::SceneAccEnvVolume::IsRoom() const
{
	return EnvVolumeManager->GetLastQueryResult().Flags & ml::bin::DrEnvVolumeFlag_Room;
}
