#include "CameraManager.h"

#include "CameraTarget.h"
#include "Framework.h"

fw::CameraManager::CameraManager(ml::Scene* InScene)
{
	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		Layers[i].Initialize(InScene, i);
	}
}

fw::CameraManager::~CameraManager()
{
}

void fw::CameraManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Target)
	{
		Target->Update(InUpdateInfo);
	}

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		Layers[i].Update(InUpdateInfo);
	}
}

void fw::CameraManager::SetTarget(fw::CameraTarget* InTarget)
{
	Target = InTarget;
}

fw::CameraLayer& fw::CameraManager::GetLayer(uint32 InIndex)
{
	return Layers[InIndex];
}
