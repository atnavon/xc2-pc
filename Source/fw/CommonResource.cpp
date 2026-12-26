#include "CommonResource.h"

#include "Asset.h"
#include "AssetLoader.h"
#include "ResourceManager.h"

#include "ml/DeviceFile.h"

#include "mm/Path.h"

fw::CommonResource* fw::CommonResource::Request(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority, bool bInDelayRelease)
{
	return Request(InMemHandle, InPath, InPriority, bInDelayRelease, false);
}

fw::CommonResource* fw::CommonResource::RequestBlock(mm::MemHandle InMemHandle, const char* InPath, bool bInDelayRelease)
{
	return Request(InMemHandle, InPath, ml::FILE_PRIO_DEFAULT, bInDelayRelease, true);
}

fw::CommonResource* fw::CommonResource::Request(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority, bool bInDelayRelease, bool bInBlock)
{
	if (fw::CommonResource* Resource = Search(InMemHandle, InPath))
	{
		Resource->AddRef();

		return Resource;
	}

	fw::CommonResource* Resource = mm::New<fw::CommonResource>(MM_TAG_ALLOC(fw::Mem_Proc), fw::ResourceType_Common, InMemHandle, InPriority);

	Resource->Path = InPath;
	Resource->PathHash = mm::String::Hash(InPath);
	Resource->bDelayRelease = bInDelayRelease;

	if (bInBlock)
	{
		Resource->UpdateBlock();
	}
	else
	{
		Resource->Update();
	}

	return Resource;
}

fw::CommonResource* fw::CommonResource::Search(mm::MemHandle InMemHandle, const char* InPath)
{
	return mm::BaseCast<fw::CommonResource>(fw::ResourceManager::Get().SearchResource(fw::ResourceType_Common, InMemHandle, InPath));
}

fw::CommonResource::CommonResource(fw::ResourceType InType, mm::MemHandle InMemHandle, uint32 InPriority)
	: fw::Resource(InType, InMemHandle, InPriority)
{
}

fw::CommonResource::~CommonResource()
{
	if (bDelayRelease and Asset)
	{
		fw::ResourceManager::Get().ReleaseSafeObj(Asset);
	}
}

void fw::CommonResource::Update()
{
	if (State == fw::CommonResourceState_Loaded)
	{
		return;
	}

	if (State == fw::CommonResourceState_None)
	{
		Asset <<= fw::Asset::CreateFromCache(MemHandle, Path);

		if (Asset)
		{
			if (bDelayRelease)
			{
				fw::ResourceManager::Get().AddSafeObj(Asset, fw::ResourceType_Common);
			}

			State = fw::CommonResourceState_Loaded;
		}
		else
		{
			mm::Str256 NormalizedPath = Path;

			mm::Path::Normalize(NormalizedPath);

			AssetLoader <<= fw::AssetLoader::Create(MemHandle, NormalizedPath, Priority);

			State = fw::CommonResourceState_Loading;
		}
	}

	if (State == fw::CommonResourceState_Loading)
	{
		if (AssetLoader->IsReadFail())
		{
			mm::SafeRelease(AssetLoader);

			State = fw::CommonResourceState_Loaded;
		}
		else if (AssetLoader->IsReadSuccess())
		{
			Asset <<= AssetLoader->GetOrCreateAsset();

			if (bDelayRelease)
			{
				fw::ResourceManager::Get().AddSafeObj(Asset, fw::ResourceType_Common);
			}

			mm::SafeRelease(AssetLoader);

			State = fw::CommonResourceState_Loaded;
		}
	}
}

bool fw::CommonResource::IsLoaded() const
{
	return State == fw::CommonResourceState_Loaded;
}

const char* fw::CommonResource::GetAssetPath() const
{
	if (not Asset)
	{
		return nullptr;
	}

	return Asset->GetPath();
}

void fw::CommonResource::UpdateBlock()
{
	State = fw::CommonResourceState_Loaded;

	Asset <<= fw::Asset::CreateFromCache(MemHandle, Path);

	if (not Asset)
	{
		mm::Str256 NormalizedPath = Path;

		mm::Path::Normalize(NormalizedPath);

		ml::DeviceFileReadParams ReadParams;

		ReadParams.MemHandle = MemHandle;

		void* Data;
		uint64 Size;

		if (not ml::DeviceFile::ReadSync(NormalizedPath, ReadParams, &Data , &Size))
		{
			return;
		}

		Asset <<= fw::Asset::AssignFromMemory(MemHandle, Data, Size, NormalizedPath);
	}

	if (bDelayRelease)
	{
		fw::ResourceManager::Get().AddSafeObj(Asset, fw::ResourceType_Common);
	}
}

void* fw::CommonResource::GetAssetData() const
{
	if (not Asset)
	{
		return nullptr;
	}

	return Asset->GetData();
}

uint32 fw::CommonResource::GetAssetSize() const
{
	if (not Asset)
	{
		return 0;
	}

	return Asset->GetSize();
}
