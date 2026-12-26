#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrEnvManager : public mm::NoCopy
{
public:
	explicit DrEnvManager(ml::DrManager* InDrawManager, ml::DrLightManager* InLightManager, ml::DrFogManager* InFogManager, uint8 InViewIndex);
	~DrEnvManager();
	void UpdateView();
	ml::DrEnvLightPack* CreateLightPack(const void* InBinData);
	void SetZonePack(ml::DrEnvLightPack* InPack, bool bInEnable);
	ml::DrEnvVolumeManager& GetVolumeManager();

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrLightManager* LightManager = nullptr;
	ml::DrFogManager* FogManager = nullptr;
	uint8 ViewIndex = 0;
	ml::DrEnvVolumeManager* VolumeManager = nullptr;
	mm::IntrusiveList<ml::DrEnvLightPack> Packs;
	mm::IntrusiveList<ml::DrEnvLightPack> PendingAddPacks_Dbl[2];
	mm::IntrusiveList<ml::DrEnvLightPack> PendingDeletePacks;
	ml::DrEnvLightPack* CameraLightPack = nullptr;
};

MM_NAMESPACE_END()
