#include "Asset.h"

#include "AssetManager.h"

#include "mm/IAllocator.h"
#include "mm/Path.h"

static bool IsCloneForbid(const char* InPath)
{
	const char* Extension = mm::Path::FindExtension(InPath);

	static constexpr const char* Extensions[] =
	{
		".arc",
		".mot",
		".pcefb",
		".wiefb",
		".stp",
		".ssp",
		".effect",
	};

	for (uint32 i = 0; i < mm::CountOf(Extensions); ++i)
	{
		if (mm::String::Equals(Extension, Extensions[i]))
		{
			return true;
		}
	}

	return false;
}

fw::Asset* fw::Asset::CreateFromCache(mm::MemHandle InMemHandle, const char* InPath)
{
	fw::Asset* Asset = fw::AssetManager::Get().SearchAsset(InPath, nullptr);
	fw::Asset* CloneAsset = nullptr;

	while (Asset)
	{
		if (Asset->MemHandle == InMemHandle)
		{
			Asset->AddRef();

			return Asset;
		}

		CloneAsset = Asset;
		Asset = fw::AssetManager::Get().SearchAsset(InPath, Asset);
	}

	if (CloneAsset and not IsCloneForbid(InPath))
	{
		return CloneAsset->Clone(InMemHandle);
	}

	return nullptr;
}

fw::Asset* fw::Asset::AssignFromMemory(mm::MemHandle InMemHandle, void* InData, uint32 InSize, const char* InPath)
{
	fw::Asset* Asset = mm::New<fw::Asset>(MM_TAG_ALLOC(fw::Mem_Proc));

	Asset->MemHandle = InMemHandle;

	if (InData and InSize)
	{
		Asset->Data = InData;
		Asset->Size = InSize;
	}

	Asset->Path = InPath;

	mm::Path::Normalize(Asset->Path);

	Asset->PathHash = mm::String::Hash(Asset->Path);

	return Asset;
}

fw::Asset::Asset()
	: mm::RefObj(fw::Mem_Proc)
{
	fw::AssetManager::Get().AddAsset(this);
}

fw::Asset::~Asset()
{
	mm::Free(MemHandle, Data);

	fw::AssetManager::Get().RemoveAsset(this);
}

fw::Asset* fw::Asset::Clone(mm::MemHandle InMemHandle) const
{
	fw::Asset* Asset = mm::New<fw::Asset>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (Data)
	{
		Asset->Data = mm::Malloc(MM_TAG_ALLOC(InMemHandle), Size);
		Asset->Size = Size;

		mm::Mem::Copy(Asset->Data, Data, Size);
	}

	Asset->MemHandle = InMemHandle;
	Asset->Path = Path;
	Asset->PathHash = PathHash;

	return Asset;
}

uint32 fw::Asset::GetPathHash() const
{
	return PathHash;
}

const char* fw::Asset::GetPath() const
{
	return Path;
}

void* fw::Asset::GetData() const
{
	return Data;
}

uint32 fw::Asset::GetSize() const
{
	return Size;
}
