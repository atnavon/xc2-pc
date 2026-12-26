#include "AssetManager.h"

#include "Asset.h"

#include "mm/Path.h"

fw::AssetManager::AssetManager(uint32 InCapacity)
{
	Assets.Initialize(fw::Mem_Proc, InCapacity);
	Loaders.Initialize(fw::Mem_Proc, InCapacity);
}

fw::AssetManager::~AssetManager()
{
	MM_ASSERT(Assets.IsEmpty());

	while (not Assets.IsEmpty())
	{
		mm::Release(Assets.Pop());
	}

	MM_ASSERT(Loaders.IsEmpty());

	while (not Loaders.IsEmpty())
	{
		mm::Release(Loaders.Pop());
	}
}

void fw::AssetManager::AddAsset(fw::Asset* InAsset)
{
	Assets.Add(InAsset);
}

void fw::AssetManager::RemoveAsset(fw::Asset* InAsset)
{
	Assets.Remove(InAsset);
}

void fw::AssetManager::AddLoader(fw::AssetLoader* InLoader)
{
	Loaders.Add(InLoader);
}

void fw::AssetManager::RemoveLoader(fw::AssetLoader* InLoader)
{
	Loaders.Remove(InLoader);
}

fw::Asset* fw::AssetManager::SearchAsset(const char* InPath, fw::Asset* InAfterAsset)
{
	mm::Str128 Path = InPath;

	mm::Path::Normalize(Path);

	uint32 PathHash = mm::String::Hash(Path);
	uint32 FirstIndex = 0;

	if (InAfterAsset)
	{
		uint32 AfterAssetIndex = Assets.IndexOf(InAfterAsset);

		if (AfterAssetIndex != NO_INDEX)
		{
			FirstIndex = AfterAssetIndex + 1;
		}
	}

	for (uint32 i = FirstIndex; i < Assets.GetSize(); ++i)
	{
		fw::Asset* Asset = Assets[i];

		if (Asset->GetPathHash() == PathHash and mm::String::Equals(Asset->GetPath(), Path))
		{
			return Asset;
		}
	}

	return nullptr;
}

fw::AssetLoader* fw::AssetManager::SearchLoader(mm::MemHandle InMemHandle, const char* InPath)
{
	uint32 PathHash = mm::String::Hash(InPath);

	for (fw::AssetLoader* Loader : Loaders)
	{
		if (Loader->GetMemHandle() == InMemHandle and Loader->GetPathHash() == PathHash and mm::String::Equals(Loader->GetPath(), InPath))
		{
			return Loader;
		}
	}

	return nullptr;
}
