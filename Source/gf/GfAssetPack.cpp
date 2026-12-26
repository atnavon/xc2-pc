#include "GfAssetPack.h"

#include "GfAssetManager.h"
#include "GfAssetResource.h"
#include "GfSoundManager.h"

#include "fw/SoundPack.h"

union GfAssetPackHashImpl
{
	uint64 Hash;
	struct
	{
		uint32 Type;
		uint32 NameHash;
	};
};

GfAssetPack* GfAssetPack::Create(const GfAssetFilesInfo& InFilesInfo)
{
	return mm::New<GfAssetPack>(MM_TAG_ALLOC(GfMem_Program), InFilesInfo);
}

uint64 GfAssetPack::CalcHash(const char* InName, GfAssetType InType)
{
	GfAssetPackHashImpl HashImpl;

	HashImpl.Type = InType;
	HashImpl.NameHash = mm::String::Hash(InName);

	return HashImpl.Hash;
}

GfAssetPack::GfAssetPack(const GfAssetFilesInfo& InFilesInfo)
	: mm::RefObj(GfMem_Program)
{
	AssetFiles.Initialize(InFilesInfo);

	BackupAssetTypes = InFilesInfo.BackupAssetTypes;
	Hash = CalcHash(InFilesInfo.AssetName, InFilesInfo.AssetType);
}

GfAssetPack::~GfAssetPack()
{
	DestroySoundPack();
	ReleaseResources();
	ReleaseSlotHandle();
}

void GfAssetPack::AddUse()
{
	UseCount++;
}

void GfAssetPack::RemoveUse()
{
	MM_ASSERT(UseCount > 0);

	--UseCount;
}

void GfAssetPack::UpdateCacheCounter()
{
	if (UseCount)
	{
		CacheFrameCounter = 0;
	}
	else
	{
		if (CacheFrameCounter < 99)
		{
			CacheFrameCounter++;
		}
	}
}

void GfAssetPack::LockEnterResources()
{
	bLockEnterResources = true;

	AssetFiles.LockEnterResources();
}

void GfAssetPack::AddResource(uint32 InFileIndex, GfAssetResource* InResource)
{
	GfAssetResourceInfo& ResourceInfo = ResourceInfos.Add();

	ResourceInfo.FileIndex = InFileIndex;
	ResourceInfo.Resource = InResource;
}

void GfAssetPack::AddResource(uint32 InFileIndex, const char* InFormat, ...)
{
	char Path[128];
	va_list Va;

	va_start(Va, InFormat);

	vsprintf_s(Path, InFormat, Va);

	va_end(Va);

	AssetFiles.AddResource(InFileIndex, Path);
}

void GfAssetPack::AddSoundResource(uint32 InFileIndex, const char* InFormat, ...)
{
	char Path[128];
	va_list Va;

	va_start(Va, InFormat);

	vsprintf_s(Path, InFormat, Va);

	va_end(Va);

	AssetFiles.AddResource(InFileIndex, Path);
	SoundFileIndex = InFileIndex;
}

void GfAssetPack::ReleaseResources()
{
	DestroySoundPack();

	for (GfAssetResourceInfo& ResourceInfo : ResourceInfos)
	{
		mm::SafeRelease(ResourceInfo.Resource);
	}

	ResourceInfos.Clear();
}

void GfAssetPack::ReleaseSlotHandle()
{
	if (SlotHandle)
	{
		GfAssetManager::ReleaseSlotHandle(SlotHandle);

		SlotHandle = GfSlotHandle();
	}
}

void GfAssetPack::ReleaseEmptySlot()
{
	if (IsLoaded() and SlotHandle)
	{
		for (uint32 i = 0; i < AssetFiles.GetFileCount(); ++i)
		{
			if (GfAssetResource* Resource = GetResource(AssetFiles.GetFileIndex(i)))
			{
				if (Resource->GetAssetSize())
				{
					return;
				}
			}
		}

		ReleaseSlotHandle();
	}
}

bool GfAssetPack::ReleaseRefResource(void* InAddress)
{
	if (not InAddress)
	{
		return false;
	}

	for (uint32 i = 0; i < AssetFiles.GetFileCount(); ++i)
	{
		uint32 FileIndex = AssetFiles.GetFileIndex(i);

		if (GfAssetResource* Resource = GetResource(FileIndex))
		{
			if (Resource->GetAssetData() == InAddress)
			{
				SetForceDestroy();

				return true;
			}
		}
	}

	return false;
}

