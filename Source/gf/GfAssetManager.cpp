#include "GfAssetManager.h"

#include "GfAssetFiles.h"
#include "GfAssetPack.h"
#include "GfAssetResource.h"
#include "GfObjSetup.h"
#include "GfSlotMapping.h"

#include "mm/MemManager.h"

void GfAssetManager::Clear()
{
	DestroySlotCache(GfAssetType_None);
}

void GfAssetManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	This->SlotMapping->Update(InUpdateInfo);

	UpdateLoad();
	UpdateDestroy();
	UpdateCache();
}

void GfAssetManager::UpdateLoad()
{
	for (auto Iter = This->PendingLoadAssets.Iter(); Iter; ++Iter)
	{
		GfAssetHandle Handle = *Iter;

		if (GfAssetPackInfo* PackInfo = GetPackInfo(Handle))
		{
			if (not PackInfo->IsDestroy())
			{
				if (not PackInfo->IsLoaded())
				{
					continue;
				}

				PackInfo->ReleaseEmptySlot();
			}

			This->LoadedAssets.Add(Handle);
		}

		Iter.RemoveCurrent();
	}
}

void GfAssetManager::UpdateDestroy()
{
	for (GfAssetType AssetType : This->PendingDestroySlotCacheAssetTypes)
	{
		for (auto Iter = This->AssetPacks.Iter(); Iter; ++Iter)
		{
			GfAssetPack* AssetPack = *Iter;

			if (not IsLoading(AssetPack) and AssetPack->IsCached() and (AssetType == GfAssetType_None or AssetPack->GetAssetType() == AssetType))
			{
				AssetPack->Release();

				Iter.RemoveCurrent();
			}
		}
	}

	This->PendingDestroySlotCacheAssetTypes.Clear();

	for (auto Iter = This->PendingDestroyAssets.Iter(); Iter; ++Iter)
	{
		GfAssetHandle Handle = *Iter;

		if (This->LoadedAssets.Contains(Handle))
		{
			GfAssetPackInfo* PackInfo = GetPackInfo(Handle);
			bool bDestroy = false;

			if (IsLoaded(PackInfo->GetAssetHandle()))
			{
				bDestroy = true;
			}
			else
			{
				for (GfAssetHandle IterHandle : This->PendingDestroyAssets)
				{
					if (IterHandle != Handle and IsSameResource(Handle, IterHandle))
					{
						bDestroy = true;

						break;
					}
				}
			}

			if (bDestroy)
			{
				This->AssetPackInfoPool.Free(PackInfo);
				This->LoadedAssets.Remove(Handle);

				Iter.RemoveCurrent();
			}
		}
	}
}

void GfAssetManager::UpdateCache()
{
	for (auto Iter = This->AssetPacks.Iter(); Iter; ++Iter)
	{
		GfAssetPack* AssetPack = *Iter;

		AssetPack->UpdateCacheCounter();

		if (AssetPack->IsCached() and not IsExistSlotData(AssetPack->GetSlotHandle()) and This->PendingLoadAssets.IsEmpty())
		{
			if (AssetPack->IsExistReferenceMemory() or AssetPack->IsForceDestroy() or AssetPack->IsNoCache() or This->bFinalizing)
			{
				AssetPack->Release();

				Iter.RemoveCurrent();
			}
		}
	}
}

GfAssetHandle GfAssetManager::CreateAsset(const GfObjParams& InObjInitParams)
{
	MM_ASSERT(not This->AssetPackInfoPool.IsFull());

	GfAssetPackInfo* PackInfo = This->AssetPackInfoPool.Allocate(InObjInitParams.Type);

	GfAssetHandle Handle;

	Handle.Index = This->AssetPackInfoPool.GetIndex(PackInfo);
	Handle.Counter = This->AssetHandleCounter.Next();

	PackInfo->SetAssetHandle(Handle);

	This->PendingLoadAssets.Add(Handle);

	return Handle;
}

void GfAssetManager::DestroyAsset(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		if (not PackInfo->IsDestroy())
		{
			PackInfo->SetDestroy();

			if (This->LoadedAssets.Contains(InHandle) or This->PendingLoadAssets.Contains(InHandle))
			{
				This->PendingDestroyAssets.Add(InHandle);
			}
		}
	}
}

void GfAssetManager::LockEnterResources(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		PackInfo->LockEnterResources();
	}
}

void GfAssetManager::RequestSlotLoad(GfAssetHandle InHandle, GfAssetPack* InPack)
{
	This->SlotMapping->RequestSlotLoad(InHandle, InPack);
}

bool GfAssetManager::IsSlotRequest(GfAssetPack* InPack)
{
	return This->SlotMapping->IsRequest(InPack);
}

bool GfAssetManager::IsExistSlotData(GfSlotHandle InHandle)
{
	return This->SlotMapping->IsExistData(InHandle);
}

void GfAssetManager::ReleaseSlotHandle(GfSlotHandle InHandle)
{
	This->SlotMapping->ReleaseSlot(InHandle);
}

