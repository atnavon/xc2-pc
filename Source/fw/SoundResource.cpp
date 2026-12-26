#include "SoundResource.h"

#include "Asset.h"
#include "AssetLoader.h"
#include "ResourceManager.h"
#include "SoundPack.h"

#include "mm/Path.h"

fw::SoundResource* fw::SoundResource::Request(mm::MemHandle InMemHandle, const char* InPath, const fw::SoundResourceParams& InParams, uint32 InPriority)
{
	if (fw::SoundResource* Resource = Search(InMemHandle, InPath))
	{
		Resource->AddRef();

		return Resource;
	}

	fw::SoundResource* Resource = mm::New<fw::SoundResource>(MM_TAG_ALLOC(fw::Mem_Proc), InMemHandle, InPriority);

	Resource->Path = InPath;
	Resource->PathHash = mm::String::Hash(InPath);
	Resource->Params = InParams;

	Resource->Update();

	return Resource;
}

fw::SoundResource* fw::SoundResource::Search(mm::MemHandle InMemHandle, const char* InPath)
{
	return mm::BaseCast<fw::SoundResource>(fw::ResourceManager::Get().SearchResource(fw::ResourceType_Sound, InMemHandle, InPath));
}

fw::SoundResource::SoundResource(mm::MemHandle InMemHandle, uint32 InPriority)
	: fw::Resource(fw::ResourceType_Sound, InMemHandle, InPriority)
{
}

fw::SoundResource::~SoundResource()
{
	mm::Release(Pack);

	if (Asset)
	{
		fw::ResourceManager::Get().ReleaseSafeObj(Asset);
	}
}

void fw::SoundResource::Update()
{
	if (State == fw::SoundResourceState_Loaded)
	{
		return;
	}

	if (State == fw::SoundResourceState_None)
	{
		mm::Str128 NormalizedPath = Path;

		mm::Path::Normalize(NormalizedPath);

		Asset <<= fw::Asset::CreateFromCache(MemHandle, NormalizedPath);

		if (Asset)
		{
			fw::SoundPackParams PackParams;

			PackParams.Path = Asset->GetPath();
			PackParams.Category = Params.Category;
			PackParams.Priority = Params.Priority;
			PackParams.SoundMax = Params.SoundMax;
			PackParams.SourceData = Asset->GetData();
			PackParams.SourceSize = Asset->GetSize();

			Pack = fw::SoundPack::Create(MemHandle, PackParams);

			fw::ResourceManager::Get().AddSafeObj(Asset, fw::ResourceType_Sound);

			State = fw::SoundResourceState_Loaded;
		}
		else
		{
			AssetLoader <<= fw::AssetLoader::Create(MemHandle, NormalizedPath, Priority);
			State = fw::SoundResourceState_Loading;
		}
	}

	if (State == fw::SoundResourceState_Loading)
	{
		if (AssetLoader->IsReadFail())
		{
			mm::SafeRelease(AssetLoader);

			State = fw::SoundResourceState_Loaded;
		}
		else if (AssetLoader->IsReadSuccess())
		{
			Asset <<= AssetLoader->GetOrCreateAsset();

			fw::SoundPackParams PackParams;

			PackParams.Path = Asset->GetPath();
			PackParams.Category = Params.Category;
			PackParams.Priority = Params.Priority;
			PackParams.SoundMax = Params.SoundMax;
			PackParams.SourceData = Asset->GetData();
			PackParams.SourceSize = Asset->GetSize();

			Pack = fw::SoundPack::Create(MemHandle, PackParams);

			fw::ResourceManager::Get().AddSafeObj(Asset, fw::ResourceType_Sound);

			mm::SafeRelease(AssetLoader);

			State = fw::SoundResourceState_Loaded;
		}
	}
}

bool fw::SoundResource::IsLoaded() const
{
	return State == fw::SoundResourceState_Loaded;
}

fw::SoundPack* fw::SoundResource::GetPack() const
{
	return Pack;
}
