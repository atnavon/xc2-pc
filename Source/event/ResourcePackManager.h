#pragma once

#include "event.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(event)

struct ResourcePackInfo
{
	mm::Str128 Path;
	event::IResourcePackListener* Listener = nullptr;
	mm::Ref<fw::CommonResource> Resource;
	bool bLoaded = false;
};

class ResourcePackManager : public mm::NoCopy
{
public:
	ResourcePackManager();
	~ResourcePackManager();
	void Update();
	void Clear();
	void Load(mm::MemHandle InMemHandle, const char* InPath, event::IResourcePackListener* InListener);
	bool IsLoading() const;

private:
	mm::InlineVector<event::ResourcePackInfo*, 16> PackInfos;
};

MM_NAMESPACE_END()
