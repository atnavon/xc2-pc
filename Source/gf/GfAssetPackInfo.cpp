#include "GfAssetPackInfo.h"

#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfAssetResource.h"
#include "GfAssetUtil.h"
#include "GfExtendPacking.h"
#include "GfInfo.h"
#include "GfObjCommon.h"
#include "GfSlotMapping.h"

#include "fw/SoundPack.h"

#include "mm/Path.h"

GfAssetPackInfo::GfAssetPackInfo(GfObjType InObjType)
{
	AssetPacks.Initialize(GfMem_Program, InObjType == GfObjType_Driver ? 128 : 20);
}

GfAssetPackInfo::~GfAssetPackInfo()
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		AssetPack->RemoveUse();
		AssetPack->Release();
	}
}

void GfAssetPackInfo::SetAssetHandle(GfAssetHandle InHandle)
{
	AssetHandle = InHandle;
}

void GfAssetPackInfo::SetObjHandle(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;
}

void GfAssetPackInfo::SetModelResourceName(const char* InFileName)
{
	ModelResourceName = mm::Path::FindFileName(InFileName);
}

void GfAssetPackInfo::SetMotionResourceName(const char* InFileName)
{
	MotionResourceName = mm::Path::FindFileName(InFileName);
}

void GfAssetPackInfo::SetExtendPacking(GfExtendPacking* InExtendPacking)
{
	ExtendPacking = InExtendPacking;
}

void GfAssetPackInfo::ReleaseExtendPacking()
{
	mm::SafeRelease(ExtendPacking);
}

void GfAssetPackInfo::ReleaseEmptySlot()
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		AssetPack->ReleaseEmptySlot();
	}
}

void GfAssetPackInfo::Reload()
{
	GfAssetManager::SetRetargetLoad(AssetHandle, false);

	for (GfAssetPack* AssetPack : AssetPacks)
	{
		AssetPack->ReleaseResources();
		AssetPack->ReleaseSlotHandle();

		GfAssetManager::GetSlotMapping()->RequestSlotLoad(AssetHandle, AssetPack);
	}
}

void GfAssetPackInfo::SetRetargetLoad(bool bInRetargetLoad)
{
	bRetargetLoad = bInRetargetLoad;
}

void GfAssetPackInfo::LockEnterResources()
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		AssetPack->LockEnterResources();
	}
}

void GfAssetPackInfo::SetDestroy()
{
	if (bDestroy)
	{
		return;
	}

	bDestroy = true;

	GfAssetUtil::DestroyObj(AssetHandle, true);
}

void GfAssetPackInfo::AddAssetPack(GfAssetType InAssetType, GfAssetPack* InAssetPack)
{
	if (AssetPacks.Contains(InAssetPack))
	{
		return;
	}

	InAssetPack->AddRef();
	InAssetPack->AddUse();

	AssetPacks.Add(InAssetPack);

	if (BaseAssetType == GfAssetType_None)
	{
		BaseAssetType = InAssetType;
	}
}

void GfAssetPackInfo::SetupLoadStart()
{
	TimeoutElapsed = 0.0f;
}

void GfAssetPackInfo::SetupStreamObj()
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		AssetPack->SetupStreamObj();
	}
}

void GfAssetPackInfo::SetUsingGame(bool bInEnable)
{
	MM_ASSERT(not AssetPacks.IsEmpty());

	if (bInEnable)
	{
		for (GfAssetPack* AssetPack : AssetPacks)
		{
			if (AssetPack)
			{
				AssetPack->CreateSoundPack();
				AssetPack->AddRef();
			}
		}
	}
	else
	{
		for (GfAssetPack* AssetPack : AssetPacks)
		{
			if (AssetPack)
			{
				AssetPack->DestroySoundPack();
				AssetPack->Release();
			}
		}
	}

	bUsingGame = bInEnable;
}

bool GfAssetPackInfo::IsDestroy() const
{
	return bDestroy;
}

