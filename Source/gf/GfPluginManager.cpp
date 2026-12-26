#include "GfPluginManager.h"

#include "GfPlugin.h"

GfPluginManager::GfPluginManager(mm::MemHandle InMemHandle)
{
	PluginInfos.Initialize(InMemHandle);
}

GfPluginManager::~GfPluginManager()
{
}

void GfPluginManager::BeginSetup(GfComBehavior* InBehaviorComponent, uint32 InCount)
{
	bSetup = true;
	PluginInfos.Resize(InCount);
	BehaviorComponent = InBehaviorComponent;
}

void GfPluginManager::EndSetup()
{
	for (GfPluginInfo& PluginInfo : PluginInfos)
	{
		if (PluginInfo.CreateCallback and PluginInfo.bCreate)
		{
			PluginInfo.Plugin = PluginInfo.CreateCallback();
		}
	}

	for (GfPluginInfo& PluginInfo : PluginInfos)
	{
		if (PluginInfo.Plugin)
		{
			if (not PluginInfo.Plugin->OnSetup(BehaviorComponent))
			{
				mm::SafeDelete(GfMem_Program, PluginInfo.Plugin);
			}
		}
	}

	bSetup = false;
}

void GfPluginManager::Cleanup()
{
	if (not BehaviorComponent)
	{
		return;
	}

	for (GfPluginInfo& PluginInfo : PluginInfos)
	{
		if (PluginInfo.Plugin)
		{
			PluginInfo.Plugin->OnCleanup(BehaviorComponent);

			mm::SafeDelete(GfMem_Program, PluginInfo.Plugin);
		}
	}
}

void GfPluginManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (GfPluginInfo& PluginInfo : PluginInfos)
	{
		if (PluginInfo.Plugin)
		{
			if (PluginInfo.Plugin->IsActive())
			{
				PluginInfo.Plugin->OnUpdate(BehaviorComponent, InUpdateInfo);
			}
		}
	}
}
