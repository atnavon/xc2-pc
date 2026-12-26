#include "AssetLoader.h"

#include "Asset.h"
#include "AssetManager.h"

fw::AssetLoader* fw::AssetLoader::Create(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority)
{
	fw::AssetLoader* Loader = fw::AssetManager::Get().SearchLoader(InMemHandle, InPath);

	if (Loader)
	{
		Loader->AddRef();

		return Loader;
	}

	Loader = mm::New<fw::AssetLoader>(MM_TAG_ALLOC(fw::Mem_Proc));
	Loader->MemHandle = InMemHandle;
	Loader->PathHash = mm::String::Hash(InPath);
	Loader->ReadAsync(InMemHandle, InPath, InPriority);

	return Loader;
}

fw::AssetLoader::AssetLoader()
	: ml::File(fw::Mem_Proc)
{
	fw::AssetManager::Get().AddLoader(this);
}

fw::AssetLoader::~AssetLoader()
{
	fw::AssetManager::Get().RemoveLoader(this);
}

fw::Asset* fw::AssetLoader::GetOrCreateAsset()
{
	MM_ASSERT(IsReadSuccess());

	if (not Asset)
	{
		Asset = fw::Asset::AssignFromMemory(MemHandle, GetData(), GetSize(), GetPath());

		Reset(true);
	}
	else
	{
		Asset->AddRef();
	}

	return Asset;
}

mm::MemHandle fw::AssetLoader::GetMemHandle() const
{
	return MemHandle;
}

uint32 fw::AssetLoader::GetPathHash() const
{
	return PathHash;
}
