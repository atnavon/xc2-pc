#include "ResourcePackManager.h"

#include "Extend.h"
#include "IResourcePackListener.h"
#include "ResourcePackBinary.h"

#include "fw/RenderResource.h"

event::ResourcePackManager::ResourcePackManager()
{
}

event::ResourcePackManager::~ResourcePackManager()
{
}

void event::ResourcePackManager::Update()
{
	for (event::ResourcePackInfo* PackInfo : PackInfos)
	{
		if (PackInfo->bLoaded)
		{
			continue;
		}

		if (not PackInfo->Resource->IsLoaded())
		{
			continue;
		}

		if (event::bin::ResourcePack* BinPack = mm::Cast<event::bin::ResourcePack>(PackInfo->Resource->GetAssetData()))
		{
			MM_ASSERT(BinPack->Magic == event::bin::RESOURCE_PACK_MAGIC);

			for (uint32 i = 0; i < BinPack->FileCount; ++i)
			{
				const event::bin::ResourcePackFile* BinFile = mm::Mem::Offset<event::bin::ResourcePackFile>(BinPack, sizeof(event::bin::ResourcePack), i);

				event::ResourcePackNotifyParams Params;

				Params.Path = BinFile->Path;
				Params.Data = mm::Mem::Offset(BinPack, BinFile->DataOffset);
				Params.Size = BinFile->DataSize;

				PackInfo->Listener->IResourcePackListener_OnNotify(Params);
			}
		}

		PackInfo->bLoaded = true;
	}
}

void event::ResourcePackManager::Clear()
{
	for (event::ResourcePackInfo* PackInfo : PackInfos)
	{
		mm::Delete(event::Mem_System, PackInfo);
	}

	PackInfos.Clear();
}

void event::ResourcePackManager::Load(mm::MemHandle InMemHandle, const char* InPath, event::IResourcePackListener* InListener)
{
	event::ResourcePackInfo* PackInfo = mm::New<event::ResourcePackInfo>(MM_TAG_ALLOC(event::Mem_System));

	PackInfo->Path = InPath;
	PackInfo->Listener = InListener;
	PackInfo->Resource <<= fw::RenderResource::Request(InMemHandle, event::Extend::Evpa(InPath), ml::FILE_PRIO_MIN);

	PackInfos.Add(PackInfo);
}

bool event::ResourcePackManager::IsLoading() const
{
	for (event::ResourcePackInfo* PackInfo : PackInfos)
	{
		if (not PackInfo->bLoaded)
		{
			return true;
		}
	}

	return false;
}
