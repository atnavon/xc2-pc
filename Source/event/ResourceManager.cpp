#include "ResourceManager.h"

#include "IResourceListener.h"

#include "fw/RenderResource.h"

#include "gf/GfAssetManager.h"

event::ResourceManager::ResourceManager()
{
}

event::ResourceManager::~ResourceManager()
{
}

void event::ResourceManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::ResourceManager::IResourcePackListener_OnNotify(const event::ResourcePackNotifyParams& InParams)
{
	event::ResourceInfo* ResourceInfo = Search(InParams.Path);

	if (ResourceInfo and not ResourceInfo->Data)
	{
		ResourceInfo->State = event::ResourceState_Loaded;
		ResourceInfo->Data = InParams.Data;
		ResourceInfo->Size = InParams.Size;
		ResourceInfo->bPack = true;

		return;
	}

	ResourceInfo = mm::New<event::ResourceInfo>(MM_TAG_ALLOC(event::Mem_System));
	ResourceInfo->Path = InParams.Path;
	ResourceInfo->bOnlyExisting = false;
	ResourceInfo->bPack = true;
	ResourceInfo->State = event::ResourceState_Success;
	ResourceInfo->Data = InParams.Data;
	ResourceInfo->Size = InParams.Size;

	ResourceInfos.Add(ResourceInfo);
}

void event::ResourceManager::Clear()
{
	for (event::ResourceInfo* ResourceInfo : ResourceInfos)
	{
		if (ResourceInfo->Resource)
		{
			if (ResourceInfo->Resource->GetRefCount() == 1)
			{
				GfAssetManager::ReleaseRefResource(ResourceInfo->Data);
			}

			ResourceInfo->Resource->Release();
		}

		mm::Delete(event::Mem_System, ResourceInfo);
	}

	ResourceInfos.Clear();

	PackManager.Clear();

	LoadingCount = 0;
}

void event::ResourceManager::Update()
{
	if (PackManager.IsLoading())
	{
		PackManager.Update();
	}
	else
	{
		for (event::ResourceInfo* ResourceInfo : ResourceInfos)
		{
			if (ResourceInfo->State == event::ResourceState_None and ResourceInfo->bOnlyExisting)
			{
				ResourceInfo->State = event::ResourceState_Loaded;
			}
		}

		for (event::ResourceInfo* ResourceInfo : ResourceInfos)
		{
			if (ResourceInfo->State == event::ResourceState_None)
			{
				ResourceInfo->Resource = fw::RenderResource::Request(event::Mem_Resource, ResourceInfo->Path, ml::FILE_PRIO_MIN);
				ResourceInfo->State = event::ResourceState_Loading;
			}
		}

		for (event::ResourceInfo* ResourceInfo : ResourceInfos)
		{
			if (ResourceInfo->State == event::ResourceState_Loading and ResourceInfo->Resource->IsLoaded())
			{
				ResourceInfo->Data = ResourceInfo->Resource->GetAssetData();
				ResourceInfo->Size = ResourceInfo->Resource->GetAssetSize();
				ResourceInfo->State = event::ResourceState_Loaded;
			}
		}

		for (event::ResourceInfo* ResourceInfo : ResourceInfos)
		{
			if (ResourceInfo->State == event::ResourceState_Loaded)
			{
				if (ResourceInfo->Data)
				{
					ResourceInfo->State = event::ResourceState_Success;
				}
				else
				{
					ResourceInfo->State = event::ResourceState_Failure;
				}

				--LoadingCount;

				event::ResourceNotifyParams Params;

				Params.bSuccess = ResourceInfo->State == event::ResourceState_Success;
				Params.Path = ResourceInfo->Path;
				Params.Data = ResourceInfo->Data;
				Params.Size = ResourceInfo->Size;

				for (uint32 i = ResourceInfo->NotifyCount; i < ResourceInfo->ListenerCount; ++i)
				{
					if (ResourceInfo->Listeners[i])
					{
						ResourceInfo->Listeners[i]->IResourceListener_OnNotify(Params);
					}
				}

				ResourceInfo->NotifyCount = ResourceInfo->ListenerCount;
			}
		}
	}
}

void event::ResourceManager::Load(const char* InPath, event::IResourceListener* InListener, bool bInOnlyExisting)
{
	event::ResourceInfo* ResourceInfo = Search(InPath);

	if (ResourceInfo)
	{
		ResourceInfo->Listeners[ResourceInfo->ListenerCount++] = InListener;

		if (mm::OneOf(ResourceInfo->State, event::ResourceState_Success, event::ResourceState_Failure))
		{
			ResourceInfo->State = event::ResourceState_Loaded;

			LoadingCount++;
		}
	}
	else
	{
		ResourceInfo = mm::New<event::ResourceInfo>(MM_TAG_ALLOC(event::Mem_System));
		ResourceInfo->Path = InPath;
		ResourceInfo->bOnlyExisting = bInOnlyExisting;
		ResourceInfo->bPack = false;
		ResourceInfo->Listeners[ResourceInfo->ListenerCount++] = InListener;

		ResourceInfos.Add(ResourceInfo);
		LoadingCount++;
	}
}

void event::ResourceManager::LoadPack(const char* InPath)
{
	PackManager.Load(event::Mem_Resource, InPath, this);
}

event::ResourceInfo* event::ResourceManager::Search(const char* InPath) const
{
	for (event::ResourceInfo* ResourceInfo : ResourceInfos)
	{
		if (mm::String::Contains(ResourceInfo->Path, InPath))
		{
			return ResourceInfo;
		}
	}

	return nullptr;
}

void* event::ResourceManager::Address(const char* InPath, uint32* OutSize) const
{
	event::ResourceInfo* ResourceInfo = Search(InPath);

	if (not ResourceInfo)
	{
		return nullptr;
	}

	if (not ResourceInfo->Data)
	{
		return nullptr;
	}

	if (not ResourceInfo->Size)
	{
		return nullptr;
	}

	if (OutSize)
	{
		*OutSize = ResourceInfo->Size;
	}

	return ResourceInfo->Data;
}

bool event::ResourceManager::IsLoading() const
{
	if (LoadingCount > 0)
	{
		return true;
	}

	return false;
}