void GfAssetManager::ReleaseRefResource(void* InAddress)
{
	for (GfAssetPack* AssetPack : This->AssetPacks)
	{
		if (AssetPack->ReleaseRefResource(InAddress))
		{
			break;
		}
	}
}

void GfAssetManager::DestroyExtendResource(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		PackInfo->ReleaseExtendPacking();
	}
}

void GfAssetManager::DestroySlotCache(GfAssetType InAssetType)
{
	if (not This->PendingDestroySlotCacheAssetTypes.Contains(InAssetType))
	{
		This->PendingDestroySlotCacheAssetTypes.Add(InAssetType);
	}
}

GfAssetPack* GfAssetManager::CreateAssetPack(const GfAssetFilesInfo& InFilesInfo)
{
	if (not InFilesInfo.AssetHandle)
	{
		return nullptr;
	}

	uint64 Hash = GfAssetPack::CalcHash(InFilesInfo.AssetName, InFilesInfo.AssetType);
	GfAssetPack* Pack = nullptr;

	for (GfAssetPack* IterAssetPack : This->AssetPacks)
	{
		if (IterAssetPack->GetHash() == Hash and not IterAssetPack->IsForceDestroy())
		{
			Pack = IterAssetPack;

			break;
		}
	}

	if (not InFilesInfo.AssetHandle)
	{
		return nullptr;
	}

	if (not Pack)
	{
		Pack = GfAssetPack::Create(InFilesInfo);

		This->AssetPacks.Add(Pack);
	}

	if (GfAssetPackInfo* PackInfo = GetPackInfo(InFilesInfo.AssetHandle))
	{
		PackInfo->AddAssetPack(InFilesInfo.AssetType, Pack);
	}

	if (InFilesInfo.AssetType != GfAssetType_None and Pack->IsNeedLoad())
	{
		RequestSlotLoad(InFilesInfo.AssetHandle, Pack);
	}

	return Pack;
}

void GfAssetManager::SetObjHandle(GfAssetHandle InHandle, GfObjHandle InObjHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		PackInfo->SetObjHandle(InObjHandle);
	}
}

GfObjHandle GfAssetManager::GetObjHandle(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->GetObjHandle();
	}

	return GfObjHandle();
}

void GfAssetManager::SetModelResourceName(GfAssetHandle InHandle, const char* InFileName)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		PackInfo->SetModelResourceName(InFileName);
	}
}

const char* GfAssetManager::GetModelResourceName(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->GetModelResourceName();
	}

	return "";
}

void GfAssetManager::SetMotionResourceName(GfAssetHandle InHandle, const char* InFileName)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		PackInfo->SetMotionResourceName(InFileName);
	}
}

const char* GfAssetManager::GetMotionResourceName(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->GetMotionResourceName();
	}

	return "";
}

void GfAssetManager::SetExtendPacking(GfAssetHandle InHandle, GfExtendPacking* InExtendPacking)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		PackInfo->SetExtendPacking(InExtendPacking);
	}
}

GfExtendPacking* GfAssetManager::GetExtendPacking(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->GetExtendPacking();
	}

	return nullptr;
}

void GfAssetManager::SetRetargetLoad(GfAssetHandle InHandle, bool bInRetargetLoad)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		PackInfo->SetRetargetLoad(bInRetargetLoad);
	}
}

bool GfAssetManager::IsRetargetLoad(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->IsRetargetLoad();
	}

	return false;
}

void GfAssetManager::EnableGameResource(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		if (not PackInfo->IsUsingGame())
		{
			PackInfo->SetUsingGame(true);
		}
	}
}

void GfAssetManager::DisableGameResource(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		if (PackInfo->IsUsingGame())
		{
			PackInfo->SetUsingGame(false);
		}
	}
}

void GfAssetManager::SetupLoadStart(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		PackInfo->SetupLoadStart();
	}
}

void GfAssetManager::SetupStreamObj(GfAssetHandle InHandle)
{
	if (InHandle)
	{
		if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
		{
			PackInfo->SetupStreamObj();
		}
	}
}

void GfAssetManager::LoadStart(GfAssetPack* InPack, mm::MemHandle InMemHandle)
{
	InPack->LoadStart(InMemHandle);
}

bool GfAssetManager::IsLoading(GfAssetPack* InPack)
{
	for (GfAssetHandle AssetHandle : This->PendingLoadAssets)
	{
		if (GfAssetPackInfo* PackInfo = GetPackInfo(AssetHandle))
		{
			if (PackInfo->IsExistAssetPack(InPack))
			{
				return true;
			}
		}
	}

	return false;
}

bool GfAssetManager::IsExistSameAsset(GfAssetPack* InPack)
{
	for (GfAssetPack* AssetPack : This->AssetPacks)
	{
		if (AssetPack != InPack and AssetPack->GetHash() == InPack->GetHash() and AssetPack->IsExistSameAsset(InPack))
		{
			return true;
		}
	}

	return false;
}

bool GfAssetManager::IsLoaded(GfAssetHandle InHandle)
{
	if (InHandle)
	{
		if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
		{
			return PackInfo->IsLoaded();
		}
	}

	return true;
}