void GfAssetPack::LoadStart(mm::MemHandle InMemHandle)
{
	for (uint32 i = 0; i < AssetFiles.GetFileCount(); ++i)
	{
		uint32 FileIndex = AssetFiles.GetFileIndex(i);

		if (not AssetFiles.IsInvalidFile(FileIndex) and not GetResource(FileIndex))
		{
			GfAssetResource* Resource = GfAssetResource::Create(AssetFiles.GetAssetName(), AssetFiles.GetFilePath(FileIndex), InMemHandle, ml::FILE_PRIO_DEFAULT);

			AddResource(FileIndex, Resource);
		}
	}
}

bool GfAssetPack::ChangeBackupAssetType()
{
	if (BackupAssetTypes.IsEmpty())
	{
		return false;
	}

	for (uint32 i = 0; i < AssetFiles.GetFileCount(); ++i)
	{
		if (GetResource(AssetFiles.GetFileIndex(i)))
		{
			return false;
		}
	}

	AssetFiles.ReplaceAssetType(BackupAssetTypes.PopFront());

	bNoCache = true;

	return true;
}

void GfAssetPack::SetupStreamObj()
{
	for (uint32 i = 0; i < AssetFiles.GetFileCount(); ++i)
	{
		if (AssetFiles.IsStream(i))
		{
			if (GfAssetResource* Resource = GetResource(AssetFiles.GetFileIndex(i)))
			{
				Resource->CreateStreamObj();
			}
		}
	}
}

void GfAssetPack::CreateSoundPack()
{
	if (SoundFileIndex == NO_INDEX)
	{
		return;
	}

	if (not SoundPack)
	{
		if (GfAssetResource* Resource = GetResource(SoundFileIndex))
		{
			SoundPack = GfSoundManager::CreateObjSePack(Resource);
		}
	}

	if (SoundPack)
	{
		SoundPackRefCount++;
	}
}

void GfAssetPack::DestroySoundPack()
{
	if (SoundFileIndex == NO_INDEX)
	{
		return;
	}

	if (SoundPackRefCount < 1)
	{
		return;
	}

	--SoundPackRefCount;

	if (not SoundPackRefCount)
	{
		GfSoundManager::DestroyObjSePack(SoundPack);

		SoundPack = nullptr;
	}
}

void GfAssetPack::SetTimeout()
{
	bTimeout = true;
}

void GfAssetPack::SetFullResource(bool bInFull)
{
	bFullResource = bInFull;
}

void GfAssetPack::SetSlotCount(uint32 InCount)
{
	SlotCount = InCount;
}

void GfAssetPack::SetSlotHandle(GfSlotHandle InSlotHandle)
{
	SlotHandle = InSlotHandle;
}

void GfAssetPack::SetForceDestroy()
{
	bForceDestroy = true;
}

bool GfAssetPack::IsForceDestroy() const
{
	return bForceDestroy;
}

bool GfAssetPack::IsNoCache() const
{
	return bNoCache;
}

bool GfAssetPack::IsNeedLoad() const
{
	if (not SlotHandle)
	{
		return true;
	}

	for (uint32 i = 0; i < AssetFiles.GetFileCount(); ++i)
	{
		uint32 FileIndex = AssetFiles.GetFileIndex(i);

		if (not AssetFiles.IsInvalidFile(FileIndex) and not GetResource(FileIndex))
		{
			return true;
		}
	}

	return false;
}

bool GfAssetPack::IsLoaded() const
{
	if (not AssetFiles.GetFileCount())
	{
		return false;
	}

	for (uint32 i = 0; i < AssetFiles.GetFileCount(); ++i)
	{
		uint32 FileIndex = AssetFiles.GetFileIndex(i);

		if (GfAssetResource* Resource = GetResource(FileIndex))
		{
			if (not Resource->IsLoaded())
			{
				return false;
			}
		}
		else
		{
			if (not AssetFiles.IsInvalidFile(FileIndex))
			{
				return false;
			}
		}
	}

	return true;
}

bool GfAssetPack::IsCached()
{
	if (GfAssetManager::IsSlotRequest(this))
	{
		return false;
	}

	if (UseCount)
	{
		return false;
	}

	return CacheFrameCounter >= 4;
}

