#pragma once

#include "event.h"

#include "IManager.h"
#include "IResourcePackListener.h"
#include "ResourcePackManager.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum ResourceState : uint32
{
	ResourceState_None,
	ResourceState_Loading,
	ResourceState_Loaded,
	ResourceState_Success,
	ResourceState_Failure,
};

struct ResourceInfo
{
	event::ResourceState State = event::ResourceState_None;
	uint32 ListenerCount = 0;
	uint32 NotifyCount = 0;
	bool bOnlyExisting = false;
	bool bPack = false;
	uint32 Size = 0;
	void* Data = nullptr;
	fw::RenderResource* Resource = nullptr;
	mm::Str256 Path;
	event::IResourceListener* Listeners[96];
};

class ResourceManager : public event::IManager, public IResourcePackListener, public mm::Singleton<event::ResourceManager>
{
public:
	ResourceManager();
	virtual ~ResourceManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	virtual void IResourcePackListener_OnNotify(const event::ResourcePackNotifyParams& InParams) override;
	void Clear();
	void Update();
	void Load(const char* InPath, event::IResourceListener* InListener, bool bInOnlyExisting);
	void LoadPack(const char* InPath);
	event::ResourceInfo* Search(const char* InPath) const;
	void* Address(const char* InPath, uint32* OutSize = nullptr) const;
	bool IsLoading() const;

private:
	uint32 LoadingCount = 0;
	mm::InlineVector<event::ResourceInfo*, 512> ResourceInfos;
	event::ResourcePackManager PackManager;
};

MM_NAMESPACE_END()