bool GfAssetManager::IsDestroy(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->IsDestroy();
	}

	return false;
}

bool GfAssetManager::IsExistResource(GfAssetHandle InHandle, uint32 InFileIndex)
{
	return GetResource(InHandle, InFileIndex);
}

bool GfAssetManager::IsExistResourceName(GfAssetHandle InHandle, const char* InFileName)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->IsExistResourceName(InFileName);
	}

	return false;
}

bool GfAssetManager::IsFullResource(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->IsFullResource();
	}

	return false;
}

bool GfAssetManager::IsSameResource(GfAssetHandle InHandle1, GfAssetHandle InHandle2)
{
	if (GfAssetPackInfo* PackInfo1 = GetPackInfo(InHandle1))
	{
		if (GfAssetPackInfo* PackInfo2 = GetPackInfo(InHandle2))
		{
			return PackInfo1->IsSameResource(PackInfo2);
		}
	}

	return false;
}

uint32 GfAssetManager::GetPackInfoCount()
{
	return This->AssetPackInfoPool.GetSize();
}

GfAssetPackInfo* GfAssetManager::GetPackInfo(GfAssetHandle InHandle)
{
	if (InHandle)
	{
		if (GfAssetPackInfo* PackInfo = This->AssetPackInfoPool.GetItem(InHandle.Index))
		{
			if (PackInfo->GetAssetHandle() == InHandle)
			{
				return PackInfo;
			}
		}
	}

	return nullptr;
}

GfAssetPack* GfAssetManager::GetPack(GfAssetHandle InHandle, uint32 InFileIndex)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->GetPack(InFileIndex);
	}

	return nullptr;
}

GfAssetResource* GfAssetManager::GetResource(GfAssetHandle InHandle, uint32 InFileIndex)
{
	if (InHandle and InFileIndex != NO_INDEX)
	{
		if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
		{
			if (GfAssetResource* Resource = PackInfo->GetResource(InFileIndex))
			{
				if (Resource->IsValidData())
				{
					return Resource;
				}
			}
		}
	}

	return nullptr;
}

GfAssetResource* GfAssetManager::GetResource(GfAssetHandle InHandle, const char* InPath)
{
	if (InHandle)
	{
		if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
		{
			return PackInfo->GetResource(InPath);
		}
	}

	return nullptr;
}

bool GfAssetManager::GetResourcePathsByExtension(GfAssetHandle InHandle, mm::InlineVector<const char*, 128>& OutPaths, const char* InExtension)
{
	if (InHandle and InExtension)
	{
		if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
		{
			return PackInfo->GetResourcePathsByExtension(OutPaths, InExtension);
		}
	}

	return false;
}

fw::SoundPack* GfAssetManager::GetSoundPack(GfAssetHandle InHandle, uint32 InFileIndex)
{
	if (InHandle)
	{
		if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
		{
			return PackInfo->GetSoundPack(InFileIndex);
		}
	}

	return nullptr;
}

GfSlotMapping* GfAssetManager::GetSlotMapping()
{
	return This->SlotMapping;
}

GfSlotHandle GfAssetManager::GetSlotHandle(GfAssetHandle InHandle)
{
	if (GfAssetPackInfo* PackInfo = GetPackInfo(InHandle))
	{
		return PackInfo->GetSlotHandle();
	}

	return GfSlotHandle();
}

GfAssetManager::GfAssetManager()
{
	SlotMapping = mm::New<GfSlotMapping>(MM_TAG_ALLOC(GfMem_Initial));

	mm::MemInfo AssetMemInfo;

	mm::MemManager::GetMemInfo(GfMem_Asset, AssetMemInfo);

	SlotMapping->Initialize(GfMem_Asset, mm::Math::AlignDown(AssetMemInfo.MaxContiguous, 0x2000));
}

GfAssetManager::~GfAssetManager()
{
	bFinalizing = true;

	while (not PendingLoadAssets.IsEmpty())
	{
		GfSleepTicks();
	}

	for (GfAssetHandle Handle : LoadedAssets)
	{
		if (GfAssetPackInfo* PackInfo = GetPackInfo(Handle))
		{
			AssetPackInfoPool.Free(PackInfo);
		}
	}

	LoadedAssets.Clear();
	PendingDestroyAssets.Clear();

	while (true)
	{
		bool bAllCached = true;

		for (GfAssetPack* Pack : AssetPacks)
		{
			if (not Pack->IsCached())
			{
				GfSleepTicks();

				bAllCached = false;

				break;
			}
		}

		if (bAllCached)
		{
			break;
		}
	}

	for (GfAssetPack* Pack : AssetPacks)
	{
		Pack->ReleaseResources();
	}

	GfSleepTicks(5);

	for (GfAssetPack* Pack : AssetPacks)
	{
		Pack->Release();
	}

	AssetPacks.Clear();

	SlotMapping->Finalize();

	mm::SafeDelete(GfMem_Initial, SlotMapping);
}