bool GfAssetPackInfo::IsCached() const
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		if (not AssetPack->IsCached())
		{
			return false;
		}
	}

	return true;
}

bool GfAssetPackInfo::IsLoaded()
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		if (not AssetPack->IsLoaded())
		{
			TimeoutElapsed += ml::TimeToFrame(GfInfo::GetFrameTime());

			return TimeoutElapsed >= 5400.0f;
		}
	}

	return true;
}

bool GfAssetPackInfo::IsRetargetLoad() const
{
	return bRetargetLoad;
}

bool GfAssetPackInfo::IsUsingGame() const
{
	return bUsingGame;
}

bool GfAssetPackInfo::IsFullResource() const
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		if (AssetPack->IsFullResource())
		{
			return true;
		}
	}

	return false;
}

bool GfAssetPackInfo::IsExistAssetPack(GfAssetPack* InPack) const
{
	return AssetPacks.Contains(InPack);
}

bool GfAssetPackInfo::IsSameResource(GfAssetPackInfo* InPackInfo) const
{
	if (AssetPacks.GetSize() != InPackInfo->AssetPacks.GetSize())
	{
		return false;
	}

	for (uint32 i = 0; i < AssetPacks.GetSize(); ++i)
	{
		if (AssetPacks[i]->GetHash() != InPackInfo->AssetPacks[i]->GetHash())
		{
			return false;
		}
	}

	return true;
}

GfAssetHandle GfAssetPackInfo::GetAssetHandle() const
{
	return AssetHandle;
}

GfObjHandle GfAssetPackInfo::GetObjHandle() const
{
	return ObjHandle;
}

GfSlotHandle GfAssetPackInfo::GetSlotHandle() const
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		if (GfSlotHandle SlotHandle = AssetPack->GetSlotHandle())
		{
			return SlotHandle;
		}
	}

	return GfSlotHandle();
}

GfAssetPack* GfAssetPackInfo::GetPack(uint32 InFileIndex) const
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		if (AssetPack->GetAssetFiles().IsExistFile(InFileIndex))
		{
			return AssetPack;
		}
	}

	return nullptr;
}

GfAssetResource* GfAssetPackInfo::GetResource(uint32 InFileIndex) const
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		if (GfAssetResource* Resource = AssetPack->GetResource(InFileIndex))
		{
			return Resource;
		}
	}

	return nullptr;
}

GfAssetResource* GfAssetPackInfo::GetResource(const char* InPath) const
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		if (GfAssetResource* Resource = AssetPack->GetResource(InPath))
		{
			return Resource;
		}
	}

	return nullptr;
}

bool GfAssetPackInfo::IsExistResourceName(const char* InFileName) const
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		if (AssetPack->IsExistResourceName(InFileName))
		{
			return true;
		}
	}

	return false;
}

bool GfAssetPackInfo::GetResourcePathsByExtension(mm::InlineVector<const char*, 128>& OutPaths, const char* InExtension) const
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		AssetPack->GetResourcePathsByExtension(OutPaths, InExtension);
	}

	return not OutPaths.IsEmpty();
}

fw::SoundPack* GfAssetPackInfo::GetSoundPack(uint32 InFileIndex) const
{
	for (GfAssetPack* AssetPack : AssetPacks)
	{
		if (GfAssetResource* Resource = AssetPack->GetResource(InFileIndex))
		{
			if (Resource->IsValidData())
			{
				if (fw::SoundPack* SoundPack = AssetPack->GetSoundPack())
				{
					return SoundPack;
				}
			}
		}
	}

	return nullptr;
}

const char* GfAssetPackInfo::GetModelResourceName() const
{
	return ModelResourceName;
}

const char* GfAssetPackInfo::GetMotionResourceName() const
{
	return MotionResourceName;
}

GfExtendPacking* GfAssetPackInfo::GetExtendPacking() const
{
	return ExtendPacking;
}
