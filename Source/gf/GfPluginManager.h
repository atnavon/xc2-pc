#pragma once

#include "gf.h"

#include "GfPlugin.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

using GfPluginCreateCallback = GfPlugin* (*)();

struct GfPluginInfo
{
	GfPlugin* Plugin = nullptr;
	GfPluginCreateCallback CreateCallback;
	bool bCreate = false;
};

class GfPluginManager : public mm::NoCopy
{
public:
	explicit GfPluginManager(mm::MemHandle InMemHandle);
	~GfPluginManager();
	void BeginSetup(GfComBehavior* InBehaviorComponent, uint32 InCount);
	void EndSetup();
	void Cleanup();
	void Update(const fw::UpdateInfo& InUpdateInfo);

	template <typename TPluginType>
	static GfPlugin* CreatePluginCallback()
	{
		return mm::New<TPluginType>(MM_TAG_ALLOC(GfMem_Program));
	}

	template <typename TPluginType>
	void RegisterPlugin(bool bInCreate)
	{
		MM_ASSERT(bSetup);

		GfPluginInfo& PluginInfo = PluginInfos[TPluginType::PluginIndex];

		MM_ASSERT(not PluginInfo.CreateCallback);

		PluginInfo.CreateCallback = CreatePluginCallback<TPluginType>;
		PluginInfo.bCreate = bInCreate;
	}

	template <typename TPluginType>
	void CreatePlugin()
	{
		GfPluginInfo& PluginInfo = PluginInfos[TPluginType::PluginIndex];

		if (PluginInfo.CreateCallback)
		{
			PluginInfo.Plugin = PluginInfo.CreateCallback();

			if (PluginInfo.Plugin)
			{
				PluginInfo.Plugin->OnSetup(BehaviorComponent);
			}
		}
	}

	template <typename TPluginType>
	void DestroyPlugin()
	{
		GfPluginInfo& PluginInfo = PluginInfos[TPluginType::PluginIndex];

		if (PluginInfo.Plugin)
		{
			PluginInfo.Plugin->OnCleanup(BehaviorComponent);

			mm::SafeDelete(GfMem_Program, PluginInfo.Plugin);
		}
	}

	template <typename TPluginType>
	TPluginType* GetPlugin() const
	{
		if (TPluginType::PluginIndex >= PluginInfos.GetSize())
		{
			return nullptr;
		}

		const GfPluginInfo& PluginInfo = PluginInfos[TPluginType::PluginIndex];

		return mm::RTTI::Cast<TPluginType>(PluginInfo.Plugin);
	}

	template <typename TPluginType>
	void SetPluginActive(bool bInActive)
	{
		if (TPluginType* Plugin = GetPlugin<TPluginType>())
		{
			Plugin->SetActive(bInActive);
		}
	}

private:
	mm::Vector<GfPluginInfo> PluginInfos;
	GfComBehavior* BehaviorComponent = nullptr;
	bool bSetup = false;
};

MM_NAMESPACE_END()