bool GfAssetPack::IsFullResource() const
{
	return bFullResource;
}

bool GfAssetPack::IsExistReferenceMemory() const
{
	for (uint32 i = 0; i < AssetFiles.GetFileCount(); ++i)
	{
		uint32 FileIndex = AssetFiles.GetFileIndex(i);

		if (GfAssetResource* Resource = GetResource(FileIndex))
		{
			if (Resource->GetType() == GfAssetResourceType_Ref)
			{
				return true;
			}
		}
	}

	return false;
}

bool GfAssetPack::IsExistSameAsset(GfAssetPack* InPack) const
{
	return AssetFiles.IsExistSameAsset(InPack->AssetFiles);
}

uint32 GfAssetPack::GetUseCount() const
{
	return UseCount;
}

uint32 GfAssetPack::GetPriority() const
{
	return Priority;
}

uint64 GfAssetPack::GetHash() const
{
	return Hash;
}

GfSlotHandle GfAssetPack::GetSlotHandle() const
{
	return SlotHandle;
}

GfAssetFiles& GfAssetPack::GetAssetFiles()
{
	return AssetFiles;
}

const char* GfAssetPack::GetAssetName() const
{
	return AssetFiles.GetAssetName();
}

GfAssetType GfAssetPack::GetAssetType() const
{
	return AssetFiles.GetAssetType();
}

GfAssetResource* GfAssetPack::GetResource(uint32 InFileIndex) const
{
	for (const GfAssetResourceInfo& ResourceInfo : ResourceInfos)
	{
		if (ResourceInfo.FileIndex == InFileIndex)
		{
			return ResourceInfo.Resource;
		}
	}

	uint32 CommonFileIndex = AssetFiles.GetCommonFileIndex(InFileIndex);

	if (CommonFileIndex == NO_INDEX)
	{
		return nullptr;
	}

	for (const GfAssetResourceInfo& ResourceInfo : ResourceInfos)
	{
		if (ResourceInfo.FileIndex == CommonFileIndex)
		{
			return ResourceInfo.Resource;
		}
	}

	return nullptr;
}

GfAssetResource* GfAssetPack::GetResource(const char* InPath) const
{
	for (const GfAssetResourceInfo& ResourceInfo : ResourceInfos)
	{
		if (mm::String::Equals(ResourceInfo.Resource->GetAssetPath(), InPath))
		{
			return ResourceInfo.Resource;
		}
	}

	return nullptr;
}

bool GfAssetPack::IsExistResourceName(const char* InFileName) const
{
	for (const GfAssetResourceInfo& ResourceInfo : ResourceInfos)
	{
		if (const char* AssetFileName = mm::Path::FindFileName(ResourceInfo.Resource->GetAssetPath()))
		{
			if (mm::String::Equals(AssetFileName, InFileName))
			{
				return true;
			}
		}
	}

	return false;
}

bool GfAssetPack::GetResourcePathsByExtension(mm::InlineVector<const char*, 128>& OutPaths, const char* InExtension)
{
	for (const GfAssetResourceInfo& ResourceInfo : ResourceInfos)
	{
		if (mm::String::Contains(ResourceInfo.Resource->GetAssetPath(), InExtension))
		{
			OutPaths.Add(ResourceInfo.Resource->GetAssetPath());
		}
	}

	return not OutPaths.IsEmpty();
}

uint32 GfAssetPack::GetNeedLoadFileSize(uint32 InBlockSize) const
{
	uint32 Size = 0;

	for (uint32 i = 0; i < AssetFiles.GetFileCount(); ++i)
	{
		uint32 FileIndex = AssetFiles.GetFileIndex(i);

		if (GfAssetResource* Resource = GetResource(FileIndex))
		{
			if (Resource->GetType() == GfAssetResourceType_Ref)
			{
				continue;
			}
		}

		Size += mm::Math::AlignUp(AssetFiles.GetFileSize(FileIndex), InBlockSize);
	}

	return Size;
}

void GfAssetPack::SetRetargetSkeletonName(const char* InName)
{
	RetargetSkeletonName = InName;
}

const char* GfAssetPack::GetRetargetSkeletonName() const
{
	return RetargetSkeletonName;
}

fw::SoundPack* GfAssetPack::GetSoundPack() const
{
	return SoundPack;
}
